// 7EDCC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

// This unit's .sbss, reached through $gp
s16 D_800D2AE8;     // cursor column in the 3x3 grids of func_80090810
s16 D_800D2AEC;     // cursor row
s32 D_800D2AF0;
s32 D_800D2AF4;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;
menuRing_t battleMenuRing;

/*
================
func_8008F9EC

Command handler: starts func_8017C65C on the party, then waits for btlEffectsLeft
================
*/
s32 func_8008F9EC( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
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
func_8008FA74

Command handler: one of two effects at random; the first counts ctx->states.values[5] up
================
*/
s32 func_8008FA74( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( rand() & 1 ) {
            Btl_ShowMessage( 32, 0, 0, 0, 0, 0 );
            Snd_Play( 5 );
            ctx->states.values[5]++;
        } else {
            Btl_ShowMessage( 33, 0, 0, 0, 0, 0 );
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
func_8008FB5C

Command handler: one effect, then waits for btlMsgBox
================
*/
s32 func_8008FB5C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ShowMessage( 34, 0, 0, 0, 0, 0 );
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
func_8008FBF4

Command handler: runs func_8017C5FC on the target party member, then waits for btlEffectsLeft
================
*/
s32 func_8008FBF4( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        func_8017C5FC( ctx, &ctx->party->unit[unit->cmd->targetSlot],
                       unit->cmd->action - 0x42 );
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
func_8008FCA4

Command handler: waits for btlMsgBox
================
*/
s32 func_8008FCA4( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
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
func_8008FCF8

Command handler: runs the D_800C9FCC handler of the command, for all targets when the unit is
character 2 with force set
================
*/
s32 func_8008FCF8( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        Snd_Play( 0x180000 );
    }
    if ( unit->force == 1 && unit->slot == 2 ) {
        return D_800C9FCC[unit->cmd->action]( ctx, unit, obj, 1 );
    }
    return D_800C9FCC[unit->cmd->action]( ctx, unit, obj, 0 );
}

/*
================
func_8008FDC0

Command handler: runs the battle overlay handler of the command
================
*/
s32 func_8008FDC0( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    u8 index;

    if ( unit->step == 0 ) {
        Snd_Play( 0x180000 );
    }
    index = unit->cmd->action % 21;
    return D_800CA2A0[index]( ctx, unit, obj );
}

/*
================
func_8008FE78

Starts an effect of kind for the unit in its effect slot slot, with n entries placed at the unit
(mode 0: unk_168, 1: unk_178 raised 0x1400, 2: unk_168 raised by 0x1000 and the unit's
height); when the slot already holds one, moves its entries to the unit instead. Returns the
slot's effect, NULL when none could start
================
*/
btlEffect_t *func_8008FE78( btlCtx_t *ctx, btlUnit_t *unit, s32 slot, s32 n,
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
            entries[i].unk_1 = arg5;
            entries[i].unk_3 = arg6;
            if ( mode == 0 ) {
                Btl_GetUnitPos( &entries[i].move.from, unit, 0 );
            } else if ( mode == 1 ) {
                Btl_GetUnitAimPos( &entries[i].move.from, unit, -0x1400 );
            } else {
                Btl_GetUnitPos( &entries[i].move.from, unit, 0 );
                entries[i].move.from.vy -= 0x1000 + func_80071AF4( unit );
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
func_80090054

Ends the effect in the unit's effect slot slot (its timer to 1); returns NULL for the slot
================
*/
btlEffect_t *func_80090054( btlCtx_t *ctx, btlUnit_t *unit, s32 slot )
{
    if ( unit->effects[slot] != NULL ) {
        unit->effects[slot]->timer = 1;
    }
    return NULL;
}

/*
================
func_8009007C

Keeps the unit's state effects in step with its state bits (2-6, 8 and 0x19, in effect slots
2-6, 0 and 1): starts or moves the effect of each bit that is set, ends the others; all end
while the unit's record has flag 0x1 clear
================
*/
void func_8009007C( btlCtx_t *ctx, btlUnit_t *unit )
{
    // decision Q: 2 effect entries (0x80, the type func_8008FE78 fills); without them the frame is
    // 0x38. EU (cdk) keeps the same 0x80 (make eucheck: source)
    btlEffectEntry_t entries[2];            // R36: declared, unused
    s32 shown;

    shown = btlObjs[unit->objId].flags & 0x1;
    if ( shown && Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
        unit->effects[2] = func_8008FE78( ctx, unit, 2, 1, 0xC, 0x4F, 0, 0, 2 );
    } else {
        unit->effects[2] = func_80090054( ctx, unit, 2 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
        unit->effects[3] = func_8008FE78( ctx, unit, 3, 1, 0xC, 0xD, 0, 0, 2 );
    } else {
        unit->effects[3] = func_80090054( ctx, unit, 3 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
        unit->effects[4] = func_8008FE78( ctx, unit, 4, 2, 0xC, 0xE, 0, 3, 1 );
    } else {
        unit->effects[4] = func_80090054( ctx, unit, 4 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_AMNESIA ) ) {
        unit->effects[5] = func_8008FE78( ctx, unit, 5, 1, 0x8, 0xF, 0, 1, 1 );
    } else {
        unit->effects[5] = func_80090054( ctx, unit, 5 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_BAD_OMEN ) ) {
        unit->effects[6] = func_8008FE78( ctx, unit, 6, 1, 0xC, 0x10, 0, 3, 2 );
    } else {
        unit->effects[6] = func_80090054( ctx, unit, 6 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
        unit->effects[0] = func_8008FE78( ctx, unit, 0, 1, 0x8, 0x11, 0, 1, 1 );
    } else {
        unit->effects[0] = func_80090054( ctx, unit, 0 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_PRISON ) ) {
        unit->effects[1] = func_8008FE78( ctx, unit, 1, 1, 0x2, 0x5C, 0x10, 4, 0 );
    } else {
        unit->effects[1] = func_80090054( ctx, unit, 1 );
    }
}

/*
================
func_800903C0

Runs func_8009007C on every party member and every unit of the groups in unk_54, when
D_800D2C50 bit 30 is set, btlLoadState is -1 and the battle state is 6 or later
================
*/
void func_800903C0( u_long **ot, s32 buf )
{
    btlCtx_t *ctx;
    btlGroup_t *group;
    s32 i;
    s32 j;

    ctx = btlCtx;
    if ( ( D_800D2C50 & 0x40000000 ) && btlLoadState == -1 && ctx->state >= 6 ) {
        for ( i = 0; i < partySize; i++ ) {
            func_8009007C( ctx, &ctx->party->unit[partyList.ids[i]] );
        }
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                func_8009007C( ctx, &group->unit[group->ids[j]] );
            }
        }
    }
}

/*
================
func_80090540

Plays battleMenuRing.unk_6 (low byte) with Snd_Play, unless it is -1
================
*/
void func_80090540( void )
{
    if ( battleMenuRing.sound != -1 ) {
        Snd_Play( ( battleMenuRing.sound & 0xFF ) | 0x80000 );
        Snd_Play( 0x180000 );
    }
}

/*
================
func_80090584

x of window index's placement in D_800CA3A8
================
*/
s32 func_80090584( s32 index )
{
    return D_800CA3A8[index].rect.x;
}

/*
================
func_8009059C

Shows (on) or hides a sprite: flags 0x3801
================
*/
void func_8009059C( menuSprite_t *sprite, s32 on )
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
func_80090624

Shows or hides the first (group 1) or the last (group 2) five sprites of D_8012F390
================
*/
void func_80090624( s32 group, s32 on )
{
    s32 i;

    switch ( group ) {
    case 1:
        for ( i = 0; i < 5; i++ ) {
            func_8009059C( &D_8012F390[i], on );
        }
        break;
    case 2:
        for ( i = 5; i < 10; i++ ) {
            func_8009059C( &D_8012F390[i], on );
        }
        break;
    }
}

/*
================
func_800906C8

Closes the battle menus by the bits of flags: 0x1 resets the menu record and closes the open
windows, 0x2 hides both sprite groups, 0x4 restores the party saved in D_800DD2D8. win is unused
================
*/
void func_800906C8( menuWindow_t *win, s32 flags )
{
    s32 i;
    menuWindow_t *open;

    if ( flags & 0x1 ) {
        menuRing->state = 0;
        D_800D2C50 &= ~0x8000005;
        for ( i = 0; i < windowCount; i++ ) {
            open = windowList[windowOrder[i]];
            if ( open->flags & WINF_SHOWN ) {
                open->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                open->dispatch( WINMSG_CLOSE, open );
            }
        }
    }
    if ( flags & 0x2 ) {
        func_80090624( 1, 0 );
        func_80090624( 2, 0 );
    }
    if ( flags & 0x4 ) {
        Btl_CopyPartyList();
        gameState.party = D_800DD2D8;
    }
}

/*
================
func_80090810

Moves the cursor (D_800D2AE8, D_800D2AEC) over a 3x3 grid by the pad bits (0x4000 up, 0x8000
down, 0x10000 left, 0x20000 right) and returns the entry under it, of the second grid when alt
is set. An empty corner (-1) pulls the cursor back to the middle row or column it came from
================
*/
s32 func_80090810( s32 pad, s32 alt )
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

    col = D_800D2AE8;
    row = D_800D2AEC;
    if ( pad & 0x4000 ) {
        D_800D2AEC = row - 1;
    } else if ( pad & 0x8000 ) {
        D_800D2AEC = row + 1;
    } else if ( pad & 0x10000 ) {
        D_800D2AE8 = col - 1;
    } else if ( pad & 0x20000 ) {
        D_800D2AE8 = col + 1;
    }
    if ( D_800D2AE8 < 0 ) {
        D_800D2AE8 = 0;
    }
    if ( D_800D2AE8 > 2 ) {
        D_800D2AE8 = 2;
    }
    if ( D_800D2AEC < 0 ) {
        D_800D2AEC = 0;
    }
    if ( D_800D2AEC > 2 ) {
        D_800D2AEC = 2;
    }
    if ( alt ) {
        if ( altGrid[D_800D2AEC][D_800D2AE8] == -1 ) {
            if ( row == 1 ) {
                D_800D2AE8 = 1;
            }
            if ( col == 1 ) {
                D_800D2AEC = 1;
            }
        }
        return altGrid[D_800D2AEC][D_800D2AE8];
    }
    if ( grid[D_800D2AEC][D_800D2AE8] == -1 ) {
        if ( row == 1 ) {
            D_800D2AE8 = 1;
        }
        if ( col == 1 ) {
            D_800D2AEC = 1;
        }
    }
    return grid[D_800D2AEC][D_800D2AE8];
}

/*
================
func_80090A9C

Sets up the D_8012F390 sprites and the battleMenuWindows windows of the battle menus from their tables
================
*/
void func_80090A9C( void )
{
    s32 i;

    menuRing = &battleMenuRing;
    battleMenuRing.state = 0;
    battleMenuRing.icon = 0;
    battleMenuRing.blink = 0;
    Menu_ClearState( &battleMenuState );
    for ( i = 0; i < 10; i++ ) {
        Menu_AddSprite( &D_8012F390[i], &D_800DCCE8[i], D_800CA2F4[i].pos, D_800CA2F4[i].tex );
        D_8012F390[i].menu = D_800CA2F4[i].menu;
        D_8012F390[i].help = D_800CA2F4[i].help;
    }
    for ( i = 0; i < 11; i++ ) {
        Menu_AddWindow( &battleMenuWindows[i], D_800CA3A8[i].dispatch, &D_800CA3A8[i].rect,
                        D_800CA3A8[i].flags | PANELF_INSTANT );
    }
}

/*
================
func_80090C0C

Runs the battle command menu for one frame (the battle twin of 472B0's Menu_RunMainMenu). States
(menuRing->unk_0): 0 waits for the party's turn (ctx->flags bit 2) and opens the first ring,
1 picks one of its commands (sprites 0-4: Fight, Equip, Unit, Auto Battle, Run; captions
btlCmdCaptions), 2 runs the window of that command, 3 picks a command of the second ring (sprites
5-9: Attack, Force, Skill, Item, Defend) for the party member in menuState->unk_2, 4 runs the
window of that command and moves on to the next member. The pad bits 0x1..0x8 hold a direction,
0x200000 selects, 0x80000 goes back, 0x10 shows the caption. noRun is 1 when the battle cannot
be run from (D_800D2C50 bit 1, "Can't run from this battle!"), 2 when every party member is out
(state bits 3, 8 or 9, "Unable to run!!!")
================
*/
void func_80090C0C( s32 pad )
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
    if ( !( D_800D2C50 & 0x40000000 ) ) {
        return;
    }
    menuRing = &battleMenuRing;
    menuState = &battleMenuState;
    noRun = 0;
    if ( D_800D2C50 & 0x2 ) {
        noRun = 1;
    } else {
        // RULE-EXCEPTION: R30, j counts here and holds a window index in the window loops:
        // retail keeps both in one saved register ($s1, which the index alone, live across no
        // call, would not get); a separate count local reallocates the whole function
        j = 0;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            bits = ctx->party->unit[id].stateBits;
            if ( Btl_TestBit( bits, 3 ) || Btl_TestBit( bits, 8 )
                 || Btl_TestBit( bits, 9 ) ) {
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
            D_800DD2D8 = gameState.party;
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
            D_800D2C50 |= 0x4;
            func_80090624( 1, 1 );
            func_80090624( 2, 0 );
            menuRing->state = 1;
            menuRing->icon = menuState->icon;
            D_800D2AEC = 1;
            D_800D2AE8 = 1;
            menuRing->blink = 0;
            win = &battleMenuWindows[0];
            win->flags = WINF_SHOWN;
            win->dispatch( WINMSG_OPEN, win );
            win = &battleMenuWindows[8];
            win->flags = WINF_SHOWN;
            win->dispatch( WINMSG_OPEN, win );
        }
        break;

    case 1:
        D_800D2C50 &= ~0x8000000;
        menuState->icon = menuRing->icon;
        // RULE-EXCEPTION: R30, i keeps the previous command until the loop below: retail holds
        // it in the loop counter's register ($s3); a separate local (any declaration order, s16
        // as well) gets $s0
        i = menuRing->icon;
        if ( ctx->pressed & 0xF ) {
            Snd_Play( 0 );
        }
        if ( gameSettings.cmdCursorFixed != 0 ) {
            menuRing->icon = func_80090810( pad, 0 );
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
        menuRing->blink = ( menuRing->blink + D_800D300C ) & 0x1F;
        for ( i = 0; i < 5; i++ ) {
            if ( i == menuRing->icon ) {
                D_8012F390[i].flags |= SPRF_RAISE;
                if ( menuRing->blink < 0x10 ) {
                    Menu_SetSpriteBright( &D_8012F390[i], 0xFF, 0 );
                    Menu_SetSpriteSize( &D_8012F390[i], D_800D300C + 0x12, D_800D300C + 0x12 );
                }
            } else {
                Menu_SetSpriteBright( &D_8012F390[i], 0x70, 0 );
            }
        }
        if ( pad & 0x200000 ) {
            if ( D_8012F390[menuRing->icon].menu == MENU_RUN ) {
                Menu_CloseHelp();
                if ( noRun ) {
                    Snd_Play( 3 );
                    break;
                }
                Snd_Play( 1 );
                // BUG: win is not set on this path (nor in the other calls of state 1 and 3
                // that pass it before assigning it); none of the callees reads it
                Btl_PickRun( win );
                func_800906C8( win, 7 );
                break;
            }
            Menu_CloseHelp();
            Snd_Play( 1 );
            if ( D_8012F390[menuRing->icon].menu == MENU_FIGHT ) {
                Btl_PickFight( win );
                func_80090624( 1, 0 );
                func_80090624( 2, 1 );
                D_800D2AEC = 1;
                D_800D2AE8 = 1;
                menuRing->state = 3;
                menuRing->icon = 5;
                menuRing->blink = 0;
                menuState->slot = Btl_FindReadyMember( win, 0, 1 );
                if ( menuState->slot == -1 ) {
                    Btl_ForEachUnit( ctx, UNITS_CLEAR_CMDS );
                    Btl_ForEachUnit( ctx, UNITS_CANCEL_FORCE );
                    func_800906C8( win, 7 );
                } else {
                    win = &battleMenuWindows[7];
                    win->flags = WINF_SHOWN | WINF_FOCUS;
                    win->dispatch( WINMSG_OPEN, win );
                    Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                    Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                }
                D_800D2F08 = 0;
                break;
            }
            menuRing->state = 2;
            D_800D2C50 |= 0x8000000;
            func_80090624( 1, 0 );
            switch ( D_8012F390[menuRing->icon].menu ) {
            case 4:
            case 6:
                win = &battleMenuWindows[0];
                break;
            case 9:
                win = &battleMenuWindows[9];
                break;
            }
            win->menu = D_8012F390[menuRing->icon].menu;
            win->flags = WINF_SHOWN | WINF_FOCUS | 0x100;
            win->dispatch( WINMSG_OPEN, win );
        } else {
            if ( pad & 0x40000 ) {
                menuHelp->shown = 0;
            }
            if ( menuHelp->shown >= 0 ) {
                if ( pad & 0x10 ) {
                    Menu_OpenHelp( btlCmdCaptions[D_8012F390[menuRing->icon].help],
                                   menuState->icon != menuRing->icon
                                       || menuHelp->shown == 0,
                                   24, 190, 272, 32, PANELF_INSTANT );
                } else if ( menuRing->icon == 4 && noRun ) {
                    Menu_OpenHelp( btlMessages[noRun == 1 ? BTL_MSG_NO_RUN : BTL_MSG_CANT_RUN], 1, 24, 190, 272, 32,
                                   PANELF_INSTANT );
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
                func_800906C8( other, 3 );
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
            func_80090624( 1, 1 );
        }
        break;

    case 3:
        D_800D2C50 &= ~0x8000000;
        menuState->icon = menuRing->icon;
        id = partyList.ids[menuState->slot];
        i = menuRing->icon;        // the previous command, as in state 1
        if ( ctx->pressed & 0xF ) {
            Snd_Play( 0 );
        }
        if ( gameSettings.cmdCursorFixed != 0 ) {
            menuRing->icon = func_80090810( pad, 1 );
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
        menuRing->blink = ( menuRing->blink + D_800D300C ) & 0x1F;
        for ( i = 5; i < 10; i++ ) {
            if ( i == menuRing->icon ) {
                D_8012F390[i].flags |= SPRF_RAISE;
                if ( menuRing->blink < 0x10 ) {
                    Menu_SetSpriteBright( &D_8012F390[i], 0xFF, 0 );
                    Menu_SetSpriteSize( &D_8012F390[i], D_800D300C + 0x12, D_800D300C + 0x12 );
                }
            } else {
                Menu_SetSpriteBright( &D_8012F390[i], 0x70, 0 );
            }
        }
        if ( pad & 0x200000 ) {
            if ( D_8012F390[menuRing->icon].menu == MENU_DEFEND ) {
                Snd_Play( 1 );
                switch ( D_800D2F08 ) {
                case 0:
                    Btl_PickDefend( win, menuState->slot, 1 );
                    break;
                case 1:
                    Btl_PickDefend( win, menuState->slot, 0 );
                    D_800D2F08 = 2;
                    break;
                case 2:
                    Btl_PickDefend( win, menuState->slot, 2 );
                    D_800D2F08 = 0;
                    break;
                }
                Menu_CloseHelp();
                win = &battleMenuWindows[7];
                windowStackDepth = 0;
                win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                win->dispatch( WINMSG_UPDATE, win );
                win->dispatch( WINMSG_CLOSE, win );
                if ( Btl_FindReadyMember( win, menuState->slot + 1, 1 ) == -1 && D_800D2F08 == 0 ) {
                    Btl_CountMemberDefends( win, menuState->slot );
                    func_800906C8( win, 7 );
                    break;
                }
                func_80090624( 2, 1 );
                D_800D2AEC = 1;
                D_800D2AE8 = 1;
                menuRing->state = 3;
                menuRing->blink = 0;
                if ( D_800D2F08 == 0 ) {
                    Btl_CountMemberDefends( win, menuState->slot );
                    menuState->slot = Btl_FindReadyMember( win, menuState->slot + 1, 1 );
                    Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                    Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                } else {
                    Btl_ClearCmd( win, 4, partyList.ids[menuState->slot], 0 );
                }
                win = &battleMenuWindows[7];
                win->flags = WINF_SHOWN | WINF_FOCUS;
                win->dispatch( WINMSG_OPEN, win );
            } else if ( menuRing->icon == 6 && ctx->party->unit[id].forceCost ) {
                Snd_Play( 3 );
                break;
            } else {
                Snd_Play( 1 );
                Menu_CloseHelp();
                menuRing->state = 4;
                D_800D2C50 |= 0x8000000;
                func_80090624( 2, 0 );
                switch ( D_8012F390[menuRing->icon].menu ) {
                case 1:
                    win = &battleMenuWindows[1];
                    break;
                case 3:
                    win = &battleMenuWindows[3];
                    break;
                case 10:
                    win = &battleMenuWindows[10];
                    break;
                case 60:
                    win = &battleMenuWindows[8];
                    break;
                }
                win->menu = D_8012F390[menuRing->icon].menu;
                win->flags = WINF_SHOWN | WINF_FOCUS | 0x200;
                win->dispatch( WINMSG_OPEN, win );
                win = &battleMenuWindows[7];
                win->flags &= ~WINF_FOCUS;
                win->dispatch( WINMSG_UPDATE, win );
                break;
            }
        }
        if ( pad & 0x80000 ) {
            Menu_CloseHelp();
            if ( ctx->party->unit[id].forceCost && D_800D2F08 != 2 ) {
                Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                D_800D2F08 = 0;
            } else if ( Btl_FindReadyMember( win, menuState->slot - 1, -1 ) == -1
                        && D_800D2F08 == 0 ) {
                Snd_Play( 2 );
                func_80090624( 1, 1 );
                func_80090624( 2, 0 );
                win = &battleMenuWindows[7];
                D_800D2AEC = 1;
                D_800D2AE8 = 1;
                menuRing->state = 1;
                menuRing->icon = 0;
                menuRing->blink = 0;
                win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                win->dispatch( WINMSG_UPDATE, win );
                win->dispatch( WINMSG_CLOSE, win );
                break;
            } else {
                func_80090624( 2, 1 );
                win = &battleMenuWindows[7];
                D_800D2AEC = 1;
                D_800D2AE8 = 1;
                menuRing->state = 3;
                menuRing->blink = 0;
                win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                win->dispatch( WINMSG_UPDATE, win );
                win->dispatch( WINMSG_CLOSE, win );
                if ( D_800D2F08 != 0 ) {
                    Btl_ClearCmd( win, 4, partyList.ids[menuState->slot], 1 );
                    D_800D2F08 = 1;
                } else {
                    menuState->slot = Btl_FindReadyMember( win, menuState->slot - 1, -1 );
                    Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                    Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                }
                win = &battleMenuWindows[7];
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
                Menu_OpenHelp( btlCmdCaptions[D_8012F390[menuRing->icon].help],
                               menuState->icon != menuRing->icon || menuHelp->shown == 0,
                               24, 190, 272, 32, PANELF_INSTANT );
            } else if ( menuRing->icon == 6 && ctx->party->unit[id].forceCost ) {
                Menu_OpenHelp( D_8001D5F4, 1, 24, 190, 272, 32, PANELF_INSTANT );
            } else {
                Menu_CloseHelp();
            }
        }
        // fall through
    case 4:
        D_800D2F28 = 0;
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
                D_800D2C50 &= ~0x8000000;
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
                case 10:
                    break;
                case 60:
                    switch ( D_800D2F08 ) {
                    case 0:
                        Btl_PickAttack( win, menuState->slot, 1 );
                        break;
                    case 1:
                        Btl_PickAttack( win, menuState->slot, 0 );
                        D_800D2F08 = 2;
                        break;
                    case 2:
                        Btl_PickAttack( win, menuState->slot, 2 );
                        D_800D2F08 = 0;
                        break;
                    }
                    break;
                case 1:
                    if ( D_800D2F08 == 1 ) {
                        D_800D2F08 = 2;
                    } else {
                        D_800D2F08 = 0;
                    }
                    break;
                case 3:
                    if ( D_800D2F08 == 1 ) {
                        D_800D2F08 = 2;
                    } else {
                        D_800D2F08 = 0;
                    }
                    break;
                }
                if ( Btl_FindReadyMember( win, menuState->slot + 1, 1 ) == -1 && D_800D2F08 == 0 ) {
                    Btl_CountMemberDefends( win, menuState->slot );
                    func_800906C8( win, 7 );
                } else {
                    func_80090624( 2, 1 );
                    win = &battleMenuWindows[0];
                    win->flags = WINF_SHOWN;
                    win->dispatch( WINMSG_OPEN, win );
                    win = &battleMenuWindows[8];
                    win->flags = WINF_SHOWN;
                    win->dispatch( WINMSG_OPEN, win );
                    D_800D2AEC = 1;
                    D_800D2AE8 = 1;
                    menuRing->state = 3;
                    menuRing->blink = 0;
                    if ( D_800D2F08 == 0 ) {
                        Btl_CountMemberDefends( win, menuState->slot );
                        menuState->slot = Btl_FindReadyMember( win, menuState->slot + 1, 1 );
                        Btl_ClearCmds( win, 4, partyList.ids[menuState->slot] );
                        Btl_CancelForce( win, 4, partyList.ids[menuState->slot] );
                    } else {
                        Btl_ClearCmd( win, 4, partyList.ids[menuState->slot], 0 );
                    }
                    win = &battleMenuWindows[7];
                    win->flags = WINF_SHOWN | WINF_FOCUS;
                    win->dispatch( WINMSG_OPEN, win );
                }
            }
            handled++;
            break;
        }
        if ( handled == 0 ) {
            func_80090624( 2, 1 );
            menuRing->state = 3;
            menuRing->blink = 0;
            win = &battleMenuWindows[7];
            win->flags = WINF_SHOWN | WINF_FOCUS;
            win->dispatch( WINMSG_OPEN, win );
        }
        break;
    }
}

/*
================
func_80092928

Window handler 1 (open)
================
*/
void func_80092928( menuWindow_t *win )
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
        D_800D2AF4 = D_800D2AF0 = Btl_CountMonsters();
    } else {
        D_800D2AF4 = 4;
        D_800D2AF0 = ctx->groups.count;
    }
    Btl_ListMonsters( D_800D2AF8, D_800D2B00, ctx );
    Menu_OpenWindow( win, D_800D2AF0_panels, 0 );
}

/*
================
func_80092A10

Window handler 2 (release): releases the window (no panels)
================
*/
void func_80092A10( menuWindow_t *win )
{
    Menu_CloseWindow( win, D_800D2AF0_panels, 0 );
}

/*
================
func_80092A38

Window handler 3 (update): modes 800/801 pick a party slot, 802/803 a second one (as 827E4's
Btl_PartyWinUpdate, with this window's D_800D2AF0 x D_800D2AF4 grid and Btl_PickMonsterTarget)
================
*/
s32 func_80092A38( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 id;
    s32 result;

    D_800D2F28 = 1;
    id = partyList.ids[menuState->slot];
    ctx = btlCtx;
    D_800D2C50 |= 0x02000000;
    result = 0;
    switch ( win->mode ) {
    case 800:
        menuState->slot = win->cursor[0];
        switch ( Menu_MoveCursor( win, D_800D2AF0, D_800D2AF4, 1, 0 ) ) {
        case CURSOR_PICK:
            D_800D2F28 = 0;
            D_800D2C50 &= ~0x02000000;
            switch ( win->menu ) {
            case MENU_SKILL:
                result = WINR_OPEN | 3;
                break;
            case MENU_EQUIP:
                result = WINR_OPEN | 4;
                break;
            case MENU_AUTO_BATTLE:
                result = WINR_OPEN | 6;
                break;
            case MENU_STATUS:
                result = WINR_OPEN | 7;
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
            D_800D2F28 = 0;
            win->mode = 0;
            D_800D2C50 &= ~0x02000000;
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
        switch ( Menu_MoveCursor( win, D_800D2AF0, D_800D2AF4, 1, 1 ) ) {
        case CURSOR_PICK:
            D_800D2F28 = 0;
            win->mode = 803;
            D_800D2C50 &= ~0x02000000;
            result = WINR_ACTION | WINR_EXIT;
            switch ( win->menu ) {
            case MENU_FORCE:
                if ( id == CHAR_CECILIA && ctx->party->unit[CHAR_CECILIA].force == FORCE_DUAL_CAST
                     && !( win->flags & 0x1000 ) ) {
                    result = WINR_OPEN | 0x1200 | 3;
                    Btl_PickMonsterTarget( win, D_800D2AF8, D_800D2B00, menuState->slot, 1 );
                } else {
                    Btl_PickMonsterTarget( win, D_800D2AF8, D_800D2B00, menuState->slot, 0 );
                }
                break;
            case MENU_SKILL:
            case MENU_ATTACK:
                if ( D_800D2F08 == 1 ) {
                    Btl_PickMonsterTarget( win, D_800D2AF8, D_800D2B00, menuState->slot, 1 );
                } else {
                    Btl_PickMonsterTarget( win, D_800D2AF8, D_800D2B00, menuState->slot, 0 );
                }
                break;
            }
            break;
        case CURSOR_CANCEL:
            result = WINR_BACK;
            D_800D2F28 = 0;
            D_800D2C50 &= ~0x02000000;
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
func_80092E0C

Window handler 4 (draw): the groups' names and sizes, the cursor box of modes 800-802 and the
cursor sprites over the units it points at
================
*/
s32 func_80092E0C( menuWindow_t *win, u_long *ot )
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
        textSpacing.unk_0 = -8;
        Menu_Printf( 10, i * 12 + 9, textColour, 0, monsterNames[group->name] );
        textSpacing.unk_0 = 8;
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
                Menu_DrawCursor( 8, D_800D2AF8[win->cursor[1]] * 12 + 9, 96, 12, 2 );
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
                g = ctx->groups.ids[D_800D2AF8[win->cursor[1]]];
                s = ctx->groups.group[g].ids[D_800D2B00[win->cursor[1]]];
                Btl_DrawTargetCursor( ot, panel, ctx->groups.group[g].unit[s].objId, -1 );
            }
        }
        Menu_SetTPage( 0x380, 0x100 );
    }
}

/*
================
func_800933A8

Window message dispatcher: runs handler msg of D_800CA458 (no panels, no rects)
================
*/
void func_800933A8( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800CA458[msg]( win, arg2, arg3, D_800D2AF0_panels, D_800CA458_rects, 0, 8 );
}
