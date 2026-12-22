// map_067_malduke.h -- what cdstg067's map unit defines (src/cdstg067/map_067_malduke.c; invented
// names, R7)

#ifndef CDSTG067_MAP_067_MALDUKE_H
#define CDSTG067_MAP_067_MALDUKE_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
s32  Map_IsAnimDone( progRec_t *rec );
void Map_StepLeaderAnim( progRec_t *rec );
void Map_StartKnockBack( s32 id );
s32  Map_IsLeaderShown( void );
void Map_ResetStepSound( void );
void Map_SetStepSound( void );
void Map_StartLeaderBlink( s32 id );
void Map_HurtParty( void );
void Map_StartLeaderAnim( s32 n );
void Map_StepKnockBack( progRec_t *rec );
void Map_StepLeaderBlink( progRec_t *rec );
void Map_ActorCrumblingFloor( s32 n, fldActor_t *actor );
void Map_ActorWalkRect( s32 n, fldActor_t *actor );
void Map_SaveEncounters( void );
void Map_RestoreEncounters( void );
void Map_SetPartyLayer( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s8                   floorShakes[32]; // the shake of Map_ActorCrumblingFloor's actor: x
                                            // offsets

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern layerSpot_t          *layerSpots[5]; // the party's spot lists, by script variable 0
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern s16                  keptEncounters[31]; // the kept encounters of the map's rectangles

#endif /* CDSTG067_MAP_067_MALDUKE_H */
