// btl_fastdrawhit.c -- the hits of Jack's Fast Draws (fastDrawFns): the accessors of fastDrawDefs,
// chance and damage, the handlers
// Starts at file offset 0x8D3B8 of WILDARMS.EXE; split from btl_uppereffect.c (formerly 8CCB8.c)
// in lane 139. The cut is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

s16 trumpCardLevel = 1;
s16 slashRaveHits = 0;

s16 partySize;                      /* a .sbss common: this unit reaches it through $gp */

/* ===== Fast Draws: Jack's techniques (fastDrawDefs; fastDrawFns by fastDrawNames) ===== */

/*
================
Btl_GetFastDrawDef

The fastDrawDefs record of id's kind (its low four bits)
================
*/
fastDrawDef_t *Btl_GetFastDrawDef( s32 id )
{
    return &fastDrawDefs[id & 0xF];
}

/*
================
Game_IsFastDrawUsable

Flag 0x1 (RUNF_BATTLE set) or 0x2 of id's fastDrawDefs record (invented name, R7: the
Fast Draw counterpart of game_spell's Game_IsSpellUsable; btl_unit picks one of the three)
================
*/
s32 Game_IsFastDrawUsable( s32 id )
{
    u16 flags = Btl_GetFastDrawDef( id )->usable;

    return ( runFlags & RUNF_BATTLE ) ? ( flags & USABLE_IN_BATTLE )
                                       : ( flags & USABLE_ON_FIELD );
}

/*
================
Game_GetFastDrawTarget

The 5-bit target field of id's fastDrawDefs record (invented name, R7: the Fast Draw counterpart
of Game_GetSpellTarget)
================
*/
s32 Game_GetFastDrawTarget( s32 id )
{
    return Btl_GetFastDrawDef( id )->targets;
}

/*
================
Btl_GetFastDrawClass

The chance class (chanceClass, 0..4) of id's fastDrawDefs record (btl_turn's Btl_RollFastDraw;
invented name, R7)
================
*/
s32 Btl_GetFastDrawClass( s32 id )
{
    return Btl_GetFastDrawDef( id )->chanceClass;
}

/*
================
Btl_GetFastDrawHitChance

The hitChance of id's fastDrawDefs record; only btl_monster's Btl_MonsterReact calls it, for nothing
================
*/
s32 Btl_GetFastDrawHitChance( s32 id )
{
    return Btl_GetFastDrawDef( id )->hitChance;
}

/*
================
Btl_CanPayFastDraw

1 when character 1 can pay for slot i of its list (gameState.fastDraws): the entry's cost
against the character's mp
================
*/
s32 Btl_CanPayFastDraw( s32 i )
{
    return gameState.chars[CHAR_JACK].mp - gameState.fastDraws[i].cost >= 0;
}

/*
================
Btl_PayFastDraw

Character 1 pays for slot i of its list; 1 when it can still pay for it again
================
*/
s32 Btl_PayFastDraw( btlUnit_t *unit, s32 i )
{
    gameState.chars[CHAR_JACK].mp -= gameState.fastDraws[i].cost;
    Btl_LoadMp( unit );
    return gameState.chars[CHAR_JACK].mp - gameState.fastDraws[i].cost >= 0;
}

/*
================
func_8009E154

Empty
================
*/
void func_8009E154( void )
{
}

/*
================
func_8009E15C

Empty
================
*/
void func_8009E15C( void )
{
}

/*
================
Btl_FastDrawChance

Btl_Chance for a Fast Draw (invented name, R7): chance raised by fastDrawLuckBonus of Jack's luck
(party unit 1's stats[STAT_LUCK])
================
*/
s32 Btl_FastDrawChance( btlCtx_t *ctx, s32 range, s32 chance )
{
    return Btl_Chance( range, chance + fastDrawLuckBonus[ctx->party->unit[1].stats[STAT_LUCK]] );
}

/*
================
Btl_FastDrawDamage

A Fast Draw's damage (invented name, R7): percent of twice Jack's (party unit 1's)
stats[STAT_ATTACK] less the target's stats[STAT_DEFENCE], 0 when that is negative
================
*/
s32 Btl_FastDrawDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent )
{
    s32 value = ctx->party->unit[1].stats[STAT_ATTACK] * 2 - target->stats[STAT_DEFENCE];

    if ( value < 0 ) {
        return 0;
    }
    return value * percent / 100;
}

