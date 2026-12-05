// 0.h -- what cdef10's 0.c defines (BIN\CDEF.BIN entry 10; placeholder unit name, R7)

#ifndef CDEF10_0_H
#define CDEF10_0_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef10/data/36DC.data.s)
extern u8                   D_8017F6DC[8];  // the entry kinds of func_8017CC1C
extern u8                   D_8017F6E4[48]; // the model kinds of func_8017D1D8, by entry (guess:
                                            // the size runs to the next label)

s32  func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 n );
s32  func_8017C120( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                    s32 radius );
s32  func_8017C328( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                    s32 count, s32 arg5, s32 time );
s32  func_8017C488( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                    s32 arg4, s32 time );
s32  func_8017C5C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 time );
s32  func_8017C710( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 count, s32 arg4 );
void func_8017C854( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CBF4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CD74( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017CDA4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D770( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_8017EA98( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_8017E69C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_8017DD8C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );

// this unit's .data (still asm)
extern CVECTOR D_8017F714;      // the light colour of func_8017EA98

#endif /* CDEF10_0_H */
