// map_118_berry_cave.h -- what cdstg118's map unit defines (src/cdstg118/map_118_berry_cave.c;
// invented names, R7)

#ifndef CDSTG118_MAP_118_BERRY_CAVE_H
#define CDSTG118_MAP_118_BERRY_CAVE_H

#include "cdstg/cdstg.h"

void Map_StartFallers( s32 n );
void Map_StepFallers( progRec_t *rec );
void Map_StartWaveStrips( s32 n );
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartCirclers( s32 n );
void Map_StepCirclers( progRec_t *rec );
void Map_StartHoppers( s32 n );
void Map_StepHoppers( progRec_t *rec );
void Map_SetFootprintSound( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              waveStripWindows[2][2]; // per buffer: the strips' texture windows
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern s16                  hopperTimers[2]; // Map_StepHoppers' two timers (guess: an array)
extern progRec_t        *hopperTimerRec; // the record that counts them

// this unit's .data (still asm)
extern POLY_FT4             waveStrips[2][120]; // per buffer: the wave's strips

#endif /* CDSTG118_MAP_118_BERRY_CAVE_H */
