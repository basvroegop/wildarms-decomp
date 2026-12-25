// modtool.c -- connects natively compiled game code to the memory image of the PlayStation program
//
// The game's data keeps its PlayStation addresses: at run time the files of the disc are loaded where the
// console loads them, and every global of the game is the absolute address the matching build gives it (the
// list port/names.txt). Only the functions are native. This tool makes the three things that
// needs, for one module (WILDARMS.EXE, an overlay, a map program, ...):
//
//   modtool names <module>                        a --redefine-syms list for objcopy: an overlay's functions get
//                                                 the module's name in front, library functions "psx_"
//   modtool psyq                                  of that list only what is about library functions
//   modtool asm <module> <in.s> <out.s> [report]  rewrites GCC's assembly: definitions of globals go away and
//                                                 each global becomes "name = 0x800xxxxx"
//   modtool table <module>...                     the table of functions per module (assembly), from which the
//                                                 disc layer (port/sys/modules.c) patches a jump to the native
//                                                 function over each MIPS function it reads. With it a list of what
//                                                 in the module is no data that the port reads: machine code and so on
//   modtool states <list> <object>...             looks whether every variable of the port and of the game's C is either in a save state
//                                                 or said to be left out (port/include/state.h); <list>: port/stateless.txt
//
// With -w before all that: for the Windows compiler, whose C names begin with an underscore and whose sections have
// other names.
#include <ctype.h>
#include <elf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbols.h"

static int          windows;                        // -w
static const char   *lead = "";                     // what the compiler puts before every C name

static void WritePsyqNames( void )
{
    int i;

    for ( i = 0; i < psyqCount; i++ ) {
        printf( "%s%s %spsx_%s\n", lead, psyqNames[i], lead, psyqNames[i] );
    }
}

static void WriteNames( module_t *m )
{
    int i;

    WritePsyqNames();
    for ( i = 0; i < m->count; i++ ) {
        symbol_t *s = &m->syms[i];

        if ( s->isOwn && s->isFunc && !IsPsyq( s->name ) && strcmp( NativeName( m, s ), s->name ) ) {
            printf( "%s%s %s%s\n", lead, s->name, lead, NativeName( m, s ) );
        }
    }
}

static int IsNameChar( int c )
{
    return isalnum( c ) || c == '_' || c == '.';
}

// the symbol that a name in the assembly stands for
static symbol_t *FindInAsm( module_t *m, const char *name )
{
    size_t n = strlen( lead );

    return strncmp( name, lead, n ) ? NULL : Find( m, name + n );
}

// the data symbol a line defines or describes: "name:", or the operand of one of these directives
static symbol_t *DefinedData( module_t *m, const char *line, char *name )
{
    static const char *directives[] = { ".globl", ".type", ".size", ".comm", ".local", ".weak", ".lcomm" };
    enum { DIRECTIVES = sizeof( directives ) / sizeof( directives[0] ) };
    const char  *p = line;
    symbol_t    *s;
    int         i, n;

    if ( *p == '\t' ) {
        for ( i = 0; i < DIRECTIVES; i++ ) {
            n = strlen( directives[i] );
            if ( !strncmp( p + 1, directives[i], n ) && isspace( p[n + 1] ) ) {
                break;
            }
        }
        if ( i == DIRECTIVES ) {
            return NULL;
        }
        p += n + 2;
    }
    for ( n = 0; IsNameChar( p[n] ) && n < 255; n++ ) {
        name[n] = p[n];
    }
    name[n] = 0;
    if ( line == p && p[n] != ':' ) {
        return NULL;
    }
    s = FindInAsm( m, name );
    return s && !s->isFunc ? s : NULL;
}

// A function's address as a value ("$Func", or a word of a table) is the one it has on the console, where the disc layer puts a jump
// to ours. So whatever the game stores, compares or hands to a library is what it would be there, and no address of this program
// gets into the console's memory: a save state is good for another build (port/sys/state.c). Calls go straight to ours.
static char *UseConsoleFunctions( module_t *m, char *line )
{
    int     isTable = !strncmp( line, "\t.long\t", 7 );
    char    name[256], *p;

    for ( p = line; *p; ) {
        symbol_t    *s;
        char        *whole;
        int         n;

        for ( n = 0; IsNameChar( p[n] ) && n < 255; n++ ) {
            name[n] = p[n];
        }
        name[n] = 0;
        if ( n == 0 ) {
            p++;
            continue;
        }
        if ( !( isTable || ( p > line && p[-1] == '$' ) ) || !( s = FindInAsm( m, name ) ) || !s->isFunc ) {
            p += n;
            continue;
        }
        whole = malloc( strlen( line ) + 16 );
        sprintf( whole, "%.*s0x%x%s", (int)( p - line ), line, s->addr, p + n );
        p = whole + ( p - line );
        line = whole;
        while ( IsNameChar( *p ) ) {
            p++;
        }
    }
    return line;
}

