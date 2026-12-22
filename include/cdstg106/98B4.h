// 98B4.h -- what cdstg106's map unit defines (src/cdstg106/98B4.c; placeholder names, R7)

#ifndef CDSTG106_98B4_H
#define CDSTG106_98B4_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_StartFadingBackdrop( s32 n );
void Map_StepFadingBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTwoLayerScroll( s32 n );
void Map_StepTwoLayerScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartQuadRow( s32 n );
void Map_StepQuadRow( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartActorSparks( s32 n );
void Map_StepActorSparks( progRec_t *rec );
void Map_StepActorSpark( progRec_t *rec );
void Map_StartActorStack( s32 id );
void Map_StepActorStack( void );
s32  Map_TakeActorSlot( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern SVECTOR              D_8015A088[4];  // the row's quad
extern progRec_t            mapRecs[32];    // the effects that run
extern SVECTOR              D_8015ABA8;     // the row's turn about the quads' points
extern SVECTOR              D_8015ABB0[11]; // per quad: its scale (0x1000: 1)
extern SVECTOR              D_8015AC08[11]; // per quad: its point
extern MATRIX               D_8015AC60;     // the quad's matrix
extern SVECTOR              D_8015AC98[11]; // per quad: its own turn
extern SVECTOR              D_8015ACF8;     // the quad's translation (passed as a VECTOR)
extern MATRIX               D_8015AD00;     // the quad's own turn as a matrix
extern SVECTOR              D_8015AD60;     // the turn of the whole row
extern VECTOR               D_8015AD68;     // a quad's point, turned
extern MATRIX               D_8015AD78;     // D_8015AD60 as a matrix
extern POLY_FT4             D_8015AE18[2][11]; // per buffer: the row's quads
extern DR_MODE              D_8015AB10[2];  // per buffer: the draw mode of D_8015AB28
extern SPRT                 D_8015AB28[2][2]; // per buffer: two sprites one above the other
extern DR_TWIN              D_8015AB78[2][2]; // per buffer: the texture windows of D_8015AB28
extern DR_TWIN              D_8015AC80[2];  // per buffer: the whole page again
extern DR_MODE              D_8015AD98[2][2]; // per buffer: the draw modes of D_8015ADC8
extern SPRT                 D_8015ADC8[2][2]; // per buffer: two sprites side by side

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s16                  D_8015AD20[32]; // the actor slots in use (Map_TakeActorSlot)

#endif /* CDSTG106_98B4_H */
