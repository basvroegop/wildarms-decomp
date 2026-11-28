// 1C.h -- what cdgd18's 1C.c defines (BIN\CDGD.BIN entry 18; placeholder unit name, R7)

#ifndef CDGD18_1C_H
#define CDGD18_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd18/data/18EC.data.s)
extern s32                  D_8017D8EC[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D93C; -1 ends a row
extern s32                  D_8017D90C[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D93C;     // a flag func_8017C01C sets

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C52C( UnkCtx_80071C48 *ctx );
void func_8017C568( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C5C8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C49C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017CBB4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017D0E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017D480( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD18_1C_H */
