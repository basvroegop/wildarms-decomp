// 1058C.h -- what cdstg067's map unit defines (src/cdstg067/1058C.c; placeholder names, R7)

#ifndef CDSTG067_1058C_H
#define CDSTG067_1058C_H

#include "cdstg/cdstg.h"

void func_8015F58C( void );
s32  func_8015F6D8( unk800D2D38_t *rec );
void func_8015F728( unk800D2D38_t *rec );
void func_8015F77C( s32 id );
s32  func_8015F914( void );
void func_8015FF0C( void );
void func_8015FEF4( void );
void func_8015F850( s32 id );
void func_8015F7DC( void );
void func_8015F5F8( s32 n );
void func_8015F7C4( unk800D2D38_t *rec );
void func_8015F89C( unk800D2D38_t *rec );
void func_8015F948( s32 n, UnkActor_8003ADE8 *actor );
void func_8015FBEC( s32 n, UnkActor_8003ADE8 *actor );
void func_8015FF20( void );
void func_8015FF74( void );
void func_8015FFF4( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s8                   D_80160390[32]; // the shake of func_8015F948's actor: x offsets

// this unit's .data
extern unkStageHandler_t    D_801603B0[5];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unkStageSpot_t       *D_80160448[5]; // the party's spot lists, by script variable 0
extern unk800D2D38_t D_80160490[32];    // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_80160890[32]; // the animation records of the records
extern s16                  D_80160E98[31]; // the kept unk_19 of the map's rectangles

#endif /* CDSTG067_1058C_H */
