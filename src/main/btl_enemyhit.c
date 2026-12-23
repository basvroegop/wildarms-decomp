// btl_enemyhit.c -- the hits of the enemies' skills (enemySkillFns)
// Starts at file offset 0x8E298 of WILDARMS.EXE; split from btl_uppereffect.c (formerly 8CCB8.c)
// in lane 139. The cut is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

s16 partySize;                      /* a .sbss common: this unit reaches it through $gp */

/* ===== Enemy skills (enemySkillDefs; enemySkillFns by enemySkillNames) ===== */

/*
================
Btl_GetEnemySkillDef

The enemySkillDefs record of id
================
*/
enemySkillDef_t *Btl_GetEnemySkillDef( s32 id )
{
    return &enemySkillDefs[id];
}

/*
================
func_8009EED4

Flag 0x1 of id's enemySkillDefs record
================
*/
s32 func_8009EED4( s32 id )
{
    return Btl_GetEnemySkillDef( id )->kind & 0x1;
}

/*
================
Btl_IsEnemySkillSpell

Flag 0x2 of id's enemySkillDefs record (invented name, R7): the skill is a spell, which btl_ai
gives command kind 0xFE and has the unit pay for (Btl_CanPaySpell); 0xFD otherwise. The ids
of the spells come first in enemySkillNames ("Shield", "Revive", "Heal", ..)
================
*/
s32 Btl_IsEnemySkillSpell( s32 id )
{
    return Btl_GetEnemySkillDef( id )->kind & 0x2;
}

/*
================
Btl_GetEnemySkillTarget

The 5-bit target field of id's enemySkillDefs record (invented name, R7; btl_ai's
Btl_TargetMonsterCmd reads it as Game_GetSpellTarget for the spells)
================
*/
s32 Btl_GetEnemySkillTarget( s32 id )
{
    return Btl_GetEnemySkillDef( id )->targets;
}

/*
================
Btl_SkillSetState

Sets state bit of the unit of group and slot at id's enemySkillDefs chance unless it
resists (invented name, R7): never UST_DOWN on one with UST_SOUL_GUARD or ABIL_NO_FATAL; with
a timer and side effects for UST_NULLIFY, UST_CONFUSION and UST_SLEEP. Returns whether the bit
is set
================
*/
s32 Btl_SkillSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit )
{
    enemySkillDef_t     *entry = &enemySkillDefs[id];
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];

    if ( bit == UST_DOWN
         && ( Btl_TestBit( target->stateBits, UST_SOUL_GUARD )
              || Btl_TestBit( target->abilities, ABIL_NO_FATAL ) ) ) {
        return 0;
    }
    if ( Btl_Chance( 100, entry->chance ) && !Btl_ResistsState( target, bit ) ) {
        Btl_SetBit( target, target->stateBits, bit );
        switch ( bit ) {
        case UST_NULLIFY:
            target->stateTimers[UST_NULLIFY] = -6;
            Btl_ClearCmds( 0, group, slot );
            Btl_CancelForce( 0, group, slot );
            Btl_ClearBit( target, target->stateBits, UST_PROTECTOR );
            break;
        case UST_CONFUSION:
            target->stateTimers[UST_CONFUSION] = -4;
            if ( Btl_TestBit( target->stateBits, UST_NULLIFY )
                 || Btl_TestBit( target->stateBits, UST_SLEEP ) ) {
                Btl_ClearCmds( 0, group, slot );
                target->defends = 0;
            } else {
                Btl_SetRandomAttack( ctx, target->cmds );
                target->defends = 0;
            }
            Btl_CancelForce( 0, group, slot );
            break;
        case UST_SLEEP:
            target->stateTimers[UST_SLEEP] = -3;
            Btl_ClearCmds( 0, group, slot );
            Btl_CancelForce( 0, group, slot );
            Btl_ClearBit( target, target->stateBits, UST_PROTECTOR );
            Btl_PlayAnim( ctx, target->objId, -1, 1 );
            break;
        }
    }
    return Btl_TestBit( target->stateBits, bit );
}

