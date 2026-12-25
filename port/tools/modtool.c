// modtool.c -- connects natively compiled game code to the memory image of the PlayStation program
//
// The game's data keeps its PlayStation addresses: at run time the files of the disc are loaded where the
// console loads them, and every global of the game is the absolute address the matching build gives it (the
// symbol table of build/<module>.elf). Only the functions are native. This tool makes the three things that
// needs, for one module (WILDARMS.EXE, an overlay, a map program, ...):
//
//   modtool names <psyq names> <module>           a --redefine-syms list for objcopy: an overlay's functions get
//                                                 the module's name in front, library functions "psx_"
//   modtool asm <module> <in.s> <out.s> [report]  rewrites GCC's assembly: definitions of globals go away and
//                                                 each global becomes "name = 0x800xxxxx"
//   modtool table <psyq names> <module>...        the table of functions per module (assembly), from which the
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
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *name;
    unsigned    addr;
    unsigned    size;
    int         isFunc;     // a function defined by this module or, for an overlay, by main
    int         isOwn;      // defined in this module (not an absolute symbol)
    int         used;
} symbol_t;

typedef struct {
    char        name[16];
    symbol_t    *syms;
    int         count;
    unsigned    entry;      // __SN_ENTRY_POINT, or 0
    const char  *elf;
} module_t;

static int          windows;                        // -w
static const char   *lead = "";                     // what the compiler puts before every C name

static void Die( const char *fmt, ... )
{
    va_list ap;

    va_start( ap, fmt );
    fprintf( stderr, "modtool: " );
    vfprintf( stderr, fmt, ap );
    fprintf( stderr, "\n" );
    va_end( ap );
    exit( 1 );
}

static char *ReadFile( const char *path, size_t *size )
{
    FILE    *f = fopen( path, "rb" );
    char    *data;
    long    n;

    if ( !f ) {
        Die( "cannot open %s", path );
    }
    fseek( f, 0, SEEK_END );
    n = ftell( f );
    rewind( f );
    data = malloc( n + 1 );
    if ( fread( data, 1, n, f ) != (size_t)n ) {
        Die( "cannot read %s", path );
    }
    data[n] = 0;
    fclose( f );
    if ( size ) {
        *size = n;
    }
    return data;
}

static int CompareNames( const void *a, const void *b )
{
    return strcmp( ( (const symbol_t *)a )->name, ( (const symbol_t *)b )->name );
}

static int CompareAddrs( const void *a, const void *b )
{
    const symbol_t *x = a, *y = b;

    return x->addr < y->addr ? -1 : x->addr > y->addr ? 1 : strcmp( x->name, y->name );
}

static symbol_t *Find( module_t *m, const char *name )
{
    symbol_t key = { .name = name };

    return bsearch( &key, m->syms, m->count, sizeof( symbol_t ), CompareNames );
}

// the global symbols of build/<name>.elf
static void LoadModule( module_t *m, const char *name )
{
    char        path[64];
    char        *elf;
    Elf32_Ehdr  *eh;
    Elf32_Shdr  *sh;
    int         i, j;

    snprintf( m->name, sizeof( m->name ), "%s", name );
    snprintf( path, sizeof( path ), "build/%s.elf", name );
    elf = ReadFile( path, NULL );
    eh = (Elf32_Ehdr *)elf;
    sh = (Elf32_Shdr *)( elf + eh->e_shoff );
    for ( i = 0; i < eh->e_shnum && sh[i].sh_type != SHT_SYMTAB; i++ ) {
    }
    if ( i == eh->e_shnum ) {
        Die( "%s has no symbols", path );
    }
    Elf32_Sym   *sym = (Elf32_Sym *)( elf + sh[i].sh_offset );
    char        *str = elf + sh[sh[i].sh_link].sh_offset;
    int         n = sh[i].sh_size / sizeof( Elf32_Sym );

    m->syms = calloc( n, sizeof( symbol_t ) );
    m->count = 0;
    m->entry = 0;
    m->elf = elf;
    for ( j = 0; j < n; j++ ) {
        symbol_t *s = &m->syms[m->count];

        if ( ELF32_ST_BIND( sym[j].st_info ) == STB_LOCAL || sym[j].st_shndx == SHN_UNDEF ) {
            continue;
        }
        s->name = str + sym[j].st_name;
        s->addr = sym[j].st_value;
        s->size = sym[j].st_size;
        s->isOwn = sym[j].st_shndx != SHN_ABS;
        s->isFunc = s->isOwn && ELF32_ST_TYPE( sym[j].st_info ) == STT_FUNC;
        if ( !strcmp( s->name, "__SN_ENTRY_POINT" ) ) {
            m->entry = s->addr;
        }
        m->count++;
    }
    qsort( m->syms, m->count, sizeof( symbol_t ), CompareNames );
}

