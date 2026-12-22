// D62C.h -- what cdstg019's map unit defines (src/cdstg019/D62C.c; placeholder names, R7)

#ifndef CDSTG019_D62C_H
#define CDSTG019_D62C_H

#include "cdstg/cdstg.h"

s32  func_8015C938( progRec_t *rec );
void func_8015C73C( s32 n );
void func_8015CA58( progRec_t *rec );
void func_8015CD24( s32 n );
void func_8015CECC( progRec_t *rec );
void func_8015D000( progRec_t *rec );
void func_8015C684( void );
void func_8015D0E8( s32 n );
void func_8015D1CC( progRec_t *rec, s16 angle, s16 x, s16 y );
void func_8015D290( progRec_t *rec );
void func_8015D49C( progRec_t *rec );
void func_8015C62C( void );
void func_8015C988( progRec_t *src, s16 rise );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015D8BC[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern progRec_t        D_8015D920[32]; // the records main runs the program for
extern fldAnim_t            D_8015DD20[32]; // the animation records of the records

#endif /* CDSTG019_D62C_H */
