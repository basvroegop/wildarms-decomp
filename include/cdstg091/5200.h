// 5200.h -- what cdstg091's map unit defines (src/cdstg091/5200.c; placeholder names, R7)

#ifndef CDSTG091_5200_H
#define CDSTG091_5200_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_StartSparkSource( s32 n );
void Map_StepSparkSource( progRec_t *rec );
void Map_StepSpark( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StepSparkSource's

#endif /* CDSTG091_5200_H */
