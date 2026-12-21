// 8CCB8.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <rand.h>

// .sdata
s16     trumpCardLevel = 1;
s16     slashRaveHits = 0;
RECT    D_800D28DC = { 8, 16, 160, 208 };
RECT    D_800D28E4 = { 168, 16, 144, 208 };
RECT    D_800D28EC = { 192, 36, 96, 48 };
RECT    D_800D28F4 = { 56, 80, 208, 80 };
RECT    D_800D28FC = { 8, 64, 304, 48 };
RECT    D_800D2904 = { 8, 120, 304, 48 };
RECT    D_800D290C = { 0, 0, 32, 32 };
RECT    D_800D2914 = { 16, 56, 288, 96 };
RECT    D_800D291C = { 16, 152, 288, 48 };
RECT    D_800D2924 = { 80, 72, 160, 64 };

s16     partySize;                  /* .sbss commons: this unit reaches them through $gp */
s16     screenDepth;
s16     saveSlot;
s16     saveCard;

// .sbss, in retail order (Btl_EffectRing and func_800A5AC4 reach D_800D2B20's bytes as $gp + 1
// and + 2, which aspsx does only in the unit's own section, never in a common)
static CVECTOR D_800D2B20;  // a colour, r = g = b (Btl_EffectRing, func_800A5AC4)
// R36: declared, unused; nothing reads or writes these 4 bytes, and EU's .sbss has the same gap
// between the colour and the flag (gp + 0x9E4, make eucheck's counterparts of the users)
static s32     D_800D2B24;
static s16     D_800D2B28;  // set while Menu_LeaveScreen enters the menu below again

/*
================
Btl_GetArmBulletsLeft

The bullets left in slot i of CHAR_RUDY's ARMs (gameState.arms)
================
*/
u16 Btl_GetArmBulletsLeft( s32 i )
{
    return gameState.arms[i].bullets;
}

/*
================
Btl_UseArmBullet

Takes a bullet from the ARM the command of party unit 0 names
================
*/
u16 Btl_UseArmBullet( btlCtx_t *ctx )
{
    s32 i = ctx->party->unit[0].cmd->unk_2;

    gameState.arms[i].bullets--;
    return gameState.arms[i].bullets;
}

/*
================
func_8009D950

Empty
================
*/
void func_8009D950( void )
{
}

/*
================
func_8009D958

Empty
================
*/
void func_8009D958( void )
{
}

/*
================
Btl_ArmChance

Btl_Chance with chance raised by armLuckBonus of party unit 0's stats[STAT_LUCK]
================
*/
s32 Btl_ArmChance( btlCtx_t *ctx, s32 range, s32 chance )
{
    return Btl_Chance( range, chance + armLuckBonus[ctx->party->unit[0].stats[STAT_LUCK]] );
}

/*
================
Btl_RollArmShot

One try of list slot i for party unit 0: by the chance of Game_GetArmHit( i ) in 100 (always for
force 1 or 4), Game_GetArmAttack( i ) * 10 plus 15 a level (unk_1C + 1), three times that for
force 4, at most 0x7FFF; -1 when the try fails
================
*/
s32 Btl_RollArmShot( btlCtx_t *ctx, btlUnit_t *target, s32 i )
{
    btlUnit_t           *unit;
    s32                 value;

    unit = &ctx->party->unit[0];
    // RULE-EXCEPTION: R25, both undeclared: retail uses their s16 results unextended (97C70.h)
    if ( Btl_Chance( 100, Game_GetArmHit( i ) ) || unit->force == 1 || unit->force == 4 ) {
        value = Game_GetArmAttack( i ) * 10 + ( unit->level + 1 ) * 15;
        if ( unit->force == 4 ) {
            value *= 3;
        }
        if ( value > 0x7FFF ) {
            value = 0x7FFF;
        }
    } else {
        value = -1;
    }
    return value;
}

/*
================
Btl_ArmHit

The target's hitAmount: n tries of Btl_RollArmShot on list slot i, less the target's stats[STAT_DEFENCE] (at
least 0); a failed try is kept, -1 with nothing done
================
*/
s32 Btl_ArmHit( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n )
{
    btlUnit_t           *target;
    s32                 try = 0;
    s32                 total = 0;
    s32                 result = 0;
    s32                 value;

    target = &ctx->groups.group[group].unit[slot];
    while ( try < n ) {
        value = Btl_RollArmShot( ctx, target, i );
        if ( value < 0 ) {
            target->hitAmount = value;
        } else {
            total += value;
        }
        try++;
    }
    if ( total != 0 ) {
        value = total - target->stats[STAT_DEFENCE];
        if ( value < 0 ) {
            value = 0;
        }
    } else {
        value = -1;
    }
    target->hitAmount = value;
    return result;
}

/*
================
Btl_ArmHitRocket

The target's hitAmount: n tries of Btl_RollArmShot on list slot i, each less the target's stats[STAT_DEFENCE]
and divided by 6; a failed try is kept, -1 with nothing done
================
*/
s32 Btl_ArmHitRocket( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n )
{
    btlUnit_t           *target;
    s32                 try = 0;
    s32                 total = 0;
    s32                 result = 0;
    s32                 value;

    target = &ctx->groups.group[group].unit[slot];
    while ( try < n ) {
        value = Btl_RollArmShot( ctx, target, i );
        if ( value < 0 ) {
            target->hitAmount = value;
        } else if ( value - target->stats[STAT_DEFENCE] >= 0 ) {
            total += ( value - target->stats[STAT_DEFENCE] ) / 6;
        }
        try++;
    }
    if ( total != 0 ) {
        target->hitAmount = total;
    } else {
        target->hitAmount = -1;
    }
    return result;
}

/*
================
Game_UseArm

Runs the armFns handler of kind menuState->unk_E[0] on the character in party slot
menuState->unk_4, or on -1 when the kind's target field has bit 3 (func_8009D888)
================
*/
// R36: falls off the end, as retail
s32 Game_UseArm( void )
{
    s32 kind;
    s32 target;

    kind = menuState->unk_E[0];
    if ( func_8009D888( kind ) & 8 ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->unk_4];
    }
    if ( armFns[kind] != NULL ) {
        armFns[kind]( kind, target );
    }
}

/*
================
Btl_FireArm

Runs the armFns handler of the kind of party unit 0's command on its targets: the unit of
slot, or with slot -1 the command's slot; slot -1 there means every unit of the group, and group
-1 every unit of every group in use (target: the slot in effect). Returns the last handler's
result
================
*/
s32 Btl_FireArm( btlCtx_t *ctx, s32 slot, s32 n )
{
    btlCmd_t            *cmd;
    s32                 kind;
    s32                 i;
    s32                 group;
    btlGroup_t          *grp;
    s32                 g;
    s32                 k;
    s32                 j;
    s32                 result;
    s32                 target;

    cmd = ctx->party->unit[0].cmd;
    kind = cmd->action;
    i = cmd->unk_2;
    group = cmd->targetGroup;
    target = ( slot == -1 ) ? cmd->targetSlot : slot;
    if ( group == 4 ) {
        if ( target == -1 ) {
            for ( g = 0; g < partySize; g++ ) {
                result = armFns[kind]( ctx, kind, i, 4, ctx->groups.group[group].ids[g], n );
            }
        } else {
            result = armFns[kind]( ctx, kind, i, 4, target, n );
        }
    } else if ( group == -1 ) {
        for ( g = 0; g < ctx->groups.count; g++ ) {
            k = ctx->groups.ids[g];
            grp = &ctx->groups.group[k];
            for ( j = 0; j < grp->count; j++ ) {
                result = armFns[kind]( ctx, kind, i, k, grp->ids[j], n );
            }
        }
    } else if ( target == -1 ) {
        grp = &ctx->groups.group[group];
        for ( j = 0; j < grp->count; j++ ) {
            result = armFns[kind]( ctx, kind, i, group, grp->ids[j], n );
        }
    } else {
        result = armFns[kind]( ctx, kind, i, group, target, n );
    }
    return result;
}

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

Flag 0x1 or 0x2 of id's fastDrawDefs record, by D_800D2C50 bit 30
================
*/
s32 Game_IsFastDrawUsable( s32 id )
{
    u16 flags = Btl_GetFastDrawDef( id )->unk_4_0;

    return ( D_800D2C50 & 0x40000000 ) ? ( flags & 0x1 ) : ( flags & 0x2 );
}

/*
================
Game_GetFastDrawTarget

The 5-bit target field of id's fastDrawDefs record
================
*/
s32 Game_GetFastDrawTarget( s32 id )
{
    return Btl_GetFastDrawDef( id )->unk_4_2;
}

/*
================
Btl_GetFastDrawClass

The chance class (unk_0) of id's fastDrawDefs record
================
*/
s32 Btl_GetFastDrawClass( s32 id )
{
    return Btl_GetFastDrawDef( id )->unk_0;
}

/*
================
func_8009E090

The unk_8 of id's fastDrawDefs record
================
*/
s32 func_8009E090( s32 id )
{
    return Btl_GetFastDrawDef( id )->unk_8;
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

Btl_Chance with chance raised by fastDrawLuckBonus of party unit 1's stats[STAT_LUCK]
================
*/
s32 Btl_FastDrawChance( btlCtx_t *ctx, s32 range, s32 chance )
{
    return Btl_Chance( range, chance + fastDrawLuckBonus[ctx->party->unit[1].stats[STAT_LUCK]] );
}

/*
================
Btl_FastDrawDamage

percent of twice party unit 1's stats[STAT_ATTACK] less target's stats[STAT_DEFENCE], 0 when that is negative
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

percent of twice party unit 1's stats[STAT_ATTACK]
================
*/
s32 Btl_FastDrawFullDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent )
{
    return ctx->party->unit[1].stats[STAT_ATTACK] * ( percent << 1 ) / 100;
}

/*
================
Btl_FastDrawHitPsychoCrack

At id's fastDrawDefs chance, sets the target's state bit 4 with the record's count; the
target's hitAmount is Btl_FastDrawDamage on the record's amount
================
*/
s32 Btl_FastDrawHitPsychoCrack( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    fastDrawDef_t   *entry = &fastDrawDefs[id];
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];

    if ( Btl_Chance( 100, entry->chance ) && !Btl_ResistsState( target, UST_CONFUSION ) ) {
        Btl_SetBit( target, target->stateBits, UST_CONFUSION );
        target->stateTimers[UST_CONFUSION] = entry->unk_6;
    }
    target->hitAmount = Btl_FastDrawDamage( ctx, target, entry->power );
    return 1;
}

