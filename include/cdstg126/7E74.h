// 7E74.h -- what cdstg126's map unit defines (src/cdstg126/7E74.c; placeholder names, R7)

#ifndef CDSTG126_7E74_H
#define CDSTG126_7E74_H

#include "cdstg/cdstg.h"

s32  func_80156E74( s32 kind );
void func_80157658( void );
void func_80156ED0( s32 n );
void func_80156F18( void );
void func_801573C8( s32 id );
void func_801574DC( s32 id );
void func_80156FA4( s32 n );
void func_80157088( progRec_t *rec );
void func_801571F4( s32 n );
void func_801572B0( progRec_t *rec );
void func_80157410( progRec_t *rec );
void func_80157524( progRec_t *rec );
void func_801575EC( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG126_7E74_H */
