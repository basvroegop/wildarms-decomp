// menu_status.c -- the main menu's Status, Auto Battle and Options windows. Split off menu_party by
// its own copies of "%2d", "%4d/%4d", "%3d", "%2d%%" and "%7ld" (boundary evidence in
// reports/units.md)
// Starts at file offset 0x4E220 of WILDARMS.EXE, formerly 4E220.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"
#ifdef PORT
// PORT: an entry of the port's own in the Options window (port/game/option.c)
#include "option.h"
#endif

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 optionCount;
s16 partySize;
s16 levelCap;

/* ===== The Status window ===== */

/*
================
Menu_StatusWinOpen

WINMSG_OPEN: mode 500; draws the member's name for the window
================
*/
void Menu_StatusWinOpen( menuWindow_t *win )
{
    win->mode = 500;
    Menu_OpenWindow( win, statusWinPanels, 4 );
    Menu_DrawCharName( menuState->slot );
}

/*
================
Menu_StatusWinClose

WINMSG_CLOSE: releases the window and its 4 panels
================
*/
void Menu_StatusWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, statusWinPanels, 4 );
}

/*
================
Menu_StatusWinUpdate

WINMSG_UPDATE: CURSOR_NEXT and CURSOR_PREV show another member. With debug flag 0x1 (debugFlags),
pad bit 0x1000 held with 0x8000000 steps the member's condition, with 0x200000 or 0x80000 raises or
lowers their level
================
*/
s32 Menu_StatusWinUpdate( menuWindow_t *win )
{
    s32 refresh;
    s32 result;
    s32 pad;
    s32 id;
    gameChar_t *ch;
    charLevel_t *levels;
    s32 i;

    refresh = 0;
    result = 0;
    if ( ( debugFlags & 1 ) && ( ( pad = Sys_GetPadActions() ) & 0x1000 ) ) {
        id = gameState.party.ids[menuState->slot];
        ch = &gameState.chars[id];
        levels = charLevels[id];
        if ( pad & 0x8000000 ) {
            ch->condition++;
            if ( ch->condition >= 5 ) {
                ch->condition = 0;
            }
        }
        if ( pad & 0x200000 ) {
            if ( ch->level < 98 ) {
                ch->level++;
                Game_RaiseLevelStats( id, ch->level );
                ch->exp = levels[ch->level].exp;
            }
        }
        if ( pad & 0x80000 ) {
            if ( ch->level > 0 ) {
                ch->hp -= levels[ch->level].hp;
                ch->maxHp -= levels[ch->level].hp;
                ch->mp -= levels[ch->level].mp;
                ch->maxMp -= levels[ch->level].mp;
                ch->strength -= levels[ch->level].strength;
                ch->vitality -= levels[ch->level].vitality;
                ch->sorcery -= levels[ch->level].sorcery;
                ch->response -= levels[ch->level].response;
                ch->attack = ch->strength;
                ch->defence = ch->vitality / 2;
                ch->resistance = ch->sorcery / 2;
                ch->parry = ch->response / 10;
                ch->level--;
                ch->exp = levels[ch->level].exp;
            }
        }
    } else {
        switch ( Menu_MoveCursor( win, 1, 1, 1, 0 ) ) {
        case CURSOR_HELP:
            break;
        case CURSOR_PICK:
            if ( sysFlags & SYSF_DEBUG ) {
                // R36 guess: retail counts an empty three-pass loop here (a body compiled out, such
                // as a debug macro that expands to nothing); without the loop it does not match
                for ( i = 0; i < 3; i++ ) {
                }
            }
            break;
        case CURSOR_CANCEL:
            result = WINR_CLOSE;
            break;
        case CURSOR_NEXT:
            menuState->slot = Menu_NextIndex( menuState->slot, partySize );
            refresh = 1;
            break;
        case CURSOR_PREV:
            menuState->slot = Menu_PrevIndex( menuState->slot, partySize );
            refresh = 1;
            break;
        }
    }
    if ( refresh ) {
        Menu_DrawCharName( menuState->slot );
    }
    return result;
}