/*
================
Btl_SetTrumpCardLevel

trumpCardLevel: party unit 1's unk_C as a share of its unk_10, 0 below a tenth, then 1..4 at 40, 70
and 99 percent. arg1 is never read (its only caller, Btl_FastDrawTrickster, passes 0)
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

At id's fastDrawDefs chance, the target's hitAmount is Btl_FastDrawDamage on the record's amount: for id
6 its unk_6 unless the target is the one of D_800D3050 and D_800D303C, for id 15 the
trumpCardPowers entry of trumpCardLevel; -1 otherwise
================
*/
s32 Btl_FastDrawHitSonicBuster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    fastDrawDef_t   *entry = &fastDrawDefs[id];
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    s32                 amount;

    if ( Btl_Chance( 100, entry->chance ) ) {
        switch ( id ) {
        case 15:
            amount = trumpCardPowers[trumpCardLevel];
            break;
        case 6:
            if ( D_800D3050 != group || D_800D303C != slot ) {
                amount = entry->unk_6;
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

Raises a target above 0 by id's fastDrawDefs percentage of its unk_10 (up to it) and shows the
gain
================
*/
s32 Btl_FastDrawHitHealBlade( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    fastDrawDef_t   *entry = &fastDrawDefs[id];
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
    func_8007DDBC( 5, group, slot );
    Btl_SaveHp( target );
    return 1;
}

/*
================
Btl_FastDrawHitTrickster

An item handler: target's hitAmount is Btl_FastDrawDamage of id's fastDrawDefs amount. Before that,
once per target (unit flag 0x4000), with the chance unk_80[3] of its unk_8 the party gets one
of entry unk_80[2] (Game_ChangeItem, when there is room): message 13; else message 0x3F (the
chance or the room failed) or 0x44 (taken before, or no chance)
================
*/
s32 Btl_FastDrawHitTrickster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    fastDrawDef_t   *entry = &fastDrawDefs[id];

    if ( !( target->flags & 0x4000 ) && target->def->unk_80[3] != 0 ) {
        if ( Btl_Chance( 100, target->def->unk_80[3] )
             && !Game_ChangeItem( target->def->unk_80[2], 1 ) ) {
            func_8007D660( BTL_MSG_ITEM, 0, target->def->unk_80[2], 0, 0, 0 );
            target->flags |= 0x4000;
        } else {
            func_8007D660( 0x3F, 0, target->def->unk_80[2], 0, 0, 0 );
        }
    } else {
        func_8007D660( 0x44, 0, target->def->unk_80[2], 0, 0, 0 );
    }
    target->hitAmount = Btl_FastDrawDamage( ctx, target, entry->power );
    return 1;
}

/*
================
Btl_FastDrawHitDivideShot

The target's hitAmount: half its unk_C (at least 1) at id's fastDrawDefs chance, unless its
unk_8 has flag 0x8000; -1 otherwise
================
*/
s32 Btl_FastDrawHitDivideShot( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    s32                 value;

    if ( Btl_FastDrawChance( ctx, 100, fastDrawDefs[id].chance ) && !( target->def->unk_88 & 0x8000 ) ) {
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

At id's fastDrawDefs chance, sets the target's state bit 9 (its hitAmount its unk_C), unless its
unk_8 has flag 0x8000 or it has bit 0xB of abilities or state bit 0x1E; -1 otherwise
================
*/
s32 Btl_FastDrawHitSoulBreaker( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    fastDrawDef_t   *entry = &fastDrawDefs[id];

    if ( !( target->def->unk_88 & 0x8000 ) && Btl_FastDrawChance( ctx, 100, entry->chance )
         && !Btl_TestBit( target->abilities, 0xB ) && !Btl_TestBit( target->stateBits, UST_SOUL_GUARD ) ) {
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

Clears the target's state bit 3 (its hitAmount then Btl_FastDrawFullDamage on id's amount), or sets it
at id's fastDrawDefs chance with a count of 0 or the record's unk_6; -1 otherwise
================
*/
s32 Btl_FastDrawHitShadowBind( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    fastDrawDef_t   *entry = &fastDrawDefs[id];

    if ( !( target->def->unk_88 & 0x8000 ) ) {
        if ( !Btl_TestBit( target->stateBits, UST_NULLIFY ) ) {
            if ( Btl_FastDrawChance( ctx, 100, entry->chance ) ) {
                Btl_SetBit( target, target->stateBits, UST_NULLIFY );
                target->stateTimers[UST_NULLIFY] = ( rand() & 1 ) ? 0 : entry->unk_6;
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

The chance of fastDrawDefs[7]: unk_7 on the first try (which resets the count), then unk_8 for up
to ten more; counts the hits
================
*/
s32 Btl_RollSlashRaveHit( btlCtx_t *ctx, s32 tries )
{
    s32 result = 0;

    if ( tries == 0 ) {
        slashRaveHits = 0;
        if ( Btl_Chance( 100, fastDrawDefs[7].chance ) ) {
            slashRaveHits++;
            result = 1;
        }
    } else if ( slashRaveHits < 10 ) {
        if ( Btl_FastDrawChance( ctx, 100, fastDrawDefs[7].unk_8 ) ) {
            slashRaveHits++;
            result = 1;
        }
    }
    return result;
}

/*
================
Btl_FastDrawHitSlashRave

The target's hitAmount: Btl_FastDrawDamage on id's fastDrawDefs amount times the count of
Btl_RollSlashRaveHit, or -1 with no hits
================
*/
s32 Btl_FastDrawHitSlashRave( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    fastDrawDef_t   *entry = &fastDrawDefs[id];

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

Runs the fastDrawFns handler of id menuState->unk_E[1] on the character in party slot
menuState->unk_4, or on -1 when the id's target field has bit 3 (Game_GetFastDrawTarget)
================
*/
// R36: falls off the end, as retail
s32 Game_UseFastDraw( void )
{
    s32 id;
    s32 target;

    id = menuState->unk_E[1];
    if ( Game_GetFastDrawTarget( id ) & 8 ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->unk_4];
    }
    if ( fastDrawFns[id] != NULL ) {
        fastDrawFns[id]( id, target );
    }
}

/*
================
Btl_UseFastDraw

Runs the fastDrawFns handler of the item id (its low four bits) of party unit 1's command on its
targets: the unit of the command's group and slot, every party member (slot -1 of group 4),
every unit of the groups in use (group -1) or of the group (slot -1); then updates every unit
(func_8007FA2C) and pays for the list slot (Btl_PayFastDraw). Returns the last handler's result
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
    i = cmd->unk_2;
    group = cmd->targetGroup;
    slot = cmd->targetSlot;
    if ( group == 4 ) {
        if ( slot == -1 ) {
            for ( g = 0; g < partySize; g++ ) {
                result = fastDrawFns[id]( ctx, id, i, 4, ctx->groups.group[group].ids[g] );
            }
        } else {
            result = fastDrawFns[id]( ctx, id, i, 4, slot );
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
    func_8007FA2C( 1 );
    Btl_PayFastDraw( unit, i );
    return result;
}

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
================
*/
s32 func_8009EED4( s32 id )
{
    return Btl_GetEnemySkillDef( id )->unk_2_0 & 0x1;
}

/*
================
Btl_IsEnemySkillSpell
================
*/
s32 Btl_IsEnemySkillSpell( s32 id )
{
    return Btl_GetEnemySkillDef( id )->unk_2_0 & 0x2;
}

/*
================
Btl_GetEnemySkillTarget
================
*/
s32 Btl_GetEnemySkillTarget( s32 id )
{
    return Btl_GetEnemySkillDef( id )->unk_2_2;
}

/*
================
Btl_SkillSetState

At id's enemySkillDefs chance, sets state bit of the unit of group and slot (bit 9 not on one with
state bit 0x1E or bit 0xB of abilities), with its count and side effects for bits 3, 4 and 8;
returns whether the bit is set
================
*/
s32 Btl_SkillSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit )
{
    enemySkillDef_t   *entry = &enemySkillDefs[id];
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];

    if ( bit == 9
         && ( Btl_TestBit( target->stateBits, UST_SOUL_GUARD ) || Btl_TestBit( target->abilities, 0xB ) ) ) {
        return 0;
    }
    if ( Btl_Chance( 100, entry->unk_5 ) && !Btl_ResistsState( target, bit ) ) {
        Btl_SetBit( target, target->stateBits, bit );
        switch ( bit ) {
        case 3:
            target->stateTimers[UST_NULLIFY] = -6;
            Btl_ClearCmds( 0, group, slot );
            Btl_CancelForce( 0, group, slot );
            Btl_ClearBit( target, target->stateBits, 0x2B );
            break;
        case 4:
            target->stateTimers[UST_CONFUSION] = -4;
            if ( Btl_TestBit( target->stateBits, UST_NULLIFY ) || Btl_TestBit( target->stateBits, UST_SLEEP ) ) {
                Btl_ClearCmds( 0, group, slot );
                target->unk_10D = 0;
            } else {
                func_80083B1C( ctx, target->cmds );
                target->unk_10D = 0;
            }
            Btl_CancelForce( 0, group, slot );
            break;
        case 8:
            target->stateTimers[UST_SLEEP] = -3;
            Btl_ClearCmds( 0, group, slot );
            Btl_CancelForce( 0, group, slot );
            Btl_ClearBit( target, target->stateBits, 0x2B );
            Btl_PlayAnim( ctx, target->objId, -1, 1 );
            break;
        }
    }
    return Btl_TestBit( target->stateBits, bit );
}

/*
================
Btl_SkillHit

The target's hitAmount: id's enemySkillDefs percentage of Btl_Vary on twice unit's stats[STAT_ATTACK] less
the target's stats[STAT_DEFENCE]
================
*/
s32 Btl_SkillHit( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 value;

    value = Btl_Vary( unit->stats[STAT_ATTACK] * 2 - target->stats[STAT_DEFENCE], 10, 0 );
    return target->hitAmount = value * Btl_GetEnemySkillDef( id )->unk_0 / 100;
}

/*
================
Btl_SkillHitNoDefence

The target's hitAmount: id's enemySkillDefs percentage of Btl_Vary on twice unit's stats[STAT_ATTACK]
================
*/
s32 Btl_SkillHitNoDefence( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 value;

    value = Btl_Vary( unit->stats[STAT_ATTACK] * 2, 10, 0 );
    return target->hitAmount = value * Btl_GetEnemySkillDef( id )->unk_0 / 100;
}

/*
================
Btl_SkillMaxHpHit

The target's hitAmount: Btl_Vary on id's enemySkillDefs percentage of the target's unk_10
================
*/
s32 Btl_SkillMaxHpHit( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target = &btlCtx->groups.group[group].unit[slot];

    return target->hitAmount = Btl_Vary( target->maxHp * Btl_GetEnemySkillDef( id )->unk_0 / 100, 10,
                                       0 );
}

/*
================
Btl_SkillMagicHit

The target's hitAmount: Btl_Vary on unit's stats[STAT_SORCERY] times id's enemySkillDefs value, less the
target's stats[STAT_RESISTANCE]
================
*/
s32 Btl_SkillMagicHit( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target = &btlCtx->groups.group[group].unit[slot];

    return target->hitAmount = Btl_Vary( unit->stats[STAT_SORCERY] * Btl_GetEnemySkillDef( id )->unk_0
                                            - target->stats[STAT_RESISTANCE], 10, 0 );
}

/*
================
Btl_SkillDisease
================
*/
s32 Btl_SkillDisease( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, 1 );
}

/*
================
Btl_SkillGravityGas

With state bit 0xE set, lowers the target's value of that bit by id's enemySkillDefs amount (to
-100 at most) and shows the change
================
*/
s32 Btl_SkillGravityGas( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;
    // RULE-EXCEPTION: R30, the test's result and then the old value: with a local of its own
    // for the result, slot and group trade $s1/$s2 against retail
    s32                 n;

    n = Btl_SkillSetState( unit, id, group, slot, 0xE );
    if ( n ) {
        target = &ctx->groups.group[group].unit[slot];
        n = target->stateValues[UST_QUICK];
        target->stateValues[UST_QUICK] -= Btl_GetEnemySkillDef( id )->unk_0;
        if ( target->stateValues[UST_QUICK] < -100 ) {
            target->stateValues[UST_QUICK] = -100;
        }
        func_8007D660( 0x32, group, slot, n - target->stateValues[UST_QUICK], 0, 0 );
    }
    return 1;
}

/*
================
Btl_SkillParalysis
================
*/
s32 Btl_SkillParalysis( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, 3 );
}

/*
================
Btl_SkillConfusion
================
*/
s32 Btl_SkillConfusion( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, 4 );
}

/*
================
Btl_SkillPoison
================
*/
s32 Btl_SkillPoison( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, 0 );
}

/*
================
Btl_SkillSilence
================
*/
s32 Btl_SkillSilence( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, 2 );
}

/*
================
Btl_SkillFlash
================
*/
s32 Btl_SkillFlash( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    if ( Btl_SkillSetState( unit, id, group, slot, 7 ) ) {
        func_8007D660( 0x45, group, slot, 0, 0, 0 );
    }
    return 1;
}

/*
================
func_8009F62C
================
*/
s32 func_8009F62C( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillSetState( unit, id, group, slot, 6 );
}

/*
================
Btl_SkillNone

Returns 1
================
*/
s32 Btl_SkillNone( void )
{
    return 1;
}

/*
================
Btl_SkillPowerSurge

Returns 1
================
*/
s32 Btl_SkillPowerSurge( void )
{
    return 1;
}

/*
================
Btl_SkillBodyPowerSteal

unit takes id's enemySkillDefs percentage of the target's unk_10 into its unk_C, up to its
unk_10, and shows the gain
================
*/
s32 Btl_SkillBodyPowerSteal( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    enemySkillDef_t   *entry = &enemySkillDefs[id];
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 old = unit->hp;
    s32                 gain = unit->maxHp - old;
    s32                 take = target->maxHp * entry->unk_0 / 100;

    if ( take < gain ) {
        gain = take;
    }
    unit->hp = old + gain;
    if ( unit->hp > unit->maxHp ) {
        unit->hp = unit->maxHp;
    }
    unit->hitAmount = target->hitAmount = unit->hp - old;
    func_8007DDBC( 5, unit->group, unit->slot );
    unit->hitAmount = 0;
    Btl_SaveHp( unit );
    return 1;
}

/*
================
Btl_SkillPickpocket

Steals for unit: collects the inventory slots whose entry is one of the 16 kinds of
pickpocketItems and has a count left after the items the party's later commands (from ctx->orderPos
on) will use up; unless unit already holds one (unk_10C), takes one at random into unk_10B
(unk_10C 100) and message 0x41, else message 0x3F; then Btl_SkillHit
================
*/
s32 Btl_SkillPickpocket( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    itemDef_t  *rec;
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
            if ( g != 4 ) {
                continue;
            }
            rec = Game_GetItemDef( entry );
            member = &ctx->groups.group[g].unit[s];
            if ( ( member->cmds[0].kind & 0xF ) == 4 && member->cmds[0].action == entry ) {
                count -= rec->unk_2.half & 0x1;
            }
            if ( s == 1 && ( member->cmds[1].kind & 0xF ) == 4
                 && member->cmds[1].action == entry ) {
                count -= rec->unk_2.half & 0x1;
            }
        }
        if ( count == 0 ) {
            continue;
        }
        for ( j = 0; j < 16; j++ ) {
            if ( gameState.items[i] == pickpocketItems[j] ) {
                D_8010E6C0[n++] = i;
            }
        }
    }
    if ( n != 0 && unit->unk_10C == 0 ) {
        i = rand() % n;
        unit->unk_10B = gameState.items[D_8010E6C0[i]];
        unit->unk_10C = 100;
        gameState.itemCounts[D_8010E6C0[i]]--;
        msg = 0x41;
    } else {
        msg = 0x3F;
    }
    // BUG: with nothing stolen i is still 256, past the slots: the message
    // names whatever entry D_8010E6C0[256] holds (message 0x3F presumably does not show it)
    // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
    func_8007D660( msg, 0, gameState.items[D_8010E6C0[i]], 0, 0, 0 );
    return Btl_SkillHit( unit, id, group, slot );
}

