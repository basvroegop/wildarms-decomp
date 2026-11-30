// 50C4.h -- what cdstg080's map unit defines (src/cdstg080/50C4.c; placeholder names, R7)

#ifndef CDSTG080_50C4_H
#define CDSTG080_50C4_H

#include "cdstg/cdstg.h"

s32  func_80154AAC( s32 kind );
s32  func_80154968( unk800D2D38_t *rec );
void func_801540C4( s32 n );
void func_801542E0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801544DC( s32 n );
void func_801545C8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801547EC( s32 n );
void func_801549B8( unk800D2D38_t *rec );
void func_80154B08( s32 n );
void func_80154BE0( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80154FF0[4];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_80155040[2];  // per buffer: the draw mode of D_801550B0
extern SPRT                 D_80155058[2];  // per buffer: func_801540C4's band
extern DR_TWIN              D_80155080[2][2];   // per buffer: the band's texture windows
extern SPRT                 D_801550B0[2][240]; // per buffer: one sprite per screen line
extern unk800D2D38_t        D_80157630[32]; // the records main runs the program for
extern unkActorAnim_t       D_80157A30[32]; // per record: the animation of func_801547EC's
extern s32                  D_80158034;     // a wave phase (func_801540C4 clears it)
extern DR_MODE              D_80158040[2];  // per buffer: the draw mode of D_80155058

#endif /* CDSTG080_50C4_H */
