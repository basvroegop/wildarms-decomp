// btl_ai.h -- what btl_ai.c defines: the monsters' AI

#ifndef MAIN_BTL_AI_H
#define MAIN_BTL_AI_H

#include "common.h"
#include "main/btl_local.h"

// A monster's AI handler (invented name, R7): monsterAiFns, by the monster kind's ai; 1
// when it picked the command itself
typedef s32 (*monsterAiFn_t)( btlCtx_t *ctx, btlUnit_t *unit );

// this unit's .data (invented name, R7)
extern monsterAiFn_t        monsterAiFns[10];       // Btl_RunMonsterAi

// this unit's .bss: the current monster's rates (Btl_LoadMonsterAi), which the AI handlers raise
extern s32  aiSkillRates[8];        // btlMonster_t skillRates
extern u8   aiRunRates[2];          // btlMonster_t runRates

// read only by this unit's C so far (owners open)
extern s16  forcedEnemySkill;       // a skill every monster uses while it is set (< 0 for none),
                                    // loaded with a new game (fld_party)

//
// btl_ai.c (the function names are invented, R7)
//

s32  Btl_CanPaySpell( btlUnit_t *unit, s32 id );
void Btl_PickMonsterSkill( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_LoadMonsterAi( btlUnit_t *unit );
s32  Btl_PartyOutlevels( u8 ownLevel, u8 by );
s32  Btl_TryMonsterSkill( btlUnit_t *unit, s32 slot, s32 chance );
s32  Btl_AiNone( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiFleeOutleveled( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiSkillOutleveled( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiTargetWeakest( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiFleeLate( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiHalfHpSkill( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiFullOrLowHpSkill( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiLowHpBoostSkill( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiLowHpSkill( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiAmbushSkill( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_RunMonsterAi( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_TargetMonsterCmdSlot( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_TargetMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit );  // no return of its own (R36)

#endif /* MAIN_BTL_AI_H */
