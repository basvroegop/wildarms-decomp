// btl_auto.c -- the battle menu's Force window (battleMenuWindows[10]), the TMD converter for
// battle models, the monsters' AI (monsterAiFns) and the party's Auto Battle: the lists and
// helpers, Rudy's plans and most of Jack's (the rest in btl_auto_jack.c, Cecilia's in
// btl_auto_cecilia.c) (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x8586C of WILDARMS.EXE, formerly 858BC.c; the file name is invented (R7).

#define FUNC_8007EA84_UNPROTOTYPED  // Btl_ForceWinUpdate (R25, decision A)

#include "common.h"
#include "main/main.h"
#include <rand.h>
#include <libgs.h>

/* ===== Commons and this unit's .sdata ===== */

s16 partySize;                      /* .sbss commons: this unit reaches them through $gp */
tmdConv_t *tmdConv;

// this unit's .sdata: the party slots in the order Rudy and Jack look after them (Rudy shuffles
// his first two each time)
s16 rudyHealOrder[4] = { 2, 1, 0, 0 };
s16 jackHealOrder[4] = { 1, 2, 0, 0 };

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

/* ===== The TMD converter ===== */

/*
================
Btl_TmdConvBegin

Starts the conversion: the TMD's header and first object, the model data's header and block
table
================
*/
void Btl_TmdConvBegin( void )
{
    tmdConv_t *conv = tmdConv;

    conv->hdr = conv->tmd;
    conv->obj = (struct TMD_STRUCT *)( conv->tmd + 3 );
    conv->meshHdr = (btlMeshHeader_t *)conv->out;
    conv->blockCursor = (u_long *)( conv->out + 12 );
}

/*
================
Btl_TmdConvCount

Counts the TMD's primitives, vertices and normals, and sizes the block table: per object a
block count, one block per run of a primitive mode. R36: primHdr is set once per object here,
so the runs follow the mode of the object's first primitive (Btl_TmdConvPrims sets it per
primitive)
================
*/
void Btl_TmdConvCount( void )
{
    u_long  i;
    u_long  j;
    u_long  *count;
    u8      mode;

    tmdConv->primCount = 0;
    tmdConv->vertCount = 0;
    tmdConv->normCount = 0;
    for ( i = 0; i < tmdConv->hdr[2]; i++ ) {
        tmdConv->primCount += tmdConv->obj->primn;
        tmdConv->vertCount += tmdConv->obj->vern;
        tmdConv->normCount += tmdConv->obj->norn;
        tmdConv->obj++;
    }

    tmdConv->prim = (u8 *)tmdConv->obj;
    tmdConv->obj = (struct TMD_STRUCT *)( tmdConv->tmd + 3 );
    *tmdConv->blockCursor = tmdConv->hdr[2];
    tmdConv->blockCursor++;
    for ( i = 0; i < tmdConv->hdr[2]; i++ ) {
        tmdConv->primHdr = tmdConv->prim;
        count = tmdConv->blockCursor;
        *count = 0;
        tmdConv->blockCursor++;
        mode = 0xFF;
        for ( j = 0; j < tmdConv->obj->primn; j++ ) {
            if ( tmdConv->primHdr[3] != mode ) {
                ( *count )++;
                tmdConv->blockCursor++;
                mode = tmdConv->primHdr[3];
            }
            tmdConv->prim += 4;
            switch ( mode & 0xFC ) {
            case 0x20:
                tmdConv->prim += sizeof( tmdF3_t );
                break;
            case 0x24:
                tmdConv->prim += sizeof( tmdFT3_t );
                break;
            case 0x30:
                tmdConv->prim += sizeof( tmdG3_t );
                break;
            case 0x34:
                tmdConv->prim += sizeof( tmdGT3_t );
                break;
            }
        }
        tmdConv->obj++;
    }

    tmdConv->rec = (u8 *)tmdConv->blockCursor;
    tmdConv->prim = (u8 *)tmdConv->obj;
    tmdConv->obj = (struct TMD_STRUCT *)( tmdConv->tmd + 3 );
    tmdConv->blockCursor = (u_long *)( tmdConv->out + 12 );
    tmdConv->meshHdr->id = 0x42;
    tmdConv->meshHdr->recOffset = tmdConv->rec - tmdConv->out;
}

/*
================
Btl_TmdMoveTPage

tpage with its x (x & 0x3FF) / 64 and its y bit from y, each unless -1. R36: the y bit is
or-ed in as y & 0x100, not shifted down to bit 4 as getTPage does
================
*/
u16 Btl_TmdMoveTPage( u16 tpage, s16 x, s16 y )
{
    u16 ret;

    ret = tpage;
    if ( x != -1 ) {
        ret = ( tpage & 0xFFF0 ) | ( ( x & 0x3FF ) >> 6 );
    }
    if ( y != -1 ) {
        ret = ( ret & 0xFFEF ) | ( y & 0x100 );
    }
    return ret;
}

/*
================
Btl_TmdMoveClut

clut with its x (for a CLUT texture page, bits 0x180 of tpage) and its y moved to x, y as
getClut packs them, each unless -1
================
*/
u16 Btl_TmdMoveClut( u16 tpage, u16 clut, s16 x, s16 y )
{
    u16 ret;

    ret = clut;
    if ( ( tpage & 0x180 ) && x != -1 ) {
        ret = ( clut & 0xFFC0 ) | ( ( x >> 4 ) & 0x3F );
    }
    if ( y != -1 ) {
        ret = ( ret & 0x803F ) | ( y << 6 );
    }
    return ret;
}

/*
================
Btl_TmdConvF3

Writes a TMD flat triangle (mode 0x20) as a kind 0xC record: two POLY_F3 with GPU code code
and the offsets of its vertices
================
*/
void Btl_TmdConvF3( s32 code )
{
    tmdF3_t   *src = (tmdF3_t *)tmdConv->prim;
    btlMeshF3_t         *rec = (btlMeshF3_t *)tmdConv->rec;

    rec->poly[0].tag = 4 << 24;
    rec->poly[0].code = code;
    rec->poly[1].tag = 4 << 24;
    rec->poly[1].code = code;
    setRGB0( &rec->poly[0], src->r0, src->g0, src->b0 );
    setRGB0( &rec->poly[1], src->r0, src->g0, src->b0 );
    rec->vertOffsets[0] = tmdConv->objVerts + src->v0 * 8;
    rec->vertOffsets[1] = tmdConv->objVerts + src->v1 * 8;
    rec->vertOffsets[2] = tmdConv->objVerts + src->v2 * 8;
    tmdConv->prim += sizeof( tmdF3_t );
    tmdConv->rec += sizeof( btlMeshF3_t );
}

