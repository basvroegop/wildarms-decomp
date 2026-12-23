// menu_optionpage.c -- the option pages of the main menu (MAINWIN_OPTION_PAGE): the screen behind
// an entry of the options list, and the lists of maps and of Teleport's places (invented names, R7;
// reports/units.md section 5)
// Starts at file offset 0x4F968 of WILDARMS.EXE, formerly 4F968.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

// OPTION_MAP and OPTION_TELEPORT build their list from this slot of menuListIds/menuListCounts on
#define PAGE_LIST_FIRST 64

// OPTION_SCREEN: the entry being moved (screenEntryLabels), 0 for the main screen
u8 screenEntry = 0;

// The letters of the kinds of maps (Menu_GetMapLetter)
char *mapLetters[5] = { "O", "T", "D", "E", "?" };

// the page's cursor (Menu_MoveCursor)
s32 optionPageCount = 2;    // entries
s32 optionPageRows = 2;     // visible rows
s32 optionPageCols = 2;

// interim: "" is a string literal of Menu_OptionPageOpen and of Menu_OptionPageUpdate, which is
// still asm; it becomes the literal again once Menu_OptionPageUpdate is C
char D_800D2718[] = "";

// Window message handlers, run by Menu_OptionPageWindow
menuWindowHandler_t optionPageWinHandlers[6] = {
    Menu_WinSetup, Menu_OptionPageOpen, Menu_OptionPageClose, Menu_OptionPageUpdate,
    Menu_OptionPageDraw, Menu_WinDrawPanels,
};

/* ===== The list of maps ===== */

/*
================
Menu_GetMapLetter

The letter of map n's kind on the page OPTION_MAP (debug), by the map numbers of placeNames: "O" the
world maps (0, 1), "T" the towns (2-34), "D" the dungeons (35-74), "E" (75-115), "?" the rest
================
*/
char *Menu_GetMapLetter( s32 n )
{
    s32 kind;

    if ( n < 2 ) {
        kind = 0;
    } else if ( n < 35 ) {
        kind = 1;
    } else if ( n < 75 ) {
        kind = 2;
    } else if ( n < 116 ) {
        kind = 3;
    } else {
        kind = 4;
    }
    return mapLetters[kind];
}

/*
================
Menu_GetMapNumber

The 1-based number of map n within its kind (Menu_GetMapLetter)
================
*/
s32 Menu_GetMapNumber( s32 n )
{
    if ( n >= 2 ) {
        if ( n < 35 ) {
            n -= 2;
        } else if ( n < 75 ) {
            n -= 35;
        } else if ( n < 116 ) {
            n -= 75;
        } else {
            n -= 116;
        }
    }
    return n + 1;
}

/* ===== The option pages ===== */

