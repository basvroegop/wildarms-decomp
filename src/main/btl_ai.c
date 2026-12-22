// btl_ai.c -- the monsters' AI (monsterAiFns): what a monster does in its turn
// Starts at file offset 0x86BF4 of WILDARMS.EXE; split from btl_auto.c (formerly 858BC.c) in lane
// 138. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"
#include <rand.h>

s16 partySize;                      /* a .sbss common: this unit reaches it through $gp */

/* ===== The monsters' AI ===== */

/*
================
Btl_CanPaySpell

1 when the unit's mp covers spell id's cost (spellDefs[id].cost)
================
*/
s32 Btl_CanPaySpell( btlUnit_t *unit, s32 id )
{
    return unit->mp - spellDefs[id].cost >= 0;
}

/*
================
Btl_PickMonsterSkill

A monster's default command: with the chance aiRunRates[0] in 100 CMD_RUN_AWAY (with the chance
aiRunRates[1]) or CMD_RESTLESS; else the skill forcedEnemySkill when it is set; else one of its
eight skills by a roll weighted with aiSkillRates, a spell only when the unit can pay for it; an
empty skill (0xFF) or the last one is a plain attack (CMD_ENEMY_ATTACK)
================
*/
void Btl_PickMonsterSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 i;
    s32 sum;
    s32 id;
    u8  roll;

    if ( Btl_Chance( 100, aiRunRates[0] ) ) {
        if ( Btl_Chance( 100, aiRunRates[1] ) ) {
            unit->cmd->kind = CMD_RUN_AWAY;
        } else {
            unit->cmd->kind = CMD_RESTLESS;
        }
        unit->cmd->action = 0;
        unit->cmd->entry = 0xFF;
        return;
    }
    if ( forcedEnemySkill >= 0 ) {
        unit->cmd->kind = Btl_IsEnemySkillSpell( forcedEnemySkill ) ? CMD_ENEMY_SPELL
                                                                    : CMD_ENEMY_SKILL;
        unit->cmd->action = forcedEnemySkill;
        for ( i = 0; i < 8; i++ ) {
            if ( unit->def->skills[i] == forcedEnemySkill ) {
                unit->cmd->entry = i;
                return;
            }
        }
    }
    sum = 0;
    roll = rand() % 100 + 1;
    for ( i = 0; i < 8; i++ ) {
        if ( aiSkillRates[i] == 0 ) {
            continue;
        }
        id = unit->def->skills[i];
        sum += aiSkillRates[i];
        if ( id == 0xFF || i == 7 ) {
            unit->cmd->kind = CMD_ENEMY_ATTACK;
            unit->cmd->action = 0;
            unit->cmd->entry = i;
            if ( unit->chr != NULL || unit->def->animFrames[0][5] == 0 ) {
                battleMenuRing.sound = -1;
            }
            return;
        }
        if ( sum < roll ) {
            continue;
        }
        if ( Btl_IsEnemySkillSpell( id ) ) {
            if ( !Btl_CanPaySpell( unit, id ) ) {
                continue;
            }
            unit->cmd->kind = CMD_ENEMY_SPELL;
        } else {
            unit->cmd->kind = CMD_ENEMY_SKILL;
        }
        unit->cmd->action = unit->def->skills[i];
        unit->cmd->entry = i;
        return;
    }
}

/*
================
Btl_LoadMonsterAi

Copies the monster's skill weights (skillRates) and run chances (runRates) to aiSkillRates and
aiRunRates, where the AI handlers change them for this turn
================
*/
void Btl_LoadMonsterAi( btlUnit_t *unit )
{
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        aiSkillRates[i] = unit->def->skillRates[i];
    }
    for ( i = 0; i < 2; i++ ) {
        aiRunRates[i] = unit->def->runRates[i];
    }
}

/*
================
Btl_PartyOutlevels

1 when the highest level in the party, plus 1, is at least by above ownLevel
================
*/
s32 Btl_PartyOutlevels( u8 ownLevel, u8 by )
{
    u8  level;
    s32 i;
    s32 id;

    level = 0;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        if ( id != -1 && level < gameState.chars[id].level ) {
            level = gameState.chars[id].level;
        }
    }
    level++;
    return level - ownLevel >= by;
}

