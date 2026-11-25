// 74684.h -- what 74684.c defines

#ifndef MAIN_74684_H
#define MAIN_74684_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data: the handler tables of func_800852A4 (712B4's handlers) and func_80087778
// (this unit's), indexed by the unit's step
extern s32 (*D_800C957C[])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
extern s32 (*D_800C95D4[])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );

//
// 74684.c
//
s32  func_800852A4( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80085314( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085B98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008775C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80087778( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80087A74( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 flag );   // ctx unused
void func_80087DA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087DC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
s32  func_80088044( s32 n );

#endif /* MAIN_74684_H */
