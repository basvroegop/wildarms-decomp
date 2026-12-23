// mips.h -- mips.c, for the tests that run the original's functions
#ifndef PORT_MIPS_H
#define PORT_MIPS_H

typedef struct {
    // where the memory at an address outside the console's is; store: it is about to be written
    void    *(*place)( unsigned addr, int size, int store );
    // before a function that is called, or NULL: 1 when the test has done it itself; r[2] is what it returns
    int     (*call)( unsigned addr, unsigned r[32] );
} mipsHooks_t;

int      Mips_Load( const char *module );       // reads a program, "main" or "opening"; 0 when it is not there
unsigned Mips_Run( unsigned pc, const unsigned *args, int count, const mipsHooks_t *hooks );   // returns $v0

#endif
