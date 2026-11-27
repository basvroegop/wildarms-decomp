// 1C.h -- what cdgd17's 1C.c defines (BIN\CDGD.BIN entry 17; placeholder unit name, R7)

#ifndef CDGD17_1C_H
#define CDGD17_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C4A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C524( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C594( UnkCtx_80071C48 *ctx );
s32  func_8017C90C( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017C854( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD17_1C_H */
