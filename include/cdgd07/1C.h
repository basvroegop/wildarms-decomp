// 1C.h -- what cdgd07's 1C.c defines (BIN\CDGD.BIN entry 07; placeholder unit name, R7)

#ifndef CDGD07_1C_H
#define CDGD07_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C5BC( UnkCtx_80071C48 *ctx );
void func_8017C578( UnkCtx_80071C48 *ctx );
void func_8017C680( UnkCtx_80071C48 *ctx );
void func_8017C620( UnkCtx_80071C48 *ctx );
void func_8017C6C4( UnkCtx_80071C48 *ctx );
s32  func_8017C978( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CE9C( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD07_1C_H */
