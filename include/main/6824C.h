// 6824C.h -- what 6824C.c defines

#ifndef MAIN_6824C_H
#define MAIN_6824C_H

#include "common.h"
#include "main/btl_local.h"

//
// 6824C.c
//
void func_80079324( UnkCtx_80071C48 *ctx, s32 arg1 );
void func_80079348( UnkCtx_80071C48 *ctx );
void func_80079824( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800798F4( void );
void func_80079AA8( UnkCtx_80071C48 *ctx, UnkVec_8006C250 *pos, s32 arg2 );
void func_80079BE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8007C504( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // the callee does not
                                                                        // read unit
void func_80079DE0( UnkCtx_80071C48 *ctx, UnkVec_8006C250 *pos, s32 arg2, s32 arg3 );
void func_80079E64( UnkCtx_80071C48 *ctx, s32 arg1 );
void func_8007B138( UnkCtx_80071C48 *ctx, UnkMove_8006C250 *move, s32 frames );
s32  func_8007BD28( UnkCtx_80071C48 *ctx );
s32  func_8007BD34( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
void func_8007BD78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007BE14( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8007BEAC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007BF20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007BFCC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007C06C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8007CAB8( UnkCtx_80071C48 *ctx );     // also passed as a start callback (ctx, unit)
void func_8007CBD8( UnkCtx_80071C48 *ctx );     // also passed as a start callback (ctx, unit)
void func_8007D564( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007D5B8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80079FE4( UnkCtx_80071C48 *ctx, s32 arg1 );
void func_80079BF8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2 );

#endif /* MAIN_6824C_H */