/*
================
Btl_TmdConvFT3

Writes a TMD flat textured triangle (mode 0x24) as a kind 0x8 record: two POLY_FT3 with GPU
code code, grey, with the texture page and CLUT of Btl_TmdMoveTPage and Btl_TmdMoveClut. R36: it
leaves the record's vertex offsets unwritten
================
*/
void Btl_TmdConvFT3( s32 code )
{
    tmdFT3_t  *src = (tmdFT3_t *)tmdConv->prim;
    btlMeshFT3_t        *rec = (btlMeshFT3_t *)tmdConv->rec;
    u16                 tpage;
    u16                 clut;

    rec->poly[0].tag = 7 << 24;
    rec->poly[0].code = code;
    rec->poly[1].tag = 7 << 24;
    rec->poly[1].code = code;
    tpage = Btl_TmdMoveTPage( src->tpage, tmdConv->tpageX, tmdConv->tpageY );
    clut = Btl_TmdMoveClut( src->tpage, src->clut, tmdConv->clutX, tmdConv->clutY );
    rec->poly[0].tpage = tpage;
    rec->poly[1].tpage = tpage;
    rec->poly[0].clut = clut;
    rec->poly[1].clut = clut;
    setUV3( &rec->poly[0], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setUV3( &rec->poly[1], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setRGB0( &rec->poly[0], 0x80, 0x80, 0x80 );
    setRGB0( &rec->poly[1], 0x80, 0x80, 0x80 );
    tmdConv->prim += sizeof( tmdFT3_t );
    tmdConv->rec += sizeof( btlMeshFT3_t );
}

/*
================
Btl_TmdConvG3

Writes a TMD gouraud triangle (mode 0x30) as a kind 0xE record: two POLY_G3 with GPU code code
and the offsets of its vertices
================
*/
void Btl_TmdConvG3( s32 code )
{
    tmdG3_t   *src = (tmdG3_t *)tmdConv->prim;
    btlMeshG3_t         *rec = (btlMeshG3_t *)tmdConv->rec;

    rec->poly[0].tag = 6 << 24;
    rec->poly[0].code = code;
    rec->poly[1].tag = 6 << 24;
    rec->poly[1].code = code;
    setRGB0( &rec->poly[0], src->r0, src->g0, src->b0 );
    setRGB1( &rec->poly[0], src->r1, src->g1, src->b1 );
    setRGB2( &rec->poly[0], src->r2, src->g2, src->b2 );
    setRGB0( &rec->poly[1], src->r0, src->g0, src->b0 );
    setRGB1( &rec->poly[1], src->r1, src->g1, src->b1 );
    setRGB2( &rec->poly[1], src->r2, src->g2, src->b2 );
    rec->vertOffsets[0] = tmdConv->objVerts + src->v0 * 8;
    rec->vertOffsets[1] = tmdConv->objVerts + src->v1 * 8;
    rec->vertOffsets[2] = tmdConv->objVerts + src->v2 * 8;
    tmdConv->prim += sizeof( tmdG3_t );
    tmdConv->rec += sizeof( btlMeshG3_t );
}

/*
================
Btl_TmdConvGT3

Writes a TMD gouraud textured triangle (mode 0x34) as a kind 0xA record: two POLY_GT3 with GPU
code code, grey, with the texture page and CLUT of Btl_TmdMoveTPage and Btl_TmdMoveClut, and the
offsets of its vertices
================
*/
void Btl_TmdConvGT3( s32 code )
{
    tmdGT3_t  *src = (tmdGT3_t *)tmdConv->prim;
    btlMeshGT3_t        *rec = (btlMeshGT3_t *)tmdConv->rec;
    u16                 tpage;
    u16                 clut;

    rec->poly[0].tag = 9 << 24;
    rec->poly[0].code = code;
    rec->poly[1].tag = 9 << 24;
    rec->poly[1].code = code;
    tpage = Btl_TmdMoveTPage( src->tpage, tmdConv->tpageX, tmdConv->tpageY );
    clut = Btl_TmdMoveClut( src->tpage, src->clut, tmdConv->clutX, tmdConv->clutY );
    rec->poly[0].tpage = tpage;
    rec->poly[1].tpage = tpage;
    rec->poly[0].clut = clut;
    rec->poly[1].clut = clut;
    setUV3( &rec->poly[0], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setUV3( &rec->poly[1], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setRGB0( &rec->poly[0], 0x80, 0x80, 0x80 );
    setRGB1( &rec->poly[0], 0x80, 0x80, 0x80 );
    setRGB2( &rec->poly[0], 0x80, 0x80, 0x80 );
    setRGB0( &rec->poly[1], 0x80, 0x80, 0x80 );
    setRGB1( &rec->poly[1], 0x80, 0x80, 0x80 );
    setRGB2( &rec->poly[1], 0x80, 0x80, 0x80 );
    rec->vertOffsets[0] = tmdConv->objVerts + src->v0 * 8;
    rec->vertOffsets[1] = tmdConv->objVerts + src->v1 * 8;
    rec->vertOffsets[2] = tmdConv->objVerts + src->v2 * 8;
    tmdConv->prim += sizeof( tmdGT3_t );
    tmdConv->rec += sizeof( btlMeshGT3_t );
}

/*
================
Btl_TmdConvPrims

Writes the TMD's primitives as records: per object and per run of a primitive mode a block
(its header, then its records), with the blocks' offsets in the block table
================
*/
void Btl_TmdConvPrims( void )
{
    u_long  i;
    u_long  j;
    s32     mode;

    tmdConv->objVerts = 0;
    *tmdConv->blockCursor = tmdConv->hdr[2];
    tmdConv->blockCursor++;
    for ( i = 0; i < tmdConv->hdr[2]; i++ ) {
        mode = 0xFF;
        tmdConv->blockCursor++;
        for ( j = 0; j < tmdConv->obj->primn; j++ ) {
            tmdConv->primHdr = tmdConv->prim;
            if ( tmdConv->primHdr[3] != mode ) {
                *tmdConv->blockCursor = tmdConv->rec - tmdConv->out;
                tmdConv->blockCursor++;
                mode = tmdConv->primHdr[3];
                tmdConv->block = (btlMeshBlock_t *)tmdConv->rec;
                tmdConv->block->count = 0;
                tmdConv->rec += sizeof( btlMeshBlock_t );
            }
            tmdConv->prim += 4;
            switch ( mode & 0xFC ) {
            case 0x20:
                tmdConv->block->kind = 0xC;
                Btl_TmdConvF3( mode );
                break;
            case 0x24:
                tmdConv->block->kind = 0x8;
                Btl_TmdConvFT3( mode );
                break;
            case 0x30:
                tmdConv->block->kind = 0xE;
                Btl_TmdConvG3( mode );
                break;
            case 0x34:
                tmdConv->block->kind = 0xA;
                Btl_TmdConvGT3( mode );
                break;
            }
            tmdConv->block->count++;
        }
        tmdConv->objVerts += tmdConv->obj->vern * 8;
        tmdConv->obj++;
    }
}

/*
================
Btl_ConvertTmd

Converts the TMD tmd into model data at out, with the work area conv; the texture page and
CLUT positions override the TMD's unless -1. Sets *normals to the TMD's normals (after its
vertices), or NULL. Returns the end of the records, rounded up. R36: the rounding adds
(4 - end % 4) * 4, not 4 - end % 4
================
*/
s32 Btl_ConvertTmd( u8 **normals, u_long *tmd, u8 *out, tmdConv_t *conv, s16 tpx, s16 tpy,
                   s16 clutx, s16 cluty )
{
    s32 end;

    tmdConv = conv;
    conv->tmd = tmd;
    conv->out = out;
    conv->tpageX = tpx;
    conv->tpageY = tpy;
    conv->clutX = clutx;
    conv->clutY = cluty;
    Btl_TmdConvBegin();
    Btl_TmdConvCount();
    Btl_TmdConvPrims();
    tmdConv->meshHdr->vertOffset = tmdConv->prim - tmdConv->out;
    tmdConv->prim += tmdConv->vertCount * 8;
    if ( tmdConv->normCount == 0 ) {
        *normals = NULL;
    } else {
        *normals = tmdConv->prim;
    }
    end = (s32)tmdConv->rec;
    if ( !( end & 3 ) ) {
        return end;
    }
    return end + ( 4 - end % 4 ) * 4;
}

/* ===== The monsters' AI ===== */

/*
================
Btl_CanPaySpell

1 when the unit's mp covers spell id's cost (spellDefs[id].cost)
================
*/
s32 Btl_CanPaySpell( btlUnit_t *unit, s32 id )
{
    return unit->mp - spellDefs[id].cost >= 0;
}

/*
================
Btl_PickMonsterSkill

A monster's default command: with the chance aiRunRates[0] in 100 CMD_RUN_AWAY (with the chance
aiRunRates[1]) or CMD_RESTLESS; else the skill forcedEnemySkill when it is set; else one of its
eight skills by a roll weighted with aiSkillRates, a spell only when the unit can pay for it; an
empty skill (0xFF) or the last one is a plain attack (CMD_ENEMY_ATTACK)
================
*/
void Btl_PickMonsterSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 i;
    s32 sum;
    s32 id;
    u8  roll;

    if ( Btl_Chance( 100, aiRunRates[0] ) ) {
        if ( Btl_Chance( 100, aiRunRates[1] ) ) {
            unit->cmd->kind = CMD_RUN_AWAY;
        } else {
            unit->cmd->kind = CMD_RESTLESS;
        }
        unit->cmd->action = 0;
        unit->cmd->entry = 0xFF;
        return;
    }
    if ( forcedEnemySkill >= 0 ) {
        unit->cmd->kind = Btl_IsEnemySkillSpell( forcedEnemySkill ) ? CMD_ENEMY_SPELL
                                                                    : CMD_ENEMY_SKILL;
        unit->cmd->action = forcedEnemySkill;
        for ( i = 0; i < 8; i++ ) {
            if ( unit->def->skills[i] == forcedEnemySkill ) {
                unit->cmd->entry = i;
                return;
            }
        }
    }
    sum = 0;
    roll = rand() % 100 + 1;
    for ( i = 0; i < 8; i++ ) {
        if ( aiSkillRates[i] == 0 ) {
            continue;
        }
        id = unit->def->skills[i];
        sum += aiSkillRates[i];
        if ( id == 0xFF || i == 7 ) {
            unit->cmd->kind = CMD_ENEMY_ATTACK;
            unit->cmd->action = 0;
            unit->cmd->entry = i;
            if ( unit->chr != NULL || unit->def->animFrames[0][5] == 0 ) {
                battleMenuRing.sound = -1;
            }
            return;
        }
        if ( sum < roll ) {
            continue;
        }
        if ( Btl_IsEnemySkillSpell( id ) ) {
            if ( !Btl_CanPaySpell( unit, id ) ) {
                continue;
            }
            unit->cmd->kind = CMD_ENEMY_SPELL;
        } else {
            unit->cmd->kind = CMD_ENEMY_SKILL;
        }
        unit->cmd->action = unit->def->skills[i];
        unit->cmd->entry = i;
        return;
    }
}

/*
================
Btl_LoadMonsterAi

Copies the monster's skill weights (skillRates) and run chances (runRates) to aiSkillRates and
aiRunRates, where the AI handlers change them for this turn
================
*/
void Btl_LoadMonsterAi( btlUnit_t *unit )
{
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        aiSkillRates[i] = unit->def->skillRates[i];
    }
    for ( i = 0; i < 2; i++ ) {
        aiRunRates[i] = unit->def->runRates[i];
    }
}

/*
================
Btl_PartyOutlevels

1 when the highest level in the party, plus 1, is at least by above ownLevel
================
*/
s32 Btl_PartyOutlevels( u8 ownLevel, u8 by )
{
    u8  level;
    s32 i;
    s32 id;

    level = 0;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        if ( id != -1 && level < gameState.chars[id].level ) {
            level = gameState.chars[id].level;
        }
    }
    level++;
    return level - ownLevel >= by;
}

/*
================
Btl_TryMonsterSkill

With the chance chance in 100, gives the monster's command its skill slot: CMD_ENEMY_SKILL, or
CMD_ENEMY_SPELL when the skill is a spell (Btl_IsEnemySkillSpell) and the unit can pay for it. 1
when it did
================
*/
s32 Btl_TryMonsterSkill( btlUnit_t *unit, s32 slot, s32 chance )
{
    s32 ok;
    s32 id;

    ok = 0;
    id = unit->def->skills[slot];
    if ( Btl_Chance( 100, chance ) ) {
        if ( Btl_IsEnemySkillSpell( id ) ) {
            if ( Btl_CanPaySpell( unit, id ) ) {
                ok = 1;
                unit->cmd->kind = CMD_ENEMY_SPELL;
            }
        } else {
            ok = 1;
            unit->cmd->kind = CMD_ENEMY_SKILL;
        }
        if ( ok ) {
            unit->cmd->action = id;
            unit->cmd->entry = slot;
        }
    }
    return ok;
}

/*
================
Btl_AiNone

monsterAiFns 0: no AI, the default pick (Btl_PickMonsterSkill)
================
*/
s32 Btl_AiNone( btlCtx_t *ctx, btlUnit_t *unit )
{
    return 0;
}

/*
================
Btl_AiFleeOutleveled

monsterAiFns 1: when the party is 10 levels above the monster, it runs away half the time (and
then flees in three of four)
================
*/
s32 Btl_AiFleeOutleveled( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( Btl_PartyOutlevels( unit->def->level, 10 ) ) {
        aiRunRates[0] = 50;
        aiRunRates[1] = 75;
    }
    return 0;
}

/*
================
Btl_AiSkillOutleveled

monsterAiFns 2: when the party is 2 levels above the monster, its first skill half the time
================
*/
s32 Btl_AiSkillOutleveled( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( Btl_PartyOutlevels( unit->def->level, 2 ) ) {
        ok = Btl_TryMonsterSkill( unit, 0, 50 );
    }
    return ok;
}

/*
================
Btl_AiTargetWeakest

monsterAiFns 3: aims the default pick at the party: shuffles the members, sorts them by hp
(lowest first) and takes the first that stands (Btl_IsStandingAt), from the weakest three times in
four, else from the second (always from the weakest when there is one)
================
*/
s32 Btl_AiTargetWeakest( btlCtx_t *ctx, btlUnit_t *unit )
{
    s16 ids[4];
    s32 ret;
    s32 n;
    s32 i;
    s32 j;

    ret = 0;
    n = 0;
    for ( i = 0; i < partySize; i++ ) {
        if ( partyList.ids[i] != -1 ) {
            ids[n++] = partyList.ids[i];
        }
    }
    if ( n != 1 ) {
        for ( i = 0; i < 10; i++ ) {
            Btl_SwapShorts( &ids[rand() % n], &ids[rand() % n] );
        }
        for ( i = 0; i < n; i++ ) {
            for ( j = i + 1; j < n; j++ ) {
                if ( gameState.chars[ids[i]].hp > gameState.chars[ids[j]].hp ) {
                    Btl_SwapShorts( &ids[i], &ids[j] );
                }
            }
        }
    }
    // RULE-EXCEPTION: R30, retail holds the first index in the register of j ($s0, which a
    // separate local does not get) before copying it into i, so j holds it
    if ( Btl_Chance( 100, 75 ) || n == 1 ) {
        j = 0;
    } else {
        j = 1;
    }
    for ( i = j; i < n; i++ ) {
        if ( Btl_IsStandingAt( ctx, GROUP_PARTY, ids[i] ) ) {
            unit->cmd->targetSlot = ids[i];
            unit->cmd->arg |= 1;
            break;
        }
    }
    return ret;
}

/*
================
Btl_AiFleeLate

monsterAiFns 4: from round 3 on, it runs away in four of five turns (and then always flees)
================
*/
s32 Btl_AiFleeLate( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( ctx->rounds >= 3 ) {
        aiRunRates[0] = 80;
        aiRunRates[1] = 100;
    }
    return 0;
}

/*
================
Btl_AiHalfHpSkill

monsterAiFns 5: at half its hp or less, its first skill in four of five turns, else an attack
================
*/
s32 Btl_AiHalfHpSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->maxHp / 2 >= unit->hp ) {
        if ( !Btl_TryMonsterSkill( unit, 0, 80 ) ) {
            unit->cmd->kind = CMD_ENEMY_ATTACK;
            unit->cmd->action = 0;
            if ( unit->chr != NULL || unit->def->animFrames[0][5] == 0 ) {
                battleMenuRing.sound = -1;
            }
        }
        ok = 1;
    }
    return ok;
}

