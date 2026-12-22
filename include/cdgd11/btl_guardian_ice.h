// btl_guardian_ice.h -- what cdgd11's btl_guardian_ice.c defines: the attack of Aru Sulato, the
// Guardian of the Ice Rune (BIN\CDGD.BIN entry 11). Names invented (R7), the file's too

#ifndef CDGD11_BTL_GUARDIAN_ICE_H
#define CDGD11_BTL_GUARDIAN_ICE_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_FALL             ( FXKIND_OVERLAY + 15 )  // Btl_EffectFall
#define FXKIND_FREEZE           ( FXKIND_OVERLAY + 16 )  // Btl_EffectFreeze
#define FXKIND_FREEZE_MODEL     ( FXKIND_OVERLAY + 17 )  // Btl_EffectFreezeModel
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 70 )  // Btl_EffectBarrage

// .data (still assembly)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunAruSulatoCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack

/* ===== The command ===== */

s32  Btl_RunAruSulatoCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnFreeze( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                      VECTOR *pos );
s32  Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFreezeBurst( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDGD11_BTL_GUARDIAN_ICE_H */
