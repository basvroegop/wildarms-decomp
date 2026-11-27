// 1C.h -- what cdgd20's 1C.c defines (BIN\CDGD.BIN entry 20; placeholder unit name, R7)

#ifndef CDGD20_1C_H
#define CDGD20_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C4BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C544( UnkCtx_80071C48 *ctx );
void func_8017C610( UnkCtx_80071C48 *ctx );
void func_8017C5A8( UnkCtx_80071C48 *ctx );
void func_8017C674( UnkCtx_80071C48 *ctx );
void func_8017C6DC( UnkCtx_80071C48 *ctx );

#endif /* CDGD20_1C_H */
