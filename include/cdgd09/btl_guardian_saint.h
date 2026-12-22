// btl_guardian_saint.h -- what cdgd09's btl_guardian_saint.c defines: the attack of Ione Paua, the
// Guardian of the Saint Rune (BIN\CDGD.BIN entry 9). Names invented (R7), the file's too

#ifndef CDGD09_BTL_GUARDIAN_SAINT_H
#define CDGD09_BTL_GUARDIAN_SAINT_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 55 )  // Btl_EffectBarrage
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 56 )  // Btl_EffectWhirl
#define FXKIND_SHOTS            ( FXKIND_OVERLAY + 67 )  // Btl_EffectShots

// .data (still assembly)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunIonePauaCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern CVECTOR whirlColors[8];              // the colours of Btl_EffectWhirl (0 or 1 per channel)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack

/* ===== The command ===== */

s32  Btl_RunIonePauaCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos );

#endif /* CDGD09_BTL_GUARDIAN_SAINT_H */
