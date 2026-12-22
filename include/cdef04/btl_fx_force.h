// btl_fx_force.h -- what cdef04's btl_fx_force.c defines: the effects of the Force commands ARM
// Lock On, Fury Shot and Mystic (the overlay is also loaded for Accelerator and Sonic Vision, which
// draw main's Btl_ForceRings) (BIN\CDEF.BIN entry 4). Names invented (R7), the file's too

#ifndef CDEF04_BTL_FX_FORCE_H
#define CDEF04_BTL_FX_FORCE_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef04EffectFns
#define FXKIND_LOCK_ON          ( FXKIND_CDEF04 + 0 )     // Btl_EffectLockOn
#define FXKIND_MYSTIC           ( FXKIND_CDEF04 + 2 )     // Btl_EffectMystic

// .data (still assembly: asm/cdef04/data/A40.data.s)
extern s16         lockOnFromX[6];           // where the marks start beside the target, x
extern s16         lockOnFromY[6];           // y
extern s16         lockOnScaleX[6];          // their size then, x
extern s16         lockOnScaleY[6];          // y
extern s16         lockOnShrinkX[6];         // what they shrink by a frame, x
extern s16         lockOnShrinkY[6];         // y

/* ===== The Force commands' effects ===== */

s32  Btl_FxLockOn( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxFuryShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017C168( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxMystic( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== Their handlers ===== */

void Btl_EffectLockOn( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectMystic( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF04_BTL_FX_FORCE_H */
