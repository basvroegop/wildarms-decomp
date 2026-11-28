// 96A0.h -- what cdstg127's map unit defines (src/cdstg127/96A0.c; placeholder names, R7)

#ifndef CDSTG127_96A0_H
#define CDSTG127_96A0_H

#include "cdstg/cdstg.h"

void func_801586A0( s32 n );
void func_801587B0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80158904( s32 n );
void func_801589EC( unk800D2D38_t *rec );
void func_80158A74( s32 n );
void func_80158C14( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStagePlace_t      D_80159198[6];  // the places of func_80158904's records
extern unkStageHandler_t    D_801591C8[3];  // the handler table main dispatches through
extern DR_MODE              D_80159210[2];  // per buffer: the draw mode of the sprites
extern SPRT                 D_80159228[2][4];   // per buffer: four sprites
extern unk800D2D38_t        D_801592C8[32]; // the records main runs the program for
extern unkActorAnim_t       D_801596C8[32]; // the animation records of the records
extern DR_MODE              D_80159CD0[2];  // per buffer: the draw mode of D_80159CE8
extern SPRT                 D_80159CE8[2];  // per buffer: a sprite

#endif /* CDSTG127_96A0_H */
