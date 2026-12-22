// menu_tools.c -- the Tools windows of the party menu (mainMenuWindows[9..11], one per character,
// opened by menu_party's Menu_RunPartyMenu) (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x514EC of WILDARMS.EXE, formerly 515FC.c; the file name is invented (R7).

#define PARTY_MENU_RING_AS_FIELDS /* decision N: see menu_main.h */
#include "common.h"
#include "main/main.h"

// BUG: this unit was compiled against a loose byte at partyMenuRing + 6 (the low byte of the
// record's sound field sound), not the record (decision N in AGENTS.md): retail reads and writes it
// with lbu/sb, which no access to the s16 member gives
extern u8               partyMenuRequest;   // RULE-EXCEPTION: R2, decision N (see above)

/*
================
Menu_ToolsWinOpen

WINMSG_OPEN: the window of character page, with the cursor on the selected tool. Draws the place
the character is at (gameState.charMaps, placeNames), or "Cannot select.", into VRAM, for the
window of a character who is not in the party
================
*/
void Menu_ToolsWinOpen( menuWindow_t *win, s32 arg1, s32 arg2, menuPanel_t *panels, RECT *rects,
                        s32 numRects, s32 arg6, s32 page )
{
    char *str;

    win->mode = page;
    win->cursor[0] = gameState.chars[win->mode].tool;
    win->cursor[1] = -1;
    Menu_OpenWindow( win, noPanels, 0 );

    Game_TestFlag( win->mode + 500 );
    if ( Game_TestFlag( win->mode + 500 ) ) {
        str = noneTexts[1];
    } else {
        str = placeNames[gameState.charMaps[win->mode]];
    }
    Menu_DrawText( str, 320, win->mode * 16 + 288, 15, 0, 0x303 );
}

/*
================
Menu_ToolsWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Menu_ToolsWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, noPanels, 0 );
}

/*
================
Menu_ToolsWinUpdate

WINMSG_UPDATE: for a member of the party with tools, moves the cursor over the character's four
tools and selects the one under it (Game_SetTool). While the help button is held, shows the
tool's help line (toolHelp)
================
*/
s32 Menu_ToolsWinUpdate( menuWindow_t *win )
{
    gameChar_t      *ch;
    s32             n;
    s32             i;
    s32             tool;
    s32             show;

    tool = -1;
    show = 0;
    n = 0;
    ch = &gameState.chars[win->mode];
    for ( i = 0; i < 4; i++ ) {
        if ( ch->tools[i] != 0xFF ) {
            n++;
        }
    }
    if ( n != 0 && Game_FindInParty( win->mode ) ) {
        switch ( Menu_MoveCursor( win, n, 1, n, 0 ) ) {
        case CURSOR_HELP:
            Game_SetTool( win->mode, win->cursor[0] );
            tool = ch->tools[win->cursor[0]];
            if ( win->cursor[0] != win->cursor[1] || Menu_IsHelpClosed() ) {
                win->cursor[1] = win->cursor[0];
                show = 1;
            }
            break;
        case CURSOR_LEFT:
        case CURSOR_RIGHT:
        case CURSOR_PAGE_KEY:
            Game_SetTool( win->mode, win->cursor[0] );
            break;
        }
    }
    if ( tool >= 0 && !( win->flags & WINF_HOVER ) ) {
        Menu_OpenHelp( toolHelp[tool], show, 24, 190, 0x110, 0x20, PANELF_INSTANT );
        return 0;
    }
    Menu_CloseHelp();
    return 0;
}

/*
================
Menu_ToolsWinDraw

WINMSG_DRAW: for a member of the party, the selected tool's name (toolNames) and the character's
four tools with the cursor, else the place name Menu_ToolsWinOpen drew; then the face, dimmed to a
quarter when the character cannot be picked
================
*/
void Menu_ToolsWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t *panel;
    gameChar_t *chr;
    s32 count;
    s32 shade;
    s32 face;
    s32 i;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    panel = &win->panel;
    if ( panel->state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, panel );
        count = 0;
        chr = &gameState.chars[win->mode];
        for ( i = 0; i < 4; i++ ) {
            if ( chr->tools[i] != 0xFF ) {
                count++;
            }
        }
        shade = panel->bright;
        if ( Game_FindInParty( win->mode ) ) {
            Menu_DrawSprt( 36, 12, 32, 8, 112, 0, 0x3C0, 0x107 );
            Menu_SetTPage( 0x380, 0x100 );
            if ( count ) {
                textSpacing.advance = -8;
                Menu_Printf( 68, 9, textColour, 0, toolNames[chr->tools[win->cursor[0]]] );
                Menu_SetTPage( 0x3C0, 0x100 );
            }
            for ( i = 0; i < 4; i++ ) {
                if ( chr->tools[i] != 0xFF ) {
                    Menu_DrawSprt( i * 24 + 40, 23, 16, 16, chr->tools[i] * 16, 104, 0x3F0,
                                   chr->tools[i] + 0x100 );
                }
            }
            Menu_SetTPage( 0x380, 0x100 );
            if ( count ) {
                if ( win->flags & WINF_FOCUS ) {
                    Menu_DrawCursor( win->cursor[0] * 24 + 36, 21, 23, 19, 2 );
                } else {
                    Menu_DrawCursor( win->cursor[0] * 24 + 37, 22, 22, 18, 1 );
                }
            }
        } else {
            Menu_DrawSprt( 12, 28, 120, 12, 0, win->mode * 16 + 32, 0x3C0, 0x10F );
            Menu_SetTPage( 0x140, 0x100 );
            if ( win->flags & WINF_FOCUS ) {
                Menu_DrawCursor( 8, 27, 128, 14, 2 );
            } else {
                Menu_DrawCursor( 8, 28, 128, 12, 1 );
            }
        }
        face = Game_GetCharLook( win->mode );
        if ( partyMenuRequest || Game_TestFlag( 0x1F7 ) ) {
            panel->bright = Game_TestFlag( win->mode + 500 ) ? shade / 4 : shade;
        } else {
            panel->bright = Game_FindInParty( win->mode ) ? shade : shade / 4;
        }
        Menu_DrawSprt( 12, 8, 24, 32, face % 2 * 72, face / 2 * 32 + 192, face * 16, 0x1EC );
        Menu_SetTPage( 0x3C0, 0x1C0 );
        panel->bright = shade;
    }
}

RECT toolsWinRects[] = {};
menuWindowHandler_t toolsWinHandlers[6] = {
    Menu_WinSetup,
    Menu_ToolsWinOpen,
    Menu_ToolsWinClose,
    Menu_ToolsWinUpdate,
    Menu_ToolsWinDraw,
    Menu_WinDrawPanels
};

/*
================
Menu_ToolsWindow

Message dispatcher of the Tools windows, mainMenuWindows[MAINWIN_TOOLS] and the two after it; runs
handler msg of toolsWinHandlers (no panels, no rects). page (WINMSG_OPEN) is the character
================
*/
void Menu_ToolsWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3, s32 page )
{
    toolsWinHandlers[msg]( win, arg2, arg3, noPanels, toolsWinRects, 0, 2, page );
}
