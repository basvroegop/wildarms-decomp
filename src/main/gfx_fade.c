// gfx_fade.c -- the screen fades, the draw areas and the place name
// Starts at file offset 0x1CEA4 of WILDARMS.EXE; split from fld_layer.c (formerly 13CAC.c) in lane
// 135. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

#include <abs.h>

// .sbss commons: defined here, so this unit reaches them through $gp
s16 currentRect;
u8  placeNameRise;

/* ===== The fades ===== */

/*
================
Gfx_InitFade

Sets up the fade's two tiles over the screen rect of the settings
================
*/
void Gfx_InitFade( void )
{
    TILE    *tile;
    s32     i;

    screenFade.mode = 0;
    for ( i = 0; i < 2; i++ ) {
        tile = &screenFade.tiles[i];
        SetTile( tile );
        setSemiTrans( tile, 1 );
        tile->x0 = gameSettings.screenX;
        tile->y0 = gameSettings.screenY;
        tile->w = gameSettings.screenW;
        tile->h = gameSettings.screenH;
    }
}

/*
================
Gfx_StartFade

Starts one of the two preset fades: 0 takes the colour from 0 to 255, 1 from 255 to 0
================
*/
void Gfx_StartFade( s32 mode )
{
    switch ( mode ) {
    case 0:
        screenFade.mode = 1;
        screenFade.abr = 2;
        screenFade.r = screenFade.g = screenFade.b = 0;
        screenFade.rTo = screenFade.gTo = screenFade.bTo = 255;
        break;
    case 1:
        screenFade.mode = 2;
        screenFade.abr = 2;
        screenFade.speed = 4;
        screenFade.r = screenFade.g = screenFade.b = 255;
        screenFade.rTo = screenFade.gTo = screenFade.bTo = 0;
        break;
    }
    screenFade.speed = 4;
}

/*
================
Gfx_SetFade

Starts a fade from the colour (arg0, arg1, arg2) to (arg3, arg4, arg5); the sign of arg7 picks
the kind (see Gfx_StartFade), its size goes to speed
================
*/
void Gfx_SetFade( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                  s32 arg7 )
{
    if ( arg7 != 0 ) {
        screenFade.mode = ( arg7 > 0 ) ? 0x101 : 0x201;
    } else {
        screenFade.mode = 0;
    }
    screenFade.abr = arg6;
    screenFade.speed = abs( arg7 );
    screenFade.r = arg0;
    screenFade.g = arg1;
    screenFade.b = arg2;
    screenFade.rTo = arg3;
    screenFade.gTo = arg4;
    screenFade.bTo = arg5;
}

/*
================
Gfx_IsFading

1 while the screen fade still moves its colour (mode set, below the + 0x80 of a held fade)
================
*/
s32 Gfx_IsFading( void )
{
    s32 ret = 0;

    if ( screenFade.mode != 0 ) {
        ret = ( screenFade.mode & 0xFF ) < 0x80;
    }
    return ret;
}

