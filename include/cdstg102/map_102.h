// map_102.h -- what cdstg102's map unit defines (src/cdstg102/map_102.c; invented names, R7)

#ifndef CDSTG102_MAP_102_H
#define CDSTG102_MAP_102_H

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
extern CVECTOR              tumbleColours[7]; // the colours of Map_StartTumblingQuads' quads
extern SVECTOR              tumbleCorners[4]; // the quads' corners
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

// this unit's data past the program image (its bss; the modules do not model it yet)
extern SVECTOR              tumbleCommonTurn; // the turn every quad has about its point
extern SVECTOR              tumbleScales[32]; // per quad: its scale
extern SVECTOR              tumblePoints[32]; // per quad: its point
extern MATRIX               tumbleMatrix;   // the quad's matrix
extern SVECTOR              tumbleTurns[32]; // per quad: its turn
extern SVECTOR              tumbleTrans;    // a quad's translation (passed as a VECTOR)
extern MATRIX               tumbleTurnMatrix; // the quad's own turn as a matrix
extern SVECTOR              tumbleSteps[32]; // per quad: its step (1..3 in x and y)
extern SVECTOR              tumbleFieldTurn; // the turn of all quads about the middle
extern VECTOR               tumblePlace;    // a quad's point, turned
extern MATRIX               tumbleFieldMatrix; // tumbleFieldTurn as a matrix
extern DR_MODE              tumbleModes[2]; // per buffer: the quads' draw mode
extern POLY_F4              tumbleQuads[2][32]; // per buffer: the quads

#endif /* CDSTG102_MAP_102_H */
