// 1C.h -- what cdgd10's 1C.c defines (BIN\CDGD.BIN entry 10; placeholder unit name, R7)

#ifndef CDGD10_1C_H
#define CDGD10_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern CVECTOR              D_8017DA88[8];  // model colours, one picked at random (func_8017D7E4)

void func_8017C4A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C604( UnkCtx_80071C48 *ctx );
void func_8017C598( UnkCtx_80071C48 *ctx );
void func_8017C528( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D798( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CB98( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD10_1C_H */
