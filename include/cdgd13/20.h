// 20.h -- what cdgd13's 20.c defines (BIN\CDGD.BIN entry 13; placeholder unit name, R7)

#ifndef CDGD13_20_H
#define CDGD13_20_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd13/data/1E28.data.s)
extern u8                   D_8017DE80;     // the repeat count of the effect starts, less one

void func_8017C538( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C6F0( UnkCtx_80071C48 *ctx );
void func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C68C( UnkCtx_80071C48 *ctx );
void func_8017C5BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C844( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

#endif /* CDGD13_20_H */