/*
================
Btl_SkillGuard

Sets state bit 0x22 of unit, with a zero count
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

Takes half the damage of Btl_SkillHit from the money (gameState.gella), as much as there
is, to unit's unk_1D4; the target's hitAmount is halved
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
    func_8007D660( take != 0 ? 0x40 : 0x3F, group, slot, take, 0, 0 );
    unit->unk_1D4 += take;
    return 1;
}

/*
================
Btl_SkillBearHug
================
*/
s32 Btl_SkillBearHug( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, 3 );
    return Btl_SkillHitNoDefence( unit, id, group, slot );
}

/*
================
Btl_SkillDangerousObject

The target's hitAmount: its unk_C less its last digit (at least 1), or less 1 below 10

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

Lowers the target's unk_14 by id's enemySkillDefs percentage of unit's stats[STAT_ATTACK] (to 0 at most) and
shows the change
================
*/
s32 Btl_SkillMindDamage( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 old = target->mp;

    target->mp = old - unit->stats[STAT_ATTACK] * enemySkillDefs[id].unk_0 / 100;
    if ( target->mp < 0 ) {
        target->mp = 0;
    }
    target->hitAmount = target->mp - old;
    func_8007DDBC( 4, group, slot );
    target->hitAmount = 0;
    Btl_SaveMp( target );
    return 1;
}

/*
================
Btl_SkillInfraSonic
================
*/
s32 Btl_SkillInfraSonic( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, 4 );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillGasCloud

Btl_SkillSetState with each bit of gasCloudStates, at one chance in eight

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
================
*/
s32 Btl_SkillEmStunner( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, 3 );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillInvade
================
*/
s32 Btl_SkillInvade( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target = &btlCtx->groups.group[group].unit[slot];

    if ( Btl_SkillSetState( unit, id, group, slot, 9 ) ) {
        target->hitAmount = target->hp;
    } else {
        target->hitAmount = -1;
    }
    return 1;
}

