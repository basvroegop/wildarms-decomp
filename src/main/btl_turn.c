// btl_turn.c -- the turns of the battle's units: surprise, running, the turn order and the
// commands, HP, MP, states and abilities, hits and damage
// Starts at file offset 0x5D58C of WILDARMS.EXE; split in lane 137, which cut btl_model.c from the
// start of this file (formerly 5BA18.c), btl_status.c, btl_target.c and the first function of
// btl_state.c from its end. The cuts are group boundaries, see reports/units.md, section 11; the
// file name is invented (R7).

#include "common.h"
#include <memory.h>
#include <rand.h>
#include "main/main.h"

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/* ===== Surprise, running, turn order and commands ===== */

/*
================
Btl_RankPartyBySpeed

Numbers the party units by response (STAT_RESPONSE), highest first, into orderPlace (0xFF for the
slots not in the party; invented name, R7)
================
*/
void Btl_RankPartyBySpeed( void )
{
    btlGroup_t *party;
    s16 ids[3];
    s16 vals[3];
    s32 best;
    s32 bestId;
    s32 id;
    s32 i;
    s32 j;
    s32 k;

    party = &btlCtx->groups.group[GROUP_PARTY];
    for ( i = 0; i < 3; i++ ) {
        party->unit[i].orderPlace = 0xFF;
    }
    if ( partySize == 1 ) {
        party->unit[party->ids[0]].orderPlace = 0;
        return;
    }
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        ids[i] = id;
        vals[i] = party->unit[id].stats[STAT_RESPONSE];
    }
    for ( i = 0; i < partySize - 1; i++ ) {
        best = vals[i];
        bestId = ids[i];
        for ( j = i + 1; j < partySize; j++ ) {
            k = i;
            if ( best < vals[j] ) {
                best = vals[j];
                bestId = ids[j];
                k = j;
            }
            vals[k] = vals[i];
            ids[k] = ids[i];
            vals[i] = best;
            ids[i] = bestId;
        }
    }
    for ( i = 0; i < partySize; i++ ) {
        id = ids[i];
        party->unit[id].orderPlace = i;
    }
}

/*
================
Btl_CountMonsters

The units in all the groups in use (invented name, R7)
================
*/
s32 Btl_CountMonsters( void )
{
    btlCtx_t *ctx;
    s32 i;
    s32 n;

    ctx = btlCtx;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        n += ctx->groups.group[ctx->groups.ids[i]].count;
    }
    return n;
}

/*
================
Btl_GetMonstersSizeKind

The size kind (btlUnit_t.sizeKind) of the monsters, over the first unit of each group in use: with
mean the sum divided by the unit count, else the largest (invented name, R7)
================
*/
s32 Btl_GetMonstersSizeKind( btlCtx_t *ctx, s32 mean )
{
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = &ctx->groups.group[ctx->groups.ids[i]];
        if ( group->count != 0 ) {
            unit = &group->unit[group->ids[0]];
            if ( mean ) {
                n += unit->sizeKind;
            } else if ( n < unit->sizeKind ) {
                n = unit->sizeKind;
            }
        }
    }
    if ( mean ) {
        n /= Btl_CountMonsters();
    }
    return n;
}

/*
================
Btl_RollSurprise

Sets BTLF_SURPRISE one time in ten; then BTLF_FIRST by a chance (firstStrikeChances) of the rank:
the party's mean luck plus responseRanks by how far the party's mean response is above the groups'
(responseDiffs); a party unit with ABIL_NO_SURPRISE takes the surprise back. id is the unit's index
in its group in every loop (invented name, R7)
================
*/
void Btl_RollSurprise( btlCtx_t *ctx )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s32 level[2];
    s32 rank;
    s32 id;
    s32 i;
    s32 j;

    if ( !Btl_Chance( 100, 10 ) ) {
        return;
    }
    rank = 0;
    ctx->flags |= BTLF_SURPRISE;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        rank += ctx->party->unit[id].stats[STAT_LUCK];
    }
    rank /= partySize;
    level[0] = 0;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        level[0] += ctx->party->unit[id].stats[STAT_RESPONSE];
    }
    level[0] /= partySize;
    level[1] = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        grp = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < grp->count; j++ ) {
            id = grp->ids[j];
            level[1] += grp->unit[id].stats[STAT_RESPONSE];
        }
    }
    level[1] /= Btl_CountMonsters();
    // RULE-EXCEPTION: R30, j (the group loop's counter) holds the level difference here: retail
    // keeps it in the register of j and the table cursor in the next; a local of its own swaps them
    j = level[0] - level[1];
    for ( i = 0; i < 6; i++ ) {
        if ( j < responseDiffs[i] ) {
            break;
        }
    }
    rank += responseRanks[i];
    if ( rank > 4 ) {
        rank = 4;
    }
    if ( rank < 0 ) {
        rank = 0;
    }
    if ( Btl_Chance( 100, firstStrikeChances[rank] ) ) {
        ctx->flags |= BTLF_FIRST;
        return;
    }
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        unit = &ctx->groups.group[GROUP_PARTY].unit[id];
        if ( unit->hp != 0 && Btl_TestBit( unit->abilities, ABIL_NO_SURPRISE ) ) {
            ctx->flags &= ~BTLF_SURPRISE;
            return;
        }
    }
}