/*
================
Btl_AiFullOrLowHpSkill

monsterAiFns 6: its first skill always at full hp, and in three of four turns at a fifth of it
or less
================
*/
s32 Btl_AiFullOrLowHpSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->hp == unit->maxHp ) {
        ok = Btl_TryMonsterSkill( unit, 0, 100 );
    } else if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        ok = Btl_TryMonsterSkill( unit, 0, 75 );
    }
    return ok;
}

/*
================
Btl_AiLowHpBoostSkill

monsterAiFns 7: the weight of its first skill grows by 25 at half its hp and by 25 more at a
fifth
================
*/
s32 Btl_AiLowHpBoostSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->maxHp / 2 >= unit->hp ) {
        aiSkillRates[0] += 25;
    }
    if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        aiSkillRates[0] += 25;
    }
    return 0;
}

/*
================
Btl_AiLowHpSkill

monsterAiFns 8: its first skill at a fifth of its hp or less
================
*/
s32 Btl_AiLowHpSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        ok = Btl_TryMonsterSkill( unit, 0, 100 );
    }
    return ok;
}

/*
================
Btl_AiAmbushSkill

monsterAiFns 9: its first skill in three of four turns of a battle that ambushed the party
(BTLF_SURPRISE without BTLF_FIRST)
================
*/
s32 Btl_AiAmbushSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( ( ctx->flags & BTLF_SURPRISE_MASK ) == BTLF_SURPRISE ) {
        ok = Btl_TryMonsterSkill( unit, 0, 75 );
    }
    return ok;
}

// the monsters' AI handlers, by btlMonster_t ai: an early pick or a change of the weights
// for this turn; nonzero when the handler picked the command
monsterAiFn_t monsterAiFns[10] = {
    Btl_AiNone,
    Btl_AiFleeOutleveled,
    Btl_AiSkillOutleveled,
    Btl_AiTargetWeakest,
    Btl_AiFleeLate,
    Btl_AiHalfHpSkill,
    Btl_AiFullOrLowHpSkill,
    Btl_AiLowHpBoostSkill,
    Btl_AiLowHpSkill,
    Btl_AiAmbushSkill
};

/*
================
Btl_RunMonsterAi

Picks a monster's command: resets the AI (Btl_LoadMonsterAi), runs its kind's handler
(monsterAiFns by def->ai), and when that picks none, Btl_PickMonsterSkill
================
*/
void Btl_RunMonsterAi( btlCtx_t *ctx, btlUnit_t *unit )
{
    unit->cmd->arg = 0;
    Btl_LoadMonsterAi( unit );
    if ( !monsterAiFns[unit->def->ai]( ctx, unit ) ) {
        Btl_PickMonsterSkill( ctx, unit );
    }
}

/*
================
Btl_TargetMonsterCmdSlot

Picks the target slot of the monster's command unless it has one (arg bit 0x1): in the party,
the member Btl_FindBadOmen names or the first of the shuffled party that stands
(Btl_IsStandingAt); in the current group, half the time the current slot; else a random unit of
the group
================
*/
void Btl_TargetMonsterCmdSlot( btlCtx_t *ctx, btlUnit_t *unit )
{
    s16 ids[4];
    s32 group;
    s32 id;
    s32 i;
    s32 slot;

    if ( unit->cmd->arg & 1 ) {
        return;
    }
    if ( unit->cmd->targetGroup == GROUP_PARTY ) {
        id = Btl_FindBadOmen( ctx );
        if ( id != -1 && Btl_IsStandingAt( ctx, GROUP_PARTY, id ) ) {
            unit->cmd->targetSlot = id;
            return;
        }
        for ( i = 0; i < partySize; i++ ) {
            ids[i] = partyList.ids[i];
        }
        for ( i = 0; i < 10; i++ ) {
            Btl_SwapShorts( &ids[rand() % partySize], &ids[rand() % partySize] );
        }
        for ( i = 0; i < partySize; i++ ) {
            id = ids[i];
            if ( Btl_IsStandingAt( ctx, GROUP_PARTY, id ) ) {
                unit->cmd->targetSlot = id;
                return;
            }
        }
        return;
    }
    group = unit->cmd->targetGroup;
    if ( group == ctx->group && Btl_Chance( 100, 50 ) ) {
        slot = ctx->slot;
    } else {
        // RULE-EXCEPTION: R30, retail keeps the random list position and the slot it holds in
        // one register ($v1; a second local takes $a0)
        slot = ctx->groups.group[group].count != 0 ? rand() % ctx->groups.group[group].count : 0;
        slot = ctx->groups.group[group].ids[slot];
    }
    unit->cmd->targetSlot = slot;
}

