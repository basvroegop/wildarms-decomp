// 4E220.c -- purpose open (placeholder unit name, R7): main menu windows split off 48D0C by their
// own copies of "%2d", "%4d/%4d", "%3d", "%2d%%" and "%7ld" (boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E28;
s16 partySize;
s16 D_800D2D50;

/*
================
func_8005EE40

Window handler 1 (open)
================
*/
void func_8005EE40( menuWindow_t *win )
{
    win->mode = 500;
    Menu_OpenWindow( win, D_800DC998, 4 );
    Menu_DrawCharName( menuState->slot );
}

/*
================
func_8005EE88

Window handler 2 (release): releases the window and its 4 panels
================
*/
void func_8005EE88( menuWindow_t *win )
{
    Menu_CloseWindow( win, D_800DC998, 4 );
}

/*
================
func_8005EEB0

Window handler 3 (update). While D_800D2C5C bit 0 is set, pad bit 0x1000 with 0x8000000,
0x200000 or 0x80000 cycles unk_1C, raises or lowers the current character's level (unk_2)
================
*/
s32 func_8005EEB0( menuWindow_t *win )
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
    if ( ( D_800D2C5C & 1 ) && ( ( pad = Sys_GetPadActions() ) & 0x1000 ) ) {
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
            if ( sysFlags & 0x22 ) {
                // R36 guess: retail counts an empty three-pass loop here (a body compiled out,
                // such as a debug macro that expands to nothing); without the loop it does not match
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
func_8005F278

Window handler 4 (draw): the status of the current character. The frame pieces of
D_800C8A28.., the face (func_80045F84, Menu_WarnColour), the state icons of unk_1, the equipment
icons, the tool of tools[tool]; then the level, the two value pairs coloured by
Menu_ValueColour, the nine stats of statTotals (Game_CalcStats), the experience and what the next
level needs (charLevels; none at the top level D_800D2D50), the class name, the equipment
names, the tool name and, with unk_1 clear, the character's autoBattleNames text
================
*/
void func_8005F278( menuWindow_t *win, u_long *ot )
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
            Menu_DrawSprt( D_800C8A28[i], D_800C8A3C[i], D_800C8A50[i], D_800C8A64[i], D_800C8A78[i],
                           D_800C8A8C[i], 0x3C0, 0x107 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        Menu_DrawSprt( 20, 10, 96, 12, 0, 244, 0x3C0, 0x10F );
        Menu_SetTPage( 0, 0x1F4 );
        face = func_80045F84( id );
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
        for ( i = 0; i < 5; i++ ) {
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
        textSpacing.unk_0 = 8;
        Menu_Printf( 28, 28, textColour, 0, "%2d", ch->level + 1 );
        Menu_Printf( 184, 6, Menu_ValueColour( ch->hp, ch->maxHp ), 0, "%4d/%4d", ch->hp,
                     ch->maxHp );
        Menu_Printf( 184, 16, Menu_ValueColour( ch->mp, ch->maxMp ), 0, "%4d/%4d", ch->mp,
                     ch->maxMp );
        textSpacing.unk_0 = 7;
        for ( i = 0; i < 4; i++ ) {
            Menu_Printf( 192, i * 18 + 56, textColour, 0, "%3d", statTotals[0][i] );
        }
        for ( ; i < 7; i++ ) {
            Menu_Printf( 244, i * 18 - 16, textColour, 0, "%3d", statTotals[0][i] );
        }
        Menu_Printf( 244, 110, textColour, 0, "%2d%%", statTotals[0][7] );
        Menu_Printf( 200, 128, textColour, 0, conditionNames[statTotals[0][8]] );
        Menu_Printf( 208, 146, textColour, 0, "%7ld", ch->exp );
        if ( ch->level == D_800D2D50 ) {
            Menu_Printf( 208, 158, textColour, 0, D_80017FAC[0] );
        } else {
            Menu_Printf( 208, 158, textColour, 0, "%7ld", levels[ch->level + 1].exp - ch->exp );
        }
        textSpacing.unk_0 = -8;
        Menu_Printf( 48, 28, textColour, 0, classNames[id] );
        textSpacing.unk_0 = -7;
        for ( i = 0; i < 5; i++ ) {
            if ( ch->equip[i] >= 0 ) {
                Menu_Printf( 56, i * 16 + 57, textColour, 0, itemNames[ch->equip[i]]->name );
            }
        }
        textSpacing.unk_0 = -8;
        if ( tool != 0xFF ) {
            Menu_Printf( 60, 156, textColour, 0, toolNames[tool] );
        }
        if ( ch->states == 0 ) {
            Menu_Printf( 192, 30, textColour, 0, autoBattleNames[id * 6 + ch->autoBattle] );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
    }
}

RECT D_800C8A08[4] = {
    { 0, 0, 272, 48 },
    { 0, 48, 160, 96 },
    { 0, 144, 160, 32 },
    { 160, 48, 112, 128 }
};

// read by func_8005F278
u8 D_800C8A28[20] = { 12, 168, 168, 8, 8, 8, 8, 8, 8, 168, 168, 168, 168, 220, 220, 220, 220, 168, 176, 176 };
u8 D_800C8A3C[20] = { 30, 8, 18, 60, 76, 92, 108, 124, 159, 58, 76, 94, 112, 58, 76, 94, 112, 130, 148, 160 };
u8 D_800C8A50[20] = { 16, 16, 16, 32, 32, 32, 32, 32, 32, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24 };
u8 D_800C8A64[20] = { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8 };
u8 D_800C8A78[20] = { 40, 40, 40, 80, 80, 80, 80, 80, 112, 112, 112, 112, 112, 144, 144, 144, 144, 56, 56, 56 };
u8 D_800C8A8C[20] = { 16, 0, 8, 0, 8, 16, 24, 32, 0, 8, 16, 24, 32, 0, 8, 16, 24, 0, 8, 16 };

menuWindowHandler_t D_800C8AA0[6] = {
    Menu_WinSetup,
    func_8005EE40,
    func_8005EE88,
    func_8005EEB0,
    func_8005F278,
    Menu_WinDrawPanels
};

/*
================
Menu_StatusWindow

Message dispatcher of the Status window, mainMenuWindows[MENU_STATUS]; runs handler msg of
D_800C8AA0
================
*/
void Menu_StatusWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AA0[msg]( win, arg2, arg3, D_800DC998, D_800C8A08, 4, 2 );
}

/*
================
func_8005FA78

Window handler 1 (open)
================
*/
void func_8005FA78( menuWindow_t *win )
{
    win->mode = 400;
    win->top = 0;
    win->cursor[0] = gameState.chars[gameState.party.ids[menuState->slot]].autoBattle;
    Menu_OpenWindow( win, noPanels, 0 );
    func_800458BC( menuState->slot );
}

/*
================
func_8005FB08

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005FB08( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

/*
================
func_8005FB30

Window handler 3 (update): picks one of the six autoBattleHelp entries for the current character;
left/right step through the party
================
*/
s32 func_8005FB30( menuWindow_t *win )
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
        func_800458BC( menuState->slot );
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        D_8010DFB8.unk_0[0].n = skillNames[gameState.party.ids[menuState->slot]];
        Menu_OpenHelp( autoBattleHelp[gameState.party.ids[menuState->slot] * 6 + win->cursor[0]],
                       changed, 24, 190, 272, 32, PANELF_INSTANT );
    } else {
        Menu_CloseHelp();
    }
    return result;
}

