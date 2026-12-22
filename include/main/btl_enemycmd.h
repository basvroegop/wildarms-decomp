// btl_enemycmd.h -- what btl_enemycmd.c defines: the battle commands of the monsters' skills, and
// of the items "Heal Berry" to "Sheriff Whop"

#ifndef MAIN_BTL_ENEMYCMD_H
#define MAIN_BTL_ENEMYCMD_H

#include "common.h"
#include "main/btl_local.h"

/* ===== The monsters' skills ===== */

// Invented names (R7) in this header, unless marked. A kind of enemy skill, the first byte of its
// entry in enemySkillNames: what Btl_RunEnemySkill does with the target. The kinds follow the
// effect the skills show: 3 "Megid Flame!", 5 "Wind Edge!", 6 "Thunderbolt!", 16 "Blizzard
// Breath!", ..
typedef struct {
    btlActFn_t      act;            // at the hit frame: the battle overlay's effect
    btlActFn_t      actAll;         // once those effects are done: a second one
    btlSlotFn_t     slotFn;         // then: how the targets take it (Btl_HitTargetsStill, ..)
    s32             flags;          // ESKF_*
} enemySkillKind_t;

// enemySkillKind_t.flags
#define ESKF_HOLD_ANIM      0x1     // the monster's animation held at the hit frame until the
                                    // effects of act are done (Btl_SetAnimDone)
#define ESKF_ACT_ONCE       0x2     // act once, not for every unit of the group

// this unit's .data (still asm): the kinds, and the commands by enemy skill id (enemySkillNames; a
// CMD_ENEMY_SPELL's ids are spellNames', whose handlers it shares with spellCmds)
extern enemySkillKind_t enemySkillKinds[33];
extern s32 (*enemySkillCmds[214])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

s32  Btl_IsMonsterAtHitFrame( btlObj_t *obj, btlUnit_t *unit );
s32  func_8008E1CC( btlObj_t *obj, btlUnit_t *unit );                  // no caller
s32  Btl_RunEnemySkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                        btlActFn_t act, btlActFn_t actAll, btlSlotFn_t slotFn, s32 flags );
s32  Btl_EnemySkillCmdByKind( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_EnemySkillCmdNoEffect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunEnemySkillCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The items' commands ===== */

// itemCmds' handlers (btl_menu), named for the items at their entries; all = 1: on the whole party
s32  Btl_ItemCmdHealBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdPotionBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdMegaBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdMagicCarrot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdReviveFruit( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdFullRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdCure( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdNectar( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdSheriffWhop( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );

#endif /* MAIN_BTL_ENEMYCMD_H */