/*
================
Btl_FastDrawFullDamage

A Fast Draw's damage past the defence (invented name, R7): percent of twice Jack's (party unit
1's) stats[STAT_ATTACK]
================
*/
s32 Btl_FastDrawFullDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent )
{
    return ctx->party->unit[1].stats[STAT_ATTACK] * ( percent << 1 ) / 100;
}

/*
================
Btl_FastDrawHitPsychoCrack

The fastDrawFns handler of "Psycho Crack" (invented name, R7): at the record's chance (unless
the target resists) sets the target's UST_CONFUSION with the record's timer; the
target's hitAmount is Btl_FastDrawDamage on the record's power
================
*/
s32 Btl_FastDrawHitPsychoCrack( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    fastDrawDef_t       *entry = &fastDrawDefs[id];
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];

    if ( Btl_Chance( 100, entry->chance ) && !Btl_ResistsState( target, UST_CONFUSION ) ) {
        Btl_SetBit( target, target->stateBits, UST_CONFUSION );
        target->stateTimers[UST_CONFUSION] = entry->timer;
    }
    target->hitAmount = Btl_FastDrawDamage( ctx, target, entry->power );
    return 1;
}

/*
================
Btl_SetTrumpCardLevel

trumpCardLevel (invented name, R7): Jack's (party unit 1's) hp as a share of its maxHp, 0
below a tenth, then 1..4 at 40, 70 and 99 percent. Run by btl_fastdrawcmd's Btl_FastDrawTrickster
for flag 0x20 ("Trump Card" only). arg1 is never read (its only caller passes 0)
================
*/
void Btl_SetTrumpCardLevel( btlCtx_t *ctx, s32 arg1 )
{
    btlUnit_t *unit = &ctx->party->unit[1];

    if ( unit->hp * 100 < unit->maxHp * 10 ) {
        trumpCardLevel = 0;
    } else if ( unit->hp * 100 < unit->maxHp * 40 ) {
        trumpCardLevel = 1;
    } else if ( unit->hp * 100 < unit->maxHp * 70 ) {
        trumpCardLevel = 2;
    } else if ( unit->hp * 100 < unit->maxHp * 99 ) {
        trumpCardLevel = 3;
    } else {
        trumpCardLevel = 4;
    }
}

/*
================
Btl_FastDrawHitSonicBuster

The fastDrawFns handler of "Sonic Buster", "Meteor Dive", "Blast Charge", "Guilty Blade", "Magnum
Fang", "Phazer Zapp", "Cosmic Nova" and "Trump Card" (invented name, R7): at the record's chance the
target's hitAmount is Btl_FastDrawDamage on the record's power; for FASTDRAW_BLAST_CHARGE its timer
(its second power) unless the target is the one mainTargetGroup/mainTargetSlot kept, for
FASTDRAW_TRUMP_CARD the trumpCardPowers entry of trumpCardLevel; -1 otherwise
================
*/
s32 Btl_FastDrawHitSonicBuster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    fastDrawDef_t       *entry = &fastDrawDefs[id];
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    s32                 amount;

    if ( Btl_Chance( 100, entry->chance ) ) {
        switch ( id ) {
        case FASTDRAW_TRUMP_CARD:
            amount = trumpCardPowers[trumpCardLevel];
            break;
        case FASTDRAW_BLAST_CHARGE:
            if ( mainTargetGroup != group || mainTargetSlot != slot ) {
                amount = entry->timer;
                break;
            }
        default:
            amount = entry->power;
            break;
        }
        target->hitAmount = Btl_FastDrawDamage( ctx, target, amount );
    } else {
        target->hitAmount = -1;
    }
    return 1;
}

/*
================
Btl_FastDrawHitHealBlade

The fastDrawFns handler of "Heal Blade" (invented name, R7): clears the target's states of
mask 8 and raises a living target's hp by the record's power in percent of its maxHp (up to
it), and shows the gain
================
*/
s32 Btl_FastDrawHitHealBlade( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    fastDrawDef_t       *entry = &fastDrawDefs[id];
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    s32                 heal;
    s32                 old;

    Btl_ClearStates( target, 8 );
    heal = target->maxHp * entry->power / 100;
    old = target->hp;
    if ( old > 0 ) {
        target->hp = old + heal;
        if ( target->hp > target->maxHp ) {
            target->hp = target->maxHp;
        }
        target->hitAmount = target->hp - old;
        Btl_ResetPartyPose( ctx, target->slot );
    } else {
        target->hitAmount = 0;
    }
    Btl_ShowNum( BTLNUM_HEAL, group, slot );
    Btl_SaveHp( target );
    return 1;
}

