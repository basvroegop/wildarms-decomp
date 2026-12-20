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
s32 func_8009BD6C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 id );
s32 func_8009BE4C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009BF70( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009C0A0( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009C564( btlCtx_t *ctx, s32 arg1 );
s32 func_8009C654( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CA04( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CDD0( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CE78( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009D60C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009D6A0( btlCtx_t *ctx, btlUnit_t *unit );
void func_8009D6CC( btlCtx_t *ctx, btlUnit_t *unit );
UnkEntry_80015F2C *func_8009D824( s32 id );
s32 func_8009D840( s32 id );
s32 func_8009D888( s32 id );
u8 func_8009D8B4( s32 id );

#endif /* MAIN_8B14C_H */
