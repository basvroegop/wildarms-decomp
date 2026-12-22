// map_051_epitaph_sea.h -- what cdstg051's map unit defines (src/cdstg051/map_051_epitaph_sea.c;
// invented names, R7)

#ifndef CDSTG051_MAP_051_EPITAPH_SEA_H
#define CDSTG051_MAP_051_EPITAPH_SEA_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_SetFlag( s32 n );
void Map_TakeActorItem( void );
void Map_StartKnockBack( s32 id );
void Map_StartStillBackdrop( s32 n );
void Map_StepStillBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StepKnockBack( progRec_t *rec );
void Map_StartSparkSource( s32 n );
void Map_StepSparkSource( progRec_t *rec );
void Map_StepSpark( progRec_t *rec );
void Map_ClearPushSound( void );
void Map_SetPushSound( void );
void Map_ReleaseActors( void );
s32  Map_IsNameRight( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern SPRT                 stillBackdrops[2]; // per buffer: Map_StartStillBackdrop's sprite
extern POLY_FT4             stillBackdropQuads[2][2]; // per buffer: Map_StartStillBackdrop's two
                                                      // quads

// this unit's .data (still asm)
extern char                 *rightName;     // the word Map_IsNameRight looks for ("Metal Bird")
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StepSparkSource's
                                             // sparks

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              stillBackdropModes[2]; // per buffer: the draw mode of stillBackdrops

#endif /* CDSTG051_MAP_051_EPITAPH_SEA_H */
