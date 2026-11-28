// 1C.h -- what cdgd15's 1C.c defines (BIN\CDGD.BIN entry 15; placeholder unit name, R7)

#ifndef CDGD15_1C_H
#define CDGD15_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly; asm/cdgd15/data/1894.data.s)
extern s32                  D_8017D894[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D904; -1 ends a row
extern s32                  D_8017D8B4[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern CVECTOR              D_8017D8E4[8];  // model colours, one picked at random (func_8017D114)
extern u8                   D_8017D904;     // set by func_8017C01C when the command kind is over
                                            // 20; its object's extent is open

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C424( UnkCtx_80071C48 *ctx );
void func_8017C490( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C39C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017D360( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
void func_8017D0C0( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CA80( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CEBC( UnkCtx_80071C48 *ctx, VECTOR *pos );

#endif /* CDGD15_1C_H */