/*
================
Menu_StatusWinDraw

WINMSG_DRAW: the member's status: the captions (statusSprtX ..), the name, the face
(Game_GetCharLook, Menu_WarnColour), the icons of their states; level, class, HP and MP, the stats
with the equipment (Game_CalcStats), the experience and what the next level needs (charLevels; none
at levelCap), the equipment, the tool in use, and the Auto Battle setting while the member has no
states
================
*/
void Menu_StatusWinDraw( menuWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;
    gameChar_t      *ch;
    s32             id;
    charLevel_t      *levels;
    s32             i;
    s32             face;
    s32             pose;
    s32             col;    // the face's first column in the face sheet, in 8-pixel units (two
                            // faces per row, three 24-pixel poses each)
    s32             tool;

    id = gameState.party.ids[menuState->slot];
    ch = &gameState.chars[id];
    levels = charLevels[id];
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        Game_CalcStats( ch, -1, -1 );
        for ( i = 0; i < 20; i++ ) {
            Menu_DrawSprt( statusSprtX[i], statusSprtY[i], statusSprtW[i], statusSprtH[i],
                           statusSprtU[i], statusSprtV[i], 0x3C0, 0x107 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        Menu_DrawSprt( 20, 10, 96, 12, 0, 244, 0x3C0, 0x10F );
        Menu_SetTPage( 0, 0x1F4 );
        face = Game_GetCharLook( id );
        pose = Menu_WarnColour( ch->hp, ch->maxHp, ch->states );
        col = face % 2 * 9;
        Menu_DrawSprt( 136, 8, 24, 32, ( pose * 3 + col ) * 8, face / 2 * 32 + 192,
                       face * 16, 0x1EC );
        Menu_SetTPage( 0x3C0, 0x1C0 );
        for ( i = 0; i < 8; i++ ) {
            if ( ch->states & ( 0x80 >> i ) ) {
                Menu_DrawSprt( i * 8 + 192, 32, 8, 8, i * 8, 56, 0x3D0, 0x101 );
            }
        }
        Menu_SetTPage( 0x380, 0x100 );
        for ( i = 0; i < EQUIP_SLOTS; i++ ) {
            if ( ch->equip[i] >= 0 ) {
                Menu_DrawSprt( 40, i * 16 + 56, 12, 12, ch->equip[i] % 20 * 12,
                               ch->equip[i] / 20 * 12, itemNames[ch->equip[i]]->palette * 16,
                               0x1F3 );
            }
        }
        Menu_SetTPage( 0x340, 0x100 );
        tool = ch->tools[ch->tool];
        if ( tool != 0xFF ) {
            Menu_DrawSprt( 40, 152, 16, 16, tool * 16, 104, 0x3F0, tool + 0x100 );
            Menu_SetTPage( 0x380, 0x100 );
        }
        textSpacing.advance = 8;
        Menu_Printf( 28, 28, textColour, 0, "%2d", ch->level + 1 );
        Menu_Printf( 184, 6, Menu_ValueColour( ch->hp, ch->maxHp ), 0, "%4d/%4d", ch->hp,
                     ch->maxHp );
        Menu_Printf( 184, 16, Menu_ValueColour( ch->mp, ch->maxMp ), 0, "%4d/%4d", ch->mp,
                     ch->maxMp );
        textSpacing.advance = 7;
        for ( i = 0; i < STAT_ATTACK; i++ ) {
            Menu_Printf( 192, i * 18 + 56, textColour, 0, "%3d", statTotals[0][i] );
        }
        for ( ; i < STAT_PARRY; i++ ) {
            Menu_Printf( 244, i * 18 - 16, textColour, 0, "%3d", statTotals[0][i] );
        }
        Menu_Printf( 244, 110, textColour, 0, "%2d%%", statTotals[0][STAT_PARRY] );
        Menu_Printf( 200, 128, textColour, 0, conditionNames[statTotals[0][STAT_LUCK]] );
        Menu_Printf( 208, 146, textColour, 0, "%7ld", ch->exp );
        if ( ch->level == levelCap ) {
            Menu_Printf( 208, 158, textColour, 0, noneTexts[0] );
        } else {
            Menu_Printf( 208, 158, textColour, 0, "%7ld", levels[ch->level + 1].exp - ch->exp );
        }
        textSpacing.advance = -8;
        Menu_Printf( 48, 28, textColour, 0, classNames[id] );
        textSpacing.advance = -7;
        for ( i = 0; i < EQUIP_SLOTS; i++ ) {
            if ( ch->equip[i] >= 0 ) {
                Menu_Printf( 56, i * 16 + 57, textColour, 0, itemNames[ch->equip[i]]->name );
            }
        }
        textSpacing.advance = -8;
        if ( tool != 0xFF ) {
            Menu_Printf( 60, 156, textColour, 0, toolNames[tool] );
        }
        if ( ch->states == 0 ) {
            Menu_Printf( 192, 30, textColour, 0, autoBattleNames[id * 6 + ch->autoBattle] );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
    }
}

RECT statusWinRects[4] = {
    { 0, 0, 272, 48 },
    { 0, 48, 160, 96 },
    { 0, 144, 160, 32 },
    { 160, 48, 112, 128 }
};

// the captions Menu_StatusWinDraw draws: the place, the size and the cell in the sheet of each
u8 statusSprtX[20] = {
    12, 168, 168, 8, 8, 8, 8, 8, 8, 168,
    168, 168, 168, 220, 220, 220, 220, 168, 176, 176
};
u8 statusSprtY[20] = {
    30, 8, 18, 60, 76, 92, 108, 124, 159, 58,
    76, 94, 112, 58, 76, 94, 112, 130, 148, 160
};
u8 statusSprtW[20] = {
    16, 16, 16, 32, 32, 32, 32, 32, 32, 24,
    24, 24, 24, 24, 24, 24, 24, 24, 24, 24
};
u8 statusSprtH[20] = {
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8
};
u8 statusSprtU[20] = {
    40, 40, 40, 80, 80, 80, 80, 80, 112, 112,
    112, 112, 112, 144, 144, 144, 144, 56, 56, 56
};
u8 statusSprtV[20] = {
    16, 0, 8, 0, 8, 16, 24, 32, 0, 8,
    16, 24, 32, 0, 8, 16, 24, 0, 8, 16
};

menuWindowHandler_t statusWinHandlers[6] = {
    Menu_WinSetup,
    Menu_StatusWinOpen,
    Menu_StatusWinClose,
    Menu_StatusWinUpdate,
    Menu_StatusWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_StatusWindow

Message dispatcher of the Status window, mainMenuWindows[MENU_STATUS]; runs handler msg of
statusWinHandlers
================
*/
void Menu_StatusWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    statusWinHandlers[msg]( win, arg2, arg3, statusWinPanels, statusWinRects, 4, 2 );
}

/* ===== The Auto Battle window ===== */

/*
================
Menu_AutoBattleWinOpen

WINMSG_OPEN: mode 400 at the member's setting (gameChar_t autoBattle)
================
*/
void Menu_AutoBattleWinOpen( menuWindow_t *win )
{
    win->mode = 400;
    win->top = 0;
    win->cursor[0] = gameState.chars[gameState.party.ids[menuState->slot]].autoBattle;
    Menu_OpenWindow( win, noPanels, 0 );
    Menu_SetAutoBattleListLen( menuState->slot );
}

/*
================
Menu_AutoBattleWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Menu_AutoBattleWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

/*
================
Menu_AutoBattleWinUpdate

WINMSG_UPDATE: picks one of the six settings (autoBattleNames) for the member, refused while
UST_NULLIFY (0x10) locks it, and in a demo for all but the first; CURSOR_NEXT and CURSOR_PREV show
another member's. Shows the help line of the entry under the cursor (autoBattleHelp)
================
*/
s32 Menu_AutoBattleWinUpdate( menuWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    gameChar_t *ch;

    refresh = 0;
    cursor = -1;
    changed = 0;
    result = 0;
    prev = win->cursor[0];
    switch ( Menu_MoveCursor( win, menuListLen, 6, 1, 0 ) ) {
    case CURSOR_HELP:
        cursor = win->cursor[0];
        if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
            changed = 1;
        }
        break;
    case CURSOR_PICK:
        ch = &gameState.chars[gameState.party.ids[menuState->slot]];
        if ( ( ch->states & 0x10 ) || ( demoMode != 0 && win->cursor[0] != 0 ) ) {
            menuSound = 3;
        } else {
            menuSound = 1;
            ch->autoBattle = win->cursor[0];
        }
        break;
    case CURSOR_CANCEL:
        result = WINR_CLOSE;
        break;
    case CURSOR_PAGE:
        refresh = 1;
        break;
    case CURSOR_NEXT:
        menuState->slot = Menu_NextIndex( menuState->slot, partySize );
        refresh = 1;
        win->cursor[0] = gameState.chars[gameState.party.ids[menuState->slot]].autoBattle;
        break;
    case CURSOR_PREV:
        menuState->slot = Menu_PrevIndex( menuState->slot, partySize );
        refresh = 1;
        win->cursor[0] = gameState.chars[gameState.party.ids[menuState->slot]].autoBattle;
        break;
    }
    if ( refresh ) {
        Menu_SetAutoBattleListLen( menuState->slot );
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        scriptBlock.vars[0].n = skillNames[gameState.party.ids[menuState->slot]];
        Menu_OpenHelp( autoBattleHelp[gameState.party.ids[menuState->slot] * 6 + win->cursor[0]],
                       changed, 24, 190, 272, 32, PANELF_INSTANT );
    } else {
        Menu_CloseHelp();
    }
    return result;
}

/*
================
Menu_AutoBattleWinDraw

WINMSG_DRAW: the six autoBattleNames of the member with a mark at the one set, and the cursor
================
*/
void Menu_AutoBattleWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t *panel;
    s32 id;
    gameChar_t *ch;
    s32 shade;
    s32 i;
    s32 colour;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source; cdk makes no phantom slots), below
    // the reload slot of panel; the window functions use RECTs. R36: declared, unused
    RECT rect;

    id = gameState.party.ids[menuState->slot];
    ch = &gameState.chars[id];
    panel = &win->panel;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        shade = win->panel.bright;
        win->panel.bright = Menu_GetMemberBright( win, shade );
        Menu_DrawSprt( 10, ( ch->autoBattle * 16 ) | 10, 12, 12, 0, 180, 32, 0x1F3 );
        for ( i = 0; i < 6; i++ ) {
            Menu_DrawSprt( 10, i * 16 + 10, 12, 12, 12, 180, 48, 0x1F3 );
        }
        Menu_SetTPage( 0x340, 0x100 );
        textSpacing.advance = -8;
        for ( i = 0; i < 6; i++ ) {
            if ( i == 0 || demoMode == 0 ) {
                colour = textColour;
            } else {
                colour = 6;
            }
            Menu_Printf( 22, i * 16 + 11, colour, 0, autoBattleNames[id * 6 + i] );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        panel->bright = shade;
        if ( win->mode == 400 ) {
            Menu_DrawCursor( 8, ( ( win->cursor[0] - win->top ) * 16 ) | 10, 80, 12, 2 );
        }
    }
}