/*
================
Btl_TryRun

Whether the party gets away (invented name, R7): 2 when it does, by a Btl_Chance chance from the
party's and the groups' mean level, the luck bonus of the party and its units in UST_HIDE
(always after a "Preemptive Strike!!!", or once Btl_ForEachUnit counts every unit); 4 when it
does not, 6 with BTLF_NO_RUN. The chance is built up in one local: the mean bonus, then the level
difference and state added to it (a separate sum swaps ctx and the bonus in s2/s3)
================
*/
s32 Btl_TryRun( btlCtx_t *ctx )
{
    s32 level[2];
    s32 bonus[5] = { 0, 10, 20, 30, 50 };
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 chance;
    s32 state;
    s32 ok;
    s32 n;
    s32 i;
    s32 j;

    if ( ctx->flags & BTLF_NO_RUN ) {
        return 6;
    }
    n = Btl_CountMonsters();
    if ( ( ctx->flags & BTLF_SURPRISE_MASK ) == ( BTLF_FIRST | BTLF_SURPRISE )
        || n == Btl_ForEachUnit( ctx, UNITS_COUNT_HELPLESS ) ) {
        ok = 1;
    } else {
        state = 0;
        level[0] = 0;
        chance = 0;
        for ( i = 0; i < partySize; i++ ) {
            unit = &ctx->party->unit[partyList.ids[i]];
            level[0] += unit->level;
            chance += bonus[unit->stats[STAT_LUCK]];
            if ( Btl_TestBit( unit->stateBits, UST_HIDE ) ) {
                state += 10;
            }
        }
        level[0] /= partySize;
        level[1] = 0;
        chance /= partySize;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                level[1] += group->unit[group->ids[j]].level;
            }
        }
        level[1] /= Btl_CountMonsters();
        chance = ( level[0] + 8 - level[1] ) * 5 + chance + state;
        ok = Btl_Chance( 100, chance );
    }
    if ( ok ) {
        return 2;
    }
    return 4;
}

/*
================
Btl_BuildOrder

Builds the turn order in ctx->order (orderLen entries, group << 8 | slot): the units of the
groups in use sorted by response (STAT_RESPONSE), the party merged in in its own order
(orderPlace), then neighbours whose responses lie close swap at random (orderSpeedDiffs,
orderSwapChances). Jack goes first with FORCE_ACCELERATOR; with FORCE_DOUBLE_ATTACK and a
second command CMD_DEFEND his two commands swap (invented name, R7)
================
*/
// R36: falls off the end, like retail (implicit int, decision A)
s32 Btl_BuildOrder( void )
{
    btlCtx_t *ctx;
    btlGroups_t *groups;
    s16 party[4];
    s16 ids[8];
    s16 speeds[8];
    s16 order[12];
    btlCmd_t cmd;
    s32 best;
    s32 bestId;
    s32 group;
    s32 id;
    s32 n;
    s32 i;
    s32 j;
    s32 k;

    ctx = btlCtx;
    groups = &ctx->groups;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        party[ctx->party->unit[id].orderPlace] = id;
    }
    k = 0;
    for ( i = 0; i < groups->count; i++ ) {
        group = groups->ids[i];
        for ( j = 0; j < groups->group[group].count; j++, k++ ) {
            id = groups->group[group].ids[j];
            ids[k] = ( group << 8 ) | ( id & 0xFF );
            speeds[k] = groups->group[group].unit[id].stats[STAT_RESPONSE];
        }
    }
    n = k;
    for ( i = 0; i < n - 1; i++ ) {
        best = speeds[i];
        bestId = ids[i];
        for ( j = i + 1; j < n; j++ ) {
            k = i;
            if ( best < speeds[j] ) {
                best = speeds[j];
                bestId = ids[j];
                k = j;
            }
            speeds[k] = speeds[i];
            ids[k] = ids[i];
            speeds[i] = best;
            ids[i] = bestId;
        }
    }
    for ( i = 0; i < 11; i++ ) {
        ctx->order[i] = 0xFFFF;
    }
    ctx->orderLen = 0;
    j = 0;
    for ( i = 0; i < partySize; i++ ) {
        id = party[i];
        for ( ; j < n; j++ ) {
            if ( ctx->party->unit[id].stats[STAT_RESPONSE] >= speeds[j] ) {
                break;
            }
            ctx->order[ctx->orderLen] = ids[j];
            order[ctx->orderLen] = speeds[j];
            ctx->orderLen++;
        }
        ctx->order[ctx->orderLen] = ( 4 << 8 ) | ( party[i] & 0xFF );
        order[ctx->orderLen] = ctx->party->unit[id].stats[STAT_RESPONSE];
        ctx->orderLen++;
    }
    for ( ; j < n; j++ ) {
        ctx->order[ctx->orderLen] = ids[j];
        order[ctx->orderLen] = speeds[j];
        ctx->orderLen++;
    }
    for ( i = ctx->orderLen - 1; i > 0; i-- ) {
        if ( ( ctx->order[i] >> 8 ) == 4 && ( ctx->order[i - 1] >> 8 ) == 4 ) {
            continue;
        }
        k = order[i] - order[i - 1];
        for ( j = 0; j < 10; j++ ) {
            if ( k < orderSpeedDiffs[j] ) {
                break;
            }
        }
        // RULE-EXCEPTION: R30, decision X: k, the gap between the speeds, also holds the swap
        // chance. Passed directly, k loses $a3 to the reduced giv &ids[k] and 17 words differ; US
        // and EU (cdk) are exact with this reuse (lane 94)
        k = orderSwapChances[j];
        if ( Btl_Chance( 100, k ) ) {
            Btl_SwapShorts( &ctx->order[i], &ctx->order[i - 1] );
            Btl_SwapShorts( &order[i], &order[i - 1] );
        }
    }
    if ( ctx->party->unit[1].force == FORCE_ACCELERATOR ) {
        for ( i = 0; i < ctx->orderLen; i++ ) {
            if ( ctx->order[i] == 0x401 ) {
                break;
            }
        }
        if ( i == ctx->orderLen ) {
            return;
        }
        Btl_SwapShorts( &ctx->order[i], &ctx->order[0] );
    }
    if ( ctx->party->unit[1].force == FORCE_DOUBLE_ATTACK
        && ctx->party->unit[1].cmds[1].kind == CMD_DEFEND ) {
        cmd = ctx->party->unit[1].cmds[0];
        ctx->party->unit[1].cmds[0] = ctx->party->unit[1].cmds[1];
        ctx->party->unit[1].cmds[1] = cmd;
        ctx->party->unit[1].cmds[0].kind |= CMD_SECOND;
        ctx->party->unit[1].cmds[1].kind &= 0xF;
    }
}


