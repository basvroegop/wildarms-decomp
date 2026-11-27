// 1C.h -- what cdgd02's 1C.c defines (BIN\CDGD.BIN entry 2; placeholder unit name, R7)

#ifndef CDGD02_1C_H
#define CDGD02_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd02/data/1A94.data.s)
extern u8                   D_8017DAF4;     // the repeat count of the effect starts, less one

void func_8017C854( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C820( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C660( UnkCtx_80071C48 *ctx );
void func_8017C610( UnkCtx_80071C48 *ctx );
void func_8017C7B8( UnkCtx_80071C48 *ctx );
void func_8017C730( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C6A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

#endif /* CDGD02_1C_H */
