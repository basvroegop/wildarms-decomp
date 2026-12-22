// map_044_cage_tower.h -- what cdstg044's map unit defines (src/cdstg044/map_044_cage_tower.c;
// invented names, R7)

#ifndef CDSTG044_MAP_044_CAGE_TOWER_H
#define CDSTG044_MAP_044_CAGE_TOWER_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_ProjectActors( void );
s32  Map_IsLeaderShown( void );
void Map_StartTiledScroll( s32 n );
void Map_StepTiledScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ActorCrumblingFloor( s32 n, fldActor_t *actor );
void Map_PlaceDrifter( progRec_t *rec );
void Map_StartDriftField( s32 n );
void Map_StepDriftField( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s8                   floorShakes[32]; // the shake of Map_ActorCrumblingFloor's actor: x
                                            // offsets

// this unit's .data
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              tiledScrollModes[2]; // per buffer: the draw mode of tiledScrolls
extern SPRT                 tiledScrolls[2]; // per buffer: the screen sprite
extern DR_TWIN              tiledScrollWindows[2][2]; // per buffer: its texture windows

#endif /* CDSTG044_MAP_044_CAGE_TOWER_H */
