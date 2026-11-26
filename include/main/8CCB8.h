// 8CCB8.h -- what 8CCB8.c defines

#ifndef MAIN_8CCB8_H
#define MAIN_8CCB8_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

//
// 8CCB8.c
//
u16  func_8009D8D8( s32 i );
void func_8009D8F8( UnkCtx_80071C48 *ctx );
void func_8009DD08( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
UnkEntry_80016460 *func_8009DFD8( s32 id );
s32  func_8009E040( s32 id );
s32  func_8009E06C( s32 id );       // the first byte of id's D_80016460 record (func_8009DFD8)
s32  func_8009E090( s32 id );
s32  func_8009E0B4( s32 i );
void func_8009EBE8( UnkCtx_80071C48 *ctx );
s32  func_8009EEF8( s32 id );       // flag 0x2 of id's record (func_8009EEB8)
s32  func_8009EF1C( s32 id );       // bits 2..6 of id's record: the target kinds
s32  func_8009F650( void );
s32  func_8009F658( void );
void func_800A0A54( UnkCtx_80071C48 *ctx );
UnkEntry_8001DA30 *func_800A0D2C( s32 id );
void func_800A152C( UnkCtx_80071C48 *ctx );
s32  func_800A1778( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC **model,
                    UnkObj_800A17F0 **obj );    // 1: the entry is a model, 0: an obj
void func_800A17F0( UnkEffectEntry_80087A74 *entry, UnkObj_800A17F0 *obj, u8 arg2, u8 arg3 );
void func_800A2470( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 n );
void func_800A287C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A28E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A2968( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A29F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A3060( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_800A3170( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_800A32A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_800A33B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_800A3514( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *arg2 );
void func_800A6548( void );
void func_800A67B0( s16 arg0, u8 arg1, u8 arg2 );
void func_800A6DE8( void );
void *func_800A72C0( u_long *ot, void *prim );    // returns the next free primitive

#endif /* MAIN_8CCB8_H */
