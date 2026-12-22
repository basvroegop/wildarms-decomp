// D62C.h -- what cdstg019's map unit defines (src/cdstg019/D62C.c; placeholder names, R7)

#ifndef CDSTG019_D62C_H
#define CDSTG019_D62C_H

#include "cdstg/cdstg.h"

s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartOrbiters( s32 n );
void Map_StepOrbiters( progRec_t *rec );
void Map_StartTwinkles( s32 n );
void Map_StepTwinkles( progRec_t *rec );
void Map_StepTrail( progRec_t *rec );
void func_8015C684( void );
void func_8015D0E8( s32 n );
void func_8015D1CC( progRec_t *rec, s16 angle, s16 x, s16 y );
void func_8015D290( progRec_t *rec );
void func_8015D49C( progRec_t *rec );
void func_8015C62C( void );
void Map_SpawnTrail( progRec_t *src, s16 rise );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG019_D62C_H */
