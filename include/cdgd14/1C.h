// 1C.h -- what cdgd14's 1C.c defines (BIN\CDGD.BIN entry 14; placeholder unit name, R7)

#ifndef CDGD14_1C_H
#define CDGD14_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern s32                  D_8017D6BC[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D70C; -1 ends a row
extern s32                  D_8017D6DC[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D70C;     // a flag func_8017C01C sets
extern VECTOR               D_8017D710;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017CFF0

void func_8017C4F0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C578( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C5DC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017CAB8( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );
s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8017C63C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017CE14( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017D354( UnkCtx_80071C48 *ctx, VECTOR *pos, VECTOR *dest );

#endif /* CDGD14_1C_H */
