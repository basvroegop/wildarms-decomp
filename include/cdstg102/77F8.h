// 77F8.h -- what cdstg102's map unit defines (src/cdstg102/77F8.c; placeholder names, R7)

#ifndef CDSTG102_77F8_H
#define CDSTG102_77F8_H

#include "cdstg/cdstg.h"

void Map_StartDiagonalFallers( s32 n );
void Map_StepDiagonalFallers( progRec_t *rec );
void Map_RollQuadStep( s32 i );
void Map_ResetQuad( s32 i );
void Map_StartTumblingQuads( s32 n );
void Map_StepTumblingQuads( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern CVECTOR              D_801579E4[7];  // the colours of Map_StartTumblingQuads's quads
extern SVECTOR              D_80157A00[4];  // the quads' corners
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

// this unit's data past the program image (its bss; the modules do not model it yet)
extern SVECTOR              D_80158468;     // Map_StartTumblingQuads's quads: a turn
extern SVECTOR              D_80158470[32]; // per quad: its scale
extern SVECTOR              D_80158570[32]; // per quad: its point
extern MATRIX               D_80158670;     // the quad's matrix
extern SVECTOR              D_80158690[32]; // per quad: its turn
extern SVECTOR              D_80158798;     // the quad's translation (passed as a VECTOR)
extern MATRIX               D_801587A0;     // the quad's own turn as a matrix
extern SVECTOR              D_801587C0[32]; // per quad: its step (1..3 in x and y)
extern SVECTOR              D_801588C0;     // Map_StartTumblingQuads's quads: a turn
extern VECTOR               D_801588C8;     // a quad's point, turned
extern MATRIX               D_801588D8;     // D_801588C0 as a matrix
extern DR_MODE              D_801588F8[2];  // per buffer: the quads' draw mode
extern POLY_F4              D_80158910[2][32];  // per buffer: the quads

#endif /* CDSTG102_77F8_H */
