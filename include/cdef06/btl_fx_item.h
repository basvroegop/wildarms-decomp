// btl_fx_item.h -- what cdef06's btl_fx_item.c defines: the effects of the items used in battle
// (BIN\CDEF.BIN entry 6). Names invented (R7), the file's too

#ifndef CDEF06_BTL_FX_ITEM_H
#define CDEF06_BTL_FX_ITEM_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef06EffectFns
#define FXKIND_HEAL             ( FXKIND_CDEF06 + 0 )     // Btl_EffectHeal
#define FXKIND_BULLET_CLIP      ( FXKIND_CDEF06 + 1 )     // Btl_EffectBulletClip
#define FXKIND_GATHER           ( FXKIND_CDEF06 + 2 )     // Btl_EffectGather
#define FXKIND_REVIVE           ( FXKIND_CDEF06 + 3 )     // Btl_EffectRevive
#define FXKIND_SPARKLE          ( FXKIND_CDEF06 + 4 )     // Btl_EffectSparkle

// .data (still assembly: asm/cdef06/data/1E34.data.s)
extern u8          cureSprites[];           // the sprites of the cures, by item id - ITEM_ANTIDOTE,
                                            // then of "Nectar" and "Ambrosia" (by item id - 7)
extern CVECTOR     lightBackColor;          // the back colour Btl_EffectGather sets

/* ===== The shared effects ===== */

s32  Btl_SpawnHeal( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 timer );
s32  Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 count, s32 scale );
void Btl_SpawnRevive( btlCtx_t *ctx, btlUnit_t *unit, s16 timer );

/* ===== The items' effects ===== */

void Btl_FxHealBerry( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxPotionBerry( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxMegaBerry( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxMagicCarrot( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxReviveFruit( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxFullRevive( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxCure( btlCtx_t *ctx, btlUnit_t *target, s32 item );
void Btl_FxNectar( btlCtx_t *ctx, btlUnit_t *target, s32 item );

/* ===== Their handlers ===== */

s32  Btl_EffectBulletClip( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectGather( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectSparkle( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF06_BTL_FX_ITEM_H */
