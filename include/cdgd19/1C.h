// 1C.h -- what cdgd19's 1C.c defines (BIN\CDGD.BIN entry 19; placeholder unit name, R7)

#ifndef CDGD19_1C_H
#define CDGD19_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C608( UnkCtx_80071C48 *ctx );
void func_8017C594( UnkCtx_80071C48 *ctx );
void func_8017C514( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8017CE58( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017C980( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017C8C8( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD19_1C_H */
