// btl_memberwin.c -- the battle menu's windows for a member (invented names, R7; reports/units.md
// section 5): the unit formation window (battleMenuWindows[9], "Unit: Change unit formation."), the
// status window (battleMenuWindows[7]), the item checks, the item window (battleMenuWindows[1]) and
// the skill window (battleMenuWindows[3]: Rudy's ARMs, Jack's Fast Draws, Cecilia's spells)
// Starts at file offset 0x83188 of WILDARMS.EXE, formerly 83188.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

/* ===== Commons and this unit's .sbss ===== */

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;
s32 itemWinEntries;
s32 skillWinEntries;
s32 D_800D2EAC;
s32 D_800D2EC0;

// This unit's .sbss, reached through $gp
s32 formationLeft;     // party slots still to place (Btl_FormationWinUpdate)
s32 formationLastStep;
s32 statusOrderPlace;
u8  skillTargetBits;


/* ===== The unit formation window ===== */

/*
================
Btl_FormationWinOpen

WINMSG_OPEN: copies the party into formationOld and clears the new order
================
*/
void Btl_FormationWinOpen( menuWindow_t *win )
{
    s32 i;

    for ( i = 0; i < partySize; i++ ) {
        formationOld[i] = partyList.ids[i];
        formationNew[i] = -1;
    }
    win->mode = 0;
    win->top = 0;
    formationLeft = partySize;
    win->cursor[0] = menuState->slot;
    Menu_OpenWindow( win, btlFormationWinPanels, 2 );
}

/*
================
Btl_FormationWinClose

WINMSG_CLOSE: releases the window and its 2 panels
================
*/
void Btl_FormationWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, btlFormationWinPanels, 2 );
}

/*
================
Btl_FormationWinUpdate

WINMSG_UPDATE: the party order window. Steps 0-2 pick the member for each new slot (formationOld
holds those left to pick, formationNew the new order, formationCursors the cursor of each step);
step 3 confirms and reorders the party. Cancel takes back the last pick, or leaves the window on
step 0
================
*/
s32 Btl_FormationWinUpdate( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 ret;
    s32 i;      // RULE-EXCEPTION: R30, the count of members up to the cursor (steps 0-2), then a
                // slot index: retail keeps both in $a3; a separate count moves it to another
                // register
    s32 j;
    s32 k;

    ret = 0;
    ctx = btlCtx;
    runFlags &= ~RUNF_KEY_REPEAT;
    switch ( Menu_MoveCursor( win, formationLeft, formationLeft, 1, 0 ) ) {
    case CURSOR_PICK:
        switch ( win->mode ) {
        case 0:
        case 1:
        case 2:
            // j walks the slots, i counts the members left to place, up to the cursor
            i = -1;
            formationCursors[win->mode] = win->cursor[0];
            for ( j = 0; i != win->cursor[0]; j++ ) {
                if ( formationOld[j] != -1 ) {
                    i++;
                }
            }
            formationNew[win->mode] = formationOld[j - 1];
            formationOld[j - 1] = -1;
            if ( --formationLeft == 0 ) {
                formationLastStep = win->mode;
                win->mode = 2;
                win->cursor[0] = 0;
            } else if ( formationLeft == win->cursor[0] ) {
                win->cursor[0] = formationLeft - 1;
            }
            win->mode++;
            break;
        case 3:
            for ( i = 2; i >= 0; i-- ) {
                for ( j = 0; j < partySize; j++ ) {
                    if ( formationNew[i] >= 0 && formationNew[i] == gameState.formation[j] ) {
                        for ( k = j; k > 0; k-- ) {
                            gameState.formation[k] = gameState.formation[k - 1];
                        }
                        gameState.formation[k] = formationNew[i];
                        break;
                    }
                }
            }
            ret = WINR_CLOSE;
            Btl_BuildPartyList();
            gameState.party = partyList;
            Btl_CopyPartyList();
            Btl_PlaceParty( ctx );
            runFlags |= RUNF_KEY_REPEAT;
            break;
        }
        break;
    case CURSOR_CANCEL:
        switch ( win->mode ) {
        case 0:
            ret = WINR_CLOSE;
            runFlags |= RUNF_KEY_REPEAT;
            break;
        case 1:
        case 2:
            formationLeft++;
            for ( i = 0; i < partySize; i++ ) {
                if ( partyList.ids[i] == formationNew[partySize - formationLeft] ) {
                    formationOld[i] = partyList.ids[i];
                    break;
                }
            }
            formationNew[partySize - formationLeft] = -1;
            win->mode--;
            win->cursor[0] = formationCursors[win->mode];
            break;
        case 3:
            formationLeft++;
            for ( i = 0; i < partySize; i++ ) {
                if ( partyList.ids[i] == formationNew[partySize - formationLeft] ) {
                    formationOld[i] = partyList.ids[i];
                    break;
                }
            }
            formationNew[partySize - formationLeft] = -1;
            win->mode = formationLastStep;
            win->cursor[0] = formationCursors[win->mode];
            break;
        }
        break;
    case CURSOR_HELP:
    case CURSOR_NONE:
    case CURSOR_SCROLL:
    case CURSOR_PAGE:
    case CURSOR_NEXT:
    case CURSOR_PREV:
        break;
    }
    return ret;
}

