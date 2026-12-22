// 9E5C.c -- UT0.OVR, (string "%2d"); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

/*
================
Menu_DrawEditor

Draws the rest of the icon editor into ot, buffer buf: the panel's polygon turning in
(D_801BF9BC 2..4, about the vertical axis, the horizontal axis and the screen's normal) or
sliding out (5..8, clipped by two drawing areas), the 15 colour swatches with the picked one's
r, g, b bars and numbers, the buttons and the colour tile, then the two panels' frames
================
*/
void Menu_DrawEditor( u_long *ot, s32 buf )
{
    RECT rect;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    // RULE-EXCEPTION: R30, x2 is also the picked swatch's mode below: US (2.7.2) and EU (cdk) are
    // both exact only with one local (make eucheck); a mode of its own swaps x2 and y2's registers
    s32 x2;
    s32 y2;
    s32 x3;
    s32 y3;
    s32 i;
    u_short colour;
    s16 r;
    s16 g;
    s16 b;

    if ( D_801BF9BC >= 5 ) {
        setRECT( &rect, gameSettings.screenX,
                 gameSettings.screenY + displayState.buffer * gameSettings.screenH, 320, 240 );
        SetDrawArea( &cardPrims->unk_2A0[buf][0], &rect );
        AddPrim( ot, &cardPrims->unk_2A0[buf][0] );
    }
    switch ( D_801BF9BC ) {
    case 1:
        D_801BF9B8++;
        break;
    case 2:
        x0 = 88 - 68 * rcos( D_801BF9B8 ) / ONE;
        x1 = 88 - -68 * rcos( D_801BF9B8 ) / ONE;
        x2 = 88 - 68 * rcos( D_801BF9B8 ) / ONE;
        x3 = 88 - -68 * rcos( D_801BF9B8 ) / ONE;
        x0 += gameSettings.screenX;
        x1 += gameSettings.screenX;
        y0 = y1 = gameSettings.screenY + 28;
        x2 += gameSettings.screenX;
        x3 += gameSettings.screenX;
        y2 = y3 = gameSettings.screenY + 164;
        setXY4( &cardPrims->unk_0[buf], x0, y0, x1, y1, x2, y2, x3, y3 );
        D_801BF9B8 = ( D_801BF9B8 + 0x40 ) & 0xFFF;
        break;
    case 3:
        y0 = 96 - 68 * rcos( D_801BF9B8 ) / ONE;
        y1 = 96 - 68 * rcos( D_801BF9B8 ) / ONE;
        y2 = 96 - -68 * rcos( D_801BF9B8 ) / ONE;
        y3 = 96 - -68 * rcos( D_801BF9B8 ) / ONE;
        y0 += gameSettings.screenY;
        y1 += gameSettings.screenY;
        x0 = x2 = gameSettings.screenX + 20;
        y2 += gameSettings.screenY;
        x1 = x3 = gameSettings.screenX + 156;
        y3 += gameSettings.screenY;
        setXY4( &cardPrims->unk_0[buf], x0, y0, x1, y1, x2, y2, x3, y3 );
        D_801BF9B8 = ( D_801BF9B8 + 0x40 ) & 0xFFF;
        break;
    case 4:
        x0 = 88 - ( 68 * rcos( D_801BF9B8 ) - 68 * rsin( D_801BF9B8 ) ) / ONE;
        y0 = 96 - ( 68 * rsin( D_801BF9B8 ) + 68 * rcos( D_801BF9B8 ) ) / ONE;
        x1 = 88 - ( -68 * rcos( D_801BF9B8 ) - 68 * rsin( D_801BF9B8 ) ) / ONE;
        y1 = 96 - ( -68 * rsin( D_801BF9B8 ) + 68 * rcos( D_801BF9B8 ) ) / ONE;
        x2 = 88 - ( 68 * rcos( D_801BF9B8 ) - -68 * rsin( D_801BF9B8 ) ) / ONE;
        y2 = 96 - ( 68 * rsin( D_801BF9B8 ) + -68 * rcos( D_801BF9B8 ) ) / ONE;
        x3 = 88 - ( -68 * rcos( D_801BF9B8 ) - -68 * rsin( D_801BF9B8 ) ) / ONE;
        y3 = 96 - ( -68 * rsin( D_801BF9B8 ) + -68 * rcos( D_801BF9B8 ) ) / ONE;
        x0 += gameSettings.screenX;
        y0 += gameSettings.screenY;
        x1 += gameSettings.screenX;
        y1 += gameSettings.screenY;
        x2 += gameSettings.screenX;
        y2 += gameSettings.screenY;
        x3 += gameSettings.screenX;
        y3 += gameSettings.screenY;
        setXY4( &cardPrims->unk_0[buf], x0, y0, x1, y1, x2, y2, x3, y3 );
        D_801BF9B8 = ( D_801BF9B8 + 0x40 ) & 0xFFF;
        break;
    case 5:
        setXYWH( &cardPrims->unk_50[buf], gameSettings.screenX + 20,
                 156 - D_801BF9B8 / 2 + gameSettings.screenY, 136, 136 );
        AddPrim( ot, &cardPrims->unk_50[buf] );
        setXYWH( &cardPrims->unk_0[buf], gameSettings.screenX + 20,
                 28 - D_801BF9B8 / 2 + gameSettings.screenY, 136, 136 );
        D_801BF9B8++;
        break;
    case 6:
        setXYWH( &cardPrims->unk_50[buf], gameSettings.screenX + 20,
                 D_801BF9B8 / 2 - 100 + gameSettings.screenY, 136, 136 );
        AddPrim( ot, &cardPrims->unk_50[buf] );
        setXYWH( &cardPrims->unk_0[buf], gameSettings.screenX + 20,
                 D_801BF9B8 / 2 + 28 + gameSettings.screenY, 136, 136 );
        D_801BF9B8++;
        break;
    case 7:
        setXYWH( &cardPrims->unk_50[buf], 148 - D_801BF9B8 / 2 + gameSettings.screenX,
                 gameSettings.screenY + 28, 136, 136 );
        AddPrim( ot, &cardPrims->unk_50[buf] );
        setXYWH( &cardPrims->unk_0[buf], 20 - D_801BF9B8 / 2 + gameSettings.screenX,
                 gameSettings.screenY + 28, 136, 136 );
        D_801BF9B8++;
        break;
    case 8:
        setXYWH( &cardPrims->unk_50[buf], D_801BF9B8 / 2 - 108 + gameSettings.screenX,
                 gameSettings.screenY + 28, 136, 136 );
        AddPrim( ot, &cardPrims->unk_50[buf] );
        setXYWH( &cardPrims->unk_0[buf], D_801BF9B8 / 2 + 20 + gameSettings.screenX,
                 gameSettings.screenY + 28, 136, 136 );
        D_801BF9B8++;
        break;
    default:
        setXYWH( &cardPrims->unk_0[buf], gameSettings.screenX + 20, gameSettings.screenY + 28, 136,
                 136 );
        break;
    }
    AddPrim( ot, &cardPrims->unk_0[buf] );
    if ( D_801BF9BC >= 5 ) {
        setRECT( &rect, gameSettings.screenX + 24,
                 displayState.buffer * gameSettings.screenH + 32 + gameSettings.screenY, 128, 128 );
        SetDrawArea( &cardPrims->unk_2A0[buf][1], &rect );
        AddPrim( ot, &cardPrims->unk_2A0[buf][1] );
    }

    Menu_SetDrawTarget( ot, &editorTilePanel );
    for ( i = 0; i < 15; i++ ) {
        colour = cardPrims->unk_684[i + 1];
        r = colour & 0x1F;
        g = ( colour & 0x3E0 ) >> 5;
        b = ( colour & 0x7C00 ) >> 10;
        setRGB0( &cardPrims->unk_C0[buf][i], r * 8, g * 8, b * 8 );
        setXY0( &cardPrims->unk_C0[buf][i], i * 8 + 28 + gameSettings.screenX,
                gameSettings.screenY + 165 );
        AddPrim( ot, &cardPrims->unk_C0[buf][i] );
        if ( i == D_801BF9C4 ) {
            x2 = D_801BF9C8;
            if ( x2 == 1 ) {
                textSpacing.advance = 5;
                Menu_Printf( 38, 169, textColour, 1, "%2d", r );
                Menu_Printf( 38, 178, textColour, 1, "%2d", g );
                Menu_Printf( 38, 187, textColour, 1, "%2d", b );
                Menu_SetTPage( 0x3C0, 0x100 );
                setXY0( &cardPrims->unk_470[buf], gameSettings.screenX + 67,
                        gameSettings.screenY + 187 );
                setXY0( &cardPrims->unk_490[buf], gameSettings.screenX + 67,
                        gameSettings.screenY + 196 );
                setXY0( &cardPrims->unk_4B0[buf], gameSettings.screenX + 67,
                        gameSettings.screenY + 205 );
                setWH( &cardPrims->unk_470[buf], ( ( colour & 0x1F ) + 1 ) * 3 >> 1, 4 );
                setWH( &cardPrims->unk_490[buf], ( ( ( colour & 0x3E0 ) >> 5 ) + 1 ) * 3 >> 1, 4 );
                setWH( &cardPrims->unk_4B0[buf], ( ( ( colour & 0x7C00 ) >> 10 ) + 1 ) * 3 >> 1, 4 );
                if ( ( colour & 0x1F ) + 1 != 1 ) {
                    AddPrim( ot, &cardPrims->unk_470[buf] );
                }
                if ( ( ( colour & 0x3E0 ) >> 5 ) + 1 != 1 ) {
                    AddPrim( ot, &cardPrims->unk_490[buf] );
                }
                if ( ( ( colour & 0x7C00 ) >> 10 ) + 1 != 1 ) {
                    AddPrim( ot, &cardPrims->unk_4B0[buf] );
                }
            }
        }
    }
    if ( D_801BF9C8 == 0 ) {
        for ( i = 0; i < 8; i++ ) {
            editorTilePanel.bright = 0x40;
            if ( D_801BF9CC[i] != 0 ) {
                editorTilePanel.bright = 0x80;
            }
            Menu_DrawSprt( i % 4 * 24 + 16, i / 4 * 12 + 168, 24, 12, i % 4 * 24 + 160,
                           i / 4 * 12 + 16, 0x1A0, 0x1E7 );
        }
    } else {
        Menu_DrawSprt( 16, 168, 96, 28, 64, 12, 0x1A0, 0x1E7 );
    }
    for ( i = 0; i < 2; i++ ) {
        editorTilePanel.bright = 0x40;
        if ( D_801BF9E0[i] != 0 ) {
            editorTilePanel.bright = 0x80;
        }
        Menu_DrawSprt( 148, i * 20 + 60, 24, 16, i * 32 + 192, 0, 0x1A0, 0x1E7 );
    }
    editorTilePanel.bright = 0x80;
    Menu_DrawSprt( 124, 172, 16, 16, 44, 8, 0x1A0, 0x1E6 );

    Menu_SetDrawTarget( ot, &editorPickPanel );
    for ( i = 2; i < 4; i++ ) {
        editorPickPanel.bright = 0x40;
        if ( D_801BF9E0[i + 2] != 0 ) {
            editorPickPanel.bright = 0x80;
        }
        Menu_DrawSprt( i * 28 + 16, 180 - i / 3 * 4, 28, i / 3 * 4 + 12, i * 32 + 64, 0, 0x1A0,
                       0x1E7 );
    }
    editorPickPanel.bright = 0x80;
    Menu_SetTPage( 0x180, 0x100 );
    Menu_DrawSprt( 12, 156, 120, 12, 0, 244, 0x3C0, 0x10F );
    Menu_SetTPage( 0x100, 0x1F4 );
    setRGB0( &cardPrims->unk_450[buf], D_801BE3F4[D_801BF9C0][0], D_801BE3F4[D_801BF9C0][1],
             D_801BE3F4[D_801BF9C0][2] );
    setRGB0( &cardPrims->unk_A0[buf], D_801BE3F4[D_801BF9C0][0], D_801BE3F4[D_801BF9C0][1],
             D_801BE3F4[D_801BF9C0][2] );
    setXY0( &cardPrims->unk_A0[buf], gameSettings.screenX + 128, gameSettings.screenY + 184 );
    AddPrim( ot, &cardPrims->unk_A0[buf] );
    editorPickPanel.bright = 0x80;
    Menu_DrawPanel( &editorPickPanel, ot, buf, 0 );
    editorTilePanel.bright = 0x80;
    Menu_DrawPanel( &editorTilePanel, ot, buf, 0 );
}

