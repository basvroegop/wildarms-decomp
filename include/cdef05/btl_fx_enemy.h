// btl_fx_enemy.h -- what cdef05's btl_fx_enemy.c defines: the effects of most enemy skills
// (BIN\CDEF.BIN entry 5). Names invented (R7); the unit name is a placeholder

#ifndef CDEF05_BTL_FX_ENEMY_H
#define CDEF05_BTL_FX_ENEMY_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef05EffectFns; no skill uses 6 (func_8017ECB0), 9 (func_80180114) and 10
// (func_801804E4), so they have no name
#define FXKIND_BOLT             ( FXKIND_CDEF05 + 0 )     // Btl_EffectBolt
#define FXKIND_BLAST            ( FXKIND_CDEF05 + 1 )     // Btl_EffectBlast
#define FXKIND_MISSILE          ( FXKIND_CDEF05 + 2 )     // Btl_EffectMissile
#define FXKIND_BEAM             ( FXKIND_CDEF05 + 3 )     // Btl_EffectBeam
#define FXKIND_BREATH           ( FXKIND_CDEF05 + 4 )     // Btl_EffectBreath
#define FXKIND_FIRE_BREATH      ( FXKIND_CDEF05 + 5 )     // Btl_EffectFireBreath
#define FXKIND_MIND_DAMAGE      ( FXKIND_CDEF05 + 7 )     // Btl_EffectMindDamage
#define FXKIND_EM_LASER         ( FXKIND_CDEF05 + 8 )     // Btl_EffectEmLaser
#define FXKIND_CRIMSON_STORM    ( FXKIND_CDEF05 + 11 )    // Btl_EffectCrimsonStorm
#define FXKIND_INVERT           ( FXKIND_CDEF05 + 12 )    // Btl_EffectInvert
#define FXKIND_NEGATIVE_RAINBOW ( FXKIND_CDEF05 + 13 )    // Btl_EffectNegativeRainbow

// .data (still assembly: asm/cdef05/data/5464.data.s)
extern u8          rainbowCluts[7];         // the CLUT rows of "Negative Rainbow!"'s models
extern u8          rainbowSprites[7];       // the sprites beside them
extern CVECTOR     lightBackColor;          // the back colour the handlers set
extern u16         invertCluts[4][256];     // Btl_EffectInvert's CLUT rows: 0..2 saved, 3 the
                                            // work row

/* ===== The enemy skills' hits ===== */

void Btl_FxEnemyAttack( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxEnemyAilment( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxEnemyFlame( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxEnemyFreeze( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxEnemyMagic( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== The enemy skills' effects ===== */

void Btl_FxRainbowHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== Their handlers ===== */

void Btl_EffectMissile( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF05_BTL_FX_ENEMY_H */
