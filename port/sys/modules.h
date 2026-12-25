// modules.h -- what lies where in the programs and overlays of the disc, for who changes something there (modules.c, modcheck.c)
#ifndef SYS_MODULES_H
#define SYS_MODULES_H

// What is not in the list of a module is data that the port reads from the disc.
enum {
    RANGE_CODE = 1,                             // machine code: the port has its own (port/tools/modtool.c writes these numbers)
    RANGE_JUMPS,                                // the tables of a switch: a part of the code
    RANGE_FIXED                                 // texts and numbers that the port has compiled in, and data of the libraries
};

typedef struct {
    unsigned    from, to;                       // addresses
    int         kind;                           // 0 ends the list, and "from" is the end of the module
} moduleRange_t;

typedef struct {
    const char          *name, *file;
    unsigned            offset, base, end;      // it begins there in the file, and has these addresses
    int                 isProgram;              // not an overlay: its file has a header
    const moduleRange_t *ranges;                // in the order of their addresses
} modulePlace_t;

int  Module_Place( int number, modulePlace_t *to );                     // 0 after the last
int  Module_IsStart( int number, unsigned addr );                       // whether a function that this module can call begins there
const char *Module_FunctionNear( int number, unsigned addr );           // the one at an address or before it

#endif
