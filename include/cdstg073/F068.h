// F068.h -- what cdstg073's map unit defines (src/cdstg073/F068.c; placeholder names, R7)

#ifndef CDSTG073_F068_H
#define CDSTG073_F068_H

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
extern s32                  D_8015F52C;     // the frames Map_StepTwinGrids has drawn
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern POLY_FT4             D_8015FF98[2][64];  // per buffer: the first grid's quads
extern SVECTOR              D_80161398[64]; // the first grid's points
extern DR_TWIN              D_80161598[2][2];   // per buffer: the first grid's texture windows
extern DR_MODE              D_801615C8[2];  // per buffer: the draw mode of D_80162C10
extern POLY_FT4             D_801615E0[2][64];  // per buffer: the second grid's quads
extern SVECTOR              D_801629E0[64]; // the second grid's points
extern DR_TWIN              D_80162BE0[2][2];   // per buffer: the second grid's texture windows
extern SPRT                 D_80162C10[2];  // per buffer: the screen sprite

#endif /* CDSTG073_F068_H */
