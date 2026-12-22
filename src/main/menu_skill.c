// menu_skill.c -- the main menu's Item window with its item menu ("Use/Trade", "Arrange"), and the
// Skill window (ARMs, Fast Draws, spells). Split off menu_party by its own copies of "%2d" and
// "%3d" (boundary evidence in reports/units.md)
// Starts at file offset 0x4A38C of WILDARMS.EXE, formerly 4A38C.c; the file name is invented (R7).

#define FUNC_800AB9D0_UNPROTOTYPED  // Menu_SkillWinDraw (R25, decision A)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;
s32 skillHelpShown;
s32 itemWinEntries;
s32 skillWinEntries;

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

/* ===== The Skill window ===== */

/*
================
Menu_CanCastSpellHere

Returns 0 if spell id cannot be cast here, else 1: "Escape" only where the map allows it, on
foot and with Menu_IsPlayerFree; "Invisible" on foot; "Teleport" only on a world map, on foot
================
*/
s32 Menu_CanCastSpellHere( s32 id )
{
    s32 ok;

    ok = 1;
    switch ( id ) {
    case SPELL_ESCAPE:
        if ( fldMap.header->canEscape == 0 ) {
            ok = 0;
        }
        if ( Menu_IsPlayerFree() == 0 ) {
            ok = 0;
        }
        if ( gameState.player->lift.actor != 0 ) {
            ok = 0;
        }
        break;
    case SPELL_INVISIBLE:
        if ( gameState.player->vehicle != 0 ) {
            ok = 0;
        }
        break;
    case SPELL_TELEPORT:
        if ( worldMode == 0 || gameState.player->vehicle != 0 ) {
            ok = 0;
        }
        break;
    }
    return ok;
}

/*
================
func_8005C054

Empty in retail; the Skill window calls it with a character id and a row of their list
================
*/
void func_8005C054( s32 id, s32 arg1 )
{
}

/*
================
Menu_GetSkillWinChar

Returns the character whose list the Skill window shows: the member menuState->slot, or Rudy for a
battle window with flag 0x8000. In battle (Btl_SkillWin*, btl_memberwin) it also scrolls the window
to the cursor in use
================
*/
s32 Menu_GetSkillWinChar( menuWindow_t *win )
{
    s32 pos;

    if ( runFlags & RUNF_BATTLE ) {
        if ( win->mode == 200 ) {
            pos = win->cursor[0];
        } else {
            pos = win->cursor[1];
        }
        if ( pos < win->top || pos >= win->top + skillWinEntries ) {
            win->top = pos & ~1;
        }
        if ( win->flags & 0x8000 ) {
            return 0;
        }
        return partyList.ids[menuState->slot];
    }
    return gameState.party.ids[menuState->slot];
}

/*
================
Menu_SkillWinOpen

WINMSG_OPEN: mode 200, or 201 when the Item window opened it (flag 0x8000: an entry for the "Bullet
Clip" or the "Secret Sign"); at the list's last place for the member (menuState skillTop,
skillSlot), the list filled. Menu_FillSkillList returns an int (implicit, see there) that this
ignores; which callee returned one is a guess (decision T)
================
*/
void Menu_SkillWinOpen( menuWindow_t *win )
{
    s32 scale;
    s16 mode;

    if ( Menu_GetSkillWinChar( win ) != 0 ) {
        scale = 2;
    } else {
        scale = 1;
    }
    mode = 200;
    if ( win->flags & 0x8000 ) {
        mode = 201;
    }
    win->mode = mode;
    win->top = menuState->skillTop[gameState.party.ids[menuState->slot]];
    win->cursor[0] = win->cursor[1] =
        menuState->skillSlot[gameState.party.ids[menuState->slot]];
    Menu_OpenWindow( win, skillWinPanels, 2 );
    Menu_FillSkillList( win, menuState->slot );
    menuListShown = skillWinEntries = ( win->panel.rect.h - 48 ) / 12 * scale;
    func_8005C054( gameState.party.ids[menuState->slot], win->cursor[0] );
}

/*
================
Menu_SkillWinClose

WINMSG_CLOSE: releases the window and its 2 panels
================
*/
void Menu_SkillWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, skillWinPanels, 2 );
}

