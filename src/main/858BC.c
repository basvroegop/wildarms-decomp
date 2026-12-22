// 858BC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define FUNC_8007EA84_UNPROTOTYPED  // Btl_ForceWinUpdate (R25, decision A)

#include "common.h"
#include "main/main.h"
#include <rand.h>
#include <libgs.h>

s16 partySize;                      /* .sbss commons: this unit reaches them through $gp */
tmdConv_t *tmdConv;

// this unit's .sdata
s16 rudyHealOrder[4] = { 2, 1, 0, 0 };     /* party ids in the order Btl_RudyAutoRecover tries them */
s16 jackHealOrder[4] = { 1, 2, 0, 0 };

/*
================
Btl_ForceWinOpen

Window handler 1 (open)
================
*/
void Btl_ForceWinOpen( menuWindow_t *win )
{
    win->mode = 400;
    win->top = 0;
    win->cursor[0] = 0;
    Menu_OpenWindow( win, D_800D2B20_panels, 0 );
    func_800458BC( menuState->slot );
}

/*
================
Btl_ForceWinClose

Window handler 2 (release): releases the window and its 0 panels
================
*/
void Btl_ForceWinClose( menuWindow_t *win )
{
    Menu_CloseWindow( win, D_800D2B20_panels, 0 );
}

