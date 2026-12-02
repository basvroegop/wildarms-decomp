// 20.h -- what cdgd12's 20.c defines (BIN\CDGD.BIN entry 12; placeholder unit name, R7)

#ifndef CDGD12_20_H
#define CDGD12_20_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd12/data/16BC.data.s)
extern s32                  D_8017D6BC[2][4];   // the animations of func_8017C020's steps, per
                                                // D_8017D70C; -1 ends a row
extern s32                  D_8017D6DC[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D70C;     // a flag func_8017C020 sets

s32  func_8017C020( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C604( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C514( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C47C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C57C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C668( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017CE30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017CA14( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );
s32  func_8017D270( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 n );

#endif /* CDGD12_20_H */
