// btl_menu.c -- the battle's item and Guardian commands, the effects that show a unit's states, and
// the battle menu: its two rings of icons and the monsters' window (BTLWIN_MONSTERS)
// (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x7EDCC of WILDARMS.EXE, formerly 7EDCC.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"
#include <rand.h>

// This unit's .sbss, reached through $gp
s16 ringCol;            // the ring cursor's column and row in the 3x3 grids of Btl_MoveRingCursor
s16 ringRow;
s32 monsterWinCount;    // the monsters' window: its entries, monsters or groups, and its rows
s32 monsterWinRows;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;
menuRing_t battleMenuRing;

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

/* ===== The effects of a unit's states ===== */

/*
================
Btl_ShowStateEffect

Starts an effect of kind for the unit in its effect slot slot, with n entries placed at the unit
(mode 0: at its place, 1: 0x1400 above its aim place, 2: 0x1000 and its height above its
place); when the slot already holds one, moves its entries to the unit instead. Returns the
slot's effect, NULL when none could start
================
*/
btlEffect_t *Btl_ShowStateEffect( btlCtx_t *ctx, btlUnit_t *unit, s32 slot, s32 n,
                                  s32 flags, s32 arg5, s32 arg6, s32 kind, s32 mode )
{
    btlEffectEntry_t entries[2];
    VECTOR                  pos;
    btlEffect_t             *rec;
    s32                     idx;
    s32                     i;

    flags &= ~0x8;
    if ( unit->effects[slot] == NULL ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].flags = flags;
            entries[i].gfxId = arg5;
            entries[i].arg = arg6;
            if ( mode == 0 ) {
                Btl_GetUnitPos( &entries[i].move.from, unit, 0 );
            } else if ( mode == 1 ) {
                Btl_GetUnitAimPos( &entries[i].move.from, unit, -0x1400 );
            } else {
                Btl_GetUnitPos( &entries[i].move.from, unit, 0 );
                entries[i].move.from.vy -= 0x1000 + Btl_GetUnitHeight( unit );
            }
            entries[i].move.left = ( i << 11 ) + ( slot << 8 );
            entries[i].move.frames = 20;
            entries[i].move.ease = 0x60;
        }
        idx = Btl_StartEffect( ctx, kind, n, entries );
        if ( idx >= 0 ) {
            rec = &ctx->effects[idx];
            rec->timer = 0x7D00;
            rec->unit = unit;
        } else {
            rec = NULL;
        }
    } else {
        rec = unit->effects[slot];
        for ( i = 0; i < n; i++ ) {
            Btl_GetUnitAimPos( &pos, unit, 0 );
            rec->entries[i].move.pos.vx = pos.vx;
            rec->entries[i].move.pos.vz = pos.vz;
        }
    }
    return rec;
}

/*
================
Btl_EndStateEffect

Ends the effect in the unit's effect slot slot (its timer to 1); returns NULL for the slot
================
*/
btlEffect_t *Btl_EndStateEffect( btlCtx_t *ctx, btlUnit_t *unit, s32 slot )
{
    if ( unit->effects[slot] != NULL ) {
        unit->effects[slot]->timer = 1;
    }
    return NULL;
}

