// 9EC7C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include <rand.h>
#include <inline_c.h>
#include "main/main.h"

UnkList_800B02A0    *D_800D2B88;    /* .sbss: this unit reaches them through $gp */
UnkFx_800AF9F4      *D_800D2E70;    /* .sbss common */

/*
================
func_800AF89C

Sets up the 16 semi-transparent 2x2 tiles of mapDots (the last one red, the others grey) and
opens the panel at 96, 56, 48 x 48. arg0, the menu stack's second argument (Menu_EnterScreen passes
it in $a0), is not used
================
*/
void func_800AF89C( s32 arg0 )
{
    TILE *tile;
    s32 i;

    for ( i = 0, tile = mapDots; i < 16; i++, tile++ ) {
        SetTile( tile );
        SetSemiTrans( tile, 1 );
        SetShadeTex( tile, 0 );
        tile->w = 2;
        tile->h = 2;
        if ( i == 15 ) {
            setRGB0( tile, 0x80, 0, 0 );
        } else {
            setRGB0( tile, 0x80, 0x80, 0x80 );
        }
    }
    screenPanelRect.x = 96;
    screenPanelRect.y = 56;
    screenPanelRect.w = 48;
    screenPanelRect.h = 48;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_NO_BODY | PANELF_INSTANT );
}

/*
================
func_800AF9A0

Closes the panel screenPanel
================
*/
void func_800AF9A0( void )
{
    Menu_ClosePanel( &screenPanel );
}

/*
================
func_800AF9C8

Leaves (Menu_LeaveScreen) on any of the buttons 0x4280000
================
*/
void func_800AF9C8( s32 pad )
{
    if ( pad & 0x4280000 ) {
        Menu_LeaveScreen();
    }
}

/*
================
func_800AF9F4

Draws the letter effect into ot: projects every letter's four corners into its quad of draw
buffer buf (the glyph's place in the 20-wide font page, its palette, grey 0xC0 less the depth
/ 6), then sorts the letters by depth and links their quads back to front
================
*/
void func_800AF9F4( u_long *ot, s32 buf )
{
    SVECTOR v;
    POLY_FT4 *poly;
    s32 n;      // RULE-EXCEPTION: R30, the glyph, the grey and the sort's inner index: retail
                // keeps all three in $a2; a separate glyph, grey or index swaps $a1/$a2/$a3
                // (31 words)
    s32 i;
    s32 z;
    s32 id;

    RotMatrix( &D_800D2E70->rot, &D_800D2E70->m );
    ScaleMatrix( &D_800D2E70->m, &D_800D2E70->scale );
    TransMatrix( &D_800D2E70->m, &D_800D2E70->trans );
    SetRotMatrix( &D_800D2E70->m );
    SetTransMatrix( &D_800D2E70->m );
    for ( i = 0; i < 48; i++ ) {
        poly = &D_800D2E70->poly[buf][i];
        v.vx = D_800D2E70->letter[i].unk_0[0].vx;
        v.vy = D_800D2E70->letter[i].unk_0[0].vy;
        v.vz = D_800D2E70->letter[i].unk_0[0].vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        v.vx = D_800D2E70->letter[i].unk_0[1].vx;
        v.vy = D_800D2E70->letter[i].unk_0[1].vy;
        v.vz = D_800D2E70->letter[i].unk_0[1].vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        v.vx = D_800D2E70->letter[i].unk_0[2].vx;
        v.vy = D_800D2E70->letter[i].unk_0[2].vy;
        v.vz = D_800D2E70->letter[i].unk_0[2].vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        v.vx = D_800D2E70->letter[i].unk_0[3].vx;
        v.vy = D_800D2E70->letter[i].unk_0[3].vy;
        v.vz = D_800D2E70->letter[i].unk_0[3].vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        n = D_800D2E70->letter[i].unk_30;
        setUVWH( poly, n % 20 * 12, n / 20 * 12, 11, 11 );
        poly->clut = itemNames[n]->palette | 0x7CC0;
        n = 0xC0 - D_800D2E70->letter[i].unk_0[0].vz / 6;
        setRGB0( poly, n, n, n );
        D_800D2E70->z[i] = D_800D2E70->letter[i].unk_0[0].vz;
        D_800D2E70->order[i] = i;
    }
    for ( i = 0; i < 47; i++ ) {
        for ( n = i + 1; n < 48; n++ ) {
            if ( D_800D2E70->z[n] < D_800D2E70->z[i] ) {
                z = D_800D2E70->z[i];
                D_800D2E70->z[i] = D_800D2E70->z[n];
                D_800D2E70->z[n] = z;
                id = D_800D2E70->order[i];
                D_800D2E70->order[i] = D_800D2E70->order[n];
                D_800D2E70->order[n] = id;
            }
        }
        poly = &D_800D2E70->poly[buf][D_800D2E70->order[i]];
        addPrim( ot, poly );
    }
}

