// 1C.h -- what cdgd08's 1C.c defines (BIN\CDGD.BIN entry 8; placeholder unit name, R7)

#ifndef CDGD08_1C_H
#define CDGD08_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd08/data/12BC.data.s)
extern s32                  D_8017D2BC[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D30C; -1 ends a row
extern s32                  D_8017D2DC[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D30C;     // a flag func_8017C01C sets

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C448( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C544( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C3EC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C4D4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C474( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C598( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, VECTOR *pos );
s32  func_8017C9DC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017CE7C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, VECTOR *pos );

#endif /* CDGD08_1C_H */