/*
================
Btl_UpdateStateEffects

Keeps the effects of a unit's states (btlUnit_t effects) in step with its state bits: Silence,
Nullify, Confusion, Amnesia and Bad Omen in the slots 2-6 of their bits, Sleep in 0 and Prison
in 1. Starts or moves the effect of each state that is set, ends the others; all end while the
unit's object is hidden (flag 0x1 clear)
================
*/
void Btl_UpdateStateEffects( btlCtx_t *ctx, btlUnit_t *unit )
{
    // decision Q: 2 effect entries (0x80, the type Btl_ShowStateEffect fills); without them the
    // frame is 0x38. EU (cdk) keeps the same 0x80 (make eucheck: source)
    btlEffectEntry_t entries[2];            // R36: declared, unused
    s32 shown;

    shown = btlObjs[unit->objId].flags & 0x1;
    if ( shown && Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
        unit->effects[2] = Btl_ShowStateEffect( ctx, unit, 2, 1, 0xC, 0x4F, 0, 0, 2 );
    } else {
        unit->effects[2] = Btl_EndStateEffect( ctx, unit, 2 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
        unit->effects[3] = Btl_ShowStateEffect( ctx, unit, 3, 1, 0xC, 0xD, 0, 0, 2 );
    } else {
        unit->effects[3] = Btl_EndStateEffect( ctx, unit, 3 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
        unit->effects[4] = Btl_ShowStateEffect( ctx, unit, 4, 2, 0xC, 0xE, 0, 3, 1 );
    } else {
        unit->effects[4] = Btl_EndStateEffect( ctx, unit, 4 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_AMNESIA ) ) {
        unit->effects[5] = Btl_ShowStateEffect( ctx, unit, 5, 1, 0x8, 0xF, 0, 1, 1 );
    } else {
        unit->effects[5] = Btl_EndStateEffect( ctx, unit, 5 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_BAD_OMEN ) ) {
        unit->effects[6] = Btl_ShowStateEffect( ctx, unit, 6, 1, 0xC, 0x10, 0, 3, 2 );
    } else {
        unit->effects[6] = Btl_EndStateEffect( ctx, unit, 6 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
        unit->effects[0] = Btl_ShowStateEffect( ctx, unit, 0, 1, 0x8, 0x11, 0, 1, 1 );
    } else {
        unit->effects[0] = Btl_EndStateEffect( ctx, unit, 0 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_PRISON ) ) {
        unit->effects[1] = Btl_ShowStateEffect( ctx, unit, 1, 1, 0x2, 0x5C, 0x10, 4, 0 );
    } else {
        unit->effects[1] = Btl_EndStateEffect( ctx, unit, 1 );
    }
}

/*
================
Btl_RunStateEffects

Keeps the state effects of every party member and every monster up to date
(Btl_UpdateStateEffects), in a battle (RUNF_BATTLE) whose field file is in (btlLoadState -1),
from BTL_STATE_ENCOUNTER on
================
*/
void Btl_RunStateEffects( u_long **ot, s32 buf )
{
    btlCtx_t *ctx;
    btlGroup_t *group;
    s32 i;
    s32 j;

    ctx = btlCtx;
    if ( ( runFlags & RUNF_BATTLE ) && btlLoadState == -1 && ctx->state >= BTL_STATE_ENCOUNTER ) {
        for ( i = 0; i < partySize; i++ ) {
            Btl_UpdateStateEffects( ctx, &ctx->party->unit[partyList.ids[i]] );
        }
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                Btl_UpdateStateEffects( ctx, &group->unit[group->ids[j]] );
            }
        }
    }
}

/* ===== The skill's sound ===== */

/*
================
Btl_CueSkillSound

Queues the XA sound of the skill that is about to start (battleMenuRing sound, low byte; the unit
handlers of btl_party and btl_monster set it from the skill's record), and holds it until the
command starts (SND_HOLD toggles). Nothing for -1
================
*/
void Btl_CueSkillSound( void )
{
    if ( battleMenuRing.sound != -1 ) {
        Snd_Play( ( battleMenuRing.sound & 0xFF ) | SND_XA );
        Snd_Play( SND_XA | SND_HOLD );
    }
}

/* ===== The battle menu's rings ===== */

/*
================
Btl_GetWindowX

The x of battle menu window index's placement (battleMenuWindowDescs)
================
*/
s32 Btl_GetWindowX( s32 index )
{
    return battleMenuWindowDescs[index].rect.x;
}

/*
================
Btl_ShowMenuIcon

Shows (on), growing and at full brightness, or hides a ring icon
================
*/
void Btl_ShowMenuIcon( menuSprite_t *sprite, s32 on )
{
    if ( on != 0 ) {
        sprite->flags |= SPRF_SHOWN | SPRF_GROW_H | SPRF_GROW_W | SPRF_FADE;
    } else {
        sprite->flags &= ~( SPRF_SHOWN | SPRF_GROW_H | SPRF_GROW_W | SPRF_FADE );
        Menu_SetSpriteSize( sprite, 16, 16 );
    }
    if ( sprite->flags & SPRF_SHOWN ) {
        Menu_SetSpriteBright( sprite, 128, 0 );
        Menu_SetSpriteBright( sprite, 128, 1 );
    }
}

/*
================
Btl_ShowMenuRing

Shows or hides the five icons of a ring of the battle menu: 1 the party's (Fight, Equip, Unit,
Auto Battle, Run), 2 a member's (Attack, Force, Skill, Item, Defend)
================
*/
void Btl_ShowMenuRing( s32 group, s32 on )
{
    s32 i;

    switch ( group ) {
    case 1:
        for ( i = 0; i < 5; i++ ) {
            Btl_ShowMenuIcon( &battleMenuSprites[i], on );
        }
        break;
    case 2:
        for ( i = 5; i < 10; i++ ) {
            Btl_ShowMenuIcon( &battleMenuSprites[i], on );
        }
        break;
    }
}

/*
================
Btl_CloseMenu

Closes the parts of the battle menu that flags names (MENUCLOSE_*): the open windows and the menu
itself, both rings, and the party as it was before the menu (savedParty). win is unused
================
*/
void Btl_CloseMenu( menuWindow_t *win, s32 flags )
{
    s32 i;
    menuWindow_t *open;

    if ( flags & MENUCLOSE_WINDOWS ) {
        menuRing->state = 0;
        runFlags &= ~( RUNF_KEY_REPEAT | RUNF_MENU | RUNF_TEXTBOX );
        for ( i = 0; i < windowCount; i++ ) {
            open = windowList[windowOrder[i]];
            if ( open->flags & WINF_SHOWN ) {
                open->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                open->dispatch( WINMSG_CLOSE, open );
            }
        }
    }
    if ( flags & MENUCLOSE_RINGS ) {
        Btl_ShowMenuRing( 1, 0 );
        Btl_ShowMenuRing( 2, 0 );
    }
    if ( flags & MENUCLOSE_PARTY ) {
        Btl_CopyPartyList();
        gameState.party = savedParty;
    }
}

/*
================
Btl_MoveRingCursor

Moves the ring cursor (ringCol, ringRow) over a 3x3 grid by the pad bits (0x4000 up, 0x8000 down,
0x10000 left, 0x20000 right) and returns the icon under it, of the second ring when alt is set
(gameSettings.cmdCursorFixed: the cursor stays where the pad leaves it). An empty corner (-1)
pulls the cursor back to the middle row or column it came from
================
*/
s32 Btl_MoveRingCursor( s32 pad, s32 alt )
{
    s16 grid[3][3] = {
        { -1, 1, -1 },
        { 3, 0, 4 },
        { -1, 2, -1 }
    };
    s16 altGrid[3][3] = {
        { -1, 7, -1 },
        { 8, 5, 9 },
        { -1, 6, -1 }
    };
    s16 col;
    s16 row;

    col = ringCol;
    row = ringRow;
    if ( pad & 0x4000 ) {
        ringRow = row - 1;
    } else if ( pad & 0x8000 ) {
        ringRow = row + 1;
    } else if ( pad & 0x10000 ) {
        ringCol = col - 1;
    } else if ( pad & 0x20000 ) {
        ringCol = col + 1;
    }
    if ( ringCol < 0 ) {
        ringCol = 0;
    }
    if ( ringCol > 2 ) {
        ringCol = 2;
    }
    if ( ringRow < 0 ) {
        ringRow = 0;
    }
    if ( ringRow > 2 ) {
        ringRow = 2;
    }
    if ( alt ) {
        if ( altGrid[ringRow][ringCol] == -1 ) {
            if ( row == 1 ) {
                ringCol = 1;
            }
            if ( col == 1 ) {
                ringRow = 1;
            }
        }
        return altGrid[ringRow][ringCol];
    }
    if ( grid[ringRow][ringCol] == -1 ) {
        if ( row == 1 ) {
            ringCol = 1;
        }
        if ( col == 1 ) {
            ringRow = 1;
        }
    }
    return grid[ringRow][ringCol];
}

/* ===== The battle menu ===== */

/*
================
Btl_InitMenu

Sets up the ring icons (battleMenuSprites) and the windows (battleMenuWindows) of the battle menu
from their tables (battleMenuIcons, battleMenuWindowDescs)
================
*/
void Btl_InitMenu( void )
{
    s32 i;

    menuRing = &battleMenuRing;
    battleMenuRing.state = 0;
    battleMenuRing.icon = 0;
    battleMenuRing.blink = 0;
    Menu_ClearState( &battleMenuState );
    for ( i = 0; i < 10; i++ ) {
        Menu_AddSprite( &battleMenuSprites[i], &battleMenuSpritePrims[i],
                        battleMenuIcons[i].pos, battleMenuIcons[i].tex );
        battleMenuSprites[i].menu = battleMenuIcons[i].menu;
        battleMenuSprites[i].help = battleMenuIcons[i].help;
    }
    for ( i = 0; i < 11; i++ ) {
        Menu_AddWindow( &battleMenuWindows[i], battleMenuWindowDescs[i].dispatch,
                        &battleMenuWindowDescs[i].rect,
                        battleMenuWindowDescs[i].flags | PANELF_INSTANT );
    }
}

/*
================
Btl_RunMenu

Runs the battle command menu for one frame (the battle twin of menu_main's Menu_RunMainMenu). States
(menuRing->state): 0 waits for the party's turn (ctx->flags bit 2) and opens the first ring,
1 picks one of its commands (sprites 0-4: Fight, Equip, Unit, Auto Battle, Run; captions
btlCmdCaptions), 2 runs the window of that command, 3 picks a command of the second ring (sprites
5-9: Attack, Force, Skill, Item, Defend) for the party member in menuState->slot, 4 runs the
window of that command and moves on to the next member. doubleAttackStep is 1 while Jack's Force
"Double Attack" picks the first of two commands, 2 for the second. The pad bits 0x1..0x8 hold a
direction, 0x200000 selects, 0x80000 goes back, 0x10 shows the caption. noRun is 1 when the
battle cannot be run from (RUNF_SCRIPT, "Can't run from this battle!"), 2 when every party
member is asleep, down or under Nullify (" Unable to run!!!")
================
*/
void Btl_RunMenu( s32 pad )
{
    btlCtx_t *ctx;
    menuWindow_t *win;
    menuWindow_t *other;
    u8 *bits;
    s32 noRun;
    s32 i;
    s32 j;
    s32 id;
    s32 ret;
    s32 handled;
    s32 depth;

    ctx = btlCtx;
    if ( !( runFlags & RUNF_BATTLE ) ) {
        return;
    }
    menuRing = &battleMenuRing;
    menuState = &battleMenuState;
    noRun = 0;
    if ( runFlags & RUNF_SCRIPT ) {
        noRun = 1;
    } else {
        // RULE-EXCEPTION: R30, j counts here and holds a window index in the window loops:
        // retail keeps both in one saved register ($s1, which the index alone, live across no
        // call, would not get); a separate count local reallocates the whole function
        j = 0;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            bits = ctx->party->unit[id].stateBits;
            if ( Btl_TestBit( bits, UST_NULLIFY ) || Btl_TestBit( bits, UST_SLEEP )
                 || Btl_TestBit( bits, UST_DOWN ) ) {
                j++;
            }
        }
        if ( j == partySize ) {
            noRun = 2;
        }
    }

    switch ( menuRing->state ) {
    case 0:
        if ( ctx->flags & 0x4 ) {
            savedParty = gameState.party;
            gameState.party = partyList;
            Btl_CopyPartyList();
            Btl_SetVSyncMode( 2 );
            if ( gameSettings.cursorMemory != 0 ) {
                if ( menuState->slot < 0 ) {
                    menuState->slot = 0;
                }
                if ( menuState->slot >= partySize ) {
                    menuState->slot = partySize - 1;
                }
            } else {
                Menu_ClearState( menuState );
            }
            Menu_CloseHelp();
            runFlags |= RUNF_MENU;
            Btl_ShowMenuRing( 1, 1 );
            Btl_ShowMenuRing( 2, 0 );
            menuRing->state = 1;
            menuRing->icon = menuState->icon;
            ringRow = 1;
            ringCol = 1;
            menuRing->blink = 0;
            win = &battleMenuWindows[BTLWIN_PARTY];
            win->flags = WINF_SHOWN;
            win->dispatch( WINMSG_OPEN, win );
            win = &battleMenuWindows[BTLWIN_MONSTERS];
            win->flags = WINF_SHOWN;
            win->dispatch( WINMSG_OPEN, win );
        }
        break;

    case 1:
        runFlags &= ~RUNF_KEY_REPEAT;
        menuState->icon = menuRing->icon;
        // RULE-EXCEPTION: R30, i keeps the previous command until the loop below: retail holds
        // it in the loop counter's register ($s3); a separate local (any declaration order, s16
        // as well) gets $s0
        i = menuRing->icon;
        if ( ctx->pressed & 0xF ) {
            Snd_Play( 0 );
        }
        if ( gameSettings.cmdCursorFixed != 0 ) {
            menuRing->icon = Btl_MoveRingCursor( pad, 0 );
        } else if ( pad & 0x1 ) {
            menuRing->icon = 1;
        } else if ( pad & 0x2 ) {
            menuRing->icon = 2;
        } else if ( pad & 0x4 ) {
            menuRing->icon = 3;
        } else if ( pad & 0x8 ) {
            menuRing->icon = 4;
        } else {
            menuRing->icon = 0;
        }
        if ( i != menuRing->icon ) {
            menuRing->blink = 0;
        }
        if ( menuRing->icon == 4 && noRun ) {
            menuHelp->shown = 0;
        }
        menuRing->blink = ( menuRing->blink + frameStep ) & 0x1F;
        for ( i = 0; i < 5; i++ ) {
            if ( i == menuRing->icon ) {
                battleMenuSprites[i].flags |= SPRF_RAISE;
                if ( menuRing->blink < 0x10 ) {
                    Menu_SetSpriteBright( &battleMenuSprites[i], 0xFF, 0 );
                    Menu_SetSpriteSize( &battleMenuSprites[i], frameStep + 0x12,
                                        frameStep + 0x12 );
                }
            } else {
                Menu_SetSpriteBright( &battleMenuSprites[i], 0x70, 0 );
            }
        }
        if ( pad & 0x200000 ) {
            if ( battleMenuSprites[menuRing->icon].menu == MENU_RUN ) {
                Menu_CloseHelp();
                if ( noRun ) {
                    Snd_Play( 3 );
                    break;
                }
                Snd_Play( 1 );
                // BUG: win is not set on this path (nor in the other calls of state 1 and 3
                // that pass it before assigning it); none of the callees reads it
                Btl_PickRun( win );
                Btl_CloseMenu( win, MENUCLOSE_ALL );
                break;
            }
            Menu_CloseHelp();
            Snd_Play( 1 );
            if ( battleMenuSprites[menuRing->icon].menu == MENU_FIGHT ) {
                Btl_PickFight( win );
                Btl_ShowMenuRing( 1, 0 );
                Btl_ShowMenuRing( 2, 1 );
                ringRow = 1;
                ringCol = 1;
                menuRing->state = 3;
                menuRing->icon = 5;
                menuRing->blink = 0;
                menuState->slot = Btl_FindReadyMember( win, 0, 1 );
                if ( menuState->slot == -1 ) {
                    Btl_ForEachUnit( ctx, UNITS_CLEAR_CMDS );
                    Btl_ForEachUnit( ctx, UNITS_CANCEL_FORCE );
                    Btl_CloseMenu( win, MENUCLOSE_ALL );
                } else {
                    win = &battleMenuWindows[MENU_STATUS];
                    win->flags = WINF_SHOWN | WINF_FOCUS;
                    win->dispatch( WINMSG_OPEN, win );
                    Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                    Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                }
                doubleAttackStep = 0;
                break;
            }
            menuRing->state = 2;
            runFlags |= RUNF_KEY_REPEAT;
            Btl_ShowMenuRing( 1, 0 );
            switch ( battleMenuSprites[menuRing->icon].menu ) {
            case MENU_EQUIP:
            case MENU_AUTO_BATTLE:
                win = &battleMenuWindows[BTLWIN_PARTY];
                break;
            case MENU_UNIT:
                win = &battleMenuWindows[MENU_UNIT];
                break;
            }
            win->menu = battleMenuSprites[menuRing->icon].menu;
            win->flags = WINF_SHOWN | WINF_FOCUS | 0x100;
            win->dispatch( WINMSG_OPEN, win );
        } else {
            if ( pad & 0x40000 ) {
                menuHelp->shown = 0;
            }
            if ( menuHelp->shown >= 0 ) {
                if ( pad & 0x10 ) {
                    Menu_OpenHelp( btlCmdCaptions[battleMenuSprites[menuRing->icon].help],
                                   menuState->icon != menuRing->icon
                                       || menuHelp->shown == 0,
                                   24, 190, 272, 32, PANELF_INSTANT );
                } else if ( menuRing->icon == 4 && noRun ) {
                    Menu_OpenHelp( btlMessages[noRun == 1 ? BTL_MSG_NO_RUN : BTL_MSG_CANT_RUN],
                                   1, 24, 190, 272, 32, PANELF_INSTANT );
                } else {
                    Menu_CloseHelp();
                }
            }
        }
        break;

    case 2:
        handled = 0;
        for ( i = 0; i < windowCount; i++ ) {
            j = windowOrder[i];
            win = windowList[j];
            if ( !( win->flags & WINF_FOCUS ) ) {
                continue;
            }
            ret = win->dispatch( WINMSG_UPDATE, win );
            if ( ret & ( WINR_BACK | WINR_CLOSE ) ) {
                win->flags &= ~WINF_FOCUS;
                if ( ret & WINR_CLOSE ) {
                    win->dispatch( WINMSG_CLOSE, win );
                }
                if ( windowStackDepth > 0 ) {
                    windowStackDepth--;
                    other = windowStack[windowStackDepth];
                    other->flags = WINF_SHOWN | WINF_FOCUS;
                }
            }
            if ( ret & WINR_CLOSE_STACK ) {
                other = win;
                for ( ;; ) {
                    other->flags &= ~WINF_FOCUS;
                    other->dispatch( WINMSG_CLOSE, other );
                    if ( --windowStackDepth < 0 ) {
                        break;
                    }
                    other = windowStack[windowStackDepth];
                }
                windowStackDepth = 0;
            }
            if ( ret & WINR_EXIT ) {
                Menu_CloseHelp();
                Btl_CloseMenu( other, MENUCLOSE_WINDOWS | MENUCLOSE_RINGS );
                windowStackDepth = 0;
            }
            if ( ret & WINR_OPEN ) {
                if ( windowStackDepth + 1 < windowCount ) {
                    other = &battleMenuWindows[ret & WINR_WINDOW_MASK];
                    depth = windowStackDepth++;
                    win->flags &= ~WINF_FOCUS;
                    windowStack[depth] = win;
                    other->menu = win->menu;
                    other->flags = ( ret & 0x8F00 ) | WINF_SHOWN | WINF_FOCUS;
                    other->dispatch( WINMSG_OPEN, other );
                }
            }
            handled++;
            break;
        }
        if ( handled == 0 ) {
            menuRing->state = 1;
            Btl_ShowMenuRing( 1, 1 );
        }
        break;

    case 3:
        runFlags &= ~RUNF_KEY_REPEAT;
        menuState->icon = menuRing->icon;
        id = partyList.ids[menuState->slot];
        i = menuRing->icon;        // the previous command, as in state 1
        if ( ctx->pressed & 0xF ) {
            Snd_Play( 0 );
        }
        if ( gameSettings.cmdCursorFixed != 0 ) {
            menuRing->icon = Btl_MoveRingCursor( pad, 1 );
        } else if ( pad & 0x1 ) {
            menuRing->icon = 7;
        } else if ( pad & 0x2 ) {
            menuRing->icon = 6;
        } else if ( pad & 0x4 ) {
            menuRing->icon = 8;
        } else if ( pad & 0x8 ) {
            menuRing->icon = 9;
        } else {
            menuRing->icon = 5;
        }
        if ( i != menuRing->icon ) {
            menuRing->blink = 0;
        }
        if ( menuRing->icon == 6 && ctx->party->unit[id].forceCost ) {
            menuHelp->shown = 0;
        }
        menuRing->blink = ( menuRing->blink + frameStep ) & 0x1F;
        for ( i = 5; i < 10; i++ ) {
            if ( i == menuRing->icon ) {
                battleMenuSprites[i].flags |= SPRF_RAISE;
                if ( menuRing->blink < 0x10 ) {
                    Menu_SetSpriteBright( &battleMenuSprites[i], 0xFF, 0 );
                    Menu_SetSpriteSize( &battleMenuSprites[i], frameStep + 0x12,
                                        frameStep + 0x12 );
                }
            } else {
                Menu_SetSpriteBright( &battleMenuSprites[i], 0x70, 0 );
            }
        }
        if ( pad & 0x200000 ) {
            if ( battleMenuSprites[menuRing->icon].menu == MENU_DEFEND ) {
                Snd_Play( 1 );
                switch ( doubleAttackStep ) {
                case 0:
                    Btl_PickDefend( win, menuState->slot, 1 );
                    break;
                case 1:
                    Btl_PickDefend( win, menuState->slot, 0 );
                    doubleAttackStep = 2;
                    break;
                case 2:
                    Btl_PickDefend( win, menuState->slot, 2 );
                    doubleAttackStep = 0;
                    break;
                }
                Menu_CloseHelp();
                win = &battleMenuWindows[MENU_STATUS];
                windowStackDepth = 0;
                win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                win->dispatch( WINMSG_UPDATE, win );
                win->dispatch( WINMSG_CLOSE, win );
                if ( Btl_FindReadyMember( win, menuState->slot + 1, 1 ) == -1
                     && doubleAttackStep == 0 ) {
                    Btl_CountMemberDefends( win, menuState->slot );
                    Btl_CloseMenu( win, MENUCLOSE_ALL );
                    break;
                }
                Btl_ShowMenuRing( 2, 1 );
                ringRow = 1;
                ringCol = 1;
                menuRing->state = 3;
                menuRing->blink = 0;
                if ( doubleAttackStep == 0 ) {
                    Btl_CountMemberDefends( win, menuState->slot );
                    menuState->slot = Btl_FindReadyMember( win, menuState->slot + 1, 1 );
                    Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                    Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                } else {
                    Btl_ClearCmd( win, 4, partyList.ids[menuState->slot], 0 );
                }
                win = &battleMenuWindows[MENU_STATUS];
                win->flags = WINF_SHOWN | WINF_FOCUS;
                win->dispatch( WINMSG_OPEN, win );
            } else if ( menuRing->icon == 6 && ctx->party->unit[id].forceCost ) {
                Snd_Play( 3 );
                break;
            } else {
                Snd_Play( 1 );
                Menu_CloseHelp();
                menuRing->state = 4;
                runFlags |= RUNF_KEY_REPEAT;
                Btl_ShowMenuRing( 2, 0 );
                switch ( battleMenuSprites[menuRing->icon].menu ) {
                case MENU_ITEM:
                    win = &battleMenuWindows[MENU_ITEM];
                    break;
                case MENU_SKILL:
                    win = &battleMenuWindows[MENU_SKILL];
                    break;
                case MENU_FORCE:
                    win = &battleMenuWindows[MENU_FORCE];
                    break;
                case MENU_ATTACK:
                    win = &battleMenuWindows[BTLWIN_MONSTERS];
                    break;
                }
                win->menu = battleMenuSprites[menuRing->icon].menu;
                win->flags = WINF_SHOWN | WINF_FOCUS | 0x200;
                win->dispatch( WINMSG_OPEN, win );
                win = &battleMenuWindows[MENU_STATUS];
                win->flags &= ~WINF_FOCUS;
                win->dispatch( WINMSG_UPDATE, win );
                break;
            }
        }
        if ( pad & 0x80000 ) {
            Menu_CloseHelp();
            if ( ctx->party->unit[id].forceCost && doubleAttackStep != 2 ) {
                Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                doubleAttackStep = 0;
            } else if ( Btl_FindReadyMember( win, menuState->slot - 1, -1 ) == -1
                        && doubleAttackStep == 0 ) {
                Snd_Play( 2 );
                Btl_ShowMenuRing( 1, 1 );
                Btl_ShowMenuRing( 2, 0 );
                win = &battleMenuWindows[MENU_STATUS];
                ringRow = 1;
                ringCol = 1;
                menuRing->state = 1;
                menuRing->icon = 0;
                menuRing->blink = 0;
                win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                win->dispatch( WINMSG_UPDATE, win );
                win->dispatch( WINMSG_CLOSE, win );
                break;
            } else {
                Btl_ShowMenuRing( 2, 1 );
                win = &battleMenuWindows[MENU_STATUS];
                ringRow = 1;
                ringCol = 1;
                menuRing->state = 3;
                menuRing->blink = 0;
                win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                win->dispatch( WINMSG_UPDATE, win );
                win->dispatch( WINMSG_CLOSE, win );
                if ( doubleAttackStep != 0 ) {
                    Btl_ClearCmd( win, 4, partyList.ids[menuState->slot], 1 );
                    doubleAttackStep = 1;
                } else {
                    menuState->slot = Btl_FindReadyMember( win, menuState->slot - 1, -1 );
                    Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                    Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                }
                win = &battleMenuWindows[MENU_STATUS];
                win->flags = WINF_SHOWN | WINF_FOCUS;
                win->dispatch( WINMSG_OPEN, win );
                break;
            }
        }
        if ( pad & 0x40000 ) {
            menuHelp->shown = 0;
        }
        if ( menuHelp->shown >= 0 ) {
            if ( pad & 0x10 ) {
                Menu_OpenHelp( btlCmdCaptions[battleMenuSprites[menuRing->icon].help],
                               menuState->icon != menuRing->icon || menuHelp->shown == 0,
                               24, 190, 272, 32, PANELF_INSTANT );
            } else if ( menuRing->icon == 6 && ctx->party->unit[id].forceCost ) {
                Menu_OpenHelp( forceOnceText, 1, 24, 190, 272, 32, PANELF_INSTANT );
            } else {
                Menu_CloseHelp();
            }
        }
        // fall through
    case 4:
        pickingTarget = 0;
        handled = 0;
        for ( i = 0; i < windowCount; i++ ) {
            j = windowOrder[i];
            win = windowList[j];
            if ( !( win->flags & WINF_FOCUS ) ) {
                continue;
            }
            ret = win->dispatch( WINMSG_UPDATE, win );
            if ( ret & ( WINR_BACK | WINR_CLOSE ) ) {
                win->flags &= ~WINF_FOCUS;
                if ( ret & WINR_CLOSE ) {
                    win->dispatch( WINMSG_CLOSE, win );
                }
                if ( windowStackDepth > 0 ) {
                    windowStackDepth--;
                    other = windowStack[windowStackDepth];
                    other->flags = WINF_SHOWN | WINF_FOCUS;
                    other->flags |= ret & 0x1000;
                }
            }
            if ( ret & WINR_CLOSE_STACK ) {
                other = win;
                for ( ;; ) {
                    other->flags &= ~WINF_FOCUS;
                    other->dispatch( WINMSG_CLOSE, other );
                    if ( --windowStackDepth < 0 ) {
                        break;
                    }
                    other = windowStack[windowStackDepth];
                }
                windowStackDepth = 0;
            }
            if ( ret & WINR_EXIT ) {
                Menu_CloseHelp();
                runFlags &= ~RUNF_KEY_REPEAT;
                for ( i = 0; i < windowCount; i++ ) {
                    j = windowOrder[i];
                    other = windowList[j];
                    if ( other->flags & WINF_SHOWN ) {
                        other->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                        other->dispatch( WINMSG_CLOSE, other );
                    }
                }
                windowStackDepth = 0;
            }
            if ( ret & WINR_OPEN ) {
                if ( windowStackDepth + 1 < windowCount ) {
                    other = &battleMenuWindows[ret & WINR_WINDOW_MASK];
                    depth = windowStackDepth++;
                    win->flags &= ~WINF_FOCUS;
                    windowStack[depth] = win;
                    other->menu = win->menu;
                    other->flags = ( ret & 0x9F00 ) | WINF_SHOWN | WINF_FOCUS;
                    other->dispatch( WINMSG_OPEN, other );
                }
            }
            if ( ret & WINR_ACTION ) {
                switch ( win->menu ) {
                case 0:
                case MENU_FORCE:
                    break;
                case MENU_ATTACK:
                    switch ( doubleAttackStep ) {
                    case 0:
                        Btl_PickAttack( win, menuState->slot, 1 );
                        break;
                    case 1:
                        Btl_PickAttack( win, menuState->slot, 0 );
                        doubleAttackStep = 2;
                        break;
                    case 2:
                        Btl_PickAttack( win, menuState->slot, 2 );
                        doubleAttackStep = 0;
                        break;
                    }
                    break;
                case MENU_ITEM:
                    if ( doubleAttackStep == 1 ) {
                        doubleAttackStep = 2;
                    } else {
                        doubleAttackStep = 0;
                    }
                    break;
                case MENU_SKILL:
                    if ( doubleAttackStep == 1 ) {
                        doubleAttackStep = 2;
                    } else {
                        doubleAttackStep = 0;
                    }
                    break;
                }
                if ( Btl_FindReadyMember( win, menuState->slot + 1, 1 ) == -1
                     && doubleAttackStep == 0 ) {
                    Btl_CountMemberDefends( win, menuState->slot );
                    Btl_CloseMenu( win, MENUCLOSE_ALL );
                } else {
                    Btl_ShowMenuRing( 2, 1 );
                    win = &battleMenuWindows[BTLWIN_PARTY];
                    win->flags = WINF_SHOWN;
                    win->dispatch( WINMSG_OPEN, win );
                    win = &battleMenuWindows[BTLWIN_MONSTERS];
                    win->flags = WINF_SHOWN;
                    win->dispatch( WINMSG_OPEN, win );
                    ringRow = 1;
                    ringCol = 1;
                    menuRing->state = 3;
                    menuRing->blink = 0;
                    if ( doubleAttackStep == 0 ) {
                        Btl_CountMemberDefends( win, menuState->slot );
                        menuState->slot = Btl_FindReadyMember( win, menuState->slot + 1, 1 );
                        Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                        Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                    } else {
                        Btl_ClearCmd( win, 4, partyList.ids[menuState->slot], 0 );
                    }
                    win = &battleMenuWindows[MENU_STATUS];
                    win->flags = WINF_SHOWN | WINF_FOCUS;
                    win->dispatch( WINMSG_OPEN, win );
                }
            }
            handled++;
            break;
        }
        if ( handled == 0 ) {
            Btl_ShowMenuRing( 2, 1 );
            menuRing->state = 3;
            menuRing->blink = 0;
            win = &battleMenuWindows[MENU_STATUS];
            win->flags = WINF_SHOWN | WINF_FOCUS;
            win->dispatch( WINMSG_OPEN, win );
        }
        break;
    }
}

