// btl_fx_ally1.h -- what cdef07's btl_fx_ally1.c defines: the effects of Cecilia's spells on
// allies, Shield .. Quick (BIN\CDEF.BIN entry 7). Names invented (R7), the file's too

#ifndef CDEF07_BTL_FX_ALLY1_H
#define CDEF07_BTL_FX_ALLY1_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef07EffectFns
#define FXKIND_AURA             ( FXKIND_CDEF07 + 0 )     // Btl_EffectAura
#define FXKIND_MOTES            ( FXKIND_CDEF07 + 1 )     // Btl_EffectMotes
#define FXKIND_SPREAD           ( FXKIND_CDEF07 + 2 )     // Btl_EffectSpread, of sprites
#define FXKIND_SWELL            ( FXKIND_CDEF07 + 3 )     // Btl_EffectSpread, of one model
#define FXKIND_HEAL             ( FXKIND_CDEF07 + 4 )     // Btl_EffectHeal
#define FXKIND_GATHER           ( FXKIND_CDEF07 + 5 )     // Btl_EffectGather
#define FXKIND_HIDE             ( FXKIND_CDEF07 + 6 )     // Btl_EffectHide
#define FXKIND_REVIVE           ( FXKIND_CDEF07 + 7 )     // Btl_EffectRevive
#define FXKIND_FIELD            ( FXKIND_CDEF07 + 8 )     // Btl_EffectField
#define FXKIND_AIR_SCREEN       ( FXKIND_CDEF07 + 9 )     // Btl_EffectAirScreen

// .data (still assembly: asm/cdef07/data/3CAC.data.s)
extern btlRay_t    blowRays[64];            // the rays of Btl_StepBlowRays
extern CVECTOR     lightBackColor;          // the back colour Btl_EffectGather sets
extern CVECTOR     hideBackColor;           // the back colour Btl_EffectHide sets

/* ===== The shared effects ===== */

s32  Btl_SpawnAura( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 clutRow );
s32  Btl_SpawnMotes( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId, s32 radius );
s32  Btl_SpawnSpread( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId, s32 count,
                      s32 radius, s32 timer );
s32  Btl_SpawnSwell( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId, s32 radius,
                     s32 timer );
s32  Btl_SpawnHeal( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 timer );
void Btl_SpawnRevive( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== The spells' effects ===== */

void Btl_FxSuction( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxRevive( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxHeal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxAwaken( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxField( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxDarkBlow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxLightBlow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StepBlowRays( btlLine_t *line, s32 n, btlObj_t *obj );
s32  Btl_RunBlowSpell( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_FxReflect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== Their handlers ===== */

void Btl_EffectMotes( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectHeal( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectGather( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF07_BTL_FX_ALLY1_H */
