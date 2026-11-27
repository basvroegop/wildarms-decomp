// 1C.h -- what cdgd18's 1C.c defines (BIN\CDGD.BIN entry 18; placeholder unit name, R7)

#ifndef CDGD18_1C_H
#define CDGD18_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C52C( UnkCtx_80071C48 *ctx );
void func_8017C568( UnkCtx_80071C48 *ctx );
void func_8017C5C8( UnkCtx_80071C48 *ctx );
void func_8017C49C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8017D480( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD18_1C_H */