/* ===== The monsters' window ===== */

/*
================
Btl_MonsterWinOpen

WINMSG_OPEN: lists the monsters (Btl_ListMonsters), one entry each, or with flag 0x800 the groups;
with window flag 0x100 mode 800 picks a member, with 0x200 mode 802 picks a target
================
*/
void Btl_MonsterWinOpen( menuWindow_t *win )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    win->mode = 0;
    if ( win->flags & 0x100 ) {
        win->mode = 800;
        win->top = 0;
        win->cursor[0] = menuState->slot;
    }
    if ( win->flags & 0x200 ) {
        win->mode = 802;
        win->top = 0;
        win->cursor[1] = 0;
    }
    if ( !( win->flags & 0x800 ) ) {
        monsterWinRows = monsterWinCount = Btl_CountMonsters();
    } else {
        monsterWinRows = 4;
        monsterWinCount = ctx->groups.count;
    }
    Btl_ListMonsters( monsterWinGroups, monsterWinSlots, ctx );
    Menu_OpenWindow( win, btlMonsterWinPanels, 0 );
}

/*
================
Btl_MonsterWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Btl_MonsterWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, btlMonsterWinPanels, 0 );
}

/*
================
Btl_MonsterWinUpdate

WINMSG_UPDATE: mode 802 moves the second cursor (menuState target) over the monsters or groups and
makes the pick for the Force, Skill or Attack command (Btl_PickMonsterTarget), 803 waits; Cecilia's
Dual Cast opens her skill window a second time with flag 0x1000. Modes 800 and 801 are those of
the party window (btl_partywin's Btl_PartyWinUpdate, 900 and 901): the member whose window opens
================
*/
s32 Btl_MonsterWinUpdate( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 id;
    s32 result;

    pickingTarget = 1;
    id = partyList.ids[menuState->slot];
    ctx = btlCtx;
    runFlags |= RUNF_TARGET_KEYS;
    result = 0;
    switch ( win->mode ) {
    case 800:
        menuState->slot = win->cursor[0];
        switch ( Menu_MoveCursor( win, monsterWinCount, monsterWinRows, 1, 0 ) ) {
        case CURSOR_PICK:
            pickingTarget = 0;
            runFlags &= ~RUNF_TARGET_KEYS;
            switch ( win->menu ) {
            case MENU_SKILL:
                result = WINR_OPEN | MENU_SKILL;
                break;
            case MENU_EQUIP:
                result = WINR_OPEN | MENU_EQUIP;
                break;
            case MENU_AUTO_BATTLE:
                result = WINR_OPEN | MENU_AUTO_BATTLE;
                break;
            case MENU_STATUS:
                result = WINR_OPEN | MENU_STATUS;
                break;
            default:
                result = WINR_ACTION;
                break;
            }
            if ( result != 0 ) {
                win->mode = 801;
            }
            break;
        case CURSOR_CANCEL:
            pickingTarget = 0;
            win->mode = 0;
            runFlags &= ~RUNF_TARGET_KEYS;
            result = WINR_BACK;
            break;
        case CURSOR_SCROLL:
            break;
        }
        break;
    case 801:
        win->mode = 800;
        break;
    case 802:
        menuState->target = win->cursor[1];
        switch ( Menu_MoveCursor( win, monsterWinCount, monsterWinRows, 1, 1 ) ) {
        case CURSOR_PICK:
            pickingTarget = 0;
            win->mode = 803;
            runFlags &= ~RUNF_TARGET_KEYS;
            result = WINR_ACTION | WINR_EXIT;
            switch ( win->menu ) {
            case MENU_FORCE:
                if ( id == CHAR_CECILIA && ctx->party->unit[CHAR_CECILIA].force == FORCE_DUAL_CAST
                     && !( win->flags & 0x1000 ) ) {
                    result = WINR_OPEN | 0x1200 | MENU_SKILL;
                    Btl_PickMonsterTarget( win, monsterWinGroups, monsterWinSlots,
                                           menuState->slot, 1 );
                } else {
                    Btl_PickMonsterTarget( win, monsterWinGroups, monsterWinSlots,
                                           menuState->slot, 0 );
                }
                break;
            case MENU_SKILL:
            case MENU_ATTACK:
                if ( doubleAttackStep == 1 ) {
                    Btl_PickMonsterTarget( win, monsterWinGroups, monsterWinSlots,
                                           menuState->slot, 1 );
                } else {
                    Btl_PickMonsterTarget( win, monsterWinGroups, monsterWinSlots,
                                           menuState->slot, 0 );
                }
                break;
            }
            break;
        case CURSOR_CANCEL:
            result = WINR_BACK;
            pickingTarget = 0;
            runFlags &= ~RUNF_TARGET_KEYS;
            menuState->target = -1;
            win->mode = 0;
            if ( win->menu == MENU_FORCE && ( win->flags & 0x1000 ) ) {
                win->mode = 803;
                result = WINR_BACK | 0x1000;
            }
            break;
        case CURSOR_SCROLL:
            break;
        }
        break;
    case 803:
        win->mode = 802;
        break;
    }
    return result;
}

