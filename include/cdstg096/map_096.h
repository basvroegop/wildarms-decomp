// map_096.h -- what cdstg096's map unit defines (src/cdstg096/map_096.c; invented names, R7)

#ifndef CDSTG096_MAP_096_H
#define CDSTG096_MAP_096_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_StartSparkSource( s32 n );
void Map_StepSparkSource( progRec_t *rec );
void Map_StepSpark( progRec_t *rec );
void Map_StartMirrorBackdrop( s32 n );
void Map_StepMirrorBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartActorSparks( s32 n );
void Map_StepActorSparks( progRec_t *rec );
void Map_StepActorSpark( progRec_t *rec );
void Map_StartSparkSourceB( s32 n );
void Map_StepSparkSourceB( progRec_t *rec );
void Map_StepSparkB( progRec_t *rec );
s32  Map_TakeActorSlot( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[7]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s16                  takenActorSlots[32]; // the actor slots in use (Map_TakeActorSlot)

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern POLY_FT4             mirrorBackdrops[2][2]; // per buffer: two textured quads
                                              // (Map_StartMirrorBackdrop)
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG096_MAP_096_H */