/*
================
Btl_FastDrawHitTrickster

The fastDrawFns handler of "Trickster" (invented name, R7): steals the monster's item. Once per
target (unit flag 0x4000), with the chance def->stealChance the party gets one of item
def->stealItem (Game_ChangeItem, when there is room): message BTL_MSG_ITEM; else message 0x3F
(the chance or the room failed) or 0x44 (taken before, or nothing to take). The target's
hitAmount is Btl_FastDrawDamage on the record's power
================
*/
s32 Btl_FastDrawHitTrickster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    fastDrawDef_t       *entry = &fastDrawDefs[id];

    if ( !( target->flags & 0x4000 ) && target->def->stealChance != 0 ) {
        if ( Btl_Chance( 100, target->def->stealChance )
             && !Game_ChangeItem( target->def->stealItem, 1 ) ) {
            Btl_ShowMessage( BTL_MSG_ITEM, 0, target->def->stealItem, 0, 0, 0 );
            target->flags |= 0x4000;
        } else {
            Btl_ShowMessage( 0x3F, 0, target->def->stealItem, 0, 0, 0 );
        }
    } else {
        Btl_ShowMessage( 0x44, 0, target->def->stealItem, 0, 0, 0 );
    }
    target->hitAmount = Btl_FastDrawDamage( ctx, target, entry->power );
    return 1;
}

/*
================
Btl_FastDrawHitDivideShot

The fastDrawFns handler of "Divide Shot" (invented name, R7): the target's hitAmount is half its hp
(at least 1) at the record's chance (Btl_FastDrawChance), unless its def->flags has MONF_BOSS; -1
otherwise
================
*/
s32 Btl_FastDrawHitDivideShot( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    s32                 value;

    if ( Btl_FastDrawChance( ctx, 100, fastDrawDefs[id].chance )
         && !( target->def->flags & MONF_BOSS ) ) {
        value = target->hp / 2;
        if ( value <= 0 ) {
            value = 1;
        }
    } else {
        value = -1;
    }
    target->hitAmount = value;
    return 1;
}

/*
================
Btl_FastDrawHitSoulBreaker

The fastDrawFns handler of "Soul Breaker" and "Void" (invented name, R7): at the record's chance
(Btl_FastDrawChance) sets the target's UST_DOWN (its hitAmount its hp), unless its def->flags has
MONF_BOSS, it has ABIL_NO_FATAL or UST_SOUL_GUARD; -1 otherwise
================
*/
s32 Btl_FastDrawHitSoulBreaker( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    fastDrawDef_t       *entry = &fastDrawDefs[id];

    if ( !( target->def->flags & MONF_BOSS ) && Btl_FastDrawChance( ctx, 100, entry->chance )
         && !Btl_TestBit( target->abilities, ABIL_NO_FATAL )
         && !Btl_TestBit( target->stateBits, UST_SOUL_GUARD ) ) {
        Btl_SetBit( target, target->stateBits, UST_DOWN );
        target->hitAmount = target->hp;
    } else {
        target->hitAmount = -1;
    }
    return 1;
}

/*
================
Btl_FastDrawHitShadowBind

The fastDrawFns handler of "Shadow Bind" (invented name, R7): clears the target's UST_NULLIFY (its
hitAmount then Btl_FastDrawFullDamage on the record's power), or sets it at the record's chance with
a timer of 0 or the record's timer; -1 otherwise, and for a target whose def->flags has MONF_BOSS
================
*/
s32 Btl_FastDrawHitShadowBind( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    fastDrawDef_t       *entry = &fastDrawDefs[id];

    if ( !( target->def->flags & MONF_BOSS ) ) {
        if ( !Btl_TestBit( target->stateBits, UST_NULLIFY ) ) {
            if ( Btl_FastDrawChance( ctx, 100, entry->chance ) ) {
                Btl_SetBit( target, target->stateBits, UST_NULLIFY );
                target->stateTimers[UST_NULLIFY] = ( rand() & 1 ) ? 0 : entry->timer;
                return 1;
            }
        } else {
            Btl_ClearBit( target, target->stateBits, UST_NULLIFY );
            target->hitAmount = Btl_FastDrawFullDamage( ctx, target, entry->power );
            return 1;
        }
    }
    target->hitAmount = -1;
    return 1;
}