/*
================
Btl_TargetMonsterCmd

Picks the target group of the monster's command by the target bits of its action
(Game_GetSpellTarget for a spell, Btl_GetEnemySkillTarget for a skill): the party, the unit's own
side (-1), or half the time the current group and else a random one of ctx->groups.ids; then its
slot (Btl_TargetMonsterCmdSlot), or -1 for the whole group. R36: an implicit-int definition that
falls off its end, as retail does: it keeps $v0 live at the exits (the switch's default branch
leaves its delay slot empty), so it is written s32 with no return value
================
*/
s32 Btl_TargetMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 bits;
    s32 group;

    switch ( unit->cmd->kind ) {
    case CMD_ENEMY_ATTACK:
        unit->cmd->targetGroup = GROUP_PARTY;
        Btl_TargetMonsterCmdSlot( ctx, unit );
        break;
    case CMD_ENEMY_SPELL:
        bits = Game_GetSpellTarget( unit->cmd->action );
        if ( bits & TARGETS_FOES ) {
            unit->cmd->targetGroup = GROUP_PARTY;
        } else if ( bits & TARGETS_ALLIES ) {
            if ( Btl_Chance( 100, 50 ) ) {
                group = ctx->group;
            } else {
                // RULE-EXCEPTION: R30, as Btl_TargetMonsterCmdSlot: one register for the list
                // position and the group it holds
                group = ctx->groups.count != 0 ? rand() % ctx->groups.count : 0;
                group = ctx->groups.ids[group];
            }
            unit->cmd->targetGroup = group;
        }
        if ( bits & TARGETS_MANY ) {
            unit->cmd->targetSlot = -1;
        } else {
            Btl_TargetMonsterCmdSlot( ctx, unit );
        }
        break;
    case CMD_ENEMY_SKILL:
        bits = Btl_GetEnemySkillTarget( unit->cmd->action );
        if ( bits & TARGET_ENEMIES ) {
            unit->cmd->targetGroup = -1;
        } else if ( bits & ( TARGET_ENEMY | TARGET_GROUP ) ) {
            if ( Btl_Chance( 100, 50 ) ) {
                group = ctx->group;
            } else {
                group = ctx->groups.count != 0 ? rand() % ctx->groups.count : 0;
                group = ctx->groups.ids[group];
            }
            unit->cmd->targetGroup = group;
        } else if ( bits & TARGETS_ALLIES ) {
            unit->cmd->targetGroup = GROUP_PARTY;
        }
        if ( bits & TARGETS_MANY ) {
            unit->cmd->targetSlot = -1;
        } else {
            Btl_TargetMonsterCmdSlot( ctx, unit );
        }
        break;
    }
}

/* ===== Auto Battle: the lists ===== */

// Rudy's ARMs in the order he tries them (armNames): Arch Smash, Bazooka, Prism Ray, Rocket
// Launcher, Wild Bunch, Phaser, Twin Orbs, Hand Cannon
u8 autoArmOrder[] = { 7, 4, 1, 2, 6, 5, 3, 0, 0xFF };

/*
================
Btl_ListAutoArms

Lists in menuListIds (bullets in menuListCounts) Rudy's ARMs (gameState.arms) that have bullets and
whose target bits (armDef_t.targets, TARGET_*) match mask, in the order of autoArmOrder, ARMs of a
kind by their attack (Game_GetArmAttack, menu_shop), highest first; returns how many
================
*/
s32 Btl_ListAutoArms( s32 mask )
{
    s32 n;
    s32 k;
    s32 i;
    s32 j;
    s32 value;
    u8  id;

    n = 0;
    for ( k = 0; autoArmOrder[k] != 0xFF; k++ ) {
        for ( i = 0; i < 8; i++ ) {
            id = gameState.arms[i].id;
            if ( id == 0xFF || id != autoArmOrder[k] ) {
                continue;
            }
            menuListIds[n] = id;
            menuListCounts[n] = gameState.arms[i].bullets;
            if ( menuListCounts[n] == 0 || !( armDefs[menuListIds[n]].targets & mask ) ) {
                continue;
            }
            // RULE-EXCEPTION: R25, undeclared: retail uses the s16 result unextended (menu_shop.h)
            value = Game_GetArmAttack( i );
            for ( j = n; j > 0; j-- ) {
                if ( Game_GetArmAttack( Btl_FindAutoArm( menuListIds[j - 1] ) ) >= value ) {
                    break;
                }
                menuListIds[j] = menuListIds[j - 1];
                menuListCounts[j] = menuListCounts[j - 1];
            }
            menuListIds[j] = gameState.arms[i].id;
            menuListCounts[j] = gameState.arms[i].bullets;
            n++;
        }
    }
    return n;
}

/*
================
Btl_FindAutoArm

The last slot of Rudy's ARMs (gameState.arms) that holds ARM id with bullets left; -1 for none
================
*/
s32 Btl_FindAutoArm( s32 id )
{
    s32 i;
    s32 slot;

    slot = -1;
    for ( i = 0; i < 8; i++ ) {
        if ( gameState.arms[i].id == id && gameState.arms[i].bullets != 0 ) {
            slot = i;
        }
    }
    return slot;
}

// Jack's Fast Draws in the order he tries them: two columns of kinds (fastDrawNames; one picked at
// random), and the target bits the row serves (4 one unit, 1 a group, 2 every group, 0x10 a heal)
u8 autoFastDrawOrder[][3] = {
    { 13, 13, 0x02 },
    { 6, 6, 0x02 },
    { 14, 14, 0x02 },
    { 9, 9, 0x01 },
    { 1, 1, 0x01 },
    { 6, 6, 0x01 },
    { 11, 11, 0x01 },
    { 15, 10, 0x04 },
    { 10, 15, 0x04 },
    { 12, 12, 0x04 },
    { 2, 2, 0x04 },
    { 6, 6, 0x04 },
    { 7, 7, 0x04 },
    { 0, 0, 0x04 },
    { 3, 3, 0x04 },
    { 8, 8, 0x04 },
    { 5, 5, 0x04 },
    { 4, 4, 0x10 },
    { 0xFF, 0xFF, 0x00 }
};

INCLUDE_ASM("asm/main/nonmatchings/btl_auto", Btl_ListAutoFastDraws);
#ifdef NON_MATCHING
/*
================
Btl_ListAutoFastDraws

Lists in menuListIds (costs in menuListCounts) Jack's Fast Draws (gameState.fastDraws) that he can
pay for, in the order of a random column of autoFastDrawOrder, the rows whose target bits match
mask; returns how many. None with his flag 0x20

NON_MATCHING: one difference: retail masks id with 0xFF again (andi) before the 0xFF and 0xF
tests, so id is an unpromoted QImode value there; a u8 local, an s32 local with (u8) casts and
an assignment in the condition all lose the andi. Exact only when id comes from an inline
function returning u8 (a probe); no evidence of such a helper, so open
Decision W lane (2026-12-12): EU does not confirm the helper. Under cdk the u8 helper, this draft
and plain field reads (no id local) are all 9 words off EU (r0.83): EU loads fastDraws[i].id a
second time after the 0xFF test (lbu v0, then lbu a0), which none of the three gives. Stays parked
Lane 107: this draft (the test reads the field, id = the field again in the condition, s32 id, no
helper) is EU exact under cdk; US (2.7.2) lacks only retail's redundant andi 0xFF before the 0xFF
test (one word). US's andi needs the value in a QImode pseudo first: a u8 inline helper gives it in
any placement (US exact), but every u8-helper form is 6 or 9 words off EU, and every EU-exact form
(helper returning u16/s16/s32, or a 16/32-bit id) loses the andi in US. Tried: u8/s8/u16/s16/s32/u32
id, the test, the id or both through the helper, id before the test, continue: no form exact in
both. Perhaps US's source differed here (EU is the later build); W does not apply
================
*/
s32 Btl_ListAutoFastDraws( s32 mask )
{
    s32 n;
    s32 col;
    s32 row;
    s32 i;
    s32 id;

    if ( gameState.chars[CHAR_JACK].states & 0x20 ) {
        return 0;
    }
    col = rand() & 1;
    n = 0;
    for ( row = 0; autoFastDrawOrder[row][col] != 0xFF; row++ ) {
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id != 0xFF
                 && ( ( id = gameState.fastDraws[i].id ) & 0xF ) == autoFastDrawOrder[row][col] ) {
                menuListIds[n] = id;
                menuListCounts[n] = gameState.fastDraws[i].cost;
                if ( menuListCounts[n] <= gameState.chars[CHAR_JACK].mp
                     && ( autoFastDrawOrder[row][2] & mask ) ) {
                    n++;
                }
            }
        }
    }
    return n;
}
#endif

/*
================
Btl_FindAutoFastDraw

The last slot of Jack's Fast Draws (gameState.fastDraws) that holds kind id (low four bits) at
a cost within his mp; -1 for none
================
*/
s32 Btl_FindAutoFastDraw( s32 id )
{
    s32 slot;
    s32 i;

    slot = -1;
    for ( i = 0; i < 16; i++ ) {
        if ( gameState.fastDraws[i].id != 0xFF
             && ( gameState.fastDraws[i].id & 0xF ) == id % 16
             && gameState.fastDraws[i].cost <= gameState.chars[CHAR_JACK].mp ) {
            slot = i;
        }
    }
    return slot;
}