// a program of its own, not an overlay of WILDARMS.EXE
static int IsProgram( const char *name )
{
    return !strcmp( name, "main" ) || !strcmp( name, "boot" ) || !strcmp( name, "opening" );
}

// An overlay's file names main's functions as absolute symbols: mark those that are functions of main, so that
// they are linked natively. Functions of other overlays stay absolute: they are called in memory.
static void MarkMainFunctions( module_t *m, module_t *main )
{
    int i;

    for ( i = 0; i < m->count; i++ ) {
        symbol_t *s = &m->syms[i];

        if ( !s->isOwn ) {
            symbol_t *t = Find( main, s->name );

            s->isFunc = t && t->isFunc && t->addr == s->addr;
        }
    }
}

static char **psyqNames;
static int  psyqCount;

static int CompareStrings( const void *a, const void *b )
{
    return strcmp( *(char *const *)a, *(char *const *)b );
}

static void LoadPsyqNames( const char *path )
{
    char *p = ReadFile( path, NULL );

    psyqNames = malloc( sizeof( char * ) * 4096 );
    for ( p = strtok( p, " \n" ); p; p = strtok( NULL, " \n" ) ) {
        if ( psyqCount == 4096 ) {
            Die( "too many library names" );
        }
        psyqNames[psyqCount++] = p;
    }
    qsort( psyqNames, psyqCount, sizeof( char * ), CompareStrings );
}

static int IsPsyq( const char *name )
{
    return bsearch( &name, psyqNames, psyqCount, sizeof( char * ), CompareStrings ) != NULL;
}

// the native symbol of function name of module m
static const char *NativeName( module_t *m, symbol_t *s )
{
    static char buf[256];

    if ( IsPsyq( s->name ) ) {
        snprintf( buf, sizeof( buf ), "psx_%s", s->name );
    } else if ( !strcmp( m->name, "main" ) && strcmp( s->name, "main" ) ) {
        return s->name;
    } else {
        snprintf( buf, sizeof( buf ), "%s_%s", m->name, s->name );
    }
    return buf;
}

