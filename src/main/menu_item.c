// menu_item.c -- the main menu's Item window with its item menu ("Use/Trade", "Arrange") (invented
// names, R7). Split off menu_party by its own copy of "%2d" (boundary evidence in reports/units.md)
// Starts at file offset 0x4A38C of WILDARMS.EXE, formerly 4A38C.c and until lane 140 the first half
// of menu_skill.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s32 itemWinEntries;

/* ===== The Item window ===== */

/*
================
Menu_CanUseItemHere

Returns 0 if item id cannot be used here, else 1: the "Magic Map" only on a world map, the
"Ocarina" only there and on foot
================
*/
s32 Menu_CanUseItemHere( s32 id )
{
    s32 ok;

    ok = 1;
    switch ( id ) {
    case ITEM_MAGIC_MAP:
        if ( worldMode == 0 ) {
            ok = 0;
        }
        break;
    case ITEM_OCARINA:
        if ( !( worldMode & 1 ) || gameState.player->vehicle != 0 ) {
            ok = 0;
        }
        break;
    }
    return ok;
}

/*
================
Menu_ItemWinOpen

WINMSG_OPEN: mode 100 at the list's last place (menuState itemTop, itemSlot), the list filled
================
*/
void Menu_ItemWinOpen( menuWindow_t *win )
{
    win->mode = 100;
    win->top = menuState->itemTop;
    win->cursor[0] = menuState->itemSlot;
    Menu_OpenWindow( win, noPanels, 0 );
    Menu_FillItemList( win );
    menuListShown = itemWinEntries = ( win->panel.rect.h - 16 ) / 12 * 2;
}

