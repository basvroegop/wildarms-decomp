// 55710.h -- what 55710.c defines

#ifndef MAIN_55710_H
#define MAIN_55710_H

#include "common.h"
#include "main/btl_local.h"

extern s16 D_800D3034;              // frame counter waited on by the 7D52C handlers

//
// 55710.c
//
void func_80066330( void );
void func_80067698( void );
void func_800689A4( UnkCtx_80071C48 *ctx, s32 arg1 );
void func_80068BF4( UnkCtx_80071C48 *ctx );
void func_80068108( void );
u_long *func_8006760C( s32 kind, s32 id );          // the loaded file id of kind 1..6
void func_80069604( s32 arg0, s32 arg1 );
void *func_8006BE7C( u_long *ot, void *prim );    // returns the next free primitive
s32  func_8006C054( s32 range, s32 chance );         // 1 when rand() % range < chance
s32  func_8006C250( UnkMove_8006C250 *move );

#endif /* MAIN_55710_H */
