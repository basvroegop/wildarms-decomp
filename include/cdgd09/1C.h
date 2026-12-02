// 1C.h -- what cdgd09's 1C.c defines (BIN\CDGD.BIN entry 9; placeholder unit name, R7)

#ifndef CDGD09_1C_H
#define CDGD09_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern s32                  D_8017D254[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D2C4; -1 ends a row
extern s32                  D_8017D274[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern CVECTOR              D_8017D2A4[8];  // the colours func_8017C8FC picks from (0 or 1
                                            // per channel)
extern u8                   D_8017D2C4;     // a flag func_8017C01C sets
extern VECTOR               D_8017D2C8;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017CF0C

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C4AC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C534( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C598( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C600( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017CD24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017C844( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD09_1C_H */
