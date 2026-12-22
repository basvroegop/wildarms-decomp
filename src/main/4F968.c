// 4F968.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// pages 9 and 10 build their row list from this slot of menuListIds/menuListCounts on
#define PAGE_LIST_FIRST 64

u8 D_800D26F4 = 0;

// Rank letters, by rank (func_80060588)
char *D_800C8AE8[5] = { "O", "T", "D", "E", "?" };

s32 D_800D270C = 2;     // menu row count
s32 D_800D2710 = 2;     // visible rows
s32 D_800D2714 = 2;

// interim: "" is a string literal of Menu_OptionPageOpen and of Menu_OptionPageUpdate, which is still asm; it
// becomes the literal again once Menu_OptionPageUpdate is C
char D_800D2718[] = "";

// Window message handlers, run by Menu_OptionPageWindow
menuWindowHandler_t D_800C8AFC[6] = {
    Menu_WinSetup, Menu_OptionPageOpen, Menu_OptionPageClose, Menu_OptionPageUpdate, Menu_OptionPageDraw, Menu_WinDrawPanels,
};


/*
================
func_80060588

Rank letter for n: 0-1, 2-34, 35-74, 75-115, 116 and up.
================
*/
char *func_80060588( s32 n )
{
    s32 rank;

    if ( n < 2 ) {
        rank = 0;
    } else if ( n < 35 ) {
        rank = 1;
    } else if ( n < 75 ) {
        rank = 2;
    } else if ( n < 116 ) {
        rank = 3;
    } else {
        rank = 4;
    }
    return D_800C8AE8[rank];
}

/*
================
func_800605D8

1-based position of n inside its rank (see func_80060588).
================
*/
s32 func_800605D8( s32 n )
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