/*
================
Btl_ForceWinUpdate

Window handler 3 (update): the four commands of the current party member (bits of its
gameState.forces entry; no more than the unit's forceLevel). A pick sets the unit's force and
the result by command and member; the help text of the command under the cursor (forceHelp)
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
    D_800D2CB4 &= ~0x2;
    prev = win->cursor[0];
    ch = &gameState.chars[id];
    force = &gameState.forces[id];
    switch ( Menu_MoveCursor( win, 4, 4, 1, 0 ) ) {
    case -1:
        cursor = win->cursor[0];
        if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        if ( ( force->known >> win->cursor[0] & 1 ) && win->cursor[0] < unit->forceLevel ) {
            unit->force = win->cursor[0] + 1;
            switch ( win->cursor[0] ) {
            case 0:
                Snd_Play( 1 );
                switch ( id ) {
                case CHAR_RUDY:
                    win->panel.rect.x = 640;
                    result = WINR_OPEN | 0x200 | 3;
                    break;
                case CHAR_JACK:
                    result = WINR_CLOSE;
                    break;
                case CHAR_CECILIA:
                    win->panel.rect.x = 640;
                    result = WINR_OPEN | 0x200 | 1;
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
                case 0:
                    Btl_PickDefend( win, menuState->slot, 2 );
                    result = WINR_CLOSE | WINR_ACTION;
                    Snd_Play( 1 );
                    break;
                case 1:
                    win->panel.rect.x = 640;
                    // RULE-EXCEPTION: R25, called without 6C9EC's prototype and without its
                    // third argument (retail sets no $a2 for this call; decision A)
                    Btl_PickAttack( win, menuState->slot );
                    result = WINR_OPEN | 0x200 | 8;
                    Snd_Play( 1 );
                    break;
                case 2:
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
                case 0:
                    win->panel.rect.x = 640;
                    result = WINR_OPEN | 0x200 | 3;
                    break;
                case 1:
                    D_800D2F08 = 1;
                    result = WINR_CLOSE;
                    break;
                case 2:
                    win->panel.rect.x = 640;
                    result = WINR_OPEN | 0x100 | 3;
                    break;
                }
                break;
            }
        } else {
            Snd_Play( 3 );
        }
        break;
    case 2:
        result = WINR_CLOSE;
        unit->force = 0;
        unit->forceCost = 0;
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) && ( force->known >> win->cursor[0] & 1 ) ) {
        Menu_OpenHelp( forceHelp[id * 4 + win->cursor[0]], changed, 24, 190, 272, 32,
                       PANELF_INSTANT );
    } else {
        Menu_CloseHelp();
    }
    D_800D2CB4 |= 2;
    return result;
}

/*
================
Btl_ForceWinDraw

Window handler 4 (draw): the icons and names of the four commands of the current party member
(Btl_ForceWinUpdate). A command it lacks shows forceNames[12]; a command it has is grey (6) when its
tool is missing (command 1, or 2 of member 2) or it is past the unit's forceLevel, else in the text
colour textColour. In mode 400 it also draws the cursor box on the selected row
================
*/
void Btl_ForceWinDraw( menuWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes below clut (make eucheck: source); RECT is the window
    // frame's placement type (unkWindowFrame_t.unk_8). R36: declared, unused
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
        textSpacing.unk_0 = -7;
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

Window message dispatcher: runs handler msg of btlForceWinHandlers
================
*/
void Btl_ForceWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    btlForceWinHandlers[msg]( win, arg2, arg3, D_800D2B20_panels, btlForceWinRects, 0, 2 );
}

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
block count, one block per run of a primitive mode. R36: unk_1C is set once per object here,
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
    tmdConv->meshHdr->unk_0 = 0x42;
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

    rec->unk_0[0].tag = 4 << 24;
    rec->unk_0[0].code = code;
    rec->unk_0[1].tag = 4 << 24;
    rec->unk_0[1].code = code;
    setRGB0( &rec->unk_0[0], src->r0, src->g0, src->b0 );
    setRGB0( &rec->unk_0[1], src->r0, src->g0, src->b0 );
    rec->unk_28[0] = tmdConv->objVerts + src->v0 * 8;
    rec->unk_28[1] = tmdConv->objVerts + src->v1 * 8;
    rec->unk_28[2] = tmdConv->objVerts + src->v2 * 8;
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

    rec->unk_0[0].tag = 7 << 24;
    rec->unk_0[0].code = code;
    rec->unk_0[1].tag = 7 << 24;
    rec->unk_0[1].code = code;
    tpage = Btl_TmdMoveTPage( src->tpage, tmdConv->tpageX, tmdConv->tpageY );
    clut = Btl_TmdMoveClut( src->tpage, src->clut, tmdConv->clutX, tmdConv->clutY );
    rec->unk_0[0].tpage = tpage;
    rec->unk_0[1].tpage = tpage;
    rec->unk_0[0].clut = clut;
    rec->unk_0[1].clut = clut;
    setUV3( &rec->unk_0[0], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setUV3( &rec->unk_0[1], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setRGB0( &rec->unk_0[0], 0x80, 0x80, 0x80 );
    setRGB0( &rec->unk_0[1], 0x80, 0x80, 0x80 );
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

    rec->unk_0[0].tag = 6 << 24;
    rec->unk_0[0].code = code;
    rec->unk_0[1].tag = 6 << 24;
    rec->unk_0[1].code = code;
    setRGB0( &rec->unk_0[0], src->r0, src->g0, src->b0 );
    setRGB1( &rec->unk_0[0], src->r1, src->g1, src->b1 );
    setRGB2( &rec->unk_0[0], src->r2, src->g2, src->b2 );
    setRGB0( &rec->unk_0[1], src->r0, src->g0, src->b0 );
    setRGB1( &rec->unk_0[1], src->r1, src->g1, src->b1 );
    setRGB2( &rec->unk_0[1], src->r2, src->g2, src->b2 );
    rec->unk_38[0] = tmdConv->objVerts + src->v0 * 8;
    rec->unk_38[1] = tmdConv->objVerts + src->v1 * 8;
    rec->unk_38[2] = tmdConv->objVerts + src->v2 * 8;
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

    rec->unk_0[0].tag = 9 << 24;
    rec->unk_0[0].code = code;
    rec->unk_0[1].tag = 9 << 24;
    rec->unk_0[1].code = code;
    tpage = Btl_TmdMoveTPage( src->tpage, tmdConv->tpageX, tmdConv->tpageY );
    clut = Btl_TmdMoveClut( src->tpage, src->clut, tmdConv->clutX, tmdConv->clutY );
    rec->unk_0[0].tpage = tpage;
    rec->unk_0[1].tpage = tpage;
    rec->unk_0[0].clut = clut;
    rec->unk_0[1].clut = clut;
    setUV3( &rec->unk_0[0], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setUV3( &rec->unk_0[1], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setRGB0( &rec->unk_0[0], 0x80, 0x80, 0x80 );
    setRGB1( &rec->unk_0[0], 0x80, 0x80, 0x80 );
    setRGB2( &rec->unk_0[0], 0x80, 0x80, 0x80 );
    setRGB0( &rec->unk_0[1], 0x80, 0x80, 0x80 );
    setRGB1( &rec->unk_0[1], 0x80, 0x80, 0x80 );
    setRGB2( &rec->unk_0[1], 0x80, 0x80, 0x80 );
    rec->unk_50[0] = tmdConv->objVerts + src->v0 * 8;
    rec->unk_50[1] = tmdConv->objVerts + src->v1 * 8;
    rec->unk_50[2] = tmdConv->objVerts + src->v2 * 8;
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
                tmdConv->block->unk_0 = 0;
                tmdConv->rec += sizeof( btlMeshBlock_t );
            }
            tmdConv->prim += 4;
            switch ( mode & 0xFC ) {
            case 0x20:
                tmdConv->block->unk_2 = 0xC;
                Btl_TmdConvF3( mode );
                break;
            case 0x24:
                tmdConv->block->unk_2 = 0x8;
                Btl_TmdConvFT3( mode );
                break;
            case 0x30:
                tmdConv->block->unk_2 = 0xE;
                Btl_TmdConvG3( mode );
                break;
            case 0x34:
                tmdConv->block->unk_2 = 0xA;
                Btl_TmdConvGT3( mode );
                break;
            }
            tmdConv->block->unk_0++;
        }
        tmdConv->objVerts += tmdConv->obj->vern * 8;
        tmdConv->obj++;
    }
}

/*
================
Btl_ConvertTmd

Converts the TMD tmd into model data at out, with the work area conv; the texture page and
CLUT positions override the TMD's unless -1. Sets *arg0 to the TMD's normals (after its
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

/*
================
Btl_CanPaySpell

1 when the unit's unk_14 is at least spell id's cost (spellDefs[id].cost)
================
*/
s32 Btl_CanPaySpell( btlUnit_t *unit, s32 id )
{
    return unit->mp - spellDefs[id].cost >= 0;
}

