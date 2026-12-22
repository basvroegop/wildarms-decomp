// btl_auto_jack.h -- what btl_auto_jack.c defines: the rest of Jack's Auto Battle (btl_auto has the
// first part)

#ifndef MAIN_BTL_AUTO_JACK_H
#define MAIN_BTL_AUTO_JACK_H

#include "common.h"
#include "main/btl_local.h"

//
// btl_auto_jack.c (the function names are invented, R7)
//
s32  Btl_JackSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_JackReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
void Btl_JackAutoTurn( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_JackAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );

#endif /* MAIN_BTL_AUTO_JACK_H */
