// 79A4.h -- what cdstg096's map unit defines (src/cdstg096/79A4.c; placeholder names, R7)

#ifndef CDSTG096_79A4_H
#define CDSTG096_79A4_H

#include "cdstg/cdstg.h"

s32  func_80156EF4( s32 kind );
void func_801569A4( s32 n );
void func_80156A00( unk800D2D38_t *rec );
void func_80156C24( unk800D2D38_t *rec );
void func_80156C9C( s32 n );
void func_80156D70( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80156F94( s32 n );
void func_80156FFC( unk800D2D38_t *rec );
void func_8015724C( unk800D2D38_t *rec );
void func_80157384( s32 n );
void func_801573E0( unk800D2D38_t *rec );
void func_801575C8( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157958[7];  // the handler table main dispatches through

#endif /* CDSTG096_79A4_H */
