// btl_itemcmd.c -- the battle's item and Guardian commands (invented names, R7; reports/units.md
// section 5)
// Starts at file offset 0x7E318 of WILDARMS.EXE; split from btl_enemycmd.c (formerly 7D52C.c) and
// btl_menu.c (formerly 7EDCC.c) in lane 138: its start and its end are group boundaries, see
// reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"
#include <rand.h>

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/* ===== The items' commands ===== */

/*
================
Btl_ItemCmdHealBerry

The Heal Berry's command (itemCmds; invented name, R7, as the others below: each is named for its
item in itemNames): starts the battle overlay's effect Btl_FxHealBerry on the target member, or on
the whole party with all (Cecilia's Force "Mystic"), then waits until no effect is left
(btlEffectsLeft). What the item does is Btl_UseItem's (game_item)
================
*/
s32 Btl_ItemCmdHealBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                Btl_FxHealBerry( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            Btl_FxHealBerry( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ItemCmdPotionBerry

The Potion Berry's command (itemCmds): as the Heal Berry's, with cdef06's Btl_FxPotionBerry
(func_8017C2B4 here: that address is another function in other overlays)
================
*/
s32 Btl_ItemCmdPotionBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C2B4( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            func_8017C2B4( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ItemCmdMegaBerry

The Mega Berry's command (itemCmds): as the Heal Berry's, with effect Btl_FxMegaBerry
================
*/
s32 Btl_ItemCmdMegaBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                Btl_FxMegaBerry( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            Btl_FxMegaBerry( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ItemCmdMagicCarrot

The Magic Carrot's command (itemCmds): as the Heal Berry's, with effect Btl_FxMagicCarrot
================
*/
s32 Btl_ItemCmdMagicCarrot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                Btl_FxMagicCarrot( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            Btl_FxMagicCarrot( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ItemCmdReviveFruit

The Revive Fruit's command (itemCmds): as the Heal Berry's, with effect Btl_FxReviveFruit
================
*/
s32 Btl_ItemCmdReviveFruit( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                Btl_FxReviveFruit( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            Btl_FxReviveFruit( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ItemCmdFullRevive

The Full Revive's command (itemCmds): as the Heal Berry's, with effect Btl_FxFullRevive
================
*/
s32 Btl_ItemCmdFullRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                Btl_FxFullRevive( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            Btl_FxFullRevive( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ItemCmdCure

The command of the eight items that cure a state, "Antidote" to "Light Shroom" (itemCmds;
ITEM_ANTIDOTE on): as the Heal Berry's, with effect Btl_FxCure of the item's id
================
*/
s32 Btl_ItemCmdCure( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                Btl_FxCure( ctx, &ctx->party->unit[partyList.ids[i]],
                            unit->cmd->action );
            }
        } else {
            Btl_FxCure( ctx, &ctx->party->unit[unit->cmd->targetSlot],
                        unit->cmd->action );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ItemCmdNectar

The command of "Nectar" and "Ambrosia" (itemCmds): effect Btl_FxNectar of the item's id, on
the whole party when the command has no slot ("Recover status & MAX HP/All.")
================
*/
s32 Btl_ItemCmdNectar( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( unit->cmd->targetSlot == -1 ) {
            for ( i = 0; i < partySize; i++ ) {
                Btl_FxNectar( ctx, &ctx->party->unit[partyList.ids[i]],
                              unit->cmd->action );
            }
        } else {
            Btl_FxNectar( ctx, &ctx->party->unit[unit->cmd->targetSlot],
                          unit->cmd->action );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ItemCmdSheriffWhop

The Sheriff Whop's command (itemCmds; "Arrest outlaws."): the overlay's Btl_FxSheriffWhop (empty in
cdef06) on the target, a unit of any group
================
*/
s32 Btl_ItemCmdSheriffWhop( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;

    switch ( unit->step ) {
    case 0:
        unit->step++;
#ifdef PORT
        // PORT: the item loads no overlay, so the original jumps into the middle of another function
        // of the last one loaded and is lost, unless that is cdef06, where the function is empty
        break;
#endif
        Btl_FxSheriffWhop( ctx,
                           &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot] );
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/* ===== The items' and the Guardians' commands ===== */

/*
================
Btl_ItemCmdBulletClip

The Bullet Clip's command (itemCmds): starts cdef06's Btl_FxBulletClip (func_8017C65C here: that
address is another function in other overlays) on the first party member (Rudy), then waits until no
effect is left (btlEffectsLeft)
================
*/
s32 Btl_ItemCmdBulletClip( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        func_8017C65C( ctx, &ctx->party->unit[0] );
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_ItemCmdGellaCoin

The 1 Gella Coin's command (itemCmds): "It's heads!" or "It's tails!" at random; heads counts the
battle's state BST_GELLA_COIN up. Waits for the message
================
*/
s32 Btl_ItemCmdGellaCoin( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( rand() & 1 ) {
            Btl_ShowMessage( BTL_MSG_HEADS, 0, 0, 0, 0, 0 );
            Snd_Play( 5 );
            ctx->states.values[BST_GELLA_COIN]++;
        } else {
            Btl_ShowMessage( BTL_MSG_TAILS, 0, 0, 0, 0, 0 );
            Snd_Play( 3 );
        }
        break;
    case 1:
        if ( btlMsgBox.state == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_ItemCmdLuckyCard

The Lucky Card's command (itemCmds): "Gella & EXP doubled!", then waits for the message
================
*/
s32 Btl_ItemCmdLuckyCard( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ShowMessage( BTL_MSG_DOUBLED, 0, 0, 0, 0, 0 );
        Snd_Play( 5 );
        break;
    case 1:
        if ( btlMsgBox.state == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_ItemCmdNullify

The command of the eight accessories "Nullify ~Poison^." .. "Nullify ~Flash^." (itemCmds;
ITEM_FIRST_CHARM on): starts the battle overlay's effect of the item that cures the same state
(Btl_FxCure takes ITEM_ANTIDOTE on) on the target member, then waits until no effect is left
================
*/
s32 Btl_ItemCmdNullify( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_FxCure( ctx, &ctx->party->unit[unit->cmd->targetSlot],
                    unit->cmd->action - ( ITEM_FIRST_CHARM - ITEM_ANTIDOTE ) );
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_ItemCmdNone

The command of the items without an effect of their own (itemCmds): waits for the message box
================
*/
s32 Btl_ItemCmdNone( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        break;
    case 1:
        if ( btlMsgBox.state == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_RunItemCmd

Runs the command of the item (itemCmds, by itemNames id) for the unit's UNITH_RUN_ITEM: on the
whole party when it is Cecilia under her Force "Mystic". The first step lets the held XA sound go
(Btl_CueSkillSound)
================
*/
s32 Btl_RunItemCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        Snd_Play( SND_XA | SND_HOLD );
    }
    if ( unit->force == FORCE_MYSTIC && unit->slot == CHAR_CECILIA ) {
        return itemCmds[unit->cmd->action]( ctx, unit, obj, 1 );
    }
    return itemCmds[unit->cmd->action]( ctx, unit, obj, 0 );
}

/*
================
Btl_RunGuardianCmd

Runs the Guardian's command (guardianCmds, by its rune), the entry function of the overlay cdgdNN of
that rune (Btl_RunGurdijeffCmd .. Btl_RunZephyrCmd). The first step lets the held XA sound go
(Btl_CueSkillSound)
================
*/
s32 Btl_RunGuardianCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    u8 index;

    if ( unit->step == 0 ) {
        Snd_Play( SND_XA | SND_HOLD );
    }
    index = unit->cmd->action % RUNE_COUNT;
    return guardianCmds[index]( ctx, unit, obj );
}