/*
================
Btl_NextInOrder

Takes entry orderPos of the turn order into group and slot; true for a party unit (invented
name, R7)
================
*/
s32 Btl_NextInOrder( btlCtx_t *ctx )
{
    ctx->group = ctx->order[ctx->orderPos] >> 8;
    ctx->slot = ctx->order[ctx->orderPos] & 0xFF;
    return ctx->group == GROUP_PARTY;
}

/*
================
Btl_StartCmd

Starts command kind cmd of unit: its handler (UNITH_START for CMD_ATTACK and CMD_SKILL, UNITH_AIM,
UNITH_SUMMON, UNITH_RUN_AWAY, UNITH_RESTLESS for the others), no hit pending. Cecilia's
SPELL_RANDOMIZER draws its spell anew: a row of randomizerSpells by her luck (randomizerRows), then
an entry of the row (invented name, R7)
================
*/
void Btl_StartCmd( btlCtx_t *ctx, btlUnit_t *unit, s32 cmd )
{
    s32 id;

    unit->handler = UNITH_IDLE;
    switch ( cmd ) {
    case CMD_ATTACK:
        Btl_GainForce( unit, 0 );
    case CMD_SKILL:
        unit->handler = UNITH_START;
        if ( unit->chr == NULL ) {
            break;
        }
        if ( unit->slot == CHAR_CECILIA && unit->cmd->action == SPELL_RANDOMIZER ) {
            // RULE-EXCEPTION: R30, retail keeps the row and the id in one register (s0)
            id = randomizerRows[unit->stats[STAT_LUCK]][rand() & 0xF];
            id = randomizerSpells[id][rand() % randomizerCounts[id]];
            unit->cmd->action = id;
            unit->cmd->targetGroup = ( spellDefs[id].targets & TARGETS_ALLIES ) ? GROUP_PARTY : -1;
            unit->cmd->targetSlot = -1;
            Btl_SetBit( unit, unit->stateBits, UST_RANDOMIZER );
        }
        break;
    case CMD_ITEM:
        unit->handler = UNITH_AIM;
        break;
    case CMD_GUARDIAN:
        unit->handler = UNITH_SUMMON;
        break;
    case CMD_RUN_AWAY:
        unit->handler = UNITH_RUN_AWAY;
        break;
    case CMD_ENEMY_SKILL:
    case CMD_ENEMY_SPELL:
        unit->handler = UNITH_AIM;
        break;
    case CMD_ENEMY_ATTACK:      // its own label: retail's case tree splits at CMD_RESTLESS
        unit->handler = UNITH_AIM;
        break;
    case CMD_RESTLESS:
        unit->handler = UNITH_RESTLESS;
        break;
    }
    unit->hitBySlot = 0xFF;
    unit->hitByGroup = 0xFF;
    unit->step = 0;
    unit->flags &= ~0x4;
    unit->flags &= ~0x40;
    unit->flags &= ~0x80;
    unit->flags &= ~0x800;
    unit->flags &= ~0x10;
}

/*
================
Btl_AutoCmd

btl_auto's Btl_PickAutoCmd picks the command of a party unit on Auto Battle or under UST_CONFUSION
or UST_RAGE; -1 for the others (invented name, R7)
================
*/
s32 Btl_AutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->chr->autoBattle != 0 || Btl_TestBit( unit->stateBits, UST_CONFUSION )
         || Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        return Btl_PickAutoCmd( ctx, unit );
    }
    return -1;
}

/*
================
Btl_SetMonsterAttack

Sets the unit's command to a plain attack (CMD_ENEMY_ATTACK; entry the last of the eight slots
that its def enables (skillRates) with skills 0xFF, or slot 7 when it is enabled; invented name, R7)
================
*/
void Btl_SetMonsterAttack( btlUnit_t *unit )
{
    s32 i;

    unit->cmd->kind = CMD_ENEMY_ATTACK;
    unit->cmd->action = 0;
    if ( unit->chr != NULL || unit->def->animFrames[0][5] == 0 ) {
        battleMenuRing.sound = -1;
    }
    for ( i = 0; i < 8; i++ ) {
        if ( unit->def->skillRates[i] != 0 && ( unit->def->skills[i] == 0xFF || i == 7 ) ) {
            unit->cmd->entry = i;
        }
    }
}

/*
================
Btl_PickMonsterCmd

Picks the monster's command by its states: none under UST_PRISON, UST_SLEEP or UST_NULLIFY; a
plain attack under UST_CONFUSION (at a random target three times in four, flag 0x2) or
UST_SILENCE; else btl_ai's Btl_RunMonsterAi picks it (invented name, R7)
================
*/
void Btl_PickMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( Btl_TestBit( unit->stateBits, UST_PRISON ) || Btl_TestBit( unit->stateBits, UST_SLEEP )
         || Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
        unit->cmd->kind = 0;
        unit->cmd->action = 0;
    } else if ( Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
        Btl_SetMonsterAttack( unit );
        if ( Btl_Chance( 100, 75 ) ) {
            unit->flags |= 0x2;
        }
    } else if ( Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
        Btl_SetMonsterAttack( unit );
    } else {
        Btl_RunMonsterAi( ctx, unit );
    }
}

