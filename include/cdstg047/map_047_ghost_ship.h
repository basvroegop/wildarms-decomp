// map_047_ghost_ship.h -- what cdstg047's map unit defines (src/cdstg047/map_047_ghost_ship.c;
// invented names, R7)

#ifndef CDSTG047_MAP_047_GHOST_SHIP_H
#define CDSTG047_MAP_047_GHOST_SHIP_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_StartLeaderLight( s32 n );
void Map_StepLeaderLight( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTintTimeline( s32 n );
void Map_StepTintTimeline( progRec_t *rec );
void Map_StartWaveStrips( s32 n );
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_TouchActor5C( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number

// this unit's .data (still asm)
extern s16                  leaderLightReady; // 1 once Map_StartLeaderLight has set up leaderLights
extern POLY_FT4             waveStrips[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              waveStripWindows[2][2]; // per buffer: the strips' texture windows
extern progRec_t            mapRecs[32];    // the effects that run
extern POLY_FT4             leaderLights[2][2]; // per buffer: two textured quads side by side

#endif /* CDSTG047_MAP_047_GHOST_SHIP_H */