/*
================
Btl_PickMonsterSkill

The default command pick: with the chance aiRunRates[0] in 100 a command CMD_RUN_AWAY (with the
chance aiRunRates[1]) or CMD_RESTLESS; else entry D_800D2D34 when it is set; else a slot of unk_6C
by a roll weighted with aiSkillRates, the unit paying for a spell; an empty slot or slot 7 ends it
with a command 0xFF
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
        unit->cmd->unk_2 = 0xFF;
        return;
    }
    if ( D_800D2D34 >= 0 ) {
        unit->cmd->kind = Btl_IsEnemySkillSpell( D_800D2D34 ) ? 0xFE : 0xFD;
        unit->cmd->action = D_800D2D34;
        for ( i = 0; i < 8; i++ ) {
            if ( unit->def->skills[i] == D_800D2D34 ) {
                unit->cmd->unk_2 = i;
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
            unit->cmd->kind = 0xFF;
            unit->cmd->action = 0;
            unit->cmd->unk_2 = i;
            if ( unit->chr != NULL || unit->def->unk_2C[0][5] == 0 ) {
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
            unit->cmd->kind = 0xFE;
        } else {
            unit->cmd->kind = 0xFD;
        }
        unit->cmd->action = unit->def->skills[i];
        unit->cmd->unk_2 = i;
        return;
    }
}

/*
================
Btl_LoadMonsterAi

Copies the unit's eight unk_74 flags and its two unk_6A bytes to aiSkillRates and aiRunRates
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

1 when the highest level in the party plus 1, less arg0, is at least arg1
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

With a chance in 100, makes the unit's command entry slot of unk_6C: 0xFD when the entry has
no flag 0x2 (Btl_IsEnemySkillSpell), 0xFE when it has and the unit can pay for it; 1 when it did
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
                unit->cmd->kind = 0xFE;
            }
        } else {
            ok = 1;
            unit->cmd->kind = 0xFD;
        }
        if ( ok ) {
            unit->cmd->action = id;
            unit->cmd->unk_2 = slot;
        }
    }
    return ok;
}

/*
================
Btl_AiNone

monsterAiFns handler 0
================
*/
s32 Btl_AiNone( btlCtx_t *ctx, btlUnit_t *unit )
{
    return 0;
}

