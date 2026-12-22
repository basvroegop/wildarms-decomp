// A6A0.h -- what cdstg061's map unit defines (src/cdstg061/A6A0.c; placeholder names, R7)

#ifndef CDSTG061_A6A0_H
#define CDSTG061_A6A0_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_PushTouchedActor( void );
void Map_SetFlag( s32 n );
void Map_TakeActorItem( void );
void Map_StartPartyWalkOff( s32 id );
void Map_StartKnockBack( s32 id );
void Map_StartActorBounce( s32 n );
void Map_StepActorBounce( progRec_t *rec );
void Map_StartActorWalkOff( s32 n );
void Map_StepActorWalkOff( progRec_t *rec );
void Map_StepPartyWalkOff( progRec_t *rec );
void Map_StepKnockBack( progRec_t *rec );
void Map_PutActorsBehindMap( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG061_A6A0_H */
