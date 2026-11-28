// 50C4.h -- what cdstg080's map unit defines (src/cdstg080/50C4.c; placeholder names, R7)

#ifndef CDSTG080_50C4_H
#define CDSTG080_50C4_H

#include "cdstg/cdstg.h"

s32  func_80154AAC( s32 kind );
s32  func_80154968( unk800D2D38_t *rec );
void func_801540C4( s32 n );
void func_801542E0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801544DC( s32 n );
void func_801545C8( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801547EC( s32 n );
void func_801549B8( unk800D2D38_t *rec );
void func_80154B08( s32 n );
void func_80154BE0( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80154FF0[4];  // the handler table main dispatches through

#endif /* CDSTG080_50C4_H */