/*
================
Btl_SkillFlashBomb
================
*/
s32 Btl_SkillFlashBomb( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    if ( Btl_SkillSetState( unit, id, group, slot, 7 ) ) {
        func_8007D660( 0x45, group, slot, 0, 0, 0 );
    }
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillBladeBreath
================
*/
s32 Btl_SkillBladeBreath( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;

    if ( Btl_SkillSetState( unit, id, group, slot, 9 ) ) {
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
================
*/
s32 Btl_SkillFlyingSaucer( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;

    if ( Btl_SkillSetState( unit, id, group, slot, 9 ) ) {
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
================
*/
s32 Btl_SkillForgetfulPollen( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, 5 );
    return Btl_SkillHit( unit, id, group, slot );
}

/*
================
Btl_SkillUncertainTheory
================
*/
s32 Btl_SkillUncertainTheory( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, 3 );
    Btl_SkillSetState( unit, id, group, slot, 4 );
    Btl_SkillSetState( unit, id, group, slot, 2 );
    Btl_SkillSetState( unit, id, group, slot, 1 );
    Btl_SkillSetState( unit, id, group, slot, 7 );
    Btl_SkillSetState( unit, id, group, slot, 0 );
    Btl_SkillSetState( unit, id, group, slot, 6 );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillDontForgetMe

BUG: target is never set: retail stores through whatever the caller left in $s0 (the
function never computes the unit of group and slot, as Btl_SkillMaxHpHit does)

R36: falls off the end, like retail
================
*/
s32 Btl_SkillDontForgetMe( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target;          // BUG: R36, used uninitialised

    target->hitAmount = Btl_Vary( unit->hp * 3, 10, 0 );
}

/*
================
Btl_SkillGuiltyBlade
================
*/
s32 Btl_SkillGuiltyBlade( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    return Btl_SkillHit( unit, id, group, slot );
}

/*
================
Btl_SkillKajinEisatsu
================
*/
s32 Btl_SkillKajinEisatsu( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, 8 );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillYashaIchimonji
================
*/
s32 Btl_SkillYashaIchimonji( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_SkillSetState( unit, id, group, slot, 3 );
    Btl_SkillSetState( unit, id, group, slot, 0 );
    Btl_SkillSetState( unit, id, group, slot, 1 );
    Btl_SkillSetState( unit, id, group, slot, 4 );
    return Btl_SkillHit( unit, id, group, slot );
}

/*
================
Btl_SkillFatalBlow
================
*/
s32 Btl_SkillFatalBlow( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target;

    if ( Btl_SkillSetState( unit, id, group, slot, 9 ) ) {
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

Clears the fixed state bits of the unit of group and slot (Btl_ClearBoosts), starts func_8007D660
0x35 for it, then Btl_SkillMagicHit
================
*/
s32 Btl_SkillPhatimasMiracle( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    Btl_ClearBoosts( &btlCtx->groups.group[group].unit[slot] );
    func_8007D660( 0x35, group, slot, 0, 0, 0 );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillFreezingZone

Sets the context's state bit 1, with a count of -10 and flag 0x20
================
*/
s32 Btl_SkillFreezingZone( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx = btlCtx;

    Btl_SetBit( NULL, ctx->states.bits, 1 );
    ctx->states.timers[1] = -10;
    ctx->states.values[1] |= 0x20;
    func_8007D660( 0x36, group, slot, 5, 0, 0 );
    return Btl_SkillMagicHit( unit, id, group, slot );
}

/*
================
Btl_SkillShriek

Btl_SkillSetState with each bit of shriekStates, at one chance in eight; the target's hitAmount is
1..9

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

Sets unit's state bit 0xB once (count -5, value raised by id's enemySkillDefs unk_5 to 100), then
bits 0xC, 0x10 and 0x18 as Btl_SkillBustis does
================
*/
s32 Btl_SkillUnbalanceZone( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    enemySkillDef_t *entry = &enemySkillDefs[id];

    if ( !Btl_TestBit( unit->stateBits, UST_HYPER ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_HYPER );
        unit->stateTimers[UST_HYPER] = -5;
        unit->stateValues[UST_HYPER] += entry->unk_5;
        if ( unit->stateValues[UST_HYPER] > 100 ) {
            unit->stateValues[UST_HYPER] = 100;
        }
    }
    Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
    unit->stateValues[UST_SHIELD] += entry->unk_5;
    if ( unit->stateValues[UST_SHIELD] > 10000 ) {
        unit->stateValues[UST_SHIELD] = 10000;
    }
    Btl_SetBit( unit, unit->stateBits, UST_PROTECT );
    unit->stateValues[UST_PROTECT] += entry->unk_5;
    if ( unit->stateValues[UST_PROTECT] > 10000 ) {
        unit->stateValues[UST_PROTECT] = 10000;
    }
    Btl_SetBit( unit, unit->stateBits, UST_AIR_SCREEN );
    unit->stateValues[UST_AIR_SCREEN] += entry->unk_5;
    if ( unit->stateValues[UST_AIR_SCREEN] > 100 ) {
        unit->stateValues[UST_AIR_SCREEN] = 100;
    }
    func_8007D660( 0x3B, group, slot, entry->unk_5, 0, 0 );
    return 1;
}

/*
================
Btl_SkillBustis

Sets unit's state bits 0xC, 0x10 and 0x18 and raises their values by id's enemySkillDefs unk_5
(to 10000, 10000 and 100)
================
*/
s32 Btl_SkillBustis( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    enemySkillDef_t *entry = &enemySkillDefs[id];

    Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
    unit->stateValues[UST_SHIELD] += entry->unk_5;
    if ( unit->stateValues[UST_SHIELD] > 10000 ) {
        unit->stateValues[UST_SHIELD] = 10000;
    }
    Btl_SetBit( unit, unit->stateBits, UST_PROTECT );
    unit->stateValues[UST_PROTECT] += entry->unk_5;
    if ( unit->stateValues[UST_PROTECT] > 10000 ) {
        unit->stateValues[UST_PROTECT] = 10000;
    }
    Btl_SetBit( unit, unit->stateBits, UST_AIR_SCREEN );
    unit->stateValues[UST_AIR_SCREEN] += entry->unk_5;
    if ( unit->stateValues[UST_AIR_SCREEN] > 100 ) {
        unit->stateValues[UST_AIR_SCREEN] = 100;
    }
    func_8007D660( 0x3C, group, slot, entry->unk_5, 0, 0 );
    return 1;
}

/*
================
Btl_UseEnemySkill

Runs the enemySkillFns handler of the command's id of the acting unit on its targets: the unit of
the command's group and slot, every party member in the fight whose unk_C is set (slot -1 of
group 4), every unit of the groups in use (group -1) or of the group (slot -1); then updates
every unit (func_8007FA2C). Returns the last handler's result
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
    if ( group == 4 ) {
        if ( slot == -1 ) {
            for ( g = 0; g < partySize; g++ ) {
                member = partyList.ids[g];
                party = &ctx->groups.group[group];
                if ( ( party->unit + member )->hp != 0 ) {
                    result = enemySkillFns[id]( unit, id, 4, member );
                }
            }
        } else {
            result = enemySkillFns[id]( unit, id, 4, slot );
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
    func_8007FA2C( 1 );
    return result;
}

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

Btl_SkillSetState by id's guardianDefs chance
================
*/
s32 Btl_GuardianSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit )
{
    guardianDef_t   *entry = Btl_GetGuardianDef( id );
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];

    if ( bit == 9
         && ( Btl_TestBit( target->stateBits, UST_SOUL_GUARD ) || Btl_TestBit( target->abilities, 0xB ) ) ) {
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

The target's hitAmount: Btl_Vary on unit's stats[STAT_SORCERY] times id's guardianDefs value, at most 9999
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
================
*/
s32 Btl_GuardianDeathRune( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlUnit_t *target = &btlCtx->groups.group[group].unit[slot];

    target->hitAmount = -1;
    if ( !( target->def->unk_88 & 0x8000 ) && Btl_GuardianSetState( target, id, group, slot, 9 ) ) {
        target->hitAmount = target->hp;
    }
    return 1;
}

/*
================
Btl_GuardianCastleRune

Raises the target's state value 0xC by id's guardianDefs amount (to 999) and shows the change;
then state bit 0x2E (ids below 21) or 0x2F, with a count of -4, the other cleared
================
*/
s32 Btl_GuardianCastleRune( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    guardianDef_t   *entry = Btl_GetGuardianDef( id );
    btlUnit_t           *target = &btlCtx->groups.group[group].unit[slot];
    s32                 old;

    Btl_SetBit( target, target->stateBits, UST_SHIELD );
    old = target->stateValues[UST_SHIELD];
    target->stateValues[UST_SHIELD] += entry->power;
    if ( target->stateValues[UST_SHIELD] >= 1000 ) {
        target->stateValues[UST_SHIELD] = 999;
    }
    func_8007D660( 0x2C, group, slot, target->stateValues[UST_SHIELD] - old, 0, 0 );
    Btl_ClearBit( target, target->stateBits, 0x2E );
    target->stateTimers[0x2E] = 0;
    Btl_ClearBit( target, target->stateBits, 0x2F );
    target->stateTimers[0x2F] = 0;
    if ( id < 21 ) {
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

Heals the target by id's guardianDefs amount times unit's stats[STAT_SORCERY] (nothing with state bit 9,
which ids from 21 clear first) and sets its state bit 0x1F with a count of -3
================
*/
s32 Btl_GuardianLifeRune( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    guardianDef_t   *entry = Btl_GetGuardianDef( id );
    btlCtx_t            *ctx = btlCtx;
    btlUnit_t           *target = &ctx->groups.group[group].unit[slot];
    s32                 heal;
    s32                 old;

    Btl_ClearStates( target, 8 );
    if ( id >= 21 ) {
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
    func_8007DDBC( 5, group, slot );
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

Heals the target by id's guardianDefs amount times unit's stats[STAT_SORCERY]; ids from 21 first give every
unit of the groups in use the share Btl_Vary takes of that amount (at most 9999), and heal
by their sum over partySize instead. Units whose record has flag 0x10 in unk_87 take state bit
9 instead. Nothing with state bit 9 or 1
================
*/
s32 Btl_GuardianLoveRune( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    guardianDef_t   *entry;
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
    if ( id >= 21 ) {
        for ( i = 0, sum = 0; i < ctx->groups.count; i++ ) {
            grp = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < grp->count; j++ ) {
                target = &grp->unit[grp->ids[j]];
                if ( target->def->unk_87 & 0x10 ) {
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
    if ( id < 21 ) {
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
    func_8007DDBC( 5, group, slot );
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

Runs the guardianFns handler of the acting unit's command id (mod 21) with the id: on every party
member in the fight (with an unk_C, or any for id 0x25) when id's guardianDefs entry has unk_9 set,
else on every unit of the groups in use; then updates every unit (func_8007FA2C). Returns the
last handler's result
================
*/
s32 Btl_SummonGuardian( btlCtx_t *ctx )
{
    btlUnit_t           *unit = &ctx->groups.group[ctx->group].unit[ctx->slot];
    btlGroup_t          *grp;
    btlUnit_t           *target;
    s32                 id = (u8)( unit->cmd->action % 21 );       // as 712B4's func_80084A88
    s32                 group;
    s32                 i;
    s32                 j;
    s32                 result;     // BUG: unset when no handler runs (retail returns its stack
                                    // slot as is); the callers ignore it

    if ( Btl_GetGuardianDef( unit->cmd->action )->unk_9 ) {
        for ( i = 0; i < partySize; i++ ) {
            target = &ctx->groups.group[GROUP_PARTY].unit[partyList.ids[i]];
            if ( target->hp != 0 || unit->cmd->action == 0x25 ) {
                result = guardianFns[id]( unit, unit->cmd->action, 4, partyList.ids[i] );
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
    func_8007FA2C( 1 );
    return result;
}

/*
================
Btl_GetEntryObj

The btlModels model (flag 0x2) or the btlAnimObjs object an effect entry names
================
*/
s32 Btl_GetEntryObj( btlEffectEntry_t *entry, btlModel_t **model,
                   btlAnimObj_t **obj )
{
    s32 isModel;

    if ( entry->flags & 0x2 ) {
        isModel = 1;
        *model = &btlModels[entry->unk_2];
        *obj = NULL;
    } else {
        *model = NULL;
        isModel = 0;
        *obj = &btlAnimObjs[entry->unk_2];
    }
    return isModel;
}

/*
================
Btl_StartEntryAnim

Sets up obj for an effect entry
================
*/
void Btl_StartEntryAnim( btlEffectEntry_t *entry, btlAnimObj_t *obj, s32 arg2, s32 arg3 )
{
    obj->anim.entry = arg2;
    obj->anim.entrySet = -1;
    obj->anim.shown = arg3;
    if ( entry->flags & 0x4 ) {
        obj->anim.loops = entry->unk_3 + 1;
    } else {
        obj->anim.loops = 2;
    }
    if ( entry->flags & 0x8 ) {
        obj->flags |= 0x2;
    }
    if ( entry->flags & 0x10 ) {
        obj->flags |= 0x4;
    }
    if ( entry->flags & 0x20 ) {
        obj->flags |= 0x8;
    }
}

/*
================
Btl_FreeEffectObjs

Frees the btlAnimObjs objects of an effect's entries in use
================
*/
void Btl_FreeEffectObjs( btlEffect_t *effect )
{
    btlEffectEntry_t *entry = effect->entries;
    s32                     i;

    for ( i = 0; i < effect->count; i++, entry++ ) {
        if ( entry->flags & 0x1 ) {
            entry->flags &= ~0x1;
            btlAnimObjs[entry->unk_2].flags = 0;
        }
    }
}

/*
================
Btl_CircleMoveXZ

The x and z of the move's current point: its start plus a radius r at angle, in 24.8 (invented
name, R7)
================
*/
btlMove_t *Btl_CircleMoveXZ( btlMove_t *move, s32 angle, s32 r )
{
    move->pos.vx = move->from.vx + ( ( rcos( angle ) * r / 4096 ) << 8 );
    move->pos.vz = move->from.vz + ( ( rsin( angle ) * r / 4096 ) << 8 );
    return move;
}

/*
================
Btl_CircleMoveXY

The same in x and y, z kept
================
*/
btlMove_t *Btl_CircleMoveXY( btlMove_t *move, s32 angle, s32 r )
{
    move->pos.vx = move->from.vx + ( ( rcos( angle ) * r / 4096 ) << 8 );
    move->pos.vy = move->from.vy + ( ( rsin( angle ) * r / 4096 ) << 8 );
    move->pos.vz = move->from.vz;
    return move;
}

/*
================
Btl_AngleToPoint

The angle from (x0, y0) to (x1, y1), by catan (the form of 5BA18's Btl_AngleTo)
================
*/
s32 Btl_AngleToPoint( s32 x0, s32 y0, s32 x1, s32 y1 )
{
    s32 dx;
    s32 dy;

    dx = x1 - x0;
    dy = y1 - y0;
    if ( dx == 0 ) {
        return 0;
    }
    if ( dy == 0 ) {
        return dx > 0 ? 0x400 : -0x400;
    }
    if ( dy < 0 ) {
        dy = -dy;
        return catan( ( dy << 12 ) / dx ) & 0xFFF;
    }
    return catan( ( dx << 12 ) / dy ) & 0xFFF;
}

/*
================
Btl_Bezier

The quadratic Bezier of p0, p1 and p2 at t (0..512)
================
*/
s32 Btl_Bezier( s32 p0, s32 p1, s32 p2, s32 t )
{
    s32 u = 512 - t;
    s32 a;
    s32 b;
    s32 c;

    a = u * u * p0 / 0x40000;
    b = u * ( t << 1 ) * p1 / 0x40000;
    c = t * t * p2 / 0x40000;
    return a + b + c;
}

/*
================
Btl_StartPlainEffect

Starts a one-entry effect of kind 100 at pos, its timer set to time
================
*/
void Btl_StartPlainEffect( btlCtx_t *ctx, u8 arg1, s32 arg2, VECTOR pos, s32 time )
{
    btlEffectEntry_t entry;
    s32                     i;

    entry.flags = arg1;
    entry.unk_1 = arg2;
    entry.move.from = pos;
    i = Btl_StartUpperEffect( ctx, 100, 1, &entry );
    if ( i >= 0 ) {
        btlEffects[i].timer = time;
    }
}

/*
================
func_800A1C3C

func_80080F64 on target's group and slot (unk_2, unk_0), with the unit it comes from
================
*/
void func_800A1C3C( btlCtx_t *ctx, btlUnit_t *target, btlUnit_t *unit )
{
    func_80080F64( ctx, target->group, target->slot, unit );
}

/*
================
Btl_StartUpperEffect

Starts an effect of kind with the n entries: takes the first free one of the 32 effect records
(btlEffects), copies the entries in (marked in use, each with its place from Btl_FindFreeObjUp, its
move starting where it starts) and resets their models or objects (Btl_GetEntryObj); returns the
record's index, or -1 when none is free or Btl_FindFreeObjUp has no place
================
*/
s32 Btl_StartUpperEffect( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries )
{
    btlEffect_t             *rec = btlEffects;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     i;
    s32                     j;

    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->step != 0 ) {
            continue;
        }
        rec->kind = kind;
        rec->count = n;
        for ( j = 0, entry = rec->entries; j < rec->count; j++, entry++, entries++ ) {
            entry->flags = entries->flags | 0x1;
            entry->unk_1 = entries->unk_1;
            entry->unk_3 = entries->unk_3;
            if ( j != 0 ) {
                if ( ( entry->unk_2 = Btl_FindFreeObjUp( ctx, rec->entries[j - 1].unk_2 + 1, rec, j ) )
                     == 0xFF ) {
                    return -1;
                }
            } else {
                if ( ( entry->unk_2 = Btl_FindFreeObjUp( ctx, 0, rec, 0 ) ) == 0xFF ) {
                    return -1;
                }
            }
            entry->move = entries->move;
            entry->move.pos = entry->move.from;
        }
        for ( j = 0, entry = rec->entries; j < rec->count; j++, entry++ ) {
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->used = 1;
                model->flags &= ~0x1;
                model->flags &= ~0x4;
                Gfx_ResetView( &model->view );
            } else {
                obj->flags = 1;
                obj->anim.shown = 0;
                obj->anim.scale.vy = 0x1000;
                obj->anim.scale.vx = 0x1000;
            }
        }
        rec->step = 1;
        btlEffectsLeft++;
        return i;
    }
    return -1;
}

/*
================
Btl_RunUpperEffects

Runs the handler of each effect record in the list btlEffectList (up to 32, -1 ends) by its kind:
100..110 this unit's btlUpperEffectFns, from 200 on the battle overlay's table of its hundred, from
1500 btlOverlayEffectFns; kinds below 100 are 7762C's (Btl_RunEffects)
================
*/
// R36: falls off the end, as retail ($v0 is live at the exit), like 7762C's Btl_RunEffects
s32 Btl_RunUpperEffects( btlCtx_t *ctx )
{
    btlEffect_t         *rec;
    s32                 i;

    for ( i = 0; i < 32; i++ ) {
        if ( btlEffectList[i] == -1 ) {
            break;
        }
        rec = &btlEffects[btlEffectList[i]];
        if ( rec->kind >= 1500 ) {
            btlOverlayEffectFns[rec->kind - 1500]( ctx, rec );
        } else if ( rec->kind >= 1400 ) {
            D_80180CCC[rec->kind - 1400]( ctx, rec );
        } else if ( rec->kind >= 1300 ) {
            D_80182440[rec->kind - 1300]( ctx, rec );
        } else if ( rec->kind >= 1200 ) {
            D_8017DCE0[rec->kind - 1200]( ctx, rec );
        } else if ( rec->kind >= 1100 ) {
            D_80180B10[rec->kind - 1100]( ctx, rec );
        } else if ( rec->kind >= 1000 ) {
            D_80180B60[rec->kind - 1000]( ctx, rec );
        } else if ( rec->kind >= 900 ) {
            D_80180538[rec->kind - 900]( ctx, rec );
        } else if ( rec->kind >= 800 ) {
            D_80181474[rec->kind - 800]( ctx, rec );
        } else if ( rec->kind >= 700 ) {
            D_8017D708[rec->kind - 700]( ctx, rec );
        } else if ( rec->kind >= 600 ) {
            D_8017F6EC[rec->kind - 600]( ctx, rec );
        } else if ( rec->kind >= 500 ) {
            D_8017F974[rec->kind - 500]( ctx, rec );
        } else if ( rec->kind >= 400 ) {
            D_8017FCAC[rec->kind - 400]( ctx, rec );
        } else if ( rec->kind >= 300 ) {
            D_8017CA88[rec->kind - 300]( ctx, rec );
        } else if ( rec->kind >= 200 ) {
            D_8017DE40[rec->kind - 200]( ctx, rec );
        } else if ( rec->kind >= 100 ) {
            btlUpperEffectFns[rec->kind - 100]( ctx, rec );
        }
    }
}

/*
================
Btl_StartBurst

Starts count effects of kind 0x65, n entries each at unit (arg5 on every fourth below kind 16,
arg6 on the rest), four frames apart
================
*/
s32 Btl_StartBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5, s32 arg6 )
{
    btlEffectEntry_t entries[16];
    s32                     i;
    s32                     phase;
    s32                     k;
    btlEffect_t             *effect;

    for ( i = 0; i < n; i++ ) {
        phase = i;
        if ( arg2 < 16 ) {
            phase = i & 3;
        }
        entries[i].flags = 0;
        entries[i].unk_1 = phase == 0 ? arg5 : arg6;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        k = Btl_StartUpperEffect( ctx, 0x65, n, entries );
        if ( k >= 0 ) {
            effect = &btlEffects[k];
            effect->timer = i * 4;
            btlEffectArgs[k].unit = unit;
            btlEffectArgs[k].flags = arg2;
        }
    }
    return 0;
}

/*
================
Btl_StartFadingBurst

Starts count effects of kind 0x65 at unit, the first with n entries and each later one with
one less, five frames apart
================
*/
s32 Btl_StartFadingBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5 )
{
    btlEffectEntry_t entries[16];
    s32                     i;
    s32                     k;
    btlEffect_t             *effect;

    for ( i = 0; i < n; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = arg5;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        k = Btl_StartUpperEffect( ctx, 0x65, n - i, entries );
        if ( k >= 0 ) {
            effect = &btlEffects[k];
            effect->timer = i * 5;
            btlEffectArgs[k].unit = unit;
            btlEffectArgs[k].flags = arg2;
        }
    }
    return 0;
}

/*
================
Btl_StartModelBurst

Starts count effects of kind 0x66, n entries each at unit, five frames apart
================
*/
s32 Btl_StartModelBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n )
{
    btlEffectEntry_t entries[10];
    s32                     i;
    s32                     k;
    btlEffect_t             *effect;

    for ( i = 0; i < n; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x50;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.left = arg2;
    }
    for ( i = 0; i < count; i++ ) {
        k = Btl_StartUpperEffect( ctx, 0x66, n, entries );
        if ( k >= 0 ) {
            effect = &btlEffects[k];
            effect->timer = i * 5;
        }
    }
    return 0;
}

/*
================
Btl_StartScatteredBurst

Starts count effects of kind 0x65, n entries each, scattered at random around unit's start
position plus slot 3 of the battle file's first group (by the size of the unit's
func_80071B0C, and up by its func_80071AF4 over 4); entries alternate arg6 and arg5. With one
started, sound 9 (Snd_Play)
================
*/
s32 Btl_StartScatteredBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5, s32 arg6 )
{
    btlEffectEntry_t entries[16];
    UnkFileSlot_800D2FB0    *slot = &btlFile->unk_2C[0].unk_8C[3];
    s32                     size;
    s32                     depth;
    s32                     i;
    s32                     k;
    btlEffect_t             *effect;
    s32                     sound = -1;

    size = func_80071B0C( func_80071B00( unit ) );
    depth = func_80071AF4( unit ) / 4;
    for ( i = 0; i < n; i++ ) {
        entries[i].flags = 0;
        if ( i & 1 ) {
            entries[i].unk_1 = arg5;
        } else {
            entries[i].unk_1 = arg6;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.from.vx = ( unit->home.vx + slot->unk_4 ) << 8;
        entries[i].move.from.vy = ( unit->home.vy + slot->unk_8 ) << 8;
        entries[i].move.from.vz = ( unit->home.vz + slot->unk_C ) << 8;
        entries[i].move.from.vx += rand() % size - size / 2;
        entries[i].move.from.vz += rand() % size - size / 2;
        entries[i].move.from.vy -= rand() % depth;
    }
    for ( i = 0; i < count; i++ ) {
        k = Btl_StartUpperEffect( ctx, 0x65, n, entries );
        if ( k >= 0 ) {
            effect = &btlEffects[k];
            effect->timer = i * 4;
            btlEffectArgs[k].unit = unit;
            btlEffectArgs[k].flags = arg2;
            sound = 9;
        }
    }
    if ( sound >= 0 ) {
        Snd_Play( 9 );     // the constant: retail loads 9 here, not sound
    }
    return 0;
}

/*
================
func_800A287C
================
*/
void func_800A287C( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, unit, 0, 2, 7, 0x51, 0x50 );
}

/*
================
func_800A28E0
================
*/
void func_800A28E0( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 0x34 );
    Btl_StartBurst( ctx, unit, 1, 2, 7, 0x6B, 0x24 );
    Btl_StartFadingBurst( ctx, unit, 1, 1, 10, 0x50 );
}

/*
================
func_800A2968
================
*/
void func_800A2968( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 0x34 );
    Btl_StartBurst( ctx, unit, 2, 2, 7, 0x52, 0x27 );
    Btl_StartFadingBurst( ctx, unit, 2, 2, 7, 0x50 );
}

/*
================
func_800A29F4

Starts a one-entry effect of kind 100 above unit, for 30 frames

R36: falls off the end, like retail
================
*/
s32 func_800A29F4( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entry;
    s32                     i;
    btlEffect_t             *effect;

    entry.flags = 0;
    entry.unk_1 = 0x12;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vy -= 0x1800 + func_80071AF4( unit );
    i = Btl_StartUpperEffect( ctx, 100, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 30;
    }
}

/*
================
Btl_StartRing

Starts a one-entry effect of kind 0x68 at unit
================
*/
s32 Btl_StartRing( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 time )
{
    btlEffectEntry_t entry;
    s32                     i;
    btlEffect_t             *effect;

    entry.flags = 4;
    entry.unk_1 = arg2;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.left = 0;
    i = Btl_StartUpperEffect( ctx, 0x68, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = time;
        effect->entries[0].move.to.vz = func_80071B0C( func_80071B00( unit ) ) / 256;
    }
    return 0;
}

/*
================
func_800A2BBC
================
*/
void func_800A2BBC( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 0x27 );
    Btl_StartRing( ctx, unit, 0x48, 0x49 );
}

/*
================
func_800A2C08
================
*/
void func_800A2C08( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 0x27 );
    Btl_StartRing( ctx, unit, 0x4A, 0x4B );
}

/*
================
func_800A2C54

Empty
================
*/
void func_800A2C54( void )
{
}

/*
================
Btl_StartSpiral

Starts a one-entry effect of kind 0x67 at unit's top
================
*/
s32 Btl_StartSpiral( btlCtx_t *ctx, btlUnit_t *unit, s32 id )
{
    btlEffectEntry_t entry;
    // decision B2: cdef06 func_8017C000 is the same template (entries at the unit's top, then
    // the record's timer and func_80071AE8 / 256)
    // R36: declared, unused; cdef06 func_8017C000 uses its entries[1] at sp+0x50
    btlEffectEntry_t next;
    s32                     i;
    btlEffect_t             *effect;

    Snd_Play( 0x31 );
    entry.flags = 4;
    entry.unk_1 = 0x3B;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vy -= func_80071AF4( unit );
    entry.move.left = 0;
    i = Btl_StartUpperEffect( ctx, 0x67, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 60;
        effect->entries[0].move.to.vz = func_80071AE8( unit ) / 256;
    }
    return 0;
}

/*
================
func_800A2D5C
================
*/
void func_800A2D5C( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_StartBurst( ctx, unit, 0x11, 1, 8, 10, 60 );
}

/*
================
Btl_StartElementBurst

Btl_StartModelBurst with the elementBurstFrames entry of the lowest bit set in bits

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 Btl_StartElementBurst( btlCtx_t *ctx, btlUnit_t *unit, u8 bits )
{
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        if ( ( bits >> i ) & 1 ) {
            break;
        }
    }
    if ( i < 8 ) {
        Btl_StartModelBurst( ctx, unit, elementBurstFrames[i], 2, 10 );
    }
}

/*
================
func_800A2E04
================
*/
void func_800A2E04( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_StartBurst( ctx, unit, 0x11, 1, 10, 11, 60 );
    Btl_StartFadingBurst( ctx, unit, 0x12, 1, 10, 0x50 );
}

/*
================
func_800A2E80

Starts a one-entry effect of kind 100 at unit, for 0x7D00 frames

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 func_800A2E80( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entry;
    s32                     i;
    btlEffect_t             *effect;

    entry.flags = 8;
    entry.unk_1 = 12;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    i = Btl_StartUpperEffect( ctx, 100, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 0x7D00;
    }
}

/*
================
Btl_StartAbsorbEffect

Starts an effect of kind 0x69 with 16 entries at target, the first nearer
================
*/
s32 Btl_StartAbsorbEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    s32                     i;
    btlEffect_t             *effect;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = i == 0 ? 0x55 : 0x56;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        entries[i].move.from.vz += i == 0 ? 0x8000 : 0xA000;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
    }
    i = Btl_StartUpperEffect( ctx, 0x69, 16, entries );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 16;
        btlEffectArgs[i].unit = target;
    }
    return 0;
}

/*
================
Btl_StartReflectEffect

Starts a three-entry effect of kind 0x6B at target: its centre, above and below
================
*/
s32 Btl_StartReflectEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[3];
    s32                     i;

    for ( i = 0; i < 3; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = i != 0 ? 0x40 : 0x41;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        switch ( i ) {
        case 1:
            entries[1].move.from.vy -= 0x2800;
            break;
        case 2:
            entries[2].move.from.vy += 0x2800;
            break;
        }
    }
    Btl_StartUpperEffect( ctx, 0x6B, 3, entries );
    return 0;
}

/*
================
Btl_StartAwakenEffect

Starts two effects of kind 0x6A: one entry high above, then five

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 Btl_StartAwakenEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffectEntry_t entries[5];
    s32                     i;
    s32                     k;
    btlEffect_t             *effect;

    entry.flags = 2;
    entry.unk_1 = 0x52;
    entry.move.from.vz = 0;
    entry.move.from.vx = 0;
    entry.move.from.vy = -0x20000;
    k = Btl_StartUpperEffect( ctx, 0x6A, 1, &entry );
    if ( k >= 0 ) {
        effect = &btlEffects[k];
        effect->timer = 60;
    }
    for ( i = 0; i < 5; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = i + 0x43;
        entries[i].unk_3 = 0;
        entries[i].move.from.vz = 0;
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = entry.move.from.vy;
        entries[i].move.left = rand() & 3;
    }
    k = Btl_StartUpperEffect( ctx, 0x6A, 5, entries );
    if ( k >= 0 ) {
        effect = &btlEffects[k];
        effect->timer = 60;
        effect->entries[0].move.to.vz = 0x30;
    }
}

/*
================
func_800A32A4

Starts a one-entry effect of kind 0x6D from unit to target, at ground level

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 func_800A32A4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32                     i;
    btlEffect_t             *effect;

    entry.flags = 4;
    entry.unk_1 = 0x68;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.from.vy = 0;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    entry.move.to.vy = 0;
    i = Btl_StartUpperEffect( ctx, 0x6D, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 0;
        btlEffectArgs[i].unit = unit;
        btlEffectArgs[i].target = target;
    }
}

/*
================
Btl_StartDummyDollEffect

Starts a one-entry effect of kind 0x6C above target, for 12 frames, from unit
================
*/
s32 Btl_StartDummyDollEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32                     i;
    btlEffect_t             *effect;

    entry.flags = 2;
    entry.unk_1 = 0x42;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy -= 0x1400;
    i = Btl_StartUpperEffect( ctx, 0x6C, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 12;
        btlEffectArgs[i].unit = unit;
        btlEffectArgs[i].target = target;
    }
    return 0;
}

/*
================
func_800A34B0
================
*/
void func_800A34B0( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, unit, 0, 1, 16, 0x8D, 0x84 );
}

/*
================
Btl_StartFadeOut

Starts a one-entry effect of kind 0x6E from unit to target, at ground level

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 Btl_StartFadeOut( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32                     i;
    btlEffect_t             *effect;

    entry.flags = 4;
    entry.unk_1 = 0x68;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.from.vy = 0;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    entry.move.to.vy = 0;
    i = Btl_StartUpperEffect( ctx, 0x6E, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 0;
        btlEffectArgs[i].unit = unit;
        btlEffectArgs[i].target = target;
    }
}

/*
================
Btl_EffectPlain

The handler of the effects of kind 100: on its first step it shows each entry in use; then it
counts the timer down and frees the entries whose objects are done, ending the effect when none
is left
================
*/
void Btl_EffectPlain( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     i;
    s32                     live;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
            } else {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
    } else {
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( model->used ) {
                    if ( rec->timer <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            } else if ( obj->flags ) {
                if ( rec->timer <= 0 || !obj->anim.shown ) {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                } else {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/*
================
Btl_ScatterEntry

Places an entry at pos, moved by a random step of up to 31 << 8 per axis times spread; its
second point is a further step of 4 (or 0/1 by spread) times that
================
*/
void Btl_ScatterEntry( btlEffectEntry_t *entry, VECTOR pos, s32 far, s32 spread )
{
    s32 scale = 4;
    s32 r;
    s32 m;
    s32 d;

    if ( far == 0 ) {
        scale = spread != 0;
    }
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vx = entry->move.pos.vx = pos.vx + d * spread;
    entry->move.to.vx = entry->move.pos.vx + d * scale;
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vy = entry->move.pos.vy = pos.vy + d * spread;
    entry->move.to.vy = entry->move.pos.vy + d * scale;
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vz = entry->move.pos.vz = pos.vz + d * spread;
    entry->move.to.vz = entry->move.pos.vz + d * scale;
}

/*
================
Btl_EffectBurst

The handler of the effects of kind 101: after the timer, on its first step it shows each entry
around the first entry's start (Btl_ScatterEntry; by fours when the record's btlEffectArgs word
unk_8 is below 16), the models at three times their size with a random frame, each starting
one frame after the one before; with unk_8 2 the unit's object takes Btl_SetObjPlainLight. Then it turns
the models (the faster the less time is left), shrinks them and moves the entries, freeing the
done ones; below 16 it also shrinks the unit's object back
================
*/
void Btl_EffectBurst( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlObj_t                *unitObj;
    VECTOR                  pos;
    s32                     arg;
    s32                     phase;
    s32                     done;
    s32                     i;
    s32                     live;
    s32                     frame;

    arg = btlEffectArgs[rec - btlEffects].flags;
    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.from;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            phase = i;
            if ( arg < 16 ) {
                phase = i & 3;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags &= ~0x1;
                model->flags |= 0x4;
                frame = rand() % 7;
                model->unk_2 = frame;
                model->view.scale.vz = model->view.scale.vy = model->view.scale.vx = 0x3000;
                Btl_ScatterEntry( entry, pos, i, arg < 16 );
                entry->move.ease = i + 1;
                entry->move.frames = 20;
                entry->move.left = 20;
                Btl_PlaceView( &entry->move, &model->view );
                rec->timer = 20;
            } else {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 0 );
                Btl_ScatterEntry( entry, pos, phase, arg < 16 );
                entry->move.ease = i + 1;
                entry->move.left = entry->move.frames = phase ? 16 : 8;
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
        if ( arg == 2 ) {
            // RULE-EXCEPTION: R25, a callee without a parameter list (5BA18.h)
            Btl_SetObjPlainLight( Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].unit ) );
        }
        return;
    }
    live = 0;
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
            model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            if ( model->view.scale.vx != 0 ) {
                model->view.scale.vx -= 0x200;
                model->view.scale.vy -= 0x200;
                model->view.scale.vz -= 0x200;
            }
            if ( entry->move.ease != 0 ) {
                if ( --entry->move.ease == 0 ) {
                    model->flags |= 0x1;
                }
                live++;
            } else {
                done = Btl_StepMove( &entry->move );
                Btl_PlaceView( &entry->move, &model->view );
                if ( model->used ) {
                    if ( done ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                }
            }
        } else if ( entry->move.ease != 0 ) {
            if ( --entry->move.ease == 0 ) {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
            }
            live++;
        } else {
            Btl_StepMove( &entry->move );
            Btl_PlaceView( &entry->move, &obj->view );
            if ( obj->flags ) {
                if ( !obj->anim.shown ) {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                } else {
                    live++;
                }
            }
        }
    }
    if ( arg < 16 ) {
        // RULE-EXCEPTION: R25, a callee without a parameter list (5BA18.h)
        unitObj = Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].unit );
        if ( unitObj->view.scale.vx > 0 ) {
            live++;
            if ( ( unitObj->view.scale.vy -= 0x80 ) <= 0 ) {
                unitObj->view.scale.vy = 0;
                unitObj->view.scale.vx -= 0x100;
                if ( ( unitObj->view.scale.vz -= 0x100 ) <= 0 ) {
                    live--;
                    unitObj->view.scale.vz = 0;
                    unitObj->view.scale.vx = 0;
                }
            }
        }
    }
    if ( !live ) {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
Btl_EffectModelBurst

The handler of the effects of kind 102: after the timer, on its first step it shows each entry's
model at three times its size, turned at random, and places it around the first entry's end
(Btl_ScatterEntry), each 20 frames long; then it turns the models a little more each frame (the
faster the less time is left), shrinks them and moves them, freeing them at the end
================
*/
void Btl_EffectModelBurst( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
                continue;
            }
            Btl_SetModel( entry->unk_2, entry->unk_1 );
            model->flags |= 0x1;
            if ( entry->move.left >= 0 ) {
                model->flags |= 0x4;
                model->unk_2 = entry->move.left;
            }
            model->view.scale.vz = model->view.scale.vy = model->view.scale.vx = 0x3000;
            model->view.rot.vx = model->view.rot.vy = model->view.rot.vz = rand() & 0xFFF;
            Btl_ScatterEntry( entry, pos, i, 1 );
            entry->move.frames = 20;
            entry->move.left = 20;
            Btl_PlaceView( &entry->move, &model->view );
            rec->timer = 20;
        }
        return;
    }
    live = 0;
    if ( rec->timer < 0x7D00 ) {
        rec->timer--;
    }
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
            continue;
        }
        model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.scale.vx -= 0x266;
        model->view.scale.vy -= 0x266;
        model->view.scale.vz -= 0x266;
        Btl_StepMove( &entry->move );
        Btl_PlaceView( &entry->move, &model->view );
        if ( model->used ) {
            if ( rec->timer <= 0 ) {
                entry->flags &= ~0x1;
                model->used = 0;
            } else {
                live++;
            }
        }
    }
    if ( !live ) {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
Btl_EffectSpiral

The handler of the effects of kind 103: from timer 60 down it waits, then shows the entries
32 frames long, the models stretched in y and the objects on a circle around the first entry
(Btl_CircleMoveXZ), evenly spaced; then it spins the models, and the objects circle inwards and
rise, with a trail of Btl_StartPlainEffect, freeing them at the centre

The unused 0x40 bytes at sp+0x20 are a declared entry (decision B2: its twin Btl_EffectAwaken
fills one at sp+0x10, the same slot among its locals)
================
*/
void Btl_EffectSpiral( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10, the same slot among its locals
    btlEffectEntry_t spawn;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     step;
    s32                     angle;
    s32                     i;
    s32                     live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 60 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                model->view.scale.vy = 0x800;
                move = &entry->move;
                move->to.vy = 0;
                move->frames = 32;
                move->left = 32;
                move->from.vx = move->pos.vx;
                move->to.vx = move->pos.vx;
                move->from.vy = move->pos.vy;
                move->from.vz = move->pos.vz;
                move->to.vz = move->pos.vz;
                Btl_PlaceView( move, &model->view );
                rec->timer = 32;
            } else {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
            }
        }
        return;
    }
    rand();
    live = 0;
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
            rec->timer--;
            Btl_StepMove( &entry->move );
            model->view.rot.vy += 0x100;
            Btl_PlaceView( &entry->move, &model->view );
            if ( model->used ) {
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                } else {
                    live++;
                }
            }
        } else {
            obj = &btlAnimObjs[entry->unk_2];
            if ( obj->anim.shown && obj->flags ) {
                move = &entry->move;
                move->pos.vy -= 0x100;
                move->to.vy += 0x100;
                move->to.vz -= 2;
                if ( move->to.vz > 0 ) {
                    live++;
                    Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                    Btl_StartPlainEffect( ctx, 0, rec->timer, move->pos, 0x7D00 );
                } else {
                    move->to.vz = 0;
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                }
            }
        }
    }
    if ( !live ) {
        rec->step = 0;
        btlEffectsLeft--;
        Btl_FreeEffectObjs( rec );
    }
}

