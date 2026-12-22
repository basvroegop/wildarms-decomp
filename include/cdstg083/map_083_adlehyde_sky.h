// map_083_adlehyde_sky.h -- what cdstg083's map unit defines (src/cdstg083/map_083_adlehyde_sky.c;
// invented names, R7)

#ifndef CDSTG083_MAP_083_ADLEHYDE_SKY_H
#define CDSTG083_MAP_083_ADLEHYDE_SKY_H

#include "cdstg/cdstg.h"

// A step of Map_StepFlashTimeline's animation (invented names, R7)
typedef struct {
    s16                 delay;      // frames to wait
    s16                 mirror;     // 1: mirrored
} flashStep_t;

// A step of Map_StepPlaceTimeline's animation (invented names, R7)
typedef struct {
    s16                 delay;
    s16                 mirror;
    s16                 x;          // its place on the map
    s16                 z;
} placeStep_t;

s32  Map_FindActor( s32 kind );
s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartRisingStrips( s32 n, s32 arg );
void Map_DropFlakeAtActor( void );
void Map_ResetFlake( s32 i );
void Map_StepRisingStrips( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartFlakes( s32 n );
void Map_StepFlakes( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartFlashTimeline( s32 n );
void Map_StepFlashTimeline( progRec_t *rec );
void Map_StartBlast( s32 n );
void Map_StepBlast( progRec_t *rec );
void Map_StepBlastRiser( progRec_t *rec );
void Map_StepBlastRiserFast( progRec_t *rec );
void Map_StartLoneRiser( s32 n );
void Map_StepLoneRiser( progRec_t *rec );
void Map_StartPlaceTimeline( s32 n );
void Map_StepPlaceTimeline( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[8]; // the program's effects, by number

// this unit's .data (still asm)
extern SPRT                 risingStrips[2][2][24]; // per buffer: Map_StartRisingStrips's two rows
                                                    // of strips
extern SVECTOR              flakeShapes[4][3];  // the flakes' four triangle shapes
extern s16                  flakeDelays[54];    // per flake: frames to its start, -99 never
extern flashStep_t          flashSteps[7];      // Map_StepFlashTimeline's steps
extern placeStep_t          placeSteps[6];    // Map_StepPlaceTimeline's steps
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32];    // the records' animations
extern SVECTOR              flakeCommonTurn;    // the flakes' turn about their point
extern SVECTOR              flakeScales[54];    // per flake: its scale (0x1000: 1)
extern SVECTOR              flakePoints[54];    // per flake: its point
extern s16                  flakeKinds[54];     // per flake: its triangle shape
extern MATRIX               flakeMatrix;        // the flake's matrix
extern SVECTOR              flakeTurns[54];     // per flake: its own turn
extern POLY_F3              flakePrims[2][54];  // per buffer: the flakes' triangles
extern SVECTOR              flakeTrans;         // the flake's translation (passed as a VECTOR)
extern MATRIX               flakeTurnMatrix;    // the flake's own turn as a matrix
extern s16                  flakeSpeeds[54];    // per flake: its fall speed
extern DR_MODE              risingStripModes[2]; // per buffer: the strips' draw mode
extern SVECTOR              flakeFieldTurn;     // the turn of the whole fall
extern VECTOR               flakePlace;         // a flake's point, turned
extern MATRIX               flakeFieldMatrix;   // flakeFieldTurn as a matrix

#endif /* CDSTG083_MAP_083_ADLEHYDE_SKY_H */