/*
================
Btl_FindBadOmen

The last party character with UST_BAD_OMEN, -1 for none (invented name, R7)
================
*/
s32 Btl_FindBadOmen( btlCtx_t *ctx )
{
    s32 i;
    s32 id;
    s32 found;

    found = -1;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        if ( Btl_TestBit( ctx->party->unit[id].stateBits, UST_BAD_OMEN ) ) {
            found = id;
        }
    }
    return found;
}

/*
================
Btl_QueueRemoval

Appends the unit at group, slot to the units to take out (btlRemovals; Btl_StateActed runs
Btl_RemoveUnit on them; invented name, R7)
================
*/
void Btl_QueueRemoval( s32 group, s32 slot )
{
    s32 n;

    n = btlRemovals.count;
    btlRemovals.groups[n] = group;
    btlRemovals.slots[n] = slot;
    btlRemovals.count++;
}

/*
================
Btl_RemoveUnit

Takes slot out of group's list, and the group out of the list in use once it is empty
(invented name, R7)
================
*/
void Btl_RemoveUnit( btlCtx_t *ctx, s32 group, s32 slot )
{
    btlGroup_t *grp;
    s32 i;
    s32 j;

    grp = &ctx->groups.group[group];
    for ( i = j = 0; i < grp->count; i++, j++ ) {
        if ( grp->ids[i] == slot ) {
            j++;
        }
        grp->ids[i] = grp->ids[j];
    }
    if ( --grp->count == 0 ) {
        for ( i = j = 0; i < ctx->groups.count; i++, j++ ) {
            if ( ctx->groups.ids[i] == group ) {
                j++;
            }
            ctx->groups.ids[i] = ctx->groups.ids[j];
        }
        ctx->groups.count--;
    }
}

/*
================
Btl_IsStanding

Whether the unit can still act: HP left and not UST_DOWN (invented name, R7)
================
*/
s32 Btl_IsStanding( btlUnit_t *unit )
{
    if ( Btl_TestBit( unit->stateBits, UST_DOWN ) || unit->hp <= 0 ) {
        return 0;
    }
    return 1;
}

/*
================
Btl_CountStandingParty

The standing party units (invented name, R7)
================
*/
s32 Btl_CountStandingParty( btlCtx_t *ctx )
{
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < partySize; i++ ) {
        n += Btl_IsStandingAt( ctx, GROUP_PARTY, partyList.ids[i] );
    }
    return n;
}

/*
================
Btl_IsStandingAt

Btl_IsStanding for the unit at group, slot; for slot -1 whether the group has units, for group
-1 always (invented name, R7)
================
*/
s32 Btl_IsStandingAt( btlCtx_t *ctx, s32 group, s32 slot )
{
    if ( group == -1 ) {
        return 1;
    }
    if ( slot != -1 ) {
        return Btl_IsStanding( &ctx->groups.group[group].unit[slot] ) != 0;
    }
    return ctx->groups.group[group].count != 0;
}

/*
================
Btl_RetargetCmd

Points the unit's command at the first unit of its target group, or of the first group in use
when that one is gone (invented name, R7)
================
*/
void Btl_RetargetCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 group;

    group = unit->cmd->targetGroup;
    if ( unit->cmd->targetSlot == -1 ) {
        unit->cmd->targetGroup = ctx->groups.ids[0];
    } else if ( ctx->groups.group[group].count == 0 ) {
        group = ctx->groups.ids[0];
        unit->cmd->targetGroup = group;
        unit->cmd->targetSlot = ctx->groups.group[group].ids[0];
    } else {
        unit->cmd->targetSlot = ctx->groups.group[group].ids[0];
    }
}

/*
================
Btl_SetMoveToTarget

Sets where move ends (pos): at unit's own group, -2: the battle's centre; -1: the mean of every
unit in the groups in use; slot -1: the mean of group's units; else at the target (its home when
unit has flag 0x4). R36: an implicit-int definition that falls off its end, as retail does: it
keeps $v0 live at the exits (its early-out branches leave their delay slots empty), so it is
written s32 with no return value (invented name, R7)
================
*/
s32 Btl_SetMoveToTarget( btlCtx_t *ctx, btlUnit_t *unit, btlMove_t *move,
                   s32 group, s32 slot )
{
    btlGroup_t *grp;
    btlUnit_t *target;
    s32 n;
    s32 i;
    s32 j;

    move->pos = ctx->centre;
    if ( group == unit->group || group == -2 ) {
        return;
    }
    if ( group == -1 ) {
        n = 0;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            grp = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < grp->count; j++ ) {
                target = &grp->unit[grp->ids[j]];
                move->pos.vx += target->move.pos.vx;
                move->pos.vy += target->move.pos.vy;
                move->pos.vz += target->move.pos.vz;
                n++;
            }
        }
        move->pos.vx /= n;
        move->pos.vy /= n;
        move->pos.vz /= n;
    } else if ( slot == -1 ) {
        grp = &ctx->groups.group[group];
        n = 0;
        for ( i = 0; i < grp->count; i++ ) {
            target = &grp->unit[grp->ids[i]];
            move->pos.vx += target->move.pos.vx;
            move->pos.vy += target->move.pos.vy;
            move->pos.vz += target->move.pos.vz;
            n++;
        }
        move->pos.vx /= n;
        move->pos.vy /= n;
        move->pos.vz /= n;
    } else if ( unit->flags & 0x4 ) {
        Btl_SetMovePos( move, &ctx->groups.group[group].unit[slot].home );
    } else {
        move->pos = ctx->groups.group[group].unit[slot].move.pos;
    }
}

