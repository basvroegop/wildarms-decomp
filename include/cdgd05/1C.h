// 1C.h -- what cdgd05's 1C.c defines (BIN\CDGD.BIN entry 5; placeholder unit name, R7)

#ifndef CDGD05_1C_H
#define CDGD05_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd05/data/1B2C.data.s)
extern s32                  D_8017DB2C[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017DB7C; -1 ends a row
extern s32                  D_8017DB4C[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017DB7C;     // a flag func_8017C01C sets; its object's extent
                                            // is open

s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8017C444( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C4E4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C480( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C3BC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C528( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017C79C( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CA98( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );
s32  func_8017D6EC( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017D280( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CF24( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );

#endif /* CDGD05_1C_H */