// Cecilia's spells in the order she tries them (spellNames), four columns (one picked at random)
u8 autoSpellOrder[][4] = {
    { 0x3D, 0x39, 0x3D, 0x39 },
    { 0x39, 0x3D, 0x39, 0x3D },
    { 0x3F, 0x3A, 0x35, 0x30 },
    { 0x3A, 0x35, 0x30, 0x3F },
    { 0x35, 0x30, 0x3F, 0x3A },
    { 0x30, 0x3F, 0x3A, 0x35 },
    { 0x1D, 0x19, 0x1D, 0x19 },
    { 0x19, 0x1D, 0x19, 0x1D },
    { 0x38, 0x38, 0x38, 0x38 },
    { 0x3B, 0x31, 0x3B, 0x31 },
    { 0x31, 0x3B, 0x31, 0x3B },
    { 0x1F, 0x1A, 0x15, 0x10 },
    { 0x1A, 0x15, 0x10, 0x1F },
    { 0x15, 0x10, 0x1F, 0x1A },
    { 0x10, 0x1F, 0x1A, 0x15 },
    { 0x1C, 0x1C, 0x1C, 0x1C },
    { 0x3E, 0x3E, 0x3E, 0x3E },
    { 0xFF, 0xFF, 0xFF, 0xFF }
};

// more spell ids in the shape of an autoSpellOrder column; nothing reads it
u8 D_800CA5E8[] = {
    0x3C, 0x37, 0x36, 0x34, 0x33, 0x32, 0x1E, 0x1B, 0x18, 0x17, 0x16, 0x14, 0x13, 0x12, 0x11, 0xFF
};

/*
================
Btl_ListAutoSpells

Lists in menuListIds (costs in menuListCounts) Cecilia's spells (gameState.spells) that she can pay
for and whose target bits (spellDef_t.targets) match mask, in the order of a random column of
autoSpellOrder; returns how many. None under "Reserve" or with her flag 0x20
================
*/
s32 Btl_ListAutoSpells( s32 mask )
{
    s32 n;
    s32 col;
    s32 row;
    s32 i;
    u8  id;

    if ( gameState.chars[CHAR_CECILIA].autoBattle - 1 == 4
         || ( gameState.chars[CHAR_CECILIA].states & 0x20 ) ) {
        return 0;
    }
    col = rand() & 3;
    n = 0;
    for ( row = 0; autoSpellOrder[row][col] != 0xFF; row++ ) {
        for ( i = 0; i < 64; i++ ) {
            id = gameState.spells[i];
            if ( id != 0xFF && id == autoSpellOrder[row][col] ) {
                menuListIds[n] = id;
                menuListCounts[n] = spellDefs[gameState.spells[i]].cost;
                if ( menuListCounts[n] <= gameState.chars[CHAR_CECILIA].mp
                     && ( spellDefs[menuListIds[n]].targets & mask ) ) {
                    n++;
                }
            }
        }
    }
    return n;
}

/*
================
Btl_FindAutoSpell

The last slot of Cecilia's spells (gameState.spells) that holds spell id at a cost
(spellDefs[id].cost) within her mp; -1 for none, and under "Reserve" or with her flag 0x20
================
*/
s32 Btl_FindAutoSpell( s32 id )
{
    s32 slot;
    s32 i;

    slot = -1;
    if ( gameState.chars[CHAR_CECILIA].autoBattle - 1 == 4
         || ( gameState.chars[CHAR_CECILIA].states & 0x20 ) ) {
        return -1;
    }
    for ( i = 0; i < 64; i++ ) {
        if ( gameState.spells[i] == id
             && spellDefs[gameState.spells[i]].cost <= gameState.chars[CHAR_CECILIA].mp ) {
            slot = i;
        }
    }
    return slot;
}

/*
================
Btl_GetRuneIndex

The unit's Guardian rune (equip[EQUIP_RUNE]) as a rune index, less ITEM_FIRST_RUNE; -1 for none
and for the Castle, Life and Love runes, and for the Death rune while Btl_CountInstantUnits holds
================
*/
s32 Btl_GetRuneIndex( btlUnit_t *unit )
{
    s32 ret;

    ret = -1;
    switch ( unit->chr->equip[EQUIP_RUNE] ) {
    case -1:
    case ITEM_CASTLE_RUNE:
    case ITEM_LIFE_RUNE:
    case ITEM_LOVE_RUNE:
        break;
    case ITEM_DEATH_RUNE:
        if ( Btl_CountInstantUnits( btlCtx ) ) {
            break;
        }
        // fall through
    default:
        ret = unit->chr->equip[EQUIP_RUNE] - ITEM_FIRST_RUNE;
        break;
    }
    return ret;
}

/*
================
Btl_FindAutoItem

Copies the item lists gameState.items and itemCounts to menuListIds and menuListCounts, and returns
the last slot that holds item id with a count, or -1 (also when Btl_GetItemCountLeft has none
left for it)
================
*/
s32 Btl_FindAutoItem( s32 id )
{
    s32 slot;
    s32 i;

    slot = -1;
    for ( i = 0; i < 0x100; i++ ) {
        menuListIds[i] = gameState.items[i];
        menuListCounts[i] = gameState.itemCounts[i];
        if ( menuListIds[i] == id && menuListCounts[i] != 0 ) {
            slot = i;
        }
    }
    if ( slot >= 0 && Btl_GetItemCountLeft( slot ) <= 0 ) {
        slot = -1;
    }
    return slot;
}

/* ===== Auto Battle: Forces, items and runes ===== */

/*
================
Btl_GetAutoForce

Force level when the unit's forceLevel reaches it and the member knows it (bit level - 1 of
known, its forceRecord_t), else 0
================
*/
s32 Btl_GetAutoForce( btlUnit_t *unit, s32 known, s32 level )
{
    s32 ret;

    ret = 0;
    if ( unit->forceLevel >= level ) {
        ret = ( known >> ( level - 1 ) ) & 1 ? level : 0;
    }
    return ret;
}

/*
================
Btl_AutoUseItem

Has member's command which use item on the unit at group, id when the party has one
(Btl_FindAutoItem); 1 when it does
================
*/
s32 Btl_AutoUseItem( btlCtx_t *ctx, s32 member, s32 which, s32 group, s32 id, s32 item )
{
    s32 ok;
    s32 slot;

    ok = 0;
    slot = Btl_FindAutoItem( item );
    if ( slot >= 0 ) {
        Btl_SetItemCmd( ctx, member, which, group, id, item, slot, 0 );
        ok = 1;
    }
    return ok;
}