/*
================
Btl_FormationWinDraw

WINMSG_DRAW: the slot numbers, the party in its old order (or "OK?" in mode 3),
the new order so far, and the cursor. Each list row is at y = row * 16 + 10, like the slot
numbers: retail keeps that y in a register of its own (a reduced induction variable), so the
row is counted, not the y
================
*/
void Btl_FormationWinDraw( menuWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;
    s32 i;
    s32 row;    // rows drawn of the old order
    s32 id;

    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        textSpacing.advance = 8;
        for ( i = 0; i < partySize; i++ ) {
            Menu_Printf( 12, ( i << 4 ) | 10, textColour, 0, "%d", i + 1 );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        textSpacing.advance = -8;
        if ( win->mode != 3 ) {
            row = 0;
            for ( i = 0; i < partySize; i++ ) {
                id = formationOld[i];
                if ( id != -1 ) {
                    Menu_Printf( 112, row * 16 + 10, textColour, 0, "%8s", charNames[id] );
                    row++;
                }
            }
        } else {
            textSpacing.advance = 8;
            Menu_Printf( 152, 42, textColour, 0, "OK?" );
        }
        textSpacing.advance = -8;
        for ( i = 0; i < partySize; i++ ) {
            id = formationNew[i];
            if ( id == -1 ) {
                break;
            }
            Menu_Printf( 24, i * 16 + 10, textColour, 0, "%8s", charNames[id] );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        if ( win->mode != 3 ) {
            Menu_DrawCursor( 112, ( win->cursor[0] << 4 ) | 10, 64, 12, 2 );
        } else {
            Menu_DrawCursor( 152, 42, 24, 12, 2 );
        }
    }
}

RECT btlFormationWinRects[2] = {
    { 0, 0, 96, 64 },
    { 96, 0, 96, 64 }
};

menuWindowHandler_t btlFormationWinHandlers[6] = {
    Menu_WinSetup,
    Btl_FormationWinOpen,
    Btl_FormationWinClose,
    Btl_FormationWinUpdate,
    Btl_FormationWinDraw,
    Menu_WinDrawPanels
};

/*
================
Btl_FormationWindow

battleMenuWindows[9]'s dispatcher: runs handler msg of btlFormationWinHandlers
================
*/
void Btl_FormationWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlFormationWinHandlers[msg]( win, arg2, arg3, btlFormationWinPanels, btlFormationWinRects, 2,
                                  2 );
}

/* ===== The status window ===== */

/*
================
Btl_ShowMemberName

Prints the name of the character in party slot slot (coloured by Menu_CharColour)
================
*/
void Btl_ShowMemberName( s32 slot )
{
    s32 id;

    id = partyList.ids[slot];
    Menu_DrawText( charNames[id], 64, 500, 12, 0, Menu_CharColour( &gameState.chars[id] ) | 0x300 );
}

/*
================
Btl_StatusWinSetup

WINMSG_SETUP: the four gouraud quads of statusGaugePolys (the first of each pair
grey), then the panels at their rects
================
*/
void Btl_StatusWinSetup( menuPanel_t *base )
{
    POLY_G4 *p;
    s32 i;
    s32 j;

    for ( i = 0; i < 2; i++ ) {
        p = statusGaugePolys[i];
        for ( j = 0; j < 2; j++, p++ ) {
            SetPolyG4( p );
            SetSemiTrans( p, 0 );
            SetShadeTex( p, 0 );
            if ( j == 0 ) {
                setRGB0( p, 64, 64, 64 );
                setRGB1( p, 64, 64, 64 );
                setRGB2( p, 64, 64, 64 );
                setRGB3( p, 64, 64, 64 );
            }
        }
    }
    Menu_AddPanels( base, btlStatusWinPanels, btlStatusWinRects, PANELF_NO_SHADOW | PANELF_INSTANT,
                    2 );
}

/*
================
Btl_StatusWinOpen

WINMSG_OPEN: mode 500 on the current member, with its place in the order and its name
================
*/
void Btl_StatusWinOpen( menuWindow_t *win )
{
    s32 id;

    id = partyList.ids[menuState->slot];
    win->mode = 500;
    statusOrderPlace = btlCtx->party->unit[id].orderPlace;
    Menu_OpenWindow( win, btlStatusWinPanels, 2 );
    Btl_ShowMemberName( menuState->slot );
}

