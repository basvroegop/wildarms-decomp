// map_088.h -- what cdstg088's map unit defines (src/cdstg088/map_088.c; invented names, R7)

#ifndef CDSTG088_MAP_088_H
#define CDSTG088_MAP_088_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
s32  Map_IsAnimDone( progRec_t *rec );
void Map_StepActorAnim( progRec_t *rec );
void Map_StartActorGlide( s32 n );
void Map_StepActorGlide( progRec_t *rec );
void Map_StartActorAnim( s32 n );
void Map_StartSparkSource( s32 n );
void Map_StepSparkSource( progRec_t *rec );
void Map_StepSpark( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StepSparkSource's
                                             // sparks

#endif /* CDSTG088_MAP_088_H */
