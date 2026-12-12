// 1C.h -- what cdgd10's 1C.c defines (BIN\CDGD.BIN entry 10; placeholder unit name, R7)

#ifndef CDGD10_1C_H
#define CDGD10_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd10/data/1A38.data.s)
extern s32                  D_8017DA38[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017DAA8; -1 ends a row
extern s32                  D_8017DA58[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern CVECTOR              D_8017DA88[8];  // model colours, one picked at random (func_8017D7E4)

extern u8                   D_8017DAA8;     // a flag func_8017C01C sets
extern u8                   D_8017DAAC;     // set once func_8017C01C started its effect
extern s32                  D_8017DAB0[3];  // func_8017D16C's colour (func_80088870): r, g
                                            // and b, 0x1000 up by 0x80 a frame to 0x4000

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C4A4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C604( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C598( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C528( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017D044( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017D554( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D798( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CB98( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD10_1C_H */
