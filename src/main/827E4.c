// 827E4.c -- purpose open (placeholder unit name, R7): one window (boundary evidence in
// reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;

/*
================
Btl_PartyWinOpen

Window handler 1 (open)
================
*/
void Btl_PartyWinOpen( menuWindow_t *win )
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
    Menu_OpenWindow( win, D_800D2B08_panels, 0 );
}

/*
================
Btl_PartyWinClose

Window handler 2 (release): releases the window (no panels)
================
*/
void Btl_PartyWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, D_800D2B08_panels, 0 );
}

/*
================
Btl_PartyWinUpdate

Window handler 3 (update): modes 900/901 pick a party slot, 902/903 pick a second one
================
*/
s32 Btl_PartyWinUpdate( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 id;
    s32 result;

    D_800D2F28 = 1;
    id = partyList.ids[menuState->slot];
    ctx = btlCtx;
    D_800D2C50 |= 0x02000000;
    result = 0;
    switch ( win->mode ) {
    case 900:
        menuState->slot = win->cursor[0];
        switch ( Menu_MoveCursor( win, partySize, 3, 1, 0 ) ) {
        case 1:
            D_800D2F28 = 0;
            D_800D2C50 &= ~0x02000000;
            switch ( win->menu ) {
            case 3:
                result = WINR_OPEN | 3;
                break;
            case 4:
                result = WINR_OPEN | 4;
                break;
            case 6:
                result = WINR_OPEN | 6;
                break;
            case 7:
                result = WINR_OPEN | 7;
                break;
            default:
                result = WINR_ACTION;
                break;
            }
            if ( result != 0 ) {
                win->mode = 901;
            }
            break;
        case 2:
            D_800D2F28 = 0;
            win->mode = 0;
            D_800D2C50 &= ~0x02000000;
            result = WINR_BACK;
            break;
        case 3:
            break;
        }
        break;
    case 901:
        win->mode = 900;
        break;
    case 902:
        menuState->unk_4 = win->cursor[1];
        switch ( Menu_MoveCursor( win, partySize, 3, 1, 1 ) ) {
        case 1:
            D_800D2F28 = 0;
            win->mode = 903;
            D_800D2C50 &= ~0x02000000;
            result = WINR_ACTION | WINR_EXIT;
            switch ( win->menu ) {
            case 10:
                if ( id == 2 && ctx->party->unit[2].force == 4 && !( win->flags & 0x1000 ) ) {
                    result = WINR_OPEN | 0x1200 | 3;
                    Btl_PickPartyTarget( win, menuState->slot, 1 );
                } else {
                    Btl_PickPartyTarget( win, menuState->slot, 0 );
                }
                break;
            case 1:
            case 3:
                if ( D_800D2F08 == 1 ) {
                    Btl_PickPartyTarget( win, menuState->slot, 1 );
                } else {
                    Btl_PickPartyTarget( win, menuState->slot, 0 );
                }
                break;
            }
            break;
        case 2:
            result = WINR_BACK;
            D_800D2F28 = 0;
            D_800D2C50 &= ~0x02000000;
            menuState->unk_4 = -1;
            win->mode = 0;
            if ( win->menu == 10 && ( win->flags & 0x1000 ) ) {
                win->mode = 903;
                result = WINR_BACK | 0x1000;
            }
            break;
        case 3:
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
Btl_PartyWinDraw

Window handler 4 (draw): per party member the name (coloured by Menu_CharColour) and the two
value pairs coloured by Menu_ValueColour, the cursor box of modes 900-902 and the cursor sprites
over the members it points at
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail leaves the
// delay slots of the two unk_20 tests empty because $v0 is live at the exit; decision A)
s32 Btl_PartyWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t      *panel;
    gameChar_t      *ch;
    s32             id;
    s32             i;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;

    panel = &win->panel;
    if ( panel->state != PANEL_OPEN ) {
        return;
    }
    Menu_SetDrawTarget( ot, panel );
    if ( !( win->flags & WINF_FOCUS ) && menuState->slot >= 0 ) {
        win->cursor[0] = menuState->slot;
    }
    for ( i = 0; i < partySize; i++ ) {
        Menu_DrawSprt( 8, i * 21 + 20, 16, 8, 40, 0, 0x3C0, 0x107 );
        Menu_DrawSprt( 48, i * 21 + 20, 16, 8, 40, 8, 0x3C0, 0x107 );
    }
    Menu_SetTPage( 0x380, 0x100 );
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        textSpacing.unk_0 = -8;
        ch = &gameState.chars[id];
        Menu_Printf( 12, i * 21 + 7, Menu_CharColour( ch ), 0, "%8s", charNames[id] );
        textSpacing.unk_0 = 6;
        Menu_Printf( 24, i * 21 + 20, Menu_ValueColour( ch->hp, ch->maxHp ), 1, "%4d",
                     ch->hp );
        Menu_Printf( 64, i * 21 + 20, Menu_ValueColour( ch->mp, ch->maxMp ), 1, "%4d",
                     ch->mp );
    }
    Menu_SetTPage( 0x3C0, 0x100 );
    if ( win->mode != 0 ) {
        if ( win->mode == 900 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                Menu_DrawCursor( 8, 8, 80, partySize * 21, 2 );
            } else {
                Menu_DrawCursor( 8, win->cursor[0] * 21 + 8, 80, 21, 2 );
            }
        }
        if ( win->mode == 901 ) {
            Menu_DrawCursor( 8, win->cursor[0] * 21 + 8, 80, 21, 9000 );
        }
        if ( win->mode == 902 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                Menu_DrawCursor( 8, 8, 80, partySize * 21, 2 );
            } else {
                Menu_DrawCursor( 8, win->cursor[1] * 21 + 8, 80, 21, 2 );
            }
        }
    }
    if ( win->mode != 0 ) {
        if ( win->mode == 900 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                for ( i = 0; i < partySize; i++ ) {
                    Btl_DrawTargetCursor( ot, panel, partyList.ids[i], 0 );
                }
            } else {
                Btl_DrawTargetCursor( ot, panel, partyList.ids[win->cursor[0]], 0 );
            }
        }
        if ( win->mode == 901 ) {
            Btl_DrawTargetCursor( ot, panel, partyList.ids[win->cursor[0]], 0 );
        }
        if ( win->mode == 902 ) {
            if ( win->flags & WINF_SELECT_ALL ) {
                for ( i = 0; i < partySize; i++ ) {
                    Btl_DrawTargetCursor( ot, panel, partyList.ids[i], 0 );
                }
            } else {
                Btl_DrawTargetCursor( ot, panel, partyList.ids[win->cursor[1]], 0 );
            }
        }
        Menu_SetTPage( 0x380, 0x100 );
    }
}

RECT btlPartyWinRects[] = {};
menuWindowHandler_t btlPartyWinHandlers[6] = {
    Menu_WinSetup,
    Btl_PartyWinOpen,
    Btl_PartyWinClose,
    Btl_PartyWinUpdate,
    Btl_PartyWinDraw,
    Menu_WinDrawPanels
};

/*
================
Btl_PartyWindow

Window message dispatcher: runs handler msg of btlPartyWinHandlers (no panels, no rects)
================
*/
void Btl_PartyWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlPartyWinHandlers[msg]( win, arg2, arg3, D_800D2B08_panels, btlPartyWinRects, 0, 1 );
}