// The game's own static variables that are native, those of a unit's functions and of the few units that keep some: a save state has them
// all (port/include/state.h). The name is the module, the unit and the variable.
static void WriteStateParts( module_t *m, FILE *f, const char *in, const char *text )
{
    const char  *unit = strrchr( in, '/' ) + 1, *line, *word = windows ? "\n.lcomm " : "\n\t.comm\t";
    int         count = 0;

    for ( line = strstr( text, word ); line; line = strstr( line + 1, word ) ) {
        const char  *at = line + strlen( word );
        char        name[256], symbol[256];
        int         n;

        for ( n = 0; IsNameChar( at[n] ) && n < 255; n++ ) {
            symbol[n] = at[n];
        }
        symbol[n] = 0;
        if ( FindInAsm( m, symbol ) ) {
            continue;
        }
        snprintf( name, sizeof( name ), "%s/%.*s:%s", m->name, (int)strcspn( unit, "." ), unit, symbol + strlen( lead ) );
        fprintf( f, "%s\t.long 1f, %s, %lu, 1, 1\n\t.section .rodata%s\n1:\t.string \"%s\"\n%s",
                 count++ ? "" : windows ? "\t.section state_parts,\"dr\"\n" : "\t.section state_parts,\"a\"\n", symbol,
                 strtoul( at + n + 1, NULL, 0 ), windows ? "$names,\"dr\"" : ".names,\"a\"", name,
                 windows ? "\t.section state_parts,\"dr\"\n" : "\t.section state_parts,\"a\"\n" );
    }
}

static void RewriteAsm( module_t *m, const char *in, const char *out, const char *report )
{
    char    *text = ReadFile( in, NULL );
    char    *line, *next;
    char    name[256];
    FILE    *f = fopen( out, "w" );
    int     i;

    if ( !f ) {
        Die( "cannot write %s", out );
    }
    if ( strstr( in, "/src/" ) ) {
        WriteStateParts( m, f, in, text );
    }
    for ( line = text; *line; line = next ) {
        symbol_t *s;

        next = strchr( line, '\n' );
        if ( next ) {
            *next++ = 0;
        } else {
            next = line + strlen( line );
        }
        line = UseConsoleFunctions( m, line );
        s = DefinedData( m, line, name );
        if ( s ) {
            // a size that differs from the matching build's is a type the two compilers lay out differently
            char *size = strstr( line, "\t.size\t" ) || strstr( line, "\t.comm\t" ) ? strchr( line, ',' ) : NULL;

            if ( size && report && s->size && s->size != strtoul( size + 1, NULL, 0 ) ) {
                FILE *r = fopen( report, "a" );

                fprintf( r, "%s %s: %lu here, %u in the matching build\n", m->name, name,
                         strtoul( size + 1, NULL, 0 ), s->size );
                fclose( r );
            }
            continue;
        }
        if ( windows && !strncmp( line, "\tcall\t", 6 ) && ( s = FindInAsm( m, line + 6 ) ) && !s->isFunc ) {
            // a function at its place in memory: the linker for Windows finds it too far away for a call from here
            s->used = 1;
            fprintf( f, "\tmovl\t$%s, %%eax\n\tcall\t*%%eax\n", line + 6 );
            continue;
        }
        fprintf( f, "%s\n", line );
        if ( strstr( line, "\t.string\t" ) || strstr( line, "\t.ascii\t" ) ) {
            continue;
        }
        for ( char *p = line; *p && *p != '#'; ) {
            int n = 0;

            if ( *p == '%' ) {
                p++;
                while ( isalnum( *p ) ) {
                    p++;
                }
            } else if ( IsNameChar( *p ) ) {
                while ( IsNameChar( p[n] ) && n < 255 ) {
                    name[n] = p[n];
                    n++;
                }
                name[n] = 0;
                p += n;
                if ( !isdigit( name[0] ) && ( s = FindInAsm( m, name ) ) && !s->isFunc ) {
                    s->used = 1;
                }
            } else {
                p++;
            }
        }
    }
    for ( i = 0; i < m->count; i++ ) {
        if ( m->syms[i].used ) {
            fprintf( f, "%s%s = 0x%x\n", lead, m->syms[i].name, m->syms[i].addr );
        }
    }
    fclose( f );
}

