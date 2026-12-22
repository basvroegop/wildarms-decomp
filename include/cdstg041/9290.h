// 9290.h -- what cdstg041's map unit defines (src/cdstg041/9290.c; placeholder names, R7)

#ifndef CDSTG041_9290_H
#define CDSTG041_9290_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_SetFlag( s32 n );
s32  Map_IsAnimDone( progRec_t *rec );
s32  Map_GetJumpState( void );
void Map_TakeActorItem( void );
void Map_StartKnockBack( s32 id );
void Map_SpawnOneShot( SVECTOR pos );
void Map_StartTiledBackdrop( s32 n );
void Map_StepTiledBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ResetDrifter( progRec_t *rec );
void Map_StartDriftField( s32 n );
void Map_StepDriftField( progRec_t *rec );
void Map_StartGroupRisers( s32 n );
void Map_StepGroupRisers( progRec_t *rec );
void Map_StartScreenBurst( s32 n );
void Map_StepScreenBurst( progRec_t *rec );
void Map_StepKnockBack( progRec_t *rec );
void Map_StartSinkers( s32 n );
void Map_StepSinkers( progRec_t *rec );
void Map_StepOneShot( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[7]; // the program's effects, by number

// this unit's .data (still asm)
extern s16                  D_80159798[3];  // the x of Map_StartSinkers's animations
extern s16                  D_801597A0[3];  // the unk_10 of its records
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern s32                  D_8015A214;     // cleared by Map_StartGroupRisers
extern s32                  D_8015A218;     // -64 from Map_StartGroupRisers
extern DR_MODE              D_8015A228[2];      // per buffer: Map_StartTiledBackdrop's draw mode
extern SPRT                 D_8015A240[2][4];   // per buffer: its four sprites

#endif /* CDSTG041_9290_H */
