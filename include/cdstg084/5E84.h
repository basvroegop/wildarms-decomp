// 5E84.h -- what cdstg084's map unit defines (src/cdstg084/5E84.c; placeholder names, R7)

#ifndef CDSTG084_5E84_H
#define CDSTG084_5E84_H

#include "cdstg/cdstg.h"

s32  func_80155C40( s32 kind );
void func_80154E84( s32 n );
void func_80155250( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80155844( s32 n );
void func_80155900( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80155C9C( s32 n );
void func_80155CF8( unk800D2D38_t *rec );
s32  func_80156048( void );
void func_8015608C( s32 n );
void func_801560F4( unk800D2D38_t *rec );
void func_80156350( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801567A4[5];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unk800D2D38_t        D_80156860[32]; // the records main runs the program for
extern s16                  D_80158678[32]; // the actor slots in use (func_80156048)
extern s32                  D_80157264;     // the phase of the first colour wave
extern s32                  D_80157268;     // the phase of the second colour wave
extern s32                  D_8015726C;     // the phase of the third colour wave

// this unit's .data (still asm)
extern DR_MODE              D_80156800[2];  // per buffer: the draw mode of D_80156818
extern POLY_G4              D_80156818[2];  // per buffer: a quad over the screen

#endif /* CDSTG084_5E84_H */
