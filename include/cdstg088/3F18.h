// 3F18.h -- what cdstg088's map unit defines (src/cdstg088/3F18.c; placeholder names, R7)

#ifndef CDSTG088_3F18_H
#define CDSTG088_3F18_H

#include "cdstg/cdstg.h"

s32  func_80152F18( s32 kind );
s32  func_801532DC( unk800D2D38_t *rec );
void func_8015332C( unk800D2D38_t *rec );
void func_80152F74( s32 n );
void func_801530AC( unk800D2D38_t *rec );
void func_8015318C( s32 n );
void func_80153380( s32 n );
void func_8015343C( unk800D2D38_t *rec );
void func_80153648( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801539E0[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80153A30[32]; // the records main runs the program for
extern unkActorAnim_t       D_80153E30[32]; // per record: the animation of func_8015343C's sparks

#endif /* CDSTG088_3F18_H */