#ifdef NON_MATCHING
/*
================
Menu_SkillWinUpdate

WINMSG_UPDATE: the member's list (menuListIds); CURSOR_NEXT and CURSOR_PREV show another member's.
Mode 200 picks an entry, mode 201 picks a second one: the same entry is used (mode 202, Cecilia's
spells only: on a target, at once, or for "Teleport" the towns' page of the option pages), another
one swaps the two in the list in gameState. With flag 0x8000 the entry gets the item instead
(mode 203)
================
*/
s32 Menu_SkillWinUpdate( menuWindow_t *win )
{
    gameState_t *game;
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 row;
    s32 result;
    s32 list;
    s32 scale;
    s32 prev;
    s32 id;
    s32 entry;
    char **texts;
    char *text;
    union {
        armSlot_t  e0;
        fastDrawSlot_t  e1;
        u8          e2;
    } tmp;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    game = &gameState;
    refresh = 0;
    cursor = -1;
    changed = 0;
    row = -1;
    result = 0;
    if ( win->flags & 0x8000 ) {
        win->cursor[0] = win->cursor[1];
    }
    list = Menu_GetSkillWinChar( win );
    scale = 1;
    if ( list != 0 ) {
        scale = 2;
    }
    menuState->skillTop[list] = win->top;
    menuState->skillSlot[list] = win->cursor[0];
    menuState->skillId[list] = menuListIds[win->cursor[0]];
    switch ( win->mode ) {
    case 200:
        prev = win->cursor[0];
        switch ( Menu_MoveCursor( win, menuListLen, menuListShown / scale, scale, 0 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[0];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            win->mode = 201;
            menuSound = 1;
            win->cursor[1] = win->cursor[0];
            break;
        case CURSOR_CANCEL:
            win->mode = 200;
            result = WINR_CLOSE;
            break;
        case CURSOR_NEXT:
            menuState->slot = Menu_NextIndex( menuState->slot, partySize );
            win->top = menuState->skillTop[gameState.party.ids[menuState->slot]];
            win->cursor[0] = menuState->skillSlot[gameState.party.ids[menuState->slot]];
            scale = 1;
            if ( gameState.party.ids[menuState->slot] != 0 ) {
                scale = 2;
            }
            refresh = 1;
            menuListShown = skillWinEntries = ( win->panel.rect.h - 48 ) / 12 * scale;
            break;
        case CURSOR_PREV:
            menuState->slot = Menu_PrevIndex( menuState->slot, partySize );
            win->top = menuState->skillTop[gameState.party.ids[menuState->slot]];
            win->cursor[0] = menuState->skillSlot[gameState.party.ids[menuState->slot]];
            scale = 1;
            if ( gameState.party.ids[menuState->slot] != 0 ) {
                scale = 2;
            }
            refresh = 1;
            menuListShown = skillWinEntries = ( win->panel.rect.h - 48 ) / 12 * scale;
            break;
        }
        row = win->cursor[0];
        break;
    case 201:
        prev = win->cursor[1];
        switch ( Menu_MoveCursor( win, menuListLen, menuListShown / scale, scale, 1 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[1];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            if ( win->cursor[0] == win->cursor[1] || ( win->flags & 0x8000 ) ) {
                if ( win->flags & 0x8000 ) {
                    if ( menuListIds[win->cursor[0]] != 0xFF ) {
                        win->mode = 203;
                        result = WINR_ACTION;
                    } else {
                        menuSound = 3;
                    }
                } else {
                    win->mode = 202;
                    id = menuListIds[win->cursor[0]];
                    if ( id != 0xFF && list == CHAR_CECILIA && Game_CanCastSpell( id ) != 0
                         && Game_IsSpellUsable( id ) != 0 && Menu_CanCastSpellHere( id ) != 0 ) {
                        menuSound = 1;
                        if ( Game_GetSpellTarget( id ) != 0 ) {
                            result = WINR_OPEN | 0x200;
                            if ( Game_GetSpellTarget( id ) & TARGET_PARTY ) {
                                result = WINR_OPEN | 0x600;
                            }
                        } else {
                            result = WINR_ACTION | WINR_EXIT;
                            if ( id == SPELL_TELEPORT ) {
                                result = WINR_OPEN | ( OPTION_TELEPORT << WINF_PAGE_SHIFT )
                                         | MAINWIN_OPTION_PAGE;
                            }
                        }
                    } else {
                        menuSound = 3;
                    }
                }
            } else {
                menuSound = 1;
                win->mode = 200;
                switch ( list ) {
                case CHAR_RUDY:
                    tmp.e0 = game->arms[win->cursor[1]];
                    game->arms[win->cursor[1]] = game->arms[win->cursor[0]];
                    game->arms[win->cursor[0]] = tmp.e0;
                    break;
                case CHAR_JACK:
                    tmp.e1 = game->fastDraws[win->cursor[1]];
                    game->fastDraws[win->cursor[1]] = game->fastDraws[win->cursor[0]];
                    game->fastDraws[win->cursor[0]] = tmp.e1;
                    break;
                case CHAR_CECILIA:
                    tmp.e2 = game->spells[win->cursor[1]];
                    game->spells[win->cursor[1]] = game->spells[win->cursor[0]];
                    game->spells[win->cursor[0]] = tmp.e2;
                    break;
                }
                refresh = 1;
                win->cursor[0] = win->cursor[1];
            }
            break;
        case CURSOR_CANCEL:
            if ( win->flags & 0x8000 ) {
                win->mode = 200;
                result = WINR_CLOSE | WINR_OPEN | MENU_ITEM;
            } else {
                win->mode = 200;
                win->cursor[0] = win->cursor[1];
            }
            break;
        case CURSOR_SCROLL:
        case CURSOR_PAGE:
        case CURSOR_NEXT:
        case CURSOR_PREV:
            break;
        }
        row = win->cursor[1];
        break;
    case 202:
        row = win->cursor[1];
        win->mode = 200;
        break;
    case 203:
        refresh = 1;
        row = win->cursor[1];
        win->mode = 201;
        break;
    }
    if ( refresh ) {
        Menu_FillSkillList( win, menuState->slot );
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        skillHelpShown = 1;
        entry = menuListIds[cursor];
        texts = skillHelpTables[list];
        if ( entry != 0xFF ) {
            text = texts[entry];
        } else {
            text = NULL;
        }
        Menu_OpenHelp( text, changed, win->panel.rect.x,
                       win->panel.rect.y + win->panel.rect.h - 32, win->panel.rect.w, 32,
                       PANELF_NO_SHADOW | PANELF_INSTANT );
        Menu_CloseHelp();
    } else {
        skillHelpShown = 0;
        func_8005C054( list, row );
    }
    return result;
}
#else
// Not matched (schedule only: 7 words in the one-byte swap of case 2; the frame matches with the
// RECT above). Retail reads unk_24[0] ahead of the tmp store, which sched.c only allows when that
// store is not a struct/union MEM (true_dependence: MEM_IN_STRUCT_P); `*(u8 *)&tmp` there gives
// retail's schedule (a cast-pun, not source). Retail also adds index + base for spells (ours
// base + index); gameState.spells instead of game-> is worse. Open: the case-2 spelling.
// Lane 45: permuter control (15 min): only fake states (do/while, a changed swap) at 585-660.
// Lane near-55 (make why): a schedule, not registers. Block-scoped temps per case (no union) keep
// the frame (2.7 shares the slot at 0x20), but a u8 (or u8[1]) tmp in case 2 goes to a register
// (s0/s1 swap, 116 words); retail's byte is a stack scalar outside any struct: still open
// Lane 70 (make why): 41 words by LCS (107 positional, two extra load-delay nops in case 2);
// a schedule in the case-2 swap, not a register order: out of scope for a priority lane
INCLUDE_ASM("asm/main/nonmatchings/menu_skill", Menu_SkillWinUpdate);
#endif

/*
================
Menu_GetSkillBright

Returns value, halved when entry index of menuListIds cannot be used by the member (never with flag
0x8000)
================
*/
s32 Menu_GetSkillBright( menuWindow_t *win, s32 index, s32 value )
{
    s32 id;
    s32 member;
    s32 ok;
    s32 result;

    id = menuListIds[index];
    if ( runFlags & RUNF_BATTLE ) {
        if ( win->flags & 0x8000 ) {
            member = 0;
        } else {
            member = partyList.ids[menuState->slot];
        }
        ok = 1;
        if ( !( win->flags & 0x8000 ) ) {
            ok = Btl_IsSkillUsable( id, member );
            if ( ok != 0 && Btl_CanAffordSkill( index, id, member ) == 0 ) {
                ok = 0;
            }
        }
    } else {
        ok = 1;
        if ( !( win->flags & 0x8000 ) ) {
            ok = 0;
            if ( gameState.party.ids[menuState->slot] == CHAR_CECILIA ) {
                ok = Game_IsSpellUsable( id );
                if ( ok != 0 ) {
                    if ( Game_CanCastSpell( id ) == 0 ) {
                        ok = 0;
                    }
                    if ( Menu_CanCastSpellHere( id ) == 0 ) {
                        ok = 0;
                    }
                }
            }
        }
    }
    result = value;
    if ( ok == 0 ) {
        result /= 2;
    }
    return result;
}

/*
================
Menu_SkillWinDraw

WINMSG_DRAW: the member's list, one column (ARMs, with their attack and hit rate) or two of icon
and name from win->top, the scroll mark, the cursors, and on the second panel the help line's bar or
the cost and what is left for the entry under the cursor (bullets, MP)
================
*/
void Menu_SkillWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t *panel;
    s32 split;
    s32 list;
    char **names;
    char *name;
    s32 scale;
    s32 height;
    s32 shade;
    s32 i;
    s32 slot;
    s32 id;     // RULE-EXCEPTION: R30, also the cursor's y: retail keeps both in one pseudo, as
                // Menu_ItemWinDraw does (a y local of its own loads the entry straight into s1)
    s32 icon;
    s32 row;    // RULE-EXCEPTION: R30, also the icon's CLUT column in the first loop: retail
                // keeps both in one register (s3); a CLUT local of its own moves row to s0
    s32 w;
    char *text;
    s32 left;
    s32 top;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    split = 144;
    if ( runFlags & RUNF_BATTLE ) {
        split = 80;
    }
    skillWinRects[1].y = split;
    skillWinRects[0].h = split;
    panel = &win->panel;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        list = Menu_GetSkillWinChar( win );
        names = skillNameTables[list];
        scale = 1;
        if ( list != 0 ) {
            scale = 2;
        }
        if ( menuListShown < menuListLen ) {
            height = ( menuListShown - scale ) / scale * 12;
            Menu_DrawScrollMark( ( win->mode == 200 ? win->cursor[0] : win->cursor[1] ) * height
                                 / ( menuListLen - 1 ) + 12 );
        }
        shade = panel->bright;
        for ( i = 0; i < menuListShown; i++ ) {
            slot = i + win->top;
            if ( menuListIds[slot] != 0xFF && slot < 64 ) {
                switch ( list ) {
                case CHAR_RUDY:
                    icon = 0x104;
                    row = 2;
                    break;
                case CHAR_JACK:
                    icon = 0x105;
                    row = 0;
                    break;
                case CHAR_CECILIA:
                    if ( ( menuListIds[slot] >> 4 ) & 1 ) {
                        icon = 0x107;
                        row = 11;
                    } else {
                        icon = 0x106;
                        row = 1;
                    }
                    break;
                }
                panel->bright = Menu_GetSkillBright( win, i + win->top, shade );
                Menu_DrawSprt( i % scale * 112 | 12, i / scale * 12 + 12, 12, 12, icon % 20 * 12,
                               icon / 20 * 12, row * 16, 0x1F3 );
            }
        }
        // R36 guess: retail counts on to skillWinEntries here with an empty body (code compiled
        // out)
        for ( ; i < skillWinEntries; i++ ) {
        }
        Menu_SetTPage( 0x340, 0x100 );
        textSpacing.advance = -7;
        for ( i = 0; i < menuListShown; i++ ) {
            if ( menuListIds[i + win->top] != 0xFF && i + win->top < 64 ) {
                id = menuListIds[i + win->top];
                panel->bright = Menu_GetSkillBright( win, i + win->top, shade );
                textSpacing.advance = -7;
                name = names[id];
                Menu_Printf( i % scale * 112 + 24, i / scale * 12 + 13, textColour, 0, "%10s",
                             name + 1 );
            }
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        if ( list == 0 ) {
            for ( i = 0; i < menuListShown; i++ ) {
                if ( menuListIds[i + win->top] != 0xFF && i + win->top < 64 ) {
                    panel->bright = Menu_GetSkillBright( win, i + win->top, shade );
                    Menu_DrawSprt( 132, i * 12 + 14, 24, 8, 144, 0, 0x3C0, 0x107 );
                    Menu_DrawSprt( 184, i * 12 + 14, 24, 8, 112, 48, 0x3C0, 0x107 );
                }
            }
            Menu_SetTPage( 0x380, 0x100 );
            textSpacing.advance = 6;
            for ( i = 0; i < menuListShown; i++ ) {
                if ( menuListIds[i + win->top] != 0xFF && i + win->top < 64 ) {
                    panel->bright = Menu_GetSkillBright( win, i + win->top, shade );
                    // RULE-EXCEPTION: R25, undeclared: retail uses the s16 result unextended
                    // (menu_shop.h)
                    Menu_Printf( 156, i * 12 + 15, textColour, 1, "%3d",
                                 Game_GetArmAttack( i + win->top ) );
                    Menu_Printf( 208, i * 12 + 15, textColour, 1, "%2d%%",
                                 Game_GetArmHit( i + win->top ) );
                }
            }
            Menu_SetTPage( 0x3C0, 0x100 );
        }
        panel->bright = shade;
        w = 220;
        if ( list != 0 ) {
            w = 108;
        }
        // RULE-EXCEPTION: R30, i and id are the cursor's x and y from here: retail keeps them in
        // the loop index's and the entry id's registers, as in Menu_ItemWinDraw
        i = ( win->cursor[0] - win->top ) % scale * 112 + 10;
        id = ( win->cursor[0] - win->top ) / scale * 12 + 12;
        if ( win->mode == 200 ) {
            Menu_DrawCursor( i, id, w, 12, 2 );
        }
        if ( win->mode == 201 ) {
            if ( runFlags & RUNF_BATTLE ) {
                if ( win->cursor[0] >= win->top && win->cursor[0] < win->top + skillWinEntries
                     && ( win->flags & 0x1000 ) ) {
                    Menu_DrawCursor( i, id, w, 12, menuListIds[win->cursor[0]] != 0xFF
                                     ? menuListIds[win->cursor[0]] + 2000 : 9000 );
                }
            } else if ( !( win->flags & 0x8000 ) ) {
                if ( win->cursor[0] >= win->top && win->cursor[0] < win->top + skillWinEntries ) {
                    Menu_DrawCursor( i, id, w, 12, 1 );
                }
            }
            i = ( win->cursor[1] - win->top ) % scale * 112 + 10;
            id = ( win->cursor[1] - win->top ) / scale * 12 + 12;
            Menu_DrawCursor( i, id, w, 12, 2 );
        }
        if ( win->mode == 202 ) {
            Menu_DrawCursor( i, id, w, 12, 1 );
        }
        if ( skillHelpShown != 0 ) {
            Menu_DrawSprt( 16, 154, 240, 12, 0, 244, 0x3C0, 0x10F );
            Menu_SetTPage( 0, 0x1F4 );
        } else {
            if ( win->mode == 200 ) {
                row = win->cursor[0];
            } else {
                row = win->cursor[1];
            }
            textSpacing.advance = -8;
            scriptBlock.vars[0].n = menuListCounts[row];
            if ( list != 0 ) {
                scriptBlock.vars[1].n = Btl_GetMpLeft( list );
            } else {
                scriptBlock.vars[1].n = Game_GetArmBullets( row );
            }
            scriptBlock.vars[2].str
                = scriptBlock.vars[0].n >= 10 ? equipTexts[9] + 2 : equipTexts[9];
            if ( menuListIds[row] != 0xFF ) {
                text = equipTexts[list + 6];
            } else {
                text = NULL;
            }
            if ( text != NULL ) {
                left = skillWinRects[1].x;
                top = skillWinRects[1].y + 10;
                Menu_Printf( left + 16, top, textColour, 0, text );
                textSpacing.advance = 7;
                Menu_Printf( left + 160, top, textColour, 0, "%3d/%d", scriptBlock.vars[0].n,
                             scriptBlock.vars[1].n );
                Menu_SetTPage( 0x3C0, 0x100 );
            }
        }
    }
}

RECT skillWinRects[2] = {
    { 0, 0, 240, 144 },
    { 0, 144, 240, 32 }
};

menuWindowHandler_t skillWinHandlers[6] = {
    Menu_WinSetup,
    Menu_SkillWinOpen,
    Menu_SkillWinClose,
    Menu_SkillWinUpdate,
    Menu_SkillWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_SkillWindow

Message dispatcher of the Skill window, mainMenuWindows[MENU_SKILL]; runs handler msg of
skillWinHandlers
================
*/
void Menu_SkillWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    skillWinHandlers[msg]( win, arg2, arg3, skillWinPanels, skillWinRects, 2, 2 );
}