/*
================
Btl_AutoHealBerry

Unless ret is set: a Potion Berry on target when it misses 1000 hp or more, else a Heal Berry
================
*/
s32 Btl_AutoHealBerry( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( ret == 0 ) {
        if ( target->maxHp - target->hp >= 1000
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_POTION_BERRY ) ) {
            ret = 1;
        }
        if ( ret == 0 && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_HEAL_BERRY ) ) {
            ret = 1;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealBerryDefense

Unless ret is set: a Mega Berry on target when it misses 3000 hp or more, a Heal Berry when it
misses less than 500, else a Potion Berry ("Defense")
================
*/
s32 Btl_AutoHealBerryDefense( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( ret == 0 ) {
        if ( target->maxHp - target->hp >= 3000
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_MEGA_BERRY ) ) {
            ret = 1;
        }
        if ( ret == 0 && target->maxHp - target->hp < 500
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_HEAL_BERRY ) ) {
            ret = 1;
        }
        if ( ret == 0
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_POTION_BERRY ) ) {
            ret = 1;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealBerryReserve

Btl_AutoHealBerry when Cecilia (member 2) heals; else, unless ret is set, a Heal Berry when the
target misses less than 500 hp ("Reserve")
================
*/
s32 Btl_AutoHealBerryReserve( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( member == 2 ) {
        ret = Btl_AutoHealBerry( ctx, target, 2, id, which, plan, ret );
    } else if ( ret == 0 && target->maxHp - target->hp < 500
                && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_HEAL_BERRY ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
Btl_AutoHealBerryByPlan

The berry of the plan: Btl_AutoHealBerryDefense under "Defense", Btl_AutoHealBerryReserve under
"Reserve", else Btl_AutoHealBerry
================
*/
s32 Btl_AutoHealBerryByPlan( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( plan == 2 ) {
        ret = Btl_AutoHealBerryDefense( ctx, target, member, id, which, plan, ret );
    } else if ( plan == 4 ) {
        ret = Btl_AutoHealBerryReserve( ctx, target, member, id, which, plan, ret );
    } else {
        ret = Btl_AutoHealBerry( ctx, target, member, id, which, plan, ret );
    }
    return ret;
}

/*
================
Btl_AutoLoveRune

Unless ret is set, for a unit that wears the Love Rune: its Guardian through Cecilia's High
Guardian (Force 3) when she knows and reaches it, else through Summon Guardian (FORCE_SUMMON);
then 2
================
*/
s32 Btl_AutoLoveRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    s32 n;

    if ( ret == 0 && unit->chr->equip[EQUIP_RUNE] == ITEM_LOVE_RUNE ) {
        if ( member == 2 && ( n = Btl_GetAutoForce( unit, gameState.forces[2].known, 3 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, 2, which, RUNE_COUNT + ITEM_LOVE_RUNE - ITEM_FIRST_RUNE );
            Btl_SetForce( ctx, 2, n - 1 );
            ret = 2;
        } else if ( ( n = Btl_GetAutoForce( unit, gameState.forces[member].known,
                                            FORCE_SUMMON ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, member, which, ITEM_LOVE_RUNE - ITEM_FIRST_RUNE );
            Btl_SetForce( ctx, member, n - 1 );
            ret = 2;
        }
    }
    return ret;
}

/*
================
Btl_AutoLifeRune

Unless ret is set, for a unit that wears the Life Rune: its Guardian through Cecilia's High
Guardian (Force 3) when she knows and reaches it, else through Summon Guardian (FORCE_SUMMON);
then 2
================
*/
s32 Btl_AutoLifeRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    s32 n;

    if ( ret == 0 && unit->chr->equip[EQUIP_RUNE] == ITEM_LIFE_RUNE ) {
        if ( member == 2 && ( n = Btl_GetAutoForce( unit, gameState.forces[2].known, 3 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, 2, which, RUNE_COUNT + ITEM_LIFE_RUNE - ITEM_FIRST_RUNE );
            Btl_SetForce( ctx, 2, n - 1 );
            ret = 2;
        } else if ( ( n = Btl_GetAutoForce( unit, gameState.forces[member].known,
                                            FORCE_SUMMON ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, member, which, ITEM_LIFE_RUNE - ITEM_FIRST_RUNE );
            Btl_SetForce( ctx, member, n - 1 );
            ret = 2;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealRunes

The healing runes' Guardians: Btl_AutoLoveRune, then Btl_AutoLifeRune
================
*/
s32 Btl_AutoHealRunes( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    ret = Btl_AutoLoveRune( ctx, unit, member, id, which, plan, ret );
    return Btl_AutoLifeRune( ctx, unit, member, id, which, plan, ret );
}

/* ===== Auto Battle: the turn ===== */

/*
================
func_800995D0

Empty; btl_main calls it
================
*/
void func_800995D0(void) {
}

/*
================
func_800995D8

Empty; btl_main and btl_state call it with arguments, so its prototype is open
================
*/
void func_800995D8(void) {
}

/*
================
Btl_AutoTurn

A party member's early pick at the start of its turn on Auto Battle (Btl_ClearCmds first): none
while nullified, asleep, confused or raging; else by party slot Btl_RudyAutoTurn, Btl_JackAutoTurn
(btl_auto_jack) or Btl_CeciliaAutoTurn (btl_auto_cecilia). R36: an implicit-int definition that
falls off its end, as retail does: it keeps $v0 live at the exits (the early-out branch leaves its
delay slot empty), so it is written s32 with no return value
================
*/
s32 Btl_AutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_ClearCmds( 0, 4, unit->slot );
    if ( Btl_TestBit( unit->stateBits, UST_NULLIFY ) || Btl_TestBit( unit->stateBits, UST_SLEEP )
         || Btl_TestBit( unit->stateBits, UST_CONFUSION )
         || Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        return;
    }
    switch ( unit->slot ) {
    case 0:
        Btl_RudyAutoTurn( ctx, unit );
        break;
    case 1:
        Btl_JackAutoTurn( ctx, unit );
        break;
    case 2:
        Btl_CeciliaAutoTurn( ctx, unit );
        break;
    }
}

/*
================
Btl_PickAutoCmd

A party member's command on Auto Battle (Btl_AutoCmd, btl_turn): none while nullified or asleep;
confused, or raging without a command yet, an attack on the unit Btl_PickUnitByHp picks; else by
party slot Btl_RudyAutoCmd, Btl_JackAutoCmd (btl_auto_jack) or Btl_CeciliaAutoCmd
(btl_auto_cecilia). R36: an implicit-int definition that falls off its end, as retail does:
Btl_AutoCmd returns what is left in $v0
================
*/
s32 Btl_PickAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s16 group;
    s16 slot;

    if ( Btl_TestBit( unit->stateBits, UST_NULLIFY )
         || Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
        return;
    }
    if ( Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
        Btl_SetAttackCmd( ctx, unit->slot, 0, group, slot );
        return;
    }
    if ( Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        if ( unit->cmd->kind == 0 ) {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            Btl_SetAttackCmd( ctx, unit->slot, 0, group, slot );
        }
        return;
    }
    switch ( unit->slot ) {
    case 0:
        Btl_RudyAutoCmd( ctx, unit );
        break;
    case 1:
        Btl_JackAutoCmd( ctx, unit );
        break;
    case 2:
        Btl_CeciliaAutoCmd( ctx, unit );
        break;
    }
}

/* ===== Rudy's Auto Battle ===== */

// by plan (autoBattle - 1: "All Out", "Balanced", "Defense", "Survival", "Reserve"): the HP
// percentage under which Rudy defends (Btl_RudyAutoDefend); 0 never
s16 rudyDefendPcts[6] = { 10, 20, 30, 30, 30, 0 };

/*
================
Btl_RudyAutoDefend

Has Rudy (member) defend when he is down to rudyDefendPcts of his plan, the party has no Mega,
Potion or Heal Berry and Cecilia can pay for "Heal" (as btl_auto_cecilia's Btl_CeciliaAutoDefend); 1
when it did
================
*/
s32 Btl_RudyAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 plan = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 0 );

    if ( target == NULL || rudyDefendPcts[plan] == 0 ) {
        return 0;
    }
    if ( target->maxHp * rudyDefendPcts[plan] / 100 < target->hp ) {
        return 0;
    }
    if ( Btl_FindAutoItem( ITEM_MEGA_BERRY ) >= 0 || Btl_FindAutoItem( ITEM_POTION_BERRY ) >= 0
         || Btl_FindAutoItem( ITEM_HEAL_BERRY ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 ) == NULL ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp < spellDefs[SPELL_HEAL].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    Btl_CountDefends( ctx, member );
    return 1;
}

// by plan and party slot: the HP percentage under which Rudy heals the member (Btl_RudyAutoRecover)
s16 rudyHealPcts[5][3] = {
    { 10, 20, 20 },
    { 25, 25, 25 },
    { 60, 60, 60 },
    { 20, 20, 20 },
    { 10, 20, 20 }
};

/*
================
Btl_RudyAutoRecover

Rudy looks after the party, Jack and Cecilia in a random order before himself (rudyHealOrder).
Under "Defense" a Revive Fruit on the first member that is down; else for the first member at
rudyHealPcts of the plan or less: diseased (UST_DISEASE) the Life Rune (Btl_AutoLifeRune) or
Medicine, else Btl_AutoHealRunes and a berry (Btl_AutoHealBerryByPlan). Returns 1 (an item), 2
(a Guardian) or 0
================
*/
s32 Btl_RudyAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 plan;
    s32 i;
    s32 id;
    s32 pct;
    btlUnit_t *target;

    ret = 0;
    plan = unit->chr->autoBattle - 1;
    // RULE-EXCEPTION: R30, retail keeps the random bit in the loop counter's register ($s3,
    // which only a value live across calls gets), so one variable holds both
    i = rand() & 1;
    rudyHealOrder[0] = i + 1;
    rudyHealOrder[1] = ( i ^ 1 ) + 1;

    for ( i = 0; i < 3; i++ ) {
        id = rudyHealOrder[i];
        if ( plan != 2 || !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL || target->hp != 0 ) {
            continue;
        }
        if ( ret == 0
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_REVIVE_FRUIT ) ) {
            ret = 1;
        }
        if ( ret != 0 ) {
            break;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = rudyHealOrder[i];
        if ( !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL ) {
            continue;
        }
        pct = rudyHealPcts[plan][id];
        if ( pct == 0 || target->hp == 0 || target->maxHp * pct / 100 < target->hp ) {
            continue;
        }
        if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
            ret = Btl_AutoLifeRune( ctx, unit, member, id, which, plan, ret );
            if ( ret == 0
                 && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_MEDICINE ) ) {
                ret = 1;
            }
        } else {
            ret = Btl_AutoHealRunes( ctx, unit, member, id, which, plan, ret );
            ret = Btl_AutoHealBerryByPlan( ctx, target, member, id, which, plan, ret );
        }
        if ( ret != 0 ) {
            break;
        }
    }
    return ret;
}

/*
================
Btl_RudyAllOut

"All Out": the first ARM (Btl_ListAutoArms) for one unit, a group, then every group when one
monster is left; else for every group (two groups or more), a group, the rune's Guardian
(Btl_GetRuneIndex, FORCE_SUMMON) and last one unit. The target follows the ARM's target bits and
element (Btl_PickWeakUnit); an ARM without a fitting target is dropped. With an ARM also the Force
Fury Shot or ARM Lock On; else the Guardian, else an attack. Returns 3 (an ARM), 4 (a Guardian),
1 or 2 (an attack on a weak unit or by hp)
================
*/
s32 Btl_RudyAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 n;
    s32 j;
    s16 id;
    s16 entry;
    s16 cmd;
    s16 group;
    s16 slot;
    s16 list;
    u8  mask;

    id = -1;
    entry = -1;
    list = gameState.forces[member].known;
    cmd = -1;
    if ( Btl_CountMonsters() == 1 ) {
        if ( Btl_ListAutoArms( 4 ) > 0 ) {
            id = menuListIds[0];
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 1 ) > 0 ) {
                id = menuListIds[0];
            }
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 2 ) > 0 ) {
                id = menuListIds[0];
            }
        }
        if ( id < 0 ) {
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY ) ) {
                j = Btl_GetAutoForce( unit, list, FORCE_SUMMON );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    } else {
        if ( ctx->groups.count >= 2 ) {
            if ( Btl_ListAutoArms( 2 ) > 0 ) {
                id = menuListIds[0];
            }
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 1 ) > 0 ) {
                id = menuListIds[0];
            }
        }
        if ( id < 0 ) {
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY )
                 && ( j = Btl_GetAutoForce( unit, list, FORCE_SUMMON ) ) != 0 ) {
                entry = j;
                cmd = n;
            } else {
                if ( Btl_ListAutoArms( 4 ) > 0 ) {
                    id = menuListIds[0];
                }
            }
        }
    }
    if ( id >= 0 ) {
        mask = armDefs[id].element;
        if ( armDefs[id].targets & TARGET_ENEMIES ) {
            if ( !Btl_CountByElements( ctx, mask, COUNT_NULLIFY ) ) {
                slot = -1;
                group = -1;
            } else {
                id = -1;
            }
        } else if ( armDefs[id].targets & TARGET_GROUP ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) != NULL ) {
                slot = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( !Btl_GroupIgnores( ctx, group, mask ) ) {
                    slot = -1;
                } else {
                    id = -1;
                }
            }
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) == NULL ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) != NULL ) {
                id = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( Btl_GroupIgnores( ctx, group, mask ) ) {
                    id = -1;
                } else {
                    Btl_PickLowestHp( ctx, group, &slot );
                }
            }
        }
    }
    if ( id >= 0 ) {
        entry = Btl_GetAutoForce( unit, list, FORCE_FURY_SHOT );
        if ( entry == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_LOCK_ON );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoArm( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, member, which, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, member, entry - 1 );
    }
    return ret;
}

