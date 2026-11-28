// 7060.h -- what cdstg109's map unit defines (src/cdstg109/7060.c; placeholder names, R7)

#ifndef CDSTG109_7060_H
#define CDSTG109_7060_H

#include "cdstg/cdstg.h"

s32  func_8015626C( s32 kind );
void func_80156060( s32 n );
void func_80156150( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801562C8( s32 n );
void func_80156380( unk800D2D38_t *rec );
void func_8015642C( s32 n );
void func_80156648( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015679C( s32 n );
void func_80156870( unk800D2D38_t *rec );
void func_80156B3C( s32 n );
void func_80156CF0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80157310( s32 n );
void func_801573CC( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157A7C[6];  // the handler table main dispatches through

#endif /* CDSTG109_7060_H */
