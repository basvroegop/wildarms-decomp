// 20.h -- what cdgd01's 20.c defines (BIN\CDGD.BIN entry 1; placeholder unit name, R7)

#ifndef CDGD01_20_H
#define CDGD01_20_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd01/data/1B40.data.s)
extern s32                  D_8017DB40[2][5];   // the animations of func_8017C020's steps, per
                                                // D_8017DB98; -1 ends a row
extern s32                  D_8017DB68[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern s32                  D_8017DBAC;     // func_8017C020's frame count, from step 0
extern u8                   D_8017DB98;     // the repeat count of the effect starts, less one
extern VECTOR               D_8017DB9C;     // guess: a colour for func_80088870 (r, g, b in
                                            // vx..vz), raised by func_8017CBF4

// the camera moves of func_8017C020: it passes all of them its model obj (retail sets a1), which
// only func_8017C838 and func_8017C958 read
void func_8017C8BC( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C9DC( btlCtx_t *ctx );
void func_8017C8FC( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017CA1C( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C838( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C958( btlCtx_t *ctx, UnkObj_8008E14C *obj );

s32  func_8017C020( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8017CA80( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos );
void func_8017CEBC( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay );
s32  func_8017D3BC( btlCtx_t *ctx, VECTOR *pos, SVECTOR *rot );
s32  func_8017D6C0( btlCtx_t *ctx, VECTOR *pos );

#endif /* CDGD01_20_H */
