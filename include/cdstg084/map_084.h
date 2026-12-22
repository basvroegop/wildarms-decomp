// map_084.h -- what cdstg084's map unit defines (src/cdstg084/map_084.c; invented names, R7)

#ifndef CDSTG084_MAP_084_H
#define CDSTG084_MAP_084_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_StartTwinGrids( s32 n );
void Map_StepTwinGrids( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartColourBackdrop( s32 n );
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartActorCircles( s32 n );
void Map_StepActorCircles( progRec_t *rec );
s32  Map_TakeActorSlot( void );
void Map_StartActorSparks( s32 n );
void Map_StepActorSparks( progRec_t *rec );
void Map_StepActorSpark( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern progRec_t            mapRecs[32];    // the effects that run
extern s16                  takenActorSlots[32]; // the actor slots in use (Map_TakeActorSlot)
extern s32                  colourPhase1;   // the phase of the first colour wave
extern s32                  colourPhase2;   // the phase of the second colour wave
extern s32                  colourPhase3;   // the phase of the third colour wave
extern POLY_FT4             gridQuads1[2][64];  // per buffer: the first grid's quads
extern SVECTOR              gridPoints1[64];    // the first grid's points
extern DR_TWIN              gridWindows1[2][2]; // per buffer: the first grid's texture windows
extern POLY_FT4             gridQuads2[2][64];  // per buffer: the second grid's quads
extern SVECTOR              gridPoints2[64];    // the second grid's points
extern DR_TWIN              gridWindows2[2][2]; // per buffer: the second grid's texture windows

// this unit's .data (still asm)
extern s32                  gridTicks;      // the frame count of Map_StepTwinGrids' scroll
extern DR_MODE              colourBackdropModes[2]; // per buffer: the draw mode of colourBackdrops
extern POLY_G4              colourBackdrops[2]; // per buffer: a quad over the screen

#endif /* CDSTG084_MAP_084_H */
