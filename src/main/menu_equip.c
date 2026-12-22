// menu_equip.c -- the main menu's Equip window (a member's five equipment slots) and the equipment
// list it opens. Split off menu_skill by its own copies of "%3d" and "%2d%%" (boundary evidence in
// reports/units.md)
// Starts at file offset 0x4C9D8 of WILDARMS.EXE, formerly 4C9D8.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;

/* ===== The Equip window ===== */

/*
================
Menu_EquipWinOpen

WINMSG_OPEN: mode 300 at the first slot
================
*/
void Menu_EquipWinOpen( menuWindow_t *win )
{
    win->mode = 300;
    win->cursor[0] = 0;
    win->top = 0;
    Menu_OpenWindow( win, equipWinPanels, 2 );
}

/*
================
Menu_EquipWinClose

WINMSG_CLOSE: releases the window and its 2 panels
================
*/
void Menu_EquipWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, equipWinPanels, 2 );
}

/*
================
Menu_EquipWinUpdate

WINMSG_UPDATE: the member's equipment slots (EQUIP_*); CURSOR_NEXT and CURSOR_PREV show another
member's. Picking a slot opens the equipment list (mode 301, menuState equipSlot), the entry after
them ("Auto equip weapons and armor.") puts on the best weapon, armor and headgear (the highest
item id held). UST_NULLIFY (0x10) locks them all

Its stack frame has bytes no instruction touches: GCC 2.7.2 gives a stack slot to every pseudo
that combine leaves dead (a folded slt or sign extension, or the address of a member of
gameState), so the frame records how the source was written
================
*/
s32 Menu_EquipWinUpdate( menuWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    gameChar_t *ch;
    s32 slot;
    s32 id;
    char *text;

    cursor = -1;
    changed = 0;
    ch = &gameState.chars[gameState.party.ids[menuState->slot]];
    result = 0;
    switch ( win->mode ) {
    case 300:
        prev = win->cursor[0];
        switch ( Menu_MoveCursor( win, EQUIP_SLOTS + 1, EQUIP_SLOTS + 1, 1, 0 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[0];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            if ( ch->states & 0x10 ) {
                menuSound = 3;
            } else {
                menuSound = 1;
                if ( win->cursor[0] == EQUIP_SLOTS ) {
                    for ( slot = 0; slot < EQUIP_SLOTS; slot++ ) {
                        if ( slot != EQUIP_ACCESSORY && slot != EQUIP_RUNE ) {
                            Menu_FillEquipList( win, gameState.party.ids[menuState->slot], slot );
                            Menu_SortItems();
                            while ( menuListLen != 0 ) {
                                menuListLen--;
                                if ( menuListCounts[menuListLen] != 0 ) {
                                    id = menuListIds[menuListLen];
                                    if ( ch->equip[slot] < gameState.items[id] ) {
                                        Game_Equip( ch, slot, id );
                                    }
                                }
                            }
                        }
                    }
                    win->cursor[0] = EQUIP_SLOTS;
                } else {
                    result = WINR_OPEN | MAINWIN_EQUIP_LIST;
                    win->mode = 301;
                    menuState->equipSlot = win->cursor[0];
                }
            }
            break;
        case CURSOR_CANCEL:
            win->mode = 300;
            result = WINR_CLOSE;
            break;
        case CURSOR_NEXT:
            menuState->slot = Menu_NextIndex( menuState->slot, partySize );
            win->cursor[0] = 0;
            win->top = 0;
            break;
        case CURSOR_PREV:
            menuState->slot = Menu_PrevIndex( menuState->slot, partySize );
            win->cursor[0] = 0;
            win->top = 0;
            break;
        }
        break;
    case 301:
        win->mode = 300;
        break;
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        if ( cursor == EQUIP_SLOTS || ch->equip[cursor] < 0 ) {
            text = equipTexts[cursor];
        } else {
            text = itemHelp[ch->equip[cursor]];
        }
        Menu_OpenHelp( text, changed, 24, 190, 272, 32, PANELF_INSTANT );
    } else {
        Menu_CloseHelp();
    }
    return result;
}

/*
================
Menu_GetMemberBright

Returns value, halved while UST_NULLIFY (0x10) locks the member's equipment
================
*/
s32 Menu_GetMemberBright( menuWindow_t *win, s32 value )
{
    if ( gameState.chars[gameState.party.ids[menuState->slot]].states & 0x10 ) {
        value /= 2;
    }
    return value;
}

/*
================
Menu_EquipWinDraw

WINMSG_DRAW: the member's equipment slots with the icons and names of what is in them, the auto
equip entry, and the cursor
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail fills the last
// bne slot with li a0 because $v0 is live at the exit; decision A)
s32 Menu_EquipWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t *panel;
    gameChar_t *ch;
    s32 shade;
    s32 i;
    s32 y;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source), as in Menu_AutoBattleWinDraw and
    // Menu_OptionsWinDraw; the window functions use RECTs. R36: declared, unused
    RECT rect;

    ch = &gameState.chars[gameState.party.ids[menuState->slot]];
    panel = &win->panel;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        shade = win->panel.bright;
        win->panel.bright = Menu_GetMemberBright( win, shade );
        for ( i = 0; i < EQUIP_SLOTS; i++ ) {
            Menu_DrawSprt( 8, i * 16 + 16, 32, 8, 80, i * 8, 0x3C0, 0x107 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        for ( i = 0; i < EQUIP_SLOTS; i++ ) {
            if ( ch->equip[i] >= 0 ) {
                Menu_DrawSprt( 38, i * 16 + 12, 12, 12, ch->equip[i] % 20 * 12,
                               ch->equip[i] / 20 * 12, itemNames[ch->equip[i]]->palette * 16,
                               0x1F3 );
            }
        }
        Menu_SetTPage( 0x340, 0x100 );
        Menu_DrawSprt( 36, 108, 72, 8, 176, 0, 0x3C0, 0x107 );
        Menu_SetTPage( 0x380, 0x100 );
        textSpacing.advance = -7;
        for ( i = 0; i < EQUIP_SLOTS; i++ ) {
            if ( ch->equip[i] >= 0 ) {
                Menu_Printf( 50, i * 16 + 13, textColour, 0, itemNames[ch->equip[i]]->name );
            }
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        panel->bright = shade;
        if ( win->cursor[0] != EQUIP_SLOTS ) {
            y = win->cursor[0] * 16 + 12;
        } else {
            y = 106;
        }
        if ( win->mode == 300 ) {
            Menu_DrawCursor( 8, y, 129, 12, 2 );
        }
        if ( win->mode == 301 ) {
            Menu_DrawCursor( 8, y, 129, 12, 1 );
        }
    }
}

RECT equipWinRects[2] = {
    { 0, 0, 144, 96 },
    { 0, 96, 144, 32 }
};

menuWindowHandler_t equipWinHandlers[6] = {
    Menu_WinSetup,
    Menu_EquipWinOpen,
    Menu_EquipWinClose,
    Menu_EquipWinUpdate,
    Menu_EquipWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_EquipWindow

Message dispatcher of the Equip window, mainMenuWindows[MENU_EQUIP]; runs handler msg of
equipWinHandlers
================
*/
void Menu_EquipWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    equipWinHandlers[msg]( win, arg2, arg3, equipWinPanels, equipWinRects, 2, 2 );
}

