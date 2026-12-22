// map_092.h -- what cdstg092's map unit defines (src/cdstg092/map_092.c; invented names, R7)

#ifndef CDSTG092_MAP_092_H
#define CDSTG092_MAP_092_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartFallers( s32 n );
void Map_StepFallers( progRec_t *rec );
void Map_StartRisingTower( s32 n );
void Map_StepRisingTower( progRec_t *rec );
void Map_StartRisers( s32 n );
void Map_StepRisers( progRec_t *rec );
void Map_StartSplashingActor( s32 n );
void Map_StepSplashingActor( progRec_t *rec );
void Map_StepSplash( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG092_MAP_092_H */
