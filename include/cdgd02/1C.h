// 1C.h -- what cdgd02's 1C.c defines (BIN\CDGD.BIN entry 2; placeholder unit name, R7)

#ifndef CDGD02_1C_H
#define CDGD02_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd02/data/1A94.data.s)
extern s32                  D_8017DA94[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017DAF4; -1 ends a row
extern s32                  D_8017DAB4[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern s32                  D_8017DAE8;     // the model's height when func_8017C01C's bob starts
extern u8                   D_8017DAF4;     // the repeat count of the effect starts, less one
extern VECTOR               D_8017DAF8;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017CA50

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8017C880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017D5D4( UnkCtx_80071C48 *ctx, VECTOR *pos );
void func_8017C854( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C820( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C660( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj, s32 arg2 );
void func_8017C610( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj, s32 arg2 );
void func_8017C7B8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C730( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C6A4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017CD60( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay );
s32  func_8017D260( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 times, s32 count, s32 kind0,
                    s32 kind1 );

#endif /* CDGD02_1C_H */