/*
================
Btl_TryMonsterSkill

With the chance chance in 100, gives the monster's command its skill slot: CMD_ENEMY_SKILL, or
CMD_ENEMY_SPELL when the skill is a spell (Btl_IsEnemySkillSpell) and the unit can pay for it. 1
when it did
================
*/
s32 Btl_TryMonsterSkill( btlUnit_t *unit, s32 slot, s32 chance )
{
    s32 ok;
    s32 id;

    ok = 0;
    id = unit->def->skills[slot];
    if ( Btl_Chance( 100, chance ) ) {
        if ( Btl_IsEnemySkillSpell( id ) ) {
            if ( Btl_CanPaySpell( unit, id ) ) {
                ok = 1;
                unit->cmd->kind = CMD_ENEMY_SPELL;
            }
        } else {
            ok = 1;
            unit->cmd->kind = CMD_ENEMY_SKILL;
        }
        if ( ok ) {
            unit->cmd->action = id;
            unit->cmd->entry = slot;
        }
    }
    return ok;
}

/*
================
Btl_AiNone

monsterAiFns 0: no AI, the default pick (Btl_PickMonsterSkill)
================
*/
s32 Btl_AiNone( btlCtx_t *ctx, btlUnit_t *unit )
{
    return 0;
}

/*
================
Btl_AiFleeOutleveled

monsterAiFns 1: when the party is 10 levels above the monster, it runs away half the time (and
then flees in three of four)
================
*/
s32 Btl_AiFleeOutleveled( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( Btl_PartyOutlevels( unit->def->level, 10 ) ) {
        aiRunRates[0] = 50;
        aiRunRates[1] = 75;
    }
    return 0;
}

/*
================
Btl_AiSkillOutleveled

monsterAiFns 2: when the party is 2 levels above the monster, its first skill half the time
================
*/
s32 Btl_AiSkillOutleveled( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( Btl_PartyOutlevels( unit->def->level, 2 ) ) {
        ok = Btl_TryMonsterSkill( unit, 0, 50 );
    }
    return ok;
}

/*
================
Btl_AiTargetWeakest

monsterAiFns 3: aims the default pick at the party: shuffles the members, sorts them by hp
(lowest first) and takes the first that stands (Btl_IsStandingAt), from the weakest three times in
four, else from the second (always from the weakest when there is one)
================
*/
s32 Btl_AiTargetWeakest( btlCtx_t *ctx, btlUnit_t *unit )
{
    s16 ids[4];
    s32 ret;
    s32 n;
    s32 i;
    s32 j;

    ret = 0;
    n = 0;
    for ( i = 0; i < partySize; i++ ) {
        if ( partyList.ids[i] != -1 ) {
            ids[n++] = partyList.ids[i];
        }
    }
    if ( n != 1 ) {
        for ( i = 0; i < 10; i++ ) {
            Btl_SwapShorts( &ids[rand() % n], &ids[rand() % n] );
        }
        for ( i = 0; i < n; i++ ) {
            for ( j = i + 1; j < n; j++ ) {
                if ( gameState.chars[ids[i]].hp > gameState.chars[ids[j]].hp ) {
                    Btl_SwapShorts( &ids[i], &ids[j] );
                }
            }
        }
    }
    // RULE-EXCEPTION: R30, retail holds the first index in the register of j ($s0, which a
    // separate local does not get) before copying it into i, so j holds it
    if ( Btl_Chance( 100, 75 ) || n == 1 ) {
        j = 0;
    } else {
        j = 1;
    }
    for ( i = j; i < n; i++ ) {
        if ( Btl_IsStandingAt( ctx, GROUP_PARTY, ids[i] ) ) {
            unit->cmd->targetSlot = ids[i];
            unit->cmd->arg |= 1;
            break;
        }
    }
    return ret;
}

