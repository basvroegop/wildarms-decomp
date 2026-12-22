// E420.h -- what cdstg030's map unit defines (src/cdstg030/E420.c; placeholder names, R7)

#ifndef CDSTG030_E420_H
#define CDSTG030_E420_H

#include "cdstg/cdstg.h"

s32  func_8015D550( s32 kind );
void func_8015D420( void );
void func_8015D5AC( s32 n );
void func_8015D678( progRec_t *rec );
void func_8015D48C( void );
void func_8015D4CC( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG030_E420_H */
