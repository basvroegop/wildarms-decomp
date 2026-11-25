// 8CCB8.h -- what 8CCB8.c defines

#ifndef MAIN_8CCB8_H
#define MAIN_8CCB8_H

#include "common.h"
#include "main/btl_local.h"

//
// 8CCB8.c
//
void func_800A0A54( UnkCtx_80071C48 *ctx );
void func_800A29F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A6548( void );
void func_800A67B0( s32 arg0, s32 arg1, s32 arg2 );
void func_800A6DE8( void );
void *func_800A72C0( u_long *ot, void *prim );    // returns the next free primitive

#endif /* MAIN_8CCB8_H */
