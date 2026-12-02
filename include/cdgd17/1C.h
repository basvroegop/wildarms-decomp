// 1C.h -- what cdgd17's 1C.c defines (BIN\CDGD.BIN entry 17; placeholder unit name, R7)

#ifndef CDGD17_1C_H
#define CDGD17_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern s32                  D_8017D5E0[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D650; -1 ends a row
extern s32                  D_8017D600[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern CVECTOR              D_8017D630[8];  // the colours func_8017C9C0 picks from (0 or 1
                                            // per channel)
extern u8                   D_8017D650;     // a flag func_8017C01C sets

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C4A0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C524( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C594( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C90C( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017C854( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017C604( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017CDE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017D278( UnkCtx_80071C48 *ctx, VECTOR *pos, VECTOR *dest );

#endif /* CDGD17_1C_H */
