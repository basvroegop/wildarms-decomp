// map_098_vassims_lab.h -- what cdstg098's map unit defines (src/cdstg098/map_098_vassims_lab.c;
// invented names, R7)

#ifndef CDSTG098_MAP_098_VASSIMS_LAB_H
#define CDSTG098_MAP_098_VASSIMS_LAB_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_ResetFlake( s32 i );
void Map_StartTiledBackdrop( s32 n );
void Map_StepTiledBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartActorSlide( s32 n );
void Map_StepActorSlide( progRec_t *rec );
void Map_StartBand( s32 n );
void Map_StepBand( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTintFlicker( s32 n );
void Map_StepTintFlicker( progRec_t *rec );
void Map_StartFlakes( s32 n );
void Map_StepFlakes( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartColourBackdrop( s32 n );
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern SVECTOR              flakeShapes[4][3];  // the flakes' four triangle shapes
extern DR_MODE              colourBackdropModes[2]; // per buffer: the draw mode of colourBackdrops
extern POLY_G4              colourBackdrops[2]; // per buffer: a quad over the screen
extern SPRT                 bands[2];       // per buffer: the band's sprite
extern DR_TWIN              bandWindows[2][2];  // per buffer: its texture window, and the whole
                                                // page
extern s16                  flakeDelays[48]; // per flake: frames to its start, -99 never
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern SVECTOR              flakeCommonTurn; // the flakes' turn about their point
extern SVECTOR              flakeScales[48]; // per flake: its scale (0x1000: 1)
extern SVECTOR              flakePoints[48]; // per flake: its point
extern s16                  flakeKinds[48]; // per flake: its triangle shape
extern MATRIX               flakeMatrix;    // the flake's matrix
extern SVECTOR              flakeTurns[48]; // per flake: its own turn
extern POLY_F3              flakePrims[2][48];  // per buffer: the flakes' triangles
extern SVECTOR              flakeTrans;     // the flake's translation (passed as a VECTOR)
extern MATRIX               flakeTurnMatrix; // the flake's own turn as a matrix
extern s16                  flakeSpeeds[48]; // per flake: its fall speed
extern SVECTOR              flakeFieldTurn; // the turn of the whole fall
extern VECTOR               flakePlace;     // a flake's point, turned
extern MATRIX               flakeFieldMatrix; // flakeFieldTurn as a matrix
extern s32                  colourPhase1;   // the phase of the first colour wave
extern s32                  colourPhase2;   // the phase of the second colour wave
extern s32                  colourPhase3;   // the phase of the third colour wave
extern s32                  bandPhase;      // a counter Map_StepBand moves on by 32, mod 4096
extern DR_MODE              bandModes[2];   // per buffer: the draw mode of the band
extern DR_MODE              tiledBackdropModes[2]; // per buffer: the draw mode of tiledBackdrops
extern SPRT                 tiledBackdrops[2][4]; // per buffer: four sprites

#endif /* CDSTG098_MAP_098_VASSIMS_LAB_H */
