// map_019_sealed_library.h -- what cdstg019's map unit defines
// (src/cdstg019/map_019_sealed_library.c; invented names, R7)

#ifndef CDSTG019_MAP_019_SEALED_LIBRARY_H
#define CDSTG019_MAP_019_SEALED_LIBRARY_H

#include "cdstg/cdstg.h"

s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartOrbiters( s32 n );
void Map_StepOrbiters( progRec_t *rec );
void Map_StartTwinkles( s32 n );
void Map_StepTwinkles( progRec_t *rec );
void Map_StepTrail( progRec_t *rec );
void Map_FillTrailRecs( void );
void Map_StartLoneOrbiter( s32 n );
void Map_SetOrbiterPath( progRec_t *rec, s16 angle, s16 x, s16 y );
void Map_StepLoneOrbiterPath( progRec_t *rec );
void Map_StepLoneOrbiterRise( progRec_t *rec );
void Map_MovePartyToMap20( void );
void Map_SpawnTrail( progRec_t *src, s16 rise );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG019_MAP_019_SEALED_LIBRARY_H */