static void WriteTable( module_t *main, int count, char **names )
{
    const char  *table = windows ? ".section .rdata,\"dr\"" : ".section .rodata";
    const char  *texts = windows ? ".section .rdata$texts,\"dr\"" : ".section .rodata.str";
    int         i, j;

    printf( "# made by port/tools/modtool.c: the functions of every module and their native versions\n" );
    printf( "\t%s\n", table );
    for ( i = 0; i < count; i++ ) {
        module_t m;

        LoadModule( &m, names[i] );
        if ( !IsProgram( names[i] ) ) {
            MarkMainFunctions( &m, main );
        }
        qsort( m.syms, m.count, sizeof( symbol_t ), CompareAddrs );
        printf( "%s_functions:\n", names[i] );
        for ( j = 0; j < m.count; j++ ) {
            symbol_t *s = &m.syms[j];

            if ( !s->isOwn || !s->isFunc ) {
                continue;
            }
            if ( s->size && s->size < 8 ) {
                Die( "%s %s: too small for a jump", names[i], s->name );
            }
            // a program's entry (crt0) becomes its main
            const char *native = s->addr == m.entry ? "main" : s->name;
            symbol_t n = *s;
            n.name = native;
            char buf[256];
            snprintf( buf, sizeof( buf ), "%s", NativeName( &m, &n ) );
            printf( "\t.weak %s%s\n\t.long 0x%x, %s%s, 1f\n\t%s\n1:\t.string \"%s\"\n\t%s\n", lead, buf, s->addr, lead, buf,
                    texts, s->name, table );
        }
        printf( "\t.long 0, 0, 0\n%s_ranges:\n", names[i] );
        for ( j = 0; j < m.rangeCount; j++ ) {
            printf( "\t.long 0x%x, 0x%x, %d\n", m.ranges[j].from, m.ranges[j].to, m.ranges[j].kind );
        }
        printf( "\t.long 0x%x, 0, 0\n", m.end );
        free( m.syms );
    }
    printf( "\t.globl %sportModules\n%sportModules:\n", lead, lead );
    for ( i = 0; i < count; i++ ) {
        const char  *file;
        unsigned    offset, base;
        module_t    m;

        LoadModule( &m, names[i] );
        DiscPlace( names[i], &file, &offset, &base );
        printf( "\t.long 1f, 2f, 0x%x, 0x%x, %s_functions, 0x%x, 0x%x, 0x%x, %s_ranges\n\t%s\n"
                "1:\t.string \"%s\"\n2:\t.string \"%s;1\"\n\t%s\n", offset, base, names[i], IsProgram( names[i] ) ? m.entry : 0,
                m.clearFrom, m.clearTo, names[i], texts, names[i], file, table );
        free( m.syms );
    }
    printf( "\t.long 0, 0, 0, 0, 0, 0, 0, 0, 0\n%s", windows ? "" : "\t.section .note.GNU-stack,\"\",@progbits\n" );
}

/* ===== Whether a save state forgets a variable ===== */

#define PART_WORDS      5                           // of a statePart_t: name, at, size, kind, version
#define PART_NAME_MOST  55                          // port/sys/state.c, chunk_t

// the source file of an object, as it stands in the names: "port/sys/spu.c"
static void SourceOf( const char *object, char *to, size_t size )
{
    const char *at = strstr( object, "build/port/" );

    snprintf( to, size, "port/%s", at ? at + 11 : object );
    if ( strrchr( to, '.' ) ) {
        strcpy( strrchr( to, '.' ), ".c" );
    }
}

// whether the list has the file, on a line "FILE  why"
static int IsListed( const char *list, const char *file )
{
    size_t n = strlen( file );

    for ( ; list; list = strchr( list, '\n' ) ) {
        list += *list == '\n';
        if ( !strncmp( list, file, n ) && list[n] == ' ' && list[n + strspn( list + n, " " )] > ' ' ) {
            return 1;
        }
    }
    return 0;
}

