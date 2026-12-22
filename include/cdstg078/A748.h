// A748.h -- what cdstg078's map unit defines (src/cdstg078/A748.c; placeholder names, R7)

#ifndef CDSTG078_A748_H
#define CDSTG078_A748_H

#include "cdstg/cdstg.h"

void func_80159748( s32 n );
void func_80159858( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_801599AC( s32 n );
void func_80159A94( progRec_t *rec );
void func_80159B1C( s32 n );
void func_80159CBC( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapPlace_t           D_8015A240[6];  // the places of func_801599AC's records
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number
extern DR_MODE              D_8015A2B8[2];  // per buffer: the draw mode of the sprites
extern SPRT                 D_8015A2D0[2][4];   // per buffer: four sprites
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern DR_MODE              D_8015AD78[2];  // per buffer: the draw mode of D_8015AD90
extern SPRT                 D_8015AD90[2];  // per buffer: a sprite

#endif /* CDSTG078_A748_H */
