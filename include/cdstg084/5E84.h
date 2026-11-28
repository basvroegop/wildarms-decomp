// 5E84.h -- what cdstg084's map unit defines (src/cdstg084/5E84.c; placeholder names, R7)

#ifndef CDSTG084_5E84_H
#define CDSTG084_5E84_H

#include "cdstg/cdstg.h"

s32  func_80155C40( s32 kind );
void func_80154E84( s32 n );
void func_80155250( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80155844( s32 n );
void func_80155900( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80155C9C( s32 n );
void func_80155CF8( unk800D2D38_t *rec );
void func_8015608C( s32 n );
void func_801560F4( unk800D2D38_t *rec );
void func_80156350( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801567A4[5];  // the handler table main dispatches through

#endif /* CDSTG084_5E84_H */
