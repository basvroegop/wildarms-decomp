// makenames.c -- writes port/names.txt from the finished matching build: what the port has to know of where everything lies in the console's memory
//
//   makenames <library names> <module>...  > port/names.txt        (make -C port names; make -C port check-names compares)
//
// The list has names, addresses, sizes and the paths of source files: nothing of what the game holds at those addresses. With it the port can be
// built without the matching build, which needs the disc, the old compiler and the assembly.
//
// The symbols come from build/<module>.elf, the source files from build/<module>.ld. What in a program is code or a compiler's own table takes a look
// at its bytes; only from where to where goes into the list.
#include <ctype.h>
#include <elf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbols.h"

static const char   *elf;                               // the file of the module at hand

/* ===== What the build says of a module ===== */

// Names that the linker script or the tools have made, and tables of a switch: nothing in the port's C can speak of those.
static int IsForUs( const char *name )
{
    static const char   *ends[] = { "_SIZE", "_START", "_END", "_VRAM" }, *begins[] = { "_binary_", "__gnu_compiled", "jtbl_" };
    size_t              i, n = strlen( name );

    if ( strchr( name, '.' ) || !strcmp( name, "_gp" ) ) {
        return 0;
    }
    for ( i = 0; i < sizeof( ends ) / sizeof( ends[0] ); i++ ) {
        if ( n > strlen( ends[i] ) && !strcmp( name + n - strlen( ends[i] ), ends[i] ) ) {
            return 0;
        }
    }
    for ( i = 0; i < sizeof( begins ) / sizeof( begins[0] ); i++ ) {
        if ( !strncmp( name, begins[i], strlen( begins[i] ) ) ) {
            return 0;
        }
    }
    return 1;
}

// the global symbols of build/<name>.elf, in the order of their addresses
static void LoadElf( module_t *m, const char *name )
{
    char        path[64];
    const Elf32_Ehdr    *eh;
    const Elf32_Shdr    *sh;
    int         i, j;

    memset( m, 0, sizeof( *m ) );
    snprintf( m->name, sizeof( m->name ), "%s", name );
    snprintf( path, sizeof( path ), "build/%s.elf", name );
    elf = ReadFile( path, NULL );
    eh = (const Elf32_Ehdr *)elf;
    sh = (const Elf32_Shdr *)( elf + eh->e_shoff );
    for ( i = 0; i < eh->e_shnum && sh[i].sh_type != SHT_SYMTAB; i++ ) {
    }
    if ( i == eh->e_shnum ) {
        Die( "%s has no symbols", path );
    }
    const Elf32_Sym     *sym = (const Elf32_Sym *)( elf + sh[i].sh_offset );
    const char  *str = elf + sh[sh[i].sh_link].sh_offset;
    int         n = sh[i].sh_size / sizeof( Elf32_Sym );

    m->syms = calloc( n, sizeof( symbol_t ) );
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
    qsort( m->syms, m->count, sizeof( symbol_t ), CompareAddrs );
}

// the instruction at an address of the module
static unsigned Instruction( const module_t *m, unsigned addr )
{
    const Elf32_Ehdr    *eh = (const Elf32_Ehdr *)elf;
    const Elf32_Shdr    *sh = (const Elf32_Shdr *)( elf + eh->e_shoff );
    int                 i;

    for ( i = 0; i < eh->e_shnum; i++ ) {
        if ( sh[i].sh_type == SHT_PROGBITS && addr >= sh[i].sh_addr && addr + 4 <= sh[i].sh_addr + sh[i].sh_size ) {
            return *(const unsigned *)( elf + sh[i].sh_offset + ( addr - sh[i].sh_addr ) );
        }
    }
    Die( "%s has nothing at 0x%x", m->name, addr );
    return 0;
}

// A program's start-up code first clears its variables, from the address it loads into $v0 to the one in $v1, each with
// lui and addiu.
static void FindCleared( module_t *m )
{
    unsigned code[4], i;

    for ( i = 0; i < 4; i++ ) {
        code[i] = Instruction( m, m->entry + i * 4 );
    }
    if ( code[0] >> 16 != 0x3C02 || code[1] >> 16 != 0x2442 || code[2] >> 16 != 0x3C03 || code[3] >> 16 != 0x2463 ) {
        Die( "%s: this start-up code is unknown", m->name );
    }
    m->clearFrom = ( code[0] << 16 ) + (short)code[1];
    m->clearTo = ( code[2] << 16 ) + (short)code[3];
}

/* ===== What a change on the disc would touch (port/sys/modcheck.c) ===== */