/*
================
Btl_StatusWinClose

WINMSG_CLOSE: releases the window and its 2 panels
================
*/
void Btl_StatusWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, btlStatusWinPanels, 2 );
}

/*
================
Btl_StatusWinUpdate

WINMSG_UPDATE: in mode 500 a pick swaps the current member's place in the order
(Btl_SwapOrderPlace with statusOrderPlace)
================
*/
s32 Btl_StatusWinUpdate( menuWindow_t *win )
{
    runFlags &= ~RUNF_KEY_REPEAT;
    cursorSounds &= ~CURSND_PICK;
    if ( win->mode == 500 ) {
        switch ( Menu_MoveCursor( win, 1, 1, 1, 0 ) ) {
        case CURSOR_PICK:
        case CURSOR_CANCEL:
            Btl_SwapOrderPlace( menuState->slot, statusOrderPlace );
            break;
        case CURSOR_HELP:
        case CURSOR_NONE:
        case CURSOR_SCROLL:
        case CURSOR_PAGE:
        case CURSOR_NEXT:
        case CURSOR_PREV:
            break;
        }
    }
    cursorSounds |= CURSND_PICK;
    return 0;
}

/*
================
Btl_StatusWinDraw

WINMSG_DRAW: the current character's status panel: the gauge (two gouraud quads of
statusGaugePolys[buf], the part still to come and the whole), its level boxes, the state icons and
the two value pairs of ch
================
*/
void Btl_StatusWinDraw( menuWindow_t *win, u_long *ot, s32 buf )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;
    s32 id;
    gameChar_t *ch;
    s32 rx;
    s32 ry;
    s32 ox;
    s32 oy;
    btlCtx_t *ctx;
    POLY_G4 *p;
    s32 level;  // RULE-EXCEPTION: R30, the gauge's filled part, then the gauge level: retail
                // keeps both in $s2
    s32 i;      // RULE-EXCEPTION: R30, the gauge, then the loop index: retail keeps both in $s0

    id = partyList.ids[menuState->slot];
    ch = &gameState.chars[id];
    ctx = btlCtx;
    if ( win->panel.state == PANEL_OPEN ) {
        Menu_SetDrawTarget( ot, &win->panel );
        if ( pickingTarget != 0 ) {
            win->panel.rect.x = 640;
        } else {
            win->panel.rect.x = Btl_GetWindowX( MENU_STATUS );
        }
        Game_CalcStats( ch, -1, -1 );
        rx = btlStatusWinRects[0].x;
        ry = btlStatusWinRects[0].y;
        ox = gameSettings.screenX + win->panel.rect.x;
        oy = gameSettings.screenY + win->panel.rect.y;
        Menu_DrawSprt( rx + 12, ry + 28, 16, 8, 40, 0, 960, 263 );
        Menu_DrawSprt( rx + 92, ry + 28, 16, 8, 40, 8, 960, 263 );
        Menu_DrawSprt( rx + 8, ry + 44, 32, 8, 112, 40, 960, 263 );
        Menu_SetTPage( 896, 256 );
        p = statusGaugePolys[buf];
        Btl_UpdateGauge( &ctx->party->unit[id], GAUGE_LEVEL );
        i = ctx->party->unit[id].gauge;
        level = i - ctx->party->unit[id].forceCost;
        if ( level < 0 ) {
            level = i;
        }
        if ( level != i ) {
            // the y corner is a short (exact in US and EU). Measured with make why: without the
            // cast US 126 / EU 132 words off (y2/y3 re-associate); an s16 local set once US 168 /
            // EU 123, set in each block US 152 / EU 96 (it lives across the ?: joins, retail
            // recomputes ry + 41); the cast on x as well US 130 / EU 113
            setXYWH( p, ox + level * 126 / 100 + 41 + rx, ( s16 )( oy + 41 + ry ),
                     ( i - level ) * 126 / 100 + 1, 10 );
            addPrim( ot, p );
        }
        p++;
        if ( i != 0 ) {
            setRGB0( p, 0, 0, i * 48 / 100 + 64 );
            setRGB2( p, 0, 0, i * 48 / 100 + 64 );
            setRGB1( p, 0, i * 191 / 100 + 64, i * 191 / 100 + 64 );
            setRGB3( p, 0, i * 191 / 100 + 64, i * 191 / 100 + 64 );
            setXYWH( p, ox + 41 + rx, ( s16 )( oy + 41 + ry ),
                     i * 126 / 100 - ( level != i ? 1 : 0 ), 10 );
            addPrim( ot, p );
        }
        Menu_DrawSprt( rx + 40, ry + 40, 128, 12, 0, 176, 976, 257 );
        level = ctx->party->unit[id].forceLevel;
        for ( i = 0; i < level; i++ ) {
            Menu_DrawSprt( rx + ( 40 + i * 32 ), ry + 52, 32, 8, 128, 176, 992, 268 );
        }
        for ( i = level; i < 4; i++ ) {
            Menu_DrawSprt( rx + ( 40 + i * 32 ), ry + 52, 32, 8, 128, 184, 992, 268 );
        }
        Menu_SetTPage( 896, 256 );
        Menu_DrawSprt( rx + 8, ry + 10, 96, 12, 0, 244, 960, 271 );
        Menu_SetTPage( 64, 500 );
        for ( i = 0; i < 8; i++ ) {
            if ( ctx->party->unit[id].stateBits[0] & ( 0x80 >> i ) ) {
                Menu_DrawSprt( rx + 104 + i * 8, ry + 8, 8, 8, i * 8, 56, 976, 257 );
            }
        }
        Menu_SetTPage( 896, 256 );
        textSpacing.advance = 6;
        Menu_Printf( rx + 28, ry + 28, Menu_ValueColour( ch->hp, ch->maxHp ), 1, "%4d",
                     ch->hp );
        textSpacing.advance = 8;
        Menu_Printf( rx + 52, ry + 28, Menu_ValueColour( ch->hp, ch->maxHp ), 1, "/" );
        textSpacing.advance = 6;
        Menu_Printf( rx + 60, ry + 28, Menu_ValueColour( ch->hp, ch->maxHp ), 1, "%4d",
                     ch->maxHp );
        textSpacing.advance = 6;
        Menu_Printf( rx + 108, ry + 28, Menu_ValueColour( ch->mp, ch->maxMp ), 1, "%4d",
                     ch->mp );
        textSpacing.advance = 8;
        Menu_Printf( rx + 132, ry + 28, Menu_ValueColour( ch->mp, ch->maxMp ), 1, "/" );
        textSpacing.advance = 6;
        Menu_Printf( rx + 140, ry + 28, Menu_ValueColour( ch->mp, ch->maxMp ), 1, "%4d",
                     ch->maxMp );
        Menu_SetTPage( 960, 256 );
    }
}

