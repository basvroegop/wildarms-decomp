// menu_party.c -- the party menu, which picks the party's leader and tools, and the main menu's
// party window (mainMenuWindows[0]) (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x48D0C of WILDARMS.EXE, formerly 48D0C.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

/* ===== Commons ===== */

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;
menuRing_t partyMenuRing;

// BUG: besides the record itself, this unit was compiled against a loose byte at partyMenuRing + 6
// (the low byte of the record's sound field sound), not the record (decision N in AGENTS.md):
// retail reads and writes it with lbu/sb, which no access to the s16 member gives. Set by the
// script (Fld_ScrOpenMenu) to ask for the party menu; the script waits until a pick clears it
extern u8               partyMenuRequest;   // RULE-EXCEPTION: R2, decision N (see above)

/* ===== The party menu ===== */

/*
================
Menu_ListPartyChars

Fills partyMenuChars with the characters the party menu shows, in id order, -1 for one not in the
party (all three when the script asks for the menu or flag 0x1F7 is set), and returns the entry
of the party leader
================
*/
s32 Menu_ListPartyChars( void )
{
    s32 n;
    s32 leader;
    s32 id;
    s32 i;

    n = 0;
    leader = 0;
    for ( id = 0; id < 3; id++ ) {
        if ( partyMenuRequest != 0 || Game_TestFlag( 0x1F7 ) != 0 ) {
            partyMenuChars[n++] = id;
            leader = gameState.party.ids[0];
        } else {
            partyMenuChars[n] = -1;
            for ( i = 0; i < partySize; i++ ) {
                if ( gameState.party.ids[i] == id ) {
                    if ( i == 0 ) {
                        leader = n;
                    }
                    partyMenuChars[n++] = id;
                }
            }
        }
    }
    return leader;
}

s16 partyMenuOffsets[3][2] = {
    { 24, 32 },
    { 12, 16 },
    { 0, 0 }
};