// Every variable of an object has to lie in a record of its section state_parts, or the object's file in the list. Returns what is wrong.
static int CheckObject( const char *path, const char *list )
{
    char                *elf = ReadFile( path, NULL ), file[256];
    const Elf32_Ehdr    *eh = (const Elf32_Ehdr *)elf;
    const Elf32_Shdr    *sh = (const Elf32_Shdr *)( elf + eh->e_shoff );
    const char          *names = elf + sh[eh->e_shstrndx].sh_offset, *str;
    const Elf32_Sym     *sym = NULL;
    const Elf32_Rel     *rel = NULL;
    const unsigned      *parts = NULL;
    int                 i, k, symCount = 0, relCount = 0, partCount = 0, isGame = strstr( path, "/src/" ) != NULL, bad = 0, isListed;

    for ( i = 0; i < eh->e_shnum; i++ ) {
        if ( sh[i].sh_type == SHT_SYMTAB ) {
            sym = (const Elf32_Sym *)( elf + sh[i].sh_offset );
            symCount = sh[i].sh_size / sizeof( *sym );
            str = elf + sh[sh[i].sh_link].sh_offset;
        } else if ( !strcmp( names + sh[i].sh_name, "state_parts" ) ) {
            parts = (const unsigned *)( elf + sh[i].sh_offset );
            partCount = sh[i].sh_size / ( PART_WORDS * 4 );
        } else if ( !strcmp( names + sh[i].sh_name, ".relstate_parts" ) ) {
            rel = (const Elf32_Rel *)( elf + sh[i].sh_offset );
            relCount = sh[i].sh_size / sizeof( *rel );
        }
    }
    SourceOf( path, file, sizeof( file ) );
    isListed = !isGame && IsListed( list, file );
    if ( isListed && partCount ) {
        printf( "%s is in port/stateless.txt and names variables for a save state as well\n", file );
        bad = 1;
    }
    for ( i = 0; i < symCount && !isListed; i++ ) {
        const Elf32_Sym     *s = &sym[i];
        const char          *section;

        if ( ELF32_ST_TYPE( s->st_info ) != STT_OBJECT || s->st_shndx == SHN_UNDEF || s->st_shndx >= SHN_LORESERVE ) {
            continue;
        }
        section = names + sh[s->st_shndx].sh_name;
        if ( strcmp( section, "program_data" ) && strcmp( section, "program_bss" ) && strncmp( section, ".data", 5 ) && strncmp( section, ".bss", 4 ) ) {
            continue;
        }
        for ( k = 0; k < relCount; k++ ) {
            const Elf32_Sym *to = &sym[ELF32_R_SYM( rel[k].r_info )];
            unsigned        at = rel[k].r_offset / 4;

            if ( at % PART_WORDS == 1 && to->st_shndx == s->st_shndx && to->st_value + parts[at] == s->st_value && parts[at + 1] >= s->st_size ) {
                break;
            }
        }
        // STATE_MEMORY names a pointer, and the size is of what it points to: larger than the pointer, so it is found too
        if ( k == relCount ) {
            printf( "%s: a save state knows nothing of the variable %s (port/include/state.h)\n", file, str + s->st_name );
            bad = 1;
        }
    }
    for ( k = 0; k < relCount; k++ ) {
        const Elf32_Sym *to = &sym[ELF32_R_SYM( rel[k].r_info )];
        const char      *name = elf + sh[to->st_shndx].sh_offset + to->st_value + parts[rel[k].r_offset / 4];

        if ( rel[k].r_offset / 4 % PART_WORDS == 0 && strlen( name ) > PART_NAME_MOST ) {
            printf( "%s: too long a name for a save state: %s\n", file, name );
            bad = 1;
        }
    }
    free( elf );
    return bad;
}

static int CheckStates( const char *listPath, int count, char **objects )
{
    const char  *list = ReadFile( listPath, NULL );
    int         i, bad = 0;

    for ( i = 0; i < count; i++ ) {
        bad |= CheckObject( objects[i], list );
    }
    return bad;
}

int main( int argc, char **argv )
{
    module_t m, mainModule;

    if ( argc > 1 && !strcmp( argv[1], "-w" ) ) {
        windows = 1;
        lead = "_";
        argc--;
        argv++;
    }
    if ( argc == 2 && !strcmp( argv[1], "psyq" ) ) {
        LoadModule( &m, "main" );
        WritePsyqNames();
    } else if ( argc == 3 && !strcmp( argv[1], "names" ) ) {
        LoadModule( &m, argv[2] );
        WriteNames( &m );
    } else if ( argc >= 5 && !strcmp( argv[1], "asm" ) ) {
        LoadModule( &m, argv[2] );
        if ( !IsProgram( argv[2] ) ) {
            LoadModule( &mainModule, "main" );
            MarkMainFunctions( &m, &mainModule );
        }
        RewriteAsm( &m, argv[3], argv[4], argc > 5 ? argv[5] : NULL );
    } else if ( argc >= 3 && !strcmp( argv[1], "table" ) ) {
        LoadModule( &mainModule, "main" );
        WriteTable( &mainModule, argc - 2, argv + 2 );
    } else if ( argc >= 4 && !strcmp( argv[1], "states" ) ) {
        return CheckStates( argv[2], argc - 3, argv + 3 );
    } else {
        Die( "usage: [-w] names|psyq|asm|table|states ..." );
    }
    return 0;
}
