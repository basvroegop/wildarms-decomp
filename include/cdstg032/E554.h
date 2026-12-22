// E554.h -- what cdstg032's map unit defines (src/cdstg032/E554.c; placeholder names, R7)

#ifndef CDSTG032_E554_H
#define CDSTG032_E554_H

#include "cdstg/cdstg.h"

s32  func_8015D684( s32 kind );
void func_8015D554( void );
void func_8015D6E0( s32 n );
void func_8015D7AC( progRec_t *rec );
void func_8015D5C0( void );
void func_8015D600( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG032_E554_H */