/*
================
Btl_EffectRing

Effect handler: step 1 shows the entries' objects (kind unk_1, 1) on a circle around the first
entry (Btl_CircleMoveXZ), evenly spaced from a quarter turn, and sets the colours; later steps turn
each shown object further round, with a trail of Btl_StartPlainEffect (kind unk_6), until it has gone
once round; when none is left the record ends, takes one from btlEffectsLeft, is freed
(Btl_FreeEffectObjs) and the colours go back. While the record runs, the camera looks at the first
entry's place
================
*/
void Btl_EffectRing( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10, the same slot among its locals
    btlEffectEntry_t spawn;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     step;
    s32                     angle;
    s32                     i;
    s32                     live;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0x400;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
            }
        }
        D_800D2B20.r = D_800D2B20.g = D_800D2B20.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_800D2B20.r, D_800D2B20.g, D_800D2B20.b, 0, 0, 4 );
        Btl_StopLight( ctx );
    } else {
        rand();
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                obj = &btlAnimObjs[entry->unk_2];
                if ( obj->anim.shown ) {
                    move = &entry->move;
                    move->to.vy += 0x100;
                    if ( move->to.vy < 0x1400 ) {
                        live++;
                        Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                       &obj->view );
                        Btl_StartPlainEffect( ctx, 0, rec->timer, move->pos, 0x7D00 );
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}

/*
================
Btl_EffectAbsorb

Effect handler: shows the model of each entry in use, turned half a turn about y, in the record's
colour: the first at its place on the ground, the others hidden and scattered at random around
it (x -0x40..0x3F, y up to 0x3F higher, z 0..0x7F, in << 9 units) with a delay of their index and
4..11 << 10 frames. Then each model waits out its delay and shows; all but the first fall by
unk_4.unk_4 a frame; the colours fade by the record's step unk_6: up to 0x80 (step 2), then,
with the step negated, down to 0 (step 3), when the record ends and takes one from btlEffectsLeft.
The template of cdgd06 func_8017D0B4
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectAbsorb( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                move = &entry->move;
                if ( i != 0 ) {
                    model->flags &= ~0x1;
                    move->pos.vx += ( ( rand() & 0x7F ) - 0x40 ) << 9;
                    move->pos.vy -= ( rand() & 0x3F ) << 9;
                    move->pos.vz += ( rand() & 0x7F ) << 9;
                    move->left = ( ( rand() & 7 ) + 4 ) << 10;
                    move->frames = i;
                } else {
                    model->flags |= 0x1;
                    move->pos.vy = 0;
                    move->frames = 0;
                }
                Btl_PlaceView( move, &model->view );
                model->view.rot.vy += 0x800;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->timer;
                model->flags |= 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        move->pos.vz -= move->left;
                        Btl_PlaceView( move, &model->view );
                    }
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->timer;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->timer;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->timer;
                    }
                    model->flags |= 0x8;
                    if ( rec->step == 2 ) {
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                        } else {
                            live++;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
                rec->timer *= -1;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/*
================
Btl_EffectAwaken

Effect handler (byte twin of cdef11 func_8017CA8C). Step 1: the record moves on; an entry with
a model shows it (Btl_SetModel, flag 0x1) at its place, one with an object shows it (kind
unk_1, 0) on a circle around its place at angle i * 0x1000 / n - 0xA66 and the first entry's
radius (Btl_CircleMoveXY). Step 2: the timer counts down (below 0x7D00); each entry falls by 0x4000
a frame down to height -0x1400. Once it is down, a model shakes by up to 7 units on each axis and
an object plays (anim.shown). When the timer runs out each model is dropped and leaves effect
0x64 (one entry of kind 0x42 at its place), each object is dropped; until then the objects
move round their circle, their scale flickering between 0x2000 and 0x1000 every two frames. The
record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectAwaken( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t spawn;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     ground;
    s32                     x;
    s32                     y;
    s32                     z;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    move = &entry->move;
                    Btl_PlaceView( move, &model->view );
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 0 );
                    move = &entry->move;
                    move->to.vy = angle - 0xA66;
                    move->to.vz = rec->entries[0].move.to.vz;
                    Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                }
            }
        }
    } else {
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            // RULE-EXCEPTION: R30, one local for the ground height and the "still falling" test:
            // retail keeps -0x1400 in $s3, stores it, and clears that register on landing; a
            // separate flag puts 0 / 1 there and the height in another register
            ground = -0x1400;
            move = &entry->move;
            if ( move->from.vy >= ground ) {
                move->from.vy = ground;
                ground = 0;
            } else {
                move->from.vy += 0x4000;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( !model->used ) {
                    continue;
                }
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                    spawn.flags = 0;
                    spawn.unk_1 = 0x42;
                    spawn.move.from = move->pos;
                    Btl_StartUpperEffect( ctx, 0x64, 1, &spawn );
                } else {
                    x = move->from.vx;
                    if ( !ground ) {
                        x += ( rand() & 7 ) << 8;
                    }
                    move->pos.vx = x;
                    y = move->from.vy;
                    if ( !ground ) {
                        y += ( rand() & 7 ) << 8;
                    }
                    move->pos.vy = y;
                    z = move->from.vz;
                    if ( !ground ) {
                        z += ( rand() & 7 ) << 8;
                    }
                    move->pos.vz = z;
                    Btl_PlaceView( move, &model->view );
                    live++;
                }
            } else {
                if ( !ground ) {
                    obj->anim.shown = 1;
                }
                if ( !obj->flags ) {
                    continue;
                }
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                } else {
                    Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                    move->left++;
                    if ( move->left & 2 ) {
                        obj->anim.scale.vx = obj->anim.scale.vy = 0x2000;
                    } else {
                        obj->anim.scale.vx = obj->anim.scale.vy = 0x1000;
                    }
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/*
================
Btl_EffectReflect

The handler of the effects of kind 108: step 1 sets up each entry's model, step 2 shows them
flat and bright (the third one turned), step 3 turns the second and third ones opposite ways and
grows them to full height, step 4 (after the timer 60) shrinks the first one back and fades the
others out, ending the effect when none is left

================
*/
void Btl_EffectReflect( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t spawn;             // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
            }
        }
        break;
    case 2:
        entry = rec->entries;
        // R36: dead here; the head of steps 3 and 4, where live counts (decision O). US and EU
        // (make eucheck) are exact with it; without it US has a fifth dead-pseudo slot (0x98)
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->flags |= 0x1;
                model->view.scale.vy = 0;
                if ( i == 2 ) {
                    model->view.rot.vx = 0x800;
                }
                Btl_PlaceView( &entry->move, &model->view );
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                model->flags |= 0x8;
            }
        }
        rec->step++;
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                switch ( i ) {
                case 1:
                    model->view.rot.vy -= 0x40;
                    break;
                case 2:
                    model->view.rot.vy += 0x40;
                    break;
                }
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vy += 0x80;
                if ( model->view.scale.vy < 0x1000 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->timer = 60;
            rec->step++;
        }
        break;
    case 4:
        entry = rec->entries;
        live = 0;
        rec->timer--;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) || !Btl_GetEntryObj( entry, &model, &obj ) ) {
                continue;
            }
            switch ( i ) {
            case 1:
                model->view.rot.vy -= 0x40;
                break;
            case 2:
                model->view.rot.vy += 0x40;
                break;
            }
            Btl_PlaceView( &entry->move, &model->view );
            if ( !model->used ) {
                continue;
            }
            if ( i == 0 ) {
                model->view.scale.vy -= 0x80;
                if ( model->view.scale.vy > 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            } else {
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] -= 8;
                }
                if ( model->unk_6C[1] ) {
                    model->unk_6C[1] -= 8;
                }
                if ( model->unk_6C[2] ) {
                    model->unk_6C[2] -= 8;
                }
                model->flags |= 0x8;
                if ( model->unk_6C[0] ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
Btl_EffectDummyDoll

Effect handler: shows the model of each entry in use (Btl_SetModel, flags 0x1, 0x4 and 0x8,
colour slot 2) at its place at scale (0x1800, 0x1000, 0x1800), turned half a turn about y, in
the record's colour; then fades the colours by the record's step unk_6: up to 0x80 (step 2),
then, with the step negated, down to 0 (step 3), when the record ends, takes one from
btlEffectsLeft and, without a unit of its own, hits the record's target (Btl_StartModelBurst)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectDummyDoll( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0x1800;
                model->view.scale.vy = 0x1000;
                model->view.rot.vy += 0x800;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->timer;
                model->unk_2 = 2;
                model->flags |= 0x4 | 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                // R36: dead here, left from the template (Btl_EffectAbsorb's steps 2 and 3 start
                // the same way); as a second set of move it keeps &entry->unk_4 out of a loop
                // register of its own in step 1 (US and EU exact only with it)
                move = &entry->move;
                if ( model->unk_6C[0] != 0 ) {
                    model->unk_6C[0] += rec->timer;
                }
                if ( model->unk_6C[1] != 0 ) {
                    model->unk_6C[1] += rec->timer;
                }
                if ( model->unk_6C[2] != 0 ) {
                    model->unk_6C[2] += rec->timer;
                }
                model->flags |= 0x8;
                if ( rec->step == 2 ) {
                    if ( model->unk_6C[0] >= 0x80 ) {
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                    } else {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    if ( model->unk_6C[0] == 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
                rec->timer *= -1;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
                if ( btlEffectArgs[rec - btlEffects].unit == NULL ) {
                    Btl_StartModelBurst( ctx, btlEffectArgs[rec - btlEffects].target, 2, 2, 10 );
                }
            }
        }
        break;
    }
}

