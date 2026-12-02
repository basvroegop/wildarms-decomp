// 1C.h -- what cdgd00's 1C.c defines (BIN\CDGD.BIN entry 0; placeholder unit name, R7)

#ifndef CDGD00_1C_H
#define CDGD00_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly; asm/cdgd00/data/15B0.data.s)
extern u8                   D_8017D600;     // set by func_8017C01C from the command kind
extern VECTOR               D_8017D604;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017C580

void func_8017C428( UnkCtx_80071C48 *ctx );
void func_8017C370( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8017CE18( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017D140( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CEC4( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017C468( UnkCtx_80071C48 *ctx );
void func_8017C938( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD00_1C_H */