/*
================
Btl_SkillHit

The physical enemy skill ("Brutal Attack!", "Powerful Blow!", .. 39 entries of enemySkillFns;
invented name, R7): the target's hitAmount is id's enemySkillDefs power, a percentage, of
Btl_Vary on twice unit's stats[STAT_ATTACK] less the target's stats[STAT_DEFENCE]
================
*/
s32 Btl_SkillHit( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 value;

    value = Btl_Vary( unit->stats[STAT_ATTACK] * 2 - target->stats[STAT_DEFENCE], 10, 0 );
    return target->hitAmount = value * Btl_GetEnemySkillDef( id )->power / 100;
}

/*
================
Btl_SkillHitNoDefence

The enemySkillFns handler of "Zero Armor Attack!" (invented name, R7): Btl_SkillHit without the
target's stats[STAT_DEFENCE]
================
*/
s32 Btl_SkillHitNoDefence( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 value;

    value = Btl_Vary( unit->stats[STAT_ATTACK] * 2, 10, 0 );
    return target->hitAmount = value * Btl_GetEnemySkillDef( id )->power / 100;
}

/*
================
Btl_SkillMaxHpHit

The enemySkillFns handler of "Oxygen Destroyer!" and "Rotten Breath!" (invented name, R7): the
target's hitAmount is Btl_Vary on id's enemySkillDefs percentage of the target's maxHp
================
*/
s32 Btl_SkillMaxHpHit( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target = &btlCtx->groups.group[group].unit[slot];

    return target->hitAmount = Btl_Vary( target->maxHp * Btl_GetEnemySkillDef( id )->power / 100,
                                         10, 0 );
}

/*
================
Btl_SkillMagicHit

The magic enemy skill ("Fire Breath!", "Blizzard Breath!", .. 62 entries of enemySkillFns;
invented name, R7): the target's hitAmount is Btl_Vary on unit's stats[STAT_SORCERY] times id's
enemySkillDefs value, less the target's stats[STAT_RESISTANCE]
================
*/
s32 Btl_SkillMagicHit( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target = &btlCtx->groups.group[group].unit[slot];

    return target->hitAmount = Btl_Vary( unit->stats[STAT_SORCERY]
                                         * Btl_GetEnemySkillDef( id )->power
                                            - target->stats[STAT_RESISTANCE], 10, 0 );
}

/*
================
Btl_SkillDisease

The enemySkillFns handler of "Disease!" and "Disease Breath!" (invented name, R7)
================
*/
s32 Btl_SkillDisease( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, UST_DISEASE );
}

/*
================
Btl_SkillGravityGas

The enemySkillFns handler of "Gravity Gas!" (invented name, R7): with UST_QUICK set, lowers the
target's value of it by id's enemySkillDefs amount (to -100 at most) and shows the change
================
*/
s32 Btl_SkillGravityGas( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;
    // RULE-EXCEPTION: R30, the test's result and then the old value: with a local of its own
    // for the result, slot and group trade $s1/$s2 against retail
    s32                 n;

    n = Btl_SkillSetState( unit, id, group, slot, UST_QUICK );
    if ( n ) {
        target = &ctx->groups.group[group].unit[slot];
        n = target->stateValues[UST_QUICK];
        target->stateValues[UST_QUICK] -= Btl_GetEnemySkillDef( id )->power;
        if ( target->stateValues[UST_QUICK] < -100 ) {
            target->stateValues[UST_QUICK] = -100;
        }
        Btl_ShowMessage( 0x32, group, slot, n - target->stateValues[UST_QUICK], 0, 0 );
    }
    return 1;
}

/*
================
Btl_SkillParalysis

The enemySkillFns handler of "Paralysis!", "Stun Cloud!", "Evil Eye!" and "Paralysis Thorn!"
(invented name, R7)
================
*/
s32 Btl_SkillParalysis( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, UST_NULLIFY );
}

/*
================
Btl_SkillConfusion

The enemySkillFns handler of "Confusion!", "Mycelium!" and "Charm!" (invented name, R7)
================
*/
s32 Btl_SkillConfusion( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, UST_CONFUSION );
}

/*
================
Btl_SkillPoison

The enemySkillFns handler of "Poison!" and "Poison Breath!" (invented name, R7)
================
*/
s32 Btl_SkillPoison( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, UST_POISON );
}

/*
================
Btl_SkillSilence

The enemySkillFns handler of "Silence!" (invented name, R7)
================
*/
s32 Btl_SkillSilence( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, UST_SILENCE );
}