RECT autoBattleWinRects[] = {};
menuWindowHandler_t autoBattleWinHandlers[6] = {
    Menu_WinSetup,
    Menu_AutoBattleWinOpen,
    Menu_AutoBattleWinClose,
    Menu_AutoBattleWinUpdate,
    Menu_AutoBattleWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_AutoBattleWindow

Message dispatcher of the Auto Battle window, mainMenuWindows[MENU_AUTO_BATTLE]; runs handler msg
of autoBattleWinHandlers (no panels, no rects)
================
*/
void Menu_AutoBattleWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    autoBattleWinHandlers[msg]( win, arg2, arg3, noPanels, autoBattleWinRects, 0, 2 );
}

/* ===== The Options window ===== */

/*
================
Menu_OptionsWinOpen

WINMSG_OPEN: mode 600 at the first entry; sizes the window to its entries (optionCount: with
SYSF_DEBUG also OPTION_MAP)
================
*/
void Menu_OptionsWinOpen( menuWindow_t *win )
{
    s16 rows;

    win->mode = 600;
    win->cursor[0] = 0;
    win->top = 0;
    Menu_OpenWindow( win, noPanels, 0 );
    rows = 9;
    if ( sysFlags & SYSF_DEBUG ) {
        rows = 10;
    }
#ifdef PORT
    // PORT: its settings menu, behind the original's entries
    rows = Option_AddEntry( win, rows );
#endif
    optionCount = rows;
    win->panel.rect.h = ( rows + 1 ) * 16;
}