/*
================
Menu_ItemWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Menu_ItemWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

/*
================
Menu_ItemWinUpdate

WINMSG_UPDATE: the item list (menuListIds). Mode 100 picks an entry, mode 101 picks a second one:
the same entry is used (mode 102; the "Bullet Clip" and the "Secret Sign" open the Skill window of
Rudy or Jack, other items the party window when they need a target), another one swaps the two in
gameState.items/itemCounts. Cancelling mode 100 opens the item menu (mode 103)
================
*/
s32 Menu_ItemWinUpdate( menuWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    s32 b;
    s32 id;
    s32 n;
    u8 idB;
    u8 countB;
    char *text;

    refresh = 0;
    menuState->itemTop = win->top;
    cursor = -1;
    menuState->itemSlot = win->cursor[0];
    changed = 0;
    menuState->itemId = menuListIds[win->cursor[0]];
    result = 0;
    switch ( win->mode ) {
    case 100:
        prev = win->cursor[0];
        switch ( Menu_MoveCursor( win, menuListLen, menuListShown / 2, 2, 0 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[0];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            win->mode = 101;
            menuSound = 1;
            win->cursor[1] = win->cursor[0];
            break;
        case CURSOR_CANCEL:
            win->mode = 103;
            result = WINR_OPEN | MAINWIN_ITEM_MENU;
            break;
        case CURSOR_SCROLL:
        case CURSOR_PAGE:
        case CURSOR_NEXT:
        case CURSOR_PREV:
            break;
        }
        break;
    case 101:
        prev = win->cursor[1];
        switch ( Menu_MoveCursor( win, menuListLen, menuListShown / 2, 2, 1 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[1];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            if ( win->cursor[0] == win->cursor[1] ) {
                win->mode = 102;
                if ( menuListCounts[win->cursor[0]] != 0
                     && Game_IsItemUsable( id = menuListIds[win->cursor[0]] ) != 0
                     && Menu_CanUseItemHere( id ) != 0 ) {
                    if ( id == ITEM_BULLET_CLIP || id == ITEM_SECRET_SIGN ) {
                        // Rudy's ARMs or Jack's Fast Draws
                        n = Game_FindInParty( id - ITEM_BULLET_CLIP );
                        if ( n != 0 ) {
                            result = WINR_CLOSE | WINR_OPEN | 0x8000 | MENU_SKILL;
                            menuSound = 1;
                            menuState->slot = n - 1;
                        } else {
                            menuSound = 3;
                        }
                    } else if ( Game_GetItemTarget( id ) != 0 ) {
                        menuSound = 1;
                        result = WINR_OPEN | 0x200;
                        if ( Game_GetItemTarget( id ) & TARGET_PARTY ) {
                            result = WINR_OPEN | 0x600;
                        }
                    } else {
                        result = WINR_ACTION | WINR_EXIT;
                    }
                } else {
                    menuSound = 3;
                }
            } else {
                menuSound = 1;
                win->mode = 100;
                b = win->cursor[1];
                idB = gameState.items[b];
                countB = gameState.itemCounts[b];
                gameState.items[b] = gameState.items[win->cursor[0]];
                gameState.itemCounts[win->cursor[1]] = gameState.itemCounts[win->cursor[0]];
                gameState.items[win->cursor[0]] = idB;
                gameState.itemCounts[win->cursor[0]] = countB;
                refresh = 1;
                win->cursor[0] = win->cursor[1];
            }
            break;
        case CURSOR_CANCEL:
            win->mode = 100;
            win->cursor[0] = win->cursor[1];
            break;
        case CURSOR_SCROLL:
        case CURSOR_PAGE:
        case CURSOR_NEXT:
        case CURSOR_PREV:
            break;
        }
        break;
    case 102:
    case 103:
        win->mode = 100;
        break;
    }
    if ( refresh ) {
        Menu_FillItemList( win );
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        if ( menuListCounts[cursor] != 0 ) {
            text = itemHelp[menuListIds[cursor]];
        } else {
            text = NULL;
        }
        Menu_OpenHelp( text, changed, win->panel.rect.x,
                       win->panel.rect.y + win->panel.rect.h - 32, win->panel.rect.w, 32,
                       PANELF_NO_SHADOW | PANELF_INSTANT );
        menuListShown = itemWinEntries - 4;
        if ( cursor - win->top >= menuListShown ) {
            win->top += 2;
        }
    } else {
        Menu_CloseHelp();
        menuListShown = itemWinEntries;
    }
    return result;
}

/*
================
Menu_GetItemBright

Returns value, halved when entry index of menuListIds cannot be used (in battle: none left or not
usable there)
================
*/
s32 Menu_GetItemBright( s32 index, s32 value )
{
    s32 id;

    id = menuListIds[index];
    if ( runFlags & RUNF_BATTLE ) {
        if ( Btl_GetItemCountLeft( index ) == 0 || Menu_CanUseItem( id ) == 0 ) {
            value /= 2;
            return value;
        }
    } else {
        if ( Game_IsItemUsable( id ) == 0 || Menu_CanUseItemHere( id ) == 0 ) {
            value /= 2;
            return value;
        }
    }
    return value;
}

/*
================
Menu_ItemWinDraw

WINMSG_DRAW: two columns of menuListIds entries from win->top with icon, count and name, the scroll
mark and the cursors
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail fills the last
// bne slot with the cursor's x because $v0 is live at the exit; decision A)
s32 Menu_ItemWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t *panel;
    s32 shade;
    s32 height;
    s32 i;
    s32 slot;
    s32 id;     // RULE-EXCEPTION: R30, also the count and the cursor's y: retail keeps the
                // three in one pseudo (a count local of its own moves a register)
    s32 w;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    panel = &win->panel;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        shade = win->panel.bright;
        if ( win->mode < 103 ) {
            height = ( menuListShown - 2 ) / 2 * 12;
            Menu_DrawScrollMark( ( win->mode == 100 ? win->cursor[0] : win->cursor[1] ) * height
                                 / ( menuListLen - 1 ) + 12 );
        }
        for ( i = 0; i < menuListShown; i++ ) {
            slot = i + win->top;
            if ( menuListCounts[slot] != 0 && slot < 256 ) {
                id = menuListIds[slot];
                panel->bright = Menu_GetItemBright( slot, shade );
                Menu_DrawSprt( ( ( i % 2 ) << 7 ) | 12, i / 2 * 12 + 12, 12, 12, id % 20 * 12,
                               id / 20 * 12, itemNames[id]->palette * 16, 0x1F3 );
            }
        }
        // R36 guess: retail counts on to itemWinEntries here with an empty body (code compiled out)
        for ( ; i < itemWinEntries; i++ ) {
        }
        Menu_SetTPage( 0x340, 0x100 );
        textSpacing.advance = 8;
        for ( i = 0; i < menuListShown; i++ ) {
            if ( menuListCounts[i + win->top] != 0 && i + win->top < 256 ) {
                panel->bright = Menu_GetItemBright( i + win->top, shade );
                if ( runFlags & RUNF_BATTLE ) {
                    id = Btl_GetItemCountLeft( i + win->top );
                } else {
                    id = menuListCounts[i + win->top];
                }
                Menu_Printf( ( ( i % 2 ) << 7 ) | 116, i / 2 * 12 + 13, textColour, 0, "%2d", id );
            }
        }
        textSpacing.advance = -7;
        for ( i = 0; i < menuListShown; i++ ) {
            if ( menuListCounts[i + win->top] != 0 && i + win->top < 256 ) {
                id = menuListIds[i + win->top];
                panel->bright = Menu_GetItemBright( i + win->top, shade );
                Menu_Printf( ( ( i % 2 ) << 7 ) | 24, i / 2 * 12 + 13, textColour, 0,
                             itemNames[id]->name );
            }
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        panel->bright = shade;
        // RULE-EXCEPTION: R30, i and id are the cursor's x and y from here: retail keeps them in
        // the loop index's and the entry id's registers
        i = ( ( ( win->cursor[0] - win->top ) % 2 ) << 7 ) + 10;
        id = ( win->cursor[0] - win->top ) / 2 * 12 + 12;
        w = 124;
        if ( win->mode == 100 ) {
            Menu_DrawCursor( i, id, w, 12, 2 );
        }
        if ( win->mode == 101 ) {
            if ( win->cursor[0] >= win->top && win->cursor[0] < win->top + itemWinEntries ) {
                Menu_DrawCursor( i, id, w, 12, 1 );
            }
            i = ( ( ( win->cursor[1] - win->top ) % 2 ) << 7 ) + 10;
            id = ( win->cursor[1] - win->top ) / 2 * 12 + 12;
            Menu_DrawCursor( i, id, w, 12, 2 );
        }
        if ( win->mode == 102 ) {
            Menu_DrawCursor( i, id, w, 12, 1 );
        }
    }
}

RECT itemWinRects[] = {};
menuWindowHandler_t itemWinHandlers[6] = {
    Menu_WinSetup,
    Menu_ItemWinOpen,
    Menu_ItemWinClose,
    Menu_ItemWinUpdate,
    Menu_ItemWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_ItemWindow

Message dispatcher of the Item window, mainMenuWindows[MENU_ITEM]; runs handler msg of
itemWinHandlers (no panels, no rects)
================
*/
void Menu_ItemWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    itemWinHandlers[msg]( win, arg2, arg3, noPanels, itemWinRects, 0, 2 );
}

/* ===== The item menu ===== */

// Opened by CURSOR_CANCEL in the Item window

/*
================
Menu_ItemMenuWinOpen

WINMSG_OPEN: mode 5 at the first entry
================
*/
void Menu_ItemMenuWinOpen( menuWindow_t *win )
{
    win->mode = 5;
    win->cursor[0] = 0;
    win->top = 0;
    Menu_OpenWindow( win, noPanels, 0 );
}

/*
================
Menu_ItemMenuWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Menu_ItemMenuWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

/*
================
Menu_ItemMenuWinUpdate

WINMSG_UPDATE: picks an entry of itemMenuEntries ("Use/Trade" goes back to the list, "Arrange" sorts
the items first), or backs out of both windows; shows the help line of the entry under the cursor
================
*/
s32 Menu_ItemMenuWinUpdate( menuWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;

    cursor = -1;
    changed = 0;
    result = 0;
    if ( win->mode == 5 ) {
        prev = win->cursor[0];
        switch ( Menu_MoveCursor( win, 2, 2, 1, 0 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[0];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            menuSound = 1;
            result = WINR_CLOSE;
            if ( win->cursor[0] != 0 ) {
                Menu_FillHeldItems();
                Menu_SortItems();
                Menu_StoreItemList();
                Menu_FillItemList( win );
                win->cursor[0] = 0;
            }
            break;
        case CURSOR_CANCEL:
            result = WINR_CLOSE_STACK;
            break;
        }
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        Menu_OpenHelp( itemMenuHelp[cursor], changed, 24, 190, 272, 32, PANELF_INSTANT );
        return result;
    }
    Menu_CloseHelp();
    return result;
}

/*
================
Menu_ItemMenuWinDraw

WINMSG_DRAW: the two entries of itemMenuEntries with their icons, and the cursor
================
*/
void Menu_ItemMenuWinDraw( menuWindow_t *win, u_long *ot )
{
    s32 i;

    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        for ( i = 0; i < 2; i++ ) {
            Menu_DrawSprt( 10, i * 20 + 16, 12, 12, itemMenuEntries[i]->col * 12,
                           itemMenuEntries[i]->row * 12, itemMenuEntries[i]->palette * 16, 0x1F3 );
        }
        Menu_SetTPage( 0x340, 0x100 );
        textSpacing.advance = -8;
        for ( i = 0; i < 2; i++ ) {
            Menu_Printf( 22, i * 20 + 17, textColour, 0, itemMenuEntries[i]->text );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        Menu_DrawCursor( 8, win->cursor[0] * 20 + 16, 90, 12, 2 );
    }
}

RECT itemMenuWinRects[] = {};
menuWindowHandler_t itemMenuWinHandlers[6] = {
    Menu_WinSetup,
    Menu_ItemMenuWinOpen,
    Menu_ItemMenuWinClose,
    Menu_ItemMenuWinUpdate,
    Menu_ItemMenuWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_ItemMenuWindow

Message dispatcher of the item menu, mainMenuWindows[MAINWIN_ITEM_MENU]; runs handler msg of
itemMenuWinHandlers (no panels, no rects)
================
*/
void Menu_ItemMenuWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    itemMenuWinHandlers[msg]( win, arg2, arg3, noPanels, itemMenuWinRects, 0, 2 );
}
