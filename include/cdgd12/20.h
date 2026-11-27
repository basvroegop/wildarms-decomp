// 20.h -- what cdgd12's 20.c defines (BIN\CDGD.BIN entry 12; placeholder unit name, R7)

#ifndef CDGD12_20_H
#define CDGD12_20_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C604( UnkCtx_80071C48 *ctx );
void func_8017C514( UnkCtx_80071C48 *ctx );
void func_8017C47C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C57C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8017CA14( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );

#endif /* CDGD12_20_H */