/*
================
Btl_SkillFlash

The enemySkillFns handler of "Flash!" (invented name, R7): UST_FLASH, with message 0x45
================
*/
s32 Btl_SkillFlash( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    if ( Btl_SkillSetState( unit, id, group, slot, UST_FLASH ) ) {
        Btl_ShowMessage( 0x45, group, slot, 0, 0, 0 );
    }
    return 1;
}

/*
================
Btl_SkillSetBadOmen

UST_BAD_OMEN by Btl_SkillSetState (invented name, R7); no entry of enemySkillFns names it
================
*/
s32 Btl_SkillSetBadOmen( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, UST_BAD_OMEN );
}

/*
================
Btl_SkillNone

The enemySkillFns handler of the "Unregistered." skills and "Come and get me!" (invented name,
R7): does nothing
================
*/
s32 Btl_SkillNone( void )
{
    return 1;
}

/*
================
Btl_SkillPowerSurge

The enemySkillFns handler of "<name>'s magic power surges!" (invented name, R7): does nothing
================
*/
s32 Btl_SkillPowerSurge( void )
{
    return 1;
}

/*
================
Btl_SkillBodyPowerSteal

The enemySkillFns handler of "Body Power Steal!" (invented name, R7): unit takes id's
enemySkillDefs percentage of the target's maxHp into its hp, up to its maxHp, and shows the gain
================
*/
s32 Btl_SkillBodyPowerSteal( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    enemySkillDef_t     *entry = &enemySkillDefs[id];
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 old = unit->hp;
    s32                 gain = unit->maxHp - old;
    s32                 take = target->maxHp * entry->power / 100;

    if ( take < gain ) {
        gain = take;
    }
    unit->hp = old + gain;
    if ( unit->hp > unit->maxHp ) {
        unit->hp = unit->maxHp;
    }
    unit->hitAmount = target->hitAmount = unit->hp - old;
    Btl_ShowNum( BTLNUM_HEAL, unit->group, unit->slot );
    unit->hitAmount = 0;
    Btl_SaveHp( unit );
    return 1;
}

/*
================
Btl_SkillPickpocket

The enemySkillFns handler of "Pickpocket!" (invented name, R7): collects the inventory slots whose
item is one of the 16 of pickpocketItems and has a count left after the items the party's later
commands (from ctx->orderPos on) will use up; unless unit already holds one (dropChance), takes one
at random into dropItem (dropChance 100: it drops it again) and message 0x41, else message 0x3F;
then Btl_SkillHit
================
*/
s32 Btl_SkillPickpocket( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    itemDef_t           *rec;
    btlUnit_t           *member;
    s32                 n = 0;
    s32                 i;
    s32                 j;
    s32                 k;
    s32                 g;
    s32                 s;
    s32                 count;
    s32                 entry;
    s32                 msg;

    for ( i = 0; i < 0x100; i++ ) {
        count = gameState.itemCounts[i];
        entry = gameState.items[i];
        if ( count == 0 ) {
            continue;
        }
        for ( k = ctx->orderPos + 1; k < ctx->orderLen; k++ ) {
            g = ctx->order[k] >> 8;
            s = ctx->order[k] & 0xFF;
            if ( g != GROUP_PARTY ) {
                continue;
            }
            rec = Game_GetItemDef( entry );
            member = &ctx->groups.group[g].unit[s];
            if ( ( member->cmds[0].kind & 0xF ) == 4 && member->cmds[0].action == entry ) {
                count -= rec->use.half & ITEMF_USED_UP;
            }
            if ( s == 1 && ( member->cmds[1].kind & 0xF ) == 4
                 && member->cmds[1].action == entry ) {
                count -= rec->use.half & ITEMF_USED_UP;
            }
        }
        if ( count == 0 ) {
            continue;
        }
        for ( j = 0; j < 16; j++ ) {
            if ( gameState.items[i] == pickpocketItems[j] ) {
                menuListIds[n++] = i;
            }
        }
    }
    if ( n != 0 && unit->dropChance == 0 ) {
        i = rand() % n;
        unit->dropItem = gameState.items[menuListIds[i]];
        unit->dropChance = 100;
        gameState.itemCounts[menuListIds[i]]--;
        msg = 0x41;
    } else {
        msg = 0x3F;
    }
    // BUG: with nothing stolen i is still 256, past the slots: the message
    // names whatever entry menuListIds[256] holds (message 0x3F presumably does not show it)
    // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (btl_unit.h)
    Btl_ShowMessage( msg, 0, gameState.items[menuListIds[i]], 0, 0, 0 );
    return Btl_SkillHit( unit, id, group, slot );
}

