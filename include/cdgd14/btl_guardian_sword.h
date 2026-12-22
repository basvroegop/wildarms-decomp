// btl_guardian_sword.h -- what cdgd14's btl_guardian_sword.c defines: the attack of Equitess, the
// Guardian of the Sword Rune (BIN\CDGD.BIN entry 14). Names invented (R7), the file's too

#ifndef CDGD14_BTL_GUARDIAN_SWORD_H
#define CDGD14_BTL_GUARDIAN_SWORD_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_THROW            ( FXKIND_OVERLAY + 43 )  // Btl_EffectThrow
#define FXKIND_PUFFS            ( FXKIND_OVERLAY + 44 )  // Btl_EffectPuffs
#define FXKIND_SHOTS            ( FXKIND_OVERLAY + 72 )  // Btl_EffectShots
#define FXKIND_SHOT_TRAIL       ( FXKIND_OVERLAY + 73 )  // Btl_EffectShotTrail

// .data (still assembly)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunEquitessCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack

/* ===== The command ===== */

s32  Btl_RunEquitessCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnPuffs( btlCtx_t *ctx, s32 x, s32 y, s32 z );
s32  Btl_SpawnThrow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnShotTrail( btlCtx_t *ctx, VECTOR *pos, VECTOR *dest );

#endif /* CDGD14_BTL_GUARDIAN_SWORD_H */
