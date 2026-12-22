// btl_fx_foe2.h -- what cdef09's btl_fx_foe2.c defines: the effects of Cecilia's spells on enemies,
// Flash .. Vortex (BIN\CDEF.BIN entry 9). Names invented (R7), the file's too

#ifndef CDEF09_BTL_FX_FOE2_H
#define CDEF09_BTL_FX_FOE2_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef09EffectFns
#define FXKIND_BLAST            ( FXKIND_CDEF09 + 0 )     // Btl_EffectBlast
#define FXKIND_BLAST_RISE       ( FXKIND_CDEF09 + 1 )     // Btl_EffectBlastRise
#define FXKIND_FLAME            ( FXKIND_CDEF09 + 2 )     // Btl_EffectFlame
#define FXKIND_CONFUSION        ( FXKIND_CDEF09 + 3 )     // Btl_EffectConfusion
#define FXKIND_VALKYRIE         ( FXKIND_CDEF09 + 4 )     // Btl_EffectValkyrie
#define FXKIND_SPARK            ( FXKIND_CDEF09 + 5 )     // Btl_EffectSpark
#define FXKIND_SILENCE          ( FXKIND_CDEF09 + 6 )     // Btl_EffectSilence
#define FXKIND_SILENCE_HIT      ( FXKIND_CDEF09 + 7 )     // Btl_EffectSilenceHit
#define FXKIND_VORTEX           ( FXKIND_CDEF09 + 8 )     // Btl_EffectVortex
#define FXKIND_FLASH_RING       ( FXKIND_CDEF09 + 9 )     // Btl_EffectFlashRing
#define FXKIND_FLASH            ( FXKIND_CDEF09 + 10 )    // Btl_EffectFlash

// .data (still assembly: asm/cdef09/data/4B10.data.s)
extern s32         valkyrieGroups[8];       // the groups Btl_RunValkyrieSpell picked
extern s32         valkyrieSlots[8];        // and their slots
extern CVECTOR     lightBackColor;          // the back colour the handlers set
extern VECTOR      flashLightPos;           // where Btl_EffectFlashRing turns the light to
extern s32         flashRadii[2];           // its ring's inner and outer radius

void Btl_FxEnemyAilment( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFlameHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxConfusionHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxVortexHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDEF09_BTL_FX_FOE2_H */