/*
================
Btl_GetTargetPos

Btl_SetMoveToTarget's position for pos, each unit's offset added (Btl_AddPos): -2: the battle's
centre; -1: the mean of every unit in the groups in use; slot -1: the mean of group's units; else
the target. R36: an implicit-int definition that falls off its end, as Btl_SetMoveToTarget (its
early return leaves the branch delay slot empty; invented name, R7)
================
*/
s32 Btl_GetTargetPos( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot,
                   VECTOR *pos )
{
    btlGroup_t *grp;
    btlUnit_t *target;
    s32 n;
    s32 i;
    s32 j;

    *pos = ctx->centre;
    if ( group == -2 ) {
        return;
    }
    if ( group == -1 ) {
        n = 0;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            grp = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < grp->count; j++ ) {
                target = &grp->unit[grp->ids[j]];
                pos->vx += target->move.pos.vx;
                pos->vy += target->move.pos.vy;
                pos->vz += target->move.pos.vz;
                Btl_AddPos( pos, &target->offset );
                n++;
            }
        }
        if ( n != 0 ) {
            pos->vx /= n;
            pos->vy /= n;
            pos->vz /= n;
        }
    } else if ( slot == -1 ) {
        grp = &ctx->groups.group[group];
        n = 0;
        for ( i = 0; i < grp->count; i++ ) {
            target = &grp->unit[grp->ids[i]];
            pos->vx += target->move.pos.vx;
            pos->vy += target->move.pos.vy;
            pos->vz += target->move.pos.vz;
            Btl_AddPos( pos, &target->offset );
            n++;
        }
        if ( n != 0 ) {
            pos->vx /= n;
            pos->vy /= n;
            pos->vz /= n;
        }
    } else if ( group >= 0 && slot >= 0 ) {
        target = &ctx->groups.group[group].unit[slot];
        *pos = target->move.pos;
        Btl_AddPos( pos, &target->offset );
    }
}

/*
================
Btl_GetTouchDist

The distance at which the unit at group, slot touches one of radius: the two radii together; 7
without a unit (invented name, R7)
================
*/
s32 Btl_GetTouchDist( btlCtx_t *ctx, s32 group, s32 slot, s32 radius )
{
    if ( group == -1 || slot == -1 ) {
        return 7;
    }
    return ctx->groups.group[group].unit[slot].radius + radius;
}

/*
================
Btl_RollFastDraw

1 with a chance of 16, 8, 4, 2 or 1 in 16, by the chance class of Fast Draw id (its
fastDrawDefs record's first byte, Btl_GetFastDrawClass; invented name, R7)
================
*/
s32 Btl_RollFastDraw( s32 id )
{
    s32 chance[5] = { 16, 8, 4, 2, 1 };

    return Btl_Chance( 16, chance[Btl_GetFastDrawClass( id )] );
}

/*
================
Btl_ShowMastered

When unit's current command has arg set (a Fast Draw used for the first time): shows
BTL_MSG_MASTERED for the context's unit and the Fast Draw, and clears arg (invented name, R7)
================
*/
void Btl_ShowMastered( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->cmd->arg != 0 ) {
        // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (btl_unit.h)
        Btl_ShowMessage( BTL_MSG_MASTERED, 0, ctx->slot, unit->cmd->action & 0xF, 0, 0, 0 );
        unit->cmd->arg = 0;
    }
}

/* ===== HP, MP, states and abilities ===== */

/*
================
Btl_ClearBattleStates

Clears the battle's states (bits, counters and values) when mode is 0 (the context's
counterpart of Btl_ClearStates; invented name, R7)
================
*/
s32 Btl_ClearBattleStates( btlCtx_t *ctx, s32 mode )
{
    btlStates_t *state = &ctx->states;

    if ( mode == 0 ) {
        memset( state->bits, 0, sizeof( state->bits ) );
        // BUG: clears 0x20 bytes from the 16 counters, which runs over the first half of the
        // values (cleared next anyway)
        memset( state->timers, 0, sizeof( state->values ) );
        memset( state->values, 0, sizeof( state->values ) );
    }
    return 0;
}

/*
================
Btl_LoadHp

A party unit's HP from its character, a monster's from its kind (invented name, R7)
================
*/
void Btl_LoadHp( btlUnit_t *unit )
{
    if ( unit->chr ) {
        unit->hp = unit->chr->hp;
        unit->maxHp = unit->chr->maxHp;
    } else {
        unit->hp = unit->def->hp;
        unit->maxHp = unit->def->maxHp;
    }
}

/*
================
Btl_SaveHp

A party unit's HP back to its character (invented name, R7)
================
*/
void Btl_SaveHp( btlUnit_t *unit )
{
    if ( unit->chr ) {
        unit->chr->hp = unit->hp;
        unit->chr->maxHp = unit->maxHp;
    }
}

/*
================
Btl_LoadMp

As Btl_LoadHp, the MP (invented name, R7)
================
*/
void Btl_LoadMp( btlUnit_t *unit )
{
    if ( unit->chr ) {
        unit->mp = unit->chr->mp;
        unit->maxMp = unit->chr->maxMp;
    } else {
        unit->mp = unit->def->mp;
        unit->maxMp = unit->def->maxMp;
    }
}

/*
================
Btl_SaveMp

As Btl_SaveHp, the MP (invented name, R7)
================
*/
void Btl_SaveMp( btlUnit_t *unit )
{
    if ( unit->chr ) {
        unit->chr->mp = unit->mp;
        unit->chr->maxMp = unit->maxMp;
    }
}