/*
================
Gfx_RunFades

Steps the fades one frame and draws the screen fade into ot: screenFade moves its colour to its
target (1 up, 2 down, 0x101, 0x201 either way; then 1 and 0x101 hold, the others end), the
colour fade mapTint (holding frames frames, then the colours of the current rectangle) and
viewClip
================
*/
void Gfx_RunFades( u_long *ot, s32 buf )
{
    TILE *tile;

    if ( screenFade.mode != 0 && !( runFlags & RUNF_FIELD_HELD ) ) {
        switch ( screenFade.mode ) {
        case 1:
            STEP_UP( screenFade.r, screenFade.rTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.g, screenFade.gTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.b, screenFade.bTo, screenFade.speed * frameStep );
            if ( screenFade.r == screenFade.rTo && screenFade.g == screenFade.gTo
                 && screenFade.b == screenFade.bTo ) {
                screenFade.mode += 0x80;
            }
            break;
        case 2:
            STEP_DOWN( screenFade.r, screenFade.rTo, screenFade.speed * frameStep );
            STEP_DOWN( screenFade.g, screenFade.gTo, screenFade.speed * frameStep );
            STEP_DOWN( screenFade.b, screenFade.bTo, screenFade.speed * frameStep );
            if ( screenFade.r == screenFade.rTo && screenFade.g == screenFade.gTo
                 && screenFade.b == screenFade.bTo ) {
                screenFade.mode = 0;
            }
            break;
        case 0x101:
        case 0x201:
            STEP_DOWN( screenFade.r, screenFade.rTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.r, screenFade.rTo, screenFade.speed * frameStep );
            STEP_DOWN( screenFade.g, screenFade.gTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.g, screenFade.gTo, screenFade.speed * frameStep );
            STEP_DOWN( screenFade.b, screenFade.bTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.b, screenFade.bTo, screenFade.speed * frameStep );
            if ( screenFade.r == screenFade.rTo && screenFade.g == screenFade.gTo
                 && screenFade.b == screenFade.bTo ) {
                if ( screenFade.mode == 0x201 ) {
                    screenFade.mode = 0;
                } else {
                    screenFade.mode += 0x80;
                }
            }
            break;
        }
        tile = &screenFade.tiles[buf];
        setRGB0( tile, screenFade.r, screenFade.g, screenFade.b );
        AddPrim( ot, tile );
        SetDrawMode( &screenFade.modes[buf], 0, 0, GetTPage( 0, screenFade.abr, 0, 0 ),
                     &noTexWindow );
        AddPrim( ot, &screenFade.modes[buf] );
    }
    if ( runFlags & ( RUNF_BATTLE | RUNF_MENU ) ) {
        return;
    }
    if ( mapTint.on == 1 ) {
        STEP_DOWN( mapTint.r, mapTint.rTo, mapTint.step );
        STEP_UP( mapTint.r, mapTint.rTo, mapTint.step );
        STEP_DOWN( mapTint.g, mapTint.gTo, mapTint.step );
        STEP_UP( mapTint.g, mapTint.gTo, mapTint.step );
        STEP_DOWN( mapTint.b, mapTint.bTo, mapTint.step );
        STEP_UP( mapTint.b, mapTint.bTo, mapTint.step );
        if ( mapTint.frames > 0 ) {
            if ( --mapTint.frames == 0 ) {
                mapTint.rTo = Fld_GetRect( currentRect )->tintR;
                mapTint.gTo = Fld_GetRect( currentRect )->tintG;
                mapTint.bTo = Fld_GetRect( currentRect )->tintB;
            }
        } else if ( mapTint.r == mapTint.rTo && mapTint.g == mapTint.gTo
                    && mapTint.b == mapTint.bTo ) {
            mapTint.on = 0;
        }
        Fld_RedrawLayers( 3 );
    }
    switch ( viewClip.state ) {
    case VIEWCLIP_STEP:
    case VIEWCLIP_STEP_OFF:
        STEP_DOWN( viewClip.w, viewClip.wTo, viewClip.step );
        STEP_UP( viewClip.w, viewClip.wTo, viewClip.step );
        STEP_DOWN( viewClip.h, viewClip.hTo, viewClip.step );
        STEP_UP( viewClip.h, viewClip.hTo, viewClip.step );
        if ( viewClip.w == viewClip.wTo && viewClip.h == viewClip.hTo ) {
            viewClip.state = ( viewClip.state == VIEWCLIP_STEP ) ? VIEWCLIP_HELD : VIEWCLIP_OFF;
        }
        break;
    case VIEWCLIP_HELD:
        break;
    }
}

/* ===== The draw areas ===== */

/*
================
Gfx_ClipToScreen

Clips rect r to the screen drawAreas[0]
================
*/
void Gfx_ClipToScreen( RECT *r )
{
    if ( r->x < drawAreas[0].x ) {
        r->w -= drawAreas[0].x - r->x;
        r->x = drawAreas[0].x;
    }
    if ( r->x + r->w > drawAreas[0].x + drawAreas[0].w ) {
        r->w -= ( r->x + r->w ) - ( drawAreas[0].x + drawAreas[0].w );
    }
    if ( r->y < drawAreas[0].y ) {
        r->h -= drawAreas[0].y - r->y;
        r->y = drawAreas[0].y;
    }
    if ( r->y + r->h > drawAreas[0].y + drawAreas[0].h ) {
        r->h -= ( r->y + r->h ) - ( drawAreas[0].y + drawAreas[0].h );
    }
}