/*
================
Btl_AiFleeLate

monsterAiFns 4: from round 3 on, it runs away in four of five turns (and then always flees)
================
*/
s32 Btl_AiFleeLate( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( ctx->rounds >= 3 ) {
        aiRunRates[0] = 80;
        aiRunRates[1] = 100;
    }
    return 0;
}

/*
================
Btl_AiHalfHpSkill

monsterAiFns 5: at half its hp or less, its first skill in four of five turns, else an attack
================
*/
s32 Btl_AiHalfHpSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->maxHp / 2 >= unit->hp ) {
        if ( !Btl_TryMonsterSkill( unit, 0, 80 ) ) {
            unit->cmd->kind = CMD_ENEMY_ATTACK;
            unit->cmd->action = 0;
            if ( unit->chr != NULL || unit->def->animFrames[0][5] == 0 ) {
                battleMenuRing.sound = -1;
            }
        }
        ok = 1;
    }
    return ok;
}

/*
================
Btl_AiFullOrLowHpSkill

monsterAiFns 6: its first skill always at full hp, and in three of four turns at a fifth of it
or less
================
*/
s32 Btl_AiFullOrLowHpSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->hp == unit->maxHp ) {
        ok = Btl_TryMonsterSkill( unit, 0, 100 );
    } else if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        ok = Btl_TryMonsterSkill( unit, 0, 75 );
    }
    return ok;
}

/*
================
Btl_AiLowHpBoostSkill

monsterAiFns 7: the weight of its first skill grows by 25 at half its hp and by 25 more at a
fifth
================
*/
s32 Btl_AiLowHpBoostSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->maxHp / 2 >= unit->hp ) {
        aiSkillRates[0] += 25;
    }
    if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        aiSkillRates[0] += 25;
    }
    return 0;
}

/*
================
Btl_AiLowHpSkill

monsterAiFns 8: its first skill at a fifth of its hp or less
================
*/
s32 Btl_AiLowHpSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        ok = Btl_TryMonsterSkill( unit, 0, 100 );
    }
    return ok;
}

/*
================
Btl_AiAmbushSkill

monsterAiFns 9: its first skill in three of four turns of a battle that ambushed the party
(BTLF_SURPRISE without BTLF_FIRST)
================
*/
s32 Btl_AiAmbushSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( ( ctx->flags & BTLF_SURPRISE_MASK ) == BTLF_SURPRISE ) {
        ok = Btl_TryMonsterSkill( unit, 0, 75 );
    }
    return ok;
}

// the monsters' AI handlers, by btlMonster_t ai: an early pick or a change of the weights
// for this turn; nonzero when the handler picked the command
monsterAiFn_t monsterAiFns[10] = {
    Btl_AiNone,
    Btl_AiFleeOutleveled,
    Btl_AiSkillOutleveled,
    Btl_AiTargetWeakest,
    Btl_AiFleeLate,
    Btl_AiHalfHpSkill,
    Btl_AiFullOrLowHpSkill,
    Btl_AiLowHpBoostSkill,
    Btl_AiLowHpSkill,
    Btl_AiAmbushSkill
};

/*
================
Btl_RunMonsterAi

Picks a monster's command: resets the AI (Btl_LoadMonsterAi), runs its kind's handler
(monsterAiFns by def->ai), and when that picks none, Btl_PickMonsterSkill
================
*/
void Btl_RunMonsterAi( btlCtx_t *ctx, btlUnit_t *unit )
{
    unit->cmd->arg = 0;
    Btl_LoadMonsterAi( unit );
    if ( !monsterAiFns[unit->def->ai]( ctx, unit ) ) {
        Btl_PickMonsterSkill( ctx, unit );
    }
}

