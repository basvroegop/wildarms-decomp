// 1C.h -- what cdgd09's 1C.c defines (BIN\CDGD.BIN entry 9; placeholder unit name, R7)

#ifndef CDGD09_1C_H
#define CDGD09_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C4AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C534( UnkCtx_80071C48 *ctx );
void func_8017C598( UnkCtx_80071C48 *ctx );
s32  func_8017C844( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD09_1C_H */
