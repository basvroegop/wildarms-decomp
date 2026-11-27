// 1C.h -- what cdgd03's 1C.c defines (BIN\CDGD.BIN entry 3; placeholder unit name, R7)

#ifndef CDGD03_1C_H
#define CDGD03_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd03/data/1A30.data.s)
extern u8                   D_8017DA80;     // the repeat count of the effect starts, less one

void func_8017C794( UnkCtx_80071C48 *ctx );
void func_8017C860( UnkCtx_80071C48 *ctx );
void func_8017C7F8( UnkCtx_80071C48 *ctx );
void func_8017C8A8( UnkCtx_80071C48 *ctx );
void func_8017C910( UnkCtx_80071C48 *ctx );
void func_8017C708( UnkCtx_80071C48 *ctx );

#endif /* CDGD03_1C_H */
