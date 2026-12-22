// btl_guardianhit.c -- the hits of the Guardians (guardianFns)
// Starts at file offset 0x9010C of WILDARMS.EXE; split from btl_uppereffect.c (formerly 8CCB8.c)
// in lane 139. The cut is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

s16 partySize;                      /* a .sbss common: this unit reaches it through $gp */

/* ===== Guardians (guardianDefs; guardianFns by rune) ===== */

/*
================
Btl_GetGuardianDef

The guardianDefs entry of id
================
*/
guardianDef_t *Btl_GetGuardianDef( s32 id )
{
    return &guardianDefs[id];
}

/*
================
Btl_GuardianSetState

Sets state bit of the unit of group and slot at id's guardianDefs chance, as Btl_SkillSetState
without its side effects (invented name, R7)
================
*/
s32 Btl_GuardianSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit )
{
    guardianDef_t       *entry = Btl_GetGuardianDef( id );
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];

    if ( bit == UST_DOWN
         && ( Btl_TestBit( target->stateBits, UST_SOUL_GUARD )
              || Btl_TestBit( target->abilities, ABIL_NO_FATAL ) ) ) {
        return 0;
    }
    if ( Btl_Chance( 100, entry->chance ) && !Btl_ResistsState( target, bit ) ) {
        Btl_SetBit( target, target->stateBits, bit );
    }
    return Btl_TestBit( target->stateBits, bit );
}

/*
================
Btl_GuardianAttack

The guardianFns handler of every Guardian rune but the "Death", "Castle", "Life" and "Love Rune"
(invented name, R7): the target's hitAmount is Btl_Vary on unit's stats[STAT_SORCERY] times id's
guardianDefs power, at most 9999
================
*/
s32 Btl_GuardianAttack( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 value;

    value = Btl_Vary( unit->stats[STAT_SORCERY] * Btl_GetGuardianDef( id )->power, 10, 0 );
    if ( value >= 10000 ) {
        value = 9999;
    }
    target->hitAmount = value;
    return value;
}

/*
================
Btl_GuardianDeathRune

The guardianFns handler of the "Death Rune" (invented name, R7): UST_DOWN by Btl_GuardianSetState
(the target's hitAmount its hp), unless its def->unk_88 has flag 0x8000; -1 otherwise
================
*/
s32 Btl_GuardianDeathRune( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target = &btlCtx->groups.group[group].unit[slot];

    target->hitAmount = -1;
    if ( !( target->def->flags & MONF_BOSS )
         && Btl_GuardianSetState( target, id, group, slot, UST_DOWN ) ) {
        target->hitAmount = target->hp;
    }
    return 1;
}

/*
================
Btl_GuardianCastleRune

The guardianFns handler of the "Castle Rune" (invented name, R7): raises the target's UST_SHIELD
value by id's guardianDefs power (to 999) and shows the change; then state bit 0x2E (the first
RUNE_COUNT ids) or 0x2F with a timer of -4, the other cleared
================
*/
s32 Btl_GuardianCastleRune( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    guardianDef_t       *entry = Btl_GetGuardianDef( id );
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 old;

    Btl_SetBit( target, target->stateBits, UST_SHIELD );
    old = target->stateValues[UST_SHIELD];
    target->stateValues[UST_SHIELD] += entry->power;
    if ( target->stateValues[UST_SHIELD] >= 1000 ) {
        target->stateValues[UST_SHIELD] = 999;
    }
    Btl_ShowMessage( 0x2C, group, slot, target->stateValues[UST_SHIELD] - old, 0, 0 );
    Btl_ClearBit( target, target->stateBits, 0x2E );
    target->stateTimers[0x2E] = 0;
    Btl_ClearBit( target, target->stateBits, 0x2F );
    target->stateTimers[0x2F] = 0;
    if ( id < RUNE_COUNT ) {
        Btl_SetBit( target, target->stateBits, 0x2E );
        target->stateTimers[0x2E] = -4;
    } else {
        Btl_SetBit( target, target->stateBits, 0x2F );
        target->stateTimers[0x2F] = -4;
    }
    return 1;
}

/*
================
Btl_GuardianLifeRune

The guardianFns handler of the "Life Rune" (invented name, R7): heals the target by id's
guardianDefs power times unit's stats[STAT_SORCERY] (nothing under UST_DOWN, which ids from
RUNE_COUNT on clear first) and sets its UST_LOCK_STATE with a timer of -3
================
*/
s32 Btl_GuardianLifeRune( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    guardianDef_t       *entry = Btl_GetGuardianDef( id );
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    s32                 heal;
    s32                 old;

    Btl_ClearStates( target, 8 );
    if ( id >= RUNE_COUNT ) {
        Btl_ClearBit( target, target->stateBits, UST_DOWN );
    }
    heal = entry->power * unit->stats[STAT_SORCERY];
    if ( Btl_TestBit( target->stateBits, UST_DOWN ) ) {
        heal = 0;
    }
    old = target->hp;
    target->hp = old + heal;
    if ( target->hp > target->maxHp ) {
        target->hp = target->maxHp;
    }
    target->hitAmount = target->hp - old;
    Btl_ShowNum( BTLNUM_HEAL, group, slot );
    target->hitAmount = 0;
    Btl_SaveHp( target );
    if ( target->chr != NULL ) {
        Btl_ResetPartyPose( ctx, target->slot );
    }
    Btl_SetBit( target, target->stateBits, UST_LOCK_STATE );
    target->stateTimers[UST_LOCK_STATE] = -3;
    return 1;
}