/*
================
Menu_DrawIconEditor

Draws the 4 x 4 grid of colours and the two pulsing frames (the slider and the grid's
cursor) into ot, buffer buf, then the rest of the screen (Menu_DrawEditor)
================
*/
void Menu_DrawIconEditor( u_long *ot, s32 buf )
{
    s32 i;
    s16 r;
    s16 g;
    s16 b;

    Menu_SetDrawTarget( ot, &editorPickPanel );
    for ( i = 0; i < 16; i++ ) {
        Menu_DrawSprt( i % 4 * 28 + 22, i / 4 * 28 + 16, 16, 16, i % 4 * 16, i / 4 * 16 + 40, 0x180,
                       0x1E6 + i );
    }
    r = rsin( D_801BF9AC ) * 79 / ONE + 0xB0;
    g = rsin( D_801BF9B0 ) * 79 / ONE + 0xB0;
    b = rsin( D_801BF9B4 ) * 79 / ONE + 0xB0;
    Card_DrawFrame( &cardPrims->unk_2D0[buf][0], ot, &editorTilePanel, D_801BF9C4 * 8 + 20, 0x95,
                    8, 16, r, g, b );
    Card_DrawFrame( &cardPrims->unk_2D0[buf][2], ot, &editorPickPanel, D_801BF9DC % 4 * 28 + 22,
                   D_801BF9DC / 4 * 28 + 16, 16, 16, r, g, b );
    D_801BF9AC = ( D_801BF9AC + 0x30 ) & 0xFFF;
    D_801BF9B0 = ( D_801BF9B0 + 0x30 ) & 0xFFF;
    D_801BF9B4 = ( D_801BF9B4 + 0x30 ) & 0xFFF;
    Menu_DrawEditor( ot, buf );
}

