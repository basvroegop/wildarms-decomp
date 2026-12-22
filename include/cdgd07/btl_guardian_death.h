// btl_guardian_death.h -- what cdgd07's btl_guardian_death.c defines: the attack of Ge Ramtos, the
// Guardian of the Death Rune (BIN\CDGD.BIN entry 7). Names invented (R7), the file's too

#ifndef CDGD07_BTL_GUARDIAN_DEATH_H
#define CDGD07_BTL_GUARDIAN_DEATH_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 54 )  // Btl_EffectBarrage
#define FXKIND_PORTAL           ( FXKIND_OVERLAY + 65 )  // Btl_EffectPortal
#define FXKIND_SPRITE_CIRCLE    ( FXKIND_OVERLAY + 66 )  // Btl_EffectSpriteCircle

// .data (still assembly: asm/cdgd07/data/1218.data.s)
extern s32     guardianAnims[2][4];         // per plainGuardian the animations of
                                            // Btl_RunGeRamtosCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      plainGuardian;               // the command is Summon Guardian, not the Force High
                                            // Guardian (action below RUNE_COUNT)
extern s32     cueFrames;                   // frames since the attack started

/* ===== The command ===== */

s32  Btl_RunGeRamtosCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnPortal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnBurst( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnSpriteCircle( btlCtx_t *ctx, VECTOR *pos );

#endif /* CDGD07_BTL_GUARDIAN_DEATH_H */
