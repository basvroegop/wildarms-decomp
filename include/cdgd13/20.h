// 20.h -- what cdgd13's 20.c defines (BIN\CDGD.BIN entry 13; placeholder unit name, R7)

#ifndef CDGD13_20_H
#define CDGD13_20_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd13/data/1E28.data.s)
extern s32                  D_8017DE28[2][5];   // the animations of func_8017C020's steps, per
                                                // D_8017DE80; -1 ends a row
extern s32                  D_8017DE50[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017DE80;     // the repeat count of the effect starts, less one
extern VECTOR               D_8017DE84;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017CF70

s32  func_8017C020( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
void func_8017C538( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C6F0( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C628( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C68C( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C5BC( btlCtx_t *ctx, btlUnit_t *unit );
s32  func_8017CD24( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017D880( btlCtx_t *ctx, btlUnit_t *target, VECTOR *pos );
void func_8017C844( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017CE84( btlCtx_t *ctx, VECTOR *pos );
void func_8017D34C( btlCtx_t *ctx, VECTOR *pos, s32 delay );

#endif /* CDGD13_20_H */
