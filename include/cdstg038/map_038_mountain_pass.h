// map_038_mountain_pass.h -- what cdstg038's map unit defines
// (src/cdstg038/map_038_mountain_pass.c; invented names, R7)

#ifndef CDSTG038_MAP_038_MOUNTAIN_PASS_H
#define CDSTG038_MAP_038_MOUNTAIN_PASS_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_SetFlag( s32 n );
void Map_TakeActorItem( void );
void Map_StartKnockBack( s32 id );
void Map_StartHorizon( s32 n );
void Map_StepHorizon( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartDiagonalFallers( s32 n );
void Map_StepDiagonalFallers( progRec_t *rec );
void Map_StartLeaderLight( s32 n );
void Map_StepLeaderLight( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTintTimeline( s32 n );
void Map_StepTintTimeline( progRec_t *rec );
void Map_StepKnockBack( progRec_t *rec );
void Map_SetHurtSound( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern u32                  horizonTicks;   // Map_StepHorizon's frame count: the row's v scrolls by
                                            // it
extern SVECTOR              horizonCorners[4][4]; // the corners of horizonQuads's four quads
extern s16                  leaderLightReady; // 1 once Map_StartLeaderLight has set up leaderLights
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern POLY_FT4             leaderLights[2][2]; // per buffer: two textured quads side by side

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              horizonModes[2][3]; // per buffer: the draw modes of horizonBands
extern POLY_FT4             horizonQuads[2][4]; // per buffer: four textured quads
                                                // (Map_StartHorizon)
extern POLY_G4              horizonBands[2][3]; // per buffer: shaded bands
extern DR_TWIN              horizonWindows[2][2]; // per buffer: texture windows
extern SVECTOR              horizonBandPoints[2]; // the bands' points
extern POLY_FT4             horizonRow[2][5];   // per buffer: five textured quads in a row
extern SVECTOR              horizonRowPoints[5]; // their points
extern DR_TWIN              horizonRowWindows[2][2]; // per buffer: their texture windows
extern DR_MODE              horizonWhiteModes[2]; // per buffer: the draw mode of horizonWhiteBands
extern POLY_G4              horizonWhiteBands[2]; // per buffer: a white band

#endif /* CDSTG038_MAP_038_MOUNTAIN_PASS_H */
