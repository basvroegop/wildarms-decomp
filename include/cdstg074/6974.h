// 6974.h -- what cdstg074's map unit defines (src/cdstg074/6974.c; placeholder names, R7)

#ifndef CDSTG074_6974_H
#define CDSTG074_6974_H

#include "cdstg/cdstg.h"

void func_80155974( s32 n );
void func_80155A84( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80155BD8( s32 n );
void func_80155CC0( unk800D2D38_t *rec );
void func_80155D48( s32 n );
void func_80155EE8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStagePlace_t      D_8015646C[6];  // the places of func_80155BD8's records
extern unkStageHandler_t    D_8015649C[3];  // the handler table main dispatches through
extern DR_MODE              D_801564E8[2];  // per buffer: the draw mode of the sprites
extern SPRT                 D_80156500[2][4];   // per buffer: four sprites
extern unk800D2D38_t        D_801565A0[32]; // the records main runs the program for
extern unkActorAnim_t       D_801569A0[32]; // the animation records of the records
extern DR_MODE              D_80156FA8[2];  // per buffer: the draw mode of D_80156FC0
extern SPRT                 D_80156FC0[2];  // per buffer: a sprite

#endif /* CDSTG074_6974_H */
