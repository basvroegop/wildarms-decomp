// 1C.h -- what cdgd03's 1C.c defines (BIN\CDGD.BIN entry 3; placeholder unit name, R7)

#ifndef CDGD03_1C_H
#define CDGD03_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd03/data/1A30.data.s)
extern s32                  D_8017DA30[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017DA80; -1 ends a row
extern s32                  D_8017DA50[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017DA80;     // the kind func_8017C01C sets (0, 1); func_8017D018
                                            // starts its effect that many times plus one
extern VECTOR               D_8017DA84;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017CC58

void func_8017C794( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C860( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C7F8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C8A8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C910( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C708( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8017C97C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017D518( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017D018( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD03_1C_H */
