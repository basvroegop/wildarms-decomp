// map_005_adlehyde.h -- what cdstg005's map unit defines (src/cdstg005/map_005_adlehyde.c; invented
// names, R7)

#ifndef CDSTG005_MAP_005_ADLEHYDE_H
#define CDSTG005_MAP_005_ADLEHYDE_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
s32  Map_GetJumpState( void );
s32  Map_IsKnockDone( void );
void Map_StartDrifters( s32 id );
s32  Map_IsActorAnimDone( fldActor_t *actor );
void Map_PutMoleOnTile( fldActor_t *actor );
s32  Map_GetChickenStop( void );
void Map_CopyRunnerName( u8 *dst, u8 *src );
void Map_StartChickenBrake( void );
s32  Map_Sqrt( s32 n );
s32  Map_EnterBestTime( void );
void Map_StartOvalBurst( s32 n );
void Map_StepOvalBurst( progRec_t *rec );
void Map_StepDrifters( progRec_t *rec );
void Map_StartRedFlicker( s32 n );
void Map_StepRedFlicker( progRec_t *rec );
void Map_ActorMole( s32 n, fldActor_t *actor );
void Map_StartReadyGo( s32 n );
void Map_StepReadyGoSpin( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StepReadyGoSlide( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StepReadyGoRise( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTumblingQuads( s32 n );
void Map_StepTumblingQuads( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_InitRunnerNames( void );
s32  Map_GetChickenRun( void );
s32  Map_GetChickenColumn( void );
void Map_RollQuadStep( s32 i );
void Map_ResetQuad( s32 i );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[9]; // the program's effects, by number

// this unit's .data (still asm)
extern CVECTOR              tumbleColours[7]; // the colours of Map_StartTumblingQuads' quads
extern SVECTOR              tumbleCorners[4]; // the quads' corners
extern POLY_FT4             readyQuads[2];  // per buffer: Map_StartReadyGo's left quad
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern char                 *firstRunners[5]; // the names Map_InitRunnerNames copies
extern s32                  chickenX;       // the party leader's last x (Map_GetChickenRun)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  readyX0;        // where Map_StepReadyGoSlide's quads came to rest: x;
                                            // Map_StepReadyGoSpin's turning quad: corner 0's x
extern s32                  readyX1;        // Map_StepReadyGoSpin's turning quad: corner 1's x
extern s32                  readyY0;        // corner 0's y; Map_StepReadyGoRise's quads: their
                                            // height
extern s32                  readyX2;        // corner 2's x
extern s32                  readyY1;        // corner 1's y
extern s32                  readyX3;        // corner 3's x
extern s32                  readyY2;        // corner 2's y
extern s32                  readyY3;        // corner 3's y
extern POLY_FT4             goQuads[2];     // per buffer: Map_StartReadyGo's right quad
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

#endif /* CDSTG005_MAP_005_ADLEHYDE_H */
