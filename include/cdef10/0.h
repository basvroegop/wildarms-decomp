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

s32  func_8017C000( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 n );
s32  func_8017C120( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 kind,
                    s32 radius );
s32  func_8017C328( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 kind,
                    s32 count, s32 arg5, s32 time );
s32  func_8017C488( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 kind,
                    s32 arg4, s32 time );
s32  func_8017C5C4( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 time );
s32  func_8017C710( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 count, s32 arg4 );
void func_8017C854( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CBF4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CD74( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017CDA4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D770( btlCtx_t *ctx, btlEffect_t *rec );
void func_8017EA98( btlCtx_t *ctx, btlEffect_t *rec );
void func_8017E69C( btlCtx_t *ctx, btlEffect_t *rec );
void func_8017DD8C( btlCtx_t *ctx, btlEffect_t *rec );

// this unit's .data (still asm)
extern CVECTOR D_8017F714;      // the light colour of func_8017EA98

#endif /* CDEF10_0_H */
