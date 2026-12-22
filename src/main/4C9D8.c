// 4C9D8.c -- purpose open (placeholder unit name, R7): the equipment slot window and the picker it opens,
// split off 4A38C (its own copies of "%3d" and "%2d%%"; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;

/*
================
func_8005D5F8

Window handler 1 (open)
================
*/
void func_8005D5F8( menuWindow_t *win )
{
    win->mode = 300;
    win->cursor[0] = 0;
    win->top = 0;
    Menu_OpenWindow( win, D_800DC938, 2 );
}

/*
================
func_8005D630

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005D630( menuWindow_t *win )
{
    Menu_CloseWindow( win, D_800DC938, 2 );
}

/*
================
func_8005D658

Window handler 3 (update): the five equipment slots of the current character; entry 5 fills the
slots other than 1 and 4 from menuListIds, left/right step through the party

Its stack frame has bytes no instruction touches: GCC 2.7.2 gives a stack slot to every pseudo
that combine leaves dead (a folded slt or sign extension, or the address of a member of
gameState), so the frame records how the source was written
================
*/
s32 func_8005D658( menuWindow_t *win )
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
        switch ( Menu_MoveCursor( win, 6, 6, 1, 0 ) ) {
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
                if ( win->cursor[0] == 5 ) {
                    for ( slot = 0; slot < 5; slot++ ) {
                        if ( slot != 1 && slot != 4 ) {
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
                    win->cursor[0] = 5;
                } else {
                    result = WINR_OPEN | 5;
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
        if ( cursor == 5 || ch->equip[cursor] < 0 ) {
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
func_8005D9F4

Halves value when the current character has flag 0x10 set
================
*/
s32 func_8005D9F4( menuWindow_t *win, s32 value )
{
    if ( gameState.chars[gameState.party.ids[menuState->slot]].states & 0x10 ) {
        value /= 2;
    }
    return value;
}

/*
================
func_8005DA60

Window handler 4 (draw): the five equipment slots of the current character, their entries
from itemNames, and the cursor
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail fills the last
// bne slot with li a0 because $v0 is live at the exit; decision A)
s32 func_8005DA60( menuWindow_t *win, u_long *ot )
{
    menuPanel_t *panel;
    gameChar_t *ch;
    s32 shade;
    s32 i;
    s32 y;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source), as in func_8005FE24 and
    // func_800602F8; the window functions use RECTs. R36: declared, unused
    RECT rect;

    ch = &gameState.chars[gameState.party.ids[menuState->slot]];
    panel = &win->panel;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        shade = win->panel.bright;
        win->panel.bright = func_8005D9F4( win, shade );
        for ( i = 0; i < 5; i++ ) {
            Menu_DrawSprt( 8, i * 16 + 16, 32, 8, 80, i * 8, 0x3C0, 0x107 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        for ( i = 0; i < 5; i++ ) {
            if ( ch->equip[i] >= 0 ) {
                Menu_DrawSprt( 38, i * 16 + 12, 12, 12, ch->equip[i] % 20 * 12,
                               ch->equip[i] / 20 * 12, itemNames[ch->equip[i]]->palette * 16,
                               0x1F3 );
            }
        }
        Menu_SetTPage( 0x340, 0x100 );
        Menu_DrawSprt( 36, 108, 72, 8, 176, 0, 0x3C0, 0x107 );
        Menu_SetTPage( 0x380, 0x100 );
        textSpacing.unk_0 = -7;
        for ( i = 0; i < 5; i++ ) {
            if ( ch->equip[i] >= 0 ) {
                Menu_Printf( 50, i * 16 + 13, textColour, 0, itemNames[ch->equip[i]]->name );
            }
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        panel->bright = shade;
        if ( win->cursor[0] != 5 ) {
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

RECT D_800C89B8[2] = {
    { 0, 0, 144, 96 },
    { 0, 96, 144, 32 }
};

menuWindowHandler_t D_800C89C8[6] = {
    Menu_WinSetup,
    func_8005D5F8,
    func_8005D630,
    func_8005D658,
    func_8005DA60,
    Menu_WinDrawPanels
};

/*
================
Menu_EquipWindow

Message dispatcher of the Equip window, mainMenuWindows[MENU_EQUIP]; runs handler msg of D_800C89C8
================
*/
void Menu_EquipWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89C8[msg]( win, arg2, arg3, D_800DC938, D_800C89B8, 2, 2 );
}

/*
================
func_8005DE0C

Window handler 1 (open)
================
*/
void func_8005DE0C( menuWindow_t *win )
{
    win->cursor[0] = 0;
    win->top = 0;
    Menu_OpenWindow( win, D_800DC968, 2 );
    Menu_FillEquipList( win, gameState.party.ids[menuState->slot], menuState->equipSlot );
    menuListShown = 14;
}

/*
================
func_8005DE80

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005DE80( menuWindow_t *win )
{
    Menu_CloseWindow( win, D_800DC968, 2 );
}

/*
================
func_8005DEA8

Window handler 3 (update): picks an entry of menuListIds for the current character and shows its
itemHelp text; left/right step through the party
================
*/
s32 func_8005DEA8( menuWindow_t *win )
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
func_8005E17C

Window handler 4 (draw): the status of the current character beside the menuListIds list. The
frame pieces, the face (func_80045F84, Menu_WarnColour), the state icons of unk_1, the icon of
equipment slot menuState->equipSlot, the changed-stat markers of statTotals, the list icons from
row unk_22; then the name, level, the two value pairs coloured by Menu_ValueColour, the stats with
the new values beside the changed ones, the slot's entry name, the character's autoBattleNames text
(unk_1 clear), the counts and names of the list, and the cursors
================
*/
void func_8005E17C( menuWindow_t *win, u_long *ot )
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
        n = func_80045F84( id );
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
        for ( i = 0; i < 8; i++ ) {
            if ( statTotals[0][i] != statTotals[1][i] ) {
                Menu_DrawSprt( 68, i * 10 + 91, 8, 12, ( D_801322B8.unk_0 << 1 & 0x18 ) + 176,
                               statTotals[0][i] > statTotals[1][i] ? 20 : 8, 0x3D0, 0x109 );
            }
        }
        if ( statTotals[0][i] != statTotals[1][i] ) {
            // the width of the condition word: a flat index into the 7-byte rows and a test at the
            // top (retail indexes row * 7 + n every pass and tests before the jump back)
            for ( n = 0; ; n++ ) {
                if ( conditionNames[0][statTotals[0][8] * 7 + n] == ' '
                     || conditionNames[0][statTotals[0][8] * 7 + n] == '\0' ) {
                    break;
                }
            }
            Menu_DrawSprt( n * 8 + 48, i * 10 + 91, 8, 12, ( D_801322B8.unk_0 << 1 & 0x18 ) + 176,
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
        textSpacing.unk_0 = -8;
        Menu_Printf( 52, 7, Menu_CharColour( ch ), 0, "%8s", charNames[id] );
        textSpacing.unk_0 = 8;
        Menu_Printf( 30, 42, textColour, 0, "%2d", ch->level + 1 );
        textSpacing.unk_0 = 6;
        Menu_Printf( 62, 19, Menu_ValueColour( ch->hp, ch->maxHp ), 0, "%4d/%4d", ch->hp,
                     ch->maxHp );
        Menu_Printf( 62, 29, Menu_ValueColour( ch->mp, ch->maxMp ), 0, "%4d/%4d", ch->mp,
                     ch->maxMp );
        textSpacing.unk_0 = 7;
        for ( i = 0; i < 7; i++ ) {
            Menu_Printf( 40, i * 10 + 90, textColour, 0, "%3d", statTotals[0][i] );
        }
        Menu_Printf( 40, 160, textColour, 0, "%2d%%", statTotals[0][7] );
        Menu_Printf( 48, 170, textColour, 0, conditionNames[statTotals[0][8]] );
        for ( i = 0; i < 7; i++ ) {
            if ( statTotals[0][i] > statTotals[1][i] ) {
                Menu_Printf( 80, i * 10 + 90, 7, 0, "%3d", statTotals[1][i] );
            } else if ( statTotals[0][i] < statTotals[1][i] ) {
                Menu_Printf( 80, i * 10 + 90, 3, 0, "%3d", statTotals[1][i] );
            }
        }
        if ( statTotals[0][7] > statTotals[1][7] ) {
            Menu_Printf( 80, 160, 7, 0, "%2d%%", statTotals[1][7] );
        } else if ( statTotals[0][7] < statTotals[1][7] ) {
            Menu_Printf( 80, 160, 3, 0, "%2d%%", statTotals[1][7] );
        }
        textSpacing.unk_0 = -7;
        i = menuState->equipSlot;
        if ( ch->equip[i] >= 0 ) {
            Menu_Printf( 32, 69, textColour, 0, itemNames[ch->equip[i]]->name );
        }
        if ( ch->states == 0 ) {
            Menu_Printf( 52, 42, textColour, 0, autoBattleNames[id * 6 + ch->autoBattle] );
        }
        textSpacing.unk_0 = 8;
        for ( i = 0; i < menuListShown; i++ ) {
            count = menuListCounts[i + win->top];
            if ( count != 0 && i + win->top < 64 ) {
                Menu_Printf( 244, i * 12 + 13, textColour, 0, "%2d", count );
            }
        }
        textSpacing.unk_0 = -7;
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

RECT D_800C89E0[2] = {
    { 0, 0, 128, 192 },
    { 128, 0, 144, 192 }
};

menuWindowHandler_t D_800C89F0[6] = {
    Menu_WinSetup,
    func_8005DE0C,
    func_8005DE80,
    func_8005DEA8,
    func_8005E17C,
    Menu_WinDrawPanels
};

/*
================
func_8005EDE4

Window message dispatcher: runs handler msg of D_800C89F0
================
*/
void func_8005EDE4( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89F0[msg]( win, arg2, arg3, D_800DC968, D_800C89E0, 2, 2 );
}