/*
================
Btl_SkillGuard

The enemySkillFns handler of "Guard!" (invented name, R7): sets state bit 0x22 of unit, with a
zero timer
================
*/
s32 Btl_SkillGuard( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, 0x22 );
    unit->stateTimers[0x22] = 0;
    return 1;
}

/*
================
Btl_SkillGellaEater

The enemySkillFns handler of "Gella Eater!" (invented name, R7): takes half the damage of
Btl_SkillHit from the money (gameState.gella), as much as there is, to unit's stolenGella (the
battle gives it back, btl_monster); the target's hitAmount is halved
================
*/
s32 Btl_SkillGellaEater( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 take;

    take = Btl_SkillHit( unit, id, group, slot ) / 2;
    if ( take < 0 ) {
        take = 0;
    }
    if ( gameState.gella - take < 0 ) {
        take = gameState.gella;
    }
    gameState.gella -= take;
    target->hitAmount /= 2;
    Btl_ShowMessage( take != 0 ? 0x40 : 0x3F, group, slot, take, 0, 0 );
    unit->stolenGella += take;
    return 1;
}

/*
================
Btl_SkillBearHug

The enemySkillFns handler of "Bear Hug!" (invented name, R7): UST_NULLIFY, then
Btl_SkillHitNoDefence
================
*/
s32 Btl_SkillBearHug( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, UST_NULLIFY );
    return Btl_SkillHitNoDefence( unit, id, group, slot );
}

/*
================
Btl_SkillDangerousObject

The enemySkillFns handler of "Dangerous Object 666!" (invented name, R7): the target's hitAmount
is its hp less its last digit (at least 1), or less 1 below 10

R36: falls off the end, like retail
================
*/
s32 Btl_SkillDangerousObject( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 value = target->hp;
    s32                 rem;
    s32                 cut;
    s32                 result;

    if ( value >= 10 ) {
        rem = value % 10;
        cut = 1;
        if ( rem != 0 ) {
            cut = rem;
        }
        result = value - cut;
    } else {
        result = value - 1;
    }
    target->hitAmount = result;
}

/*
================
Btl_SkillMindDamage

The enemySkillFns handler of "Mind Damage!" (invented name, R7): lowers the target's mp by id's
enemySkillDefs percentage of unit's stats[STAT_ATTACK] (to 0 at most) and shows the change
================
*/
s32 Btl_SkillMindDamage( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 old = target->mp;

    target->mp = old - unit->stats[STAT_ATTACK] * enemySkillDefs[id].power / 100;
    if ( target->mp < 0 ) {
        target->mp = 0;
    }
    target->hitAmount = target->mp - old;
    Btl_ShowNum( BTLNUM_DAMAGE, group, slot );
    target->hitAmount = 0;
    Btl_SaveMp( target );
    return 1;
}

/*
================
Btl_SkillInfraSonic

The enemySkillFns handler of "Infra Sonic!", "Maelstrom!" and "Direct Voice!" (invented name,
R7): UST_CONFUSION, then Btl_SkillMagicHit
================
*/
s32 Btl_SkillInfraSonic( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, UST_CONFUSION );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillGasCloud

The enemySkillFns handler of "Gas Cloud!" (invented name, R7): Btl_SkillSetState with each state
of gasCloudStates, at one chance in eight

R36: falls off the end, like retail
================
*/
s32 Btl_SkillGasCloud( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    s32 i;

    for ( i = 0; i < 7; i++ ) {
        if ( !( rand() & 7 ) ) {
            Btl_SkillSetState( unit, id, group, slot, gasCloudStates[i] );
        }
    }
}

/*
================
Btl_SkillEmStunner

The enemySkillFns handler of "EM Stunner!", "Blaster Howling!", "Hermes Toris Megistos!" and
"Capture Web!" (invented name, R7): UST_NULLIFY, then Btl_SkillMagicHit
================
*/
s32 Btl_SkillEmStunner( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, UST_NULLIFY );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillInvade

