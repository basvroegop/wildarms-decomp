// 1C.h -- what cdgd08's 1C.c defines (BIN\CDGD.BIN entry 8; placeholder unit name, R7)

#ifndef CDGD08_1C_H
#define CDGD08_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C448( UnkCtx_80071C48 *ctx );
void func_8017C544( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C3EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C4D4( UnkCtx_80071C48 *ctx );
void func_8017C474( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
s32  func_8017C598( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, VECTOR *pos );
s32  func_8017CE7C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, VECTOR *pos );

#endif /* CDGD08_1C_H */