static void WriteNames( module_t *m )
{
    int i;

    for ( i = 0; i < psyqCount; i++ ) {
        printf( "%s%s %spsx_%s\n", lead, psyqNames[i], lead, psyqNames[i] );
    }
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

// where a module lives on the disc: file, offset of its first byte in memory in that file, load address
static void DiscPlace( const char *name, const char **file, unsigned *offset, unsigned *base )
{
    int n = atoi( name + strcspn( name, "0123456789" ) );

    if ( !strcmp( name, "main" ) ) {
        *file = "\\\\EXE\\\\WILDARMS.EXE", *offset = 0x800, *base = 0x80011420;
    } else if ( !strcmp( name, "boot" ) ) {
        *file = "\\\\EXE\\\\SCUS_946.08", *offset = 0x800, *base = 0x80011420;
    } else if ( !strcmp( name, "opening" ) ) {
        *file = "\\\\EXE\\\\OPENING.EXE", *offset = 0x800, *base = 0x80140000;
    } else if ( !strcmp( name, "ut0" ) ) {
        *file = "\\\\SYS\\\\UT0.OVR", *offset = 0, *base = 0x801B0000;
    } else if ( !strncmp( name, "cdef", 4 ) ) {
        *file = "\\\\BIN\\\\CDEF.BIN", *offset = n * 0x7000, *base = 0x8017C000;
    } else if ( !strncmp( name, "cdgd", 4 ) ) {
        *file = "\\\\BIN\\\\CDGD.BIN", *offset = n * 0x2D000, *base = 0x8017C000;
    } else if ( !strncmp( name, "cdstg", 5 ) ) {
        *file = "\\\\BIN\\\\CDSTG.BIN", *offset = n * 0x91000, *base = 0x8014F000;
    } else {
        Die( "unknown module %s", name );
    }
}

// the instruction at an address of the module
static unsigned Instruction( const module_t *m, unsigned addr )
{
    const Elf32_Ehdr    *eh = (const Elf32_Ehdr *)m->elf;
    const Elf32_Shdr    *sh = (const Elf32_Shdr *)( m->elf + eh->e_shoff );
    int                 i;

    for ( i = 0; i < eh->e_shnum; i++ ) {
        if ( sh[i].sh_type == SHT_PROGBITS && addr >= sh[i].sh_addr && addr + 4 <= sh[i].sh_addr + sh[i].sh_size ) {
            return *(const unsigned *)( m->elf + sh[i].sh_offset + ( addr - sh[i].sh_addr ) );
        }
    }
    Die( "%s has nothing at 0x%x", m->name, addr );
    return 0;
}

// A program's start-up code first clears its variables, from the address it loads into $v0 to the one in $v1, each with
// lui and addiu.
static void ClearedPart( const module_t *m, unsigned *from, unsigned *to )
{
    unsigned code[4], i;

    for ( i = 0; i < 4; i++ ) {
        code[i] = Instruction( m, m->entry + i * 4 );
    }
    if ( code[0] >> 16 != 0x3C02 || code[1] >> 16 != 0x2442 || code[2] >> 16 != 0x3C03 || code[3] >> 16 != 0x2463 ) {
        Die( "%s: this start-up code is unknown", m->name );
    }
    *from = ( code[0] << 16 ) + (short)code[1];
    *to = ( code[2] << 16 ) + (short)code[3];
}

/* ===== What a change on the disc would touch (port/sys/modcheck.c) ===== */

// Everything of a module that is not in this list is data that the port reads from the disc.
enum { RANGE_CODE = 1, RANGE_JUMPS, RANGE_FIXED };      // the same numbers as in port/sys/modules.h

// The libraries' own data: port/psyq/ is written anew and does not read it. But the kinds of echo it does (port/psyq/libsnd.c).
static const struct { const char *module; unsigned from, to; } libraryData[] = {
    { "main", 0x80020910, 0x80021390 }, { "main", 0x800cadf0, 0x800d2248 },
    { "main", 0x800d29c0, 0x800d29c8 }, { "boot", 0x8001922c, 0x80019b90 }, { "boot", 0x800326bc, 0x80034784 },
    { "opening", 0x8014298c, 0x8014339c }, { "opening", 0x8015f570, 0x801767b8 }
};

// Bytes without a name that are data all the same: the end of the opening's letters.
static const struct { const char *module; unsigned at; } namelessData[] = { { "opening", 0x80141e64 } };

typedef struct { unsigned from, to; int kind; } range_t;

#define MOST_RANGES 65536

static range_t  ranges[MOST_RANGES];
static int      rangeCount;
static unsigned moduleEnd;                              // the address behind what the file holds of it

static void AddRange( unsigned from, unsigned to, int kind )
{
    if ( rangeCount && ranges[rangeCount - 1].kind == kind && ranges[rangeCount - 1].to == from ) {
        ranges[rangeCount - 1].to = to;
        return;
    }
    if ( rangeCount == MOST_RANGES ) {
        Die( "too many ranges" );
    }
    ranges[rangeCount].from = from;
    ranges[rangeCount].to = to;
    ranges[rangeCount++].kind = kind;
}

static int CompareRanges( const void *a, const void *b )
{
    const range_t *x = a, *y = b;

    return x->from < y->from ? -1 : x->from > y->from;
}

static int IsNoName( const symbol_t *s )
{
    const char *end = strstr( s->name, ".NON_MATCHING" );

    return !s->isOwn || end || !strcmp( s->name, "gcc2_compiled." ) || !strcmp( s->name, "__gnu_compiled_c" );
}

// whether an address is within a function, behind its first instruction: what the tables of a switch hold
static int IsWithin( const module_t *m, unsigned addr )
{
    int low = 0, high = m->count;

    if ( addr % 4 ) {
        return 0;
    }
    while ( low < high ) {
        int mid = ( low + high ) / 2;

        if ( m->syms[mid].addr <= addr ) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    for ( ; low > 0; low-- ) {
        const symbol_t *s = &m->syms[low - 1];

        if ( s->isOwn && s->isFunc ) {
            return addr > s->addr && addr < s->addr + s->size;
        }
    }
    return 0;
}

// The symbols of m are in the order of their addresses. What has no name there is something the compiler has put into the program for
// itself: tables of a switch, texts within a function, first values of a function's own variables. The port has its own of those.
static void FindRanges( const module_t *m )
{
    const Elf32_Ehdr    *eh = (const Elf32_Ehdr *)m->elf;
    const Elf32_Shdr    *sh = (const Elf32_Shdr *)( m->elf + eh->e_shoff );
    const char          *names = m->elf + sh[eh->e_shstrndx].sh_offset;
    int                 i, j, k;

    rangeCount = moduleEnd = 0;
    for ( i = 0; i < eh->e_shnum; i++ ) {
        const char  *bytes = m->elf + sh[i].sh_offset;
        unsigned    from = sh[i].sh_addr, end = from + sh[i].sh_size, at = from;
        int         isCode = 0, isArray = 0;

        // what fills up a program's file lies behind its variables in the linker's list, and nowhere in memory
        if ( sh[i].sh_type != SHT_PROGBITS || !( sh[i].sh_flags & SHF_ALLOC ) || !strcmp( names + sh[i].sh_name, ".exe_padding" ) ) {
            continue;
        }
        moduleEnd = end > moduleEnd ? end : moduleEnd;
        for ( j = 0; j <= m->count; j++ ) {
            const symbol_t  *s = &m->syms[j];
            unsigned        next = j < m->count ? s->addr : end;

            if ( j < m->count && ( IsNoName( s ) || s->addr < from || s->addr >= end ) ) {
                continue;
            }
            // from "at" to "next" nothing has a name
            if ( next > at && isCode && ( j == m->count || s->isFunc ) ) {
                AddRange( at, next, RANGE_CODE );           // what fills up between two functions
            } else if ( next > at && at % 4 == 0 && !isArray ) {
                int isKnown = 0, any = 0;

                for ( k = 0; k < (int)( sizeof( namelessData ) / sizeof( namelessData[0] ) ); k++ ) {
                    isKnown |= !strcmp( namelessData[k].module, m->name ) && namelessData[k].at == at;
                }
                for ( unsigned b = at; b < next; b++ ) {
                    any |= bytes[b - from];
                }
                if ( any && !isKnown ) {
                    AddRange( at, next, RANGE_FIXED );
                }
            }
            if ( j == m->count ) {
                break;
            }
            if ( s->isFunc ) {
                unsigned stop = s->addr + s->size;

                if ( !s->size ) {
                    for ( k = j + 1; k < m->count && ( IsNoName( &m->syms[k] ) || m->syms[k].addr == s->addr ); k++ ) {
                    }
                    stop = k < m->count && m->syms[k].addr < end ? m->syms[k].addr : end;
                }
                if ( stop > at ) {
                    AddRange( s->addr > at ? s->addr : at, stop, RANGE_CODE );
                    at = stop;
                }
                isCode = 1;
                isArray = 0;
            } else if ( s->addr + s->size >= at ) {
                // one without a size goes on to the next name
                for ( k = j + 1; k < m->count && ( IsNoName( &m->syms[k] ) || m->syms[k].addr == s->addr ); k++ ) {
                }
                at = s->size ? s->addr + s->size : k < m->count && m->syms[k].addr < end ? m->syms[k].addr : end;
                isCode = 0;
                isArray = s->size == 1 || s->size == 2;     // the first of several
            }
        }
        // the tables of a switch, wherever they are
        for ( at = ( from + 3 ) & ~3, k = 0; at + 4 <= end; at += 4 ) {
            for ( ; k < rangeCount && ranges[k].to <= at; k++ ) {
            }
            const unsigned  *word = (const unsigned *)( bytes + ( at - from ) );

            // two at least: a single number of a table of the game's can look like one
            if ( IsWithin( m, *word ) && ( ( at >= from + 4 && IsWithin( m, word[-1] ) ) || ( at + 8 <= end && IsWithin( m, word[1] ) ) ) && !( k < rangeCount && ranges[k].kind == RANGE_CODE && ranges[k].from <= at ) ) {
                int l = k;

                if ( k < rangeCount && ranges[k].from <= at ) {     // out of one without a name
                    range_t whole = ranges[k];

                    memmove( &ranges[k + 1], &ranges[k], ( rangeCount - k ) * sizeof( ranges[0] ) );
                    rangeCount++;
                    ranges[k].to = at;
                    ranges[k + 1].from = at + 4;
                    ranges[k + 1].to = whole.to;
                    l = k + 1;
                }
                memmove( &ranges[l + 1], &ranges[l], ( rangeCount - l ) * sizeof( ranges[0] ) );
                rangeCount++;
                ranges[l].from = at;
                ranges[l].to = at + 4;
                ranges[l].kind = RANGE_JUMPS;
                if ( rangeCount > MOST_RANGES - 4 ) {
                    Die( "%s: too many ranges", m->name );
                }
            }
        }
    }
    for ( i = 0; i < (int)( sizeof( libraryData ) / sizeof( libraryData[0] ) ); i++ ) {
        if ( strcmp( libraryData[i].module, m->name ) ) {
            continue;
        }
        for ( j = k = 0; j < rangeCount; j++ ) {
            if ( ranges[j].from < libraryData[i].from || ranges[j].from >= libraryData[i].to ) {
                ranges[k++] = ranges[j];
            }
        }
        rangeCount = k;
        ranges[rangeCount].from = libraryData[i].from;
        ranges[rangeCount].to = libraryData[i].to;
        ranges[rangeCount++].kind = RANGE_FIXED;
    }
    for ( j = k = 0; j < rangeCount; j++ ) {
        if ( ranges[j].to > ranges[j].from ) {
            ranges[k++] = ranges[j];
        }
    }
    qsort( ranges, k, sizeof( ranges[0] ), CompareRanges );
    for ( j = rangeCount = 0; j < k; j++ ) {
        AddRange( ranges[j].from, ranges[j].to, ranges[j].kind );       // joins what is one behind the other
    }
}

static void WriteTable( module_t *main, int count, char **names )
{
    const char  *table = windows ? ".section .rdata,\"dr\"" : ".section .rodata";
    const char  *texts = windows ? ".section .rdata$texts,\"dr\"" : ".section .rodata.str";
    int         i, j;
    unsigned    entry[count], clearFrom[count], clearTo[count];

    printf( "# made by port/tools/modtool.c: the functions of every module and their native versions\n" );
    printf( "\t%s\n", table );
    for ( i = 0; i < count; i++ ) {
        module_t m;

        LoadModule( &m, names[i] );
        entry[i] = clearFrom[i] = clearTo[i] = 0;
        if ( IsProgram( names[i] ) ) {
            entry[i] = m.entry;
            ClearedPart( &m, &clearFrom[i], &clearTo[i] );
        } else {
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
        FindRanges( &m );
        for ( j = 0; j < rangeCount; j++ ) {
            printf( "\t.long 0x%x, 0x%x, %d\n", ranges[j].from, ranges[j].to, ranges[j].kind );
        }
        printf( "\t.long 0x%x, 0, 0\n", moduleEnd );
        free( m.syms );
    }
    printf( "\t.globl %sportModules\n%sportModules:\n", lead, lead );
    for ( i = 0; i < count; i++ ) {
        const char  *file;
        unsigned    offset, base;

        DiscPlace( names[i], &file, &offset, &base );
        printf( "\t.long 1f, 2f, 0x%x, 0x%x, %s_functions, 0x%x, 0x%x, 0x%x, %s_ranges\n\t%s\n"
                "1:\t.string \"%s\"\n2:\t.string \"%s;1\"\n\t%s\n", offset, base, names[i], entry[i],
                clearFrom[i], clearTo[i], names[i], texts, names[i], file, table );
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
    if ( argc >= 4 && !strcmp( argv[1], "names" ) ) {
        LoadPsyqNames( argv[2] );
        LoadModule( &m, argv[3] );
        WriteNames( &m );
    } else if ( argc >= 5 && !strcmp( argv[1], "asm" ) ) {
        LoadModule( &m, argv[2] );
        if ( !IsProgram( argv[2] ) ) {
            LoadModule( &mainModule, "main" );
            MarkMainFunctions( &m, &mainModule );
        }
        RewriteAsm( &m, argv[3], argv[4], argc > 5 ? argv[5] : NULL );
    } else if ( argc >= 4 && !strcmp( argv[1], "table" ) ) {
        LoadPsyqNames( argv[2] );
        LoadModule( &mainModule, "main" );
        WriteTable( &mainModule, argc - 3, argv + 3 );
    } else if ( argc >= 4 && !strcmp( argv[1], "states" ) ) {
        return CheckStates( argv[2], argc - 3, argv + 3 );
    } else {
        Die( "usage: [-w] names|asm|table|states ..." );
    }
    return 0;
}
