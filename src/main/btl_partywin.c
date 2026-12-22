// btl_partywin.c -- the battle menu's party window (battleMenuWindows[0]): the members with their
// HP and MP, picked as the member whose Skill, Equip, Auto Battle or Status window opens, or as the
// target of an item, a skill or a Force (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x827E4 of WILDARMS.EXE, formerly 827E4.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

/* ===== The party window ===== */

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;

/*
================
Btl_PartyWinOpen

WINMSG_OPEN: with window flag 0x100 mode 900 picks the member whose window opens (from the
member under the ring), with 0x200 mode 902 picks a target
================
*/
void Btl_PartyWinOpen( menuWindow_t *win )
{
    win->mode = 0;
    if ( win->flags & 0x100 ) {
        win->mode = 900;
        win->top = 0;
        win->cursor[0] = menuState->slot;
    }
    if ( win->flags & 0x200 ) {
        win->mode = 902;
        win->top = 0;
        win->cursor[1] = 0;
    }
    Menu_OpenWindow( win, btlPartyWinPanels, 0 );
}

/*
================
Btl_PartyWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Btl_PartyWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, btlPartyWinPanels, 0 );
}

/*
================
Btl_PartyWinUpdate

WINMSG_UPDATE: mode 900 moves menuState slot and opens the window of the menu (win->menu) for
that member, 901 waits under it; mode 902 moves the second cursor (menuState target) and makes
the pick (Btl_PickPartyTarget), 903 waits. Cecilia's Dual Cast opens her skill window
a second time with flag 0x1000; backing out of that second window comes back here
================
*/
s32 Btl_PartyWinUpdate( menuWindow_t *win )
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
    case 900:
        menuState->slot = win->cursor[0];
        switch ( Menu_MoveCursor( win, partySize, 3, 1, 0 ) ) {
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
                win->mode = 901;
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
    case 901:
        win->mode = 900;
        break;
    case 902:
        menuState->target = win->cursor[1];
        switch ( Menu_MoveCursor( win, partySize, 3, 1, 1 ) ) {
        case CURSOR_PICK:
            pickingTarget = 0;
            win->mode = 903;
            runFlags &= ~RUNF_TARGET_KEYS;
            result = WINR_ACTION | WINR_EXIT;
            switch ( win->menu ) {
            case MENU_FORCE:
                if ( id == CHAR_CECILIA && ctx->party->unit[CHAR_CECILIA].force == FORCE_DUAL_CAST
                     && !( win->flags & 0x1000 ) ) {
                    result = WINR_OPEN | 0x1200 | MENU_SKILL;
                    Btl_PickPartyTarget( win, menuState->slot, 1 );
                } else {
                    Btl_PickPartyTarget( win, menuState->slot, 0 );
                }
                break;
            case MENU_ITEM:
            case MENU_SKILL:
                if ( doubleAttackStep == 1 ) {
                    Btl_PickPartyTarget( win, menuState->slot, 1 );
                } else {
                    Btl_PickPartyTarget( win, menuState->slot, 0 );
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
                win->mode = 903;
                result = WINR_BACK | 0x1000;
            }
            break;
        case CURSOR_SCROLL:
            break;
        }
        break;
    case 903:
        win->mode = 902;
        break;
    }
    return result;
}

/*
================
Btl_PartyWinDraw

WINMSG_DRAW: per party member the name (coloured by Menu_CharColour) and the two
value pairs coloured by Menu_ValueColour, the cursor box of modes 900-902 and the cursor sprites
over the members it points at
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail leaves the
// delay slots of the two unk_20 tests empty because $v0 is live at the exit; decision A)
s32 Btl_PartyWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t      *panel;
    gameChar_t      *ch;
    s32             id;
    s32             i;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;

    panel = &win->panel;
    if ( panel->state != PANEL_OPEN ) {
        return;
    }
    Menu_SetDrawTarget( ot, panel );
    if ( !( win->flags & WINF_FOCUS ) && menuState->slot >= 0 ) {
        win->cursor[0] = menuState->slot;
    }
    for ( i = 0; i < partySize; i++ ) {
        Menu_DrawSprt( 8, i * 21 + 20, 16, 8, 40, 0, 0x3C0, 0x107 );
        Menu_DrawSprt( 48, i * 21 + 20, 16, 8, 40, 8, 0x3C0, 0x107 );
    }
    Menu_SetTPage( 0x380, 0x100 );
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        textSpacing.advance = -8;
        ch = &gameState.chars[id];
        Menu_Printf( 12, i * 21 + 7, Menu_CharColour( ch ), 0, "%8s", charNames[id] );
        textSpacing.advance = 6;
        Menu_Printf( 24, i * 21 + 20, Menu_ValueColour( ch->hp, ch->maxHp ), 1, "%4d",
                     ch->hp );
        Menu_Printf( 64, i * 21 + 20, Menu_ValueColour( ch->mp, ch->maxMp ), 1, "%4d",
                     ch->mp );
    }
    Menu_SetTPage( 0x3C0, 0x100 );
    if ( win->mode != 0 ) {
        if ( win->mode == 900 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                Menu_DrawCursor( 8, 8, 80, partySize * 21, 2 );
            } else {
                Menu_DrawCursor( 8, win->cursor[0] * 21 + 8, 80, 21, 2 );
            }
        }
        if ( win->mode == 901 ) {
            Menu_DrawCursor( 8, win->cursor[0] * 21 + 8, 80, 21, 9000 );
        }
        if ( win->mode == 902 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                Menu_DrawCursor( 8, 8, 80, partySize * 21, 2 );
            } else {
                Menu_DrawCursor( 8, win->cursor[1] * 21 + 8, 80, 21, 2 );
            }
        }
    }
    if ( win->mode != 0 ) {
        if ( win->mode == 900 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                for ( i = 0; i < partySize; i++ ) {
                    Btl_DrawTargetCursor( ot, panel, partyList.ids[i], 0 );
                }
            } else {
                Btl_DrawTargetCursor( ot, panel, partyList.ids[win->cursor[0]], 0 );
            }
        }
        if ( win->mode == 901 ) {
            Btl_DrawTargetCursor( ot, panel, partyList.ids[win->cursor[0]], 0 );
        }
        if ( win->mode == 902 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                for ( i = 0; i < partySize; i++ ) {
                    Btl_DrawTargetCursor( ot, panel, partyList.ids[i], 0 );
                }
            } else {
                Btl_DrawTargetCursor( ot, panel, partyList.ids[win->cursor[1]], 0 );
            }
        }
        Menu_SetTPage( 0x380, 0x100 );
    }
}

RECT btlPartyWinRects[] = {};
menuWindowHandler_t btlPartyWinHandlers[6] = {
    Menu_WinSetup,
    Btl_PartyWinOpen,
    Btl_PartyWinClose,
    Btl_PartyWinUpdate,
    Btl_PartyWinDraw,
    Menu_WinDrawPanels
};

/*
================
Btl_PartyWindow

battleMenuWindows[0]'s dispatcher: runs handler msg of btlPartyWinHandlers (no panels, no rects)
================
*/
void Btl_PartyWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlPartyWinHandlers[msg]( win, arg2, arg3, btlPartyWinPanels, btlPartyWinRects, 0, 1 );
}
