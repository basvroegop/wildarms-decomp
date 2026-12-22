// btl_monsterwin.c -- the battle menu's monsters' window (BTLWIN_MONSTERS): picks the target of a
// command (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x81D08 of WILDARMS.EXE; split from btl_menu.c (formerly 7EDCC.c) in lane
// 140. The cut is shown by EU's object layout (the static monsterWinCount follows btl_menu's common
// battleMenuRing), see reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

// This unit's .sbss, reached through $gp
s32 monsterWinCount;    // the window's entries, monsters or groups, and its rows
s32 monsterWinRows;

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