/*
================
Menu_OpenIconEditor

Opens the icon editor: its state, the primitives (Card_SetupPrims), the panels, the icons and
CLUTs copied into the screen's VRAM area through the buffers of cardPrims, the message and the
mouse in the middle
================
*/
void Menu_OpenIconEditor( void )
{
    s32 i;

    D_801BF9B0 = 0x555;
    D_801BF9AC = 0;
    D_801BF9B4 = 0xAAA;
    D_801BF9B8 = 0;
    D_801BF9C0 = 0;
    D_801BF9C4 = 0;
    D_801BF9C8 = 0;
    D_801BF9DC = 0;
    D_801BF9F8 = 0;
    Card_SetupPrims();
    Menu_OpenPanel( &editorTilePanel, &editorTileRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_OpenPanel( &editorPickPanel, &editorPickRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    for ( i = 0; i < 6; i++ ) {
        // RULE-EXCEPTION: R25, no prototype in scope (966F8.h): retail passes the computed
        // x and y unextended into the s16 parameters
        Gfx_StoreImage( cardPrims->unk_584.w, 0x380 + i * 4, 0x128, 4, 16 );
        Gfx_StoreImage( cardPrims->unk_684, 0x3D0, 0x102 + i, 16, 1 );
        Gfx_LoadImage( cardPrims->unk_584.w, 0x180 + i % 4 * 4, 0x128 + i / 4 * 16, 4, 16 );
        Gfx_LoadImage( cardPrims->unk_684, 0x180, 0x1E6 + i, 16, 1 );
    }
    for ( i = 6; i < 20; i++ ) {
        Gfx_StoreImage( cardPrims->unk_584.w, 0x380 + ( i - 6 ) * 4, 0x140, 4, 16 );
        Gfx_StoreImage( cardPrims->unk_684, 0x3E0, 0x100 + ( i - 6 ), 16, 1 );
        Gfx_LoadImage( cardPrims->unk_584.w, 0x180 + i % 4 * 4, 0x128 + i / 4 * 16, 4, 16 );
        Gfx_LoadImage( cardPrims->unk_684, 0x180, 0x1E6 + i, 16, 1 );
    }
    Gfx_StoreImage( cardPrims->unk_684, 0x1A0, 0x1F5, 16, 1 );
    for ( i = 16; i < 20; i++ ) {
        Gfx_LoadImage( cardPrims->unk_684, 0x190, 0x1E6 + i, 16, 1 );
    }
    Gfx_StoreImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
    Gfx_StoreImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
    scriptBlock.vars[0].str = iconEditorTexts[20];
    Menu_DrawText( (u8 *)iconEditorTexts[D_801BF9DC], 0x100, 500, 14, 0, textColour | 0x300 );
    padBlock.flags = ( padBlock.flags & 0x7F ) | MOUSEF_PLACE;
    padBlock.mouse.x = 0xA0;
    padBlock.mouse.y = 0x78;
}

/*
================
Menu_CloseIconEditor
================
*/
void Menu_CloseIconEditor( void )
{
    Menu_ClosePanel( &editorTilePanel );
    Menu_ClosePanel( &editorPickPanel );
    padBlock.flags = ( padBlock.flags | MOUSEF_OFF ) & ( MOUSEF_OFF | MOUSEF_READ );
}

/*
================
Menu_EditorInput

The icon editor's input, pad's buttons as the mouse: moves the mouse, then runs the icon's
tool D_801BF9BC (1 fills it with the picked colour, fading the CLUT to it; 2 and 3 flip it, 4
turns it, 5..8 shift it a row or a pixel with wrap) once its turn is drawn; without a tool, the
held button paints a pixel, the colour editor steps r, g, b, the buttons are hit-tested, a click
picks a colour or starts a tool, and the other button picks the colour under the mouse
================
*/
void Menu_EditorInput( s32 pad )
{
    s32 i;
    s32 x;
    s32 y;
    u_short colour;
    s16 r;
    s16 g;
    s16 b;

    // RULE-EXCEPTION: R30, i is the mouse's step first and the loops' count after: retail keeps
    // both in $s0, which the step alone would not get (it lives across no call)
    i = 2;
    if ( pad & 0xF00 ) {
        i = 4;
    }
    if ( pad & 1 ) {
        if ( padBlock.mouse.y > 16 ) {
            padBlock.mouse.y -= i;
        }
    }
    if ( pad & 2 ) {
        if ( padBlock.mouse.y < 236 ) {
            padBlock.mouse.y += i;
        }
    }
    if ( pad & 4 ) {
        if ( padBlock.mouse.x > 8 ) {
            padBlock.mouse.x -= i;
        }
    }
    if ( pad & 8 ) {
        if ( padBlock.mouse.x < 312 ) {
            padBlock.mouse.x += i;
        }
    }
    if ( pad & 0x80 ) {
        padHeld |= 0x40000000;
    }
    if ( pad & 0x200000 ) {
        padPressed |= 0x40000000;
    }
    if ( pad & 0x80000 ) {
        padPressed |= 0x80000000;
    }
    D_801BF9EC = padBlock.mouse.x;
    D_801BF9F0 = padBlock.mouse.y;

    if ( D_801BF9BC != 0 ) {
        switch ( D_801BF9BC ) {
        case 1:
            if ( D_801BF9B8 == 1 ) {
                r = cardPrims->unk_684[D_801BF9C4 + 1] & 0x1F;
                g = ( cardPrims->unk_684[D_801BF9C4 + 1] & 0x3E0 ) >> 5;
                b = ( cardPrims->unk_684[D_801BF9C4 + 1] & 0x7C00 ) >> 10;
                for ( i = 1; i < 16; i++ ) {
                    colour = cardPrims->unk_684[i];
                    cardPrims->unk_4D0[i - 1][0] = ( colour & 0x1F ) << 5;
                    cardPrims->unk_4D0[i - 1][1] = ( ( colour & 0x3E0 ) >> 5 ) << 5;
                    cardPrims->unk_4D0[i - 1][2] = ( ( colour & 0x7C00 ) >> 10 ) << 5;
                    cardPrims->unk_52A[i - 1][0] = r - ( colour & 0x1F );
                    cardPrims->unk_52A[i - 1][1] = g - ( ( colour & 0x3E0 ) >> 5 );
                    cardPrims->unk_52A[i - 1][2] = b - ( ( colour & 0x7C00 ) >> 10 );
                }
            } else if ( D_801BF9B8 > 33 ) {
                D_801BF9BC = 0;
                memset( cardPrims->unk_584.w, ( D_801BF9C4 + 1 ) << 4 | ( D_801BF9C4 + 1 ), 0x80 );
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
                cardPrims->unk_0[0].clut = GetClut( 0x1A0, 0x1E6 );
                cardPrims->unk_0[1].clut = GetClut( 0x1A0, 0x1E6 );
            } else {
                memset( cardPrims->unk_6A4, 0, 0x20 );
                for ( i = 1; i < 16; i++ ) {
                    cardPrims->unk_4D0[i - 1][0] += cardPrims->unk_52A[i - 1][0];
                    cardPrims->unk_4D0[i - 1][1] += cardPrims->unk_52A[i - 1][1];
                    cardPrims->unk_4D0[i - 1][2] += cardPrims->unk_52A[i - 1][2];
                    cardPrims->unk_6A4[i] = cardPrims->unk_4D0[i - 1][0] / 32
                                           | ( cardPrims->unk_4D0[i - 1][1] / 32 ) << 5
                                           | ( cardPrims->unk_4D0[i - 1][2] / 32 ) << 10 | 0x8000;
                }
                Gfx_LoadImage( cardPrims->unk_6A4, 0x1A0, 0x1E8, 16, 1 );
                cardPrims->unk_0[0].clut = GetClut( 0x1A0, 0x1E8 );
                cardPrims->unk_0[1].clut = GetClut( 0x1A0, 0x1E8 );
            }
            break;
        case 2:
            if ( D_801BF9B8 > 0x800 ) {
                D_801BF9BC = 0;
                for ( y = 0; y < 16; y++ ) {
                    for ( x = 0; x < 8; x++ ) {
                        cardPrims->unk_604.px[7 - x + y * 8] = ( cardPrims->unk_584.px[y * 8 + x] & 0xF ) << 4
                                                         | cardPrims->unk_584.px[y * 8 + x] >> 4;
                    }
                }
                cardPrims->unk_584 = cardPrims->unk_604;
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case 3:
            if ( D_801BF9B8 > 0x800 ) {
                D_801BF9BC = 0;
                for ( y = 0; y < 16; y++ ) {
                    memcpy( &cardPrims->unk_604.px[( 15 - y ) * 8], &cardPrims->unk_584.px[y * 8], 8 );
                }
                cardPrims->unk_584 = cardPrims->unk_604;
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case 4:
            if ( D_801BF9B8 > 0x400 ) {
                D_801BF9BC = 0;
                for ( y = 0; y < 16; y++ ) {
                    for ( x = 0; x < 16; x++ ) {
                        if ( !( y & 1 ) ) {
                            if ( !( x & 1 ) ) {
                                cardPrims->unk_604.px[7 - y / 2 + x * 8] =
                                    ( cardPrims->unk_584.px[y * 8 + x / 2] & 0xF ) << 4;
                            } else {
                                cardPrims->unk_604.px[7 - y / 2 + x * 8] =
                                    cardPrims->unk_584.px[y * 8 + x / 2] & 0xF0;
                            }
                        } else {
                            if ( !( x & 1 ) ) {
                                cardPrims->unk_604.px[7 - y / 2 + x * 8] |=
                                    cardPrims->unk_584.px[y * 8 + x / 2] & 0xF;
                            } else {
                                cardPrims->unk_604.px[7 - y / 2 + x * 8] |=
                                    cardPrims->unk_584.px[y * 8 + x / 2] >> 4;
                            }
                        }
                    }
                }
                cardPrims->unk_584 = cardPrims->unk_604;
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case 5:
            if ( D_801BF9B8 > 16 ) {
                D_801BF9BC = 0;
                for ( y = 0; y < 16; y++ ) {
                    memcpy( &cardPrims->unk_604.px[( ( y - 1 ) & 0xF ) * 8], &cardPrims->unk_584.px[y * 8], 8 );
                }
                cardPrims->unk_584 = cardPrims->unk_604;
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case 6:
            if ( D_801BF9B8 > 16 ) {
                D_801BF9BC = 0;
                for ( y = 0; y < 16; y++ ) {
                    memcpy( &cardPrims->unk_604.px[( ( y + 1 ) & 0xF ) * 8], &cardPrims->unk_584.px[y * 8], 8 );
                }
                cardPrims->unk_584 = cardPrims->unk_604;
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case 7:
            if ( D_801BF9B8 > 16 ) {
                D_801BF9BC = 0;
                memset( cardPrims->unk_604.w, 0, 0x80 );
                for ( y = 0; y < 16; y++ ) {
                    for ( x = 0; x < 16; x++ ) {
                        if ( !( x & 1 ) ) {
                            cardPrims->unk_604.px[y * 8 + ( ( ( x - 1 ) & 0xF ) >> 1 )] |=
                                ( cardPrims->unk_584.px[y * 8 + x / 2] & 0xF ) << 4;
                        } else {
                            cardPrims->unk_604.px[y * 8 + ( ( ( x - 1 ) & 0xF ) >> 1 )] |=
                                cardPrims->unk_584.px[y * 8 + x / 2] >> 4;
                        }
                    }
                }
                cardPrims->unk_584 = cardPrims->unk_604;
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case 8:
            if ( D_801BF9B8 > 16 ) {
                D_801BF9BC = 0;
                memset( cardPrims->unk_604.w, 0, 0x80 );
                for ( y = 0; y < 16; y++ ) {
                    for ( x = 0; x < 16; x++ ) {
                        if ( !( x & 1 ) ) {
                            cardPrims->unk_604.px[y * 8 + ( ( ( x + 1 ) & 0xF ) >> 1 )] |=
                                ( cardPrims->unk_584.px[y * 8 + x / 2] & 0xF ) << 4;
                        } else {
                            cardPrims->unk_604.px[y * 8 + ( ( ( x + 1 ) & 0xF ) >> 1 )] |=
                                cardPrims->unk_584.px[y * 8 + x / 2] >> 4;
                        }
                    }
                }
                cardPrims->unk_584 = cardPrims->unk_604;
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        }
        return;
    }

    if ( padHeld & 0x40000000 ) {
        if ( D_801BF9EC >= 24 && D_801BF9EC < 152 && D_801BF9F0 >= 32 && D_801BF9F0 < 160 ) {
            D_801BF9C8 = 0;
            x = ( D_801BF9EC - 24 ) / 8;
            y = ( D_801BF9F0 - 32 ) / 8;
            if ( !( x & 1 ) ) {
                cardPrims->unk_584.px[y * 8 + x / 2] =
                    ( cardPrims->unk_584.px[y * 8 + x / 2] & 0xF0 ) | ( D_801BF9C4 + 1 );
            } else {
                cardPrims->unk_584.px[y * 8 + x / 2] =
                    ( cardPrims->unk_584.px[y * 8 + x / 2] & 0xF ) | ( D_801BF9C4 + 1 ) << 4;
            }
            Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
        }
        if ( pad & 0x200000 ) {
            D_801BF9F8 = frameTimer.vsyncs & 7;
        }
        if ( ( frameTimer.vsyncs & 7 ) == D_801BF9F8 && D_801BF9C8 == 1 ) {
            r = cardPrims->unk_684[D_801BF9C4 + 1] & 0x1F;
            g = ( cardPrims->unk_684[D_801BF9C4 + 1] & 0x3E0 ) >> 5;
            b = ( cardPrims->unk_684[D_801BF9C4 + 1] & 0x7C00 ) >> 10;
            for ( i = 0; i < 3; i++ ) {
                if ( D_801BF9EC >= 37 && D_801BF9EC < 45 && D_801BF9F0 >= i * 9 + 186
                  && D_801BF9F0 < i * 9 + 194 ) {
                    switch ( i ) {
                    case 0:
                        if ( --r < 0 ) {
                            r = 0;
                        }
                        break;
                    case 1:
                        if ( --g < 0 ) {
                            g = 0;
                        }
                        break;
                    case 2:
                        if ( --b < 0 ) {
                            b = 0;
                        }
                        break;
                    }
                    cardPrims->unk_684[D_801BF9C4 + 1] = r | g << 5 | b << 10 | 0x8000;
                    Gfx_LoadImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
                    break;
                }
                if ( D_801BF9EC >= 56 && D_801BF9EC < 64 && D_801BF9F0 >= i * 9 + 186
                  && D_801BF9F0 < i * 9 + 194 ) {
                    switch ( i ) {
                    case 0:
                        if ( ++r > 31 ) {
                            r = 31;
                        }
                        break;
                    case 1:
                        if ( ++g > 31 ) {
                            g = 31;
                        }
                        break;
                    case 2:
                        if ( ++b > 31 ) {
                            b = 31;
                        }
                        break;
                    }
                    cardPrims->unk_684[D_801BF9C4 + 1] = r | g << 5 | b << 10 | 0x8000;
                    Gfx_LoadImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
                    break;
                }
                if ( D_801BF9EC >= 67 && D_801BF9EC < 115 && D_801BF9F0 >= i * 9 + 187
                  && D_801BF9F0 < i * 9 + 191 ) {
                    switch ( i ) {
                    case 0:
                        r = ( D_801BF9EC - 67 ) * 2 / 3;
                        break;
                    case 1:
                        g = ( D_801BF9EC - 67 ) * 2 / 3;
                        break;
                    case 2:
                        b = ( D_801BF9EC - 67 ) * 2 / 3;
                        break;
                    }
                    cardPrims->unk_684[D_801BF9C4 + 1] = r | g << 5 | b << 10 | 0x8000;
                    Gfx_LoadImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
                    break;
                }
            }
        }
    }
    for ( i = 0; i < 8; i++ ) {
        D_801BF9CC[i] = 0;
        if ( D_801BF9EC >= i % 4 * 24 + 24 && D_801BF9EC < i % 4 * 24 + 48
          && D_801BF9F0 >= i / 4 * 12 + 184 && D_801BF9F0 < i / 4 * 12 + 196 ) {
            D_801BF9CC[i] = 1;
        }
    }
    for ( i = 0; i < 2; i++ ) {
        D_801BF9E0[i] = 0;
        if ( D_801BF9EC >= 156 && D_801BF9EC < 180 && D_801BF9F0 >= i * 20 + 76
          && D_801BF9F0 < i * 20 + 92 ) {
            D_801BF9E0[i] = 1;
        }
    }
    for ( i = 0; i < 4; i++ ) {
        D_801BF9E0[i + 2] = 0;
        if ( i != 0 ) {
            if ( D_801BF9EC >= i * 28 + 184 && D_801BF9EC < i * 28 + 212
              && D_801BF9F0 >= 196 - i / 3 * 4 && D_801BF9F0 < 208 ) {
                D_801BF9E0[i + 2] = 1;
            }
        } else if ( D_801BF9EC >= 184 ) {
            // the wide button: each bound is its own test in retail (four slti); in one && chain
            // GCC merges each pair into an unsigned range test
            if ( D_801BF9EC < 216 ) {
                if ( D_801BF9F0 >= 196 ) {
                    if ( D_801BF9F0 < 208 ) {
                        D_801BF9E0[2] = 1;
                    }
                }
            }
        }
    }
    if ( padPressed & 0x40000000 ) {
        if ( D_801BF9EC >= 28 && D_801BF9EC < 148 && D_801BF9F0 >= 165 && D_801BF9F0 < 181 ) {
            D_801BF9C4 = ( D_801BF9EC - 28 ) / 8;
            D_801BF9C8 = 0;
        }
        if ( D_801BF9EC >= 128 && D_801BF9EC < 152 && D_801BF9F0 >= 184 && D_801BF9F0 < 208 ) {
            Snd_Play( 1 );
            D_801BF9C0 = ( D_801BF9C0 + 1 ) & 7;
        }
        if ( D_801BF9C8 == 0 ) {
            for ( i = 0; i < 8; i++ ) {
                if ( D_801BF9CC[i] == 1 ) {
                    Snd_Play( 1 );
                    D_801BF9B8 = 0;
                    D_801BF9BC = i + 1;
                    break;
                }
            }
        }
    }
    if ( padPressed & 0x80000000 ) {
        if ( D_801BF9EC >= 24 && D_801BF9EC < 152 && D_801BF9F0 >= 32 && D_801BF9F0 < 160 ) {
            x = ( D_801BF9EC - 24 ) / 8;
            y = ( D_801BF9F0 - 32 ) / 8;
            if ( !( x & 1 ) ) {
                D_801BF9C4 = ( cardPrims->unk_584.px[y * 8 + x / 2] & 0xF ) - 1;
            } else {
                D_801BF9C4 = ( cardPrims->unk_584.px[y * 8 + x / 2] >> 4 ) - 1;
            }
            D_801BF9C8 = 0;
        }
        if ( D_801BF9EC >= 28 && D_801BF9EC < 148 && D_801BF9F0 >= 165 && D_801BF9F0 < 181 ) {
            D_801BF9C4 = ( D_801BF9EC - 28 ) / 8;
            D_801BF9C8 = 1;
        }
    }
}

/*
================
Menu_IconEditorFrame

The icon editor's frame: the mouse and buttons (Menu_EditorInput), then on a click the colour
under the mouse is picked, and the buttons act: 0 takes the picked colour, 1 puts it back, 2
copies it, 3 puts all colours back and leaves (Menu_LeaveScreen)
================
*/
void Menu_IconEditorFrame( s32 pad )
{
    s32 i;
    s32 j;

    Menu_EditorInput( pad );
    if ( !( padPressed & 0x40000000 ) ) {
        return;
    }
    for ( i = 0; i < 16; i++ ) {
        if ( D_801BF9EC >= i % 4 * 28 + 0xBE && D_801BF9EC < i % 4 * 28 + 0xCE
          && D_801BF9F0 >= i / 4 * 28 + 0x20 && D_801BF9F0 < i / 4 * 28 + 0x30 ) {
            Snd_Play( 1 );
            scriptBlock.vars[0].str = iconEditorTexts[20];
            D_801BF9DC = i;
            Menu_DrawText( (u8 *)iconEditorTexts[D_801BF9DC], 0x100, 500, 14, 0,
                           textColour | 0x300 );
            break;
        }
    }
    for ( i = 0; i < 2; i++ ) {
        if ( D_801BF9E0[i] == 1 ) {
            Snd_Play( 1 );
            switch ( i ) {
            case 0:
                // RULE-EXCEPTION: R25, no prototype in scope (966F8.h): retail passes the computed
                // x and y unextended into the s16 parameters
                Gfx_StoreImage( cardPrims->unk_584.w, 0x180 + D_801BF9DC % 4 * 4,
                               0x128 + D_801BF9DC / 4 * 16, 4, 16 );
                Gfx_StoreImage( cardPrims->unk_684, 0x180, 0x1E6 + D_801BF9DC, 16, 1 );
                Gfx_LoadImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
                Gfx_LoadImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 1:
                Gfx_LoadImage( cardPrims->unk_584.w, 0x180 + D_801BF9DC % 4 * 4,
                               0x128 + D_801BF9DC / 4 * 16, 4, 16 );
                Gfx_LoadImage( cardPrims->unk_684, 0x180, 0x1E6 + D_801BF9DC, 16, 1 );
                break;
            }
        }
    }
    for ( i = 2; i < 4; i++ ) {
        if ( D_801BF9E0[i + 2] == 1 ) {
            Snd_Play( 1 );
            switch ( i ) {
            case 2:
                Gfx_StoreImage( cardPrims->unk_604.w, 0x190 + D_801BF9DC % 4 * 4,
                               0x128 + D_801BF9DC / 4 * 16, 4, 16 );
                Gfx_StoreImage( cardPrims->unk_6A4, 0x190, 0x1E6 + D_801BF9DC, 16, 1 );
                Gfx_LoadImage( cardPrims->unk_604.w, 0x180 + D_801BF9DC % 4 * 4,
                               0x128 + D_801BF9DC / 4 * 16, 4, 16 );
                Gfx_LoadImage( cardPrims->unk_6A4, 0x180, 0x1E6 + D_801BF9DC, 16, 1 );
                break;
            case 3:
                for ( j = 0; j < 6; j++ ) {
                    Gfx_StoreImage( cardPrims->unk_604.w, 0x180 + j % 4 * 4, 0x128 + j / 4 * 16, 4,
                                   16 );
                    Gfx_StoreImage( cardPrims->unk_6A4, 0x180, 0x1E6 + j, 16, 1 );
                    Gfx_LoadImage( cardPrims->unk_604.w, 0x380 + j * 4, 0x128, 4, 16 );
                    Gfx_LoadImage( cardPrims->unk_6A4, 0x3D0, 0x102 + j, 16, 1 );
                }
                for ( j = 6; j < 20; j++ ) {
                    Gfx_StoreImage( cardPrims->unk_604.w, 0x180 + j % 4 * 4, 0x128 + j / 4 * 16, 4,
                                   16 );
                    Gfx_StoreImage( cardPrims->unk_6A4, 0x180, 0x1E6 + j, 16, 1 );
                    Gfx_LoadImage( cardPrims->unk_604.w, 0x380 + ( j - 6 ) * 4, 0x140, 4, 16 );
                    Gfx_LoadImage( cardPrims->unk_6A4, 0x3E0, 0x100 + ( j - 6 ), 16, 1 );
                }
                Menu_LeaveScreen();
                return;
            }
        }
    }
}

/*
================
Menu_DrawWindowEditor

Draws the window editor into ot, buffer buf: the pulsing frames of the slider, of the button
D_801BF9DC and of its preview, the nine buttons, the switch D_801BF9F4 (dimmed unless
D_801BF9E4) and the preview tile, then the rest of the screen (Menu_DrawEditor)
================
*/
void Menu_DrawWindowEditor( u_long *ot, s32 buf )
{
    s32 i;
    s16 r;
    s16 g;
    s16 b;

    Menu_DrawPanel( &editorFramePanel, ot, buf, 0 );
    r = rsin( D_801BF9AC ) * 79 / ONE + 0xB0;
    g = rsin( D_801BF9B0 ) * 79 / ONE + 0xB0;
    b = rsin( D_801BF9B4 ) * 79 / ONE + 0xB0;
    Card_DrawFrame( &cardPrims->unk_2D0[buf][0], ot, &editorTilePanel, D_801BF9C4 * 8 + 20, 0x95,
                    8, 16, r, g, b );
    // RULE-EXCEPTION: R30, i is the button first and the loop's count after: retail keeps both
    // in one register ($fp), and a local of its own for the button moves the loop's start ahead
    // of the frames (229 words differ)
    i = D_801BF9DC;
    Card_DrawFrame( &cardPrims->unk_2D0[buf][2], ot, &editorPickPanel, D_801BE424[i].x,
                   D_801BE424[i].y, D_801BE424[i].w, D_801BE424[i].h,
                   r, g, b );
    Card_DrawFrame( &cardPrims->unk_2D0[buf][4], ot, &editorTilePanel,
                   80 - D_801BE424[i].w * 4, 80 - D_801BE424[i].h * 4,
                   D_801BE424[i].w * 8, D_801BE424[i].h * 8, r, g, b );
    D_801BF9AC = ( D_801BF9AC + 0x30 ) & 0xFFF;
    D_801BF9B0 = ( D_801BF9B0 + 0x30 ) & 0xFFF;
    D_801BF9B4 = ( D_801BF9B4 + 0x30 ) & 0xFFF;
    Menu_SetDrawTarget( ot, &editorPickPanel );
    for ( i = 0; i < 9; i++ ) {
        Menu_DrawSprt( D_801BE424[i].x, D_801BE424[i].y, D_801BE424[i].w, D_801BE424[i].h,
                       D_801BE424[i].u, D_801BE424[i].v, 0x1A0, 0x1E6 );
    }
    editorPickPanel.bright = 0x40;
    if ( D_801BF9E0[2] ) {
        editorPickPanel.bright = 0x80;
    }
    Menu_DrawSprt( 16, 0xB4, 32, 12, D_801BF9F4 * 32, 0xB0, 0x1A0, 0x1E7 );
    editorPickPanel.bright = 0x80;
    setXY0( &cardPrims->unk_450[buf], gameSettings.screenX + 0xCC, gameSettings.screenY + 0x5C );
    AddPrim( ot, &cardPrims->unk_450[buf] );
    Menu_DrawEditor( ot, buf );
}

/*
================
Menu_OpenWindowEditor

Opens the window editor: its state, the primitives (Card_SetupPrims), the panels and frame style,
the icons and CLUTs copied into the screen's VRAM area, the message and the mouse in the middle
================
*/
void Menu_OpenWindowEditor( void )
{
    s32 i;

    D_801BF9B0 = 0x555;
    D_801BF9AC = 0;
    D_801BF9B4 = 0xAAA;
    D_801BF9B8 = 0;
    D_801BF9C0 = 0;
    D_801BF9C4 = 0;
    D_801BF9C8 = 0;
    D_801BF9DC = 0;
    D_801BF9F8 = 0;
    D_801BF9F4 = 0;
    Card_SetupPrims();
    Menu_OpenPanel( &editorTilePanel, &editorTileRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_OpenPanel( &editorPickPanel, &editorPickRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    panelStyles[1].tpage = 0x36;
    panelStyles[1].clut = getClut( 0x1A0, 0x1E6 );
    panelStyles[1].twX = 8;
    panelStyles[1].twY = 8;
    Menu_OpenPanel( &editorFramePanel, &editorFrameRect,
                    PANELF_NO_SHADOW | PANELF_INSTANT | PANELF_STYLE( 1 ) );
    for ( i = 0; i < 4; i++ ) {
        // RULE-EXCEPTION: R25, no prototype in scope (966F8.h): retail passes the computed
        // x and y unextended into the s16 parameters
        Gfx_StoreImage( cardPrims->unk_584.w, 0x382 + i % 2 * 4, 0x108 + i / 2 * 16, 4, 16 );
        Gfx_LoadImage( cardPrims->unk_584.w, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4, 16 );
        Gfx_LoadImage( cardPrims->unk_584.w, 0x1A0 + i % 2 * 4, 0x128 + i / 2 * 16, 4, 16 );
    }
    Gfx_StoreImage( cardPrims->unk_684, 0x3D0, 0x100, 16, 1 );
    Gfx_LoadImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
    Gfx_LoadImage( cardPrims->unk_684, 0x190, 0x1E6, 16, 1 );
    Gfx_StoreImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
    Gfx_StoreImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
    scriptBlock.vars[0].str = windowEditorTexts[9];
    Menu_DrawText( (u8 *)windowEditorTexts[D_801BF9DC], 0x100, 500, 14, 0, textColour | 0x300 );
    padBlock.flags = ( padBlock.flags & 0x7F ) | MOUSEF_PLACE;
    padBlock.mouse.x = 0xA0;
    padBlock.mouse.y = 0x78;
}

/*
================
Menu_CloseWindowEditor
================
*/
void Menu_CloseWindowEditor( void )
{
    Menu_ClosePanel( &editorTilePanel );
    Menu_ClosePanel( &editorPickPanel );
    Menu_ClosePanel( &editorFramePanel );
    padBlock.flags = ( padBlock.flags | MOUSEF_OFF ) & ( MOUSEF_OFF | MOUSEF_READ );
}

/*
================
Menu_WindowEditorFrame

The window editor's frame: the mouse and buttons (Menu_EditorInput), then on a click the button
under the mouse is picked, and the buttons act: 0 takes the picked button's image, 1 puts it
back; then 2 steps the switch D_801BF9F4, 3 copies the image, 4 puts all back and leaves
(Menu_LeaveScreen)
================
*/
void Menu_WindowEditorFrame( s32 pad )
{
    s32 i;

    Menu_EditorInput( pad );
    if ( !( padPressed & 0x40000000 ) ) {
        return;
    }
    for ( i = 0; i < 9; i++ ) {
        if ( D_801BF9EC >= D_801BE424[i].x + 0xA8
          && D_801BF9EC < D_801BE424[i].x + 0xA8 + D_801BE424[i].w
          && D_801BF9F0 >= D_801BE424[i].y + 0x10
          && D_801BF9F0 < D_801BE424[i].y + 0x10 + D_801BE424[i].h ) {
            Snd_Play( 1 );
            scriptBlock.vars[0].str = windowEditorTexts[9];
            D_801BF9DC = i;
            Menu_DrawText( (u8 *)windowEditorTexts[D_801BF9DC], 0x100, 500, 14, 0,
                           textColour | 0x300 );
            break;
        }
    }
    for ( i = 0; i < 2; i++ ) {
        if ( D_801BF9E0[i] == 1 ) {
            Snd_Play( 1 );
            // RULE-EXCEPTION: R25, no prototype of Gfx_StoreImage/Gfx_LoadImage in scope (966F8.h):
            // here and below retail passes the halfwords and computed ints unextended into
            // their s16 parameters
            switch ( i ) {
            case 0:
                Gfx_StoreImage( cardPrims->unk_604.w, 0x180 + D_801BE424[D_801BF9DC].u / 4,
                               0x100 + D_801BE424[D_801BF9DC].v, D_801BE424[D_801BF9DC].w / 4,
                               D_801BE424[D_801BF9DC].h );
                Gfx_LoadImage( cardPrims->unk_604.w,
                               0x180 + ( 0x34 - D_801BE424[D_801BF9DC].w / 2 ) / 4,
                               0x110 - D_801BE424[D_801BF9DC].h / 2, D_801BE424[D_801BF9DC].w / 4,
                               D_801BE424[D_801BF9DC].h );
                Gfx_StoreImage( cardPrims->unk_584.w, 0x18B, 0x108, 4, 16 );
                break;
            case 1:
                Gfx_StoreImage( cardPrims->unk_604.w,
                               0x180 + ( 0x34 - D_801BE424[D_801BF9DC].w / 2 ) / 4,
                               0x110 - D_801BE424[D_801BF9DC].h / 2, D_801BE424[D_801BF9DC].w / 4,
                               D_801BE424[D_801BF9DC].h );
                Gfx_LoadImage( cardPrims->unk_604.w, 0x180 + D_801BE424[D_801BF9DC].u / 4,
                               0x100 + D_801BE424[D_801BF9DC].v, D_801BE424[D_801BF9DC].w / 4,
                               D_801BE424[D_801BF9DC].h );
                break;
            }
        }
    }
    // BUG: cases 0 and 2 count the image loop with i, the button loop's own counter: it ends
    // at 4, so the buttons after them are not looked at in this frame
    for ( i = 0; i < 4; i++ ) {
        if ( D_801BF9E0[i + 2] == 1 ) {
            Snd_Play( 1 );
            switch ( i ) {
            case 0:
                D_801BF9F4 = ( D_801BF9F4 + 1 ) % 4;
                for ( ; i < 4; i++ ) {
                    Gfx_StoreImage( cardPrims->unk_604.w, D_801BF9F4 * 8 + 0x180 + i % 2 * 4,
                                   0x1C0 + i / 2 * 16, 4, 16 );
                    Gfx_LoadImage( cardPrims->unk_604.w, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                Gfx_StoreImage( cardPrims->unk_684, 0x1A0, 0x1EA + D_801BF9F4, 16, 1 );
                Gfx_LoadImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 2:
                for ( i = 0; i < 4; i++ ) {
                    Gfx_StoreImage( cardPrims->unk_604.w, 0x1A0 + i % 2 * 4, 0x128 + i / 2 * 16, 4,
                                   16 );
                    Gfx_LoadImage( cardPrims->unk_604.w, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                Gfx_StoreImage( cardPrims->unk_684, 0x190, 0x1E6, 16, 1 );
                Gfx_LoadImage( cardPrims->unk_684, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 3:
                for ( i = 0; i < 4; i++ ) {
                    Gfx_StoreImage( cardPrims->unk_584.w, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                    Gfx_LoadImage( cardPrims->unk_584.w, 0x382 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                Gfx_LoadImage( cardPrims->unk_684, 0x3D0, 0x100, 16, 1 );
                Menu_LeaveScreen();
                return;
            }
        }
    }
}
