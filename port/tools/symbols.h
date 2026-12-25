// symbols.h -- the programs and overlays of the matching build, for the tools that build the port (symbols.c)
#ifndef TOOLS_SYMBOLS_H
#define TOOLS_SYMBOLS_H

#include <stddef.h>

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

void Die( const char *fmt, ... ) __attribute__(( noreturn, format( printf, 1, 2 ) ));
char *ReadFile( const char *path, size_t *size );                   // with a 0 behind it; size may be NULL

void LoadModule( module_t *m, const char *name );                   // the global symbols of build/<name>.elf, in the order of their names
symbol_t *Find( module_t *m, const char *name );                    // NULL: it has none of that name
int  CompareAddrs( const void *a, const void *b );                  // for qsort, of symbol_t
int  CompareStrings( const void *a, const void *b );                // and of char *
int  IsProgram( const char *name );                                 // one of its own, not an overlay of WILDARMS.EXE
void MarkMainFunctions( module_t *m, module_t *main );              // in an overlay: which of its names are functions of main

extern char **psyqNames;                                            // the functions of the PsyQ libraries, in order
extern int  psyqCount;
void LoadPsyqNames( const char *path );
int  IsPsyq( const char *name );
const char *NativeName( module_t *m, symbol_t *s );                 // what the port calls a function

// Where a module lives on the disc: the file, the offset of its first byte in it, and the address of that byte.
void DiscPlace( const char *name, const char **file, unsigned *offset, unsigned *base );
// The variables that a program's start-up code clears.
void ClearedPart( const module_t *m, unsigned *from, unsigned *to );

// Everything of a module that is not in this list is data that the port reads from the disc.
enum { RANGE_CODE = 1, RANGE_JUMPS, RANGE_FIXED };                  // the same numbers as in port/sys/modules.h

typedef struct { unsigned from, to; int kind; } range_t;

#define MOST_RANGES 65536

extern range_t  ranges[MOST_RANGES];
extern int      rangeCount;
extern unsigned moduleEnd;                                          // the address behind what the file holds of it
void FindRanges( const module_t *m );                               // m's symbols have to be in the order of their addresses

#endif