/*
================
func_8005FE24

Window handler 4 (draw): the six autoBattleNames texts of the current character and the cursor
================
*/
void func_8005FE24( menuWindow_t *win, u_long *ot )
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
        textSpacing.unk_0 = -8;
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

RECT D_800C8AB8_rects[] = {};
menuWindowHandler_t D_800C8AB8[6] = {
    Menu_WinSetup,
    func_8005FA78,
    func_8005FB08,
    func_8005FB30,
    func_8005FE24,
    Menu_WinDrawPanels
};

/*
================
Menu_AutoBattleWindow

Message dispatcher of the Auto Battle window, mainMenuWindows[MENU_AUTO_BATTLE]; runs handler msg of
D_800C8AB8 (no panels, no rects)
================
*/
void Menu_AutoBattleWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AB8[msg]( win, arg2, arg3, noPanels, D_800C8AB8_rects, 0, 2 );
}

/*
================
func_800600BC

Window handler 1 (open)
================
*/
void func_800600BC( menuWindow_t *win )
{
    s16 rows;

    win->mode = 600;
    win->cursor[0] = 0;
    win->top = 0;
    Menu_OpenWindow( win, noPanels, 0 );
    rows = 9;
    if ( sysFlags & 0x22 ) {
        rows = 10;
    }
    D_800D2E28 = rows;
    win->panel.rect.h = ( rows + 1 ) * 16;
}