// The libraries' own data: port/psyq/ is written anew and does not read it. But the kinds of echo it does (port/psyq/libsnd.c).
static const struct { const char *module; unsigned from, to; } libraryData[] = {
    { "main", 0x80020910, 0x80021390 }, { "main", 0x800cadf0, 0x800d2248 },
    { "main", 0x800d29c0, 0x800d29c8 }, { "boot", 0x8001922c, 0x80019b90 }, { "boot", 0x800326bc, 0x80034784 },
    { "opening", 0x8014298c, 0x8014339c }, { "opening", 0x8015f570, 0x801767b8 }
};

// Bytes without a name that are data all the same: the end of the opening's letters.
static const struct { const char *module; unsigned at; } namelessData[] = { { "opening", 0x80141e64 } };

#define MOST_RANGES 65536

static range_t  ranges[MOST_RANGES];
static int      rangeCount;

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
static void FindRanges( module_t *m )
{
    const Elf32_Ehdr    *eh = (const Elf32_Ehdr *)elf;
    const Elf32_Shdr    *sh = (const Elf32_Shdr *)( elf + eh->e_shoff );
    const char          *names = elf + sh[eh->e_shstrndx].sh_offset;
    int                 i, j, k;

    rangeCount = m->end = 0;
    for ( i = 0; i < eh->e_shnum; i++ ) {
        const char  *bytes = elf + sh[i].sh_offset;
        unsigned    from = sh[i].sh_addr, end = from + sh[i].sh_size, at = from;
        int         isCode = 0, isArray = 0;

        // what fills up a program's file lies behind its variables in the linker's list, and nowhere in memory
        if ( sh[i].sh_type != SHT_PROGBITS || !( sh[i].sh_flags & SHF_ALLOC ) || !strcmp( names + sh[i].sh_name, ".exe_padding" ) ) {
            continue;
        }
        m->end = end > m->end ? end : m->end;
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
    m->ranges = malloc( rangeCount * sizeof( range_t ) );
    memcpy( m->ranges, ranges, rangeCount * sizeof( range_t ) );
    m->rangeCount = rangeCount;
}

/* ===== The list ===== */

static const char head[] =
    "# names.txt -- where everything of the game lies in the console's memory, for the build of the port (port/README.md, \"Build and run\")\n"
    "#\n"
    "# Made from the finished matching build by \"make -C port names\"; do not edit it. It holds names, addresses, sizes (all numbers in base 16)\n"
    "# and the paths of source files, and nothing of what the game has at those addresses. One thing a line:\n"
    "#\n"
    "#   library NAME           a function of the PsyQ libraries, in any of the programs\n"
    "#   overlays               what every overlay knows of WILDARMS.EXE beside the names there with a capital F, V or A\n"
    "#   module NAME            a program (boot, opening, main) or an overlay: its own lines follow, up to the next module\n"
    "#   source FILE            one of its C files\n"
    "#   entry ADDRESS          where the start-up code of a program or a map program is\n"
    "#   clears FROM TO         the variables which that code clears\n"
    "#   end ADDRESS            the address behind what the file on the disc holds\n"
    "#   f ADDRESS SIZE NAME    a function\n"
    "#   v ADDRESS SIZE NAME    a variable or a table; size 0: not known\n"
    "#   a ADDRESS NAME         a name for a place that lies in something else, or in another module\n"
    "#   code FROM TO           what is no data that the port reads: machine code,\n"
    "#   jumps FROM TO              the tables of a switch,\n"
    "#   fixed FROM TO              the libraries' own data, and what the compiler put there for itself: texts and first values within a function\n";

static symbol_t *FindByName( const module_t *m, const char *name )
{
    int i;

    for ( i = 0; i < m->count; i++ ) {
        if ( !strcmp( m->syms[i].name, name ) ) {
            return &m->syms[i];
        }
    }
    return NULL;
}

typedef struct { const char *name; unsigned addr; int count; } outside_t;

static outside_t    *outside;                               // the names of places elsewhere that the overlays have
static int          outsideCount;

static int CompareOutside( const void *a, const void *b )
{
    const outside_t *x = a, *y = b;
    int             order = strcmp( x->name, y->name );

    return order ? order : x->addr < y->addr ? -1 : x->addr > y->addr;
}

static outside_t *FindOutside( const symbol_t *s )
{
    outside_t key = { .name = s->name, .addr = s->addr };

    return bsearch( &key, outside, outsideCount, sizeof( outside_t ), CompareOutside );
}

// Which names every overlay has: all of them are gone through once, and equal ones counted.
static void CountOutside( const module_t *modules, int count )
{
    int i, k, most = 0, n = 0;

    for ( i = 0; i < count; i++ ) {
        most += modules[i].count;
    }
    outside = malloc( most * sizeof( outside_t ) );
    for ( i = 0; i < count; i++ ) {
        for ( k = 0; k < modules[i].count && !IsProgram( modules[i].name ); k++ ) {
            const symbol_t *s = &modules[i].syms[k];

            if ( !s->isOwn && IsForUs( s->name ) ) {
                outside[n++] = (outside_t){ s->name, s->addr, 1 };
            }
        }
    }
    qsort( outside, n, sizeof( outside_t ), CompareOutside );
    for ( i = 0; i < n; i++ ) {
        if ( outsideCount && !CompareOutside( &outside[outsideCount - 1], &outside[i] ) ) {
            outside[outsideCount - 1].count++;
        } else {
            outside[outsideCount++] = outside[i];
        }
    }
}

static void WriteSources( const char *module )
{
    char    path[64], from[64], *text, *at, *files[512];
    int     count = 0, i;

    snprintf( path, sizeof( path ), "build/%s.ld", module );
    snprintf( from, sizeof( from ), "build/%s/src/", module );
    text = ReadFile( path, NULL );
    for ( at = strstr( text, from ); at; at = strstr( at, from ) ) {
        char *end = at + strcspn( at, "(" );

        if ( count == 512 || end - at < 2 || strncmp( end - 2, ".o", 2 ) ) {
            Die( "%s: what is %.*s?", path, (int)( end - at ), at );
        }
        end[-1] = 'c';
        *end = 0;
        files[count++] = at + strlen( from ) - 4;
        at = end + 1;
    }
    qsort( files, count, sizeof( char * ), CompareStrings );
    for ( i = 0; i < count; i++ ) {
        if ( !i || strcmp( files[i], files[i - 1] ) ) {
            printf( "source %s\n", files[i] );
        }
    }
    free( text );
}

static void WriteModule( const module_t *m, const module_t *main, int overlays )
{
    int i;

    printf( "module %s\n", m->name );
    WriteSources( m->name );
    if ( m->entry ) {
        printf( "entry %x\n", m->entry );
    }
    if ( IsProgram( m->name ) ) {
        printf( "clears %x %x\n", m->clearFrom, m->clearTo );
    }
    printf( "end %x\n", m->end );
    for ( i = 0; i < m->count; i++ ) {
        const symbol_t  *s = &m->syms[i];
        const outside_t *o = FindOutside( s );
        int             isInAll = o && o->count == overlays;
        char            kind = !s->isOwn ? 'a' : s->isFunc ? 'f' : 'v';

        if ( !IsForUs( s->name ) || ( isInAll && !s->isOwn && !IsProgram( m->name ) ) ) {
            continue;
        }
        if ( isInAll && m == main ) {
            kind = toupper( kind );
        }
        if ( s->isOwn ) {
            printf( "%c %x %x %s\n", kind, s->addr, s->size, s->name );
        } else {
            printf( "%c %x %s\n", kind, s->addr, s->name );
        }
    }
    for ( i = 0; i < m->rangeCount; i++ ) {
        printf( "%s %x %x\n", rangeKinds[m->ranges[i].kind], m->ranges[i].from, m->ranges[i].to );
    }
}

int main( int argc, char **argv )
{
    module_t    *modules, *main = NULL;
    int         count = argc - 2, overlays = 0, i;
    char        *name;

    if ( argc < 3 ) {
        Die( "usage: makenames <library names> <module>..." );
    }
    modules = calloc( count, sizeof( module_t ) );
    for ( i = 0; i < count; i++ ) {
        LoadElf( &modules[i], argv[i + 2] );
        if ( IsProgram( modules[i].name ) ) {
            FindCleared( &modules[i] );
        } else {
            overlays++;
        }
        FindRanges( &modules[i] );
        if ( !strcmp( modules[i].name, "main" ) ) {
            main = &modules[i];
        }
    }
    if ( !main ) {
        Die( "main has to be among the modules" );
    }
    CountOutside( modules, count );

    printf( "%s", head );
    for ( name = strtok( ReadFile( argv[1], NULL ), "\n" ); name; name = strtok( NULL, "\n" ) ) {
        printf( "library %s\n", name );
    }
    printf( "overlays\n" );
    for ( i = 0; i < outsideCount; i++ ) {
        symbol_t *s = FindByName( main, outside[i].name );

        if ( outside[i].count == overlays && !( s && s->addr == outside[i].addr ) ) {
            printf( "a %x %s\n", outside[i].addr, outside[i].name );
        }
    }
    for ( i = 0; i < count; i++ ) {
        WriteModule( &modules[i], main, overlays );
    }
    return 0;
}