/*
================
func_800AFD9C

Puts letter i at a random place (x -140..139, y -100..99, z 0x800) as an 11 x 11 quad, with
random angles and a random glyph of itemNames
================
*/
void func_800AFD9C( s32 i )
{
    SVECTOR pos;
    s32 glyph;

    pos.vx = rand() % 280 - 140;
    pos.vy = rand() % 200 - 100;
    pos.vz = 0x800;
    D_800D2E70->letter[i].unk_0[0].vx = pos.vx;
    D_800D2E70->letter[i].unk_0[0].vy = pos.vy;
    D_800D2E70->letter[i].unk_0[0].vz = pos.vz;
    D_800D2E70->letter[i].unk_0[1].vx = pos.vx + 11;
    D_800D2E70->letter[i].unk_0[1].vy = pos.vy;
    D_800D2E70->letter[i].unk_0[1].vz = pos.vz;
    D_800D2E70->letter[i].unk_0[2].vx = pos.vx;
    D_800D2E70->letter[i].unk_0[2].vy = pos.vy + 11;
    D_800D2E70->letter[i].unk_0[2].vz = pos.vz;
    D_800D2E70->letter[i].unk_0[3].vx = pos.vx + 11;
    D_800D2E70->letter[i].unk_0[3].vy = pos.vy + 11;
    D_800D2E70->letter[i].unk_0[3].vz = pos.vz;
    D_800D2E70->letter[i].unk_20 = rand() & 0xFFF;
    D_800D2E70->letter[i].unk_22 = rand() & 0xFFF;
    D_800D2E70->letter[i].unk_24 = rand() & 0xFFF;
    for ( ;; ) {
        glyph = rand() % 256;
        if ( itemNames[glyph]->palette != 0xFF ) {
            D_800D2E70->letter[i].unk_30 = glyph;
            break;
        }
    }
}

/*
================
func_800AFFAC

Sets up the letter effect: its work area in the buffer workBuffer (no rotation, 0x200 deep,
scale 1), the 48 letters (func_800AFD9C) and their quads in both draw buffers
================
*/
void func_800AFFAC( void )
{
    UnkFx_800AF9F4 *fx;
    POLY_FT4 *poly;
    s32 buf;
    s32 i;

    fx = (UnkFx_800AF9F4 *)workBuffer;
    D_800D2E70 = fx;
    fx->rot.vx = 0;
    fx->rot.vy = 0;
    fx->rot.vz = 0;
    fx->trans.vx = 0;
    fx->trans.vy = 0;
    fx->trans.vz = 0x200;
    fx->scale.vx = 0x1000;
    fx->scale.vy = 0x1000;
    fx->scale.vz = 0x1000;
    for ( buf = 0; buf < 2; buf++ ) {
        for ( i = 0; i < 48; i++ ) {
            func_800AFD9C( i );
            poly = &D_800D2E70->poly[buf][i];
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, before the code
            poly->tag = 0x09000000;
            setcode( poly, 0x2C );
            poly->tpage = getTPage( 0, 1, 832, 256 );
        }
    }
}

/*
================
func_800B00A0

Fld_RedrawLayers( 3 )
================
*/
void func_800B00A0( void )
{
    Fld_RedrawLayers( 3 );
}

