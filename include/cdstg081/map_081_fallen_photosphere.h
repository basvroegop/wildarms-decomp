// map_081_fallen_photosphere.h -- what cdstg081's map unit defines
// (src/cdstg081/map_081_fallen_photosphere.c; invented names, R7)

#ifndef CDSTG081_MAP_081_FALLEN_PHOTOSPHERE_H
#define CDSTG081_MAP_081_FALLEN_PHOTOSPHERE_H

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
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG081_MAP_081_FALLEN_PHOTOSPHERE_H */
