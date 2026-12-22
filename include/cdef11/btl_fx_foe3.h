// btl_fx_foe3.h -- what cdef11's btl_fx_foe3.c defines: the effects of Cecilia's spells on enemies,
// Saint .. Banish (BIN\CDEF.BIN entry 11). Names invented (R7), the file's too

#ifndef CDEF11_BTL_FX_FOE3_H
#define CDEF11_BTL_FX_FOE3_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef11EffectFns; nothing starts + 1 (Btl_EffectAwakenCopy) and + 5
// (func_8017D700, empty)
#define FXKIND_SAINT            ( FXKIND_CDEF11 + 0 )     // Btl_EffectSaint
#define FXKIND_LIFE_DRAIN       ( FXKIND_CDEF11 + 2 )     // Btl_EffectLifeDrain
#define FXKIND_TARGET_LIGHT     ( FXKIND_CDEF11 + 3 )     // Btl_EffectTargetLight
#define FXKIND_BANISH           ( FXKIND_CDEF11 + 4 )     // Btl_EffectBanish

// .data (still assembly: asm/cdef11/data/1708.data.s)
extern CVECTOR     lightBackColor;          // the back colour Btl_EffectSaint sets
extern s32         banishShrink;            // the height scale Btl_EffectBanish takes off a frame

void Btl_FxSaintHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDEF11_BTL_FX_FOE3_H */
