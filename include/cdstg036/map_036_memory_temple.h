// map_036_memory_temple.h -- what cdstg036's map unit defines
// (src/cdstg036/map_036_memory_temple.c; invented names, R7)

#ifndef CDSTG036_MAP_036_MEMORY_TEMPLE_H
#define CDSTG036_MAP_036_MEMORY_TEMPLE_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_HealParty( void );
void Map_ToggleActorsHeld( void );
void Map_PlaceJack( void );
void Map_StepGreyMap( progRec_t *rec );
s32  Map_IsLeaderStanding( void );
void Map_StartWaveStrips( s32 n );
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ActorLungeDown( s32 n, fldActor_t *actor );
void Map_ActorFloorTrap( s32 n, char **argv );
void Map_ActorCrumblingFloor( s32 n, fldActor_t *actor );
void Map_StartTopShade( s32 n );
void Map_StepTopShade( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartGreyMap( s32 n );
s32  Map_IsNameRight( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern s8                   floorShakes[32]; // the shake of Map_ActorCrumblingFloor's actor: x
                                            // offsets
extern char                 *rightName;     // the word Map_IsNameRight looks for ("Emiko")
extern u16                  greyClut[256];     // the colours Map_StepGreyMap loads
extern POLY_FT4             waveStrips[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              waveStripWindows[2][2]; // per buffer: the strips' texture windows
extern DR_MODE              topShadeModes[2]; // per buffer: the draw mode of topShades
extern progRec_t            mapRecs[32];    // the effects that run
extern POLY_G4              topShades[2];   // per buffer: a quad over the screen

#endif /* CDSTG036_MAP_036_MEMORY_TEMPLE_H */
