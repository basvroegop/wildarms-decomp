// 1C.h -- what cdgd16's 1C.c defines (BIN\CDGD.BIN entry 16; placeholder unit name, R7)

#ifndef CDGD16_1C_H
#define CDGD16_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd16/data/1420.data.s)
extern s32                  D_8017D420[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D470; -1 ends a row
extern s32                  D_8017D440[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D470;     // a flag func_8017C01C sets


s32  func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
void func_8017C4F8( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C534( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C430( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C6F8( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C68C( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C578( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C478( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C5F4( btlCtx_t *ctx, UnkObj_8008E14C *obj );
s32  func_8017C758( btlCtx_t *ctx, VECTOR *pos );
s32  func_8017CAEC( btlCtx_t *ctx, VECTOR *pos );
s32  func_8017CF28( btlCtx_t *ctx );

#endif /* CDGD16_1C_H */
