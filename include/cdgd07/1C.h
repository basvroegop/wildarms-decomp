// 1C.h -- what cdgd07's 1C.c defines (BIN\CDGD.BIN entry 07; placeholder unit name, R7)

#ifndef CDGD07_1C_H
#define CDGD07_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd07/data/1218.data.s)
extern s32                  D_8017D218[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D268; -1 ends a row
extern s32                  D_8017D238[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D268;     // set by func_8017C01C when the command kind is
                                            // below 21
extern s32                  D_8017D27C;     // frames since func_8017C01C's effect cue

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C5BC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C578( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C680( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C620( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C6C4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C728( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017CA78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017C978( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CE9C( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD07_1C_H */
