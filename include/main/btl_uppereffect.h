// btl_uppereffect.h -- what btl_uppereffect.c defines: the handlers of the battle effects from kind
// 100

#ifndef MAIN_BTL_UPPEREFFECT_H
#define MAIN_BTL_UPPEREFFECT_H

#include "common.h"
#include "main/btl_local.h"

//
// btl_uppereffect.c
//
/* Effects from kind 100: the handlers (btlUpperEffectFns, kinds 100..110) */
void Btl_EffectPlain( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_ScatterEntry( btlEffectEntry_t *entry, VECTOR pos, s32 far, s32 spread );
void Btl_EffectBurst( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectModelBurst( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectSpiral( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectRing( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_EffectAbsorb( btlCtx_t *ctx, btlEffect_t *rec );          // no value (falls off the end)
void Btl_EffectAwaken( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectReflect( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_EffectDummyDoll( btlCtx_t *ctx, btlEffect_t *rec );       // no value (falls off the end)
void func_800A5AC4( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_EffectFadeOut( btlCtx_t *ctx, btlEffect_t *rec );         // no value (falls off the end)

#endif /* MAIN_BTL_UPPEREFFECT_H */
