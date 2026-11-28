// 5F98.h -- what cdstg089's map unit defines (src/cdstg089/5F98.c; placeholder names, R7)

#ifndef CDSTG089_5F98_H
#define CDSTG089_5F98_H

#include "cdstg/cdstg.h"

s32  func_8015570C( s32 kind );
s32  func_8015563C( unk800D2D38_t *rec );
void func_80154F98( s32 n );
void func_801551C8( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801553DC( s32 id );
void func_801554D0( unk800D2D38_t *rec );
void func_8015568C( unk800D2D38_t *rec );
void func_80155768( s32 n );
void func_80155820( unk800D2D38_t *rec );
void func_80155988( unk800D2D38_t *rec );
void func_80155A18( s32 id );
void func_80155A64( unk800D2D38_t *rec );
void func_80155ACC( s32 id );
void func_80155B18( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80155EA4[7];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80155F10[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG089_5F98_H */
