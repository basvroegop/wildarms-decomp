// 73D8.h -- what cdstg125's map unit defines (src/cdstg125/73D8.c; placeholder names, R7)

#ifndef CDSTG125_73D8_H
#define CDSTG125_73D8_H

#include "cdstg/cdstg.h"

void Map_StartScrollScreen( s32 n );
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartCentreAnim( s32 n );
void Map_StepCentreAnim( progRec_t *rec );
void Map_StartCentreSlide( s32 n );
void Map_StepCentreSlide( progRec_t *rec );
void Map_StartTwinGrids( s32 n );
void Map_StepTwinGrids( progRec_t *rec, char **argv, u32 arg );
void Map_StartSparkBurst( s32 id );
void Map_StepSparkBurst( progRec_t *rec );
void Map_StepBurstSpark( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern DR_MODE              D_80159938[2];  // per buffer: the draw mode of D_8015AF80
extern SPRT                 D_8015AF80[2];  // per buffer: the screen sprite

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_80158308[2][64];  // per buffer: the first grid's quads
extern SVECTOR              D_80159708[64]; // the first grid's points
extern DR_TWIN              D_80159908[2][2];   // per buffer: the first grid's texture windows
extern POLY_FT4             D_80159950[2][64];  // per buffer: the second grid's quads
extern SVECTOR              D_8015AD50[64]; // the second grid's points
extern DR_TWIN              D_8015AF50[2][2];   // per buffer: the second grid's texture windows

#endif /* CDSTG125_73D8_H */
