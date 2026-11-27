// 20.h -- what cdgd01's 20.c defines (BIN\CDGD.BIN entry 1; placeholder unit name, R7)

#ifndef CDGD01_20_H
#define CDGD01_20_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd01/data/1B40.data.s)
extern u8                   D_8017DB98;     // the repeat count of the effect starts, less one

void func_8017C8BC( UnkCtx_80071C48 *ctx );
void func_8017C9DC( UnkCtx_80071C48 *ctx );
void func_8017C8FC( UnkCtx_80071C48 *ctx );
void func_8017CA1C( UnkCtx_80071C48 *ctx );
void func_8017C838( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C958( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

#endif /* CDGD01_20_H */