The enemySkillFns handler of "Invade!" (invented name, R7): UST_DOWN; the target's hitAmount is its
hp, or -1
================
*/
s32 Btl_SkillInvade( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target = &btlCtx->groups.group[group].unit[slot];

    if ( Btl_SkillSetState( unit, id, group, slot, UST_DOWN ) ) {
        target->hitAmount = target->hp;
    } else {
        target->hitAmount = -1;
    }
    return 1;
}

/*
================
Btl_SkillFlashBomb

The enemySkillFns handler of "Flash Bomb!" (invented name, R7): UST_FLASH (message 0x45), then
Btl_SkillMagicHit
================
*/
s32 Btl_SkillFlashBomb( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    if ( Btl_SkillSetState( unit, id, group, slot, UST_FLASH ) ) {
        Btl_ShowMessage( 0x45, group, slot, 0, 0, 0 );
    }
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillBladeBreath

The enemySkillFns handler of "High Frequency Blade Breath!" and "Storm Blade!" (invented name,
R7): UST_DOWN (the target's hitAmount its hp), else Btl_SkillMagicHit
================
*/
s32 Btl_SkillBladeBreath( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;

    if ( Btl_SkillSetState( unit, id, group, slot, UST_DOWN ) ) {
        target = &ctx->groups.group[group].unit[slot];
        target->hitAmount = target->hp;
    } else {
        Btl_SkillMagicHit( unit, id, group, slot );
    }
    return 1;
}

/*
================
Btl_SkillFlyingSaucer

The enemySkillFns handler of "Flying Saucer!" (invented name, R7): UST_DOWN (the target's
hitAmount its hp), else Btl_SkillHit
================
*/
s32 Btl_SkillFlyingSaucer( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;

    if ( Btl_SkillSetState( unit, id, group, slot, UST_DOWN ) ) {
        target = &ctx->groups.group[group].unit[slot];
        target->hitAmount = target->hp;
    } else {
        Btl_SkillHit( unit, id, group, slot );
    }
    return 1;
}

/*
================
Btl_SkillForgetfulPollen

The enemySkillFns handler of "Forgetful Pollen!" (invented name, R7): UST_AMNESIA, then
Btl_SkillHit
================
*/
s32 Btl_SkillForgetfulPollen( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, UST_AMNESIA );
    return Btl_SkillHit( unit, id, group, slot );
}

/*
================
Btl_SkillUncertainTheory

The enemySkillFns handler of "Uncertain Theory!" and "Human experimentation!" (invented name,
R7): every ailment of UST_POISON .. UST_FLASH but UST_AMNESIA, then Btl_SkillMagicHit
================
*/
s32 Btl_SkillUncertainTheory( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, UST_NULLIFY );
    Btl_SkillSetState( unit, id, group, slot, UST_CONFUSION );
    Btl_SkillSetState( unit, id, group, slot, UST_SILENCE );
    Btl_SkillSetState( unit, id, group, slot, UST_DISEASE );
    Btl_SkillSetState( unit, id, group, slot, UST_FLASH );
    Btl_SkillSetState( unit, id, group, slot, UST_POISON );
    Btl_SkillSetState( unit, id, group, slot, UST_BAD_OMEN );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillDontForgetMe

The enemySkillFns handler of "Don't forget me!" and "I will never forget you!" (invented name, R7)

BUG: target is never set: retail stores through whatever the caller left in $s0 (the
function never computes the unit of group and slot, as Btl_SkillMaxHpHit does)

R36: falls off the end, like retail
================
*/
s32 Btl_SkillDontForgetMe( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target;          // BUG: R36, used uninitialised

#ifdef PORT
    // PORT: no wild pointer. Retail writes into the monster's own animation frames ($s0 of
    // Btl_RunEnemySkill) and hits nobody; no monster has these skills
    return 0;
#endif
    target->hitAmount = Btl_Vary( unit->hp * 3, 10, 0 );
}

/*
================
Btl_SkillGuiltyBlade

The enemySkillFns handler of "Guilty Blade!" (invented name, R7): Btl_SkillHit
================
*/
s32 Btl_SkillGuiltyBlade( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillHit( unit, id, group, slot );
}

/*
================
Btl_SkillKajinEisatsu

The enemySkillFns handler of "Higi Kajin-Eisatsu!" and "Cold Sleep!" (invented name, R7):
UST_SLEEP, then Btl_SkillMagicHit
================
*/
s32 Btl_SkillKajinEisatsu( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, UST_SLEEP );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillYashaIchimonji

The enemySkillFns handler of "Kinjite Yasha-Ichimonji!" (invented name, R7): UST_NULLIFY,
UST_POISON, UST_DISEASE and UST_CONFUSION, then Btl_SkillHit
================
*/
s32 Btl_SkillYashaIchimonji( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, UST_NULLIFY );
    Btl_SkillSetState( unit, id, group, slot, UST_POISON );
    Btl_SkillSetState( unit, id, group, slot, UST_DISEASE );
    Btl_SkillSetState( unit, id, group, slot, UST_CONFUSION );
    return Btl_SkillHit( unit, id, group, slot );
}

