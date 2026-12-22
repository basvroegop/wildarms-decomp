// btl_fx_ally2.h -- what cdef10's btl_fx_ally2.c defines: the effects of Cecilia's spells on
// allies, Life Guard .. Lock State (BIN\CDEF.BIN entry 10). Names invented (R7), the file's too

#ifndef CDEF10_BTL_FX_ALLY2_H
#define CDEF10_BTL_FX_ALLY2_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef10EffectFns
#define FXKIND_AURA             ( FXKIND_CDEF10 + 0 )     // Btl_EffectAura
#define FXKIND_MOTES            ( FXKIND_CDEF10 + 1 )     // Btl_EffectMotes
#define FXKIND_SPREAD           ( FXKIND_CDEF10 + 2 )     // Btl_EffectSpread, of sprites
#define FXKIND_SWELL            ( FXKIND_CDEF10 + 3 )     // Btl_EffectSpread, of one model
#define FXKIND_HEAL             ( FXKIND_CDEF10 + 4 )     // Btl_EffectHeal
#define FXKIND_REVIVE           ( FXKIND_CDEF10 + 5 )     // Btl_EffectRevive
#define FXKIND_SPARKLE          ( FXKIND_CDEF10 + 6 )     // Btl_EffectSparkle
#define FXKIND_GATHER           ( FXKIND_CDEF10 + 7 )     // Btl_EffectGather
#define FXKIND_FIELD            ( FXKIND_CDEF10 + 8 )     // Btl_EffectField
#define FXKIND_COIL             ( FXKIND_CDEF10 + 9 )     // Btl_EffectCoil

// .data (still assembly: asm/cdef10/data/36DC.data.s)
extern u8          restoreSprites[8];       // the sprites of Btl_FxRestore
extern u8          auraCluts[8];            // the CLUT rows of Btl_FxLockState's models
extern CVECTOR     lightBackColor;          // the back colour Btl_EffectGather sets

/* ===== The shared effects ===== */

s32  Btl_SpawnAura( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 clutRow );
s32  Btl_SpawnMotes( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId, s32 radius );
s32  Btl_SpawnSpread( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId, s32 count,
                      s32 radius, s32 timer );
s32  Btl_SpawnSwell( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId, s32 radius,
                     s32 timer );
s32  Btl_SpawnHeal( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 timer );
s32  Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 count, s32 scale );

/* ===== The spells' effects ===== */

void Btl_FxLifeGuard( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxHiHeal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxCounterUp( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxAntiMagic( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== Their handlers ===== */

void Btl_EffectMotes( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectHeal( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectSparkle( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectGather( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF10_BTL_FX_ALLY2_H */