/* ===== The equipment list ===== */

// What the member can put in one slot, beside their stats with it

/*
================
Menu_EquipListWinOpen

WINMSG_OPEN: at the first entry; fills the list with what the member can put in slot
menuState->equipSlot
================
*/
void Menu_EquipListWinOpen( menuWindow_t *win )
{
    win->cursor[0] = 0;
    win->top = 0;
    Menu_OpenWindow( win, equipListWinPanels, 2 );
    Menu_FillEquipList( win, gameState.party.ids[menuState->slot], menuState->equipSlot );
    menuListShown = 14;
}

/*
================
Menu_EquipListWinClose

WINMSG_CLOSE: releases the window and its 2 panels
================
*/
void Menu_EquipListWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, equipListWinPanels, 2 );
}

/*
================
Menu_EquipListWinUpdate

WINMSG_UPDATE: picks an entry of menuListIds (indices in gameState.items; an empty one takes the
slot's item off), puts it on the member and closes the window; CURSOR_NEXT and CURSOR_PREV show
another member's list. Shows the help line of the entry under the cursor
================
*/
s32 Menu_EquipListWinUpdate( menuWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    gameChar_t *ch;
    s32 slot;
    char *text;

    refresh = 0;
    cursor = -1;
    changed = 0;
    result = 0;
    ch = &gameState.chars[gameState.party.ids[menuState->slot]];
    prev = win->cursor[0];
    switch ( Menu_MoveCursor( win, menuListLen, menuListShown, 1, 0 ) ) {
    case CURSOR_HELP:
        cursor = win->cursor[0];
        if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
            changed = 1;
        }
        break;
    case CURSOR_PICK:
        slot = win->cursor[0];
        menuSound = 1;
        Game_Equip( ch, menuState->equipSlot, menuListCounts[slot] != 0 ? menuListIds[slot] : -1 );
        refresh = 1;
        // fall through
    case CURSOR_CANCEL:
        result = WINR_CLOSE;
        break;
    case CURSOR_NEXT:
        refresh = 1;
        menuState->slot = Menu_NextIndex( menuState->slot, partySize );
        win->cursor[0] = 0;
        win->top = 0;
        break;
    case CURSOR_PREV:
        refresh = 1;
        menuState->slot = Menu_PrevIndex( menuState->slot, partySize );
        win->cursor[0] = 0;
        win->top = 0;
        break;
    }
    if ( refresh ) {
        Menu_FillEquipList( win, gameState.party.ids[menuState->slot], menuState->equipSlot );
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        if ( menuListCounts[cursor] != 0 ) {
            text = itemHelp[gameState.items[menuListIds[cursor]]];
        } else {
            text = NULL;
        }
        Menu_OpenHelp( text, changed, win->panel.rect.x,
                       win->panel.rect.y + win->panel.rect.h - 32, win->panel.rect.w, 32,
                       PANELF_NO_SHADOW | PANELF_INSTANT );
        menuListShown = 12;
        if ( cursor - win->top >= 12 ) {
            win->top++;
        }
    } else {
        Menu_CloseHelp();
        menuListShown = 14;
    }
    return result;
}

