// symbols.c -- what the matching build says of each program and overlay: its symbols, its place on the disc, and what in it is no data
//
// For modtool.c, which makes the 32-bit program, and wasmtool.c, which makes the 64-bit one.
#include <elf.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbols.h"

void Die( const char *fmt, ... )
{
    va_list ap;

    va_start( ap, fmt );
    fprintf( stderr, "modtool: " );
    vfprintf( stderr, fmt, ap );
    fprintf( stderr, "\n" );
    va_end( ap );
    exit( 1 );
}

char *ReadFile( const char *path, size_t *size )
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

int CompareAddrs( const void *a, const void *b )
{
    const symbol_t *x = a, *y = b;

    return x->addr < y->addr ? -1 : x->addr > y->addr ? 1 : strcmp( x->name, y->name );
}

symbol_t *Find( module_t *m, const char *name )
{
    symbol_t key = { .name = name };

    return bsearch( &key, m->syms, m->count, sizeof( symbol_t ), CompareNames );
}

// the global symbols of build/<name>.elf
void LoadModule( module_t *m, const char *name )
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
int IsProgram( const char *name )
{
    return !strcmp( name, "main" ) || !strcmp( name, "boot" ) || !strcmp( name, "opening" );
}

// An overlay's file names main's functions as absolute symbols: mark those that are functions of main, so that
// they are linked natively. Functions of other overlays stay absolute: they are called in memory.
void MarkMainFunctions( module_t *m, module_t *main )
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

char **psyqNames;
int  psyqCount;

int CompareStrings( const void *a, const void *b )
{
    return strcmp( *(char *const *)a, *(char *const *)b );
}

void LoadPsyqNames( const char *path )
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

int IsPsyq( const char *name )
{
    return bsearch( &name, psyqNames, psyqCount, sizeof( char * ), CompareStrings ) != NULL;
}

// the native symbol of function name of module m
const char *NativeName( module_t *m, symbol_t *s )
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

// where a module lives on the disc: file, offset of its first byte in memory in that file, load address
void DiscPlace( const char *name, const char **file, unsigned *offset, unsigned *base )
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
void ClearedPart( const module_t *m, unsigned *from, unsigned *to )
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

// The libraries' own data: port/psyq/ is written anew and does not read it. But the kinds of echo it does (port/psyq/libsnd.c).
static const struct { const char *module; unsigned from, to; } libraryData[] = {
    { "main", 0x80020910, 0x80021390 }, { "main", 0x800cadf0, 0x800d2248 },
    { "main", 0x800d29c0, 0x800d29c8 }, { "boot", 0x8001922c, 0x80019b90 }, { "boot", 0x800326bc, 0x80034784 },
    { "opening", 0x8014298c, 0x8014339c }, { "opening", 0x8015f570, 0x801767b8 }
};

// Bytes without a name that are data all the same: the end of the opening's letters.
static const struct { const char *module; unsigned at; } namelessData[] = { { "opening", 0x80141e64 } };

range_t  ranges[MOST_RANGES];
int      rangeCount;
unsigned moduleEnd;                              // the address behind what the file holds of it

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
void FindRanges( const module_t *m )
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
