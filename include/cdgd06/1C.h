// 1C.h -- what cdgd06's 1C.c defines (BIN\CDGD.BIN entry 06; placeholder unit name, R7)

#ifndef CDGD06_1C_H
#define CDGD06_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd06/data/1448.data.s)
extern u8                   D_8017D498;     // 1: one entry per start instead of 16

void func_8017C428( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C4B0( UnkCtx_80071C48 *ctx );
void func_8017C4F0( UnkCtx_80071C48 *ctx );
s32  func_8017D028( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );
void func_8017CAD8( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD06_1C_H */