/*
================
Btl_ClearStates

Clears the unit's state bits and their counters: mode 0 and 6 all of them (0 then takes the
first byte from its character and starts the counters of UST_CONFUSION and UST_NULLIFY at
random), mode 8 the first eight (invented name, R7)
================
*/
void Btl_ClearStates( btlUnit_t *unit, s32 mode )
{
    if ( unit->chr ) {
        switch ( mode ) {
        case 0:
            memset( unit->stateBits, 0, sizeof( unit->stateBits ) );
            memset( unit->stateTimers, 0, sizeof( unit->stateTimers ) );
            memset( unit->stateValues, 0, sizeof( unit->stateValues ) );
            unit->stateBits[0] = unit->chr->states;
            if ( Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
                unit->stateTimers[UST_CONFUSION] = -( ( rand() & 8 ) + 1 );
            }
            if ( Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
                unit->stateTimers[UST_NULLIFY] = -1 - ( rand() & 3 );
            }
            break;
        case 6:
            memset( unit->stateBits, 0, sizeof( unit->stateBits ) );
            memset( unit->stateTimers, 0, sizeof( unit->stateTimers ) );
            memset( unit->stateValues, 0, sizeof( unit->stateValues ) );
            unit->chr->states = 0;
            break;
        case 8:
            memset( unit->stateBits, 0, 1 );
            memset( unit->stateTimers, 0, 8 );
            memset( unit->stateValues, 0, 8 * sizeof( unit->stateValues[UST_POISON] ) );
            unit->chr->states = 0;
            Btl_ClearBit( unit, unit->stateBits, UST_SLEEP );
            unit->stateTimers[UST_SLEEP] = 0;
            break;
        }
    } else if ( mode == 0 || mode == 6 ) {
        memset( unit->stateBits, 0, sizeof( unit->stateBits ) );
        memset( unit->stateTimers, 0, sizeof( unit->stateTimers ) );
        memset( unit->stateValues, 0, sizeof( unit->stateValues ) );
    }
}

/*
================
Btl_LoadAccessoryAbilities

Copies the four bytes abilities of the party unit's accessory (itemDefs) into abilities (invented
name, R7)
================
*/
void Btl_LoadAccessoryAbilities( btlUnit_t *unit )
{
    s32 i;

    for ( i = 0; i < 4; i++ ) {
        if ( unit->chr->equip[EQUIP_ACCESSORY] >= 0 ) {
            unit->abilities[i] = itemDefs[unit->chr->equip[EQUIP_ACCESSORY]].abilities[i];
        }
    }
}

/*
================
Btl_LoadMonsterAbilities

Sets the ability bits that the flags of the monster's kind (def->flags, MONF_*) give (invented name,
R7)
================
*/
void Btl_LoadMonsterAbilities( btlUnit_t *unit )
{
    if ( unit->def->flags & MONF_NO_STATES ) {
        Btl_SetBit( unit, unit->abilities, ABIL_NO_AILMENTS );
        Btl_SetBit( unit, unit->abilities, ABIL_NO_SLEEP );
        Btl_SetBit( unit, unit->abilities, 3 );
        Btl_SetBit( unit, unit->abilities, 4 );
        Btl_SetBit( unit, unit->abilities, 2 );
        Btl_SetBit( unit, unit->abilities, ABIL_NO_PRISON );
        Btl_SetBit( unit, unit->abilities, ABIL_NO_BANISH );
        Btl_SetBit( unit, unit->abilities, ABIL_NO_FATAL );
    }
    if ( unit->def->flags & 0x2000 ) {
        Btl_SetBit( unit, unit->abilities, ABIL_NO_SLEEP );
        Btl_SetBit( unit, unit->abilities, 3 );
        Btl_SetBit( unit, unit->abilities, 4 );
        Btl_SetBit( unit, unit->abilities, ABIL_NO_FATAL );
    }
    if ( unit->def->flags & MONF_NO_PRISON ) {
        Btl_SetBit( unit, unit->abilities, ABIL_NO_PRISON );
    }
}

/*
================
Btl_ResetAbilities

Modes 0 and 1 load the unit's abilities anew (Btl_LoadAccessoryAbilities or
Btl_LoadMonsterAbilities; invented name, R7)
================
*/
void Btl_ResetAbilities( btlUnit_t *unit, s32 arg1 )
{
    if ( unit->chr ) {
        if ( arg1 < 2 ) {
            if ( arg1 >= 0 ) {
                memset( unit->abilities, 0, 4 );
                Btl_LoadAccessoryAbilities( unit );
            }
        }
    } else if ( arg1 < 2 ) {
        if ( arg1 >= 0 ) {
            memset( unit->abilities, 0, 4 );
            Btl_LoadMonsterAbilities( unit );
        }
    }
}

/*
================
Btl_TestBit

Bit bit of the bit array bits, most significant first
================
*/
s32 Btl_TestBit( u8 *bits, s32 bit )
{
    return bits[bit / 8] & ( 0x80 >> ( bit % 8 ) );
}

/*
================
Btl_SetBit

Sets bit bit of the bit array bits; the first byte of unit's stateBits also goes to its
character. R36: an implicit-int definition that falls off its end (no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: the callers that ignore the result
// (game_spell's spellFns handlers, Spell_DummyDoll) set their own $v0 after the call as GCC does
// only for a call that returns a value
s32 Btl_SetBit( btlUnit_t *unit, u8 *bits, s32 bit )
{
    bits[bit / 8] |= 0x80 >> ( bit % 8 );
    if ( unit && unit->chr && unit->stateBits == bits && bit < 8 ) {
        unit->chr->states = unit->stateBits[0];
    }
}

/*
================
Btl_ClearBit

Clears bit bit of the bit array bits, as Btl_SetBit
================
*/
void Btl_ClearBit( btlUnit_t *unit, u8 *bits, s32 bit )
{
    bits[bit / 8] &= ~( 0x80 >> ( bit % 8 ) );
    if ( unit && unit->chr && unit->stateBits == bits && bit < 8 ) {
        unit->chr->states = unit->stateBits[0];
    }
}

