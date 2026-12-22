// map_048_volcannon_trap.h -- what cdstg048's map unit defines
// (src/cdstg048/map_048_volcannon_trap.c; invented names, R7)

#ifndef CDSTG048_MAP_048_VOLCANNON_TRAP_H
#define CDSTG048_MAP_048_VOLCANNON_TRAP_H

#include "cdstg/cdstg.h"

void Map_PlaceInwardSpark( progRec_t *rec, s32 speed );
void Map_StartInwardSpark( s32 n );
void Map_StepInwardSpark( progRec_t *rec );
void Map_PlaceOutwardSpark( progRec_t *rec, s32 speed );
void Map_StartOutwardSpark( s32 n );
void Map_StepOutwardSpark( progRec_t *rec );
void Map_StartFallers( s32 n );
void Map_StepFallers( progRec_t *rec );
void Map_StartScreenRisers( s32 n );
void Map_StepScreenRisers( progRec_t *rec );
void Map_StartPlaceRisers( s32 n );
void Map_StepPlaceRisers( progRec_t *rec );
void Map_StartRepeatSound( s32 id );
void Map_StepRepeatSound( progRec_t *rec );
void Map_SetHurtSound( void );
void Map_MoveActorsDown( void );
int  main( int argc, char **argv );

// this unit's .data
extern s32                  placeScreenXs[4]; // x and y of Map_StartPlaceRisers' places
extern s32                  placeScreenYs[4];
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG048_MAP_048_VOLCANNON_TRAP_H */
