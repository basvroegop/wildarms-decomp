// btl_forcewin.c -- the battle menu's Force window (battleMenuWindows[10])
// Starts at file offset 0x8586C of WILDARMS.EXE; split from btl_auto.c (formerly 858BC.c) in lane
// 138. The cut at its end is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#define FUNC_8007EA84_UNPROTOTYPED  // Btl_ForceWinUpdate (R25, decision A)

#include "common.h"
#include "main/main.h"

/* ===== The Force window ===== */

/*
================
Btl_ForceWinOpen

WINMSG_OPEN: mode 400 on the first command, and the member's name (Menu_SetAutoBattleListLen)
================
*/
void Btl_ForceWinOpen( menuWindow_t *win )
{
    win->mode = 400;
    win->top = 0;
    win->cursor[0] = 0;
    Menu_OpenWindow( win, btlForceWinPanels, 0 );
    Menu_SetAutoBattleListLen( menuState->slot );
}

/*
================
Btl_ForceWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Btl_ForceWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, btlForceWinPanels, 0 );
}

/*
================
Btl_ForceWinUpdate

WINMSG_UPDATE: the four Forces of the current member (bits of its gameState.forces record,
usable up to the unit's forceLevel; each costs 25 more of the gauge, forceCost). A pick sets the
unit's force and goes on by Force and member: the skill or item window for a pick (with window
flag 0x200, or 0x100 for Cecilia's Dual Cast), the target window, a Guardian (Btl_PickGuardian)
or a defend (Btl_PickDefend); Jack's Double Attack sets doubleAttackStep. The help line of the Force
under the cursor (forceHelp)
================
*/
s32 Btl_ForceWinUpdate( menuWindow_t *win )
{
    btlUnit_t           *unit;
    gameChar_t          *ch;
    forceRecord_t   *force;
    s32                 id;
    s32                 result;
    s32                 cursor;
    s32                 prev;
    s32                 changed;

    cursor = -1;
    result = 0;
    changed = 0;
    id = partyList.ids[menuState->slot];
    unit = &btlCtx->party->unit[id];
    win->panel.rect.x = 88;
    unit->forceCost = ( win->cursor[0] + 1 ) * 25;
    cursorSounds &= ~CURSND_PICK;
    prev = win->cursor[0];
    ch = &gameState.chars[id];
    force = &gameState.forces[id];
    switch ( Menu_MoveCursor( win, 4, 4, 1, 0 ) ) {
    case CURSOR_HELP:
        cursor = win->cursor[0];
        if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
            changed = 1;
        }
        break;
    case CURSOR_PICK:
        if ( ( force->known >> win->cursor[0] & 1 ) && win->cursor[0] < unit->forceLevel ) {
            unit->force = win->cursor[0] + 1;
            switch ( win->cursor[0] ) {
            case 0:
                Snd_Play( 1 );
                switch ( id ) {
                case CHAR_RUDY:
                    win->panel.rect.x = 640;
                    result = WINR_OPEN | 0x200 | MENU_SKILL;
                    break;
                case CHAR_JACK:
                    result = WINR_CLOSE;
                    break;
                case CHAR_CECILIA:
                    win->panel.rect.x = 640;
                    result = WINR_OPEN | 0x200 | MENU_ITEM;
                    break;
                }
                break;
            case 1:
                if ( ch->equip[EQUIP_RUNE] >= 0 ) {
                    Btl_PickGuardian( win, menuState->slot, ch->equip[EQUIP_RUNE] - ITEM_FIRST_RUNE,
                                   0 );
                    result = WINR_CLOSE | WINR_ACTION;
                    Snd_Play( 1 );
                } else {
                    unit->force = 0;
                    unit->forceCost = 0;
                    Snd_Play( 3 );
                }
                break;
            case 2:
                switch ( id ) {
                case CHAR_RUDY:
                    Btl_PickDefend( win, menuState->slot, 2 );
                    result = WINR_CLOSE | WINR_ACTION;
                    Snd_Play( 1 );
                    break;
                case CHAR_JACK:
                    win->panel.rect.x = 640;
                    // RULE-EXCEPTION: R25, called without btl_unit's prototype and without its
                    // third argument (retail sets no $a2 for this call; decision A)
                    Btl_PickAttack( win, menuState->slot );
                    result = WINR_OPEN | 0x200 | BTLWIN_MONSTERS;
                    Snd_Play( 1 );
                    break;
                case CHAR_CECILIA:
                    if ( ch->equip[EQUIP_RUNE] >= 0 ) {
                        Btl_PickGuardian( win, menuState->slot,
                                          ch->equip[EQUIP_RUNE] - ITEM_FIRST_RUNE, 3 );
                        result = WINR_CLOSE | WINR_ACTION;
                        Snd_Play( 1 );
                    } else {
                        unit->force = 0;
                        unit->forceCost = 0;
                        Snd_Play( 3 );
                    }
                    break;
                }
                break;
            case 3:
                Snd_Play( 1 );
                switch ( id ) {
                case CHAR_RUDY:
                    win->panel.rect.x = 640;
                    result = WINR_OPEN | 0x200 | MENU_SKILL;
                    break;
                case CHAR_JACK:
                    doubleAttackStep = 1;
                    result = WINR_CLOSE;
                    break;
                case CHAR_CECILIA:
                    win->panel.rect.x = 640;
                    result = WINR_OPEN | 0x100 | MENU_SKILL;
                    break;
                }
                break;
            }
        } else {
            Snd_Play( 3 );
        }
        break;
    case CURSOR_CANCEL:
        result = WINR_CLOSE;
        unit->force = 0;
        unit->forceCost = 0;
        break;
    case CURSOR_NONE:
    case CURSOR_SCROLL:
    case CURSOR_PAGE:
    case CURSOR_NEXT:
    case CURSOR_PREV:
        break;
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) && ( force->known >> win->cursor[0] & 1 ) ) {
        Menu_OpenHelp( forceHelp[id * 4 + win->cursor[0]], changed, 24, 190, 272, 32,
                       PANELF_INSTANT );
    } else {
        Menu_CloseHelp();
    }
    cursorSounds |= CURSND_PICK;
    return result;
}

