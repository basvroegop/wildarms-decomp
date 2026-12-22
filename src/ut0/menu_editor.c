// menu_editor.c -- UT0.OVR: the two editors, of the menu icons ("Icon") and of the windows' frame
// ("Window")
// Unit boundaries and evidence: reports/overlays.md.
// Starts at file offset 0x9E5C of UT0.OVR, formerly 9E5C.c; the file name is invented (R7).

#include "common.h"
#include "ut0/ut0.h"

/* ===== What both editors draw ===== */

/*
================
Menu_DrawEditor

Draws what the two editors share into ot, buffer buf: the edited image, eight times its size,
turning while a tool flips or turns it (EDTOOL_FLIP_X .. EDTOOL_TURN) or sliding round
(EDTOOL_UP .. EDTOOL_RIGHT, clipped by two drawing areas), the 15 colour swatches, the picked
one's r, g, b as bars and numbers or the tool buttons, the other buttons, the colour behind the
image, then the two panels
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

    if ( editorTool >= EDTOOL_UP ) {
        setRECT( &rect, gameSettings.screenX,
                 gameSettings.screenY + displayState.buffer * gameSettings.screenH, 320, 240 );
        SetDrawArea( &editorPrims->areas[buf][0], &rect );
        AddPrim( ot, &editorPrims->areas[buf][0] );
    }
    switch ( editorTool ) {
    case EDTOOL_FILL:
        editorToolTime++;
        break;
    case EDTOOL_FLIP_X:
        x0 = 88 - 68 * rcos( editorToolTime ) / ONE;
        x1 = 88 - -68 * rcos( editorToolTime ) / ONE;
        x2 = 88 - 68 * rcos( editorToolTime ) / ONE;
        x3 = 88 - -68 * rcos( editorToolTime ) / ONE;
        x0 += gameSettings.screenX;
        x1 += gameSettings.screenX;
        y0 = y1 = gameSettings.screenY + 28;
        x2 += gameSettings.screenX;
        x3 += gameSettings.screenX;
        y2 = y3 = gameSettings.screenY + 164;
        setXY4( &editorPrims->canvas[buf], x0, y0, x1, y1, x2, y2, x3, y3 );
        editorToolTime = ( editorToolTime + 0x40 ) & 0xFFF;
        break;
    case EDTOOL_FLIP_Y:
        y0 = 96 - 68 * rcos( editorToolTime ) / ONE;
        y1 = 96 - 68 * rcos( editorToolTime ) / ONE;
        y2 = 96 - -68 * rcos( editorToolTime ) / ONE;
        y3 = 96 - -68 * rcos( editorToolTime ) / ONE;
        y0 += gameSettings.screenY;
        y1 += gameSettings.screenY;
        x0 = x2 = gameSettings.screenX + 20;
        y2 += gameSettings.screenY;
        x1 = x3 = gameSettings.screenX + 156;
        y3 += gameSettings.screenY;
        setXY4( &editorPrims->canvas[buf], x0, y0, x1, y1, x2, y2, x3, y3 );
        editorToolTime = ( editorToolTime + 0x40 ) & 0xFFF;
        break;
    case EDTOOL_TURN:
        x0 = 88 - ( 68 * rcos( editorToolTime ) - 68 * rsin( editorToolTime ) ) / ONE;
        y0 = 96 - ( 68 * rsin( editorToolTime ) + 68 * rcos( editorToolTime ) ) / ONE;
        x1 = 88 - ( -68 * rcos( editorToolTime ) - 68 * rsin( editorToolTime ) ) / ONE;
        y1 = 96 - ( -68 * rsin( editorToolTime ) + 68 * rcos( editorToolTime ) ) / ONE;
        x2 = 88 - ( 68 * rcos( editorToolTime ) - -68 * rsin( editorToolTime ) ) / ONE;
        y2 = 96 - ( 68 * rsin( editorToolTime ) + -68 * rcos( editorToolTime ) ) / ONE;
        x3 = 88 - ( -68 * rcos( editorToolTime ) - -68 * rsin( editorToolTime ) ) / ONE;
        y3 = 96 - ( -68 * rsin( editorToolTime ) + -68 * rcos( editorToolTime ) ) / ONE;
        x0 += gameSettings.screenX;
        y0 += gameSettings.screenY;
        x1 += gameSettings.screenX;
        y1 += gameSettings.screenY;
        x2 += gameSettings.screenX;
        y2 += gameSettings.screenY;
        x3 += gameSettings.screenX;
        y3 += gameSettings.screenY;
        setXY4( &editorPrims->canvas[buf], x0, y0, x1, y1, x2, y2, x3, y3 );
        editorToolTime = ( editorToolTime + 0x40 ) & 0xFFF;
        break;
    case EDTOOL_UP:
        setXYWH( &editorPrims->canvasCopy[buf], gameSettings.screenX + 20,
                 156 - editorToolTime / 2 + gameSettings.screenY, 136, 136 );
        AddPrim( ot, &editorPrims->canvasCopy[buf] );
        setXYWH( &editorPrims->canvas[buf], gameSettings.screenX + 20,
                 28 - editorToolTime / 2 + gameSettings.screenY, 136, 136 );
        editorToolTime++;
        break;
    case EDTOOL_DOWN:
        setXYWH( &editorPrims->canvasCopy[buf], gameSettings.screenX + 20,
                 editorToolTime / 2 - 100 + gameSettings.screenY, 136, 136 );
        AddPrim( ot, &editorPrims->canvasCopy[buf] );
        setXYWH( &editorPrims->canvas[buf], gameSettings.screenX + 20,
                 editorToolTime / 2 + 28 + gameSettings.screenY, 136, 136 );
        editorToolTime++;
        break;
    case EDTOOL_LEFT:
        setXYWH( &editorPrims->canvasCopy[buf], 148 - editorToolTime / 2 + gameSettings.screenX,
                 gameSettings.screenY + 28, 136, 136 );
        AddPrim( ot, &editorPrims->canvasCopy[buf] );
        setXYWH( &editorPrims->canvas[buf], 20 - editorToolTime / 2 + gameSettings.screenX,
                 gameSettings.screenY + 28, 136, 136 );
        editorToolTime++;
        break;
    case EDTOOL_RIGHT:
        setXYWH( &editorPrims->canvasCopy[buf], editorToolTime / 2 - 108 + gameSettings.screenX,
                 gameSettings.screenY + 28, 136, 136 );
        AddPrim( ot, &editorPrims->canvasCopy[buf] );
        setXYWH( &editorPrims->canvas[buf], editorToolTime / 2 + 20 + gameSettings.screenX,
                 gameSettings.screenY + 28, 136, 136 );
        editorToolTime++;
        break;
    default:
        setXYWH( &editorPrims->canvas[buf], gameSettings.screenX + 20, gameSettings.screenY + 28,
                 136, 136 );
        break;
    }
    AddPrim( ot, &editorPrims->canvas[buf] );
    if ( editorTool >= EDTOOL_UP ) {
        setRECT( &rect, gameSettings.screenX + 24,
                 displayState.buffer * gameSettings.screenH + 32 + gameSettings.screenY, 128, 128 );
        SetDrawArea( &editorPrims->areas[buf][1], &rect );
        AddPrim( ot, &editorPrims->areas[buf][1] );
    }

    Menu_SetDrawTarget( ot, &editorTilePanel );
    for ( i = 0; i < 15; i++ ) {
        colour = editorPrims->clut[i + 1];
        r = colour & 0x1F;
        g = ( colour & 0x3E0 ) >> 5;
        b = ( colour & 0x7C00 ) >> 10;
        setRGB0( &editorPrims->swatches[buf][i], r * 8, g * 8, b * 8 );
        setXY0( &editorPrims->swatches[buf][i], i * 8 + 28 + gameSettings.screenX,
                gameSettings.screenY + 165 );
        AddPrim( ot, &editorPrims->swatches[buf][i] );
        if ( i == editorColour ) {
            x2 = editorMixing;
            if ( x2 == 1 ) {
                textSpacing.advance = 5;
                Menu_Printf( 38, 169, textColour, 1, "%2d", r );
                Menu_Printf( 38, 178, textColour, 1, "%2d", g );
                Menu_Printf( 38, 187, textColour, 1, "%2d", b );
                Menu_SetTPage( 0x3C0, 0x100 );
                setXY0( &editorPrims->barR[buf], gameSettings.screenX + 67,
                        gameSettings.screenY + 187 );
                setXY0( &editorPrims->barG[buf], gameSettings.screenX + 67,
                        gameSettings.screenY + 196 );
                setXY0( &editorPrims->barB[buf], gameSettings.screenX + 67,
                        gameSettings.screenY + 205 );
                setWH( &editorPrims->barR[buf], ( ( colour & 0x1F ) + 1 ) * 3 >> 1, 4 );
                setWH( &editorPrims->barG[buf], ( ( ( colour & 0x3E0 ) >> 5 ) + 1 ) * 3 >> 1, 4 );
                setWH( &editorPrims->barB[buf], ( ( ( colour & 0x7C00 ) >> 10 ) + 1 ) * 3 >> 1, 4 );
                if ( ( colour & 0x1F ) + 1 != 1 ) {
                    AddPrim( ot, &editorPrims->barR[buf] );
                }
                if ( ( ( colour & 0x3E0 ) >> 5 ) + 1 != 1 ) {
                    AddPrim( ot, &editorPrims->barG[buf] );
                }
                if ( ( ( colour & 0x7C00 ) >> 10 ) + 1 != 1 ) {
                    AddPrim( ot, &editorPrims->barB[buf] );
                }
            }
        }
    }
    if ( editorMixing == 0 ) {
        for ( i = 0; i < 8; i++ ) {
            editorTilePanel.bright = 0x40;
            if ( editorToolHover[i] != 0 ) {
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
        if ( editorButtonHover[i] != 0 ) {
            editorTilePanel.bright = 0x80;
        }
        Menu_DrawSprt( 148, i * 20 + 60, 24, 16, i * 32 + 192, 0, 0x1A0, 0x1E7 );
    }
    editorTilePanel.bright = 0x80;
    Menu_DrawSprt( 124, 172, 16, 16, 44, 8, 0x1A0, 0x1E6 );

    Menu_SetDrawTarget( ot, &editorPickPanel );
    for ( i = 2; i < 4; i++ ) {
        editorPickPanel.bright = 0x40;
        if ( editorButtonHover[i + 2] != 0 ) {
            editorPickPanel.bright = 0x80;
        }
        Menu_DrawSprt( i * 28 + 16, 180 - i / 3 * 4, 28, i / 3 * 4 + 12, i * 32 + 64, 0, 0x1A0,
                       0x1E7 );
    }
    editorPickPanel.bright = 0x80;
    Menu_SetTPage( 0x180, 0x100 );
    Menu_DrawSprt( 12, 156, 120, 12, 0, 244, 0x3C0, 0x10F );
    Menu_SetTPage( 0x100, 0x1F4 );
    setRGB0( &editorPrims->partsBackdrop[buf], editorBackdrops[editorBackdrop][0],
             editorBackdrops[editorBackdrop][1], editorBackdrops[editorBackdrop][2] );
    setRGB0( &editorPrims->backdropButton[buf], editorBackdrops[editorBackdrop][0],
             editorBackdrops[editorBackdrop][1], editorBackdrops[editorBackdrop][2] );
    setXY0( &editorPrims->backdropButton[buf], gameSettings.screenX + 128,
            gameSettings.screenY + 184 );
    AddPrim( ot, &editorPrims->backdropButton[buf] );
    editorPickPanel.bright = 0x80;
    Menu_DrawPanel( &editorPickPanel, ot, buf, 0 );
    editorTilePanel.bright = 0x80;
    Menu_DrawPanel( &editorTilePanel, ot, buf, 0 );
}

/* ===== The icon editor ===== */

