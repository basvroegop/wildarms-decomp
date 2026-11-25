// 8B14C.h -- what 8B14C.c defines: the battle action handlers

#ifndef MAIN_8B14C_H
#define MAIN_8B14C_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

// this unit's .data and .sdata (still asm data)
extern s16 D_800CA658[6];       /* per unit kind: percentage, 0 = never */
extern s16 D_800CA664[5][3];
extern u8  D_800CA684[4];
extern s16 D_800D28D0[4];

//
// 8B14C.c
//
s32 func_8009BD6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 id );
s32 func_8009BE4C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009BF70( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009C0A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009C564( UnkCtx_80071C48 *ctx, s32 arg1 );
s32 func_8009C654( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CA04( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CDD0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CE78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009D60C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009D6A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8009D6CC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
UnkEntry_80015F2C *func_8009D824( s32 id );
s32 func_8009D840( s32 id );
s32 func_8009D888( s32 id );
u8 func_8009D8B4( s32 id );

#endif /* MAIN_8B14C_H */
