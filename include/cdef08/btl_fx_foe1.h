// btl_fx_foe1.h -- what cdef08's btl_fx_foe1.c defines: the effects of Cecilia's spells on enemies,
// Break .. Prison (BIN\CDEF.BIN entry 8). Names invented (R7), the file's too

#ifndef CDEF08_BTL_FX_FOE1_H
#define CDEF08_BTL_FX_FOE1_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef08EffectFns
#define FXKIND_BREAK            ( FXKIND_CDEF08 + 0 )     // Btl_EffectBreak
#define FXKIND_RISE_RING        ( FXKIND_CDEF08 + 1 )     // Btl_EffectRiseRing
#define FXKIND_SLEEP            ( FXKIND_CDEF08 + 2 )     // Btl_EffectSleep
#define FXKIND_FREEZE           ( FXKIND_CDEF08 + 3 )     // Btl_EffectFreeze
#define FXKIND_FREEZE_MODEL     ( FXKIND_CDEF08 + 4 )     // Btl_EffectFreezeModel
#define FXKIND_TARGET_LIGHT     ( FXKIND_CDEF08 + 5 )     // Btl_EffectTargetLight
                                                          // (btl_fx_dispell.c)
#define FXKIND_DISPELL          ( FXKIND_CDEF08 + 6 )     // Btl_EffectDispell (btl_fx_dispell.c)
#define FXKIND_PRISON           ( FXKIND_CDEF08 + 7 )     // Btl_EffectPrison (btl_fx_dispell.c)

// .data (still assembly: asm/cdef08/data/3974.data.s)
extern s32         analyzeDelays[16];       // frames to wait, one per square of
                                            // Btl_RunAnalyzeSpell

s32  Btl_SpawnRiseRing( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 trailGfxId );
void Btl_FxBreakHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFreezeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPrisonHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDEF08_BTL_FX_FOE1_H */