/*
================
Btl_GuardianLoveRune

The guardianFns handler of the "Love Rune" (invented name, R7): heals the target by id's
guardianDefs power times unit's stats[STAT_SORCERY]; ids from RUNE_COUNT on first hit every unit of
the groups in use by that amount (at most 9999; UST_DOWN for monsters whose def->traits has
MONT_UNDEAD) and heal by the sum of Btl_Vary over partySize instead. Nothing under UST_DOWN or
UST_DISEASE
================
*/
s32 Btl_GuardianLoveRune( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    guardianDef_t       *entry;
    btlCtx_t            *ctx = btlCtx;
    btlGroup_t          *grp;
    btlUnit_t           *target;    // RULE-EXCEPTION: R30, also each unit of the loop: retail
                                    // keeps both in $s0 (one pseudo; a second local gives other
                                    // registers in 173 of 177 words)
    s32                 i;
    s32                 j;
    s32                 value;
    s32                 sum;
    s32                 heal;
    s32                 old;

    entry = Btl_GetGuardianDef( id );
    if ( id >= RUNE_COUNT ) {
        for ( i = 0, sum = 0; i < ctx->groups.count; i++ ) {
            grp = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < grp->count; j++ ) {
                target = &grp->unit[grp->ids[j]];
                if ( target->def->traits & MONT_UNDEAD ) {
                    target->hitAmount = target->hp;
                    Btl_SetBit( target, target->stateBits, UST_DOWN );
                } else {
                    value = unit->stats[STAT_SORCERY] * entry->power;
                    if ( value >= 10000 ) {
                        value = 9999;
                    }
                    target->hitAmount = value;
                    sum += Btl_Vary( value, 10, 0 );
                }
            }
        }
    }
    if ( id < RUNE_COUNT ) {
        heal = entry->power * unit->stats[STAT_SORCERY];
    } else {
        heal = sum / partySize;
    }
    target = &ctx->groups.group[group].unit[slot];
    if ( Btl_TestBit( target->stateBits, UST_DOWN ) ) {
        heal = 0;
    }
    if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
        heal = 0;
    }
    old = target->hp;
    target->hp = old + heal;
    if ( target->hp > target->maxHp ) {
        target->hp = target->maxHp;
    }
    target->hitAmount = target->hp - old;
    Btl_ShowNum( BTLNUM_HEAL, group, slot );
    target->hitAmount = 0;
    Btl_SaveHp( target );
    if ( target->chr != NULL ) {
        Btl_ResetPartyPose( ctx, target->slot );
    }
    return 1;
}

/*
================
Btl_SummonGuardian

Summons the acting unit's Guardian (invented name, R7): runs the guardianFns handler of its
command id (mod RUNE_COUNT, the rune index) with the id: on every party member in the fight (with
hp left, or any for id 0x25) when id's guardianDefs entry has onParty set, else on every unit of
the groups in use; then updates every unit (Btl_RefreshUnits). Returns the last handler's result
================
*/
s32 Btl_SummonGuardian( btlCtx_t *ctx )
{
    btlUnit_t           *unit = &ctx->groups.group[ctx->group].unit[ctx->slot];
    btlGroup_t          *grp;
    btlUnit_t           *target;
    s32                 id = (u8)( unit->cmd->action % RUNE_COUNT );   // as btl_party's
                                                                       // Btl_PartySummon
    s32                 group;
    s32                 i;
    s32                 j;
    s32                 result;     // BUG: unset when no handler runs (retail returns its stack
                                    // slot as is); the callers ignore it

    if ( Btl_GetGuardianDef( unit->cmd->action )->onParty ) {
        for ( i = 0; i < partySize; i++ ) {
            target = &ctx->groups.group[GROUP_PARTY].unit[partyList.ids[i]];
            if ( target->hp != 0 || unit->cmd->action == 0x25 ) {
                result = guardianFns[id]( unit, unit->cmd->action, GROUP_PARTY, partyList.ids[i] );
            }
        }
    } else {
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = ctx->groups.ids[i];
            grp = &ctx->groups.group[group];
            for ( j = 0; j < grp->count; j++ ) {
                result = guardianFns[id]( unit, unit->cmd->action, group, grp->ids[j] );
            }
        }
    }
    Btl_RefreshUnits( 1 );
    return result;
}