/*
================
Btl_MonsterWinDraw

WINMSG_DRAW: the groups' names and sizes, the cursor box of modes 800-802 and the target cursors
over the monsters it points at (Btl_DrawTargetCursor)
================
*/
s32 Btl_MonsterWinDraw( menuWindow_t *win, u_long *ot )
{
    btlCtx_t *ctx;
    menuPanel_t *panel;
    btlGroup_t *group;
    s32 n;
    s32 count;
    s32 g;
    s32 s;
    s32 i;
    s32 j;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    panel = &win->panel;
    ctx = btlCtx;
    n = ctx->groups.count;
    if ( panel->state != PANEL_OPEN ) {
        return;
    }
    Menu_SetDrawTarget( ot, panel );
    if ( !( win->flags & WINF_FOCUS ) && menuState->slot >= 0 ) {
        win->cursor[0] = menuState->slot;
    }
    for ( i = 0; i < ctx->groups.count; i++ ) {
        g = ctx->groups.ids[i];
        group = &ctx->groups.group[g];
        textSpacing.advance = -8;
        Menu_Printf( 10, i * 12 + 9, textColour, 0, monsterNames[group->name] );
        textSpacing.advance = 8;
        Menu_Printf( 94, i * 12 + 9, textColour, 0, "%1d", group->count );
    }
    Menu_SetTPage( 0x3C0, 0x100 );
    if ( win->mode != 0 ) {
        if ( win->mode == 800 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                Menu_DrawCursor( 8, 9, 96, n * 12, 2 );
            } else {
                Menu_DrawCursor( 8, win->cursor[0] * 21 + 9, 96, 12, 2 );
            }
        }
        if ( win->mode == 801 ) {
            Menu_DrawCursor( 8, win->cursor[0] * 12 + 9, 96, 12, 9000 );
        }
        if ( win->mode == 802 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                Menu_DrawCursor( 8, 9, 96, n * 12, 2 );
            } else if ( win->flags & 0x800 ) {
                Menu_DrawCursor( 8, win->cursor[1] * 12 + 9, 96, 12, 2 );
            } else {
                Menu_DrawCursor( 8, monsterWinGroups[win->cursor[1]] * 12 + 9, 96, 12, 2 );
            }
        }
    }
    if ( win->mode != 0 ) {
        if ( win->mode == 800 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                for ( i = 0; i < n; i++ ) {
                    g = ctx->groups.ids[i];
                    Btl_DrawTargetCursor( ot, panel, ctx->groups.group[g].unit[0].objId, -1 );
                }
            } else {
                g = ctx->groups.ids[win->cursor[0]];
                Btl_DrawTargetCursor( ot, panel, ctx->groups.group[g].unit[0].objId, -1 );
            }
        }
        if ( win->mode == 801 ) {
            Btl_DrawTargetCursor( ot, panel, win->cursor[0], -1 );
        }
        if ( win->mode == 802 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                for ( i = 0; i < n; i++ ) {
                    g = ctx->groups.ids[i];
                    count = ctx->groups.group[g].count;
                    for ( j = 0; j < count; j++ ) {
                        s = ctx->groups.group[g].ids[j];
                        Btl_DrawTargetCursor( ot, panel, ctx->groups.group[g].unit[s].objId, -1 );
                    }
                }
            } else if ( win->flags & 0x800 ) {
                i = win->cursor[1];
                g = ctx->groups.ids[i];
                count = ctx->groups.group[g].count;
                for ( j = 0; j < count; j++ ) {
                    s = ctx->groups.group[g].ids[j];
                    Btl_DrawTargetCursor( ot, panel, ctx->groups.group[g].unit[s].objId, -1 );
                }
            } else {
                g = ctx->groups.ids[monsterWinGroups[win->cursor[1]]];
                s = ctx->groups.group[g].ids[monsterWinSlots[win->cursor[1]]];
                Btl_DrawTargetCursor( ot, panel, ctx->groups.group[g].unit[s].objId, -1 );
            }
        }
        Menu_SetTPage( 0x380, 0x100 );
    }
}

/*
================
Btl_MonsterWindow

battleMenuWindows[8]'s dispatcher: runs handler msg of btlMonsterWinHandlers (no panels, no
rects)
================
*/
void Btl_MonsterWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlMonsterWinHandlers[msg]( win, arg2, arg3, btlMonsterWinPanels, btlMonsterWinRects, 0, 8 );
}
