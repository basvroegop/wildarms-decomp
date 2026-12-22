// CCB8.h -- what cdstg051's map unit defines (src/cdstg051/CCB8.c; placeholder names, R7)

#ifndef CDSTG051_CCB8_H
#define CDSTG051_CCB8_H

#include "cdstg/cdstg.h"

s32  func_8015BD78( s32 kind );
void func_8015BDD4( s32 n );
void func_8015BE1C( void );
void func_8015C218( s32 id );
void func_8015BF20( s32 n );
void func_8015C084( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_8015C260( progRec_t *rec );
void func_8015C278( s32 n );
void func_8015C334( progRec_t *rec );
void func_8015C540( progRec_t *rec );
void func_8015C688( void );
void func_8015C670( void );
void func_8015BEA8( void );
s32  func_8015BCB8( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern SPRT                 D_8015C958[2];  // per buffer: func_8015BF20's sprite
extern POLY_FT4             D_8015C980[2][2];   // per buffer: func_8015BF20's two quads

// this unit's .data (still asm)
extern char                 *D_8015C904;    // the word func_8015BCB8 looks for ("Metal Bird")
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of func_8015C334's sparks

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015D428[2];  // per buffer: the draw mode of D_8015C958

#endif /* CDSTG051_CCB8_H */