/*
================
Menu_DrawIconEditor

Draws the 4 x 4 grid of icons and the two pulsing frames (around the picked swatch and the picked
icon) into ot, buffer buf, then the rest of the screen (Menu_DrawEditor)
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
    r = rsin( editorPulseR ) * 79 / ONE + 0xB0;
    g = rsin( editorPulseG ) * 79 / ONE + 0xB0;
    b = rsin( editorPulseB ) * 79 / ONE + 0xB0;
    Card_DrawFrame( &editorPrims->frames[buf][0], ot, &editorTilePanel, editorColour * 8 + 20, 0x95,
                    8, 16, r, g, b );
    Card_DrawFrame( &editorPrims->frames[buf][2], ot, &editorPickPanel, editorPick % 4 * 28 + 22,
                   editorPick / 4 * 28 + 16, 16, 16, r, g, b );
    editorPulseR = ( editorPulseR + 0x30 ) & 0xFFF;
    editorPulseG = ( editorPulseG + 0x30 ) & 0xFFF;
    editorPulseB = ( editorPulseB + 0x30 ) & 0xFFF;
    Menu_DrawEditor( ot, buf );
}

/*
================
Menu_OpenIconEditor

Opens the icon editor: its state, the primitives (Menu_SetupEditorPrims), the panels, the icons and
their CLUTs copied to where the editor draws them from, through the buffers of editorPrims, the
picked icon's name and the mouse in the middle
================
*/
void Menu_OpenIconEditor( void )
{
    s32 i;

    editorPulseG = 0x555;
    editorPulseR = 0;
    editorPulseB = 0xAAA;
    editorToolTime = 0;
    editorBackdrop = 0;
    editorColour = 0;
    editorMixing = 0;
    editorPick = 0;
    editorRepeatPhase = 0;
    Menu_SetupEditorPrims();
    Menu_OpenPanel( &editorTilePanel, &editorTileRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_OpenPanel( &editorPickPanel, &editorPickRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    for ( i = 0; i < 6; i++ ) {
        // RULE-EXCEPTION: R25, no prototype in scope (game_save.h): retail passes the computed
        // x and y unextended into the s16 parameters
        Gfx_StoreImage( editorPrims->icon.w, 0x380 + i * 4, 0x128, 4, 16 );
        Gfx_StoreImage( editorPrims->clut, 0x3D0, 0x102 + i, 16, 1 );
        Gfx_LoadImage( editorPrims->icon.w, 0x180 + i % 4 * 4, 0x128 + i / 4 * 16, 4, 16 );
        Gfx_LoadImage( editorPrims->clut, 0x180, 0x1E6 + i, 16, 1 );
    }
    for ( i = 6; i < 20; i++ ) {
        Gfx_StoreImage( editorPrims->icon.w, 0x380 + ( i - 6 ) * 4, 0x140, 4, 16 );
        Gfx_StoreImage( editorPrims->clut, 0x3E0, 0x100 + ( i - 6 ), 16, 1 );
        Gfx_LoadImage( editorPrims->icon.w, 0x180 + i % 4 * 4, 0x128 + i / 4 * 16, 4, 16 );
        Gfx_LoadImage( editorPrims->clut, 0x180, 0x1E6 + i, 16, 1 );
    }
    Gfx_StoreImage( editorPrims->clut, 0x1A0, 0x1F5, 16, 1 );
    for ( i = 16; i < 20; i++ ) {
        Gfx_LoadImage( editorPrims->clut, 0x190, 0x1E6 + i, 16, 1 );
    }
    Gfx_StoreImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
    Gfx_StoreImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
    scriptBlock.vars[0].str = iconEditorTexts[20];
    Menu_DrawText( (u8 *)iconEditorTexts[editorPick], 0x100, 500, 14, 0, textColour | 0x300 );
    padBlock.flags = ( padBlock.flags & 0x7F ) | MOUSEF_PLACE;
    padBlock.mouse.x = 0xA0;
    padBlock.mouse.y = 0x78;
}

/*
================
Menu_CloseIconEditor

Closes the panels and gives the mouse back
================
*/
void Menu_CloseIconEditor( void )
{
    Menu_ClosePanel( &editorTilePanel );
    Menu_ClosePanel( &editorPickPanel );
    padBlock.flags = ( padBlock.flags | MOUSEF_OFF ) & ( MOUSEF_OFF | MOUSEF_READ );
}

/* ===== Both editors' input ===== */

/*
================
Menu_EditorInput

The input the two editors share, pad's buttons as the mouse: moves the mouse, then runs the tool
editorTool (EDTOOL_FILL fades the CLUT to the picked colour first) once its turn is drawn;
without a tool, the held button paints a pixel or changes the mixed colour's r, g, b, the
buttons under the mouse light up, a click picks a colour or starts a tool, and the other button
picks the colour under the mouse, or mixes that of a swatch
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
    editorMouseX = padBlock.mouse.x;
    editorMouseY = padBlock.mouse.y;

    if ( editorTool != 0 ) {
        switch ( editorTool ) {
        case EDTOOL_FILL:
            if ( editorToolTime == 1 ) {
                r = editorPrims->clut[editorColour + 1] & 0x1F;
                g = ( editorPrims->clut[editorColour + 1] & 0x3E0 ) >> 5;
                b = ( editorPrims->clut[editorColour + 1] & 0x7C00 ) >> 10;
                for ( i = 1; i < 16; i++ ) {
                    colour = editorPrims->clut[i];
                    editorPrims->fade[i - 1][0] = ( colour & 0x1F ) << 5;
                    editorPrims->fade[i - 1][1] = ( ( colour & 0x3E0 ) >> 5 ) << 5;
                    editorPrims->fade[i - 1][2] = ( ( colour & 0x7C00 ) >> 10 ) << 5;
                    editorPrims->fadeStep[i - 1][0] = r - ( colour & 0x1F );
                    editorPrims->fadeStep[i - 1][1] = g - ( ( colour & 0x3E0 ) >> 5 );
                    editorPrims->fadeStep[i - 1][2] = b - ( ( colour & 0x7C00 ) >> 10 );
                }
            } else if ( editorToolTime > 33 ) {
                editorTool = 0;
                memset( editorPrims->icon.w, ( editorColour + 1 ) << 4 | ( editorColour + 1 ),
                        0x80 );
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
                editorPrims->canvas[0].clut = GetClut( 0x1A0, 0x1E6 );
                editorPrims->canvas[1].clut = GetClut( 0x1A0, 0x1E6 );
            } else {
                memset( editorPrims->workClut, 0, 0x20 );
                for ( i = 1; i < 16; i++ ) {
                    editorPrims->fade[i - 1][0] += editorPrims->fadeStep[i - 1][0];
                    editorPrims->fade[i - 1][1] += editorPrims->fadeStep[i - 1][1];
                    editorPrims->fade[i - 1][2] += editorPrims->fadeStep[i - 1][2];
                    editorPrims->workClut[i] = editorPrims->fade[i - 1][0] / 32
                                           | ( editorPrims->fade[i - 1][1] / 32 ) << 5
                                           | ( editorPrims->fade[i - 1][2] / 32 ) << 10 | 0x8000;
                }
                Gfx_LoadImage( editorPrims->workClut, 0x1A0, 0x1E8, 16, 1 );
                editorPrims->canvas[0].clut = GetClut( 0x1A0, 0x1E8 );
                editorPrims->canvas[1].clut = GetClut( 0x1A0, 0x1E8 );
            }
            break;
        case EDTOOL_FLIP_X:
            if ( editorToolTime > 0x800 ) {
                editorTool = 0;
                for ( y = 0; y < 16; y++ ) {
                    for ( x = 0; x < 8; x++ ) {
                        editorPrims->work.px[7 - x + y * 8] =
                            ( editorPrims->icon.px[y * 8 + x] & 0xF ) << 4
                            | editorPrims->icon.px[y * 8 + x] >> 4;
                    }
                }
                editorPrims->icon = editorPrims->work;
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case EDTOOL_FLIP_Y:
            if ( editorToolTime > 0x800 ) {
                editorTool = 0;
                for ( y = 0; y < 16; y++ ) {
                    memcpy( &editorPrims->work.px[( 15 - y ) * 8], &editorPrims->icon.px[y * 8],
                            8 );
                }
                editorPrims->icon = editorPrims->work;
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case EDTOOL_TURN:
            if ( editorToolTime > 0x400 ) {
                editorTool = 0;
                for ( y = 0; y < 16; y++ ) {
                    for ( x = 0; x < 16; x++ ) {
                        if ( !( y & 1 ) ) {
                            if ( !( x & 1 ) ) {
                                editorPrims->work.px[7 - y / 2 + x * 8] =
                                    ( editorPrims->icon.px[y * 8 + x / 2] & 0xF ) << 4;
                            } else {
                                editorPrims->work.px[7 - y / 2 + x * 8] =
                                    editorPrims->icon.px[y * 8 + x / 2] & 0xF0;
                            }
                        } else {
                            if ( !( x & 1 ) ) {
                                editorPrims->work.px[7 - y / 2 + x * 8] |=
                                    editorPrims->icon.px[y * 8 + x / 2] & 0xF;
                            } else {
                                editorPrims->work.px[7 - y / 2 + x * 8] |=
                                    editorPrims->icon.px[y * 8 + x / 2] >> 4;
                            }
                        }
                    }
                }
                editorPrims->icon = editorPrims->work;
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case EDTOOL_UP:
            if ( editorToolTime > 16 ) {
                editorTool = 0;
                for ( y = 0; y < 16; y++ ) {
                    memcpy( &editorPrims->work.px[( ( y - 1 ) & 0xF ) * 8],
                            &editorPrims->icon.px[y * 8], 8 );
                }
                editorPrims->icon = editorPrims->work;
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case EDTOOL_DOWN:
            if ( editorToolTime > 16 ) {
                editorTool = 0;
                for ( y = 0; y < 16; y++ ) {
                    memcpy( &editorPrims->work.px[( ( y + 1 ) & 0xF ) * 8],
                            &editorPrims->icon.px[y * 8], 8 );
                }
                editorPrims->icon = editorPrims->work;
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case EDTOOL_LEFT:
            if ( editorToolTime > 16 ) {
                editorTool = 0;
                memset( editorPrims->work.w, 0, 0x80 );
                for ( y = 0; y < 16; y++ ) {
                    for ( x = 0; x < 16; x++ ) {
                        if ( !( x & 1 ) ) {
                            editorPrims->work.px[y * 8 + ( ( ( x - 1 ) & 0xF ) >> 1 )] |=
                                ( editorPrims->icon.px[y * 8 + x / 2] & 0xF ) << 4;
                        } else {
                            editorPrims->work.px[y * 8 + ( ( ( x - 1 ) & 0xF ) >> 1 )] |=
                                editorPrims->icon.px[y * 8 + x / 2] >> 4;
                        }
                    }
                }
                editorPrims->icon = editorPrims->work;
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        case EDTOOL_RIGHT:
            if ( editorToolTime > 16 ) {
                editorTool = 0;
                memset( editorPrims->work.w, 0, 0x80 );
                for ( y = 0; y < 16; y++ ) {
                    for ( x = 0; x < 16; x++ ) {
                        if ( !( x & 1 ) ) {
                            editorPrims->work.px[y * 8 + ( ( ( x + 1 ) & 0xF ) >> 1 )] |=
                                ( editorPrims->icon.px[y * 8 + x / 2] & 0xF ) << 4;
                        } else {
                            editorPrims->work.px[y * 8 + ( ( ( x + 1 ) & 0xF ) >> 1 )] |=
                                editorPrims->icon.px[y * 8 + x / 2] >> 4;
                        }
                    }
                }
                editorPrims->icon = editorPrims->work;
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
            }
            break;
        }
        return;
    }

    if ( padHeld & 0x40000000 ) {
        if ( editorMouseX >= 24 && editorMouseX < 152 && editorMouseY >= 32
             && editorMouseY < 160 ) {
            editorMixing = 0;
            x = ( editorMouseX - 24 ) / 8;
            y = ( editorMouseY - 32 ) / 8;
            if ( !( x & 1 ) ) {
                editorPrims->icon.px[y * 8 + x / 2] =
                    ( editorPrims->icon.px[y * 8 + x / 2] & 0xF0 ) | ( editorColour + 1 );
            } else {
                editorPrims->icon.px[y * 8 + x / 2] =
                    ( editorPrims->icon.px[y * 8 + x / 2] & 0xF ) | ( editorColour + 1 ) << 4;
            }
            Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
        }
        if ( pad & 0x200000 ) {
            editorRepeatPhase = frameTimer.vsyncs & 7;
        }
        if ( ( frameTimer.vsyncs & 7 ) == editorRepeatPhase && editorMixing == 1 ) {
            r = editorPrims->clut[editorColour + 1] & 0x1F;
            g = ( editorPrims->clut[editorColour + 1] & 0x3E0 ) >> 5;
            b = ( editorPrims->clut[editorColour + 1] & 0x7C00 ) >> 10;
            for ( i = 0; i < 3; i++ ) {
                if ( editorMouseX >= 37 && editorMouseX < 45 && editorMouseY >= i * 9 + 186
                  && editorMouseY < i * 9 + 194 ) {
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
                    editorPrims->clut[editorColour + 1] = r | g << 5 | b << 10 | 0x8000;
                    Gfx_LoadImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
                    break;
                }
                if ( editorMouseX >= 56 && editorMouseX < 64 && editorMouseY >= i * 9 + 186
                  && editorMouseY < i * 9 + 194 ) {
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
                    editorPrims->clut[editorColour + 1] = r | g << 5 | b << 10 | 0x8000;
                    Gfx_LoadImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
                    break;
                }
                if ( editorMouseX >= 67 && editorMouseX < 115 && editorMouseY >= i * 9 + 187
                  && editorMouseY < i * 9 + 191 ) {
                    switch ( i ) {
                    case 0:
                        r = ( editorMouseX - 67 ) * 2 / 3;
                        break;
                    case 1:
                        g = ( editorMouseX - 67 ) * 2 / 3;
                        break;
                    case 2:
                        b = ( editorMouseX - 67 ) * 2 / 3;
                        break;
                    }
                    editorPrims->clut[editorColour + 1] = r | g << 5 | b << 10 | 0x8000;
                    Gfx_LoadImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
                    break;
                }
            }
        }
    }
    for ( i = 0; i < 8; i++ ) {
        editorToolHover[i] = 0;
        if ( editorMouseX >= i % 4 * 24 + 24 && editorMouseX < i % 4 * 24 + 48
          && editorMouseY >= i / 4 * 12 + 184 && editorMouseY < i / 4 * 12 + 196 ) {
            editorToolHover[i] = 1;
        }
    }
    for ( i = 0; i < 2; i++ ) {
        editorButtonHover[i] = 0;
        if ( editorMouseX >= 156 && editorMouseX < 180 && editorMouseY >= i * 20 + 76
          && editorMouseY < i * 20 + 92 ) {
            editorButtonHover[i] = 1;
        }
    }
    for ( i = 0; i < 4; i++ ) {
        editorButtonHover[i + 2] = 0;
        if ( i != 0 ) {
            if ( editorMouseX >= i * 28 + 184 && editorMouseX < i * 28 + 212
              && editorMouseY >= 196 - i / 3 * 4 && editorMouseY < 208 ) {
                editorButtonHover[i + 2] = 1;
            }
        } else if ( editorMouseX >= 184 ) {
            // the wide button: each bound is its own test in retail (four slti); in one && chain
            // GCC merges each pair into an unsigned range test
            if ( editorMouseX < 216 ) {
                if ( editorMouseY >= 196 ) {
                    if ( editorMouseY < 208 ) {
                        editorButtonHover[2] = 1;
                    }
                }
            }
        }
    }
    if ( padPressed & 0x40000000 ) {
        if ( editorMouseX >= 28 && editorMouseX < 148 && editorMouseY >= 165
             && editorMouseY < 181 ) {
            editorColour = ( editorMouseX - 28 ) / 8;
            editorMixing = 0;
        }
        if ( editorMouseX >= 128 && editorMouseX < 152 && editorMouseY >= 184
             && editorMouseY < 208 ) {
            Snd_Play( 1 );
            editorBackdrop = ( editorBackdrop + 1 ) & 7;
        }
        if ( editorMixing == 0 ) {
            for ( i = 0; i < 8; i++ ) {
                if ( editorToolHover[i] == 1 ) {
                    Snd_Play( 1 );
                    editorToolTime = 0;
                    editorTool = i + 1;
                    break;
                }
            }
        }
    }
    if ( padPressed & 0x80000000 ) {
        if ( editorMouseX >= 24 && editorMouseX < 152 && editorMouseY >= 32
             && editorMouseY < 160 ) {
            x = ( editorMouseX - 24 ) / 8;
            y = ( editorMouseY - 32 ) / 8;
            if ( !( x & 1 ) ) {
                editorColour = ( editorPrims->icon.px[y * 8 + x / 2] & 0xF ) - 1;
            } else {
                editorColour = ( editorPrims->icon.px[y * 8 + x / 2] >> 4 ) - 1;
            }
            editorMixing = 0;
        }
        if ( editorMouseX >= 28 && editorMouseX < 148 && editorMouseY >= 165
             && editorMouseY < 181 ) {
            editorColour = ( editorMouseX - 28 ) / 8;
            editorMixing = 1;
        }
    }
}

/* ===== The icon editor each frame ===== */

/*
================
Menu_IconEditorFrame

The icon editor's frame: the mouse and buttons (Menu_EditorInput), then on a click the icon
under the mouse is picked, and the buttons act: 0 takes the picked icon to edit, 1 puts the
edited one in its place, 2 fetches the picked icon's ready-made image, 3 keeps all icons and leaves
(Menu_LeaveScreen)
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
        if ( editorMouseX >= i % 4 * 28 + 0xBE && editorMouseX < i % 4 * 28 + 0xCE
          && editorMouseY >= i / 4 * 28 + 0x20 && editorMouseY < i / 4 * 28 + 0x30 ) {
            Snd_Play( 1 );
            scriptBlock.vars[0].str = iconEditorTexts[20];
            editorPick = i;
            Menu_DrawText( (u8 *)iconEditorTexts[editorPick], 0x100, 500, 14, 0,
                           textColour | 0x300 );
            break;
        }
    }
    for ( i = 0; i < 2; i++ ) {
        if ( editorButtonHover[i] == 1 ) {
            Snd_Play( 1 );
            switch ( i ) {
            case 0:
                // RULE-EXCEPTION: R25, no prototype in scope (game_save.h): retail passes the
                // computed x and y unextended into the s16 parameters
                Gfx_StoreImage( editorPrims->icon.w, 0x180 + editorPick % 4 * 4,
                               0x128 + editorPick / 4 * 16, 4, 16 );
                Gfx_StoreImage( editorPrims->clut, 0x180, 0x1E6 + editorPick, 16, 1 );
                Gfx_LoadImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
                Gfx_LoadImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 1:
                Gfx_LoadImage( editorPrims->icon.w, 0x180 + editorPick % 4 * 4,
                               0x128 + editorPick / 4 * 16, 4, 16 );
                Gfx_LoadImage( editorPrims->clut, 0x180, 0x1E6 + editorPick, 16, 1 );
                break;
            }
        }
    }
    for ( i = 2; i < 4; i++ ) {
        if ( editorButtonHover[i + 2] == 1 ) {
            Snd_Play( 1 );
            switch ( i ) {
            case 2:
                Gfx_StoreImage( editorPrims->work.w, 0x190 + editorPick % 4 * 4,
                               0x128 + editorPick / 4 * 16, 4, 16 );
                Gfx_StoreImage( editorPrims->workClut, 0x190, 0x1E6 + editorPick, 16, 1 );
                Gfx_LoadImage( editorPrims->work.w, 0x180 + editorPick % 4 * 4,
                               0x128 + editorPick / 4 * 16, 4, 16 );
                Gfx_LoadImage( editorPrims->workClut, 0x180, 0x1E6 + editorPick, 16, 1 );
                break;
            case 3:
                for ( j = 0; j < 6; j++ ) {
                    Gfx_StoreImage( editorPrims->work.w, 0x180 + j % 4 * 4, 0x128 + j / 4 * 16, 4,
                                   16 );
                    Gfx_StoreImage( editorPrims->workClut, 0x180, 0x1E6 + j, 16, 1 );
                    Gfx_LoadImage( editorPrims->work.w, 0x380 + j * 4, 0x128, 4, 16 );
                    Gfx_LoadImage( editorPrims->workClut, 0x3D0, 0x102 + j, 16, 1 );
                }
                for ( j = 6; j < 20; j++ ) {
                    Gfx_StoreImage( editorPrims->work.w, 0x180 + j % 4 * 4, 0x128 + j / 4 * 16, 4,
                                   16 );
                    Gfx_StoreImage( editorPrims->workClut, 0x180, 0x1E6 + j, 16, 1 );
                    Gfx_LoadImage( editorPrims->work.w, 0x380 + ( j - 6 ) * 4, 0x140, 4, 16 );
                    Gfx_LoadImage( editorPrims->workClut, 0x3E0, 0x100 + ( j - 6 ), 16, 1 );
                }
                Menu_LeaveScreen();
                return;
            }
        }
    }
}

/* ===== The window editor ===== */

/*
================
Menu_DrawWindowEditor

Draws the window editor into ot, buffer buf: a window in the edited style, the pulsing frames
around the picked swatch, the picked part editorPick and its enlarged image, the nine parts, the
button of windowPreset and the colour behind the parts, then the rest of the screen
(Menu_DrawEditor)
================
*/
void Menu_DrawWindowEditor( u_long *ot, s32 buf )
{
    s32 i;
    s16 r;
    s16 g;
    s16 b;

    Menu_DrawPanel( &editorFramePanel, ot, buf, 0 );
    r = rsin( editorPulseR ) * 79 / ONE + 0xB0;
    g = rsin( editorPulseG ) * 79 / ONE + 0xB0;
    b = rsin( editorPulseB ) * 79 / ONE + 0xB0;
    Card_DrawFrame( &editorPrims->frames[buf][0], ot, &editorTilePanel, editorColour * 8 + 20, 0x95,
                    8, 16, r, g, b );
    // RULE-EXCEPTION: R30, i is the button first and the loop's count after: retail keeps both
    // in one register ($fp), and a local of its own for the button moves the loop's start ahead
    // of the frames (229 words differ)
    i = editorPick;
    Card_DrawFrame( &editorPrims->frames[buf][2], ot, &editorPickPanel, windowParts[i].x,
                   windowParts[i].y, windowParts[i].w, windowParts[i].h,
                   r, g, b );
    Card_DrawFrame( &editorPrims->frames[buf][4], ot, &editorTilePanel,
                   80 - windowParts[i].w * 4, 80 - windowParts[i].h * 4,
                   windowParts[i].w * 8, windowParts[i].h * 8, r, g, b );
    editorPulseR = ( editorPulseR + 0x30 ) & 0xFFF;
    editorPulseG = ( editorPulseG + 0x30 ) & 0xFFF;
    editorPulseB = ( editorPulseB + 0x30 ) & 0xFFF;
    Menu_SetDrawTarget( ot, &editorPickPanel );
    for ( i = 0; i < 9; i++ ) {
        Menu_DrawSprt( windowParts[i].x, windowParts[i].y, windowParts[i].w, windowParts[i].h,
                       windowParts[i].u, windowParts[i].v, 0x1A0, 0x1E6 );
    }
    editorPickPanel.bright = 0x40;
    if ( editorButtonHover[2] ) {
        editorPickPanel.bright = 0x80;
    }
    Menu_DrawSprt( 16, 0xB4, 32, 12, windowPreset * 32, 0xB0, 0x1A0, 0x1E7 );
    editorPickPanel.bright = 0x80;
    setXY0( &editorPrims->partsBackdrop[buf], gameSettings.screenX + 0xCC,
            gameSettings.screenY + 0x5C );
    AddPrim( ot, &editorPrims->partsBackdrop[buf] );
    Menu_DrawEditor( ot, buf );
}

/*
================
Menu_OpenWindowEditor

Opens the window editor: its state, the primitives (Menu_SetupEditorPrims), the panels, one of them
in the edited style, the style's image and CLUT copied to where the editor draws them from, the
picked part's name and the mouse in the middle
================
*/
void Menu_OpenWindowEditor( void )
{
    s32 i;

    editorPulseG = 0x555;
    editorPulseR = 0;
    editorPulseB = 0xAAA;
    editorToolTime = 0;
    editorBackdrop = 0;
    editorColour = 0;
    editorMixing = 0;
    editorPick = 0;
    editorRepeatPhase = 0;
    windowPreset = 0;
    Menu_SetupEditorPrims();
    Menu_OpenPanel( &editorTilePanel, &editorTileRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_OpenPanel( &editorPickPanel, &editorPickRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    panelStyles[1].tpage = 0x36;
    panelStyles[1].clut = getClut( 0x1A0, 0x1E6 );
    panelStyles[1].twX = 8;
    panelStyles[1].twY = 8;
    Menu_OpenPanel( &editorFramePanel, &editorFrameRect,
                    PANELF_NO_SHADOW | PANELF_INSTANT | PANELF_STYLE( 1 ) );
    for ( i = 0; i < 4; i++ ) {
        // RULE-EXCEPTION: R25, no prototype in scope (game_save.h): retail passes the computed
        // x and y unextended into the s16 parameters
        Gfx_StoreImage( editorPrims->icon.w, 0x382 + i % 2 * 4, 0x108 + i / 2 * 16, 4, 16 );
        Gfx_LoadImage( editorPrims->icon.w, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4, 16 );
        Gfx_LoadImage( editorPrims->icon.w, 0x1A0 + i % 2 * 4, 0x128 + i / 2 * 16, 4, 16 );
    }
    Gfx_StoreImage( editorPrims->clut, 0x3D0, 0x100, 16, 1 );
    Gfx_LoadImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
    Gfx_LoadImage( editorPrims->clut, 0x190, 0x1E6, 16, 1 );
    Gfx_StoreImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
    Gfx_StoreImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
    scriptBlock.vars[0].str = windowEditorTexts[9];
    Menu_DrawText( (u8 *)windowEditorTexts[editorPick], 0x100, 500, 14, 0, textColour | 0x300 );
    padBlock.flags = ( padBlock.flags & 0x7F ) | MOUSEF_PLACE;
    padBlock.mouse.x = 0xA0;
    padBlock.mouse.y = 0x78;
}

/*
================
Menu_CloseWindowEditor

Closes the panels and gives the mouse back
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

The window editor's frame: the mouse and buttons (Menu_EditorInput), then on a click the part of
the window under the mouse is picked, and the buttons act: 0 takes the picked part to edit, 1
puts the edited one in its place; of the buttons below, 0 fetches the next ready-made style
(windowPreset), 2 the style the editor opened with, 3 keeps the style and leaves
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
        if ( editorMouseX >= windowParts[i].x + 0xA8
          && editorMouseX < windowParts[i].x + 0xA8 + windowParts[i].w
          && editorMouseY >= windowParts[i].y + 0x10
          && editorMouseY < windowParts[i].y + 0x10 + windowParts[i].h ) {
            Snd_Play( 1 );
            scriptBlock.vars[0].str = windowEditorTexts[9];
            editorPick = i;
            Menu_DrawText( (u8 *)windowEditorTexts[editorPick], 0x100, 500, 14, 0,
                           textColour | 0x300 );
            break;
        }
    }
    for ( i = 0; i < 2; i++ ) {
        if ( editorButtonHover[i] == 1 ) {
            Snd_Play( 1 );
            // RULE-EXCEPTION: R25, no prototype of Gfx_StoreImage/Gfx_LoadImage in scope
            // (game_save.h): here and below retail passes the halfwords and computed ints
            // unextended into their s16 parameters
            switch ( i ) {
            case 0:
                Gfx_StoreImage( editorPrims->work.w, 0x180 + windowParts[editorPick].u / 4,
                               0x100 + windowParts[editorPick].v, windowParts[editorPick].w / 4,
                               windowParts[editorPick].h );
                Gfx_LoadImage( editorPrims->work.w,
                               0x180 + ( 0x34 - windowParts[editorPick].w / 2 ) / 4,
                               0x110 - windowParts[editorPick].h / 2, windowParts[editorPick].w / 4,
                               windowParts[editorPick].h );
                Gfx_StoreImage( editorPrims->icon.w, 0x18B, 0x108, 4, 16 );
                break;
            case 1:
                Gfx_StoreImage( editorPrims->work.w,
                               0x180 + ( 0x34 - windowParts[editorPick].w / 2 ) / 4,
                               0x110 - windowParts[editorPick].h / 2, windowParts[editorPick].w / 4,
                               windowParts[editorPick].h );
                Gfx_LoadImage( editorPrims->work.w, 0x180 + windowParts[editorPick].u / 4,
                               0x100 + windowParts[editorPick].v, windowParts[editorPick].w / 4,
                               windowParts[editorPick].h );
                break;
            }
        }
    }
    // BUG: cases 0 and 2 count the image loop with i, the button loop's own counter: it ends
    // at 4, so the buttons after them are not looked at in this frame
    for ( i = 0; i < 4; i++ ) {
        if ( editorButtonHover[i + 2] == 1 ) {
            Snd_Play( 1 );
            switch ( i ) {
            case 0:
                windowPreset = ( windowPreset + 1 ) % 4;
                for ( ; i < 4; i++ ) {
                    Gfx_StoreImage( editorPrims->work.w, windowPreset * 8 + 0x180 + i % 2 * 4,
                                   0x1C0 + i / 2 * 16, 4, 16 );
                    Gfx_LoadImage( editorPrims->work.w, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                Gfx_StoreImage( editorPrims->clut, 0x1A0, 0x1EA + windowPreset, 16, 1 );
                Gfx_LoadImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 2:
                for ( i = 0; i < 4; i++ ) {
                    Gfx_StoreImage( editorPrims->work.w, 0x1A0 + i % 2 * 4, 0x128 + i / 2 * 16, 4,
                                   16 );
                    Gfx_LoadImage( editorPrims->work.w, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                Gfx_StoreImage( editorPrims->clut, 0x190, 0x1E6, 16, 1 );
                Gfx_LoadImage( editorPrims->clut, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 3:
                for ( i = 0; i < 4; i++ ) {
                    Gfx_StoreImage( editorPrims->icon.w, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                    Gfx_LoadImage( editorPrims->icon.w, 0x382 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                Gfx_LoadImage( editorPrims->clut, 0x3D0, 0x100, 16, 1 );
                Menu_LeaveScreen();
                return;
            }
        }
    }
}
