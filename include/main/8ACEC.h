// 8ACEC.h -- what 8ACEC.c defines: the rest of Jack's Auto Battle (858BC has the first part)

#ifndef MAIN_8ACEC_H
#define MAIN_8ACEC_H

#include "common.h"
#include "main/btl_local.h"

//
// 8ACEC.c (the function names are invented, R7)
//
s32  Btl_JackSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_JackReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
void Btl_JackAutoTurn( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_JackAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );

#endif /* MAIN_8ACEC_H */