/*
================
Btl_SkillFatalBlow

The enemySkillFns handler of "Fatal Blow!", "Zero count execution!" and "Death Wing!" (invented
name, R7): UST_DOWN (the target's hitAmount its hp), else Btl_SkillHit
================
*/
s32 Btl_SkillFatalBlow( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;

    if ( Btl_SkillSetState( unit, id, group, slot, UST_DOWN ) ) {
        target = &ctx->groups.group[group].unit[slot];
        target->hitAmount = target->hp;
    } else {
        Btl_SkillHit( unit, id, group, slot );
    }
    return 1;
}

/*
================
Btl_SkillPhatimasMiracle

The enemySkillFns handler of "Phatima's Miracle!" (invented name, R7): clears the boosts of the
unit of group and slot (Btl_ClearBoosts), message 0x35 for it, then Btl_SkillMagicHit
================
*/
s32 Btl_SkillPhatimasMiracle( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_ClearBoosts( &btlCtx->groups.group[group].unit[slot] );
    Btl_ShowMessage( 0x35, group, slot, 0, 0, 0 );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillFreezingZone

The enemySkillFns handler of "Freezing Zone!" (invented name, R7): sets the battle's state bit 1
with a timer of -10 and flag 0x20 (message 0x36), then Btl_SkillMagicHit
================
*/
s32 Btl_SkillFreezingZone( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx = btlCtx;

    Btl_SetBit( NULL, ctx->states.bits, 1 );
    ctx->states.timers[1] = -10;
    ctx->states.values[1] |= 0x20;
    Btl_ShowMessage( 0x36, group, slot, 5, 0, 0 );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillShriek

The enemySkillFns handler of "Shriek!" and "Als Magna!" (invented name, R7): Btl_SkillSetState
with each state of shriekStates, at one chance in eight; the target's hitAmount is 1..9

R36: falls off the end, like retail
================
*/
s32 Btl_SkillShriek( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;
    s32                 i;

    for ( i = 0; i < 4; i++ ) {
        if ( !( rand() & 7 ) ) {
            Btl_SkillSetState( unit, id, group, slot, shriekStates[i] );
        }
    }
    target = &ctx->groups.group[group].unit[slot];
    target->hitAmount = rand() % 9 + 1;
}

/*
================
Btl_SkillUnbalanceZone

The enemySkillFns handler of "Unbalance Zone!" (invented name, R7): sets unit's UST_HYPER once
(timer -5, value raised by id's enemySkillDefs chance to 100), then the boosts of Btl_SkillBustis
================
*/
s32 Btl_SkillUnbalanceZone( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    enemySkillDef_t *entry = &enemySkillDefs[id];

    if ( !Btl_TestBit( unit->stateBits, UST_HYPER ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_HYPER );
        unit->stateTimers[UST_HYPER] = -5;
        unit->stateValues[UST_HYPER] += entry->chance;
        if ( unit->stateValues[UST_HYPER] > 100 ) {
            unit->stateValues[UST_HYPER] = 100;
        }
    }
    Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
    unit->stateValues[UST_SHIELD] += entry->chance;
    if ( unit->stateValues[UST_SHIELD] > 10000 ) {
        unit->stateValues[UST_SHIELD] = 10000;
    }
    Btl_SetBit( unit, unit->stateBits, UST_PROTECT );
    unit->stateValues[UST_PROTECT] += entry->chance;
    if ( unit->stateValues[UST_PROTECT] > 10000 ) {
        unit->stateValues[UST_PROTECT] = 10000;
    }
    Btl_SetBit( unit, unit->stateBits, UST_AIR_SCREEN );
    unit->stateValues[UST_AIR_SCREEN] += entry->chance;
    if ( unit->stateValues[UST_AIR_SCREEN] > 100 ) {
        unit->stateValues[UST_AIR_SCREEN] = 100;
    }
    Btl_ShowMessage( 0x3B, group, slot, entry->chance, 0, 0 );
    return 1;
}

/*
================
Btl_SkillBustis

The enemySkillFns handler of "Bustis!" (invented name, R7): sets unit's UST_SHIELD, UST_PROTECT and
UST_AIR_SCREEN and raises their values by id's enemySkillDefs chance (to 10000, 10000 and 100),
message 0x3C
================
*/
s32 Btl_SkillBustis( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    enemySkillDef_t *entry = &enemySkillDefs[id];

    Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
    unit->stateValues[UST_SHIELD] += entry->chance;
    if ( unit->stateValues[UST_SHIELD] > 10000 ) {
        unit->stateValues[UST_SHIELD] = 10000;
    }
    Btl_SetBit( unit, unit->stateBits, UST_PROTECT );
    unit->stateValues[UST_PROTECT] += entry->chance;
    if ( unit->stateValues[UST_PROTECT] > 10000 ) {
        unit->stateValues[UST_PROTECT] = 10000;
    }
    Btl_SetBit( unit, unit->stateBits, UST_AIR_SCREEN );
    unit->stateValues[UST_AIR_SCREEN] += entry->chance;
    if ( unit->stateValues[UST_AIR_SCREEN] > 100 ) {
        unit->stateValues[UST_AIR_SCREEN] = 100;
    }
    Btl_ShowMessage( 0x3C, group, slot, entry->chance, 0, 0 );
    return 1;
}

/*
================
Btl_UseEnemySkill

Uses the acting unit's enemy skill (invented name, R7; the counterpart of game_spell's
Btl_CastSpell): runs the enemySkillFns handler of its command's id on its targets: the unit of
the command's group and slot, every party member in the fight with hp left (slot -1 of
GROUP_PARTY), every unit of the groups in use (group -1) or of the group (slot -1); then updates
every unit (Btl_RefreshUnits). Returns the last handler's result
================
*/
s32 Btl_UseEnemySkill( btlCtx_t *ctx )
{
    btlUnit_t           *unit;
    s32                 id;
    s32                 group;
    s32                 slot;
    btlGroup_t          *grp;
    s32                 g;
    s32                 k;
    s32                 j;
    s32                 result;
    s32                 member;
    btlGroup_t          *party;

    unit = &ctx->groups.group[ctx->group].unit[ctx->slot];
    id = unit->cmd->action;
    group = unit->cmd->targetGroup;
    slot = unit->cmd->targetSlot;
    if ( group == GROUP_PARTY ) {
        if ( slot == -1 ) {
            for ( g = 0; g < partySize; g++ ) {
                member = partyList.ids[g];
                party = &ctx->groups.group[group];
                if ( ( party->unit + member )->hp != 0 ) {
                    result = enemySkillFns[id]( unit, id, GROUP_PARTY, member );
                }
            }
        } else {
            result = enemySkillFns[id]( unit, id, GROUP_PARTY, slot );
        }
    } else if ( group == -1 ) {
        for ( g = 0; g < ctx->groups.count; g++ ) {
            k = ctx->groups.ids[g];
            grp = &ctx->groups.group[k];
            for ( j = 0; j < grp->count; j++ ) {
                result = enemySkillFns[id]( unit, id, k, grp->ids[j] );
            }
        }
    } else if ( slot == -1 ) {
        grp = &ctx->groups.group[group];
        for ( j = 0; j < grp->count; j++ ) {
            result = enemySkillFns[id]( unit, id, group, grp->ids[j] );
        }
    } else {
        result = enemySkillFns[id]( unit, id, group, slot );
    }
    Btl_RefreshUnits( 1 );
    return result;
}