/*
================
func_8006012C

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8006012C( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

/*
================
func_80060154

Window handler 3 (update): runs the cursor over D_800D2E28 rows and shows the help line of the
entry under it
================
*/
s32 func_80060154( menuWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;

    cursor = -1;
    changed = 0;
    result = 0;
    prev = win->cursor[0];
    switch ( Menu_MoveCursor( win, D_800D2E28, D_800D2E28, 1, 0 ) ) {
    case CURSOR_HELP:
        cursor = win->cursor[0];
        if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
            changed = 1;
        }
        break;
    case CURSOR_PICK:
        if ( win->cursor[0] == 0 || win->cursor[0] == 6 || win->cursor[0] == 7 ) {
            menuSound = 1;
            result = WINR_ACTION;
        } else if ( win->cursor[0] == 8 ) {
            if ( Game_TestFlag( 0x1FC ) != 0 ) {
                menuSound = 3;
            } else {
                menuSound = 1;
                result = WINR_ACTION | WINR_EXIT | 0x400000;
            }
        } else {
            result = ( win->cursor[0] << 24 ) | 0x4000C;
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
func_800602F8

Window handler 4 (draw): the D_800D2E28 entries of optionEntries with their icons, and the cursor;
entry 8 is dimmed while flag 0x1FC is set
================
*/
void func_800602F8( menuWindow_t *win, u_long *ot )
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
        for ( i = 0; i < D_800D2E28; i++ ) {
            panel->bright = ( i == 8 && Game_TestFlag( 0x1FC ) != 0 ) ? shade / 2 : shade;
            Menu_DrawSprt( 10, i * 16 + 10, 12, 12, optionEntries[i]->col * 12, optionEntries[i]->row * 12,
                           optionEntries[i]->palette * 16, 0x1F3 );
        }
        Menu_SetTPage( 0x340, 0x100 );
        panel->bright = shade;
        textSpacing.unk_0 = -7;
        for ( i = 0; i < D_800D2E28; i++ ) {
            if ( i != 8 || Game_TestFlag( 0x1FC ) == 0 ) {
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

RECT D_800C8AD0_rects[] = {};
menuWindowHandler_t D_800C8AD0[6] = {
    Menu_WinSetup,
    func_800600BC,
    func_8006012C,
    func_80060154,
    func_800602F8,
    Menu_WinDrawPanels
};

/*
================
Menu_OptionsWindow

Message dispatcher of the Options window, mainMenuWindows[MENU_OPTIONS]; runs handler msg of
D_800C8AD0 (no panels, no rects)
================
*/
void Menu_OptionsWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AD0[msg]( win, arg2, arg3, noPanels, D_800C8AD0_rects, 0, 2 );
}
