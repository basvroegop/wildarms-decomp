// 1C.h -- what cdgd04's 1C.c defines (BIN\CDGD.BIN entry 4; placeholder unit name, R7)

#ifndef CDGD04_1C_H
#define CDGD04_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern s32                  D_8017D3E8[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D438; -1 ends a row
extern s32                  D_8017D408[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D438;     // a flag func_8017C01C sets
extern u8                   D_8017D43C;     // set once func_8017C01C has started the effect

void func_8017C930( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C7E8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C6AC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C780( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C70C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C830( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
void func_8017C8B0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj );
s32  func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8017C974( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos, s32 dy, s32 dz );
void func_8017CC28( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos );
s32  func_8017D0A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

#endif /* CDGD04_1C_H */
