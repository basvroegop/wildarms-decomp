// map_119_lolithias_tomb.h -- what cdstg119's map unit defines
// (src/cdstg119/map_119_lolithias_tomb.c; invented names, R7)

#ifndef CDSTG119_MAP_119_LOLITHIAS_TOMB_H
#define CDSTG119_MAP_119_LOLITHIAS_TOMB_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_PushTouchedActor( void );
void Map_ProjectActors( void );
void Map_FlattenActors( void );
void Map_SetFlag( s32 n );
s32  Map_GetJumpState( void );
void Map_TakeActorItem( void );
void Map_StartKnockBack( s32 id );
void Map_StartLightBeams( s32 n );
void Map_StepLightBeams( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StepKnockBack( progRec_t *rec );
s32  Map_IsLeaderNorth( void );
s32  func_8015BA30( void );
void Map_ReleaseActors( void );
s32  Map_GetLeaderSpot( void );
s32  Map_GetLeaderArea( void );
void Map_SetPartyLayer( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern s16                  lightBeamCorners[6][8]; // the six quads' corners about the view's
                                                    // origin
extern layerSpot_t          *layerSpots[7]; // the party's spot lists, by script variable 0
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              lightBeamModes[2]; // per buffer: the draw mode of lightBeams
extern POLY_G4              lightBeams[2][6];   // per buffer: six quads

#endif /* CDSTG119_MAP_119_LOLITHIAS_TOMB_H */