/*
================
Menu_RunPartyMenu

Runs the party menu for one frame (the twin of menu_main's Menu_RunMainMenu for partyMenuRing): a
Tools window (MAINWIN_TOOLS, menu_tools) per character. State 0 opens the n windows on pad 0x8000000
or for the script (partyMenuRequest), centred for the party's size (partyMenuOffsets); state 1 hands
the pad to the active window, makes its character the leader (Fld_SetLeader; refused while flag
0x1F4 + id is set) or cancels, and moves between the windows with 0x4000/0x8000. Returns the pad
bits left over
================
*/
s32 Menu_RunPartyMenu( s32 pad )
{
    menuWindow_t *win;
    s32 n;
    s32 i;
    s32 ok;

    if ( !( runFlags & RUNF_SCREEN ) ) {
        if ( partyMenuRequest != 0 || Game_TestFlag( 0x1F7 ) != 0 ) {
            n = 3;
        } else {
            n = partySize;
        }
        menuRing = &partyMenuRing;
        switch ( menuRing->state ) {
        case 0:
            if ( Menu_IsPlayerFree() == 0 ) {
                break;
            }
            if ( partyMenuRequest == 0
                 && ( ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU | RUNF_SCRIPT ) )
                      || mapChange != 0 || scriptBlock.walkOnly != 0
                      || ( pushX | pushZ ) != 0 || areaGlow != 0
                      || gameState.player->act.state != 0 || toolRequest != 0
                      || gameState.player->escape != 0
                      || ( gameState.player->lift.actor != 0
                           && gameState.player->lift.state != 3 ) ) ) {
                if ( attractMode != 0 && ( pad & 0x8000000 ) ) {
                    Sys_ExecOpening();
                }
                break;
            }
            if ( !( pad & 0x8000000 ) && partyMenuRequest == 0 ) {
                break;
            }
            menuRing->icon = Menu_ListPartyChars();
            runFlags |= RUNF_KEY_REPEAT | RUNF_MENU;
            menuRing->state = 1;
            for ( i = 0; i < n; i++ ) {
                win = &mainMenuWindows[MAINWIN_TOOLS + i];
                win->flags = ( i == menuRing->icon ) ? WINF_SHOWN | WINF_FOCUS : WINF_SHOWN;
                win->dispatch( WINMSG_OPEN, win, 0, 0, partyMenuChars[i] );
                // the y adds the same first entry of the row as the x (retail reads offset 0 for
                // both). The row is dereferenced (*row): written [n - 1][0], GCC keeps an addiu -1
                // that retail folds into the table address
                win->panel.rect.x = mainMenuWindowDescs[MAINWIN_TOOLS + i].rect.x
                                     + ( ( partyMenuRequest != 0 || Game_TestFlag( 0x1F7 ) != 0 )
                                             ? 0 : *partyMenuOffsets[n - 1] );
                win->panel.rect.y = mainMenuWindowDescs[MAINWIN_TOOLS + i].rect.y
                                     + ( ( partyMenuRequest != 0 || Game_TestFlag( 0x1F7 ) != 0 )
                                             ? 0 : *partyMenuOffsets[n - 1] );
            }
            Snd_Play( 0x18 );
            break;
        case 1:
            cursorSounds &= ~CURSND_CANCEL;
            for ( i = 0; i < windowCount; i++ ) {
                win = windowList[windowOrder[i]];
                if ( !( win->flags & WINF_FOCUS ) ) {
                    continue;
                }
                win->dispatch( WINMSG_UPDATE, win );
                if ( pad & 0x8280000 ) {
                    ok = 1;
                    if ( pad & 0x8200000 ) {
                        if ( Game_TestFlag( partyMenuChars[menuRing->icon] + 0x1F4 ) != 0 ) {
                            Snd_Play( 3 );
                            ok = 0;
                        } else {
                            Snd_Play( 1 );
                            scriptBlock.menuChar = partyMenuChars[menuRing->icon];
                            Fld_SetLeader( partyMenuChars[menuRing->icon] );
                            pad &= ~0x28200000;
                        }
                    } else {
                        Snd_Play( 0x19 );
                        scriptBlock.menuChar = gameState.party.ids[0];
                    }
                    if ( ok ) {
                        menuRing->state = 0;
                        runFlags &= ~( RUNF_KEY_REPEAT | RUNF_MENU | RUNF_TEXTBOX );
                        for ( i = 0; i < windowCount; i++ ) {
                            win = windowList[windowOrder[i]];
                            if ( win->flags & WINF_SHOWN ) {
                                win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                                win->dispatch( WINMSG_CLOSE, win );
                            }
                        }
                        pad = 0;
                        partyMenuRequest = 0;
                    }
                }
                if ( pad & 0xC000 ) {
                    for ( i = 0; i < windowCount; i++ ) {
                        win = windowList[windowOrder[i]];
                        if ( win->flags & WINF_FOCUS ) {
                            win->flags &= ~WINF_FOCUS;
                        }
                    }
                    if ( ( pad & 0x4000 ) && menuRing->icon > 0 ) {
                        menuRing->icon--;
                        Snd_Play( 0 );
                    }
                    if ( ( pad & 0x8000 ) && menuRing->icon < n - 1 ) {
                        menuRing->icon++;
                        Snd_Play( 0 );
                    }
                    for ( i = 0; i < n; i++ ) {
                        win = &mainMenuWindows[MAINWIN_TOOLS + i];
                        win->flags = ( i == menuRing->icon ) ? WINF_SHOWN | WINF_FOCUS
                                                                : WINF_SHOWN;
                        win->dispatch( WINMSG_OPEN, win, 0, 0, partyMenuChars[i] );
                    }
                }
                break;
            }
            cursorSounds |= CURSND_CANCEL;
            break;
        }
        if ( runFlags & RUNF_MENU ) {
            runFlags |= RUNF_KEY_REPEAT;
        }
    }
    return pad;
}

/* ===== The party window ===== */

/*
================
Menu_PartyWinOpen

WINMSG_OPEN: with window flag 0x100 mode 900, to pick a member; with 0x200 mode 902, to pick the
target of an item or spell; else only shown
================
*/
void Menu_PartyWinOpen( menuWindow_t *win )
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
    Menu_OpenWindow( win, partyWinPanels, 2 );
}

/*
================
Menu_PartyWinClose

WINMSG_CLOSE: releases the window and its 2 panels
================
*/
void Menu_PartyWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, partyWinPanels, 2 );
}