/*
================
Menu_OptionPageOpen

Opens an option page: mode takes the page (OPTION_*) from the flags' WINF_PAGE_SHIFT bits, which
sets the window's place, its cursor (on the setting's value) and its rows and columns. OPTION_MAP
lists all maps, OPTION_TELEPORT the known places of the current world map
================
*/
void Menu_OptionPageOpen( menuWindow_t *win )
{
    s32 count;
    s32 i;
    s32 j;

    win->cursor[0] = 0;
    win->top = 0;
    win->mode = ( win->flags >> WINF_PAGE_SHIFT ) & 0xF;

    switch ( win->mode ) {
    case OPTION_CONTROLLER:
        win->panel.rect.x = 30;
        win->panel.rect.y = 64;
        win->panel.rect.w = 256;
        win->panel.rect.h = 144;
        optionPageCount = 1;
        optionPageRows = 1;
        optionPageCols = 1;
        break;

    case OPTION_MVS:
        win->cursor[0] = gameSettings.battleView;
        win->panel.rect.x = 120;
        win->panel.rect.y = 80;
        win->panel.rect.w = 128;
        win->panel.rect.h = 80;
        optionPageCount = 4;
        optionPageRows = 4;
        optionPageCols = 1;
        break;

    case OPTION_SOUND:
        i = 1;
        win->cursor[0] = gameSettings.soundMode;
        if ( sysFlags & SYSF_DEBUG ) {
            i = 3;
        }
        win->panel.rect.x = 120;
        win->panel.rect.y = 96;
        win->panel.rect.w = 144;
        win->panel.rect.h = ( i + 1 ) * 16;
        optionPageCount = i * 2;
        optionPageRows = i;
        optionPageCols = 2;
        break;

    case OPTION_SAVER:
        win->cursor[0] = gameSettings.screenSaver;
        win->panel.rect.x = 120;
        win->panel.rect.y = 112;
        win->panel.rect.w = 112;
        win->panel.rect.h = 48;
        optionPageCount = 2;
        optionPageRows = 1;
        optionPageCols = 2;
        break;

    case OPTION_CURSOR:
        win->cursor[0] = gameSettings.cursorMemory;
        win->panel.rect.x = 120;
        win->panel.rect.y = 128;
        win->panel.rect.w = 144;
        win->panel.rect.h = 64;
        optionPageCount = 4;
        optionPageRows = 2;
        optionPageCols = 2;
        break;

    case OPTION_SCREEN:
        optionPageRows = 1;
        optionPageCols = 1;
        optionPageCount = 0;
        mainMenuWindows[MAINWIN_PARTY].flags &= ~WINF_SHOWN;
        mainMenuWindows[MENU_OPTIONS].flags &= ~WINF_SHOWN;
        win->panel.rect.x = 96;
        win->panel.rect.y = 96;
        win->panel.rect.w = 128;
        win->cursor[0] = 0;
        win->panel.rect.h = 64;
        break;

    case OPTION_MAP:
    case OPTION_TELEPORT:
        optionPageRows = 10;
        optionPageCols = 1;
        count = 0;
        if ( win->mode == OPTION_TELEPORT ) {
            win->panel.rect.x = 148;
            win->panel.rect.y = 24;
            win->panel.rect.w = 128;
            win->cursor[0] = 0;
            win->panel.rect.h = 176;
            for ( i = 0; i < TELEPORT_PLACES; i++ ) {
                if ( ( Game_TestFlag( FLAG_TELEPORT + i ) || ( sysFlags & SYSF_DEBUG ) )
                     && teleportPlaces[i].world == ( worldMode & WORLD_MAP_MASK ) - 1 ) {
                    menuListIds[PAGE_LIST_FIRST + count] = teleportPlaces[i].map;
                    menuListCounts[PAGE_LIST_FIRST + count] = i + 1;
                    count++;
                }
            }
        } else {
            win->cursor[0] = gameState.map;
            win->panel.rect.x = 114;
            win->panel.rect.y = 32;
            win->panel.rect.w = 176;
            win->panel.rect.h = 176;
            for ( i = 0; i < 128; i++ ) {
                menuListIds[PAGE_LIST_FIRST + count] = i;
                menuListCounts[PAGE_LIST_FIRST + count] = i + 1;
                for ( j = 0; hiddenMaps[j] != 0xFF; j++ ) {
                    if ( hiddenMaps[j] == i ) {
                        menuListCounts[PAGE_LIST_FIRST + count] = 0;
                        break;
                    }
                }
                if ( menuListCounts[PAGE_LIST_FIRST + count] ) {
                    if ( gameState.map == i ) {
                        win->cursor[0] = count;
                    }
                    count++;
                }
            }
        }

        if ( win->cursor[0] >= optionPageRows ) {
            win->top = win->cursor[0] - optionPageRows / 2;
        }
        optionPageCount = count;
        for ( i = 0; i < optionPageRows; i++ ) {
            if ( i >= optionPageCount ) {
                Menu_DrawText( D_800D2718, 320, ( i + win->top ) % optionPageRows * 16 + 288, 17, 0,
                               textColour | 0x300 );
            } else {
                Menu_DrawText( placeNames[menuListIds[PAGE_LIST_FIRST + i + win->top]], 320,
                               ( i + win->top ) % optionPageRows * 16 + 288, 17, 0,
                               textColour | 0x300 );
            }
        }
        break;
    }
    Menu_OpenWindow( win, noPanels, 0 );
}

