// E420.h -- what cdstg030's map unit defines (src/cdstg030/E420.c; placeholder names, R7)

#ifndef CDSTG030_E420_H
#define CDSTG030_E420_H

#include "cdstg/cdstg.h"

s32  func_8015D550( s32 kind );
void func_8015D420( void );
void func_8015D5AC( s32 n );
void func_8015D678( unk800D2D38_t *rec );
void func_8015D48C( void );
void func_8015D4CC( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015DA74[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015DAB0[32]; // the records main runs the program for

#endif /* CDSTG030_E420_H */
