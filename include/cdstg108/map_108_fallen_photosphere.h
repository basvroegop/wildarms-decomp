// map_108_fallen_photosphere.h -- what cdstg108's map unit defines
// (src/cdstg108/map_108_fallen_photosphere.c; invented names, R7)

#ifndef CDSTG108_MAP_108_FALLEN_PHOTOSPHERE_H
#define CDSTG108_MAP_108_FALLEN_PHOTOSPHERE_H

#include "cdstg/cdstg.h"

void Map_StartRedFlicker( s32 n );
void Map_StepRedFlicker( progRec_t *rec );
void Map_StartLightning( s32 n );
void Map_StepLightning( progRec_t *rec );
void Map_StartSparkSource( s32 n );
void Map_StepSparkSource( progRec_t *rec );
void Map_StepSpark( progRec_t *rec );
void Map_SetFade( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG108_MAP_108_FALLEN_PHOTOSPHERE_H */