/*
================
func_800A5AC4

Effect handler, as cdef05's func_8017E8B0: plays sound 0xF every third frame. Step 1: the
record moves on and each entry with an object shows it (kind unk_1, 1) as a 32-frame move; the
colour D_800D2B20 starts at 0x20. Step 2: each object steps and places its move, shows
Btl_StartPlainEffect's kind 0, 0x67 at its place every other frame, and when its frames run out plays
sound 9 and hits the record's target (Btl_StartBurst, func_800A1C3C); when none is left the
record ends, takes one from btlEffectsLeft, is freed (Btl_FreeEffectObjs) and the colours go back. After
either step, while the record runs, the camera looks at the first entry's place
================
*/
void func_800A5AC4( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdgd13 func_8017D444 uses it at sp+0x20
    VECTOR                  pos;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    if ( rec->timer % 3 == 0 ) {
        Snd_Play( 0xF );
    }
    rec->timer++;
    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                Btl_PlaceView( move, &obj->view );
                move->left = 26;
                move->frames = 32;
            }
        }
        D_800D2B20.r = D_800D2B20.g = D_800D2B20.b = 0x20;
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_800D2B20.r, D_800D2B20.g, D_800D2B20.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( !( move->left & 1 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x67, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    Snd_Play( 9 );
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 3, 4, 0x68, 0x68 );
                    func_800A1C3C( ctx, btlEffectArgs[rec - btlEffects].target,
                                   btlEffectArgs[rec - btlEffects].unit );
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            Btl_ReturnFieldColor( ctx, 0x20 );
            return;
        }
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    }
}

