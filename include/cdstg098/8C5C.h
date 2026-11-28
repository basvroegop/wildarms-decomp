// 8C5C.h -- what cdstg098's map unit defines (src/cdstg098/8C5C.c; placeholder names, R7)

#ifndef CDSTG098_8C5C_H
#define CDSTG098_8C5C_H

#include "cdstg/cdstg.h"

s32  func_80157E68( s32 kind );
void func_80157C5C( s32 n );
void func_80157D4C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80157EC4( s32 n );
void func_80157F7C( unk800D2D38_t *rec );
void func_80158028( s32 n );
void func_80158244( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80158398( s32 n );
void func_8015846C( unk800D2D38_t *rec );
void func_80158738( s32 n );
void func_801588EC( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80158F0C( s32 n );
void func_80158FC8( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80159678[6];  // the handler table main dispatches through

#endif /* CDSTG098_8C5C_H */
