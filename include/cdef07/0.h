// 0.h -- what cdef07's 0.c defines (BIN\CDEF.BIN entry 7; placeholder unit name, R7)

#ifndef CDEF07_0_H
#define CDEF07_0_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef07/data/3CAC.data.s)
extern UnkRay_80086620      D_8017FCD4[64]; // the rays of func_8017CD74

s32  func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 n );
s32  func_8017C120( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                   s32 radius );
s32  func_8017C328( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                    s32 count, s32 arg5, s32 time );
s32  func_8017C488( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                    s32 arg4, s32 time );
s32  func_8017C5C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 arg3 );
void func_8017C988( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CAF0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC50( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CC78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017CC98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CD34( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CD54( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D3E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017CFD4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8017CD74( UnkPartData_80078DB0 *line, s32 n, UnkObj_8008E14C *obj );
void func_8017DB0C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_8017E4F0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_8017E128( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );

// this unit's .data (still asm)
extern CVECTOR D_8017FED4;      // the light colour of func_8017E4F0
extern CVECTOR D_8017FED8;      // the light colour of func_8017EA80

#endif /* CDEF07_0_H */