/*
================
Menu_OptionPageClose

Closes the option page
================
*/
void Menu_OptionPageClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/menu_optionpage", Menu_OptionPageUpdate);
#ifdef NON_MATCHING
// not exact (7 words): the opening test. Retail (and EU's cdk build) loads unk_24 before unk_20
// and does the sll of sel's sign extension before the branch, the sra in the fall-through; GCC
// extends both after the branch, and an s32 sel or a copy in the first block becomes one lh. The
// split needs a shift in the first block that we have no source for. Same calls, CFG and
// registers; 30 min of permuter (4 families) found only do { } while ( 0 ) states
// Lane near-55 (make why): sll in the first block and sra in the second means combine saw them
// in different blocks; !( a && b ) and sel <= 1 give the same 7 words. EU: no signal (src changed)
// Lane 93: EU's opening is word for word retail's (lhu 0x24, sll before the bne, sra in its slot),
// so this is a source spelling, not 2.7.2. Retail keeps sel << 16 in $a0 across the branch (a
// global pseudo holding the shifted value); ours keeps the raw halfword. Tried, all as ours: an
// s32 sel or (s16) casts (one lh), an inline s16 helper (lh), the test as a switch on unk_20,
// a goto, nested ifs, a page local; | (scc code), the sel test first (lh first); sel in a local
// struct (stack). do { } while ( 0 ) gives retail's load order but keeps the sll after the branch
// Lane 142: byte-exact with the extension written out by hand, one half on each side of the test:
// v = ( u16 )sel << 16; ... || v >> 16 < 2. So retail had an int with the entry in its upper half;
// where that comes from is unknown (no other use of it is left), so it is a lead, not a match (R17)
// Lane 146: no pass of 2.7.2 moves half an extension over a branch (cse shares the sll only together
// with the sra, which then becomes one lh; combine and sched stay inside a block; reorg only fills
// the slot), so the source computed the shifted value in the first block. Tried, none exact: an int
// copy of sel in the first block (i, n, color, step: one lh; bit, old: worse), the member itself in
// the test, a second s16 local, n = cursor then sel = n, a register-held bit-field pair or union with
// the entry in its upper half (6 lines off: an or with the other half), win->cursor[0] << 16 without
// sel (2 lines), ( sel << 16 ) < ( 2 << 16 ). No structural lead left
/*
================
Menu_OptionPageUpdate

The input of the option page: a pick sets the setting under the cursor (or goes to the map or place:
Fld_SetMap, WINR_ACTION | WINR_EXIT), cancel closes the page. On OPTION_SAVER the held keys change
the minutes and seconds, on OPTION_SCREEN they move the screen or the two sub screens
================
*/
s32 Menu_OptionPageUpdate( menuWindow_t *win )
{
    s32 pad;
    s32 ret;
    s32 i;      // RULE-EXCEPTION: R30, the row in the list redraw, the new option bits on
                // OPTION_SOUND and the argument of Fld_SetMap on the lists; retail keeps all three
                // in $s0
    s16 sel;
    s32 n;
    s32 bit;
    s32 old;
    s32 color;
    s32 step;
    fldWindow_t *pos;

    ret = 0;
    pad = Sys_GetPadActions();
    sel = win->cursor[0];
    if ( win->mode != OPTION_SAVER || sel < 2 ) {
        switch ( Menu_MoveCursor( win, optionPageCount, optionPageRows, optionPageCols, 0 ) ) {
        case CURSOR_PICK:
            menuSound = 1;
            switch ( win->mode ) {
            case OPTION_CONTROLLER:
                break;
            case OPTION_MVS:
                gameSettings.battleView = win->cursor[0];
                break;
            case OPTION_SOUND:
                sel = win->cursor[0];
                if ( sel < 2 ) {
                    gameSettings.soundMode = sel;
                    Snd_SetMono( gameSettings.soundMode );
                } else {
                    old = sndFlags;
                    bit = sel / 2 - 1;
                    i = old & ~( 1 << bit );
                    i |= ( sel & 1 ) << bit;
                    if ( sel >= 4 && ( ( old ^ i ) & 2 ) ) {
                        sndFlags = old | 2;
                        if ( i & 2 ) {
                            Snd_PlayMusic( fldMusic );
                        } else {
                            Snd_PlayMusic( fldMusic | 0xA0000 );
                        }
                    }
                    sndFlags = i;
                }
                break;
            case OPTION_SAVER:
                if ( win->cursor[0] < 2 ) {
                    gameSettings.screenSaver = win->cursor[0];
                    if ( gameSettings.screenSaver != 0 ) {
                        win->cursor[0]++;
                    }
                }
                break;
            case OPTION_CURSOR:
                if ( win->cursor[0] < 2 ) {
                    gameSettings.cursorMemory = win->cursor[0];
                } else {
                    gameSettings.cmdCursorFixed = win->cursor[0] & 1;
                }
                break;
            case OPTION_MAP:
            case OPTION_TELEPORT:
                if ( optionPageCount > 0 ) {
                    n = menuListCounts[PAGE_LIST_FIRST + win->cursor[0]];
                    if ( n != 0 ) {
                        i = -n;
                        if ( win->mode == OPTION_MAP ) {
                            i = n - 1;
                        }
                        Fld_SetMap( i );
                        ret = WINR_ACTION | WINR_EXIT;
                    }
                }
                break;
            }
            break;
        case CURSOR_CANCEL:
            screenEntry = 0;
            mainMenuWindows[MAINWIN_PARTY].flags |= WINF_SHOWN;
            mainMenuWindows[MENU_OPTIONS].flags |= WINF_SHOWN;
            ret = WINR_CLOSE;
            break;
        case CURSOR_SCROLL:
            if ( win->mode == OPTION_MAP || win->mode == OPTION_TELEPORT ) {
                if ( menuListCounts[PAGE_LIST_FIRST + win->cursor[0]] != 0 ) {
                    color = textColour;
                } else {
                    color = dimTextColour;
                }
                Menu_DrawText( placeNames[menuListIds[PAGE_LIST_FIRST + win->cursor[0]]], 320,
                               win->cursor[0] % optionPageRows * 16 + 288, 17, 0, color | 0x300 );
            }
            break;
        case CURSOR_PAGE:
        case CURSOR_PAGE_KEY:
            for ( i = 0; i < optionPageRows; i++ ) {
                if ( i >= optionPageCount ) {
                    Menu_DrawText( D_800D2718, 320, ( i + win->top ) % optionPageRows * 16 + 288,
                                   17, 0, textColour | 0x300 );
                } else {
                    Menu_DrawText( placeNames[menuListIds[PAGE_LIST_FIRST + i + win->top]], 320,
                                   ( i + win->top ) % optionPageRows * 16 + 288, 17, 0,
                                   textColour | 0x300 );
                }
            }
            break;
        }
    }

    switch ( win->mode ) {
    case OPTION_CONTROLLER:
    case OPTION_MVS:
    case OPTION_SOUND:
    case OPTION_CURSOR:
    case OPTION_MAP:
        break;
    case OPTION_SAVER:
        if ( win->cursor[0] >= 2 ) {
            step = win->cursor[0] == 2 ? 3600 : 60;
            if ( ( pad & 0x10000 ) && win->cursor[0] == 3 ) {
                win->cursor[0]--;
            }
            if ( ( pad & 0x20000 ) && win->cursor[0] == 2 ) {
                win->cursor[0]++;
            }
            if ( ( pad & 0x4000 ) && saverDelay + step <= 324000 ) {
                saverDelay += step;
            }
            if ( ( pad & 0x8000 ) && saverDelay - step >= 3599 ) {
                saverDelay -= step;
            }
            if ( pad & 0x80000 ) {
                win->cursor[0] = 1;
            }
            gameSettings.saverMinutes = saverDelay / 3600;
            gameSettings.saverSeconds = saverDelay % 3600 / 60;
        }
        break;
    case OPTION_SCREEN:
        func_80022980( 1 );
        // BUG: pos stays unset for entry 0 (the screen offset), yet the clamps below go through it
#ifdef PORT
        // PORT: retail's register still holds the window there (reports/open.md)
        pos = (fldWindow_t *)win;
#endif
        if ( win->cursor[0] != 0 ) {
            pos = &fldWindows[win->cursor[0] - 1];
        }
        if ( pad & 0x10000 ) {
            if ( win->cursor[0] != 0 ) {
                pos->x--;
            } else {
                gameSettings.screenX++;
            }
        }
        if ( pad & 0x20000 ) {
            if ( win->cursor[0] != 0 ) {
                pos->x++;
            } else {
                gameSettings.screenX--;
            }
        }
        if ( pad & 0x4000 ) {
            if ( win->cursor[0] != 0 ) {
                pos->y--;
            } else {
                gameSettings.screenY++;
            }
        }
        if ( pad & 0x8000 ) {
            if ( win->cursor[0] != 0 ) {
                pos->y++;
            } else {
                gameSettings.screenY--;
            }
        }
        if ( pad & 0x4000000 ) {
            gameSettings.screenY = 0;
            gameSettings.screenX = 0;
        }
        if ( gameSettings.screenX > 32 ) {
            gameSettings.screenX = 32;
        }
        if ( gameSettings.screenX < -32 ) {
            gameSettings.screenX = -32;
        }
        if ( gameSettings.screenY > 32 ) {
            gameSettings.screenY = 32;
        }
        if ( gameSettings.screenY < -32 ) {
            gameSettings.screenY = -32;
        }
        if ( pos->x > 223 ) {
            pos->x = 223;
        }
        if ( pos->x < 0 ) {
            pos->x = 0;
        }
        if ( pos->y > 167 ) {
            pos->y = 167;
        }
        if ( pos->y < 8 ) {
            pos->y = 8;
        }
        if ( pad & 0x1000000 ) {
            win->cursor[0] = ( win->cursor[0] + 1 ) % 3;
            screenEntry = win->cursor[0];
        }
        if ( pad & 0x403C000 ) {
            Fld_RedrawLayers( 3 );
            if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
                Fld_RedrawWindows( &fldLayers[1] );
            }
        }
        Fld_PlaceWindows();
        Fld_SetCullBounds();
        break;
    }
    return ret;
}
#endif