/*
================
Menu_OptionsWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Menu_OptionsWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

/*
================
Menu_OptionsWinUpdate

WINMSG_UPDATE: picks an entry of optionEntries. "Controller", "Icon", "Window" and "Load" are left
to Menu_RunMainMenu (screens of their own; "Load" is refused while game flag 0x1FC is set), the
others open the option page of their number. Shows the help line of the entry under the cursor
================
*/
s32 Menu_OptionsWinUpdate( menuWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;

    cursor = -1;
    changed = 0;
    result = 0;
    prev = win->cursor[0];
    switch ( Menu_MoveCursor( win, optionCount, optionCount, 1, 0 ) ) {
    case CURSOR_HELP:
        cursor = win->cursor[0];
        if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
            changed = 1;
        }
        break;
    case CURSOR_PICK:
#ifdef PORT
        // PORT: that menu opens over this window
        if ( Option_Pick( win->cursor[0] ) ) {
            menuSound = 1;
            break;
        }
#endif
        if ( win->cursor[0] == OPTION_CONTROLLER || win->cursor[0] == OPTION_ICON
             || win->cursor[0] == OPTION_WINDOW ) {
            menuSound = 1;
            result = WINR_ACTION;
        } else if ( win->cursor[0] == OPTION_LOAD ) {
            if ( Game_TestFlag( 0x1FC ) != 0 ) {
                menuSound = 3;
            } else {
                menuSound = 1;
                result = WINR_ACTION | WINR_EXIT | 0x400000;
            }
        } else {
            result = ( win->cursor[0] << WINF_PAGE_SHIFT ) | WINR_OPEN | MAINWIN_OPTION_PAGE;
        }
        break;
    case CURSOR_CANCEL:
        result = WINR_CLOSE;
        break;
    case CURSOR_SCROLL:
    case CURSOR_PAGE:
    case CURSOR_NEXT:
    case CURSOR_PREV:
        break;
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        Menu_OpenHelp( optionHelp[cursor], changed, 24, 190, 272, 32, PANELF_INSTANT );
    } else {
        Menu_CloseHelp();
    }
    return result;
}