/*
================
Gfx_AddDrawArea

Adds the draw area of frame buffer i to the ordering table entry ot: while viewClip is set
(and RUNF_BATTLE clear), the window drawAreas[1] of its size, centred on the view's
offset in the settings' screen place and clipped to the screen; else the screen
================
*/
void Gfx_AddDrawArea( u_long *ot, s32 i )
{
    RECT    *screen;
    RECT    *win;
    s16     sh;
    s16     sw;
    s16     x;
    s16     w;
    s16     h;
    s16     y;

    screen = drawAreas;
    sh = gameSettings.screenH - 8;
    sw = gameSettings.screenW;
    x = gameSettings.screenX;
    y = gameSettings.screenY + 8 + gameSettings.screenH * i;
    win = &screen[1];
    w = viewClip.w;
    h = viewClip.h;
    if ( viewClip.state != VIEWCLIP_OFF && !( runFlags & RUNF_BATTLE ) ) {
        setRECT( win, x + ( gameState.player->anim.pos.vx + sw / 2 ) - w / 2,
                 y + ( gameState.player->anim.pos.vy - 16 + sh / 2 ) - h / 2, w, h );
        Gfx_ClipToScreen( win );
        SetDrawArea( &drawAreaPrims[i], win );
    } else {
        SetDrawArea( &drawAreaPrims[i], screen );
    }
    addPrim( ot, &drawAreaPrims[i] );
}

/*
================
Gfx_AddScreenArea

Adds draw area i (the screen, drawAreas[0]) to the ordering table entry ot
================
*/
void Gfx_AddScreenArea( u_long *ot, s32 i )
{
    DR_AREA *area;

    area = &screenAreaPrims[i];
    SetDrawArea( area, &drawAreas[0] );
    addPrim( ot, area );
}

/* ===== The place name ===== */

/*
================
Fld_DrawPlaceName

Shows the place name of the actor placeActor - 1 the leader stands in (placeNames by its
definition's altAnim; fld_contact sets placeActor) under the player: drawn once into VRAM by
Menu_DrawText, then a sprite rising with placeNameRise, into ot. Off while flightView[2] is set
or in a battle or on a menu screen
================
*/
void Fld_DrawPlaceName( u_long *ot, s32 buf )
{
    fldPlayer_t *pl;
    SPRT *sprt;
    DR_MODE *mode;

    if ( flightView[2] != 0 || ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) ) {
        placeActor = 0;
        return;
    }
    if ( gameState.player->escape == 0 && placeActor != 0 ) {
        if ( placeActor > 0 ) {
            placeNameW = Menu_DrawText(
                (u8 *)placeNames[Fld_GetActor( placeActor - 1 )->def->altAnim], 320, 500, 15, 0,
                textColour | 0x300 );
            placeActor = -placeActor;
        }
        if ( placeNameRise != 0 && placeNameRise < 56 ) {
            placeNameRise++;
        }
        sprt = &placeNameSprts[buf];
        pl = gameState.player;
        SetSprt( sprt );
        SetShadeTex( sprt, 1 );
        SetSemiTrans( sprt, 0 );
        sprt->u0 = 0;
        sprt->v0 = 0xF4;
        sprt->h = 12;
        sprt->w = placeNameW;
        sprt->x0 = gameSettings.screenX + ( pl->anim.pos.vx + viewW / 2 - placeNameW / 2 );
        sprt->y0 = gameSettings.screenY + ( pl->anim.pos.vy + viewH / 2 + 12 )
                   - placeNameRise / 2;
        sprt->clut = GetClut( 0x3C0, 0x10F );
        addPrim( ot, sprt );
        mode = &placeNameModes[buf];
        SetDrawMode( mode, 0, 0, GetTPage( 0, 1, 0x140, 0x100 ), &noTexWindow );
        addPrim( ot, mode );
    }
}
