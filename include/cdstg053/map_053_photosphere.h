// map_053_photosphere.h -- what cdstg053's map unit defines (src/cdstg053/map_053_photosphere.c;
// invented names, R7)

#ifndef CDSTG053_MAP_053_PHOTOSPHERE_H
#define CDSTG053_MAP_053_PHOTOSPHERE_H

#include "cdstg/cdstg.h"

s32  Map_IsAnimDone( progRec_t *rec );
s32  Map_GetJumpState( void );
void Map_StepLeaderAnim( progRec_t *rec );
void Map_StartKnockBack( s32 id );
void Map_StepKnockBack( progRec_t *rec );
void Map_StartMirrorScroll( s32 n );
void Map_StepMirrorScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ActorSway( s32 n, fldActor_t *actor );
void Map_StartLeaderAnim( s32 n );
void Map_HurtParty( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StartLeaderAnim's

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             mirrorScrollQuads[2][6]; // per buffer: Map_StartMirrorScroll's six
                                                     // quads

#endif /* CDSTG053_MAP_053_PHOTOSPHERE_H */
