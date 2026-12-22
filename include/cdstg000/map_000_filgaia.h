// map_000_filgaia.h -- what cdstg000's map unit defines (src/cdstg000/map_000_filgaia.c; invented
// names, R7)

#ifndef CDSTG000_MAP_000_FILGAIA_H
#define CDSTG000_MAP_000_FILGAIA_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_StartFlightSky( s32 n );
void Map_StepFlightSky( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartWorldDrifters( s32 n );
void Map_StepWorldDrifters( progRec_t *rec );
void Map_StartSwayRisers( s32 n );
void Map_StepSwayRisers( progRec_t *rec );
void Map_ResetPasser( progRec_t *rec );
void Map_StartPassers( s32 n );
void Map_StepPassers( progRec_t *rec );
void Map_StartSparkRing( s32 n );
void Map_StepSparkRing( progRec_t *rec );
void Map_StepRingSpark( progRec_t *rec );
void Map_StartActorSpots8( s32 n );
void Map_StepActorSpots8( progRec_t *rec );
void Map_StartActorSpots4( s32 n );
void Map_StepActorSpots4( progRec_t *rec );
void Map_StartActorSpots10( s32 n );
void Map_StepActorSpots10( progRec_t *rec );
void Map_SetStepSound( void );
s32  Map_IsInEarthGolem( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s16                  actorSpots8[8][2];  // the spots of Map_StepActorSpots8's actor: x, z
extern s16                  actorSpots4[4][2];  // the spots of Map_StepActorSpots4's actor
extern s16                  actorSpots10[10][2]; // the spots of Map_StepActorSpots10's actor
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32];    // the records' animations

// this unit's .data
extern mapHandler_t         mapHandlers[9]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern u32                  skyTicks;           // a frame count (Map_StepFlightSky)
extern DR_MODE              skyModes[2][3];     // per buffer: the draw modes of skyBands
extern POLY_G4              skyBands[2][3];     // per buffer: three shaded bands
extern SVECTOR              skyBandPoints[3];   // their points
extern POLY_FT4             skyQuads[2][6];     // per buffer: six textured quads
extern SVECTOR              skyQuadPoints[6];   // their points
extern DR_TWIN              skyWindows[2][2];   // per buffer: their texture windows

#endif /* CDSTG000_MAP_000_FILGAIA_H */