/*
================
Menu_OptionPageOpen

Opens a menu page: lays out the window for the page in unk_1C and fills the row lists.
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
        D_800D270C = 1;
        D_800D2710 = 1;
        D_800D2714 = 1;
        break;

    case OPTION_MVS:
        win->cursor[0] = gameSettings.battleView;
        win->panel.rect.x = 120;
        win->panel.rect.y = 80;
        win->panel.rect.w = 128;
        win->panel.rect.h = 80;
        D_800D270C = 4;
        D_800D2710 = 4;
        D_800D2714 = 1;
        break;

    case OPTION_SOUND:
        i = 1;
        win->cursor[0] = gameSettings.soundMode;
        if ( sysFlags & 0x22 ) {
            i = 3;
        }
        win->panel.rect.x = 120;
        win->panel.rect.y = 96;
        win->panel.rect.w = 144;
        win->panel.rect.h = ( i + 1 ) * 16;
        D_800D270C = i * 2;
        D_800D2710 = i;
        D_800D2714 = 2;
        break;

    case OPTION_SAVER:
        win->cursor[0] = gameSettings.screenSaver;
        win->panel.rect.x = 120;
        win->panel.rect.y = 112;
        win->panel.rect.w = 112;
        win->panel.rect.h = 48;
        D_800D270C = 2;
        D_800D2710 = 1;
        D_800D2714 = 2;
        break;

    case OPTION_CURSOR:
        win->cursor[0] = gameSettings.cursorMemory;
        win->panel.rect.x = 120;
        win->panel.rect.y = 128;
        win->panel.rect.w = 144;
        win->panel.rect.h = 64;
        D_800D270C = 4;
        D_800D2710 = 2;
        D_800D2714 = 2;
        break;

    case OPTION_SCREEN:
        D_800D2710 = 1;
        D_800D2714 = 1;
        D_800D270C = 0;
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
        D_800D2710 = 10;
        D_800D2714 = 1;
        count = 0;
        if ( win->mode == 10 ) {
            win->panel.rect.x = 148;
            win->panel.rect.y = 24;
            win->panel.rect.w = 128;
            win->cursor[0] = 0;
            win->panel.rect.h = 176;
            for ( i = 0; i < 15; i++ ) {
                if ( ( Game_TestFlag( i + 460 ) || ( sysFlags & 0x22 ) )
                     && D_800186CC[i].unk_1 == ( worldMode & WORLD_MAP_MASK ) - 1 ) {
                    menuListIds[PAGE_LIST_FIRST + count] = D_800186CC[i].unk_0;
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
                for ( j = 0; D_8001879E[j] != 0xFF; j++ ) {
                    if ( D_8001879E[j] == i ) {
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

        if ( win->cursor[0] >= D_800D2710 ) {
            win->top = win->cursor[0] - D_800D2710 / 2;
        }
        D_800D270C = count;
        for ( i = 0; i < D_800D2710; i++ ) {
            if ( i >= D_800D270C ) {
                Menu_DrawText( D_800D2718, 320, ( i + win->top ) % D_800D2710 * 16 + 288, 17, 0,
                               textColour | 0x300 );
            } else {
                Menu_DrawText( placeNames[menuListIds[PAGE_LIST_FIRST + i + win->top]], 320,
                               ( i + win->top ) % D_800D2710 * 16 + 288, 17, 0,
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
================
*/
void Menu_OptionPageClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/4F968", Menu_OptionPageUpdate);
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
/*
================
Menu_OptionPageUpdate

Menu page input: confirms the choice under the cursor for the page in unk_20 (sound mode, option
bits, the page 9/10 lists), cancels, and handles the held keys of page 3 (a time, in minutes and
hours) and page 5 (screen offset and two positions). Returns 0x20000 on cancel and 0x280000 after
a list pick, else 0.
================
*/
s32 Menu_OptionPageUpdate( menuWindow_t *win )
{
    s32 pad;
    s32 ret;
    s32 i;      // RULE-EXCEPTION: R30, the row in the list redraw, the new option bits on page 2 and
                // the argument of Fld_SetMap on pages 9/10; retail keeps all three in $s0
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
    if ( win->mode != 3 || sel < 2 ) {
        switch ( Menu_MoveCursor( win, D_800D270C, D_800D2710, D_800D2714, 0 ) ) {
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
                            Snd_PlayMusic( D_800D2D18 );
                        } else {
                            Snd_PlayMusic( D_800D2D18 | 0xA0000 );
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
                if ( D_800D270C > 0 ) {
                    n = menuListCounts[PAGE_LIST_FIRST + win->cursor[0]];
                    if ( n != 0 ) {
                        i = -n;
                        if ( win->mode == 9 ) {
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
            D_800D26F4 = 0;
            mainMenuWindows[MAINWIN_PARTY].flags |= WINF_SHOWN;
            mainMenuWindows[MENU_OPTIONS].flags |= WINF_SHOWN;
            ret = WINR_CLOSE;
            break;
        case CURSOR_SCROLL:
            if ( win->mode == 9 || win->mode == 10 ) {
                if ( menuListCounts[PAGE_LIST_FIRST + win->cursor[0]] != 0 ) {
                    color = textColour;
                } else {
                    color = D_800D255C;
                }
                Menu_DrawText( placeNames[menuListIds[PAGE_LIST_FIRST + win->cursor[0]]], 320,
                               win->cursor[0] % D_800D2710 * 16 + 288, 17, 0, color | 0x300 );
            }
            break;
        case CURSOR_PAGE:
        case CURSOR_PAGE_KEY:
            for ( i = 0; i < D_800D2710; i++ ) {
                if ( i >= D_800D270C ) {
                    Menu_DrawText( D_800D2718, 320, ( i + win->top ) % D_800D2710 * 16 + 288, 17,
                                   0, textColour | 0x300 );
                } else {
                    Menu_DrawText( placeNames[menuListIds[PAGE_LIST_FIRST + i + win->top]], 320,
                                   ( i + win->top ) % D_800D2710 * 16 + 288, 17, 0,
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
            D_800D26F4 = win->cursor[0];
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

Draws the menu page in unk_20: the choices with their icons and labels, the current values (the
time on page 3, the offsets and positions on page 5, the 9/10 lists) and the cursor.
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail leaves the jump
// table's delay slot empty because $v0 is live at the exit; decision A, as Menu_ItemWinDraw)
s32 Menu_OptionPageDraw( menuWindow_t *win, u_long *ot )
{
    s32 x;
    s32 y;
    s32 i;      // RULE-EXCEPTION: R30, also the colour of the time on page 3 (retail: both in $s2)
    s32 j;      // RULE-EXCEPTION: R30, also the cursor width on pages 9/10 (retail: both in $s3)
    s16 sel;
    s32 color;
    s32 mx;
    // R36: declared, unused; EU (cdk) keeps the same 0x8 (make eucheck: source)
    RECT rect;

    x = 10;
    y = 11;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        textSpacing.unk_0 = -7;
        switch ( win->mode ) {
        case OPTION_CONTROLLER:
            Menu_Printf( x, y, textColour, 0, D_80017D90 + 1 );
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
            if ( sysFlags & 0x22 ) {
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
                    Menu_Printf( x, y | ( ( i + 1 ) << 4 ), textColour, 0, soundSwitchLabels[i] + 1 );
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
            textSpacing.unk_0 = -7;
            Menu_Printf( x | 16, y + 16, i, 0, saverTimeLabel + 1 );
            textSpacing.unk_0 = 8;
            Menu_Printf( x | 48, y + 16, i, 0, "%2d:%02d", gameSettings.saverMinutes, gameSettings.saverSeconds );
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
            textSpacing.unk_0 = 8;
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
            if ( D_800D270C > D_800D2710 ) {
                Menu_DrawScrollMark( ( win->cursor[0] << 4 ) * ( D_800D2710 - 1 )
                                     / ( D_800D270C - 1 ) + y - 1 );
            }
            x = 8;
            textSpacing.unk_0 = 8;
            for ( i = 0; i < D_800D2710; i++ ) {
                if ( i >= D_800D270C ) {
                    break;
                }
                if ( menuListCounts[PAGE_LIST_FIRST + i + win->top] != 0 ) {
                    color = textColour;
                } else {
                    color = D_800D255C;
                }
                if ( win->mode == 10 ) {
                    Menu_DrawSprt( x + 2, y + i * 16, 132, 12, 0,
                                   ( i + win->top ) % D_800D2710 * 16 + 32, 960, 271 );
                } else {
                    Menu_Printf(
                        x, y + i * 16, color, 0, "%s%02d",
                        func_80060588( menuListCounts[PAGE_LIST_FIRST + i + win->top] - 1 ),
                        func_800605D8( menuListCounts[PAGE_LIST_FIRST + i + win->top] - 1 ) );
                    Menu_SetTPage( 960, 256 );
                    Menu_DrawSprt( x + 28, y + i * 16, 132, 12, 0,
                                   ( i + win->top ) % D_800D2710 * 16 + 32, 960, 271 );
                }
                Menu_SetTPage( 320, 256 );
            }
            j = 160;
            if ( win->mode == 10 ) {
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

Window message dispatcher: runs handler msg of D_800C8AFC. Every menu module ends in one of
these; the others pass a rect list at the start of their own .data, which here is the address
of D_800C8AE8.
================
*/
void Menu_OptionPageWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    // interim: the empty rect list (count 0) has no symbol of its own; retail passes the start of
    // this unit's .data, which is D_800C8AE8 (possibly a zero-length RECT array defined there)
    D_800C8AFC[msg]( win, arg2, arg3, noPanels, (RECT *)D_800C8AE8, 0, 2 );
}
