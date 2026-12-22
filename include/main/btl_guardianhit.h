// btl_guardianhit.h -- what btl_guardianhit.c defines: the hits of the Guardians

#ifndef MAIN_BTL_GUARDIANHIT_H
#define MAIN_BTL_GUARDIANHIT_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

// this unit's .data (still asm)
extern skillFn_t        guardianFns[RUNE_COUNT];  // by rune index (Btl_SummonGuardian)

//
// btl_guardianhit.c
//
guardianDef_t *Btl_GetGuardianDef( s32 id );
s32  Btl_GuardianSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit );
// guardianFns handlers (Btl_SummonGuardian)
s32  Btl_GuardianAttack( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianDeathRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianCastleRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianLifeRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianLoveRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SummonGuardian( btlCtx_t *ctx );           // the last handler's result

#endif /* MAIN_BTL_GUARDIANHIT_H */
