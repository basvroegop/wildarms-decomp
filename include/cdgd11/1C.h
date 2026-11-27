// 1C.h -- what cdgd11's 1C.c defines (BIN\CDGD.BIN entry 11; placeholder unit name, R7)

#ifndef CDGD11_1C_H
#define CDGD11_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C4A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C52C( UnkCtx_80071C48 *ctx );
void func_8017C590( UnkCtx_80071C48 *ctx );
void func_8017C5CC( UnkCtx_80071C48 *ctx );
void func_8017CE30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

#endif /* CDGD11_1C_H */