/* ===== Hits: parry, critical hits, damage ===== */

/*
================
Btl_TryParry

Whether unit parries the blow of the unit at group, slot (invented name, R7): never Jack's under
FORCE_SONIC_VISION, nor anything but a plain attack (CMD_ATTACK, CMD_ENEMY_ATTACK); always with
sure; else not while unit sleeps, is under UST_NULLIFY or UST_FLASH, and then by the chance of its
parry (STAT_PARRY) in 100
================
*/
s32 Btl_TryParry( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot,
                   s32 sure )
{
    btlUnit_t *target;
    s32 chance;

    if ( group < 0 || slot < 0 ) {
        return 0;
    }
    target = &ctx->groups.group[group].unit[slot];
    if ( target->slot == CHAR_JACK && target->group == GROUP_PARTY
         && target->force == FORCE_SONIC_VISION ) {
        return 0;
    }
    if ( target->cmd->kind != CMD_ATTACK && target->cmd->kind != CMD_ENEMY_ATTACK ) {
        return 0;
    }
    if ( sure ) {
        return sure;
    }
    if ( Btl_TestBit( unit->stateBits, UST_SLEEP )
        || Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
        return 0;
    }
    chance = unit->stats[STAT_PARRY];
    if ( Btl_TestBit( unit->stateBits, UST_FLASH ) ) {
        return 0;
    }
    return Btl_Chance( 100, chance );
}

/*
================
Btl_FlashCritical

The flash of a critical hit at pos (BTL_MSG_CRITICAL; invented name, R7): a red screen flash
(Gfx_SetFade), the colour matrix and back colour moved (Btl_SetLightColor) and the light sent
there and back (Btl_ReturnLight); sound 0x1A
================
*/
void Btl_FlashCritical( btlCtx_t *ctx, VECTOR *pos )
{
    if ( Gfx_IsFading() == 0 ) {
        Gfx_SetFade( 0xFF, 0, 0, 0xFA, 0, 0, 1, -1 );
    }
    Btl_SetLightColor( ctx, 0x2000, 0x800, 0x800, -12, 0, 2 );
    Btl_SetLightColor( ctx, 0x10, 0x10, 0x10, -12, 0, 4 );
    ctx->light.move.pos = *pos;
    Btl_ReturnLight( ctx, 0x20 );
    Snd_Play( 0x1A );
}

/*
================
Btl_CanTakeCmd

False when the unit has one of the state bits of list kind of cmdBlockStates (-1 ends), or, for
kind 0, when its character is on Auto Battle (invented name, R7)
================
*/
s32 Btl_CanTakeCmd( btlCtx_t *ctx, s32 group, s32 slot, s32 kind )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s32 i;
    s32 ok;

    grp = &ctx->groups.group[group];
    unit = &grp->unit[slot];
    ok = 1;
    for ( i = 0; i < 7; i++ ) {
        if ( cmdBlockStates[kind][i] == -1 ) {
            break;
        }
        if ( Btl_TestBit( unit->stateBits, cmdBlockStates[kind][i] ) ) {
            ok = 0;
        }
    }
    if ( kind == 0 && unit->chr->autoBattle ) {
        ok = 0;
    }
    return ok;
}

/*
================
Btl_RollCritical

Whether the party unit at group, slot hits unit critically ("A Critical Hit!!!"; invented name,
R7): only a plain attack (CMD_ATTACK) can, by the criticalChances chance of its luck, always under
UST_HIDE, with ability 21 at low HP (Menu_ValueColour 2), under BST_GELLA_COIN, and for Jack under
FORCE_SONIC_VISION or with his skill 15 at full HP. Sets or clears unit's flag 0x1 by it (no
defence then, Btl_CalcDamage), and the striker gets Btl_GainForce( 8 )
================
*/
s32 Btl_RollCritical( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot )
{
    btlUnit_t *target;
    s32 block;
    s32 kind1;      // the target's command is of kind 1 (EU exact with it too)

    block = 0;
    if ( group != GROUP_PARTY ) {
        unit->flags &= ~1;
        return 0;
    }
    target = &ctx->groups.group[group].unit[slot];
    kind1 = target->cmd->kind == CMD_ATTACK;
    if ( kind1 ) {
        block = Btl_Chance( 100, criticalChances[target->stats[STAT_LUCK]] );
        if ( Btl_TestBit( target->stateBits, UST_HIDE ) ) {
            block = 1;
        }
        if ( Btl_TestBit( target->abilities, 21 )
             && Menu_ValueColour( target->hp, target->maxHp ) == 2 ) {
            block = 1;
        }
        if ( Btl_TestBit( ctx->states.bits, BST_GELLA_COIN ) ) {
            block = 1;
        }
        if ( target->slot == CHAR_JACK ) {
            if ( target->force == FORCE_SONIC_VISION ) {
                block = 1;
            }
            if ( target->cmd->action == 15 && target->hp == target->maxHp ) {
                block = 1;
            }
        }
        if ( block ) {
            unit->flags |= 1;
        } else {
            unit->flags &= ~1;
        }
    } else {
        unit->flags &= ~1;
    }
    if ( block ) {
        Btl_GainForce( target, 8 );
    }
    return block;
}

