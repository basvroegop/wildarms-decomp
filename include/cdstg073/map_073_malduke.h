// map_073_malduke.h -- what cdstg073's map unit defines (src/cdstg073/map_073_malduke.c; invented
// names, R7)

#ifndef CDSTG073_MAP_073_MALDUKE_H
#define CDSTG073_MAP_073_MALDUKE_H

#include "cdstg/cdstg.h"

void Map_StartScrollScreen( s32 n );
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartCentreAnim( s32 n );
void Map_StepCentreAnim( progRec_t *rec );
void Map_StartCentreSlide( s32 n );
void Map_StepCentreSlide( progRec_t *rec );
void Map_StartTwinGrids( s32 n );
void Map_StepTwinGrids( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartSparkBurst( s32 id );
void Map_StepSparkBurst( progRec_t *rec );
void Map_StepBurstSpark( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern s32                  gridTicks;      // the frames Map_StepTwinGrids has drawn
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern POLY_FT4             gridQuads1[2][64];  // per buffer: the first grid's quads
extern SVECTOR              gridPoints1[64]; // the first grid's points
extern DR_TWIN              gridWindows1[2][2]; // per buffer: the first grid's texture windows
extern DR_MODE              scrollScreenModes[2]; // per buffer: the draw mode of scrollScreens
extern POLY_FT4             gridQuads2[2][64];  // per buffer: the second grid's quads
extern SVECTOR              gridPoints2[64]; // the second grid's points
extern DR_TWIN              gridWindows2[2][2]; // per buffer: the second grid's texture windows
extern SPRT                 scrollScreens[2]; // per buffer: the screen sprite

#endif /* CDSTG073_MAP_073_MALDUKE_H */