/*
================
Btl_EffectFadeOut

Effect handler that fades the target unit's two CLUT rows (D_800C8DEC's place, down by the
unit's unk_0) through the buffer at 0x8017C000 (rows 0 and 1 saved, rows 2 and 3 the work
rows). Step 1 saves the rows (StoreImage). Step 2 moves each colour's r, g and b by the timer
(unk_6, +2 a frame) toward 0x1F minus itself until 0x20, with Btl_StartScatteredBurst every 8. Step 3
fades the complement to black by half the timer (+1 a frame); past 0x3D the record ends, takes
one from btlEffectsLeft, fades the screen (func_8002DC34) and clears the unit's scale. The
template of cdef05 func_8018087C
================
*/
// R36: no return value; falls off the end as retail does (implicit int: $v0 is live at the exit,
// so retail leaves case 3's row-loop branch slot empty and moves case 2's back jump, EU the same)
s32 Btl_EffectFadeOut( btlCtx_t *ctx, btlEffect_t *rec )
{
    UnkArea_80069CE0 area;
    UnkArea_80069CE0 *pa;
    RECT             rect;
    btlUnit_t *unit;
    btlObj_t         *obj;
    u16              *buf = (u16 *)0x8017C000;
    u16              *src;
    u16              *dst;
    s32              i;
    s32              j;
    s32              r;
    s32              g;
    s32              b;
    s32              tr;
    s32              tg;
    s32              tb;

    area = D_800C8DEC;
    pa = &area;
    DrawSync( 0 );
    unit = btlEffectArgs[rec - btlEffects].target;
    pa->unk_6 += unit->slot;
    switch ( rec->step ) {
    case 1:
        i = 0;
        rec->step++;
        rec->timer = 0;
        for ( ; i < 2; i++ ) {
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            StoreImage( &rect, (u_long *)( buf + i * 0x100 ) );
            DrawSync( 0 );
            pa->unk_6 += 2;
        }
        break;
    case 2:
        if ( !( rec->timer & 7 ) ) {
            Btl_StartScatteredBurst( ctx, unit, 0x10, 1, 8, 0x84, 0x84 );
        }
        rec->timer += 2;
        if ( rec->timer > 0x20 ) {
            rec->timer = 0;
            rec->step++;
            break;
        }
        for ( i = 0; i < 2; i++ ) {
            src = buf + i * 0x100;
            dst = buf + ( i + 2 ) * 0x100;
            for ( j = 0; j < 0x100; j++ ) {
                r = *src & 0x1F;
                g = ( *src >> 5 ) & 0x1F;
                b = ( *src >> 10 ) & 0x1F;
                tr = 0x1F - r;
                tg = 0x1F - g;
                tb = 0x1F - b;
                if ( tr < r ) {
                    r -= rec->timer;
                    if ( r < tr ) {
                        r = tr;
                    }
                }
                if ( r < tr ) {
                    r += rec->timer;
                    if ( r > tr ) {
                        r = tr;
                    }
                }
                if ( tg < g ) {
                    g -= rec->timer;
                    if ( g < tg ) {
                        g = tg;
                    }
                }
                if ( g < tg ) {
                    g += rec->timer;
                    if ( g > tg ) {
                        g = tg;
                    }
                }
                if ( tb < b ) {
                    b -= rec->timer;
                    if ( b < tb ) {
                        b = tb;
                    }
                }
                if ( b < tb ) {
                    b += rec->timer;
                    if ( b > tb ) {
                        b = tb;
                    }
                }
                *dst++ = r | ( g << 5 ) | ( b << 10 ) | ( *src++ & 0x8000 );
            }
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            LoadImage( &rect, (u_long *)( buf + ( i + 2 ) * 0x100 ) );
            DrawSync( 0 );
            pa->unk_6 += 2;
        }
        break;
    case 3:
        if ( !( rec->timer & 7 ) ) {
            Btl_StartScatteredBurst( ctx, unit, 0x10, 1, 8, 0x84, 0x87 );
        }
        rec->timer++;
        if ( ( rec->timer >> 1 ) > 0x1E ) {
            rec->step = 0;
            btlEffectsLeft--;
            func_8002DC34( 0x64, 0x64, 0x64, 0, 0, 0, 1, -1 );
            obj = Btl_GetUnitObj( unit );
            obj->view.scale.vx = obj->view.scale.vy = obj->view.scale.vz = 0;
            break;
        }
        for ( i = 0; i < 2; i++ ) {
            src = buf + i * 0x100;
            dst = buf + ( i + 2 ) * 0x100;
            for ( j = 0; j < 0x100; j++ ) {
                r = 0x1F - ( *src & 0x1F );
                g = 0x1F - ( ( *src >> 5 ) & 0x1F );
                b = 0x1F - ( ( *src >> 10 ) & 0x1F );
                tr = 0;
                tg = 0;
                tb = 0;
                if ( tr < r ) {
                    r -= rec->timer >> 1;
                    // the targets are 0 here; retail's clamp tests r against 0, not tr (the
                    // test after it keeps its own branch target, so the two tests differ)
                    if ( r < 0 ) {
                        r = 0;
                    }
                }
                if ( r < tr ) {
                    r += rec->timer >> 1;
                    if ( r > tr ) {
                        r = tr;
                    }
                }
                if ( tg < g ) {
                    g -= rec->timer >> 1;
                    if ( g < tg ) {
                        g = tg;
                    }
                }
                if ( g < tg ) {
                    g += rec->timer >> 1;
                    if ( g > tg ) {
                        g = tg;
                    }
                }
                if ( tb < b ) {
                    b -= rec->timer >> 1;
                    if ( b < tb ) {
                        b = tb;
                    }
                }
                if ( b < tb ) {
                    b += rec->timer >> 1;
                    if ( b > tb ) {
                        b = tb;
                    }
                }
                *dst = r | ( g << 5 ) | ( b << 10 );
                src++;
                dst++;
            }
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            LoadImage( &rect, (u_long *)( buf + ( i + 2 ) * 0x100 ) );
            DrawSync( 0 );
            pa->unk_6 += 2;
        }
        break;
    }
}