s32 dualCastPicked = 0;

RECT btlStatusWinRects[2] = {
    { 0, 0, 176, 64 },
    { 640, 20, 80, 32 }
};

menuWindowHandler_t btlStatusWinHandlers[6] = {
    Btl_StatusWinSetup,
    Btl_StatusWinOpen,
    Btl_StatusWinClose,
    Btl_StatusWinUpdate,
    Btl_StatusWinDraw,
    Menu_WinDrawPanels
};

/*
================
Btl_StatusWindow

battleMenuWindows[7]'s dispatcher: runs handler msg of btlStatusWinHandlers
================
*/
void Btl_StatusWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlStatusWinHandlers[msg]( win, arg2, arg3, btlStatusWinPanels, btlStatusWinRects, 2, 2 );
}

/* ===== Item checks ===== */

/*
================
Menu_GetItemDef

Item id's itemDefs entry
================
*/
itemDef_t *Menu_GetItemDef( s32 id )
{
    return &itemDefs[id];
}

/*
================
Menu_CanUseItem

Whether item id can be used now: in battle (RUNF_BATTLE) or outside it, by its itemDef_t
use bits, or by its mysticUse bits while the current member is Cecilia using FORCE_MYSTIC
================
*/
s32 Menu_CanUseItem( s32 id )
{
    btlCtx_t *ctx;
    u32 flags;

    ctx = btlCtx;
    if ( partyList.ids[menuState->slot] == CHAR_CECILIA
         && ctx->party->unit[CHAR_CECILIA].force == FORCE_MYSTIC ) {
        flags = Menu_GetItemDef( id )->mysticUse.half >> 9;
        return ( runFlags & RUNF_BATTLE ) ? flags & USABLE_IN_BATTLE : flags & USABLE_ON_FIELD;
    } else {
        flags = Menu_GetItemDef( id )->use.half >> 1;
        return ( runFlags & RUNF_BATTLE ) ? flags & USABLE_IN_BATTLE : flags & USABLE_ON_FIELD;
    }
}

/*
================
Menu_GetItemTarget

Item id's target field (5 bits): from itemDef_t mysticUse while the current member is Cecilia
using FORCE_MYSTIC, else from use
================
*/
s32 Menu_GetItemTarget( s32 id )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    if ( partyList.ids[menuState->slot] == CHAR_CECILIA
         && ctx->party->unit[CHAR_CECILIA].force == FORCE_MYSTIC ) {
        return Menu_GetItemDef( id )->mysticUse.half >> 11;
    }
    return ( Menu_GetItemDef( id )->use.half >> 3 ) & 0x1F;
}

/* ===== The item window ===== */

