// ED7C.h -- what cdstg033's map unit defines (src/cdstg033/ED7C.c; placeholder names, R7)

#ifndef CDSTG033_ED7C_H
#define CDSTG033_ED7C_H

#include "cdstg/cdstg.h"

s32  func_8015DEAC( s32 kind );
void func_8015DD7C( void );
void func_8015DF08( s32 n );
void func_8015DFD4( progRec_t *rec );
void func_8015DDE8( void );
void func_8015DE28( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG033_ED7C_H */