/*
================
func_800B00C0

The letter effect's frame: turns every letter's three angles by 8, places its quad by them
(z 0x200 + rcos / 8, x by rsin * 180, y by rsin * 140) and gives a letter that is 0x400 or
farther a new random glyph; then leaves (Menu_LeaveScreen) if done
================
*/
void func_800B00C0( s32 done )
{
    s32 i;
    s32 v;      // RULE-EXCEPTION: R30, the depth, x, y and then the glyph: retail computes all
                // four in $a1; separate locals differ (s32 z, x, y: 56 words, s16: 91; a
                // separate glyph alone goes to $a0)

    for ( i = 0; i < 48; i++ ) {
        v = rcos( D_800D2E70->letter[i].unk_24 ) / 8 + 0x200;
        D_800D2E70->letter[i].unk_0[0].vz = v;
        D_800D2E70->letter[i].unk_0[1].vz = v;
        D_800D2E70->letter[i].unk_0[2].vz = v;
        D_800D2E70->letter[i].unk_0[3].vz = v;
        v = rsin( D_800D2E70->letter[i].unk_20 ) * 180 / 4096;
        D_800D2E70->letter[i].unk_0[0].vx = v;
        D_800D2E70->letter[i].unk_0[1].vx = v + 0x21;
        D_800D2E70->letter[i].unk_0[2].vx = v;
        D_800D2E70->letter[i].unk_0[3].vx = v + 0x21;
        v = rsin( D_800D2E70->letter[i].unk_22 ) * 140 / 4096;
        D_800D2E70->letter[i].unk_0[0].vy = v;
        D_800D2E70->letter[i].unk_0[1].vy = v;
        D_800D2E70->letter[i].unk_0[2].vy = v + 0x21;
        D_800D2E70->letter[i].unk_0[3].vy = v + 0x21;
        D_800D2E70->letter[i].unk_20 = ( D_800D2E70->letter[i].unk_20 + 8 ) & 0xFFF;
        D_800D2E70->letter[i].unk_22 = ( D_800D2E70->letter[i].unk_22 + 8 ) & 0xFFF;
        D_800D2E70->letter[i].unk_24 = ( D_800D2E70->letter[i].unk_24 + 8 ) & 0xFFF;
        if ( D_800D2E70->letter[i].unk_0[0].vz >= 0x400 ) {
            for ( ;; ) {
                v = rand() % 256;
                if ( itemNames[v]->palette != 0xFF ) {
                    D_800D2E70->letter[i].unk_30 = v;
                    break;
                }
            }
        }
    }
    if ( done ) {
        Menu_LeaveScreen();
    }
}


/*
================
func_800B02A0

Draws the list window: the title runnersTitle, then five rows of a name (runnerNames, 18 bytes
each) and "No%d  %02d:%02d.%d", a rank (equal times share it) and a time in frames as
minutes, seconds and tenths; the row of script variable 9 blinks
================
*/
void func_800B02A0( u_long *ot )
{
    s32 colour;
    s32 rank;
    s32 min;
    s32 sec;
    s32 tenth;
    s32 x;
    s32 y;
    s32 i;

    Menu_SetDrawTarget( ot, &screenPanel );
    textSpacing.advance = 8;
    Menu_Printf( 96, 8, 3, 0, runnersTitle );
    rank = 1;
    for ( i = 0, y = 32; i < 5; y += 16, i++ ) {
        min = D_8010DFB8.unk_130[i] / 60 / 60;
        sec = D_8010DFB8.unk_130[i] / 60 % 60;
        tenth = D_8010DFB8.unk_130[i] % 60 / 6;
        if ( i == D_800D2B88->unk_6 ) {
            colour = D_800D2B88->unk_4 + 1;
        } else {
            colour = textColour;
        }
        if ( i != 0 && D_8010DFB8.unk_130[i] != D_8010DFB8.unk_130[i - 1] ) {
            rank++;
        }
        if ( !( i & 1 ) ) {
            x = D_800D2B88->unk_0;
        } else {
            x = D_800D2B88->unk_2;
        }
        textSpacing.advance = -8;
        Menu_Printf( x + 0x70, y, colour, 0, "%s", &runnerNames[i * 18] );
        textSpacing.advance = 8;
        Menu_Printf( x, y, colour, 0, "No%d  %02d:%02d.%d", rank, min, sec, tenth );
    }
    Menu_SetTPage( 0x3C0, 0x100 );
}

/*
================
func_800B04FC

Sets up the list window: its work area in the buffer workBuffer (the rows start at x -0xB0 and
0x140, the highlight on script variable 9) and the panel at 0, 56, 32 x 32
================
*/
void func_800B04FC( void )
{
    UnkList_800B02A0 *list;

    list = (UnkList_800B02A0 *)workBuffer;
    D_800D2B88 = list;
    list->unk_0 = -0xB0;
    list->unk_2 = 0x140;
    list->unk_4 = 0;
    list->unk_6 = D_8010DFB8.unk_0[9].n;
    screenPanelRect.x = 0;
    screenPanelRect.y = 56;
    screenPanelRect.w = 32;
    screenPanelRect.h = 32;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_INSTANT );
}

/*
================
func_800B058C

Closes the panel screenPanel
================
*/
void func_800B058C( void )
{
    Menu_ClosePanel( &screenPanel );
}

/*
================
func_800B05B4

The list window's frame: slides the rows in (8 a frame, until the even rows are at x 0x48) and
then leaves on the buttons 0x280000; the highlight blinks (unk_4 counts 0..5)
================
*/
void func_800B05B4( s32 pad )
{
    UnkList_800B02A0 *list;

    list = D_800D2B88;
    D_8011FB28.unk_2 = 0x7D00;
    list->unk_4 = ( list->unk_4 + 1 ) % 6;
    if ( list->unk_0 < 0x48 ) {
        list->unk_0 += 8;
        list->unk_2 -= 8;
    } else if ( pad & 0x280000 ) {
        Menu_LeaveScreen();
    }
}
