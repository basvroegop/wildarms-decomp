// 0.h -- what cdef06's 0.c defines (BIN\CDEF.BIN entry 6; placeholder unit name, R7)

#ifndef CDEF06_0_H
#define CDEF06_0_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef06/data/1E34.data.s)
extern u8 D_8017DE34[];         // effect kinds by id, from id 6 (func_8017C5FC) or 7 (func_8017C628)
extern CVECTOR D_8017DE54;      // the light colour of func_8017CF60

s32  func_8017C000( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 time );
s32  func_8017C14C( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 count, s32 arg4 );
void func_8017C290( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C2B4( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C2D8( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C2FC( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C328( btlCtx_t *ctx, btlUnit_t *unit, s16 time );
void func_8017C474( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C494( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C5FC( btlCtx_t *ctx, btlUnit_t *target, s32 arg2 );
void func_8017C628( btlCtx_t *ctx, btlUnit_t *target, s32 arg2 );
s32  func_8017CB60( btlCtx_t *ctx, btlEffect_t *rec );
void func_8017CF60( btlCtx_t *ctx, btlEffect_t *rec );
void func_8017DA38( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF06_0_H */