/*
================
Menu_OptionsWinDraw

WINMSG_DRAW: the optionCount entries of optionEntries with their icons ("Load" dimmed while game
flag 0x1FC is set), and the cursor
================
*/
void Menu_OptionsWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t *panel;
    s32 i;
    s32 shade;
    s32 colour;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source; cdk makes no phantom slots), so it
    // is a declared object; the window functions use RECTs. R36: declared, unused
    RECT rect;

    panel = &win->panel;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        shade = win->panel.bright;
        for ( i = 0; i < optionCount; i++ ) {
            panel->bright = ( i == OPTION_LOAD && Game_TestFlag( 0x1FC ) != 0 ) ? shade / 2 : shade;
            Menu_DrawSprt( 10, i * 16 + 10, 12, 12, optionEntries[i]->col * 12, optionEntries[i]->row * 12,
                           optionEntries[i]->palette * 16, 0x1F3 );
        }
        Menu_SetTPage( 0x340, 0x100 );
        panel->bright = shade;
        textSpacing.advance = -7;
        for ( i = 0; i < optionCount; i++ ) {
            if ( i != OPTION_LOAD || Game_TestFlag( 0x1FC ) == 0 ) {
                colour = textColour;
            } else {
                colour = 6;
            }
            Menu_Printf( 22, i * 16 + 11, colour, 0, optionEntries[i]->text );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        if ( win->flags & WINF_FOCUS ) {
            Menu_DrawCursor( 8, ( ( win->cursor[0] - win->top ) * 16 ) | 10, 96, 13, 2 );
        } else {
            Menu_DrawCursor( 8, ( ( win->cursor[0] - win->top ) * 16 ) | 10, 96, 13, 1 );
        }
    }
}

RECT optionsWinRects[] = {};
menuWindowHandler_t optionsWinHandlers[6] = {
    Menu_WinSetup,
    Menu_OptionsWinOpen,
    Menu_OptionsWinClose,
    Menu_OptionsWinUpdate,
    Menu_OptionsWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_OptionsWindow

Message dispatcher of the Options window, mainMenuWindows[MENU_OPTIONS]; runs handler msg of
optionsWinHandlers (no panels, no rects)
================
*/
void Menu_OptionsWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    optionsWinHandlers[msg]( win, arg2, arg3, noPanels, optionsWinRects, 0, 2 );
}