/*
================
Btl_ItemWinOpen

WINMSG_OPEN: mode 100 at the list's last place (menuState itemTop, itemSlot), the list filled
================
*/
void Btl_ItemWinOpen( menuWindow_t *win )
{
    win->mode = 100;
    win->top = menuState->itemTop;
    win->cursor[0] = menuState->itemSlot;
    Menu_OpenWindow( win, btlItemWinPanels, 0 );
    Menu_FillItemList( win );
    menuListShown = itemWinEntries = ( win->panel.rect.h - 16 ) / 12 * 2;
}

/*
================
Btl_ItemWinClose

WINMSG_CLOSE: releases the window (no panels)
================
*/
void Btl_ItemWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, btlItemWinPanels, 0 );
}

/*
================
Btl_ItemWinUpdate

WINMSG_UPDATE: the item list (menuListIds). Mode 100 picks an entry, mode 101 picks a
second one: the same entry uses it on the current character (Btl_PickItem), another one swaps
the two entries
================
*/
s32 Btl_ItemWinUpdate( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    s32 id;
    // RULE-EXCEPTION: R30, val holds Menu_GetItemTarget's result and later the swapped entry id,
    // kind the use kind and later the swapped count: retail keeps each pair in one register ($a0,
    // $t0), which separate locals do not reproduce
    s32 kind;
    s32 val;
    char *text;

    refresh = 0;
    cursor = -1;
    ctx = btlCtx;
    id = partyList.ids[menuState->slot];
    changed = 0;
    menuState->itemTop = win->top;
    menuState->itemSlot = win->cursor[0];
    menuState->itemId = menuListIds[win->cursor[0]];
    cursorSounds &= ~CURSND_PICK;
    win->panel.rect.x = 24;
    result = 0;
    switch ( win->mode ) {
    case 100:
        prev = win->cursor[0];
        switch ( Menu_MoveCursor( win, menuListLen, menuListShown / 2, 2, 0 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[0];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            Snd_Play( 1 );
            win->mode = 101;
            win->cursor[1] = win->cursor[0];
            break;
        case CURSOR_CANCEL:
            result = WINR_CLOSE_STACK;
            if ( id == CHAR_CECILIA && ctx->party->unit[CHAR_CECILIA].force == FORCE_MYSTIC ) {
                result = WINR_CLOSE;
            }
            break;
        case CURSOR_SCROLL:
        case CURSOR_PAGE:
        case CURSOR_NEXT:
        case CURSOR_PREV:
            break;
        }
        break;
    case 101:
        prev = win->cursor[1];
        switch ( Menu_MoveCursor( win, menuListLen, menuListShown / 2, 2, 1 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[1];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            if ( win->cursor[0] == win->cursor[1] ) {
                win->mode = 102;
                if ( Btl_GetItemCountLeft( win->cursor[0] ) != 0
                     && Menu_CanUseItem( menuListIds[win->cursor[0]] ) != 0 ) {
                    if ( menuListIds[win->cursor[0]] == ITEM_BULLET_CLIP ) {
                        if ( Game_FindInParty( 0 ) != 0 ) {
                            Snd_Play( 1 );
                            result = WINR_CLOSE | WINR_OPEN | 0x8000 | MENU_SKILL;
                            kind = -3;
                        } else {
                            Snd_Play( 3 );
                            kind = 0xFF;
                        }
                    } else {
                        Snd_Play( 1 );
                        val = Menu_GetItemTarget( menuListIds[win->cursor[0]] );
                        if ( val != 0 ) {
                            result = WINR_OPEN | 0x200;
                            if ( val & TARGETS_FOES ) {
                                result = WINR_OPEN | 0x200 | BTLWIN_MONSTERS;
                            }
                            if ( val & ( TARGET_PARTY | TARGET_ENEMIES ) ) {
                                result |= 0x400;
                            } else if ( val & TARGET_GROUP ) {
                                result |= 0x800;
                            }
                            win->panel.rect.x = 640;
                            kind = 0;
                        } else {
                            result = WINR_ACTION | WINR_EXIT;
                            if ( menuListIds[win->cursor[0]] == ITEM_BULLET_CLIP ) {
                                kind = -3;
                            } else if ( menuListIds[win->cursor[0]] == ITEM_DIST_DIMS ) {
                                kind = -1;
                            } else {
                                kind = 4;
                            }
                        }
                    }
                    if ( kind < 0xFF ) {
                        switch ( doubleAttackStep ) {
                        case 0:
                            Btl_PickItem( win, menuState->slot, menuListIds[win->cursor[0]],
                                           win->cursor[1], 1, kind );
                            break;
                        case 1:
                            Btl_PickItem( win, menuState->slot, menuListIds[win->cursor[0]],
                                           win->cursor[1], 0, kind );
                            break;
                        case 2:
                            Btl_PickItem( win, menuState->slot, menuListIds[win->cursor[0]],
                                           win->cursor[1], 2, kind );
                            break;
                        }
                    }
                } else {
                    Snd_Play( 3 );
                }
            } else {
                Snd_Play( 1 );
                win->mode = 100;
                val = gameState.items[win->cursor[1]];      // swap the two entries
                kind = gameState.itemCounts[win->cursor[1]];
                gameState.items[win->cursor[1]] = gameState.items[win->cursor[0]];
                gameState.itemCounts[win->cursor[1]] = gameState.itemCounts[win->cursor[0]];
                gameState.items[win->cursor[0]] = val;
                gameState.itemCounts[win->cursor[0]] = kind;
                refresh = 1;
                win->cursor[0] = win->cursor[1];
            }
            break;
        case CURSOR_CANCEL:
            win->mode = 100;
            win->cursor[0] = win->cursor[1];
            break;
        case CURSOR_SCROLL:
        case CURSOR_PAGE:
        case CURSOR_NEXT:
        case CURSOR_PREV:
            break;
        }
        break;
    case 102:
    case 103:
        win->mode = 100;
        break;
    }
    if ( refresh ) {
        Menu_FillItemList( win );
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        if ( menuListCounts[cursor] != 0 ) {
            text = itemHelp[menuListIds[cursor]];
        } else {
            text = NULL;
        }
        Menu_OpenHelp( text, changed, win->panel.rect.x,
                       win->panel.rect.y + win->panel.rect.h - 32, win->panel.rect.w, 32,
                       PANELF_NO_SHADOW | PANELF_INSTANT );
        menuListShown = itemWinEntries - 4;
        if ( cursor - win->top >= menuListShown ) {
            win->top += 2;
        }
    } else {
        Menu_CloseHelp();
        menuListShown = itemWinEntries;
    }
    cursorSounds |= CURSND_PICK;
    return result;
}

/*
================
Menu_SetItemBright

Sets panel->bright to value, or to half of it unless slot is usable (Btl_GetItemCountLeft) and its
entry passes Menu_CanUseItem; returns Btl_GetItemCountLeft's result
================
*/
s32 Menu_SetItemBright( s32 slot, s32 value, menuPanel_t *panel )
{
    s32 ok;

    ok = Btl_GetItemCountLeft( slot );
    if ( ok != 0 && Menu_CanUseItem( menuListIds[slot] ) != 0 ) {
        panel->bright = value;
    } else {
        panel->bright = value / 2;
    }
    return ok;
}

/*
================
Btl_ItemWinDraw

WINMSG_DRAW: draws the list with Menu_ItemWinDraw
================
*/
void Btl_ItemWinDraw( menuWindow_t *win, u_long *ot )
{
    Menu_ItemWinDraw( win, ot );
}

RECT btlItemWinRects[] = {};
menuWindowHandler_t btlItemWinHandlers[6] = {
    Menu_WinSetup,
    Btl_ItemWinOpen,
    Btl_ItemWinClose,
    Btl_ItemWinUpdate,
    Btl_ItemWinDraw,
    Menu_WinDrawPanels
};

/*
================
Btl_ItemWindow

battleMenuWindows[1]'s dispatcher: runs handler msg of btlItemWinHandlers (no panels, no rects)
================
*/
void Btl_ItemWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlItemWinHandlers[msg]( win, arg2, arg3, btlItemWinPanels, btlItemWinRects, 0, 2 );
}

/* ===== The skill window ===== */

/*
================
Btl_SkillWinOpen

WINMSG_OPEN: with window flag 0x100 mode 200 (a new Dual Cast pick), else 201; at the list's
last place for the member (with flag 0x8000 at entry 0's), the list filled
================
*/
void Btl_SkillWinOpen( menuWindow_t *win )
{
    s32 cols;

    if ( Menu_GetSkillWinChar( win ) != 0 ) {
        cols = 2;
    } else {
        cols = 1;
    }
    if ( win->flags & 0x100 ) {
        win->mode = 200;
        dualCastPicked = 0;
    } else {
        win->mode = 201;
    }
    win->top = ( win->flags & 0x8000 ) ? menuState->skillTop[0]
                                           : menuState->skillTop[partyList.ids[menuState->slot]];
    win->cursor[1] = win->cursor[0] = ( win->flags & 0x8000 )
                                    ? menuState->skillSlot[0]
                                    : menuState->skillSlot[partyList.ids[menuState->slot]];
    Menu_OpenWindow( win, btlSkillWinPanels, 2 );
    Menu_FillSkillList( win, ( win->flags & 0x8000 ) ? Game_FindInParty( 0 ) - 1
                                                     : menuState->slot );
    D_800D2EC0 = -1;
    D_800D2EAC = -1;
    menuListShown = skillWinEntries = ( win->panel.rect.h - 48 ) / 12 * cols;
}

/*
================
Btl_SkillWinClose

WINMSG_CLOSE: releases the window and its 2 panels
================
*/
void Btl_SkillWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, btlSkillWinPanels, 2 );
}

