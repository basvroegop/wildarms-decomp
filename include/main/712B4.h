// 712B4.h -- what 712B4.c defines

#ifndef MAIN_712B4_H
#define MAIN_712B4_H

#include "common.h"
#include "main/btl_local.h"

//
// 712B4.c
//
s32  func_80081ED4( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 id );
void func_80081F84( UnkVec_8006C250 *out, UnkVec_8006C250 *base, s16 angle, u8 kind, s32 turn,
                    s32 scale );
void func_80082084( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800820D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_80083B1C( UnkCtx_80071C48 *ctx, UnkCmd_8008EE10 *cmd );
s32  func_80082140( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80082DE0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80082ED0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_800832AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80084A00( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085138( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085238( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085288( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );

#endif /* MAIN_712B4_H */
