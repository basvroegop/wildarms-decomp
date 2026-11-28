// A748.h -- what cdstg078's map unit defines (src/cdstg078/A748.c; placeholder names, R7)

#ifndef CDSTG078_A748_H
#define CDSTG078_A748_H

#include "cdstg/cdstg.h"

void func_80159748( s32 n );
void func_80159858( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801599AC( s32 n );
void func_80159A94( unk800D2D38_t *rec );
void func_80159B1C( s32 n );
void func_80159CBC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStagePlace_t      D_8015A240[6];  // the places of func_801599AC's records
extern unkStageHandler_t    D_8015A270[3];  // the handler table main dispatches through
extern DR_MODE              D_8015A2B8[2];  // per buffer: the draw mode of the sprites
extern SPRT                 D_8015A2D0[2][4];   // per buffer: four sprites
extern unk800D2D38_t        D_8015A370[32]; // the records main runs the program for
extern unkActorAnim_t       D_8015A770[32]; // the animation records of the records
extern DR_MODE              D_8015AD78[2];  // per buffer: the draw mode of D_8015AD90
extern SPRT                 D_8015AD90[2];  // per buffer: a sprite

#endif /* CDSTG078_A748_H */
