// map_049_tripillar.h -- what cdstg049's map unit defines (src/cdstg049/map_049_tripillar.c;
// invented names, R7)

#ifndef CDSTG049_MAP_049_TRIPILLAR_H
#define CDSTG049_MAP_049_TRIPILLAR_H

#include "cdstg/cdstg.h"

// One of the 30 lines of Map_StartTargetLines (targetLines; invented names, R7): two points in
// 16ths of a pixel that move by a step towards a target point
typedef struct {
    DVECTOR     head;           // Map_ResetTargetLine: random
    DVECTOR     tail;           // starts at the head
    DVECTOR     step;           // per frame, first of the head, then of the tail
    s16         steps;          // how many the head makes, and then the tail
    s16         left;           // steps left of those
    s16         tailMoves;      // 0 the head moves, 1 the tail
    s16         colourTicks;    // picks the colour of targetLineColours, mod 7
} targetLine_t;

s32  Map_FindActor( s32 kind );
void Map_SetFlag( s32 n );
void Map_ClearFlag( s32 n );
s32  Map_TestFlag( s32 n );
void Map_StartWaveStrips( s32 n );
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartColourBackdrop( s32 n );
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ResetTargetLine( s32 i );
void Map_StartTargetLines( s32 n );
void Map_StepTargetLines( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartActorSwap( s32 n );
void Map_StepActorSwap( progRec_t *rec );
s32  Map_PlaceUnflaggedParty( void );
void Map_GatherParty( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern s16                  targetLineColours[7][3]; // colours: r, then b, then g
extern s32                  targetLineX;    // the lines' target point: x
extern s32                  targetLineY;    // (y)
extern POLY_FT4             waveStrips[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              waveStripWindows[2][2]; // per buffer: the strips' texture windows
extern progRec_t            mapRecs[32];    // the effects that run
extern s32                  colourPhase1;   // the phase of the first colour wave
extern s32                  colourPhase2;   // the phase of the second colour wave
extern s32                  colourPhase3;   // the phase of the third colour wave
extern targetLine_t         targetLines[30]; // Map_StartTargetLines's lines
extern DR_MODE              colourBackdropModes[2]; // per buffer: the draw mode of colourBackdrops
extern POLY_G4              colourBackdrops[2]; // per buffer: a quad over the screen
extern LINE_F2              targetLinePrims[2][30]; // per buffer: Map_StartTargetLines's lines

#endif /* CDSTG049_MAP_049_TRIPILLAR_H */