/*
================
Menu_GetScreenImage

Entry i of the buffer func_80025208 keeps for -3: a table of the menus' images, LZSS data
(Sys_LzLoadImage) or raw (LoadImage)
================
*/
void *Menu_GetScreenImage( s32 i )
{
    void **table = func_80025208( -3 );

    return table[i];
}

/*
================
Menu_InitScreens

Sets up the menu block: its panels (Menu_AddPanel) and those of 966F8 and 97C70, the file and
card of the load and save menus, the colour square D_8011FAA8 and the outlines D_80113630 of
both frames; the menu stack starts empty
================
*/
void Menu_InitScreens( void )
{
    POLY_G4     *poly;
    s32         i;
    s32         j;

    Menu_AddPanel( &D_800E0560, 0, &D_800D28F4, 0 );
    Menu_AddPanel( &D_80104420, 0, &D_800D28FC, 0 );
    Menu_AddPanel( &D_80104440, 0, &D_800D2904, 0 );
    Menu_AddPanel( &D_8012F2A8, 0, &D_800D290C, PANELF_NO_BODY );
    func_800A792C();
    func_800A8890();
    Menu_AddPanel( &D_8012DB20, 0, &D_800D28DC, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_AddPanel( &D_8012DB78, 0, &D_800D28E4, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_AddPanel( &D_8012DB90, 0, &D_800D28EC,
                   PANELF_NO_SHADOW | PANELF_INSTANT | PANELF_STYLE( 1 ) );
    Menu_AddPanel( &D_800DFE48, 0, &D_800D2914, PANELF_INSTANT );
    Menu_AddPanel( &D_800DFE60, 0, &D_800D291C, PANELF_INSTANT );
    Menu_AddPanel( &D_800DFE80, 0, &D_800D2924, PANELF_INSTANT );
    for ( i = 0; i < 3; i++ ) {
        Menu_AddPanel( &D_80114DF0[i], 0, &D_800CAC6C[i], PANELF_INSTANT );
    }
    saveSlot = 0;
    saveCard = 0;
    for ( i = 0; i < 2; i++ ) {
        poly = &D_8011FAA8[i];
        SetPolyG4( poly );
        setRGB0( poly, 0xFF, 0xFF, 0xFF );
        setRGB1( poly, 0, 0, 0xFF );
        setRGB2( poly, 0, 0xFF, 0 );
        setRGB3( poly, 0xFF, 0, 0 );
        for ( j = 0; j < 2; j++ ) {
            setLineF5( &D_80113630[i][j] );
        }
    }
    func_800AEC44();
    screenDepth = 0;
    D_800D2B28 = 0;
}

INCLUDE_RODATA("asm/main/nonmatchings/8CCB8", D_8001EFC0);

/*
================
Menu_EnterScreen

Enters menu id: unless D_800D2B28 is set (the menu below is entered again, Menu_LeaveScreen),
pushes it on the menu stack with arg1. Then runs the menu's own entry function, most after the
menu screen is set up: the screen faded (func_80024950, Fld_ShowLayers) and the menu's images of
Menu_GetScreenImage loaded to VRAM
================
*/
void Menu_EnterScreen( s16 id, u8 arg1, u8 arg2 )
{
    RECT rect;

    D_800D2C50 |= 0x28000000;
    if ( D_800D2B28 == 0 ) {
        screenStack[screenDepth + 1] = id;
        screenArgs[screenDepth + 1] = arg1;
        screenDepth++;
    }
    D_800D2B28 = 0;
    switch ( screenStack[screenDepth] ) {
    case 1:
        func_80024950( 0x20000000, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 1 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 0 ) );
        DrawSync( 0 );
        Card_OpenFileScreen();
        break;
    case 2:
        func_80024950( 0x20000000, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 3 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 2 ) );
        DrawSync( 0 );
        func_80024C40( 0x20000000 );
        func_800A7D28( arg1, arg2 );
        break;
    case 3:
        Fld_ShowLayers( 1 );
        func_800A9ED4();
        break;
    case 4:
        Fld_ShowLayers( 1 );
        func_800AB288();
        break;
    case 5:
        D_800D2C50 |= 0x200;
        func_80024950( 0x20000000, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        setRECT( &rect, 0x190, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 6 ) );
        DrawSync( 0 );
        func_80022948( 0, 0, 0 );
        Menu_OpenIconEditor();
        break;
    case 6:
        D_800D2C50 |= 0x200;
        func_80024950( 0x20000000, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        DrawSync( 0 );
        func_80022948( 0, 0, 0 );
        Menu_OpenWindowEditor();
        break;
    case 7:
        Fld_ShowLayers( 1 );
        func_800AC0B8();
        break;
    case 8:
        Fld_ShowLayers( 1 );
        func_800AD6F8( arg1 );
        break;
    case 9:
        func_80024950( 0x20000000, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        DrawSync( 0 );
        setRECT( &rect, 0x180, 0x138, 0x4, 0x30 );
        if ( demoMode == 0 ) {
            LoadImage( &rect, Menu_GetScreenImage( 7 ) );
        } else {
            LoadImage( &rect, Menu_GetScreenImage( 9 ) );
        }
        DrawSync( 0 );
        setRECT( &rect, 0x180, 0x168, 0x10, 0x1 );
        if ( demoMode == 0 ) {
            LoadImage( &rect, Menu_GetScreenImage( 8 ) );
        } else {
            LoadImage( &rect, Menu_GetScreenImage( 10 ) );
        }
        DrawSync( 0 );
        Card_OpenSaveScreen( arg1 );
        break;
    case 10:
        Fld_ShowLayers( 1 );
        func_800AE788();
        break;
    case 11:
        Fld_ShowLayers( 1 );
        func_800AEFD8();
        break;
    case 12:
        func_80024950( 0x20000000, arg1 + 1 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x20, 0x80 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 1 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x1 );
        LoadImage( &rect, Menu_GetScreenImage( 0 ) );
        DrawSync( 0 );
        func_80024C40( 0x20000000 );
        func_80022948( 0, 0, 0 );
        func_800AF89C( arg1 );
        break;
    case 13:
        D_800D2C50 |= 0x200;
        Fld_ShowLayers( 0x10 );
        func_80022948( 0, 0, 0 );
        func_800AFFAC();
        break;
    case 14:
        Fld_ShowLayers( 1 );
        func_800B04FC();
        break;
    }
}

/*
================
Menu_LeaveScreen

Leaves the menu on top of the menu stack: its own leave function, with the screen colour put
back (func_800268DC) for menus 5, 6, 12 and 13; then pops it, and either clears the menu flags
of D_800D2C50 when the stack is empty or enters the menu below again (Menu_EnterScreen, with
D_800D2B28 set); the buttons read are cleared
================
*/
void Menu_LeaveScreen( void )
{
    switch ( screenStack[screenDepth] ) {
    case 1:
        Card_CloseFileScreen();
        break;
    case 2:
        func_800A7FA0();
        break;
    case 3:
        func_800A9F74();
        break;
    case 4:
        func_800AB368();
        break;
    case 5:
        Menu_CloseIconEditor();
        func_800268DC( -1, -1, -1 );
        break;
    case 6:
        Menu_CloseWindowEditor();
        func_800268DC( -1, -1, -1 );
        break;
    case 7:
        func_800AC268();
        break;
    case 8:
        func_800AD900();
        break;
    case 9:
        Card_CloseSaveScreen();
        break;
    case 10:
        func_800AE92C();
        break;
    case 11:
        func_800AF0CC();
        break;
    case 12:
        func_800AF9A0();
        func_800268DC( -1, -1, -1 );
        break;
    case 13:
        func_800B00A0();
        func_800268DC( -1, -1, -1 );
        break;
    case 14:
        func_800B058C();
        break;
    }
    if ( --screenDepth == 0 ) {
        D_800D2C50 &= ~0x28000200;
        Fld_ShowLayers( 1 );
    } else {
        D_800D2B28 = 1;
        Menu_EnterScreen( screenStack[screenDepth], screenArgs[screenDepth], 0 );
    }
    padHeld = 0;
    D_800D2FF4 = 0;
}

/*
================
Menu_ScreenInput

The pad step of the menu on top of the menu stack, while D_800D2C50 bit 29 (a menu is open) is
set: each menu's own pad function gets pad; after the UT0.OVR menus (1, 5, 6, 9) bit 29 is set
again if they cleared it (func_80024C40). Returns pad
================
*/
s32 Menu_ScreenInput( s32 pad )
{
    if ( !( D_800D2C50 & 0x20000000 ) ) {
        return pad;
    }
    switch ( screenStack[screenDepth] ) {
    case 1:
        Card_FileScreenFrame( pad );
        if ( !( D_800D2C50 & 0x20000000 ) ) {
            func_80024C40( 0x20000000 );
        }
        return pad;
    case 2:
        func_800A8224( pad );
        return pad;
    case 3:
        Menu_ShopBuyInput( pad );
        return pad;
    case 4:
        Menu_ShopSellInput( pad );
        return pad;
    case 5:
        Menu_IconEditorFrame( pad );
        if ( !( D_800D2C50 & 0x20000000 ) ) {
            func_80024C40( 0x20000000 );
        }
        return pad;
    case 6:
        Menu_WindowEditorFrame( pad );
        if ( !( D_800D2C50 & 0x20000000 ) ) {
            func_80024C40( 0x20000000 );
        }
        return pad;
    case 7:
        Menu_ArmUpgradeInput( pad );
        return pad;
    case 8:
        func_800AE180( pad );
        return pad;
    case 9:
        Card_SaveScreenFrame( pad );
        if ( !( D_800D2C50 & 0x20000000 ) ) {
            func_80024C40( 0x20000000 );
        }
        return pad;
    case 10:
        func_800AE974( pad );
        return pad;
    case 11:
        func_800AF0F4( pad );
        return pad;
    case 12:
        func_800AF9C8( pad );
        return pad;
    case 13:
        func_800B00C0( pad );
        return pad;
    case 14:
        func_800B05B4( pad );
        return pad;
    }
    return pad;
}

/*
================
Menu_DrawScreen

Draws the menu on top of the menu stack, while D_800D2C50 bit 29 is set: each menu's own draw
function into main()'s OT 4 (ot[4] + 1 for menus 1, 5, 6, 9 and 11, else ot[4] + 2) with buf
================
*/
void Menu_DrawScreen( u_long **ot, s32 buf )
{
    u_long  *menuOt;
    s32     id = screenStack[screenDepth];

    menuOt = ot[4] + ( ( id == 11 || id == 1 || id == 5 || id == 6 || id == 9 ) ? 1 : 2 );
    if ( !( D_800D2C50 & 0x20000000 ) ) {
        return;
    }
    switch ( screenStack[screenDepth] ) {
    case 1:
        Card_DrawFileScreen( menuOt, buf );
        break;
    case 2:
        func_800A7998( menuOt, buf );
        break;
    case 3:
        Menu_DrawShopBuy( menuOt, buf );
        break;
    case 4:
        Menu_DrawShopSell( menuOt, buf );
        break;
    case 5:
        Menu_DrawIconEditor( menuOt, buf );
        break;
    case 6:
        Menu_DrawWindowEditor( menuOt, buf );
        break;
    case 7:
        Menu_DrawArmUpgrade( menuOt, buf );
        break;
    case 8:
        func_800AD4A4( menuOt, buf );
        break;
    case 9:
        Card_DrawSaveScreen( menuOt, buf );
        break;
    case 10:
        func_800AE594( menuOt, buf );
        break;
    case 11:
        func_800AEC78( menuOt, buf );
        break;
    case 12:
        func_800AF580( menuOt, buf );
        break;
    case 13:
        func_800AF9F4( menuOt, buf );
        break;
    case 14:
        func_800B02A0( menuOt );
        break;
    }
}

/*
================
func_800A72C0

With D_800D2C50 bit 29 set, adds D_800D292C's text at (12, 16)
================
*/
void *func_800A72C0( u_long *ot, void *prim )
{
    if ( !( D_800D2C50 & 0x20000000 ) ) {
        return prim;
    }
    return Sys_Print( 12, 16, ot, prim, "" );
}
