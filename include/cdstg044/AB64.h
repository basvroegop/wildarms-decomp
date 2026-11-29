// AB64.h -- what cdstg044's map unit defines (src/cdstg044/AB64.c; placeholder names, R7)

#ifndef CDSTG044_AB64_H
#define CDSTG044_AB64_H

#include "cdstg/cdstg.h"

s32  func_80159B64( s32 kind );
void func_80159BC0( void );
s32  func_8015A074( void );
void func_80159C78( s32 n );
void func_80159EB0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015A0A8( s32 n, UnkActor_8003ADE8 *actor );
void func_8015A34C( unk800D2D38_t *rec );
void func_8015A450( s32 n );
void func_8015A570( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s8                   D_8015A9D0[32]; // the shake of func_8015A0A8's actor: x offsets

// this unit's .data
extern unkStageHandler_t    D_8015A9F0[3];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015AA38[32]; // the records main runs the program for
extern unkActorAnim_t       D_8015AE38[32]; // the animation records of the records

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015B440[2];  // per buffer: the draw mode of D_8015B458
extern SPRT                 D_8015B458[2];  // per buffer: the screen sprite
extern DR_TWIN              D_8015B480[2][2];   // per buffer: its texture windows

#endif /* CDSTG044_AB64_H */
