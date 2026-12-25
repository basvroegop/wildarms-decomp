// symbols.c -- reads port/names.txt: the names, addresses and sizes of each program and overlay, and what in it is no data; and knows its place on the disc
//
// For modtool.c, which makes the 32-bit program, and wasmtool.c, which makes the 64-bit one. makenames.c writes the list.
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbols.h"

const char *const rangeKinds[] = { "", "code", "jumps", "fixed" };

char **psyqNames;
int  psyqCount;

void Die( const char *fmt, ... )
{
    va_list ap;

    va_start( ap, fmt );
    fprintf( stderr, "port/tools: " );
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

int CompareStrings( const void *a, const void *b )
{
    return strcmp( *(char *const *)a, *(char *const *)b );
}

/* ===== The list ===== */

#define MOST_MODULES    200

static module_t known[MOST_MODULES];                // each with what is between its line "module" and the next one
static int      knownCount;
static module_t forOverlays;                        // the names that every overlay knows

static symbol_t *AddSymbol( module_t *m )
{
    if ( m->count % 1024 == 0 ) {
        m->syms = realloc( m->syms, ( m->count + 1024 ) * sizeof( symbol_t ) );
    }
    memset( &m->syms[m->count], 0, sizeof( symbol_t ) );
    return &m->syms[m->count++];
}

static void AddRange( module_t *m, unsigned from, unsigned to, int kind )
{
    if ( m->rangeCount % 256 == 0 ) {
        m->ranges = realloc( m->ranges, ( m->rangeCount + 256 ) * sizeof( range_t ) );
    }
    m->ranges[m->rangeCount++] = (range_t){ from, to, kind };
}

// the numbers of a line, in base 16; gives what is behind them
static char *TakeNumbers( char *line, int count, unsigned *to )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        char *end;

        to[i] = strtoul( line, &end, 16 );
        if ( end == line ) {
            Die( "%s: a number is missing before \"%s\"", NAMES_FILE, line );
        }
        line = end + ( *end == ' ' );
    }
    return line;
}

// Reads the whole list. Its form is explained at its top (makenames.c writes it).
static void ReadList( void )
{
    char                *line, *next, *text = ReadFile( NAMES_FILE, NULL );
    module_t            *m = NULL;

    // Not with strtok: that of the C library that zig puts into Setup's tools looks through the whole rest of the text for each line.
    for ( line = text; *line; line = next ) {
        char        *space, *rest;
        unsigned    n[3];
        int         i;

        next = line;
        while ( *next && *next != '\n' ) {
            next++;
        }
        if ( *next ) {
            *next++ = 0;
        }
        line[strcspn( line, "\r" )] = 0;
        space = strchr( line, ' ' );
        rest = space ? space + 1 : line + strlen( line );
        if ( *line == '#' || !*line ) {
            continue;
        }
        if ( space ) {
            *space = 0;
        }
        if ( !strcmp( line, "library" ) ) {
            if ( psyqCount % 1024 == 0 ) {
                psyqNames = realloc( psyqNames, ( psyqCount + 1024 ) * sizeof( char * ) );
            }
            psyqNames[psyqCount++] = rest;
        } else if ( !strcmp( line, "overlays" ) ) {
            m = &forOverlays;
        } else if ( !strcmp( line, "module" ) ) {
            if ( knownCount == MOST_MODULES ) {
                Die( "%s: too many modules", NAMES_FILE );
            }
            m = &known[knownCount++];
            snprintf( m->name, sizeof( m->name ), "%s", rest );
        } else if ( !m ) {
            Die( "%s: \"%s\" belongs to no module", NAMES_FILE, line );
        } else if ( !strcmp( line, "source" ) ) {
            continue;                                       // for the makefiles
        } else if ( !strcmp( line, "entry" ) ) {
            TakeNumbers( rest, 1, &m->entry );
        } else if ( !strcmp( line, "clears" ) ) {
            TakeNumbers( rest, 2, n );
            m->clearFrom = n[0];
            m->clearTo = n[1];
        } else if ( !strcmp( line, "end" ) ) {
            TakeNumbers( rest, 1, &m->end );
        } else if ( line[1] == 0 && strchr( "fvaFVA", *line ) ) {
            char        kind = tolower( *line );
            const char  *name = TakeNumbers( rest, kind == 'a' ? 1 : 2, n );
            symbol_t    *s = AddSymbol( m );

            s->name = name;
            s->addr = n[0];
            s->size = kind == 'a' ? 0 : n[1];
            s->isOwn = kind != 'a';
            s->isFunc = kind == 'f';
            if ( *line != kind ) {                          // every overlay knows it as well
                s = AddSymbol( &forOverlays );
                s->name = name;
                s->addr = n[0];
            }
        } else {
            for ( i = 1; i < 4 && strcmp( rangeKinds[i], line ); i++ ) {
            }
            if ( i == 4 ) {
                Die( "%s: what is \"%s\"?", NAMES_FILE, line );
            }
            TakeNumbers( rest, 2, n );
            AddRange( m, n[0], n[1], i );
        }
    }
    qsort( psyqNames, psyqCount, sizeof( char * ), CompareStrings );
}

static void NeedList( void )
{
    if ( !knownCount ) {
        ReadList();
    }
}

void LoadModule( module_t *m, const char *name )
{
    int i, more;

    NeedList();
    for ( i = 0; i < knownCount && strcmp( known[i].name, name ); i++ ) {
    }
    if ( i == knownCount ) {
        Die( "%s has no module %s", NAMES_FILE, name );
    }
    *m = known[i];
    more = IsProgram( name ) ? 0 : forOverlays.count;
    m->syms = malloc( ( m->count + more ) * sizeof( symbol_t ) );
    memcpy( m->syms, known[i].syms, m->count * sizeof( symbol_t ) );
    memcpy( m->syms + m->count, forOverlays.syms, more * sizeof( symbol_t ) );
    m->count += more;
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

int IsPsyq( const char *name )
{
    NeedList();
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