/*
================
Btl_TargetMonsterCmdSlot

Picks the target slot of the monster's command unless it has one (arg bit 0x1): in the party,
the member Btl_FindBadOmen names or the first of the shuffled party that stands
(Btl_IsStandingAt); in the current group, half the time the current slot; else a random unit of
the group
================
*/
void Btl_TargetMonsterCmdSlot( btlCtx_t *ctx, btlUnit_t *unit )
{
    s16 ids[4];
    s32 group;
    s32 id;
    s32 i;
    s32 slot;

    if ( unit->cmd->arg & 1 ) {
        return;
    }
    if ( unit->cmd->targetGroup == GROUP_PARTY ) {
        id = Btl_FindBadOmen( ctx );
        if ( id != -1 && Btl_IsStandingAt( ctx, GROUP_PARTY, id ) ) {
            unit->cmd->targetSlot = id;
            return;
        }
        for ( i = 0; i < partySize; i++ ) {
            ids[i] = partyList.ids[i];
        }
        for ( i = 0; i < 10; i++ ) {
            Btl_SwapShorts( &ids[rand() % partySize], &ids[rand() % partySize] );
        }
        for ( i = 0; i < partySize; i++ ) {
            id = ids[i];
            if ( Btl_IsStandingAt( ctx, GROUP_PARTY, id ) ) {
                unit->cmd->targetSlot = id;
                return;
            }
        }
        return;
    }
    group = unit->cmd->targetGroup;
    if ( group == ctx->group && Btl_Chance( 100, 50 ) ) {
        slot = ctx->slot;
    } else {
        // RULE-EXCEPTION: R30, retail keeps the random list position and the slot it holds in
        // one register ($v1; a second local takes $a0)
        slot = ctx->groups.group[group].count != 0 ? rand() % ctx->groups.group[group].count : 0;
        slot = ctx->groups.group[group].ids[slot];
    }
    unit->cmd->targetSlot = slot;
}

/*
================
Btl_TargetMonsterCmd

Picks the target group of the monster's command by the target bits of its action
(Game_GetSpellTarget for a spell, Btl_GetEnemySkillTarget for a skill): the party, the unit's own
side (-1), or half the time the current group and else a random one of ctx->groups.ids; then its
slot (Btl_TargetMonsterCmdSlot), or -1 for the whole group. R36: an implicit-int definition that
falls off its end, as retail does: it keeps $v0 live at the exits (the switch's default branch
leaves its delay slot empty), so it is written s32 with no return value
================
*/
s32 Btl_TargetMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 bits;
    s32 group;

    switch ( unit->cmd->kind ) {
    case CMD_ENEMY_ATTACK:
        unit->cmd->targetGroup = GROUP_PARTY;
        Btl_TargetMonsterCmdSlot( ctx, unit );
        break;
    case CMD_ENEMY_SPELL:
        bits = Game_GetSpellTarget( unit->cmd->action );
        if ( bits & TARGETS_FOES ) {
            unit->cmd->targetGroup = GROUP_PARTY;
        } else if ( bits & TARGETS_ALLIES ) {
            if ( Btl_Chance( 100, 50 ) ) {
                group = ctx->group;
            } else {
                // RULE-EXCEPTION: R30, as Btl_TargetMonsterCmdSlot: one register for the list
                // position and the group it holds
                group = ctx->groups.count != 0 ? rand() % ctx->groups.count : 0;
                group = ctx->groups.ids[group];
            }
            unit->cmd->targetGroup = group;
        }
        if ( bits & TARGETS_MANY ) {
            unit->cmd->targetSlot = -1;
        } else {
            Btl_TargetMonsterCmdSlot( ctx, unit );
        }
        break;
    case CMD_ENEMY_SKILL:
        bits = Btl_GetEnemySkillTarget( unit->cmd->action );
        if ( bits & TARGET_ENEMIES ) {
            unit->cmd->targetGroup = -1;
        } else if ( bits & ( TARGET_ENEMY | TARGET_GROUP ) ) {
            if ( Btl_Chance( 100, 50 ) ) {
                group = ctx->group;
            } else {
                group = ctx->groups.count != 0 ? rand() % ctx->groups.count : 0;
                group = ctx->groups.ids[group];
            }
            unit->cmd->targetGroup = group;
        } else if ( bits & TARGETS_ALLIES ) {
            unit->cmd->targetGroup = GROUP_PARTY;
        }
        if ( bits & TARGETS_MANY ) {
            unit->cmd->targetSlot = -1;
        } else {
            Btl_TargetMonsterCmdSlot( ctx, unit );
        }
        break;
    }
}