// the target bits "Balanced" looks for, in turn (Btl_RudyBalanced)
u8 rudyBalancedMasks[] = { 4, 1, 2, 0 };

/*
================
Btl_RudyBalanced

"Balanced": as Btl_RudyAllOut, but the ARM is the first of rudyBalancedMasks' lists whose element
finds a weak unit (Btl_PickWeakUnit), then the first ARM of any list, then the rune's Guardian
================
*/
s32 Btl_RudyBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 i;
    s32 j;
    s32 n;
    s16 id;
    s16 entry;
    s16 cmd;
    s16 group;
    s16 slot;
    s16 list;
    u8  mask;

    id = -1;
    entry = -1;
    cmd = -1;
    list = gameState.forces[member].known;
    for ( i = 0; i < 3; i++ ) {
        n = Btl_ListAutoArms( rudyBalancedMasks[i] );
        for ( j = 0; j < n; j++ ) {
            id = menuListIds[j];
            if ( Btl_PickWeakUnit( ctx, &group, &slot, armDefs[id].element ) ) {
                i = 3;
                break;
            }
            id = -1;
        }
    }
    if ( id < 0 ) {
        // the first entry of any list (a loop that always stops at its first entry: retail
        // keeps j = 0 in a register and compares it with the count)
        for ( i = 0; i < 3; i++ ) {
            for ( j = 0; j < Btl_ListAutoArms( rudyBalancedMasks[i] ); j++ ) {
                id = menuListIds[j];
                i = 3;
                break;
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as Btl_JackBalanced: the slot in n's register, the entry in j's
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY ) ) {
                j = Btl_GetAutoForce( unit, list, FORCE_SUMMON );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    }
    if ( id >= 0 ) {
        mask = armDefs[id].element;
        if ( armDefs[id].targets & TARGET_ENEMIES ) {
            if ( !Btl_CountByElements( ctx, mask, COUNT_RESIST ) ) {
                slot = -1;
                group = -1;
            } else {
                id = -1;
            }
        } else if ( armDefs[id].targets & TARGET_GROUP ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) != NULL ) {
                slot = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( !Btl_GroupIgnores( ctx, group, mask ) ) {
                    slot = -1;
                } else {
                    id = -1;
                }
            }
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) != NULL ) {
            id = -1;
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) == NULL ) {
            Btl_PickGroup( ctx, &group );
            if ( Btl_GroupIgnores( ctx, group, mask ) ) {
                id = -1;
            } else {
                Btl_PickLowestHp( ctx, group, &slot );
            }
        }
    }
    if ( id >= 0 ) {
        entry = Btl_GetAutoForce( unit, list, FORCE_FURY_SHOT );
        if ( entry == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_LOCK_ON );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoArm( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, member, which, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, member, entry - 1 );
    }
    return ret;
}

/*
================
Btl_RudyDefense

"Defense": Btl_RudyAllOut when a monster is 5 levels above Rudy (Btl_PickUnitByLevel), else
Btl_RudyBalanced
================
*/
s32 Btl_RudyDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;
    s32 ret;

    if ( Btl_PickUnitByLevel( ctx, &group, &slot, unit->chr->level + 5 ) ) {
        ret = Btl_RudyAllOut( ctx, unit, member, which, 1 );
    } else {
        ret = Btl_RudyBalanced( ctx, unit, member, which, 1 );
    }
    return ret;
}

/*
================
Btl_RudySurvival

"Survival": Btl_RudyBalanced when the monster Btl_PickUnitByHp picks is 5 levels above Rudy;
else an attack on a unit weak to his attackElements (Btl_PickWeakUnit), or on the one
Btl_PickUnitByHp picks
================
*/
s32 Btl_RudySurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;
    btlUnit_t *target;

    target = Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    if ( target->def->level >= unit->chr->level + 5 ) {
        return Btl_RudyBalanced( ctx, unit, member, which, 1 );
    }
    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, member, which, group, slot );
    return 1;
}

/*
================
Btl_RudyReserve

"Reserve": an attack on a unit weak to his attackElements (Btl_PickWeakUnit), or on the one
Btl_PickUnitByHp picks
================
*/
s32 Btl_RudyReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, member, which, group, slot );
    return 1;
}

/*
================
Btl_RudyAutoTurn

Rudy's early pick at the start of his turn (Btl_AutoTurn): Btl_RudyAutoDefend; under "Defense"
a trial Btl_RudyBalanced (its command cleared again), and when that would attack by hp (2),
Protector unless it is already on
================
*/
void Btl_RudyAutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 n;

    if ( Btl_RudyAutoDefend( ctx, unit, 0, 0, 1 ) ) {
        return;
    }
    plan = unit->chr->autoBattle - 1;
    if ( plan != 2 ) {
        return;
    }
    n = Btl_RudyBalanced( ctx, unit, 0, 0, 0 );
    unit->cmds[0].kind = 0;
    unit->forceCost = 0;
    unit->force = 0;
    if ( n == plan && !Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
        n = Btl_GetAutoForce( unit, gameState.forces[0].known, FORCE_PROTECTOR );
        if ( n != 0 ) {
            Btl_SetForce( ctx, 0, n - 1 );
        }
    }
}

/*
================
Btl_RudyAutoCmd

Rudy's command on Auto Battle (Btl_PickAutoCmd): none while he defends or uses Protector; else
Btl_RudyAutoRecover, then the handler of his plan (autoBattle - 1: Btl_RudyAllOut ..
Btl_RudyReserve)
================
*/
void Btl_RudyAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 member;
    s32 which;

    if ( unit->cmd->kind == CMD_DEFEND || unit->force == FORCE_PROTECTOR ) {
        return;
    }
    member = 0;
    which = 0;
    plan = unit->chr->autoBattle - 1;
    if ( Btl_RudyAutoRecover( ctx, unit, member, which, 1 ) ) {
        return;
    }
    switch ( plan ) {
    case 0:
        Btl_RudyAllOut( ctx, unit, member, which, 1 );
        break;
    case 1:
        Btl_RudyBalanced( ctx, unit, member, which, 1 );
        break;
    case 2:
        Btl_RudyDefense( ctx, unit, member, which, 1 );
        break;
    case 3:
        Btl_RudySurvival( ctx, unit, member, which, 1 );
        break;
    case 4:
        Btl_RudyReserve( ctx, unit, member, which, 1 );
        break;
    }
}

/* ===== Jack's Auto Battle (the rest in btl_auto_jack.c) ===== */

// by plan: the HP percentage under which Jack defends (Btl_JackAutoDefend); 0 never
s16 jackDefendPcts[6] = { 0, 0, 30, 0, 0, 0 };

/*
================
Btl_JackAutoDefend

Has Jack (member) defend when he is down to jackDefendPcts of his plan, the party has no Mega,
Potion or Heal Berry and Cecilia can pay for "Heal" (as Btl_RudyAutoDefend); 1 when it did
================
*/
s32 Btl_JackAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 plan = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 1 );

    if ( target == NULL || jackDefendPcts[plan] == 0 ) {
        return 0;
    }
    if ( target->maxHp * jackDefendPcts[plan] / 100 < target->hp ) {
        return 0;
    }
    if ( Btl_FindAutoItem( ITEM_MEGA_BERRY ) >= 0 || Btl_FindAutoItem( ITEM_POTION_BERRY ) >= 0
         || Btl_FindAutoItem( ITEM_HEAL_BERRY ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 ) == NULL ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp < spellDefs[SPELL_HEAL].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    Btl_CountDefends( ctx, member );
    return 1;
}

// by plan and party slot: the HP percentage under which Jack heals the member (Btl_JackAutoRecover)
s16 jackHealPcts[5][3] = {
    { 10, 20, 10 },
    { 10, 25, 10 },
    { 20, 60, 20 },
    { 10, 25, 10 },
    { 0, 20, 0 }
};

