// 1058C.h -- what cdstg067's map unit defines (src/cdstg067/1058C.c; placeholder names, R7)

#ifndef CDSTG067_1058C_H
#define CDSTG067_1058C_H

#include "cdstg/cdstg.h"

void func_8015F58C( void );
s32  func_8015F6D8( progRec_t *rec );
void func_8015F728( progRec_t *rec );
void func_8015F77C( s32 id );
s32  func_8015F914( void );
void func_8015FF0C( void );
void func_8015FEF4( void );
void func_8015F850( s32 id );
void func_8015F7DC( void );
void func_8015F5F8( s32 n );
void func_8015F7C4( progRec_t *rec );
void func_8015F89C( progRec_t *rec );
void func_8015F948( s32 n, fldActor_t *actor );
void func_8015FBEC( s32 n, fldActor_t *actor );
void func_8015FF20( void );
void func_8015FF74( void );
void func_8015FFF4( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s8                   D_80160390[32]; // the shake of func_8015F948's actor: x offsets

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern layerSpot_t          *D_80160448[5]; // the party's spot lists, by script variable 0
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern s16                  D_80160E98[31]; // the kept unk_19 of the map's rectangles

#endif /* CDSTG067_1058C_H */