/*
================
Menu_OptionPageDraw

Draws the option page: the choices with their marks and labels, the current values (the saver's
time, the offsets on OPTION_SCREEN), the list of maps or places, and the cursor
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail leaves the jump
// table's delay slot empty because $v0 is live at the exit; decision A, as Menu_ItemWinDraw)
s32 Menu_OptionPageDraw( menuWindow_t *win, u_long *ot )
{
    s32 x;
    s32 y;
    s32 i;      // RULE-EXCEPTION: R30, also the colour of the time on OPTION_SAVER (retail: both in
                // $s2)
    s32 j;      // RULE-EXCEPTION: R30, also the cursor width on the lists (retail: both in $s3)
    s16 sel;
    s32 color;
    s32 mx;
    // R36: declared, unused; EU (cdk) keeps the same 0x8 (make eucheck: source)
    RECT rect;

    x = 10;
    y = 11;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        textSpacing.advance = -7;
        switch ( win->mode ) {
        case OPTION_CONTROLLER:
            Menu_Printf( x, y, textColour, 0, stereoText + 1 );
            Menu_SetTPage( 960, 256 );
            break;

        case OPTION_MVS:
            Menu_DrawSprt( x, y | ( gameSettings.battleView << 4 ), 12, 12, 0, 180, 32, 499 );
            for ( i = 0; i < 4; i++ ) {
                Menu_DrawSprt( x, y + i * 16, 12, 12, 12, 180, 48, 499 );
                Menu_SetTPage( 832, 256 );
                Menu_Printf( x + 12, y + i * 16, textColour, 0, mvsLabels[i] + 1 );
                Menu_SetTPage( 960, 256 );
            }
            Menu_DrawCursor( x, y | ( win->cursor[0] << 4 ), 108, 13, 2 );
            break;

        case OPTION_SOUND:
            Menu_DrawSprt( x + gameSettings.soundMode * 66, y, 12, 12, 0, 180, 32, 499 );
            for ( i = 0; i < 2; i++ ) {
                Menu_DrawSprt( x + i * 66, y, 12, 12, 12, 180, 48, 499 );
                Menu_SetTPage( 832, 256 );
                Menu_Printf( x + i * 66 + 12, y, textColour, 0, soundLabels[i] + 1 );
                Menu_SetTPage( 960, 256 );
            }
            if ( sysFlags & SYSF_DEBUG ) {
                for ( i = 0; i < 2; i++ ) {
                    mx = x + 36;
                    if ( ( sndFlags >> i ) & 1 ) {
                        mx = x + 76;
                    }
                    Menu_DrawSprt( mx, y | ( ( i + 1 ) << 4 ), 12, 12, 0, 180, 32, 499 );
                    for ( j = 0; j < 2; j++ ) {
                        Menu_DrawSprt( x + 36 + j * 40, y + ( ( i + 1 ) << 4 ), 12, 12, 12, 180, 48,
                                       499 );
                        Menu_SetTPage( 832, 256 );
                    }
                    Menu_Printf( x, y | ( ( i + 1 ) << 4 ), textColour, 0,
                                 soundSwitchLabels[i] + 1 );
                    Menu_SetTPage( 960, 256 );
                }
            }
            sel = win->cursor[0];
            if ( sel < 2 ) {
                Menu_DrawCursor( x + sel * 66, y, 58, 13, 2 );
            } else {
                Menu_DrawCursor( x + 36 + ( sel & 1 ) * 40, y | ( sel / 2 << 4 ), 36, 13, 2 );
            }
            break;

        case OPTION_SAVER:
            Menu_DrawSprt( x + gameSettings.screenSaver * 52, y, 12, 12, 0, 180, 32, 499 );
            for ( i = 0; i < 2; i++ ) {
                Menu_DrawSprt( x + i * 52, y, 12, 12, 12, 180, 48, 499 );
                Menu_SetTPage( 832, 256 );
                Menu_Printf( x + i * 52 + 12, y, textColour, 0, saverLabels[i] + 1 );
                Menu_SetTPage( 960, 256 );
            }
            i = 6;
            if ( gameSettings.screenSaver != 0 ) {
                i = textColour;
            }
            textSpacing.advance = -7;
            Menu_Printf( x | 16, y + 16, i, 0, saverTimeLabel + 1 );
            textSpacing.advance = 8;
            Menu_Printf( x | 48, y + 16, i, 0, "%2d:%02d", gameSettings.saverMinutes,
                         gameSettings.saverSeconds );
            Menu_SetTPage( 960, 256 );
            if ( win->cursor[0] < 2 ) {
                Menu_DrawCursor( x + win->cursor[0] * 52, y, 36, 13, 2 );
            } else {
                Menu_DrawCursor( x + 48 + ( win->cursor[0] - 2 ) * 24, y + 16, 16, 13, 2 );
            }
            break;

        case OPTION_CURSOR:
            Menu_Printf( x, y + 18, textColour, 0, cmdCursorLabel + 1 );
            Menu_SetTPage( 960, 256 );
            Menu_DrawSprt( x + gameSettings.cursorMemory * 68, y, 12, 12, 0, 180, 32, 499 );
            Menu_DrawSprt( x + gameSettings.cmdCursorFixed * 68, y | 32, 12, 12, 0, 180, 32, 499 );
            for ( j = 0; j < 2; j++ ) {
                for ( i = 0; i < 2; i++ ) {
                    Menu_DrawSprt( x + i * 68, y + j * 32, 12, 12, 12, 180, 48, 499 );
                    Menu_SetTPage( 832, 256 );
                    Menu_Printf( x + i * 68 + 12, y + j * 32, textColour, 0,
                                 ( j != 0 ? cmdCursorLabels[i] : cursorLabels[i] ) + 1 );
                    Menu_SetTPage( 960, 256 );
                }
            }
            {
                s16 cur = win->cursor[0];

                Menu_DrawCursor( x + ( cur & 1 ) * 68, y + ( cur >> 1 ) * 32, cur == 2 ? 60 : 56,
                                 13, 2 );
            }
            break;

        case OPTION_SCREEN:
            Menu_Printf( x, y, textColour, 0, screenEntryLabels[win->cursor[0]] + 1 );
            Menu_Printf( x, y + 20, textColour, 0, screenUpDownLabel + 1 );
            Menu_Printf( x, y + 32, textColour, 0, screenLeftRightLabel + 1 );
            textSpacing.advance = 8;
            if ( win->cursor[0] == 0 ) {
                Menu_Printf( x + 77, y + 20, textColour, 0, "%4d", gameSettings.screenY );
                Menu_Printf( x + 77, y + 32, textColour, 0, "%4d", gameSettings.screenX );
            } else {
                Menu_Printf( x + 77, y + 20, textColour, 0, "%4d",
                             fldWindows[win->cursor[0] - 1].y - 8 );
                Menu_Printf( x + 77, y + 32, textColour, 0, "%4d",
                             fldWindows[win->cursor[0] - 1].x );
            }
            Menu_SetTPage( 960, 256 );
            break;

        case OPTION_MAP:
        case OPTION_TELEPORT:
            if ( optionPageCount > optionPageRows ) {
                Menu_DrawScrollMark( ( win->cursor[0] << 4 ) * ( optionPageRows - 1 )
                                     / ( optionPageCount - 1 ) + y - 1 );
            }
            x = 8;
            textSpacing.advance = 8;
            for ( i = 0; i < optionPageRows; i++ ) {
                if ( i >= optionPageCount ) {
                    break;
                }
                if ( menuListCounts[PAGE_LIST_FIRST + i + win->top] != 0 ) {
                    color = textColour;
                } else {
                    color = dimTextColour;
                }
                if ( win->mode == OPTION_TELEPORT ) {
                    Menu_DrawSprt( x + 2, y + i * 16, 132, 12, 0,
                                   ( i + win->top ) % optionPageRows * 16 + 32, 960, 271 );
                } else {
                    Menu_Printf(
                        x, y + i * 16, color, 0, "%s%02d",
                        Menu_GetMapLetter( menuListCounts[PAGE_LIST_FIRST + i + win->top] - 1 ),
                        Menu_GetMapNumber( menuListCounts[PAGE_LIST_FIRST + i + win->top] - 1 ) );
                    Menu_SetTPage( 960, 256 );
                    Menu_DrawSprt( x + 28, y + i * 16, 132, 12, 0,
                                   ( i + win->top ) % optionPageRows * 16 + 32, 960, 271 );
                }
                Menu_SetTPage( 320, 256 );
            }
            j = 160;
            if ( win->mode == OPTION_TELEPORT ) {
                j = 112;
            }
            Menu_DrawCursor( x, y + ( win->cursor[0] - win->top ) * 16 - 1, j, 13, 2 );
            break;
        }
    }
}

/*
================
Menu_OptionPageWindow

Window message dispatcher (mainMenuWindows[MAINWIN_OPTION_PAGE]): runs handler msg of
optionPageWinHandlers. Every menu module ends in one of these; the others pass a rect list at the
start of their own .data, which here is the address of mapLetters
================
*/
void Menu_OptionPageWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    // interim: the empty rect list (count 0) has no symbol of its own; retail passes the start of
    // this unit's .data, which is mapLetters (possibly a zero-length RECT array defined there)
    optionPageWinHandlers[msg]( win, arg2, arg3, noPanels, (RECT *)mapLetters, 0, 2 );
}
