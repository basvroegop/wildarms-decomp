// D5E8.h -- what cdstg031's map unit defines (src/cdstg031/D5E8.c; placeholder names, R7)

#ifndef CDSTG031_D5E8_H
#define CDSTG031_D5E8_H

#include "cdstg/cdstg.h"

s32  func_8015C718( s32 kind );
void func_8015C5E8( void );
void func_8015C774( s32 n );
void func_8015C840( progRec_t *rec );
void func_8015C654( void );
void func_8015C694( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG031_D5E8_H */
