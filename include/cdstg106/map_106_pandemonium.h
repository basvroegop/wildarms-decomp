// map_106_pandemonium.h -- what cdstg106's map unit defines (src/cdstg106/map_106_pandemonium.c;
// invented names, R7)

#ifndef CDSTG106_MAP_106_PANDEMONIUM_H
#define CDSTG106_MAP_106_PANDEMONIUM_H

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
extern SVECTOR              rowCorners[4];  // the row's quad
extern progRec_t            mapRecs[32];    // the effects that run
extern SVECTOR              rowCommonTurn;  // the row's turn about the quads' points
extern SVECTOR              rowScales[11];  // per quad: its scale (0x1000: 1)
extern SVECTOR              rowPoints[11];  // per quad: its point
extern MATRIX               rowMatrix;      // the quad's matrix
extern SVECTOR              rowTurns[11];   // per quad: its own turn
extern SVECTOR              rowTrans;       // the quad's translation (passed as a VECTOR)
extern MATRIX               rowTurnMatrix;  // the quad's own turn as a matrix
extern SVECTOR              rowFieldTurn;   // the turn of the whole row
extern VECTOR               rowPlace;       // a quad's point, turned
extern MATRIX               rowFieldMatrix; // rowFieldTurn as a matrix
extern POLY_FT4             rowQuads[2][11];   // per buffer: the row's quads
extern DR_MODE              twoLayerModes[2]; // per buffer: the draw mode of twoLayerSprites
extern SPRT                 twoLayerSprites[2][2]; // per buffer: two sprites one above the other
extern DR_TWIN              twoLayerWindows[2][2]; // per buffer: the texture windows of
                                                   // twoLayerSprites
extern DR_TWIN              twoLayerPages[2]; // per buffer: the whole page again
extern DR_MODE              fadingBackdropModes[2][2]; // per buffer: the draw modes of
                                                       // fadingBackdrops
extern SPRT                 fadingBackdrops[2][2]; // per buffer: two sprites side by side

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s16                  takenActorSlots[32]; // the actor slots in use (Map_TakeActorSlot)

#endif /* CDSTG106_MAP_106_PANDEMONIUM_H */
