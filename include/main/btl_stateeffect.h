// btl_stateeffect.h -- what btl_stateeffect.c defines: the effects of a unit's states. Invented
// names (R7)

#ifndef MAIN_BTL_STATEEFFECT_H
#define MAIN_BTL_STATEEFFECT_H

#include "common.h"
#include "main/btl_local.h"

/* ===== The effects of a unit's states ===== */

btlEffect_t *Btl_ShowStateEffect( btlCtx_t *ctx, btlUnit_t *unit, s32 slot, s32 n,
                                  s32 flags, s32 arg5, s32 arg6, s32 kind, s32 mode );
btlEffect_t *Btl_EndStateEffect( btlCtx_t *ctx, btlUnit_t *unit, s32 slot );
void Btl_UpdateStateEffects( btlCtx_t *ctx, btlUnit_t *unit );
// guess: ot and buf unused: the body reads neither, and Btl_Draw passes them
void Btl_RunStateEffects( u_long **ot, s32 buf );

#endif /* MAIN_BTL_STATEEFFECT_H */