/*
================
Btl_AiFleeOutleveled

monsterAiFns handler 1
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

monsterAiFns handler 2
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

monsterAiFns handler 3: lists the party ids, shuffles them and sorts them by the characters'
unk_4 (lowest first); then, from the first (three times in four, or with one) or else the
second, gives the unit's command the first of them Btl_IsStandingAt accepts (unk_6, flag 0x1 of
unk_3)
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
            func_8006C4FC( &ids[rand() % n], &ids[rand() % n] );
        }
        for ( i = 0; i < n; i++ ) {
            for ( j = i + 1; j < n; j++ ) {
                if ( gameState.chars[ids[i]].hp > gameState.chars[ids[j]].hp ) {
                    func_8006C4FC( &ids[i], &ids[j] );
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
            unit->cmd->unk_3 |= 1;
            break;
        }
    }
    return ret;
}

/*
================
Btl_AiFleeLate

monsterAiFns handler 4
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

monsterAiFns handler 5
================
*/
s32 Btl_AiHalfHpSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->maxHp / 2 >= unit->hp ) {
        if ( !Btl_TryMonsterSkill( unit, 0, 80 ) ) {
            unit->cmd->kind = 0xFF;
            unit->cmd->action = 0;
            if ( unit->chr != NULL || unit->def->unk_2C[0][5] == 0 ) {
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

monsterAiFns handler 6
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

monsterAiFns handler 7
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

monsterAiFns handler 8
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

monsterAiFns handler 9
================
*/
s32 Btl_AiAmbushSkill( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( ( ctx->flags & 3 ) == 2 ) {
        ok = Btl_TryMonsterSkill( unit, 0, 75 );
    }
    return ok;
}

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

Picks the unit's command: resets it (Btl_LoadMonsterAi), runs the unit's monsterAiFns handler, and
when that picks none, Btl_PickMonsterSkill
================
*/
void Btl_RunMonsterAi( btlCtx_t *ctx, btlUnit_t *unit )
{
    unit->cmd->unk_3 = 0;
    Btl_LoadMonsterAi( unit );
    if ( !monsterAiFns[unit->def->unk_80[0]]( ctx, unit ) ) {
        Btl_PickMonsterSkill( ctx, unit );
    }
}

/*
================
Btl_TargetMonsterCmdSlot

Picks the target slot (unk_6) of the unit's command unless it has one (flag 0x1 of unk_3): for
group 4 (the party), Btl_FindBadOmen's pick or the first of the shuffled party that
Btl_IsStandingAt accepts; for the current group, half the time the current slot; else a random
unit of the group
================
*/
void Btl_TargetMonsterCmdSlot( btlCtx_t *ctx, btlUnit_t *unit )
{
    s16 ids[4];
    s32 group;
    s32 id;
    s32 i;
    s32 slot;

    if ( unit->cmd->unk_3 & 1 ) {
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
            func_8006C4FC( &ids[rand() % partySize], &ids[rand() % partySize] );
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

Picks the target group (unk_4) of the unit's command by the target bits of its entry
(Game_GetSpellTarget for 0xFE, Btl_GetEnemySkillTarget for 0xFD): the party (4), the unit's own side (-1), or
half the time the current group and else a random one of ctx->groups.ids; then its slot
(Btl_TargetMonsterCmdSlot), or -1 for the whole group. R36: an implicit-int definition that falls off its
end, as retail does: it keeps $v0 live at the exits (the switch's default branch leaves its
delay slot empty), so it is written s32 with no return value
================
*/
s32 Btl_TargetMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 bits;
    s32 group;

    switch ( unit->cmd->kind ) {
    case 0xFF:
        unit->cmd->targetGroup = 4;
        Btl_TargetMonsterCmdSlot( ctx, unit );
        break;
    case 0xFE:
        bits = Game_GetSpellTarget( unit->cmd->action );
        if ( bits & 0x7 ) {
            unit->cmd->targetGroup = 4;
        } else if ( bits & 0x18 ) {
            if ( Btl_Chance( 100, 50 ) ) {
                group = ctx->group;
            } else {
                // RULE-EXCEPTION: R30, as Btl_TargetMonsterCmdSlot: one register for the list position
                // and the group it holds
                group = ctx->groups.count != 0 ? rand() % ctx->groups.count : 0;
                group = ctx->groups.ids[group];
            }
            unit->cmd->targetGroup = group;
        }
        if ( bits & 0xB ) {
            unit->cmd->targetSlot = -1;
        } else {
            Btl_TargetMonsterCmdSlot( ctx, unit );
        }
        break;
    case 0xFD:
        bits = Btl_GetEnemySkillTarget( unit->cmd->action );
        if ( bits & 0x2 ) {
            unit->cmd->targetGroup = -1;
        } else if ( bits & 0x5 ) {
            if ( Btl_Chance( 100, 50 ) ) {
                group = ctx->group;
            } else {
                group = ctx->groups.count != 0 ? rand() % ctx->groups.count : 0;
                group = ctx->groups.ids[group];
            }
            unit->cmd->targetGroup = group;
        } else if ( bits & 0x18 ) {
            unit->cmd->targetGroup = 4;
        }
        if ( bits & 0xB ) {
            unit->cmd->targetSlot = -1;
        } else {
            Btl_TargetMonsterCmdSlot( ctx, unit );
        }
        break;
    }
}

u8 autoArmOrder[] = { 7, 4, 1, 2, 6, 5, 3, 0, 0xFF };

/*
================
Btl_ListAutoArms

Lists in D_8010E6C0 (counts in D_80104E00) the entries of character 0's list
(gameState.arms) in the order of autoArmOrder that it has and whose armDefs bits match
mask, each kind sorted by Game_GetArmAttack (97C70), highest first; returns how many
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
            D_8010E6C0[n] = id;
            D_80104E00[n] = gameState.arms[i].bullets;
            if ( D_80104E00[n] == 0 || !( armDefs[D_8010E6C0[n]].unk_4_2 & mask ) ) {
                continue;
            }
            // RULE-EXCEPTION: R25, undeclared: retail uses the s16 result unextended (97C70.h)
            value = Game_GetArmAttack( i );
            for ( j = n; j > 0; j-- ) {
                if ( Game_GetArmAttack( Btl_FindAutoArm( D_8010E6C0[j - 1] ) ) >= value ) {
                    break;
                }
                D_8010E6C0[j] = D_8010E6C0[j - 1];
                D_80104E00[j] = D_80104E00[j - 1];
            }
            D_8010E6C0[j] = gameState.arms[i].id;
            D_80104E00[j] = gameState.arms[i].bullets;
            n++;
        }
    }
    return n;
}

/*
================
Btl_FindAutoArm

The last slot of character 0's list (gameState.arms) that holds id with a nonzero unk_4,
-1 for none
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

INCLUDE_ASM("asm/main/nonmatchings/858BC", Btl_ListAutoFastDraws);
#ifdef NON_MATCHING
/*
================
Btl_ListAutoFastDraws

Lists in D_8010E6C0 (costs in D_80104E00) the entries of character 1's list
(gameState.fastDraws) it can pay for, in the order of a random column of autoFastDrawOrder whose row
bits match mask; returns how many. None when the character has flag 0x20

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

    if ( gameState.chars[CHAR_JACK].unk_1 & 0x20 ) {
        return 0;
    }
    col = rand() & 1;
    n = 0;
    for ( row = 0; autoFastDrawOrder[row][col] != 0xFF; row++ ) {
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id != 0xFF
                 && ( ( id = gameState.fastDraws[i].id ) & 0xF ) == autoFastDrawOrder[row][col] ) {
                D_8010E6C0[n] = id;
                D_80104E00[n] = gameState.fastDraws[i].cost;
                if ( D_80104E00[n] <= gameState.chars[CHAR_JACK].mp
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

The last slot of character 1's list (gameState.fastDraws) whose entry has id in its low four
bits and a cost (unk_1) within the character's mp; -1 for none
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

u8 D_800CA5E8[] = {
    0x3C, 0x37, 0x36, 0x34, 0x33, 0x32, 0x1E, 0x1B, 0x18, 0x17, 0x16, 0x14, 0x13, 0x12, 0x11, 0xFF
};

/*
================
Btl_ListAutoSpells

Lists in D_8010E6C0 (costs in D_80104E00) the spells of character 2 (gameState.spells) that
it can pay for and whose spellDefs bits match mask, in the order of a random column of
autoSpellOrder; returns how many. None when the character's autoBattle is 5 ("Reserve") or it has flag 0x20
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
         || ( gameState.chars[CHAR_CECILIA].unk_1 & 0x20 ) ) {
        return 0;
    }
    col = rand() & 3;
    n = 0;
    for ( row = 0; autoSpellOrder[row][col] != 0xFF; row++ ) {
        for ( i = 0; i < 64; i++ ) {
            id = gameState.spells[i];
            if ( id != 0xFF && id == autoSpellOrder[row][col] ) {
                D_8010E6C0[n] = id;
                D_80104E00[n] = spellDefs[gameState.spells[i]].cost;
                if ( D_80104E00[n] <= gameState.chars[CHAR_CECILIA].mp
                     && ( spellDefs[D_8010E6C0[n]].unk_6_2 & mask ) ) {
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

The last slot of character 2's list (gameState.spells) that holds spell id with its cost
(spellDefs[id].cost) within the character's mp; -1 for none, and when the character's
autoBattle is 5 ("Reserve") or it has flag 0x20
================
*/
s32 Btl_FindAutoSpell( s32 id )
{
    s32 slot;
    s32 i;

    slot = -1;
    if ( gameState.chars[CHAR_CECILIA].autoBattle - 1 == 4
         || ( gameState.chars[CHAR_CECILIA].unk_1 & 0x20 ) ) {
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

Copies the entry lists gameState.items and itemCounts to D_8010E6C0 and D_80104E00, and returns
the last slot that holds id with a nonzero count, or -1 (also when Btl_GetItemCountLeft gives none)
================
*/
s32 Btl_FindAutoItem( s32 id )
{
    s32 slot;
    s32 i;

    slot = -1;
    for ( i = 0; i < 0x100; i++ ) {
        D_8010E6C0[i] = gameState.items[i];
        D_80104E00[i] = gameState.itemCounts[i];
        if ( D_8010E6C0[i] == id && D_80104E00[i] != 0 ) {
            slot = i;
        }
    }
    if ( slot >= 0 && Btl_GetItemCountLeft( slot ) <= 0 ) {
        slot = -1;
    }
    return slot;
}

/*
================
Btl_GetAutoForce

arg2 when the unit's forceLevel reaches it and bit arg2 - 1 of arg1 is set, else 0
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

Has the unit at group, slot use entry when the list holds it (Btl_FindAutoItem); 1 when it does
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

Unless ret is set: entry 1 when the target misses 1000 or more of its unk_10, else entry 0
================
*/
s32 Btl_AutoHealBerry( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( ret == 0 ) {
        if ( target->maxHp - target->hp >= 1000 && Btl_AutoUseItem( ctx, member, which, 4, id, 1 ) ) {
            ret = 1;
        }
        if ( ret == 0 && Btl_AutoUseItem( ctx, member, which, 4, id, 0 ) ) {
            ret = 1;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealBerryDefense

Unless ret is set: entry 2 when the target misses 3000 or more of its unk_10, entry 0 when it
misses less than 500, else entry 1
================
*/
s32 Btl_AutoHealBerryDefense( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( ret == 0 ) {
        if ( target->maxHp - target->hp >= 3000 && Btl_AutoUseItem( ctx, member, which, 4, id, 2 ) ) {
            ret = 1;
        }
        if ( ret == 0 && target->maxHp - target->hp < 500
             && Btl_AutoUseItem( ctx, member, which, 4, id, 0 ) ) {
            ret = 1;
        }
        if ( ret == 0 && Btl_AutoUseItem( ctx, member, which, 4, id, 1 ) ) {
            ret = 1;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealBerryReserve

Btl_AutoHealBerry for arg2 2; else, unless ret is set, entry 0 when the target misses less than
500 of its unk_10
================
*/
s32 Btl_AutoHealBerryReserve( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( member == 2 ) {
        ret = Btl_AutoHealBerry( ctx, target, 2, id, which, plan, ret );
    } else if ( ret == 0 && target->maxHp - target->hp < 500
                && Btl_AutoUseItem( ctx, member, which, 4, id, 0 ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
Btl_AutoHealBerryByPlan

Btl_AutoHealBerryDefense for kind 2, Btl_AutoHealBerryReserve for kind 4, else Btl_AutoHealBerry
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

Unless ret is set, for a unit whose rune is ITEM_LOVE_RUNE: by bits of the gameState.forces
entry (Btl_GetAutoForce), sets the command of the unit at arg2, arg4 (Btl_SetGuardianCmd, Btl_SetForce):
0x27 from bit 3 of entry 2 for arg2 2, else 0x12 from bit 2 of entry arg2; then 2
================
*/
s32 Btl_AutoLoveRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    s32 n;

    if ( ret == 0 && unit->chr->equip[EQUIP_RUNE] == ITEM_LOVE_RUNE ) {
        if ( member == 2 && ( n = Btl_GetAutoForce( unit, gameState.forces[2].known, 3 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, 2, which, 0x27 );
            Btl_SetForce( ctx, 2, n - 1 );
            ret = 2;
        } else if ( ( n = Btl_GetAutoForce( unit, gameState.forces[member].known, 2 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, member, which, 0x12 );
            Btl_SetForce( ctx, member, n - 1 );
            ret = 2;
        }
    }
    return ret;
}

/*
================
Btl_AutoLifeRune

Unless ret is set, for a unit whose rune is ITEM_LIFE_RUNE: by bits of the gameState.forces
entry (Btl_GetAutoForce), sets the command of the unit at arg2, arg4 (Btl_SetGuardianCmd, Btl_SetForce):
0x25 from bit 3 of entry 2 for arg2 2, else 0x10 from bit 2 of entry arg2; then 2
================
*/
s32 Btl_AutoLifeRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    s32 n;

    if ( ret == 0 && unit->chr->equip[EQUIP_RUNE] == ITEM_LIFE_RUNE ) {
        if ( member == 2 && ( n = Btl_GetAutoForce( unit, gameState.forces[2].known, 3 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, 2, which, 0x25 );
            Btl_SetForce( ctx, 2, n - 1 );
            ret = 2;
        } else if ( ( n = Btl_GetAutoForce( unit, gameState.forces[member].known, 2 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, member, which, 0x10 );
            Btl_SetForce( ctx, member, n - 1 );
            ret = 2;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealRunes

Btl_AutoLoveRune, then Btl_AutoLifeRune
================
*/
s32 Btl_AutoHealRunes( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    ret = Btl_AutoLoveRune( ctx, unit, member, id, which, plan, ret );
    return Btl_AutoLifeRune( ctx, unit, member, id, which, plan, ret );
}

void func_800995D0(void) {
}

void func_800995D8(void) {
}

/*
================
Btl_AutoTurn

Starts the unit's turn (Btl_ClearCmds) and, without state bits 3, 8, 4 or 22, picks its
command by its unk_0: Btl_RudyAutoTurn, Btl_JackAutoTurn (8ACEC) or Btl_CeciliaAutoTurn (8B14C). R36: an
implicit-int definition that falls off its end, as retail does: it keeps $v0 live at the exits
(the early-out branch leaves its delay slot empty), so it is written s32 with no return value
================
*/
s32 Btl_AutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_ClearCmds( 0, 4, unit->slot );
    if ( Btl_TestBit( unit->stateBits, UST_NULLIFY ) || Btl_TestBit( unit->stateBits, UST_SLEEP )
         || Btl_TestBit( unit->stateBits, UST_CONFUSION ) || Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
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

Picks the command of a unit without its own picker (Btl_AutoCmd, 5BA18): none with state bit
3 or 8; with bit 4, or bit 22 and no command yet, an attack on the unit Btl_PickUnitByHp picks;
else by the unit's unk_0: Btl_RudyAutoCmd, Btl_JackAutoCmd (8ACEC) or Btl_CeciliaAutoCmd (8B14C).
R36: an implicit-int definition that falls off its end, as retail does: Btl_AutoCmd returns
what is left in $v0
================
*/
s32 Btl_PickAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s16 group;
    s16 slot;

    if ( Btl_TestBit( unit->stateBits, UST_NULLIFY ) || Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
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

s16 rudyDefendPcts[6] = { 10, 20, 30, 30, 30, 0 };

/*
================
Btl_RudyAutoDefend

As Btl_JackAutoDefend, for the party's unit 0 and the percentages rudyDefendPcts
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
    if ( Btl_FindAutoItem( 2 ) >= 0 || Btl_FindAutoItem( 1 ) >= 0 || Btl_FindAutoItem( 0 ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 ) == NULL ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp < spellDefs[5].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    Btl_CountDefends( ctx, member );
    return 1;
}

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

Puts party ids 1 and 2 in a random order before 0 (rudyHealOrder), then: for kind 3
(unk_4->autoBattle), entry 4 on the first of them that is down (unk_C 0); else, for the first one
down to rudyHealPcts[kind][id] percent of its unk_10, a command of Btl_AutoLifeRune or entry 7 when
it has state bit 1, else of Btl_AutoHealRunes and Btl_AutoHealBerryByPlan. 1 or 2 when one was set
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
        if ( plan != 2 || !func_8003050C( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL || target->hp != 0 ) {
            continue;
        }
        if ( ret == 0 && Btl_AutoUseItem( ctx, member, which, 4, id, 4 ) ) {
            ret = 1;
        }
        if ( ret != 0 ) {
            break;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = rudyHealOrder[i];
        if ( !func_8003050C( id ) ) {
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
            if ( ret == 0 && Btl_AutoUseItem( ctx, member, which, 4, id, 7 ) ) {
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

As Btl_JackAllOut, for character 0's list (Btl_ListAutoArms), taking its first entry: masks 4, 1
and 2 when Btl_CountMonsters is 1; else mask 2 (with at least two units, ctx->groups.count), mask 1, and
mask 4 when the Btl_GetRuneIndex slot gives no command. The target comes from the bits and the
mask (element) of id's armDefs record; id is dropped when no unit fits. With an id, also the
command of list entry 4 (else 1)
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
            id = D_8010E6C0[0];
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 1 ) > 0 ) {
                id = D_8010E6C0[0];
            }
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 2 ) > 0 ) {
                id = D_8010E6C0[0];
            }
        }
        if ( id < 0 ) {
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 ) ) {
                j = Btl_GetAutoForce( unit, list, 2 );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    } else {
        if ( ctx->groups.count >= 2 ) {
            if ( Btl_ListAutoArms( 2 ) > 0 ) {
                id = D_8010E6C0[0];
            }
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 1 ) > 0 ) {
                id = D_8010E6C0[0];
            }
        }
        if ( id < 0 ) {
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 )
                 && ( j = Btl_GetAutoForce( unit, list, 2 ) ) != 0 ) {
                entry = j;
                cmd = n;
            } else {
                if ( Btl_ListAutoArms( 4 ) > 0 ) {
                    id = D_8010E6C0[0];
                }
            }
        }
    }
    if ( id >= 0 ) {
        mask = armDefs[id].element;
        if ( armDefs[id].unk_4_2 & 2 ) {
            if ( !func_80072460( ctx, mask, 4 ) ) {
                slot = -1;
                group = -1;
            } else {
                id = -1;
            }
        } else if ( armDefs[id].unk_4_2 & 1 ) {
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
        entry = Btl_GetAutoForce( unit, list, 4 );
        if ( entry == 0 ) {
            entry = Btl_GetAutoForce( unit, list, 1 );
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

u8 rudyBalancedMasks[] = { 4, 1, 2, 0 };

/*
================
Btl_RudyBalanced

As Btl_RudyAllOut, with the list scans of rudyBalancedMasks: first the entry of each mask whose target
(the mask element of its armDefs record) Btl_PickWeakUnit finds, then the first entry of any mask,
then the command of the Btl_GetRuneIndex slot. The target comes from the bits of id's record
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
            id = D_8010E6C0[j];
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
                id = D_8010E6C0[j];
                i = 3;
                break;
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as Btl_JackBalanced: the slot in n's register, the entry in j's
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 ) ) {
                j = Btl_GetAutoForce( unit, list, 2 );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    }
    if ( id >= 0 ) {
        mask = armDefs[id].element;
        if ( armDefs[id].unk_4_2 & 2 ) {
            if ( !func_80072460( ctx, mask, 3 ) ) {
                slot = -1;
                group = -1;
            } else {
                id = -1;
            }
        } else if ( armDefs[id].unk_4_2 & 1 ) {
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
        entry = Btl_GetAutoForce( unit, list, 4 );
        if ( entry == 0 ) {
            entry = Btl_GetAutoForce( unit, list, 1 );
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

Kind 2 of Btl_RudyAutoCmd: Btl_RudyAllOut when Btl_PickUnitByLevel finds a unit of at least the unit's
unk_4->unk_2 + 5, else Btl_RudyBalanced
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

Kind 3 of Btl_RudyAutoCmd: Btl_RudyBalanced when the unit Btl_PickUnitByHp picks has a def->level
of at least the unit's unk_4->unk_2 + 5; else an attack on a unit of the unit's attackElements mask
(Btl_PickWeakUnit), or on the one Btl_PickUnitByHp picks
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

Kind 4 of Btl_RudyAutoCmd: an attack on a unit of the unit's attackElements mask (Btl_PickWeakUnit), or on
the one Btl_PickUnitByHp picks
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

Unless Btl_RudyAutoDefend picks the command: for kind 3 (unk_4->autoBattle), Btl_RudyBalanced, and when
that gives 2, without state bit 43, a command from bit 3 of gameState.forces[0]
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
        n = Btl_GetAutoForce( unit, gameState.forces[0].known, 3 );
        if ( n != 0 ) {
            Btl_SetForce( ctx, 0, n - 1 );
        }
    }
}

/*
================
Btl_RudyAutoCmd

Picks the command of a unit of kind unk_4->autoBattle unless it has one (unk_0 2) or its force is
3: Btl_RudyAutoRecover first, then by the kind Btl_RudyAllOut, Btl_RudyBalanced, Btl_RudyDefense,
Btl_RudySurvival or Btl_RudyReserve
================
*/
void Btl_RudyAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 member;
    s32 which;

    if ( unit->cmd->kind == 2 || unit->force == 3 ) {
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

s16 jackDefendPcts[6] = { 0, 0, 30, 0, 0, 0 };

/*
================
Btl_JackAutoDefend

When the party's unit 1 is down to jackDefendPcts[kind] percent of its unk_10, the list has none
of entries 0..2 and unit 2 can pay for spell 5: has the unit at arg2, arg3 cast it (as
Btl_AutoDefendMember, 8B14C)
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
    if ( Btl_FindAutoItem( 2 ) >= 0 || Btl_FindAutoItem( 1 ) >= 0 || Btl_FindAutoItem( 0 ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 ) == NULL ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp < spellDefs[5].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    Btl_CountDefends( ctx, member );
    return 1;
}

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

As Btl_RudyAutoRecover for the party ids in the order jackHealOrder, with entry 4 of character 1's list
(Btl_ListAutoFastDraws) tried before entry 7 or Btl_AutoHealBerryByPlan; then, unless the unit's force or arg4 is
set, a command from bit 1 of the gameState.forces entry of arg2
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
        if ( plan != 2 || !func_8003050C( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL || target->hp != 0 ) {
            continue;
        }
        if ( ret == 0 && Btl_AutoUseItem( ctx, member, which, 4, id, 4 ) ) {
            ret = 1;
        }
        if ( ret != 0 ) {
            break;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = jackHealOrder[i];
        if ( !func_8003050C( id ) ) {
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
                if ( D_8010E6C0[j] == 4 ) {
                    Btl_SetSkillCmd( ctx, member, which, 4, id, 4, Btl_FindAutoFastDraw( 4 ) );
                    ret = 3;
                }
            }
            if ( ret == 0 && Btl_AutoUseItem( ctx, member, which, 4, id, 7 ) ) {
                ret = 1;
            }
        } else {
            ret = Btl_AutoHealRunes( ctx, unit, member, id, which, plan, ret );
            if ( ret == 0 ) {
                n = Btl_ListAutoFastDraws( 16 );
                for ( j = 0; j < n; j++ ) {
                    listId = D_8010E6C0[j];
                    if ( listId == 4 ) {
                        Btl_SetSkillCmd( ctx, member, which, 4, id, listId, Btl_FindAutoFastDraw( 4 ) );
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
        entry = Btl_GetAutoForce( unit, gameState.forces[member].known, 1 );
        if ( entry != 0 ) {
            Btl_SetForce( ctx, member, entry - 1 );
        }
    }
    return ret;
}

/*
================
Btl_CheckFastDrawTarget

id, or -1 when its kind (id % 16) needs a target there is none of: kinds 14, 8 and 5 mask 9,
kind 11 mask 3 (Btl_PickOpenUnit), kind 12 a group of the unit's unk_F0 mask (Btl_GroupIgnores)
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

As Btl_JackBalanced, with the list scans in a fixed order: masks 4, 1 and 2 when Btl_CountMonsters is 1;
else mask 2 (with at least two units, ctx->groups.count), mask 1, and mask 4 when the rune
(Btl_GetRuneIndex) gives no command. A scan keeps the last entry when Btl_CheckFastDrawTarget allows none, so only an
empty list leaves id at -1. The target bits come from the record of id's kind (id % 16)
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
                id = D_8010E6C0[j];
                if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                    break;
                }
            }
        }
        if ( id < 0 ) {
            n = Btl_ListAutoFastDraws( 1 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = D_8010E6C0[j];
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
                    id = D_8010E6C0[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as Btl_JackBalanced: the slot in n's register, the entry in j's
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 ) ) {
                j = Btl_GetAutoForce( unit, list, 2 );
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
                    id = D_8010E6C0[j];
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
                    id = D_8010E6C0[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as above
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 )
                 && ( j = Btl_GetAutoForce( unit, list, 2 ) ) != 0 ) {
                entry = j;
                cmd = n;
            } else {
                n = Btl_ListAutoFastDraws( 4 );
                if ( n > 0 ) {
                    for ( j = 0; j < n; j++ ) {
                        id = D_8010E6C0[j];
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
        if ( fastDrawDefs[kind].unk_4_2 & 2 ) {
            slot = -1;
            group = -1;
        } else if ( fastDrawDefs[kind].unk_4_2 & 1 ) {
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
            entry = Btl_GetAutoForce( unit, list, 1 );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoFastDraw( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, 3 );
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

u8 jackBalancedMasks[] = { 4, 1, 2, 0 };

/*
================
Btl_JackBalanced

Picks a command of character 1's list (Btl_ListAutoFastDraws) for the masks jackBalancedMasks, the first entry
Btl_CheckFastDrawTarget allows, with its target by the bits of its fastDrawDefs record; else the command of
the Btl_GetRuneIndex slot (Btl_SetGuardianCmd), else a plain one (Btl_SetAttackCmd). Returns 3, 4, or 1
or 2 by how it found the target. Unless arg4 is set, also the command of the list entry of arg2
(Btl_GetAutoForce)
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
            if ( D_8010E6C0[j] < 16 && Btl_CheckFastDrawTarget( ctx, unit, id = D_8010E6C0[j] ) != -1 ) {
                i = 3;
                break;
            }
        }
    }
    if ( id < 0 ) {
        // RULE-EXCEPTION: R30, retail keeps the slot in the register of n ($s2) and the entry in
        // that of j ($s0); separate locals take other registers and change the code
        n = Btl_GetRuneIndex( unit );
        if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 ) ) {
            j = Btl_GetAutoForce( unit, list, 2 );
            if ( j != 0 ) {
                entry = j;
                cmd = n;
            }
        }
    }
    if ( id >= 0 ) {
        if ( fastDrawDefs[id].unk_4_2 & 2 ) {
            slot = -1;
            group = -1;
        } else if ( fastDrawDefs[id].unk_4_2 & 1 ) {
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
            entry = Btl_GetAutoForce( unit, list, 1 );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoFastDraw( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, 3 );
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

Btl_JackAllOut when Btl_PickUnitByLevel finds a unit of at least the unit's unk_4->unk_2 + 3, else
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
