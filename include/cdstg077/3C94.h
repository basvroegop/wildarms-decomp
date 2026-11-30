// 3C94.h -- what cdstg077's map unit defines (src/cdstg077/3C94.c; placeholder names, R7)

#ifndef CDSTG077_3C94_H
#define CDSTG077_3C94_H

#include "cdstg/cdstg.h"

s32  func_801533C0( s32 kind );
void func_80152C94( s32 n );
void func_80152F1C( unk800D2D38_t *rec );
void func_80153074( s32 n );
void func_80153170( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80153258( s32 n );
void func_80153328( unk800D2D38_t *rec );
void func_8015341C( s32 n );
void func_80153558( unk800D2D38_t *rec );
void func_80153644( s32 n );
void func_80153718( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80153B7C[5];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80153BD8[32]; // the records main runs the program for
extern unkActorAnim_t       D_80153FD8[32]; // the animation records of the records

// this unit's data past the program image (its bss; the modules do not model it yet)
extern TILE                 D_801545E0[2][1];   // per buffer: func_80153074's band
extern DR_MODE              D_80154600[2];  // per buffer: the draw mode of D_80154618
extern SPRT                 D_80154618[2];  // per buffer: func_80153644's sprite

#endif /* CDSTG077_3C94_H */
