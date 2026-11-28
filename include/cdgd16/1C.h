// 1C.h -- what cdgd16's 1C.c defines (BIN\CDGD.BIN entry 16; placeholder unit name, R7)

#ifndef CDGD16_1C_H
#define CDGD16_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

void func_8017C4F8( UnkCtx_80071C48 *ctx );
void func_8017C534( UnkCtx_80071C48 *ctx );
void func_8017C430( UnkCtx_80071C48 *ctx );
void func_8017C6F8( UnkCtx_80071C48 *ctx );
void func_8017C68C( UnkCtx_80071C48 *ctx );
void func_8017C578( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C478( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8017C5F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8017CAEC( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CF28( UnkCtx_80071C48 *ctx );

#endif /* CDGD16_1C_H */
