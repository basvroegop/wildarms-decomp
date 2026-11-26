// 7762C.h -- what 7762C.c defines

#ifndef MAIN_7762C_H
#define MAIN_7762C_H

#include "common.h"
#include "main/btl_local.h"

//
// 7762C.c
//
s32  func_800877E8( UnkCtx_80071C48 *ctx, s16 kind, s16 n, UnkEffectEntry_80087A74 *entries );
void func_80087A74( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 flag );   // ctx unused
void func_80087DA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087DC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087DE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087ED0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
s32  func_80088044( s32 n );
void func_800880A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80088728( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_800887AC( UnkCtx_80071C48 *ctx, s32 arg1 );
void func_80088870( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6 );
void func_800889E8( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
void func_800890F8( UnkObj_8008E14C *obj, UnkShape_800890F8 shape, UnkPair_800890F8 pair );
void func_8008C35C( UnkCtx_80071C48 *ctx );
void func_8008C3B0( UnkCtx_80071C48 *ctx );
s32  func_8008E11C( UnkObj_8008E14C *obj, u8 arg1 );

#endif /* MAIN_7762C_H */
