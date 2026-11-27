// 1C.h -- what cdgd14's 1C.c defines (BIN\CDGD.BIN entry 14; placeholder unit name, R7)

#ifndef CDGD14_1C_H
#define CDGD14_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C4F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C578( UnkCtx_80071C48 *ctx );
void func_8017C5DC( UnkCtx_80071C48 *ctx );
s32  func_8017CAB8( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );

#endif /* CDGD14_1C_H */
