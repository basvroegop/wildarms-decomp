// 0.h -- what cdef06's 0.c defines (BIN\CDEF.BIN entry 6; placeholder unit name, R7)

#ifndef CDEF06_0_H
#define CDEF06_0_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef06/data/1E34.data.s)
extern u8 D_8017DE34[];         // effect kinds by id, from id 6 (func_8017C5FC) or 7 (func_8017C628)

s32  func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 time );
s32  func_8017C14C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 count, s32 arg4 );
void func_8017C290( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C328( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s16 time );
void func_8017C474( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C494( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2 );
void func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2 );

#endif /* CDEF06_0_H */
