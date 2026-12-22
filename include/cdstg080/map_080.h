// map_080.h -- what cdstg080's map unit defines (src/cdstg080/map_080.c; invented names, R7)

#ifndef CDSTG080_MAP_080_H
#define CDSTG080_MAP_080_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartBand( s32 n );
void Map_StepBand( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartLineWave( s32 n );
void Map_StepLineWave( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartRowAnims( s32 n );
void Map_StepRowAnims( progRec_t *rec );
void Map_StartActorBob( s32 n );
void Map_StepActorBob( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              lineWaveModes[2]; // per buffer: the draw mode of lineWaveSprites
extern SPRT                 bands[2];       // per buffer: Map_StartBand's band
extern DR_TWIN              bandWindows[2][2];  // per buffer: the band's texture windows
extern SPRT                 lineWaveSprites[2][240]; // per buffer: one sprite per screen line
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StartRowAnims's
extern s32                  bandPhase;      // a wave phase (Map_StartBand clears it)
extern DR_MODE              bandModes[2];   // per buffer: the draw mode of bands

#endif /* CDSTG080_MAP_080_H */