/*
================
Btl_RollSlashRaveHit

One more hit of "Slash Rave" (invented name, R7; btl_fastdrawcmd's Btl_FastDrawTrickster asks for
flag 0x10): the first try (tries 0) resets slashRaveHits and hits at the record's chance, the later
ones at its hitChance (Btl_FastDrawChance) up to ten hits; counts the hits
================
*/
s32 Btl_RollSlashRaveHit( btlCtx_t *ctx, s32 tries )
{
    s32 result = 0;

    if ( tries == 0 ) {
        slashRaveHits = 0;
        if ( Btl_Chance( 100, fastDrawDefs[FASTDRAW_SLASH_RAVE].chance ) ) {
            slashRaveHits++;
            result = 1;
        }
    } else if ( slashRaveHits < 10 ) {
        if ( Btl_FastDrawChance( ctx, 100, fastDrawDefs[FASTDRAW_SLASH_RAVE].hitChance ) ) {
            slashRaveHits++;
            result = 1;
        }
    }
    return result;
}

/*
================
Btl_FastDrawHitSlashRave

The fastDrawFns handler of "Slash Rave" (invented name, R7): the target's hitAmount is
Btl_FastDrawDamage on the record's power times slashRaveHits, or -1 with no hits
================
*/
s32 Btl_FastDrawHitSlashRave( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    fastDrawDef_t       *entry = &fastDrawDefs[id];

    if ( slashRaveHits != 0 ) {
        target->hitAmount = Btl_FastDrawDamage( ctx, target, entry->power * slashRaveHits );
    } else {
        target->hitAmount = -1;
    }
    return 1;
}

/*
================
Game_UseFastDraw

Uses Fast Draw menuState->skillId[1] from the menu (invented name, R7; the counterpart of
game_spell's Game_CastSpell, which nothing calls): runs its fastDrawFns handler on the character in
party slot menuState->target, or on -1 when its target field has bit 3 (Game_GetFastDrawTarget). The
handler gets two of its five arguments
================
*/
// R36: falls off the end, as retail
s32 Game_UseFastDraw( void )
{
    s32 id;
    s32 target;

    id = menuState->skillId[1];
    if ( Game_GetFastDrawTarget( id ) & TARGET_PARTY ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->target];
    }
    if ( fastDrawFns[id] != NULL ) {
        fastDrawFns[id]( id, target );
    }
}

/*
================
Btl_UseFastDraw

Uses Jack's Fast Draw (invented name, R7; the counterpart of game_spell's Btl_CastSpell): runs the
fastDrawFns handler of the kind (low four bits) of party unit 1's command on its targets: the
unit of the command's group and slot, every party member (slot -1 of GROUP_PARTY), every unit
of the groups in use (group -1) or of the group (slot -1); then updates every unit
(Btl_RefreshUnits) and pays for the list slot (Btl_PayFastDraw). Returns the last handler's result
================
*/
s32 Btl_UseFastDraw( btlCtx_t *ctx )
{
    btlCmd_t            *cmd;
    s32                 id;
    s32                 i;
    btlUnit_t           *unit;
    s32                 group;
    s32                 slot;
    btlGroup_t          *grp;
    s32                 g;
    s32                 k;
    s32                 j;
    s32                 result;

    unit = &ctx->party->unit[1];
    cmd = unit->cmd;
    id = cmd->action & 0xF;
    i = cmd->entry;
    group = cmd->targetGroup;
    slot = cmd->targetSlot;
    if ( group == GROUP_PARTY ) {
        if ( slot == -1 ) {
            for ( g = 0; g < partySize; g++ ) {
                result = fastDrawFns[id]( ctx, id, i, GROUP_PARTY,
                                          ctx->groups.group[group].ids[g] );
            }
        } else {
            result = fastDrawFns[id]( ctx, id, i, GROUP_PARTY, slot );
        }
    } else if ( group == -1 ) {
        for ( g = 0; g < ctx->groups.count; g++ ) {
            k = ctx->groups.ids[g];
            grp = &ctx->groups.group[k];
            for ( j = 0; j < grp->count; j++ ) {
                result = fastDrawFns[id]( ctx, id, i, k, grp->ids[j] );
            }
        }
    } else if ( slot == -1 ) {
        grp = &ctx->groups.group[group];
        for ( j = 0; j < grp->count; j++ ) {
            result = fastDrawFns[id]( ctx, id, i, group, grp->ids[j] );
        }
    } else {
        result = fastDrawFns[id]( ctx, id, i, group, slot );
    }
    Btl_RefreshUnits( 1 );
    Btl_PayFastDraw( unit, i );
    return result;
}
