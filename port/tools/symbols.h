// symbols.h -- the names, addresses and sizes of the programs and overlays (port/names.txt), for the tools that build the port (symbols.c)
#ifndef TOOLS_SYMBOLS_H
#define TOOLS_SYMBOLS_H

#include <stddef.h>

#define NAMES_FILE "port/names.txt"

typedef struct {
    const char *name;
    unsigned    addr;
    unsigned    size;
    int         isFunc;     // a function defined by this module or, for an overlay, by main
    int         isOwn;      // defined in this module (not an absolute symbol)
    int         used;
} symbol_t;

// Everything of a module that is not in one of these is data that the port reads from the disc.
enum { RANGE_CODE = 1, RANGE_JUMPS, RANGE_FIXED };                  // the same numbers as in port/sys/modules.h
extern const char *const rangeKinds[];                              // what they are called in the list

typedef struct { unsigned from, to; int kind; } range_t;

typedef struct {
    char        name[16];
    symbol_t    *syms;
    int         count;
    unsigned    entry;              // where the start-up code of a program or a map program is, or 0
    unsigned    clearFrom, clearTo; // the variables that a program's clears
    range_t     *ranges;            // in the order of their addresses
    int         rangeCount;
    unsigned    end;                // the address behind what the file on the disc holds of it
} module_t;

void Die( const char *fmt, ... ) __attribute__(( noreturn, format( printf, 1, 2 ) ));
char *ReadFile( const char *path, size_t *size );                   // with a 0 behind it; size may be NULL

void LoadModule( module_t *m, const char *name );                   // everything of it, the symbols in the order of their names
symbol_t *Find( module_t *m, const char *name );                    // NULL: it has none of that name
int  CompareAddrs( const void *a, const void *b );                  // for qsort, of symbol_t
int  CompareStrings( const void *a, const void *b );                // and of char *
int  IsProgram( const char *name );                                 // one of its own, not an overlay of WILDARMS.EXE
void MarkMainFunctions( module_t *m, module_t *main );              // in an overlay: which of its names are functions of main

extern char **psyqNames;                                            // the functions of the PsyQ libraries, in order
extern int  psyqCount;                                              // (once a module has been loaded)
int  IsPsyq( const char *name );
const char *NativeName( module_t *m, symbol_t *s );                 // what the port calls a function

// Where a module lives on the disc: the file, the offset of its first byte in it, and the address of that byte.
void DiscPlace( const char *name, const char **file, unsigned *offset, unsigned *base );

#endif
