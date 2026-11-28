// 3B24.h -- what cdstg083's map unit defines (src/cdstg083/3B24.c; placeholder names, R7)

#ifndef CDSTG083_3B24_H
#define CDSTG083_3B24_H

#include "cdstg/cdstg.h"

s32  func_80153858( s32 kind );
s32  func_80153A4C( unk800D2D38_t *rec );
void func_80152B24( s32 n );
void func_80152C2C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801530C0( s32 n );
void func_80153240( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80153988( s32 n );
void func_80153A9C( unk800D2D38_t *rec );
void func_80153C70( s32 n );
void func_80153E00( unk800D2D38_t *rec );
void func_80153EE0( unk800D2D38_t *rec );
void func_80153F8C( unk800D2D38_t *rec );
void func_80154038( s32 n );
void func_801540F4( unk800D2D38_t *rec );
void func_801541A8( s32 n );
void func_8015426C( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801547FC[8];  // the handler table main dispatches through

#endif /* CDSTG083_3B24_H */
