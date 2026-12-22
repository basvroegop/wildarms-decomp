// btl_enemyhit.h -- what btl_enemyhit.c defines: the hits of the enemies' skills

#ifndef MAIN_BTL_ENEMYHIT_H
#define MAIN_BTL_ENEMYHIT_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

// this unit's .data (still asm)
extern u8               pickpocketItems[16];    // the items "Pickpocket!" can take
extern s16              gasCloudStates[8];      // the states "Gas Cloud!" tries (7 used)
extern s16              shriekStates[4];        // the states "Shriek!" tries
// by enemy skill id (Btl_UseEnemySkill; the 214 entries of enemySkillNames, 0x358 bytes: the asm
// labels D_800CA7D0 and D_800CA968 inside it are rsin's and rcos's offset bases, not objects)
extern skillFn_t        enemySkillFns[214];

//
// btl_enemyhit.c
//
enemySkillDef_t *Btl_GetEnemySkillDef( s32 id );
s32  func_8009EED4( s32 id );           // flag 0x1 of id's record
s32  Btl_IsEnemySkillSpell( s32 id );   // flag 0x2 of id's record
s32  Btl_GetEnemySkillTarget( s32 id ); // bits 2..6 of id's record: the target kinds
s32  Btl_SkillSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit );
// enemySkillFns handlers (Btl_UseEnemySkill)
s32  Btl_SkillHit( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillHitNoDefence( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillMaxHpHit( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillMagicHit( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillDisease( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillGravityGas( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillParalysis( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillConfusion( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillPoison( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillSilence( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFlash( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillSetBadOmen( btlUnit_t *unit, s32 id, s32 group, s32 slot );    // in no table
s32  Btl_SkillNone( void );
s32  Btl_SkillPowerSurge( void );
s32  Btl_SkillBodyPowerSteal( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillPickpocket( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillGuard( btlUnit_t *unit );
s32  Btl_SkillGellaEater( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillBearHug( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillDangerousObject( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillMindDamage( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillInfraSonic( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillGasCloud( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillEmStunner( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillInvade( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFlashBomb( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillBladeBreath( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFlyingSaucer( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillForgetfulPollen( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillUncertainTheory( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillDontForgetMe( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillGuiltyBlade( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillKajinEisatsu( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillYashaIchimonji( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFatalBlow( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillPhatimasMiracle( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFreezingZone( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillShriek( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillUnbalanceZone( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillBustis( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_UseEnemySkill( btlCtx_t *ctx );            // the last handler's result

#endif /* MAIN_BTL_ENEMYHIT_H */
