// btl_fx_foe4.h -- what cdef12's btl_fx_foe4.c defines: the effects of Cecilia's spells on enemies,
// Rainbow .. Lucky Shot (BIN\CDEF.BIN entry 12). Names invented (R7), the file's too

#ifndef CDEF12_BTL_FX_FOE4_H
#define CDEF12_BTL_FX_FOE4_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// the effect kinds of cdef12EffectFns
#define FXKIND_RAINBOW          ( FXKIND_CDEF12 + 0 )     // Btl_EffectRainbow
#define FXKIND_DARKNESS         ( FXKIND_CDEF12 + 1 )     // Btl_EffectDarkness
#define FXKIND_MP_DRAIN         ( FXKIND_CDEF12 + 2 )     // Btl_EffectMpDrain
#define FXKIND_LUCKY_SHOT       ( FXKIND_CDEF12 + 3 )     // Btl_EffectLuckyShot

// .data (still assembly: asm/cdef12/data/1CD0.data.s)
extern u8          rainbowCluts[7];         // the CLUT rows of Btl_FxRainbow's beams
extern u8          rainbowSprites[7];       // and the sprites with them
extern CVECTOR     lightBackColor;          // the back colour the handlers set

void Btl_FxRainbowHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxDarknessHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxLuckyShotHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDEF12_BTL_FX_FOE4_H */