/*
================
Btl_ForceWinDraw

WINMSG_DRAW: the icons and names of the current member's four Forces (Btl_ForceWinUpdate). A
Force it lacks shows forceNames[12] ("?????"); one it has is grey (6) when its rune is missing
(Summon Guardian, or Cecilia's High Guardian) or it is past the unit's forceLevel, else in the text
colour textColour. In mode 400 also the cursor box on the selected row
================
*/
void Btl_ForceWinDraw( menuWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes below clut (make eucheck: source); RECT is the window
    // frame's placement type (menuPanel_t.rect). R36: declared, unused
    RECT                rect;
    btlCtx_t            *ctx = btlCtx;
    s32                 id = partyList.ids[menuState->slot];
    s32                 clut[4] = { 8, 1, 6, 6 };
    // Btl_ForceWinUpdate sets ch the same way and reads its tool (decision O); EU (cdk) forms force
    // from this base + 0x400 and is exact with it only (make eucheck). R36: dead here
    gameChar_t          *ch = &gameState.chars[id];
    forceRecord_t   *force = &gameState.forces[id];
    s32                 i;
    s32                 colour;

    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        for ( i = 0; i < 4; i++ ) {
            Menu_DrawSprt( 10, i * 16 + 10, 12, 12, i * 12 + 48, 156, clut[i] * 16, 499 );
        }
        Menu_SetTPage( 0x340, 0x100 );
        textSpacing.advance = -7;
        for ( i = 0; i < 4; i++ ) {
            if ( force->known >> i & 1 ) {
                if ( ( i == 1 || ( id == 2 && i == id ) )
                     && ctx->party->unit[id].chr->equip[EQUIP_RUNE] < 0 ) {
                    Menu_Printf( 22, i * 16 + 11, 6, 0, forceNames[id * 4 + i] );
                } else {
                    colour = 6;
                    if ( i < ctx->party->unit[id].forceLevel ) {
                        colour = textColour;
                    }
                    Menu_Printf( 22, i * 16 + 11, colour, 0, forceNames[id * 4 + i] );
                }
            } else {
                Menu_Printf( 22, i * 16 + 11, 6, 0, forceNames[12] );
            }
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        if ( win->mode == 400 ) {
            Menu_DrawCursor( 8, ( win->cursor[0] - win->top ) * 16 + 10, 124, 12, 2 );
        }
    }
}

RECT btlForceWinRects[] = {};
menuWindowHandler_t btlForceWinHandlers[6] = {
    Menu_WinSetup,
    Btl_ForceWinOpen,
    Btl_ForceWinClose,
    Btl_ForceWinUpdate,
    Btl_ForceWinDraw,
    Menu_WinDrawPanels
};

/*
================
Btl_ForceWindow

battleMenuWindows[10]'s dispatcher: runs handler msg of btlForceWinHandlers (no panels, no
rects)
================
*/
void Btl_ForceWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlForceWinHandlers[msg]( win, arg2, arg3, btlForceWinPanels, btlForceWinRects, 0, 2 );
}
