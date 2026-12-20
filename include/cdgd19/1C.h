// 1C.h -- what cdgd19's 1C.c defines (BIN\CDGD.BIN entry 19; placeholder unit name, R7)

#ifndef CDGD19_1C_H
#define CDGD19_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern s32                  D_8017D8E4[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D954; -1 ends a row
extern s32                  D_8017D904[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern CVECTOR              D_8017D934[8];  // the colours func_8017CA30 picks from (0 or 1
                                            // per channel)
extern u8                   D_8017D954;     // a flag func_8017C01C sets

void func_8017C608( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C594( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C514( btlCtx_t *ctx, UnkObj_8008E14C *obj );
s32  func_8017CE58( btlCtx_t *ctx, VECTOR *pos );
s32  func_8017C980( btlCtx_t *ctx, VECTOR *pos );
s32  func_8017C8C8( btlCtx_t *ctx, VECTOR *pos );
s32  func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8017C678( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017D0EC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos );
s32  func_8017D57C( btlCtx_t *ctx, VECTOR *pos, VECTOR *dest );

#endif /* CDGD19_1C_H */