#ifdef NON_MATCHING
/*
================
Btl_CalcDamage

The damage of the hit unit takes (invented name, R7), from the unit at hitByGroup, hitBySlot by
its command's kind: a plain attack twice its attack less unit's defence (none after a critical
hit), spread by 10 percent and by the forceLevelPcts percentage of the striker's (or for
CMD_ENEMY_ATTACK the unit's) forceLevel, doubled three times in four with ABIL_DOUBLE_ATTACK; a
skill, Guardian or spell the hitAmount computed before, less unit's resistance for the magic. The
command's element goes to hitElements; times hits (then cleared), not below 0, times the element
factor of Btl_SetupElements( unit, 7 ) / 16 and at most 9999. Under UST_DOWN its HP; the command ids
0x33 (CMD_ENEMY_SPELL, and CMD_SKILL for Cecilia) and 0xE, 0x47, 0x48 (CMD_ENEMY_SKILL) give
hitAmount as it is (retail cross-jumps the three returns)

NON_MATCHING: same opcodes as retail (2026-12-01; the two bytes it reads, element of
armDef_t and element of enemySkillDef_t, are in game_tables.h now); left: unit, kind
and value rotate through $s0..$s2 (retail: value $s0, kind $s1, unit $s2). A global-alloc
priority wall: value is live from the entry (the uninitialised default path), so its priority
is the lowest of the three. Exact only when every value reference from the multiply on is
weighted by two loop levels (the tail inside two nested do { } while ( 0 ): a fakematch, R17).
A third pseudo for the tail (s4) and a static inline helper for it (score 373) do not help
Lane 142: about 1300 forms of the head, the switch's arms and the tail. Nearest: the elements' factor
applied in two steps (value *= Btl_SetupElements( unit, 7 ); value /= 16;), US 32 but EU 37 words,
so not taken over
================
*/
s32 Btl_CalcDamage( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlUnit_t           *actor;
    s32                 value;
    s32                 slot;
    s32                 def;
    s32                 kind;
    s32                 id;
    u8                  cmd;

    slot = unit->hitBySlot;
    actor = &ctx->groups.group[unit->hitByGroup].unit[slot];
    kind = actor->cmd->kind;
    id = actor->cmd->action;
    if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
        unit->hits = 0;
        return unit->hp;
    }
    def = unit->stats[STAT_DEFENCE];
    if ( unit->flags & 0x1 ) {
        def = 0;
    }
    switch ( kind ) {
    case CMD_ENEMY_ATTACK:
        value = Btl_Vary( Btl_Vary( actor->stats[STAT_ATTACK] * 2 - def, 10, 0 ),
                               forceLevelPcts[unit->forceLevel], -1 );
        unit->hitElements = actor->attackElements;
        break;
    case CMD_ATTACK:
        value = Btl_Vary( Btl_Vary( actor->stats[STAT_ATTACK] * 2 - def, 10, 0 ),
                               forceLevelPcts[actor->forceLevel], 1 );
        if ( Btl_TestBit( actor->abilities, ABIL_DOUBLE_ATTACK ) && Btl_Chance( 100, 75 ) ) {
            value *= 2;
        }
        unit->hitElements = actor->attackElements;
        break;
    case CMD_SKILL:
        if ( unit->flags & 0x880 ) {
            slot = 2;
        }
        switch ( slot ) {
        case CHAR_RUDY:
            value = Btl_Vary( Btl_Vary( unit->hitAmount, 10, 0 ),
                                   forceLevelPcts[actor->forceLevel], 1 );
            unit->hitElements = armDefs[id].element;
            break;
        case CHAR_JACK:
            value = Btl_Vary( Btl_Vary( unit->hitAmount, 10, 0 ),
                                   forceLevelPcts[actor->forceLevel], 1 );
            unit->hitElements = fastDrawDefs[id & 0xF].element;
            if ( ( id & 0xF ) == 12 ) {
                unit->hitElements |= actor->attackElements;
            }
            break;
        case CHAR_CECILIA:
            if ( actor->cmd->action == 0x33 ) {
                unit->hits = 0;
                return unit->hitAmount;
            }
            value = Btl_Vary( Btl_Vary( unit->hitAmount - unit->stats[STAT_RESISTANCE], 10, 0 ),
                                   forceLevelPcts[actor->forceLevel], 1 );
            unit->hitElements = spellDefs[id].mask;
            break;
        }
        break;
    case CMD_GUARDIAN:
        value = Btl_Vary( unit->hitAmount - unit->stats[STAT_RESISTANCE], 10, 0 );
        unit->hitElements = guardianDefs[id].element;
        break;
    case CMD_ENEMY_SPELL:
        if ( actor->cmd->action == 0x33 ) {
            unit->hits = 0;
            return unit->hitAmount;
        }
        value = Btl_Vary( unit->hitAmount - unit->stats[STAT_RESISTANCE], 10, 0 );
        unit->hitElements = spellDefs[id].mask;
        break;
    case CMD_ENEMY_SKILL:
        cmd = actor->cmd->action;
        if ( cmd == 0xE || cmd == 0x47 || cmd == 0x48 ) {
            unit->hits = 0;
            return unit->hitAmount;
        }
        value = Btl_Vary( unit->hitAmount, 10, 0 );
        unit->hitElements = enemySkillDefs[id].element;
        break;
    }
    // BUG: value is not set for any other kind (R36: as retail)
    value *= unit->hits;
    unit->hits = 0;
    if ( value < 0 ) {
        value = 0;
    }
    value = value * Btl_SetupElements( unit, 7 ) / 16;
    if ( value >= 10000 ) {
        value = 9999;
    }
    return value;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/btl_turn", Btl_CalcDamage);
#endif
