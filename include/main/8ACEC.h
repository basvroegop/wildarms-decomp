// 8ACEC.h -- what 8ACEC.c defines

#ifndef MAIN_8ACEC_H
#define MAIN_8ACEC_H

#include "common.h"
#include "main/btl_local.h"

//
// 8ACEC.c
//
s32  Btl_JackSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_JackReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
void Btl_JackAutoTurn( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_JackAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );

#endif /* MAIN_8ACEC_H */