/*
================
Menu_EquipListWinDraw

WINMSG_DRAW: the member's status beside the list: the face (Game_GetCharLook, Menu_WarnColour), the
icons of their states, name, level, HP and MP, Auto Battle (without states), the stats of
statTotals with an arrow and the new value at the ones the entry under the cursor changes, what the
slot holds now; then the icons, names and counts of the list from win->top, and the cursors
================
*/
void Menu_EquipListWinDraw( menuWindow_t *win, u_long *ot )
{
    gameChar_t      *ch;
    s32             id;
    s32             i;
    s32             pose;
    s32             col;    // the n's first column in the n sheet, in 8-pixel units
    s32             n;
    s32             count;
    s32             y;      // the cursor's row, in pixels
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;

    id = gameState.party.ids[menuState->slot];
    ch = &gameState.chars[id];
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        if ( menuListShown < menuListLen ) {
            y = win->cursor[0] * 12;
            Menu_DrawScrollMark( y * ( menuListShown - 1 ) / ( menuListLen - 1 ) + 12 );
        }
        Game_CalcStats( ch, menuState->equipSlot, win->cursor[0] );
        Menu_DrawSprt( 14, 44, 16, 8, 40, 16, 0x3C0, 0x107 );
        Menu_DrawSprt( 46, 21, 16, 8, 40, 0, 0x3C0, 0x107 );
        Menu_DrawSprt( 46, 31, 16, 8, 40, 8, 0x3C0, 0x107 );
        Menu_DrawSprt( 16, 60, 32, 8, 80, menuState->equipSlot * 8, 0x3C0, 0x107 );
        for ( i = 0; i < 4; i++ ) {
            Menu_DrawSprt( 16, i * 10 + 92, 24, 8, 112, i * 8 + 8, 0x3C0, 0x107 );
        }
        for ( i = 0; i < 4; i++ ) {
            Menu_DrawSprt( 16, i * 10 + 132, 24, 8, 144, i * 8, 0x3C0, 0x107 );
        }
        Menu_DrawSprt( 16, 172, 24, 8, 56, 0, 0x3C0, 0x107 );
        Menu_SetTPage( 0x380, 0x100 );
        n = Game_GetCharLook( id );
        pose = Menu_WarnColour( ch->hp, ch->maxHp, ch->states );
        col = n % 2 * 9;
        Menu_DrawSprt( 16, 8, 24, 32, ( pose * 3 + col ) * 8, n / 2 * 32 + 192, n * 16,
                       0x1EC );
        Menu_SetTPage( 0x3C0, 0x1C0 );
        for ( i = 0; i < 8; i++ ) {
            if ( ch->states & ( 0x80 >> i ) ) {
                Menu_DrawSprt( i * 8 + 52, 45, 8, 8, i * 8, 56, 0x3D0, 0x101 );
            }
        }
        Menu_SetTPage( 0x380, 0x100 );
        // RULE-EXCEPTION: R30, i is the equipment slot here and below: retail loads it into the
        // loop index's register (s3); a slot local of its own stays in v0
        i = menuState->equipSlot;
        if ( ch->equip[i] >= 0 ) {
            Menu_DrawSprt( 16, 68, 12, 12, ch->equip[i] % 20 * 12, ch->equip[i] / 20 * 12,
                           itemNames[ch->equip[i]]->palette * 16, 0x1F3 );
        }
        Menu_SetTPage( 0x340, 0x100 );
        for ( i = 0; i < STAT_LUCK; i++ ) {
            if ( statTotals[0][i] != statTotals[1][i] ) {
                Menu_DrawSprt( 68, i * 10 + 91, 8, 12, ( frameTimer.vsyncs << 1 & 0x18 ) + 176,
                               statTotals[0][i] > statTotals[1][i] ? 20 : 8, 0x3D0, 0x109 );
            }
        }
        if ( statTotals[0][i] != statTotals[1][i] ) {
            // the width of the condition word: a flat index into the 7-byte rows and a test at the
            // top (retail indexes row * 7 + n every pass and tests before the jump back)
            for ( n = 0; ; n++ ) {
                if ( conditionNames[0][statTotals[0][STAT_LUCK] * 7 + n] == ' '
                     || conditionNames[0][statTotals[0][STAT_LUCK] * 7 + n] == '\0' ) {
                    break;
                }
            }
            Menu_DrawSprt( n * 8 + 48, i * 10 + 91, 8, 12, ( frameTimer.vsyncs << 1 & 0x18 ) + 176,
                           statTotals[0][i] > statTotals[1][i] ? 20 : 8, 0x3D0, 0x109 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        for ( i = 0; i < menuListShown; i++ ) {
            if ( menuListCounts[i + win->top] != 0 && i + win->top < 64 ) {
                n = gameState.items[menuListIds[i + win->top]];
                Menu_DrawSprt( 140, i * 12 + 12, 12, 12, n % 20 * 12, n / 20 * 12,
                               itemNames[n]->palette * 16, 0x1F3 );
            }
        }
        Menu_SetTPage( 0x340, 0x100 );
        textSpacing.advance = -8;
        Menu_Printf( 52, 7, Menu_CharColour( ch ), 0, "%8s", charNames[id] );
        textSpacing.advance = 8;
        Menu_Printf( 30, 42, textColour, 0, "%2d", ch->level + 1 );
        textSpacing.advance = 6;
        Menu_Printf( 62, 19, Menu_ValueColour( ch->hp, ch->maxHp ), 0, "%4d/%4d", ch->hp,
                     ch->maxHp );
        Menu_Printf( 62, 29, Menu_ValueColour( ch->mp, ch->maxMp ), 0, "%4d/%4d", ch->mp,
                     ch->maxMp );
        textSpacing.advance = 7;
        for ( i = 0; i < STAT_PARRY; i++ ) {
            Menu_Printf( 40, i * 10 + 90, textColour, 0, "%3d", statTotals[0][i] );
        }
        Menu_Printf( 40, 160, textColour, 0, "%2d%%", statTotals[0][STAT_PARRY] );
        Menu_Printf( 48, 170, textColour, 0, conditionNames[statTotals[0][STAT_LUCK]] );
        for ( i = 0; i < STAT_PARRY; i++ ) {
            if ( statTotals[0][i] > statTotals[1][i] ) {
                Menu_Printf( 80, i * 10 + 90, 7, 0, "%3d", statTotals[1][i] );
            } else if ( statTotals[0][i] < statTotals[1][i] ) {
                Menu_Printf( 80, i * 10 + 90, 3, 0, "%3d", statTotals[1][i] );
            }
        }
        if ( statTotals[0][STAT_PARRY] > statTotals[1][STAT_PARRY] ) {
            Menu_Printf( 80, 160, 7, 0, "%2d%%", statTotals[1][STAT_PARRY] );
        } else if ( statTotals[0][STAT_PARRY] < statTotals[1][STAT_PARRY] ) {
            Menu_Printf( 80, 160, 3, 0, "%2d%%", statTotals[1][STAT_PARRY] );
        }
        textSpacing.advance = -7;
        i = menuState->equipSlot;
        if ( ch->equip[i] >= 0 ) {
            Menu_Printf( 32, 69, textColour, 0, itemNames[ch->equip[i]]->name );
        }
        if ( ch->states == 0 ) {
            Menu_Printf( 52, 42, textColour, 0, autoBattleNames[id * 6 + ch->autoBattle] );
        }
        textSpacing.advance = 8;
        for ( i = 0; i < menuListShown; i++ ) {
            count = menuListCounts[i + win->top];
            if ( count != 0 && i + win->top < 64 ) {
                Menu_Printf( 244, i * 12 + 13, textColour, 0, "%2d", count );
            }
        }
        textSpacing.advance = -7;
        for ( i = 0; i < menuListShown; i++ ) {
            if ( menuListCounts[i + win->top] != 0 && i + win->top < 64 ) {
                n = gameState.items[menuListIds[i + win->top]];
                Menu_Printf( 152, i * 12 + 13, textColour, 0, itemNames[n]->name );
            }
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        Menu_DrawCursor( 138, ( win->cursor[0] - win->top ) * 12 + 12, 124, 12, 2 );
        Menu_DrawCursor( 15, 60, 102, 21, 1 );
    }
}

RECT equipListWinRects[2] = {
    { 0, 0, 128, 192 },
    { 128, 0, 144, 192 }
};

menuWindowHandler_t equipListWinHandlers[6] = {
    Menu_WinSetup,
    Menu_EquipListWinOpen,
    Menu_EquipListWinClose,
    Menu_EquipListWinUpdate,
    Menu_EquipListWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_EquipListWindow

Message dispatcher of the equipment list, mainMenuWindows[MAINWIN_EQUIP_LIST]; runs handler msg of
equipListWinHandlers
================
*/
void Menu_EquipListWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    equipListWinHandlers[msg]( win, arg2, arg3, equipListWinPanels, equipListWinRects, 2, 2 );
}
