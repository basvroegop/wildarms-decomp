// 858BC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define FUNC_8007EA84_UNPROTOTYPED  // func_80096504 (R25, decision A)

#include "common.h"
#include "main/main.h"
#include <rand.h>
#include <libgs.h>

s16 partySize;                      /* .sbss commons: this unit reaches them through $gp */
UnkTmdConv_80097728 *D_800D2F84;

// this unit's .sdata
s16 D_800D28C0[4] = { 2, 1, 0, 0 };     /* party ids in the order func_80099954 tries them */
s16 D_800D28C8[4] = { 1, 2, 0, 0 };

/*
================
func_8009648C

Window handler 1 (open)
================
*/
void func_8009648C( menuWindow_t *win )
{
    win->mode = 400;
    win->top = 0;
    win->cursor[0] = 0;
    Menu_OpenWindow( win, D_800D2B20_panels, 0 );
    func_800458BC( menuState->slot );
}

/*
================
func_800964DC

Window handler 2 (release): releases the window and its 0 panels
================
*/
void func_800964DC( menuWindow_t *win )
{
    Menu_CloseWindow( win, D_800D2B20_panels, 0 );
}

/*
================
func_80096504

Window handler 3 (update): the four commands of the current party member (bits of its
gameState.unk_414 entry; no more than the unit's forceLevel). A pick sets the unit's force and
the result by command and member; the help text of the command under the cursor (forceHelp)
================
*/
s32 func_80096504( menuWindow_t *win )
{
    btlUnit_t           *unit;
    gameChar_t          *ch;
    UnkEntry_801341EC   *cmds;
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
    cmds = &gameState.unk_414[id];
    switch ( Menu_MoveCursor( win, 4, 4, 1, 0 ) ) {
    case -1:
        cursor = win->cursor[0];
        if ( prev != cursor || Menu_IsHelpClosed() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        if ( ( cmds->unk_0 >> win->cursor[0] & 1 ) && win->cursor[0] < unit->forceLevel ) {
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
    if ( cursor >= 0 && !( win->flags & WINF_HOVER ) && ( cmds->unk_0 >> win->cursor[0] & 1 ) ) {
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
func_8009693C

Window handler 4 (draw): the icons and names of the four commands of the current party member
(func_80096504). A command it lacks shows forceNames[12]; a command it has is grey (6) when its
tool is missing (command 1, or 2 of member 2) or it is past the unit's forceLevel, else in the text
colour textColour. In mode 400 it also draws the cursor box on the selected row
================
*/
void func_8009693C( menuWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes below clut (make eucheck: source); RECT is the window
    // frame's placement type (unkWindowFrame_t.unk_8). R36: declared, unused
    RECT                rect;
    btlCtx_t            *ctx = btlCtx;
    s32                 id = partyList.ids[menuState->slot];
    s32                 clut[4] = { 8, 1, 6, 6 };
    // func_80096504 sets ch the same way and reads its tool (decision O); EU (cdk) forms cmds
    // from this base + 0x400 and is exact with it only (make eucheck). R36: dead here
    gameChar_t          *ch = &gameState.chars[id];
    UnkEntry_801341EC   *cmds = &gameState.unk_414[id];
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
            if ( cmds->unk_0 >> i & 1 ) {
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

RECT D_800CA518_rects[] = {};
menuWindowHandler_t D_800CA518[6] = {
    Menu_WinSetup,
    func_8009648C,
    func_800964DC,
    func_80096504,
    func_8009693C,
    Menu_WinDrawPanels
};

/*
================
func_80096BE8

Window message dispatcher: runs handler msg of D_800CA518
================
*/
void func_80096BE8( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800CA518[msg]( win, arg2, arg3, D_800D2B20_panels, D_800CA518_rects, 0, 2 );
}

/*
================
func_80096C44

Starts the conversion: the TMD's header and first object, the model data's header and block
table
================
*/
void func_80096C44( void )
{
    UnkTmdConv_80097728 *conv = D_800D2F84;

    conv->unk_10 = conv->unk_0;
    conv->unk_14 = (struct TMD_STRUCT *)( conv->unk_0 + 3 );
    conv->unk_28 = (UnkTexFile_80097728 *)conv->unk_4;
    conv->unk_2C = (u_long *)( conv->unk_4 + 12 );
}

/*
================
func_80096C78

Counts the TMD's primitives, vertices and normals, and sizes the block table: per object a
block count, one block per run of a primitive mode. R36: unk_1C is set once per object here,
so the runs follow the mode of the object's first primitive (func_800974E4 sets it per
primitive)
================
*/
void func_80096C78( void )
{
    u_long  i;
    u_long  j;
    u_long  *count;
    u8      mode;

    D_800D2F84->unk_20 = 0;
    D_800D2F84->unk_24 = 0;
    D_800D2F84->unk_26 = 0;
    for ( i = 0; i < D_800D2F84->unk_10[2]; i++ ) {
        D_800D2F84->unk_20 += D_800D2F84->unk_14->primn;
        D_800D2F84->unk_24 += D_800D2F84->unk_14->vern;
        D_800D2F84->unk_26 += D_800D2F84->unk_14->norn;
        D_800D2F84->unk_14++;
    }

    D_800D2F84->unk_18 = (u8 *)D_800D2F84->unk_14;
    D_800D2F84->unk_14 = (struct TMD_STRUCT *)( D_800D2F84->unk_0 + 3 );
    *D_800D2F84->unk_2C = D_800D2F84->unk_10[2];
    D_800D2F84->unk_2C++;
    for ( i = 0; i < D_800D2F84->unk_10[2]; i++ ) {
        D_800D2F84->unk_1C = D_800D2F84->unk_18;
        count = D_800D2F84->unk_2C;
        *count = 0;
        D_800D2F84->unk_2C++;
        mode = 0xFF;
        for ( j = 0; j < D_800D2F84->unk_14->primn; j++ ) {
            if ( D_800D2F84->unk_1C[3] != mode ) {
                ( *count )++;
                D_800D2F84->unk_2C++;
                mode = D_800D2F84->unk_1C[3];
            }
            D_800D2F84->unk_18 += 4;
            switch ( mode & 0xFC ) {
            case 0x20:
                D_800D2F84->unk_18 += sizeof( UnkTmdF3_80096FA4 );
                break;
            case 0x24:
                D_800D2F84->unk_18 += sizeof( UnkTmdTF3_8009706C );
                break;
            case 0x30:
                D_800D2F84->unk_18 += sizeof( UnkTmdG3_800971C8 );
                break;
            case 0x34:
                D_800D2F84->unk_18 += sizeof( UnkTmdTG3_80097320 );
                break;
            }
        }
        D_800D2F84->unk_14++;
    }

    D_800D2F84->unk_34 = (u8 *)D_800D2F84->unk_2C;
    D_800D2F84->unk_18 = (u8 *)D_800D2F84->unk_14;
    D_800D2F84->unk_14 = (struct TMD_STRUCT *)( D_800D2F84->unk_0 + 3 );
    D_800D2F84->unk_2C = (u_long *)( D_800D2F84->unk_4 + 12 );
    D_800D2F84->unk_28->unk_0 = 0x42;
    D_800D2F84->unk_28->unk_4 = D_800D2F84->unk_34 - D_800D2F84->unk_4;
}

/*
================
func_80096F0C

tpage with its x (x & 0x3FF) / 64 and its y bit from y, each unless -1. R36: the y bit is
or-ed in as y & 0x100, not shifted down to bit 4 as getTPage does
================
*/
u16 func_80096F0C( u16 tpage, s16 x, s16 y )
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
func_80096F54

clut with its x (for a CLUT texture page, bits 0x180 of tpage) and its y moved to x, y as
getClut packs them, each unless -1
================
*/
u16 func_80096F54( u16 tpage, u16 clut, s16 x, s16 y )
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
func_80096FA4

Writes a TMD flat triangle (mode 0x20) as a kind 0xC record: two POLY_F3 with GPU code code
and the offsets of its vertices
================
*/
void func_80096FA4( s32 code )
{
    UnkTmdF3_80096FA4   *src = (UnkTmdF3_80096FA4 *)D_800D2F84->unk_18;
    btlMeshF3_t         *rec = (btlMeshF3_t *)D_800D2F84->unk_34;

    rec->unk_0[0].tag = 4 << 24;
    rec->unk_0[0].code = code;
    rec->unk_0[1].tag = 4 << 24;
    rec->unk_0[1].code = code;
    setRGB0( &rec->unk_0[0], src->r0, src->g0, src->b0 );
    setRGB0( &rec->unk_0[1], src->r0, src->g0, src->b0 );
    rec->unk_28[0] = D_800D2F84->unk_22 + src->v0 * 8;
    rec->unk_28[1] = D_800D2F84->unk_22 + src->v1 * 8;
    rec->unk_28[2] = D_800D2F84->unk_22 + src->v2 * 8;
    D_800D2F84->unk_18 += sizeof( UnkTmdF3_80096FA4 );
    D_800D2F84->unk_34 += sizeof( btlMeshF3_t );
}

/*
================
func_8009706C

Writes a TMD flat textured triangle (mode 0x24) as a kind 0x8 record: two POLY_FT3 with GPU
code code, grey, with the texture page and CLUT of func_80096F0C and func_80096F54. R36: it
leaves the record's vertex offsets unwritten
================
*/
void func_8009706C( s32 code )
{
    UnkTmdTF3_8009706C  *src = (UnkTmdTF3_8009706C *)D_800D2F84->unk_18;
    btlMeshFT3_t        *rec = (btlMeshFT3_t *)D_800D2F84->unk_34;
    u16                 tpage;
    u16                 clut;

    rec->unk_0[0].tag = 7 << 24;
    rec->unk_0[0].code = code;
    rec->unk_0[1].tag = 7 << 24;
    rec->unk_0[1].code = code;
    tpage = func_80096F0C( src->tpage, D_800D2F84->unk_8, D_800D2F84->unk_A );
    clut = func_80096F54( src->tpage, src->clut, D_800D2F84->unk_C, D_800D2F84->unk_E );
    rec->unk_0[0].tpage = tpage;
    rec->unk_0[1].tpage = tpage;
    rec->unk_0[0].clut = clut;
    rec->unk_0[1].clut = clut;
    setUV3( &rec->unk_0[0], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setUV3( &rec->unk_0[1], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setRGB0( &rec->unk_0[0], 0x80, 0x80, 0x80 );
    setRGB0( &rec->unk_0[1], 0x80, 0x80, 0x80 );
    D_800D2F84->unk_18 += sizeof( UnkTmdTF3_8009706C );
    D_800D2F84->unk_34 += sizeof( btlMeshFT3_t );
}

/*
================
func_800971C8

Writes a TMD gouraud triangle (mode 0x30) as a kind 0xE record: two POLY_G3 with GPU code code
and the offsets of its vertices
================
*/
void func_800971C8( s32 code )
{
    UnkTmdG3_800971C8   *src = (UnkTmdG3_800971C8 *)D_800D2F84->unk_18;
    btlMeshG3_t         *rec = (btlMeshG3_t *)D_800D2F84->unk_34;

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
    rec->unk_38[0] = D_800D2F84->unk_22 + src->v0 * 8;
    rec->unk_38[1] = D_800D2F84->unk_22 + src->v1 * 8;
    rec->unk_38[2] = D_800D2F84->unk_22 + src->v2 * 8;
    D_800D2F84->unk_18 += sizeof( UnkTmdG3_800971C8 );
    D_800D2F84->unk_34 += sizeof( btlMeshG3_t );
}

/*
================
func_80097320

Writes a TMD gouraud textured triangle (mode 0x34) as a kind 0xA record: two POLY_GT3 with GPU
code code, grey, with the texture page and CLUT of func_80096F0C and func_80096F54, and the
offsets of its vertices
================
*/
void func_80097320( s32 code )
{
    UnkTmdTG3_80097320  *src = (UnkTmdTG3_80097320 *)D_800D2F84->unk_18;
    btlMeshGT3_t        *rec = (btlMeshGT3_t *)D_800D2F84->unk_34;
    u16                 tpage;
    u16                 clut;

    rec->unk_0[0].tag = 9 << 24;
    rec->unk_0[0].code = code;
    rec->unk_0[1].tag = 9 << 24;
    rec->unk_0[1].code = code;
    tpage = func_80096F0C( src->tpage, D_800D2F84->unk_8, D_800D2F84->unk_A );
    clut = func_80096F54( src->tpage, src->clut, D_800D2F84->unk_C, D_800D2F84->unk_E );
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
    rec->unk_50[0] = D_800D2F84->unk_22 + src->v0 * 8;
    rec->unk_50[1] = D_800D2F84->unk_22 + src->v1 * 8;
    rec->unk_50[2] = D_800D2F84->unk_22 + src->v2 * 8;
    D_800D2F84->unk_18 += sizeof( UnkTmdTG3_80097320 );
    D_800D2F84->unk_34 += sizeof( btlMeshGT3_t );
}

/*
================
func_800974E4

Writes the TMD's primitives as records: per object and per run of a primitive mode a block
(its header, then its records), with the blocks' offsets in the block table
================
*/
void func_800974E4( void )
{
    u_long  i;
    u_long  j;
    s32     mode;

    D_800D2F84->unk_22 = 0;
    *D_800D2F84->unk_2C = D_800D2F84->unk_10[2];
    D_800D2F84->unk_2C++;
    for ( i = 0; i < D_800D2F84->unk_10[2]; i++ ) {
        mode = 0xFF;
        D_800D2F84->unk_2C++;
        for ( j = 0; j < D_800D2F84->unk_14->primn; j++ ) {
            D_800D2F84->unk_1C = D_800D2F84->unk_18;
            if ( D_800D2F84->unk_1C[3] != mode ) {
                *D_800D2F84->unk_2C = D_800D2F84->unk_34 - D_800D2F84->unk_4;
                D_800D2F84->unk_2C++;
                mode = D_800D2F84->unk_1C[3];
                D_800D2F84->unk_30 = (btlMeshBlock_t *)D_800D2F84->unk_34;
                D_800D2F84->unk_30->unk_0 = 0;
                D_800D2F84->unk_34 += sizeof( btlMeshBlock_t );
            }
            D_800D2F84->unk_18 += 4;
            switch ( mode & 0xFC ) {
            case 0x20:
                D_800D2F84->unk_30->unk_2 = 0xC;
                func_80096FA4( mode );
                break;
            case 0x24:
                D_800D2F84->unk_30->unk_2 = 0x8;
                func_8009706C( mode );
                break;
            case 0x30:
                D_800D2F84->unk_30->unk_2 = 0xE;
                func_800971C8( mode );
                break;
            case 0x34:
                D_800D2F84->unk_30->unk_2 = 0xA;
                func_80097320( mode );
                break;
            }
            D_800D2F84->unk_30->unk_0++;
        }
        D_800D2F84->unk_22 += D_800D2F84->unk_14->vern * 8;
        D_800D2F84->unk_14++;
    }
}

/*
================
func_80097728

Converts the TMD tmd into model data at out, with the work area conv; the texture page and
CLUT positions override the TMD's unless -1. Sets *arg0 to the TMD's normals (after its
vertices), or NULL. Returns the end of the records, rounded up. R36: the rounding adds
(4 - end % 4) * 4, not 4 - end % 4
================
*/
s32 func_80097728( u8 **arg0, u_long *tmd, u8 *out, UnkTmdConv_80097728 *conv, s16 tpx, s16 tpy,
                   s16 clutx, s16 cluty )
{
    s32 end;

    D_800D2F84 = conv;
    conv->unk_0 = tmd;
    conv->unk_4 = out;
    conv->unk_8 = tpx;
    conv->unk_A = tpy;
    conv->unk_C = clutx;
    conv->unk_E = cluty;
    func_80096C44();
    func_80096C78();
    func_800974E4();
    D_800D2F84->unk_28->unk_8 = D_800D2F84->unk_18 - D_800D2F84->unk_4;
    D_800D2F84->unk_18 += D_800D2F84->unk_24 * 8;
    if ( D_800D2F84->unk_26 == 0 ) {
        *arg0 = NULL;
    } else {
        *arg0 = D_800D2F84->unk_18;
    }
    end = (s32)D_800D2F84->unk_34;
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
func_80097844

The default command pick: with the chance D_800DD450[0] in 100 a command CMD_RUN_AWAY (with the
chance D_800DD450[1]) or CMD_RESTLESS; else entry D_800D2D34 when it is set; else a slot of unk_6C
by a roll weighted with D_800DD430, the unit paying for a spell; an empty slot or slot 7 ends it
with a command 0xFF
================
*/
void func_80097844( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 i;
    s32 sum;
    s32 id;
    u8  roll;

    if ( Btl_Chance( 100, D_800DD450[0] ) ) {
        if ( Btl_Chance( 100, D_800DD450[1] ) ) {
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
            if ( unit->def->unk_6C[i] == D_800D2D34 ) {
                unit->cmd->unk_2 = i;
                return;
            }
        }
    }
    sum = 0;
    roll = rand() % 100 + 1;
    for ( i = 0; i < 8; i++ ) {
        if ( D_800DD430[i] == 0 ) {
            continue;
        }
        id = unit->def->unk_6C[i];
        sum += D_800DD430[i];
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
        unit->cmd->action = unit->def->unk_6C[i];
        unit->cmd->unk_2 = i;
        return;
    }
}

/*
================
func_80097AC8

Copies the unit's eight unk_74 flags and its two unk_6A bytes to D_800DD430 and D_800DD450
================
*/
void func_80097AC8( btlUnit_t *unit )
{
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        D_800DD430[i] = unit->def->unk_74[i];
    }
    for ( i = 0; i < 2; i++ ) {
        D_800DD450[i] = unit->def->unk_6A[i];
    }
}

/*
================
func_80097B30

1 when the highest level in the party plus 1, less arg0, is at least arg1
================
*/
s32 func_80097B30( u8 arg0, u8 arg1 )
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
    return level - arg0 >= arg1;
}

/*
================
func_80097BD0

With a chance in 100, makes the unit's command entry slot of unk_6C: 0xFD when the entry has
no flag 0x2 (Btl_IsEnemySkillSpell), 0xFE when it has and the unit can pay for it; 1 when it did
================
*/
s32 func_80097BD0( btlUnit_t *unit, s32 slot, s32 chance )
{
    s32 ok;
    s32 id;

    ok = 0;
    id = unit->def->unk_6C[slot];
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
func_80097C98

D_800CA530 handler 0
================
*/
s32 func_80097C98( btlCtx_t *ctx, btlUnit_t *unit )
{
    return 0;
}

/*
================
func_80097CA0

D_800CA530 handler 1
================
*/
s32 func_80097CA0( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( func_80097B30( unit->def->level, 10 ) ) {
        D_800DD450[0] = 50;
        D_800DD450[1] = 75;
    }
    return 0;
}

/*
================
func_80097CEC

D_800CA530 handler 2
================
*/
s32 func_80097CEC( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( func_80097B30( unit->def->level, 2 ) ) {
        ok = func_80097BD0( unit, 0, 50 );
    }
    return ok;
}

/*
================
func_80097D48

D_800CA530 handler 3: lists the party ids, shuffles them and sorts them by the characters'
unk_4 (lowest first); then, from the first (three times in four, or with one) or else the
second, gives the unit's command the first of them Btl_IsStandingAt accepts (unk_6, flag 0x1 of
unk_3)
================
*/
s32 func_80097D48( btlCtx_t *ctx, btlUnit_t *unit )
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
func_80097FDC

D_800CA530 handler 4
================
*/
s32 func_80097FDC( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( ctx->rounds >= 3 ) {
        D_800DD450[0] = 80;
        D_800DD450[1] = 100;
    }
    return 0;
}

/*
================
func_80098010

D_800CA530 handler 5
================
*/
s32 func_80098010( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->maxHp / 2 >= unit->hp ) {
        if ( !func_80097BD0( unit, 0, 80 ) ) {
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
func_800980C4

D_800CA530 handler 6
================
*/
s32 func_800980C4( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->hp == unit->maxHp ) {
        ok = func_80097BD0( unit, 0, 100 );
    } else if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        ok = func_80097BD0( unit, 0, 75 );
    }
    return ok;
}

/*
================
func_80098138

D_800CA530 handler 7
================
*/
s32 func_80098138( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->maxHp / 2 >= unit->hp ) {
        D_800DD430[0] += 25;
    }
    if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        D_800DD430[0] += 25;
    }
    return 0;
}

/*
================
func_800981C8

D_800CA530 handler 8
================
*/
s32 func_800981C8( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( unit->maxHp / 10 * 2 >= unit->hp ) {
        ok = func_80097BD0( unit, 0, 100 );
    }
    return ok;
}

/*
================
func_80098224

D_800CA530 handler 9
================
*/
s32 func_80098224( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 ok;

    ok = 0;
    if ( ( ctx->flags & 3 ) == 2 ) {
        ok = func_80097BD0( unit, 0, 75 );
    }
    return ok;
}

UnkAiFn_80098264 D_800CA530[10] = {
    func_80097C98,
    func_80097CA0,
    func_80097CEC,
    func_80097D48,
    func_80097FDC,
    func_80098010,
    func_800980C4,
    func_80098138,
    func_800981C8,
    func_80098224
};

/*
================
func_80098264

Picks the unit's command: resets it (func_80097AC8), runs the unit's D_800CA530 handler, and
when that picks none, func_80097844
================
*/
void func_80098264( btlCtx_t *ctx, btlUnit_t *unit )
{
    unit->cmd->unk_3 = 0;
    func_80097AC8( unit );
    if ( !D_800CA530[unit->def->unk_80[0]]( ctx, unit ) ) {
        func_80097844( ctx, unit );
    }
}

/*
================
func_800982E0

Picks the target slot (unk_6) of the unit's command unless it has one (flag 0x1 of unk_3): for
group 4 (the party), Btl_FindBadOmen's pick or the first of the shuffled party that
Btl_IsStandingAt accepts; for the current group, half the time the current slot; else a random
unit of the group
================
*/
void func_800982E0( btlCtx_t *ctx, btlUnit_t *unit )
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
func_8009856C

Picks the target group (unk_4) of the unit's command by the target bits of its entry
(Game_GetSpellTarget for 0xFE, Btl_GetEnemySkillTarget for 0xFD): the party (4), the unit's own side (-1), or
half the time the current group and else a random one of ctx->groups.ids; then its slot
(func_800982E0), or -1 for the whole group. R36: an implicit-int definition that falls off its
end, as retail does: it keeps $v0 live at the exits (the switch's default branch leaves its
delay slot empty), so it is written s32 with no return value
================
*/
s32 func_8009856C( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 bits;
    s32 group;

    switch ( unit->cmd->kind ) {
    case 0xFF:
        unit->cmd->targetGroup = 4;
        func_800982E0( ctx, unit );
        break;
    case 0xFE:
        bits = Game_GetSpellTarget( unit->cmd->action );
        if ( bits & 0x7 ) {
            unit->cmd->targetGroup = 4;
        } else if ( bits & 0x18 ) {
            if ( Btl_Chance( 100, 50 ) ) {
                group = ctx->group;
            } else {
                // RULE-EXCEPTION: R30, as func_800982E0: one register for the list position
                // and the group it holds
                group = ctx->groups.count != 0 ? rand() % ctx->groups.count : 0;
                group = ctx->groups.ids[group];
            }
            unit->cmd->targetGroup = group;
        }
        if ( bits & 0xB ) {
            unit->cmd->targetSlot = -1;
        } else {
            func_800982E0( ctx, unit );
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
            func_800982E0( ctx, unit );
        }
        break;
    }
}

u8 D_800CA558[] = { 7, 4, 1, 2, 6, 5, 3, 0, 0xFF };

/*
================
func_800987B8

Lists in D_8010E6C0 (counts in D_80104E00) the entries of character 0's list
(gameState.arms) in the order of D_800CA558 that it has and whose armDefs bits match
mask, each kind sorted by Game_GetArmAttack (97C70), highest first; returns how many
================
*/
s32 func_800987B8( s32 mask )
{
    s32 n;
    s32 k;
    s32 i;
    s32 j;
    s32 value;
    u8  id;

    n = 0;
    for ( k = 0; D_800CA558[k] != 0xFF; k++ ) {
        for ( i = 0; i < 8; i++ ) {
            id = gameState.arms[i].id;
            if ( id == 0xFF || id != D_800CA558[k] ) {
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
                if ( Game_GetArmAttack( func_80098998( D_8010E6C0[j - 1] ) ) >= value ) {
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
func_80098998

The last slot of character 0's list (gameState.arms) that holds id with a nonzero unk_4,
-1 for none
================
*/
s32 func_80098998( s32 id )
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

u8 D_800CA564[][3] = {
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

INCLUDE_ASM("asm/main/nonmatchings/858BC", func_800989F0);
#ifdef NON_MATCHING
/*
================
func_800989F0

Lists in D_8010E6C0 (costs in D_80104E00) the entries of character 1's list
(gameState.fastDraws) it can pay for, in the order of a random column of D_800CA564 whose row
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
s32 func_800989F0( s32 mask )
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
    for ( row = 0; D_800CA564[row][col] != 0xFF; row++ ) {
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id != 0xFF
                 && ( ( id = gameState.fastDraws[i].id ) & 0xF ) == D_800CA564[row][col] ) {
                D_8010E6C0[n] = id;
                D_80104E00[n] = gameState.fastDraws[i].cost;
                if ( D_80104E00[n] <= gameState.chars[CHAR_JACK].mp
                     && ( D_800CA564[row][2] & mask ) ) {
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
func_80098B30

The last slot of character 1's list (gameState.fastDraws) whose entry has id in its low four
bits and a cost (unk_1) within the character's mp; -1 for none
================
*/
s32 func_80098B30( s32 id )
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

u8 D_800CA5A0[][4] = {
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
func_80098BBC

Lists in D_8010E6C0 (costs in D_80104E00) the spells of character 2 (gameState.spells) that
it can pay for and whose spellDefs bits match mask, in the order of a random column of
D_800CA5A0; returns how many. None when the character's autoBattle is 5 ("Reserve") or it has flag 0x20
================
*/
s32 func_80098BBC( s32 mask )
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
    for ( row = 0; D_800CA5A0[row][col] != 0xFF; row++ ) {
        for ( i = 0; i < 64; i++ ) {
            id = gameState.spells[i];
            if ( id != 0xFF && id == D_800CA5A0[row][col] ) {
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
func_80098D48

The last slot of character 2's list (gameState.spells) that holds spell id with its cost
(spellDefs[id].cost) within the character's mp; -1 for none, and when the character's
autoBattle is 5 ("Reserve") or it has flag 0x20
================
*/
s32 func_80098D48( s32 id )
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
func_80098E9C

Copies the entry lists gameState.items and itemCounts to D_8010E6C0 and D_80104E00, and returns
the last slot that holds id with a nonzero count, or -1 (also when Btl_GetItemCountLeft gives none)
================
*/
s32 func_80098E9C( s32 id )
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
func_80098F48

arg2 when the unit's forceLevel reaches it and bit arg2 - 1 of arg1 is set, else 0
================
*/
s32 func_80098F48( btlUnit_t *unit, s32 arg1, s32 arg2 )
{
    s32 ret;

    ret = 0;
    if ( unit->forceLevel >= arg2 ) {
        ret = ( arg1 >> ( arg2 - 1 ) ) & 1 ? arg2 : 0;
    }
    return ret;
}

/*
================
func_80098F78

Has the unit at group, slot use entry when the list holds it (func_80098E9C); 1 when it does
================
*/
s32 func_80098F78( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3, s32 id, s32 entry )
{
    s32 ok;
    s32 slot;

    ok = 0;
    slot = func_80098E9C( entry );
    if ( slot >= 0 ) {
        Btl_SetItemCmd( ctx, arg1, arg2, arg3, id, entry, slot, 0 );
        ok = 1;
    }
    return ok;
}

/*
================
func_8009901C

Unless ret is set: entry 1 when the target misses 1000 or more of its unk_10, else entry 0
================
*/
s32 func_8009901C( btlCtx_t *ctx, btlUnit_t *target, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret )
{
    if ( ret == 0 ) {
        if ( target->maxHp - target->hp >= 1000 && func_80098F78( ctx, arg2, arg4, 4, id, 1 ) ) {
            ret = 1;
        }
        if ( ret == 0 && func_80098F78( ctx, arg2, arg4, 4, id, 0 ) ) {
            ret = 1;
        }
    }
    return ret;
}

/*
================
func_800990E8

Unless ret is set: entry 2 when the target misses 3000 or more of its unk_10, entry 0 when it
misses less than 500, else entry 1
================
*/
s32 func_800990E8( btlCtx_t *ctx, btlUnit_t *target, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret )
{
    if ( ret == 0 ) {
        if ( target->maxHp - target->hp >= 3000 && func_80098F78( ctx, arg2, arg4, 4, id, 2 ) ) {
            ret = 1;
        }
        if ( ret == 0 && target->maxHp - target->hp < 500
             && func_80098F78( ctx, arg2, arg4, 4, id, 0 ) ) {
            ret = 1;
        }
        if ( ret == 0 && func_80098F78( ctx, arg2, arg4, 4, id, 1 ) ) {
            ret = 1;
        }
    }
    return ret;
}

/*
================
func_8009920C

func_8009901C for arg2 2; else, unless ret is set, entry 0 when the target misses less than
500 of its unk_10
================
*/
s32 func_8009920C( btlCtx_t *ctx, btlUnit_t *target, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret )
{
    if ( arg2 == 2 ) {
        ret = func_8009901C( ctx, target, 2, id, arg4, kind, ret );
    } else if ( ret == 0 && target->maxHp - target->hp < 500
                && func_80098F78( ctx, arg2, arg4, 4, id, 0 ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
func_800992A8

func_800990E8 for kind 2, func_8009920C for kind 4, else func_8009901C
================
*/
s32 func_800992A8( btlCtx_t *ctx, btlUnit_t *target, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret )
{
    if ( kind == 2 ) {
        ret = func_800990E8( ctx, target, arg2, id, arg4, kind, ret );
    } else if ( kind == 4 ) {
        ret = func_8009920C( ctx, target, arg2, id, arg4, kind, ret );
    } else {
        ret = func_8009901C( ctx, target, arg2, id, arg4, kind, ret );
    }
    return ret;
}

/*
================
func_80099324

Unless ret is set, for a unit whose rune is ITEM_LOVE_RUNE: by bits of the gameState.unk_414
entry (func_80098F48), sets the command of the unit at arg2, arg4 (Btl_SetGuardianCmd, Btl_SetForce):
0x27 from bit 3 of entry 2 for arg2 2, else 0x12 from bit 2 of entry arg2; then 2
================
*/
s32 func_80099324( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret )
{
    s32 n;

    if ( ret == 0 && unit->chr->equip[EQUIP_RUNE] == ITEM_LOVE_RUNE ) {
        if ( arg2 == 2 && ( n = func_80098F48( unit, gameState.unk_414[2].unk_0, 3 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, 2, arg4, 0x27 );
            Btl_SetForce( ctx, 2, n - 1 );
            ret = 2;
        } else if ( ( n = func_80098F48( unit, gameState.unk_414[arg2].unk_0, 2 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, arg2, arg4, 0x12 );
            Btl_SetForce( ctx, arg2, n - 1 );
            ret = 2;
        }
    }
    return ret;
}

/*
================
func_80099430

Unless ret is set, for a unit whose rune is ITEM_LIFE_RUNE: by bits of the gameState.unk_414
entry (func_80098F48), sets the command of the unit at arg2, arg4 (Btl_SetGuardianCmd, Btl_SetForce):
0x25 from bit 3 of entry 2 for arg2 2, else 0x10 from bit 2 of entry arg2; then 2
================
*/
s32 func_80099430( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret )
{
    s32 n;

    if ( ret == 0 && unit->chr->equip[EQUIP_RUNE] == ITEM_LIFE_RUNE ) {
        if ( arg2 == 2 && ( n = func_80098F48( unit, gameState.unk_414[2].unk_0, 3 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, 2, arg4, 0x25 );
            Btl_SetForce( ctx, 2, n - 1 );
            ret = 2;
        } else if ( ( n = func_80098F48( unit, gameState.unk_414[arg2].unk_0, 2 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, arg2, arg4, 0x10 );
            Btl_SetForce( ctx, arg2, n - 1 );
            ret = 2;
        }
    }
    return ret;
}

/*
================
func_8009953C

func_80099324, then func_80099430
================
*/
s32 func_8009953C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret )
{
    ret = func_80099324( ctx, unit, arg2, id, arg4, kind, ret );
    return func_80099430( ctx, unit, arg2, id, arg4, kind, ret );
}

void func_800995D0(void) {
}

void func_800995D8(void) {
}

/*
================
func_800995E0

Starts the unit's turn (Btl_ClearCmds) and, without state bits 3, 8, 4 or 22, picks its
command by its unk_0: func_8009A6B4, func_8009BA8C (8ACEC) or Btl_CeciliaAutoTurn (8B14C). R36: an
implicit-int definition that falls off its end, as retail does: it keeps $v0 live at the exits
(the early-out branch leaves its delay slot empty), so it is written s32 with no return value
================
*/
s32 func_800995E0( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_ClearCmds( 0, 4, unit->slot );
    if ( Btl_TestBit( unit->stateBits, UST_NULLIFY ) || Btl_TestBit( unit->stateBits, UST_SLEEP )
         || Btl_TestBit( unit->stateBits, UST_CONFUSION ) || Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        return;
    }
    switch ( unit->slot ) {
    case 0:
        func_8009A6B4( ctx, unit );
        break;
    case 1:
        func_8009BA8C( ctx, unit );
        break;
    case 2:
        Btl_CeciliaAutoTurn( ctx, unit );
        break;
    }
}

/*
================
func_800996D8

Picks the command of a unit without its own picker (Btl_AutoCmd, 5BA18): none with state bit
3 or 8; with bit 4, or bit 22 and no command yet, an attack on the unit Btl_PickUnitByHp picks;
else by the unit's unk_0: func_8009A784, func_8009BBFC (8ACEC) or Btl_CeciliaAutoCmd (8B14C).
R36: an implicit-int definition that falls off its end, as retail does: Btl_AutoCmd returns
what is left in $v0
================
*/
s32 func_800996D8( btlCtx_t *ctx, btlUnit_t *unit )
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
        func_8009A784( ctx, unit );
        break;
    case 1:
        func_8009BBFC( ctx, unit );
        break;
    case 2:
        Btl_CeciliaAutoCmd( ctx, unit );
        break;
    }
}

s16 D_800CA5F8[6] = { 10, 20, 30, 30, 30, 0 };

/*
================
func_80099810

As func_8009A8E8, for the party's unit 0 and the percentages D_800CA5F8
================
*/
s32 func_80099810( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 kind = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 0 );

    if ( target == NULL || D_800CA5F8[kind] == 0 ) {
        return 0;
    }
    if ( target->maxHp * D_800CA5F8[kind] / 100 < target->hp ) {
        return 0;
    }
    if ( func_80098E9C( 2 ) >= 0 || func_80098E9C( 1 ) >= 0 || func_80098E9C( 0 ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 ) == NULL ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp < spellDefs[5].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, arg2, arg3 );
    Btl_CountDefends( ctx, arg2 );
    return 1;
}

s16 D_800CA604[5][3] = {
    { 10, 20, 20 },
    { 25, 25, 25 },
    { 60, 60, 60 },
    { 20, 20, 20 },
    { 10, 20, 20 }
};

/*
================
func_80099954

Puts party ids 1 and 2 in a random order before 0 (D_800D28C0), then: for kind 3
(unk_4->autoBattle), entry 4 on the first of them that is down (unk_C 0); else, for the first one
down to D_800CA604[kind][id] percent of its unk_10, a command of func_80099430 or entry 7 when
it has state bit 1, else of func_8009953C and func_800992A8. 1 or 2 when one was set
================
*/
s32 func_80099954( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 ret;
    s32 kind;
    s32 i;
    s32 id;
    s32 pct;
    btlUnit_t *target;

    ret = 0;
    kind = unit->chr->autoBattle - 1;
    // RULE-EXCEPTION: R30, retail keeps the random bit in the loop counter's register ($s3,
    // which only a value live across calls gets), so one variable holds both
    i = rand() & 1;
    D_800D28C0[0] = i + 1;
    D_800D28C0[1] = ( i ^ 1 ) + 1;

    for ( i = 0; i < 3; i++ ) {
        id = D_800D28C0[i];
        if ( kind != 2 || !func_8003050C( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL || target->hp != 0 ) {
            continue;
        }
        if ( ret == 0 && func_80098F78( ctx, arg2, arg3, 4, id, 4 ) ) {
            ret = 1;
        }
        if ( ret != 0 ) {
            break;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = D_800D28C0[i];
        if ( !func_8003050C( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL ) {
            continue;
        }
        pct = D_800CA604[kind][id];
        if ( pct == 0 || target->hp == 0 || target->maxHp * pct / 100 < target->hp ) {
            continue;
        }
        if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
            ret = func_80099430( ctx, unit, arg2, id, arg3, kind, ret );
            if ( ret == 0 && func_80098F78( ctx, arg2, arg3, 4, id, 7 ) ) {
                ret = 1;
            }
        } else {
            ret = func_8009953C( ctx, unit, arg2, id, arg3, kind, ret );
            ret = func_800992A8( ctx, target, arg2, id, arg3, kind, ret );
        }
        if ( ret != 0 ) {
            break;
        }
    }
    return ret;
}

/*
================
func_80099BF4

As func_8009AF2C, for character 0's list (func_800987B8), taking its first entry: masks 4, 1
and 2 when Btl_CountMonsters is 1; else mask 2 (with at least two units, ctx->groups.count), mask 1, and
mask 4 when the Btl_GetRuneIndex slot gives no command. The target comes from the bits and the
mask (element) of id's armDefs record; id is dropped when no unit fits. With an id, also the
command of list entry 4 (else 1)
================
*/
s32 func_80099BF4( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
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
    list = gameState.unk_414[arg2].unk_0;
    cmd = -1;
    if ( Btl_CountMonsters() == 1 ) {
        if ( func_800987B8( 4 ) > 0 ) {
            id = D_8010E6C0[0];
        }
        if ( id < 0 ) {
            if ( func_800987B8( 1 ) > 0 ) {
                id = D_8010E6C0[0];
            }
        }
        if ( id < 0 ) {
            if ( func_800987B8( 2 ) > 0 ) {
                id = D_8010E6C0[0];
            }
        }
        if ( id < 0 ) {
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 ) ) {
                j = func_80098F48( unit, list, 2 );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    } else {
        if ( ctx->groups.count >= 2 ) {
            if ( func_800987B8( 2 ) > 0 ) {
                id = D_8010E6C0[0];
            }
        }
        if ( id < 0 ) {
            if ( func_800987B8( 1 ) > 0 ) {
                id = D_8010E6C0[0];
            }
        }
        if ( id < 0 ) {
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 )
                 && ( j = func_80098F48( unit, list, 2 ) ) != 0 ) {
                entry = j;
                cmd = n;
            } else {
                if ( func_800987B8( 4 ) > 0 ) {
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
        entry = func_80098F48( unit, list, 4 );
        if ( entry == 0 ) {
            entry = func_80098F48( unit, list, 1 );
        }
        Btl_SetSkillCmd( ctx, arg2, arg3, group, slot, id, func_80098998( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, arg2, arg3, cmd );
        ret = 4;
    } else {
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, arg2, entry - 1 );
    }
    return ret;
}

u8 D_800CA624[] = { 4, 1, 2, 0 };

/*
================
func_8009A078

As func_80099BF4, with the list scans of D_800CA624: first the entry of each mask whose target
(the mask element of its armDefs record) Btl_PickWeakUnit finds, then the first entry of any mask,
then the command of the Btl_GetRuneIndex slot. The target comes from the bits of id's record
================
*/
s32 func_8009A078( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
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
    list = gameState.unk_414[arg2].unk_0;
    for ( i = 0; i < 3; i++ ) {
        n = func_800987B8( D_800CA624[i] );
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
            for ( j = 0; j < func_800987B8( D_800CA624[i] ); j++ ) {
                id = D_8010E6C0[j];
                i = 3;
                break;
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as func_8009B500: the slot in n's register, the entry in j's
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 ) ) {
                j = func_80098F48( unit, list, 2 );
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
        entry = func_80098F48( unit, list, 4 );
        if ( entry == 0 ) {
            entry = func_80098F48( unit, list, 1 );
        }
        Btl_SetSkillCmd( ctx, arg2, arg3, group, slot, id, func_80098998( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, arg2, arg3, cmd );
        ret = 4;
    } else {
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, arg2, entry - 1 );
    }
    return ret;
}

/*
================
func_8009A490

Kind 2 of func_8009A784: func_80099BF4 when Btl_PickUnitByLevel finds a unit of at least the unit's
unk_4->unk_2 + 5, else func_8009A078
================
*/
s32 func_8009A490( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;
    s32 ret;

    if ( Btl_PickUnitByLevel( ctx, &group, &slot, unit->chr->level + 5 ) ) {
        ret = func_80099BF4( ctx, unit, arg2, arg3, 1 );
    } else {
        ret = func_8009A078( ctx, unit, arg2, arg3, 1 );
    }
    return ret;
}

/*
================
func_8009A534

Kind 3 of func_8009A784: func_8009A078 when the unit Btl_PickUnitByHp picks has a def->level
of at least the unit's unk_4->unk_2 + 5; else an attack on a unit of the unit's attackElements mask
(Btl_PickWeakUnit), or on the one Btl_PickUnitByHp picks
================
*/
s32 func_8009A534( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;
    btlUnit_t *target;

    target = Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    if ( target->def->level >= unit->chr->level + 5 ) {
        return func_8009A078( ctx, unit, arg2, arg3, 1 );
    }
    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    return 1;
}

/*
================
func_8009A620

Kind 4 of func_8009A784: an attack on a unit of the unit's attackElements mask (Btl_PickWeakUnit), or on
the one Btl_PickUnitByHp picks
================
*/
s32 func_8009A620( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    return 1;
}

/*
================
func_8009A6B4

Unless func_80099810 picks the command: for kind 3 (unk_4->autoBattle), func_8009A078, and when
that gives 2, without state bit 43, a command from bit 3 of gameState.unk_414[0]
================
*/
void func_8009A6B4( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 kind;
    s32 n;

    if ( func_80099810( ctx, unit, 0, 0, 1 ) ) {
        return;
    }
    kind = unit->chr->autoBattle - 1;
    if ( kind != 2 ) {
        return;
    }
    n = func_8009A078( ctx, unit, 0, 0, 0 );
    unit->cmds[0].kind = 0;
    unit->forceCost = 0;
    unit->force = 0;
    if ( n == kind && !Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
        n = func_80098F48( unit, gameState.unk_414[0].unk_0, 3 );
        if ( n != 0 ) {
            Btl_SetForce( ctx, 0, n - 1 );
        }
    }
}

/*
================
func_8009A784

Picks the command of a unit of kind unk_4->autoBattle unless it has one (unk_0 2) or its force is
3: func_80099954 first, then by the kind func_80099BF4, func_8009A078, func_8009A490,
func_8009A534 or func_8009A620
================
*/
void func_8009A784( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 kind;
    s32 arg2;
    s32 arg3;

    if ( unit->cmd->kind == 2 || unit->force == 3 ) {
        return;
    }
    arg2 = 0;
    arg3 = 0;
    kind = unit->chr->autoBattle - 1;
    if ( func_80099954( ctx, unit, arg2, arg3, 1 ) ) {
        return;
    }
    switch ( kind ) {
    case 0:
        func_80099BF4( ctx, unit, arg2, arg3, 1 );
        break;
    case 1:
        func_8009A078( ctx, unit, arg2, arg3, 1 );
        break;
    case 2:
        func_8009A490( ctx, unit, arg2, arg3, 1 );
        break;
    case 3:
        func_8009A534( ctx, unit, arg2, arg3, 1 );
        break;
    case 4:
        func_8009A620( ctx, unit, arg2, arg3, 1 );
        break;
    }
}

s16 D_800CA628[6] = { 0, 0, 30, 0, 0, 0 };

/*
================
func_8009A8E8

When the party's unit 1 is down to D_800CA628[kind] percent of its unk_10, the list has none
of entries 0..2 and unit 2 can pay for spell 5: has the unit at arg2, arg3 cast it (as
Btl_AutoDefendMember, 8B14C)
================
*/
s32 func_8009A8E8( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 kind = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 1 );

    if ( target == NULL || D_800CA628[kind] == 0 ) {
        return 0;
    }
    if ( target->maxHp * D_800CA628[kind] / 100 < target->hp ) {
        return 0;
    }
    if ( func_80098E9C( 2 ) >= 0 || func_80098E9C( 1 ) >= 0 || func_80098E9C( 0 ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 ) == NULL ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp < spellDefs[5].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, arg2, arg3 );
    Btl_CountDefends( ctx, arg2 );
    return 1;
}

s16 D_800CA634[5][3] = {
    { 10, 20, 10 },
    { 10, 25, 10 },
    { 20, 60, 20 },
    { 10, 25, 10 },
    { 0, 20, 0 }
};

/*
================
func_8009AA2C

As func_80099954 for the party ids in the order D_800D28C8, with entry 4 of character 1's list
(func_800989F0) tried before entry 7 or func_800992A8; then, unless the unit's force or arg4 is
set, a command from bit 1 of the gameState.unk_414 entry of arg2
================
*/
s32 func_8009AA2C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 ret;
    s32 i;
    s32 kind;
    s32 j;
    s32 n;
    s32 id;
    s32 pct;
    s32 listId;
    s32 entry;
    btlUnit_t *target;

    ret = 0;
    kind = unit->chr->autoBattle - 1;

    for ( i = 0; i < 3; i++ ) {
        id = D_800D28C8[i];
        if ( kind != 2 || !func_8003050C( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL || target->hp != 0 ) {
            continue;
        }
        if ( ret == 0 && func_80098F78( ctx, arg2, arg3, 4, id, 4 ) ) {
            ret = 1;
        }
        if ( ret != 0 ) {
            break;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = D_800D28C8[i];
        if ( !func_8003050C( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL ) {
            continue;
        }
        pct = D_800CA634[kind][id];
        if ( pct == 0 || target->hp == 0 || target->maxHp * pct / 100 < target->hp ) {
            continue;
        }
        if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
            ret = func_80099430( ctx, unit, arg2, id, arg3, kind, ret );
            if ( ret != 0 ) {
                break;
            }
            n = func_800989F0( 16 );
            for ( j = 0; j < n; j++ ) {
                if ( D_8010E6C0[j] == 4 ) {
                    Btl_SetSkillCmd( ctx, arg2, arg3, 4, id, 4, func_80098B30( 4 ) );
                    ret = 3;
                }
            }
            if ( ret == 0 && func_80098F78( ctx, arg2, arg3, 4, id, 7 ) ) {
                ret = 1;
            }
        } else {
            ret = func_8009953C( ctx, unit, arg2, id, arg3, kind, ret );
            if ( ret == 0 ) {
                n = func_800989F0( 16 );
                for ( j = 0; j < n; j++ ) {
                    listId = D_8010E6C0[j];
                    if ( listId == 4 ) {
                        Btl_SetSkillCmd( ctx, arg2, arg3, 4, id, listId, func_80098B30( 4 ) );
                        ret = 3;
                    }
                }
            }
            ret = func_800992A8( ctx, target, arg2, id, arg3, kind, ret );
        }
        if ( ret != 0 ) {
            break;
        }
    }

    if ( ret != 0 && unit->force == 0 && arg4 == 0 ) {
        entry = func_80098F48( unit, gameState.unk_414[arg2].unk_0, 1 );
        if ( entry != 0 ) {
            Btl_SetForce( ctx, arg2, entry - 1 );
        }
    }
    return ret;
}

/*
================
func_8009AE34

id, or -1 when its kind (id % 16) needs a target there is none of: kinds 14, 8 and 5 mask 9,
kind 11 mask 3 (Btl_PickOpenUnit), kind 12 a group of the unit's unk_F0 mask (Btl_GroupIgnores)
================
*/
s16 func_8009AE34( btlCtx_t *ctx, btlUnit_t *unit, s16 id )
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
func_8009AF2C

As func_8009B500, with the list scans in a fixed order: masks 4, 1 and 2 when Btl_CountMonsters is 1;
else mask 2 (with at least two units, ctx->groups.count), mask 1, and mask 4 when the rune
(Btl_GetRuneIndex) gives no command. A scan keeps the last entry when func_8009AE34 allows none, so only an
empty list leaves id at -1. The target bits come from the record of id's kind (id % 16)
================
*/
s32 func_8009AF2C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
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
    list = gameState.unk_414[arg2].unk_0;
    if ( Btl_CountMonsters() == 1 ) {
        n = func_800989F0( 4 );
        if ( n > 0 ) {
            for ( j = 0; j < n; j++ ) {
                id = D_8010E6C0[j];
                if ( func_8009AE34( ctx, unit, id ) != -1 ) {
                    break;
                }
            }
        }
        if ( id < 0 ) {
            n = func_800989F0( 1 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = D_8010E6C0[j];
                    if ( func_8009AE34( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            n = func_800989F0( 2 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = D_8010E6C0[j];
                    if ( func_8009AE34( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as func_8009B500: the slot in n's register, the entry in j's
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 ) ) {
                j = func_80098F48( unit, list, 2 );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    } else {
        if ( ctx->groups.count >= 2 ) {
            n = func_800989F0( 2 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = D_8010E6C0[j];
                    if ( func_8009AE34( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            n = func_800989F0( 1 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = D_8010E6C0[j];
                    if ( func_8009AE34( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as above
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !func_80072460( ctx, guardianDefs[n].element, 4 )
                 && ( j = func_80098F48( unit, list, 2 ) ) != 0 ) {
                entry = j;
                cmd = n;
            } else {
                n = func_800989F0( 4 );
                if ( n > 0 ) {
                    for ( j = 0; j < n; j++ ) {
                        id = D_8010E6C0[j];
                        if ( func_8009AE34( ctx, unit, id ) != -1 ) {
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
            entry = func_80098F48( unit, list, 1 );
        }
        Btl_SetSkillCmd( ctx, arg2, arg3, group, slot, id, func_80098B30( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, arg2, arg3, cmd );
        ret = 4;
    } else {
        if ( arg4 == 0 ) {
            entry = func_80098F48( unit, list, 3 );
        }
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, arg2, entry - 1 );
    }
    return ret;
}

u8 D_800CA654[] = { 4, 1, 2, 0 };

/*
================
func_8009B500

Picks a command of character 1's list (func_800989F0) for the masks D_800CA654, the first entry
func_8009AE34 allows, with its target by the bits of its fastDrawDefs record; else the command of
the Btl_GetRuneIndex slot (Btl_SetGuardianCmd), else a plain one (Btl_SetAttackCmd). Returns 3, 4, or 1
or 2 by how it found the target. Unless arg4 is set, also the command of the list entry of arg2
(func_80098F48)
================
*/
s32 func_8009B500( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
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
    list = gameState.unk_414[arg2].unk_0;
    for ( i = 0; i < 3; i++ ) {
        n = func_800989F0( D_800CA654[i] );
        for ( j = 0; j < n; j++ ) {
            if ( D_8010E6C0[j] < 16 && func_8009AE34( ctx, unit, id = D_8010E6C0[j] ) != -1 ) {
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
            j = func_80098F48( unit, list, 2 );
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
            entry = func_80098F48( unit, list, 1 );
        }
        Btl_SetSkillCmd( ctx, arg2, arg3, group, slot, id, func_80098B30( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, arg2, arg3, cmd );
        ret = 4;
    } else {
        if ( arg4 == 0 ) {
            entry = func_80098F48( unit, list, 3 );
        }
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, arg2, entry - 1 );
    }
    return ret;
}

/*
================
func_8009B868

func_8009AF2C when Btl_PickUnitByLevel finds a unit of at least the unit's unk_4->unk_2 + 3, else
func_8009B500
================
*/
void func_8009B868( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( Btl_PickUnitByLevel( ctx, &group, &slot, unit->chr->level + 3 ) ) {
        func_8009AF2C( ctx, unit, arg2, arg3, 1 );
    } else {
        func_8009B500( ctx, unit, arg2, arg3, 1 );
    }
}
