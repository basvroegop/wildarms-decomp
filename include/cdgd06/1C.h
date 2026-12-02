// 1C.h -- what cdgd06's 1C.c defines (BIN\CDGD.BIN entry 06; placeholder unit name, R7)

#ifndef CDGD06_1C_H
#define CDGD06_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd06/data/1448.data.s)
extern s32                  D_8017D448[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D498; -1 ends a row
extern s32                  D_8017D468[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D498;     // 1: one entry per start instead of 16
extern VECTOR               D_8017D49C;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017C7D8

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C428( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C558( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C4B0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C4F0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C5A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017D028( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );
void func_8017CAD8( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD06_1C_H */
