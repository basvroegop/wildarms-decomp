// 9290.h -- what cdstg041's map unit defines (src/cdstg041/9290.c; placeholder names, R7)

#ifndef CDSTG041_9290_H
#define CDSTG041_9290_H

#include "cdstg/cdstg.h"

s32  func_801582B8( s32 kind );
void func_80158314( s32 n );
s32  func_80159240( unk800D2D38_t *rec );
s32  func_80158290( void );
void func_8015835C( void );
void func_8015911C( s32 id );
void func_801583E8( s32 n );
void func_80158518( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801587F4( s32 n );
void func_80158914( unk800D2D38_t *rec );
void func_80158A8C( s32 n );
void func_80158BB8( unk800D2D38_t *rec );
void func_80158EC8( s32 n );
void func_80159000( unk800D2D38_t *rec );
void func_80159164( unk800D2D38_t *rec );
void func_801592B8( s32 n );
void func_80159394( unk800D2D38_t *rec );
void func_80159290( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801597A8[7];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80159810[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG041_9290_H */
