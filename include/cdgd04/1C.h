// 1C.h -- what cdgd04's 1C.c defines (BIN\CDGD.BIN entry 4; placeholder unit name, R7)

#ifndef CDGD04_1C_H
#define CDGD04_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C930( UnkCtx_80071C48 *ctx );
void func_8017C7E8( UnkCtx_80071C48 *ctx );
void func_8017C6AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C780( UnkCtx_80071C48 *ctx );
void func_8017C70C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C830( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C8B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

#endif /* CDGD04_1C_H */
