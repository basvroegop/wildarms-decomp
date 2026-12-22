// btl_armhit.c -- the hits of Rudy's ARMs (armFns): the accessors of armDefs, bullets, chance and
// damage, the handlers
// Starts at file offset 0x8CC04 of WILDARMS.EXE; split from btl_uppereffect.c (formerly 8CCB8.c)
// in lane 139, with the four accessors before it, until then the end of btl_auto_cecilia.c
// (8B14C.c). The cuts are group boundaries, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

s16 partySize;                      /* a .sbss common: this unit reaches it through $gp */

/* ===== The ARM accessors (armDefs) ===== */

/*
================
Btl_GetArmDef

The armDefs record of ARM id
================
*/
armDef_t *Btl_GetArmDef( s32 id )
{
    return &armDefs[id];
}

/*
================
Game_IsArmUsable

Flag 0x1 (RUNF_BATTLE set) or 0x2 of ARM id's armDefs record (invented name, R7: the ARM counterpart
of btl_fastdrawhit's Game_IsFastDrawUsable and game_spell's Game_IsSpellUsable; btl_unit picks one
of the three by party slot)
================
*/
s32 Game_IsArmUsable( s32 id )
{
    u16 flags = Btl_GetArmDef( id )->usable;

    return ( runFlags & RUNF_BATTLE ) ? ( flags & USABLE_IN_BATTLE ) : ( flags & USABLE_ON_FIELD );
}

/*
================
Game_GetArmTarget

The 5-bit target field of ARM id's armDefs record (invented name, R7: the ARM counterpart of
btl_fastdrawhit's Game_GetFastDrawTarget and game_spell's Game_GetSpellTarget; Game_UseArm tests its
bit 3)
================
*/
s32 Game_GetArmTarget( s32 id )
{
    return Btl_GetArmDef( id )->targets;
}

/*
================
func_8009D8B4

The unk_8 of ARM id's armDefs record (as btl_fastdrawhit's Btl_GetFastDrawHitChance for the Fast
Draws; btl_monster's Btl_MonsterReact reads it for nothing)
================
*/
u8 func_8009D8B4( s32 id )
{
    return Btl_GetArmDef( id )->unk_8;
}

/* ===== ARMs: Rudy's guns (armDefs; armFns by armNames) ===== */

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
    s32 i = ctx->party->unit[0].cmd->entry;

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

Btl_Chance for an ARM (invented name, R7): chance raised by armLuckBonus of Rudy's luck
(party unit 0's stats[STAT_LUCK])
================
*/
s32 Btl_ArmChance( btlCtx_t *ctx, s32 range, s32 chance )
{
    return Btl_Chance( range, chance + armLuckBonus[ctx->party->unit[0].stats[STAT_LUCK]] );
}

/*
================
Btl_RollArmShot

One shot of the ARM in list slot i for Rudy (party unit 0; invented name, R7): by the chance of
Game_GetArmHit( i ) in 100 (always under force 1 or 4), Game_GetArmAttack( i ) * 10 plus 15 a
level (level + 1), three times that under force 4, at most 0x7FFF; -1 when the shot misses
================
*/
s32 Btl_RollArmShot( btlCtx_t *ctx, btlUnit_t *target, s32 i )
{
    btlUnit_t           *unit;
    s32                 value;

    unit = &ctx->party->unit[0];
    // RULE-EXCEPTION: R25, both undeclared: retail uses their s16 results unextended (menu_shop.h)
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

The armFns handler of every ARM but "Rocket L." (invented name, R7): the target's hitAmount is
the sum of n shots (Btl_RollArmShot) of list slot i less the target's stats[STAT_DEFENCE] (at
least 0); a miss is stored on the way, -1 when every shot misses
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

The armFns handler of "Rocket L." (ARM 2; invented name, R7): the target's hitAmount is the sum
of n shots (Btl_RollArmShot), each less the target's stats[STAT_DEFENCE] and divided by 6; a miss
is stored on the way, -1 when nothing hits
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

Uses ARM menuState->skillId[0] from the menu (invented name, R7; the ARM counterpart of game_spell's
Game_CastSpell, which nothing calls): runs its armFns handler on the character in party slot
menuState->target, or on -1 when the ARM's target field has bit 3 (Game_GetArmTarget). The handler
gets two of its six arguments
================
*/
// R36: falls off the end, as retail
s32 Game_UseArm( void )
{
    s32 kind;
    s32 target;

    kind = menuState->skillId[0];
    if ( Game_GetArmTarget( kind ) & TARGET_PARTY ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->target];
    }
    if ( armFns[kind] != NULL ) {
        armFns[kind]( kind, target );
    }
}

/*
================
Btl_FireArm

Fires Rudy's ARM (invented name, R7; the ARM counterpart of game_spell's Btl_CastSpell): runs the
armFns handler of the ARM id of party unit 0's command on its targets: the unit of slot, or with
slot -1 the command's slot; slot -1 there means every unit of the group, and group -1 every unit
of every group in use (target: the slot in effect). n is the number of shots (btl_armcmd's armCmds
drivers). Returns the last handler's result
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
    i = cmd->entry;
    group = cmd->targetGroup;
    target = ( slot == -1 ) ? cmd->targetSlot : slot;
    if ( group == GROUP_PARTY ) {
        if ( target == -1 ) {
            for ( g = 0; g < partySize; g++ ) {
                result = armFns[kind]( ctx, kind, i, GROUP_PARTY,
                                       ctx->groups.group[group].ids[g], n );
            }
        } else {
            result = armFns[kind]( ctx, kind, i, GROUP_PARTY, target, n );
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
