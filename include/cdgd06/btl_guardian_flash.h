// btl_guardian_flash.h -- what cdgd06's btl_guardian_flash.c defines: the attack of Stare Roe, the
// Guardian of the Flash Rune (BIN\CDGD.BIN entry 6). Names invented (R7), the file's too

#ifndef CDGD06_BTL_GUARDIAN_FLASH_H
#define CDGD06_BTL_GUARDIAN_FLASH_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_FALL             ( FXKIND_OVERLAY + 9 )   // Btl_EffectFall
#define FXKIND_SHARDS           ( FXKIND_OVERLAY + 10 )  // Btl_EffectShards
#define FXKIND_BLAST            ( FXKIND_OVERLAY + 11 )  // Btl_EffectBlast

// .data (still assembly: asm/cdgd06/data/1448.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunStareRoeCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack

/* ===== The command ===== */

s32  Btl_RunStareRoeCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamCharge( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnFall( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnBlast( btlCtx_t *ctx, s32 x, s32 y, s32 z );
void Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD06_BTL_GUARDIAN_FLASH_H */
