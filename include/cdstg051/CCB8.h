// CCB8.h -- what cdstg051's map unit defines (src/cdstg051/CCB8.c; placeholder names, R7)

#ifndef CDSTG051_CCB8_H
#define CDSTG051_CCB8_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_SetFlag( s32 n );
void Map_TakeActorItem( void );
void Map_StartKnockBack( s32 id );
void func_8015BF20( s32 n );
void func_8015C084( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StepKnockBack( progRec_t *rec );
void Map_StartSparkSource( s32 n );
void Map_StepSparkSource( progRec_t *rec );
void Map_StepSpark( progRec_t *rec );
void Map_ClearPushSound( void );
void Map_SetPushSound( void );
void Map_ReleaseActors( void );
s32  Map_IsText0Emiko( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern SPRT                 D_8015C958[2];  // per buffer: func_8015BF20's sprite
extern POLY_FT4             D_8015C980[2][2];   // per buffer: func_8015BF20's two quads

// this unit's .data (still asm)
extern char                 *D_8015C904;    // the word Map_IsText0Emiko looks for ("Metal Bird")
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StepSparkSource's
                                             // sparks

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015D428[2];  // per buffer: the draw mode of D_8015C958

#endif /* CDSTG051_CCB8_H */
