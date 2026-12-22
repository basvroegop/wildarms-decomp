// btl_guardian_chrono.h -- what cdgd12's btl_guardian_chrono.c defines: the attack of Dan Dairam,
// the Guardian of the Chrono Rune (BIN\CDGD.BIN entry 12). Names invented (R7), the file's too

#ifndef CDGD12_BTL_GUARDIAN_CHRONO_H
#define CDGD12_BTL_GUARDIAN_CHRONO_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_THROW            ( FXKIND_OVERLAY + 26 )  // Btl_EffectThrow
#define FXKIND_BLAST            ( FXKIND_OVERLAY + 27 )  // Btl_EffectBlast
#define FXKIND_PORTAL           ( FXKIND_OVERLAY + 28 )  // Btl_EffectPortal
#define FXKIND_SWIRL            ( FXKIND_OVERLAY + 29 )  // Btl_EffectSwirl

// .data (still assembly: asm/cdgd12/data/16BC.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunDanDairamCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian

/* ===== The command ===== */

s32  Btl_RunDanDairamCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnThrow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnPortal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnBlast( btlCtx_t *ctx, s32 x, s32 y, s32 z );
s32  Btl_SpawnSwirl( btlCtx_t *ctx, VECTOR *pos, s32 n );

#endif /* CDGD12_BTL_GUARDIAN_CHRONO_H */
