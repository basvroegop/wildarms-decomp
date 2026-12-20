// 1C.h -- what cdgd11's 1C.c defines (BIN\CDGD.BIN entry 11; placeholder unit name, R7)

#ifndef CDGD11_1C_H
#define CDGD11_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern s32                  D_8017DAC8[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017DB18; -1 ends a row
extern s32                  D_8017DAE8[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017DB18;     // a flag func_8017C01C sets
extern VECTOR               D_8017DB1C;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017C780

s32  func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
void func_8017C4A4( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C52C( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C590( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C5CC( btlCtx_t *ctx, UnkObj_8008E14C *obj );
s32  func_8017CBF8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos );
s32  func_8017D7B0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CE30( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDGD11_1C_H */
