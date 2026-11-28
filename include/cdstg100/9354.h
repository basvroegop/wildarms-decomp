// 9354.h -- what cdstg100's map unit defines (src/cdstg100/9354.c; placeholder names, R7)

#ifndef CDSTG100_9354_H
#define CDSTG100_9354_H

#include "cdstg/cdstg.h"

void func_80158354( s32 n );
void func_801584F4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80158760( s32 n );
void func_80158848( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStagePlace_t      D_80158BE8[6];  // the places of func_80158760's records
extern unkStageHandler_t    D_80158C18[2];  // the handler table main dispatches through
extern DR_MODE              D_80159660[2];  // per buffer: the draw mode of the sprites
extern SPRT                 D_80159678[2][4];   // per buffer: four sprites
extern unk800D2D38_t        D_80158C58[32]; // the records main runs the program for
extern unkActorAnim_t       D_80159058[32]; // the animation records of the records

#endif /* CDSTG100_9354_H */
