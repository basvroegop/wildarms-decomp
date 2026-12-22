// map_059_forest_prison.h -- what cdstg059's map unit defines
// (src/cdstg059/map_059_forest_prison.c; invented names, R7)

#ifndef CDSTG059_MAP_059_FOREST_PRISON_H
#define CDSTG059_MAP_059_FOREST_PRISON_H

#include "cdstg/cdstg.h"

void Map_HealParty( void );
void Map_StartScrollScreen( s32 n );
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartWaveStrips( s32 n );
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern POLY_FT4             waveStrips[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              waveStripWindows[2][2]; // per buffer: the strips' texture windows
extern progRec_t            mapRecs[32];    // the effects that run
extern DR_MODE              scrollScreenModes[2]; // per buffer: Map_StartScrollScreen's draw mode
extern SPRT                 scrollScreens[2];   // per buffer: its sprite

#endif /* CDSTG059_MAP_059_FOREST_PRISON_H */