/*
================
Menu_PartyWinUpdate

WINMSG_UPDATE: mode 900 moves menuState slot and opens the window of the menu (win->menu) for that
member, 901 waits under it; mode 902 moves the second cursor (menuState target) and hands the pick
to the menu (WINR_ACTION: Menu_UseItem, Menu_CastSpell), 903 waits
================
*/
s32 Menu_PartyWinUpdate( menuWindow_t *win )
{
    s32 result;

    result = 0;
    switch ( win->mode ) {
    case 900:
        menuState->slot = win->cursor[0];
        switch ( Menu_MoveCursor( win, partySize, 3, 1, 0 ) ) {
        case CURSOR_PICK:
            menuSound = 1;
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
            win->mode = 0;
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
            result = WINR_ACTION;
            win->mode = 903;
            break;
        case CURSOR_CANCEL:
            menuState->target = -1;
            result = WINR_BACK;
            win->mode = ( win->menu != MENU_ITEM ) ? 901 : 0;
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
Menu_PartyWinDraw

WINMSG_DRAW: per member the frame pieces, the face (Game_GetCharLook, Menu_WarnColour), the state
icons, the name, level, HP, MP and Auto Battle plan; the leader's tool. While a target is picked
(modes 902 and 903), the first four stats of the member under the cursor, or for a Small Flower
its luck word (conditionNames), with a mark on the one the item raises; else the gella. Last the
cursors
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail leaves the slot of
// the mode test's beq empty because $v0 is live at the exit; decision A, as Menu_ItemWinDraw)
s32 Menu_PartyWinDraw( menuWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;
    menuPanel_t      *panel;
    gameChar_t      *ch;
    s32             i;      // RULE-EXCEPTION: R30, also the stat under the cursor: retail keeps it
                            // in the loop index's register (s3; US and EU)
    s32             id;
    s32             face;   // RULE-EXCEPTION: R30, also the state bit counter: retail keeps both in
                            // one pseudo (s2); a counter of its own costs 44 words in US and EU
    s32             pose;
    s32             col;    // the face's first column in the face sheet, as Menu_StatusWinDraw
    s32             tool;
    s32             pick;   // picking a stat or a word (modes 902, 903)
    s32             word;   // a Small Flower is used: show the luck word

    panel = &win->panel;
    if ( panel->state == PANEL_OPEN ) {
        pick = win->mode == 902 || win->mode == 903;
        if ( pick ) {
            word = 0;
            if ( win->menu == MENU_ITEM && gameState.itemCounts[menuState->itemSlot] != 0 ) {
                word = gameState.items[menuState->itemSlot] == ITEM_SMALL_FLOWER;
            }
        }
        Menu_SetDrawTarget( ot, panel );
        if ( !( win->flags & WINF_FOCUS ) && menuState->slot >= 0 ) {
            win->cursor[0] = menuState->slot;
        }
        for ( i = 0; i < partySize; i++ ) {
            Menu_DrawSprt( 14, i * 48 + 44, 16, 8, 40, 16, 0x3C0, 0x107 );
            Menu_DrawSprt( 46, i * 48 + 21, 16, 8, 40, 0, 0x3C0, 0x107 );
            Menu_DrawSprt( 46, i * 48 + 31, 16, 8, 40, 8, 0x3C0, 0x107 );
        }
        if ( pick ) {
            if ( word ) {
                Menu_DrawSprt( 12, 172, 24, 8, 56, 0, 0x3C0, 0x107 );
            } else {
                for ( i = 0; i < 4; i++ ) {
                    Menu_DrawSprt( i % 2 * 56 + 12, i / 2 * 12 + 166, 24, 8, 112, i * 8 + 8, 0x3C0,
                                   0x107 );
                }
            }
        } else {
            Menu_DrawSprt( 96, 176, 24, 8, 144, 32, 0x3C0, 0x107 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        for ( i = 0; i < partySize; i++ ) {
            id = gameState.party.ids[i];
            ch = &gameState.chars[id];
            face = Game_GetCharLook( id );
            pose = Menu_WarnColour( ch->hp, ch->maxHp, ch->states );
            col = face % 2 * 9;
            Menu_DrawSprt( 16, i * 48 + 8, 24, 32, ( pose * 3 + col ) * 8,
                           face / 2 * 32 + 192, face * 16, 0x1EC );
            Menu_SetTPage( 0x3C0, 0x1C0 );
        }
        for ( i = 0; i < partySize; i++ ) {
            id = gameState.party.ids[i];
            ch = &gameState.chars[id];
            for ( face = 0; face < 8; face++ ) {
                if ( ch->states & ( 0x80 >> face ) ) {
                    Menu_DrawSprt( face * 8 + 52, i * 48 + 45, 8, 8, face * 8, 56, 0x3D0,
                                   0x101 );
                }
            }
        }
        Menu_SetTPage( 0x380, 0x100 );
        ch = &gameState.chars[gameState.party.ids[0]];
        tool = ch->tools[ch->tool];
        if ( !pick && tool != 0xFF ) {
            Menu_DrawSprt( 14, 168, 16, 16, tool * 16, 104, 0x3F0, tool + 0x100 );
        }
        Menu_SetTPage( 0x380, 0x100 );
        for ( i = 0; i < partySize; i++ ) {
            id = gameState.party.ids[i];
            textSpacing.advance = -8;
            ch = &gameState.chars[id];
            Menu_Printf( 52, i * 48 + 7, Menu_CharColour( ch ), 0, "%8s", charNames[id] );
            textSpacing.advance = 8;
            Menu_Printf( 30, i * 48 + 42, textColour, 0, "%2d", ch->level + 1 );
            textSpacing.advance = 6;
            Menu_Printf( 62, i * 48 + 19, Menu_ValueColour( ch->hp, ch->maxHp ), 0, "%4d/%4d",
                         ch->hp, ch->maxHp );
            Menu_Printf( 62, i * 48 + 29, Menu_ValueColour( ch->mp, ch->maxMp ), 0, "%4d/%4d",
                         ch->mp, ch->maxMp );
            textSpacing.advance = -8;
            if ( ch->states == 0 ) {
                Menu_Printf( 52, i * 48 + 42, textColour, 0, autoBattleNames[id * 6 + ch->autoBattle] );
            }
        }
        textSpacing.advance = 8;
        if ( pick ) {
            id = gameState.party.ids[win->cursor[1]];
            Game_CalcStats( &gameState.chars[id], -1, -1 );
            if ( win->menu == MENU_ITEM && gameState.itemCounts[menuState->itemSlot] != 0 ) {
                if ( word ) {
                    // the width of the word: a flat index into the 7-byte rows and a test at
                    // the top, as Menu_EquipListWinDraw
                    for ( i = 0; ; i++ ) {
                        if ( conditionNames[0][statTotals[0][STAT_LUCK] * 7 + i] == ' '
                             || conditionNames[0][statTotals[0][STAT_LUCK] * 7 + i] == '\0' ) {
                            break;
                        }
                    }
                    if ( statTotals[0][STAT_LUCK] < 4 ) {
                        Menu_SetTPage( 0x3C0, 0x100 );
                        Menu_DrawSprt( i * 8 + 40, 172, 6, 8,
                                       ( frameTimer.vsyncs << 1 & 0x18 ) + 208, 8, 0x3D0, 0x109 );
                        Menu_SetTPage( 0x380, 0x100 );
                    }
                } else {
                    if ( gameState.items[menuState->itemSlot] >= ITEM_POWER_APPLE
                         && gameState.items[menuState->itemSlot] < ITEM_POWER_APPLE + 4 ) {
                        i = gameState.items[menuState->itemSlot] - ITEM_POWER_APPLE;
                        if ( statTotals[0][i] < 999 ) {
                            Menu_SetTPage( 0x3C0, 0x100 );
                            Menu_DrawSprt( i % 2 * 56 + 60, i / 2 * 12 + 166, 6, 8,
                                           ( frameTimer.vsyncs << 1 & 0x18 ) + 208, 8, 0x3D0,
                                           0x109 );
                            Menu_SetTPage( 0x380, 0x100 );
                        }
                    }
                }
            }
            if ( word ) {
                Menu_Printf( 40, 170, textColour, 0, conditionNames[statTotals[0][STAT_LUCK]] );
            } else {
                for ( i = 0; i < 4; i++ ) {
                    Menu_Printf( i % 2 * 56 + 36, i / 2 * 12 + 164, textColour, 0, "%3d",
                                 statTotals[0][i] );
                }
            }
        } else {
            Menu_Printf( 38, 174, textColour, 0, "%7ld", gameState.gella );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        if ( win->mode != 0 ) {
            if ( win->mode == 900 ) {
                if ( win->flags & WINF_SELECT_ALL ) {
                    Menu_DrawCursor( 8, 8, 112, partySize * 48, 2 );
                } else {
                    Menu_DrawCursor( 8, win->cursor[0] * 48 | 8, 112, 48, 2 );
                }
            }
            if ( win->mode == 901 ) {
                Menu_DrawCursor( 8, win->cursor[0] * 48 | 8, 112, 48, 1 );
            }
            if ( win->mode == 902 || win->mode == 903 ) {
                if ( win->menu != MENU_ITEM ) {
                    Menu_DrawCursor( 8, win->cursor[0] * 48 | 8, 112, 48, 1 );
                }
                if ( win->flags & WINF_SELECT_ALL ) {
                    Menu_DrawCursor( 8, 8, 112, partySize * 48, 2 );
                } else {
                    Menu_DrawCursor( 8, win->cursor[1] * 48 | 8, 112, 48, 2 );
                }
            }
        }
    }
}

RECT partyWinRects[2] = {
    { 0, 0, 128, 160 },
    { 0, 160, 128, 32 }
};

menuWindowHandler_t partyWinHandlers[6] = {
    Menu_WinSetup,
    Menu_PartyWinOpen,
    Menu_PartyWinClose,
    Menu_PartyWinUpdate,
    Menu_PartyWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_PartyWindow

Message dispatcher of the party window, mainMenuWindows[MAINWIN_PARTY]: picks a character for the
menus of Skill, Equip, Auto Battle and Status, and the target of an item; runs handler msg of
partyWinHandlers
================
*/
void Menu_PartyWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    partyWinHandlers[msg]( win, arg2, arg3, partyWinPanels, partyWinRects, 2, 2 );
}
