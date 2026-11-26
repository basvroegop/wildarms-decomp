// 858BC.h -- what 858BC.c defines

#ifndef MAIN_858BC_H
#define MAIN_858BC_H

#include "common.h"
#include "main/btl_local.h"

//
// 858BC.c
//
void func_8009856C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32 func_80098BBC( s32 arg0 );
s32 func_80098D48( s32 id );
s32 func_80098DEC( UnkUnit_80071C48 *unit );
s32 func_80098E9C( s32 arg0 );
s32 func_80098F48( UnkUnit_80071C48 *unit, s32 arg1, s32 arg2 );
s32 func_80098F78( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 id, s32 arg5 );
s32 func_800992A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret );
s32 func_80099430( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret );
s32 func_8009953C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret );
void func_800995D0( void );
s32 func_8009A8E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009AA2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009AF2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009B500( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009B868( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );

#endif /* MAIN_858BC_H */
