// 9E20.h -- what cdstg122's map unit defines (src/cdstg122/9E20.c; placeholder names, R7)

#ifndef CDSTG122_9E20_H
#define CDSTG122_9E20_H

#include "cdstg/cdstg.h"

s32  func_80158E20( s32 kind );
void func_80158E7C( void );
s32  func_80159330( void );
void func_80158F34( s32 n );
void func_8015916C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80159364( s32 n, UnkActor_8003ADE8 *actor );
void func_8015970C( s32 n );
void func_8015982C( unk800D2D38_t *rec );
void func_80159608( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80159CAC[3];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_8015A0F8[32]; // the animation records of the records
extern DR_MODE              D_8015A700[2];  // per buffer: the draw mode of D_8015A718
extern SPRT                 D_8015A718[2];  // per buffer: the screen sprite
extern DR_TWIN              D_8015A740[2][2];   // per buffer: its texture windows

// this unit's .data (still asm)
extern s8                   D_80159C8C[32]; // the shake of func_80159364's actor: x offsets
extern unk800D2D38_t        D_80159CF8[32]; // the records main runs the program for

#endif /* CDSTG122_9E20_H */