/*
================
Btl_SkillWinUpdate

WINMSG_UPDATE: the list of character id's skills (menuListIds), in one or two
columns. Mode 200 picks an entry and uses it (Btl_PickSkill); with window flag 0x8000 mode 201
only picks the entry for Btl_SetCmdArg, else mode 201 picks the target of the entry

Byte-exact only with an unused local of 9 to 16 bytes. EU (cdk) keeps the same 0x10 (make eucheck:
source, gap 20 in US and EU). Menu_SkillWinUpdate, the same window in the main menu, has a buffer of
that size among its locals and swaps two entries of the list through it: a leftover of that code
(decision B2)
================
*/
s32 Btl_SkillWinUpdate( menuWindow_t *win )
{
    // EU (cdk) keeps the same 0x10 (make eucheck: source)
    // R36: declared, unused; Menu_SkillWinUpdate uses it at sp+0x20 (decision B2)
    u8 tmp[16];
    btlCtx_t *ctx;
    s32 refresh;    // set to 0 at entry and never again: retail zeroes $s7 after
                    // Menu_GetSkillWinChar and only tests it before Menu_FillSkillList (a dead
                    // test, as Btl_ItemWinUpdate's flag, which its swap path does set)
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    s32 id;
    s32 cols;
    s32 flags;
    char **texts;

    cursor = -1;
    changed = 0;
    result = 0;
    ctx = btlCtx;
    win->panel.rect.x = 40;
    id = Menu_GetSkillWinChar( win );
    refresh = 0;
    if ( id != 0 ) {
        cols = 2;
    } else {
        cols = 1;
    }
    menuState->skillTop[id] = win->top;
    cursorSounds &= ~CURSND_PICK;
    switch ( win->mode ) {
    case 200:
        menuState->skillSlot[id] = win->cursor[0];
        menuState->skillId[id] = menuListIds[win->cursor[0]];
        prev = win->cursor[0];
        switch ( Menu_MoveCursor( win, menuListLen, menuListShown / cols, cols, 0 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[0];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            if ( menuListIds[win->cursor[0]] != 0xFF
                 && Btl_CanAffordSkill( win->cursor[0], menuState->skillId[id], id ) != 0
                 && Btl_IsSkillUsable( menuState->skillId[id], id ) != 0 ) {
                Snd_Play( 1 );
                win->mode = 202;
                skillTargetBits = flags = Btl_GetSkillTarget( menuState->skillId[id], id );
                if ( flags != 0 ) {
                    result = WINR_OPEN | 0x200;
                    if ( flags & TARGETS_FOES ) {
                        result = WINR_OPEN | 0x200 | BTLWIN_MONSTERS;
                    }
                    if ( flags & ( TARGET_PARTY | TARGET_ENEMIES ) ) {
                        result |= 0x400;
                    } else if ( flags & TARGET_GROUP ) {
                        result |= 0x800;
                    }
                    win->panel.rect.x = 640;
                } else if ( id == 2 && ctx->party->unit[2].force == 4 ) {
                    win->mode = 201;
                    win->flags |= 0x1000;
                    win->cursor[1] = win->cursor[0];
                } else {
                    result = WINR_ACTION | WINR_EXIT;
                }
                // BUG: no kind: the callee reads its fifth argument from a stack slot this call
                // leaves as it was
                Btl_PickSkill( win, menuState->slot, menuListIds[win->cursor[0]], 0 );
                dualCastPicked = 1;
                D_800D2EAC = -1;
            } else {
                Snd_Play( 3 );
            }
            break;
        case CURSOR_CANCEL:
            win->mode = 200;
            result = WINR_CLOSE;
            break;
        case CURSOR_NONE:
        case CURSOR_SCROLL:
        case CURSOR_PAGE:
        case CURSOR_NEXT:
        case CURSOR_PREV:
            break;
        }
        break;
    case 201:
        menuState->skillSlot[id] = win->cursor[1];
        menuState->skillId[id] = menuListIds[win->cursor[1]];
        prev = win->cursor[1];
        switch ( Menu_MoveCursor( win, menuListLen, menuListShown / cols, cols, 1 ) ) {
        case CURSOR_HELP:
            cursor = win->cursor[1];
            if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
                changed = 1;
            }
            break;
        case CURSOR_PICK:
            if ( win->flags & 0x8000 ) {
                if ( menuListIds[win->cursor[1]] != 0xFF ) {
                    Snd_Play( 1 );
                    switch ( doubleAttackStep ) {
                    case 0:
                        Btl_SetCmdArg( win, menuState->slot, win->cursor[1], 1 );
                        break;
                    case 1:
                        Btl_SetCmdArg( win, menuState->slot, win->cursor[1], 0 );
                        break;
                    case 2:
                        Btl_SetCmdArg( win, menuState->slot, win->cursor[1], 2 );
                        break;
                    }
                    result = WINR_ACTION | WINR_EXIT;
                    win->panel.rect.x = 640;
                    win->mode = 200;
                } else {
                    Snd_Play( 3 );
                }
            } else if ( menuListIds[win->cursor[1]] != 0xFF
                        && Btl_CanAffordSkill( win->cursor[1], menuState->skillId[id], id ) != 0
                        && Btl_IsSkillUsable( menuState->skillId[id], id ) != 0 ) {
                Snd_Play( 1 );
                win->mode = 203;
                flags = Btl_GetSkillTarget( menuState->skillId[id], id );
                if ( flags != 0 ) {
                    result = WINR_OPEN | 0x200;
                    if ( flags & TARGETS_FOES ) {
                        result = WINR_OPEN | 0x200 | BTLWIN_MONSTERS;
                    }
                    if ( flags & ( TARGET_PARTY | TARGET_ENEMIES ) ) {
                        result |= 0x400;
                    } else if ( flags & TARGET_GROUP ) {
                        result |= 0x800;
                    }
                    win->panel.rect.x = 640;
                } else {
                    result = WINR_ACTION | WINR_EXIT;
                }
                switch ( doubleAttackStep ) {
                case 0:
                    if ( win->flags & 0x1000 ) {
                        Btl_PickSkill( win, menuState->slot, menuListIds[win->cursor[1]],
                                       win->cursor[1], 2 );
                        if ( flags != 0 ) {
                            result |= 0x1000;
                        }
                    } else {
                        Btl_PickSkill( win, menuState->slot, menuListIds[win->cursor[1]],
                                       win->cursor[1], 1 );
                    }
                    break;
                case 1:
                    Btl_PickSkill( win, menuState->slot, menuListIds[win->cursor[1]],
                                   win->cursor[1], 0 );
                    break;
                case 2:
                    Btl_PickSkill( win, menuState->slot, menuListIds[win->cursor[1]],
                                   win->cursor[1], 2 );
                    break;
                }
                dualCastPicked = 0;
                D_800D2EAC = -1;
            } else {
                Snd_Play( 3 );
            }
            break;
        case CURSOR_CANCEL:
            if ( win->flags & 0x8000 ) {
                win->flags &= ~0x8000;
                result = WINR_CLOSE | WINR_OPEN | MENU_ITEM;
            } else if ( win->flags & 0x1000 ) {
                win->mode = 200;
                if ( skillTargetBits != 0 ) {
                    result = WINR_BACK;
                    win->panel.rect.x = 640;
                }
            } else {
                win->mode = 201;
                result = WINR_CLOSE;
            }
            dualCastPicked = 0;
            D_800D2EAC = -1;
            break;
        case CURSOR_NONE:
        case CURSOR_SCROLL:
        case CURSOR_PAGE:
        case CURSOR_NEXT:
        case CURSOR_PREV:
            break;
        }
        break;
    case 202:
        win->mode = 200;
        break;
    case 203:
        win->mode = 201;
        break;
    }
    if ( refresh ) {
        Menu_FillSkillList( win,
                            ( win->flags & 0x8000 ) ? Game_FindInParty( 0 ) - 1 : menuState->slot );
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) ) {
        texts = skillHelpTables[id];
        Menu_OpenHelp( menuListIds[cursor] != 0xFF ? texts[menuListIds[cursor]] : NULL, changed,
                       win->panel.rect.x, win->panel.rect.y + win->panel.rect.h - 32,
                       win->panel.rect.w, 32, PANELF_NO_SHADOW | PANELF_INSTANT );
    } else {
        Menu_CloseHelp();
    }
    cursorSounds |= CURSND_PICK;
    return result;
}

/*
================
Btl_SkillWinDraw

WINMSG_DRAW: draws the list with Menu_SkillWinDraw
================
*/
void Btl_SkillWinDraw( menuWindow_t *win, u_long *ot )
{
    Menu_SkillWinDraw( win, ot );
}

RECT btlSkillWinRects[2] = {
    { 0, 0, 240, 80 },
    { 0, 80, 240, 32 }
};

menuWindowHandler_t btlSkillWinHandlers[6] = {
    Menu_WinSetup,
    Btl_SkillWinOpen,
    Btl_SkillWinClose,
    Btl_SkillWinUpdate,
    Btl_SkillWinDraw,
    Menu_WinDrawPanels
};

/*
================
Btl_SkillWindow

battleMenuWindows[3]'s dispatcher: runs handler msg of btlSkillWinHandlers
================
*/
void Btl_SkillWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlSkillWinHandlers[msg]( win, arg2, arg3, btlSkillWinPanels, btlSkillWinRects, 2, 2 );
}