/*
================
Btl_JackAutoRecover

Jack looks after the party in the order jackHealOrder, as Btl_RudyAutoRecover, with Heal Blade
(FASTDRAW_HEAL_BLADE, Btl_ListAutoFastDraws mask 16) before Medicine or a berry. After a pick,
unless he has a Force or arg4 is set, also Accelerator. Returns 1 (an item), 2 (a Guardian), 3
(Heal Blade) or 0
================
*/
s32 Btl_JackAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 i;
    s32 plan;
    s32 j;
    s32 n;
    s32 id;
    s32 pct;
    s32 listId;
    s32 entry;
    btlUnit_t *target;

    ret = 0;
    plan = unit->chr->autoBattle - 1;

    for ( i = 0; i < 3; i++ ) {
        id = jackHealOrder[i];
        if ( plan != 2 || !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL || target->hp != 0 ) {
            continue;
        }
        if ( ret == 0
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_REVIVE_FRUIT ) ) {
            ret = 1;
        }
        if ( ret != 0 ) {
            break;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = jackHealOrder[i];
        if ( !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL ) {
            continue;
        }
        pct = jackHealPcts[plan][id];
        if ( pct == 0 || target->hp == 0 || target->maxHp * pct / 100 < target->hp ) {
            continue;
        }
        if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
            ret = Btl_AutoLifeRune( ctx, unit, member, id, which, plan, ret );
            if ( ret != 0 ) {
                break;
            }
            n = Btl_ListAutoFastDraws( 16 );
            for ( j = 0; j < n; j++ ) {
                if ( menuListIds[j] == FASTDRAW_HEAL_BLADE ) {
                    Btl_SetSkillCmd( ctx, member, which, GROUP_PARTY, id, FASTDRAW_HEAL_BLADE,
                                     Btl_FindAutoFastDraw( FASTDRAW_HEAL_BLADE ) );
                    ret = 3;
                }
            }
            if ( ret == 0
                 && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_MEDICINE ) ) {
                ret = 1;
            }
        } else {
            ret = Btl_AutoHealRunes( ctx, unit, member, id, which, plan, ret );
            if ( ret == 0 ) {
                n = Btl_ListAutoFastDraws( 16 );
                for ( j = 0; j < n; j++ ) {
                    listId = menuListIds[j];
                    if ( listId == FASTDRAW_HEAL_BLADE ) {
                        Btl_SetSkillCmd( ctx, member, which, GROUP_PARTY, id, listId,
                                         Btl_FindAutoFastDraw( FASTDRAW_HEAL_BLADE ) );
                        ret = 3;
                    }
                }
            }
            ret = Btl_AutoHealBerryByPlan( ctx, target, member, id, which, plan, ret );
        }
        if ( ret != 0 ) {
            break;
        }
    }

    if ( ret != 0 && unit->force == 0 && arg4 == 0 ) {
        entry = Btl_GetAutoForce( unit, gameState.forces[member].known, FORCE_ACCELERATOR );
        if ( entry != 0 ) {
            Btl_SetForce( ctx, member, entry - 1 );
        }
    }
    return ret;
}

/*
================
Btl_CheckFastDrawTarget

Fast Draw id, or -1 by its kind (id % 16): kinds 14, 8 and 5 ("Void", "Soul Breaker", "Divide
Shot") when Btl_PickOpenUnit finds a unit open to mode 9, kind 11 ("Shadow Bind") to mode 3, kind
12 ("Phazer Zapp") when the group Btl_PickGroup picks ignores Jack's attackElements
(Btl_GroupIgnores)
================
*/
s16 Btl_CheckFastDrawTarget( btlCtx_t *ctx, btlUnit_t *unit, s16 id )
{
    s16 group;
    s16 slot;
    s16 kind;

    kind = id % 16;
    if ( kind == 14 || kind == 8 || kind == 5 ) {
        if ( Btl_PickOpenUnit( ctx, &group, &slot, 9 ) ) {
            id = -1;
        }
    } else if ( kind == 11 ) {
        if ( Btl_PickOpenUnit( ctx, &group, &slot, 3 ) ) {
            id = -1;
        }
    } else if ( kind == 12 ) {
        Btl_PickGroup( ctx, &group );
        if ( Btl_GroupIgnores( ctx, group, unit->attackElements ) ) {
            id = -1;
        }
    }
    return id;
}

/*
================
Btl_JackAllOut

"All Out": as Btl_RudyAllOut with Jack's Fast Draws (Btl_ListAutoFastDraws), in each list the
first that Btl_CheckFastDrawTarget allows (else the list's last). The target follows the Fast
Draw's target bits; with a Fast Draw also Accelerator, with an attack Sonic Vision (unless
arg4)
================
*/
s32 Btl_JackAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 j;
    s32 n;
    s16 id;
    s16 kind;
    s16 entry;
    s16 cmd;
    s16 group;
    s16 slot;
    u8  list;

    id = -1;
    entry = -1;
    cmd = -1;
    list = gameState.forces[member].known;
    if ( Btl_CountMonsters() == 1 ) {
        n = Btl_ListAutoFastDraws( 4 );
        if ( n > 0 ) {
            for ( j = 0; j < n; j++ ) {
                id = menuListIds[j];
                if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                    break;
                }
            }
        }
        if ( id < 0 ) {
            n = Btl_ListAutoFastDraws( 1 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = menuListIds[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            n = Btl_ListAutoFastDraws( 2 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = menuListIds[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as Btl_JackBalanced: the slot in n's register, the entry in j's
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY ) ) {
                j = Btl_GetAutoForce( unit, list, FORCE_SUMMON );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    } else {
        if ( ctx->groups.count >= 2 ) {
            n = Btl_ListAutoFastDraws( 2 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = menuListIds[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            n = Btl_ListAutoFastDraws( 1 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = menuListIds[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as above
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY )
                 && ( j = Btl_GetAutoForce( unit, list, FORCE_SUMMON ) ) != 0 ) {
                entry = j;
                cmd = n;
            } else {
                n = Btl_ListAutoFastDraws( 4 );
                if ( n > 0 ) {
                    for ( j = 0; j < n; j++ ) {
                        id = menuListIds[j];
                        if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                            break;
                        }
                    }
                }
            }
        }
    }
    if ( id >= 0 ) {
        kind = id % 16;
        if ( fastDrawDefs[kind].targets & TARGET_ENEMIES ) {
            slot = -1;
            group = -1;
        } else if ( fastDrawDefs[kind].targets & TARGET_GROUP ) {
            Btl_PickGroup( ctx, &group );
            slot = -1;
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            if ( kind != 12 ) {
                id = -1;
            }
        } else {
            Btl_PickGroup( ctx, &group );
            Btl_PickLowestHp( ctx, group, &slot );
        }
    }
    if ( id >= 0 ) {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_ACCELERATOR );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoFastDraw( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_SONIC_VISION );
        }
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, member, which, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, member, entry - 1 );
    }
    return ret;
}

// the target bits "Balanced" looks for, in turn (Btl_JackBalanced)
u8 jackBalancedMasks[] = { 4, 1, 2, 0 };

/*
================
Btl_JackBalanced

"Balanced": the first Fast Draw of jackBalancedMasks' lists that Btl_CheckFastDrawTarget
allows, its target by its fastDrawDefs bits; else the rune's Guardian (Btl_GetRuneIndex,
FORCE_SUMMON), else an attack. Unless arg4 is set, also Accelerator with a Fast Draw and Sonic
Vision with an attack. Returns 3, 4, or 1 or 2 by how it found the target
================
*/
s32 Btl_JackBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 i;
    s32 j;
    s32 n;
    s16 id;
    s16 entry;
    s16 cmd;
    s16 group;
    s16 slot;
    u8  list;

    id = -1;
    entry = -1;
    cmd = -1;
    list = gameState.forces[member].known;
    for ( i = 0; i < 3; i++ ) {
        n = Btl_ListAutoFastDraws( jackBalancedMasks[i] );
        for ( j = 0; j < n; j++ ) {
            if ( menuListIds[j] < 16
                 && Btl_CheckFastDrawTarget( ctx, unit, id = menuListIds[j] ) != -1 ) {
                i = 3;
                break;
            }
        }
    }
    if ( id < 0 ) {
        // RULE-EXCEPTION: R30, retail keeps the slot in the register of n ($s2) and the entry in
        // that of j ($s0); separate locals take other registers and change the code
        n = Btl_GetRuneIndex( unit );
        if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY ) ) {
            j = Btl_GetAutoForce( unit, list, FORCE_SUMMON );
            if ( j != 0 ) {
                entry = j;
                cmd = n;
            }
        }
    }
    if ( id >= 0 ) {
        if ( fastDrawDefs[id].targets & TARGET_ENEMIES ) {
            slot = -1;
            group = -1;
        } else if ( fastDrawDefs[id].targets & TARGET_GROUP ) {
            Btl_PickGroup( ctx, &group );
            slot = -1;
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            if ( id != 12 ) {
                id = -1;
            }
        } else {
            Btl_PickGroup( ctx, &group );
            Btl_PickLowestHp( ctx, group, &slot );
        }
    }
    if ( id >= 0 ) {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_ACCELERATOR );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoFastDraw( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_SONIC_VISION );
        }
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, member, which, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, member, entry - 1 );
    }
    return ret;
}

/*
================
Btl_JackDefense

"Defense": Btl_JackAllOut when a monster is 3 levels above Jack (Btl_PickUnitByLevel), else
Btl_JackBalanced
================
*/
void Btl_JackDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( Btl_PickUnitByLevel( ctx, &group, &slot, unit->chr->level + 3 ) ) {
        Btl_JackAllOut( ctx, unit, member, which, 1 );
    } else {
        Btl_JackBalanced( ctx, unit, member, which, 1 );
    }
}
