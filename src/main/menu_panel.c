// menu_panel.c -- the panels: their primitives, states, fading and drawing (invented names, R7)
// Starts at file offset 0x43E7C of WILDARMS.EXE; split from menu_window.c (formerly 41554.c) in
// lane 140; the cut is a group boundary that EU's object layout shows, see reports/units.md,
// section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

s32 panelCount = 0;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s32 panelPrimCount;

/*
================
Menu_ClearPanelPrims

Per frame: Menu_DrawPanel starts again at the first of the frame's primitive records (invented
name, R7)
================
*/
void Menu_ClearPanelPrims( void )
{
    panelPrimCount = 0;
}

/*
================
Menu_InitPanelPrims

Empties the panel list and sets up the panel primitive records of both frame buffers.
================
*/
void Menu_InitPanelPrims( void )
{
    menuPanelPrims_t *rec;
    SPRT *sprt;
    POLY_G4 *edge;
    // the texture window of the records set up here (Menu_DrawPanel fills it)
    // R36: declared, unused; Menu_DrawPanel uses it at sp+0x18
    RECT tw;
    s32 i;
    s32 j;
    s32 k;

    panelCount = 0;
    panelPrimCount = 0;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 12; j++ ) {
            rec = &panelPrims[i][j];
            sprt = rec->frame;
            for ( k = 0; k < 9; k++, sprt++ ) {
                SetSprt( sprt );
                SetSemiTrans( sprt, 0 );
                SetShadeTex( sprt, 0 );
                setUV0( sprt, 0, 0 );
            }
            SetTile( &rec->bg );
            setSemiTrans( &rec->bg, 1 );
            SetDrawMode( &rec->bgMode, 0, 0, GetTPage( 0, 2, 0, 0 ), NULL );
            edge = rec->edges;
            SetPolyG4( edge );
            SetSemiTrans( edge, 1 );
            edge->r0 = edge->g0 = edge->b0 = edge->r1 = edge->g1 = edge->b1 = edge->r3 = edge->g3 =
                edge->b3 = 0;
            edge++;
            SetPolyG4( edge );
            SetSemiTrans( edge, 1 );
            edge->r1 = edge->g1 = edge->b1 = edge->r3 = edge->g3 = edge->b3 = 0;
            edge++;
            SetPolyG4( edge );
            SetSemiTrans( edge, 1 );
            edge->r0 = edge->g0 = edge->b0 = edge->r2 = edge->g2 = edge->b2 = edge->r3 = edge->g3 =
                edge->b3 = 0;
            edge++;
            SetPolyG4( edge );
            SetSemiTrans( edge, 1 );
            edge->r2 = edge->g2 = edge->b2 = edge->r3 = edge->g3 = edge->b3 = 0;
            SetDrawMode( &rec->edgeMode, 0, 0, GetTPage( 0, 2, 0, 0 ), NULL );
        }
    }
}

/*
================
Menu_PlacePanelPrims

Places the primitives of rec on the panel rect (shifted by the screen offset of gameSettings):
the draw area inside the frame (lower by buf times gameSettings.screenH), the nine frame sprites by
the layout framePlaces (negative offsets and sizes count from the far edge), the background tile
and the four shaded edges.
================
*/
void Menu_PlacePanelPrims( menuPanelPrims_t *rec, RECT *rect, s32 buf )
{
    RECT area;
    SPRT *sprt;
    s32 i;

    area.x = rect->x + 8 + gameSettings.screenX;
    area.y = rect->y + 8 + buf * gameSettings.screenH + gameSettings.screenY;
    area.w = rect->w - 16;
    area.h = rect->h;
    Gfx_ClipToScreen( &area );
    SetDrawArea( &rec->area, &area );
    sprt = rec->frame;
    for ( i = 0; i < 9; i++, sprt++ ) {
        sprt->x0 = ( ( framePlaces[i].x >= 0 ) ? rect->x + framePlaces[i].x
                                              : rect->x + rect->w + framePlaces[i].x )
                   + gameSettings.screenX;
        sprt->y0 = ( ( framePlaces[i].y >= 0 ) ? rect->y + framePlaces[i].y
                                              : rect->y + rect->h + framePlaces[i].y )
                   + gameSettings.screenY;
        sprt->w = ( framePlaces[i].w < 0 ) ? rect->w + framePlaces[i].w : framePlaces[i].w;
        sprt->h = ( framePlaces[i].h < 0 ) ? rect->h + framePlaces[i].h : framePlaces[i].h;
    }
    rec->bg.x0 = rect->x + gameSettings.screenX;
    rec->bg.y0 = rect->y + gameSettings.screenY;
    rec->bg.w = rect->w;
    rec->bg.h = rect->h;
    setXY4( &rec->edges[0],
            rect->x + rect->w + gameSettings.screenX, rect->y + 8 + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX, rect->y + 8 + gameSettings.screenY,
            rect->x + rect->w + gameSettings.screenX, rect->y + 16 + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX, rect->y + 16 + gameSettings.screenY );
    setXY4( &rec->edges[1],
            rect->x + rect->w + gameSettings.screenX, rect->y + 16 + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX, rect->y + 16 + gameSettings.screenY,
            rect->x + rect->w + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX,
            rect->y + rect->h + 8 + gameSettings.screenY );
    setXY4( &rec->edges[2],
            rect->x + 8 + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + 16 + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + 8 + gameSettings.screenX, rect->y + rect->h + 8 + gameSettings.screenY,
            rect->x + 16 + gameSettings.screenX, rect->y + rect->h + 8 + gameSettings.screenY );
    setXY4( &rec->edges[3],
            rect->x + 16 + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + rect->w + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + 16 + gameSettings.screenX, rect->y + rect->h + 8 + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX,
            rect->y + rect->h + 8 + gameSettings.screenY );
}

/*
================
Menu_SetPanelRect

Places the panel at rect.
================
*/
void Menu_SetPanelRect( menuPanel_t *panel, RECT *rect )
{
    panel->rect.x = rect->x;
    panel->rect.y = rect->y;
    panel->rect.w = rect->w;
    panel->rect.h = rect->h;
}

/*
================
Menu_SetPanelBright
================
*/
void Menu_SetPanelBright( menuPanel_t *panel, s16 bright )
{
    panel->bright = bright;
}

/*
================
func_8005523C

Empty in retail.
================
*/
void func_8005523C( void )
{
}

/*
================
Menu_SetupPanel

Places the panel at rect with the given flags; without PANELF_START_OPEN it starts closed.
================
*/
void Menu_SetupPanel( menuPanel_t *panel, RECT *rect, s32 flags )
{
    if ( !( flags & PANELF_START_OPEN ) ) {
        panel->state = PANEL_CLOSED;
    } else {
        flags &= ~PANELF_START_OPEN;
    }
    panel->flags = flags;
    Menu_SetPanelRect( panel, rect );
    Menu_SetPanelBright( panel, 0x80 );
}

/*
================
Menu_AddPanel

Adds the panel to the panel list panelList and places it.
================
*/
void Menu_AddPanel( menuPanel_t *panel, s32 arg1, RECT *rect, s32 flags )
{
    // Decision Q: two RECTs, the 0x10 bytes of retail's 0x28 frame that nothing reads; EU (cdk)
    // keeps the same 0x10 (make eucheck: source), and US and EU are exact with it.
    // R36: declared, unused (RECT x 2, EU-confirmed)
    RECT rects[2];

    panelList[panelCount++] = panel;
    Menu_SetupPanel( panel, rect, flags );
}

/*
================
Menu_ConfigPanel

Places the panel when rect is given; otherwise only sets its flags.
================
*/
void Menu_ConfigPanel( menuPanel_t *panel, RECT *rect, s32 flags )
{
    if ( rect ) {
        Menu_SetupPanel( panel, rect, flags );
    } else {
        panel->flags = flags;
    }
}

/*
================
Menu_OpenPanel
================
*/
void Menu_OpenPanel( menuPanel_t *panel, RECT *rect, s32 flags )
{
    Menu_ConfigPanel( panel, rect, flags );
    if ( panel->state != PANEL_OPEN ) {
        panel->state = ( ( panel->flags & PANELF_HIDDEN ) == PANELF_HIDDEN ) ? PANEL_OPEN
                                                                             : PANEL_OPENING;
    }
    if ( runFlags & RUNF_MENU ) {
        panel->state = PANEL_OPEN;
    }
}

/*
================
Menu_ClosePanel

Starts closing the panel (PANEL_CLOSING), unless it is closed already.
================
*/
void Menu_ClosePanel( menuPanel_t *panel )
{
    if ( panel->state != PANEL_CLOSED ) {
        panel->state = PANEL_CLOSING;
    }
}

/*
================
Menu_IsPanelClosed
================
*/
s32 Menu_IsPanelClosed( menuPanel_t *panel )
{
    return panel->state == PANEL_CLOSED;
}

/*
================
Menu_PanelOpening

PANEL_OPENING: opens the panel, at once with PANELF_INSTANT.
================
*/
void Menu_PanelOpening( menuPanel_t *panel )
{
    if ( panel->flags & PANELF_INSTANT ) {
        panel->bright = 0x80;
        Menu_PanelOpen( panel );
    } else {
        panel->bright = 0;
        panel->state++;
    }
}

/*
================
Menu_PanelFadeIn

PANEL_FADE_IN: fades the panel in.
================
*/
void Menu_PanelFadeIn( menuPanel_t *panel )
{
    panel->bright = ( panel->bright + frameStep * 16 <= 0x80 ) ? panel->bright + frameStep * 16
                                                              : 0x80;
    if ( panel->bright >= 0x80 ) {
        panel->bright = 0x80;
        panel->state++;
    }
}

/*
================
Menu_PanelOpen

PANEL_OPEN.
================
*/
void Menu_PanelOpen( menuPanel_t *panel )
{
    panel->state = PANEL_OPEN;
}

/*
================
Menu_PanelClosing

PANEL_CLOSING: closes the panel, at once with PANELF_INSTANT.
================
*/
void Menu_PanelClosing( menuPanel_t *panel )
{
    if ( panel->flags & PANELF_INSTANT ) {
        panel->bright = 0;
        Menu_PanelClosed( panel );
    } else {
        panel->bright = 0x80;
        panel->state++;
    }
}

/*
================
Menu_PanelFadeOut

PANEL_FADE_OUT: fades the panel out.
================
*/
void Menu_PanelFadeOut( menuPanel_t *panel )
{
    // R36: frameStep is unsigned, so the clamp at 0 compares unsigned and is always true (> 0
    // does not match); retail keeps only the test's volatile load. The test below clamps
    panel->bright = ( panel->bright - frameStep * 16 >= 0 ) ? panel->bright - frameStep * 16 : 0;
    if ( panel->bright <= 0 ) {
        panel->bright = 0;
        panel->state++;
    }
}

/*
================
Menu_PanelClosed

PANEL_CLOSED.
================
*/
void Menu_PanelClosed( menuPanel_t *panel )
{
    panel->bright = 0;
    panel->state = PANEL_CLOSED;
}

/*
================
Menu_StepPanels

Steps every panel of the panel list through its state handler (states 1..5; a closed panel,
state 6, rests).
================
*/
void Menu_StepPanels( void )
{
    s32 i;

    for ( i = 0; i < panelCount; i++ ) {
        if ( panelList[i]->state < PANEL_CLOSED ) {
            panelStateHandlers[panelList[i]->state]( panelList[i] );
        }
    }
}

/*
================
Menu_DrawPanel

Draws the panel into ot from its next primitive record of frame buffer buf: the nine frame
sprites in its style (flags bits 14-15) unless flag 1 or 0x44, the background (dimmed by flag
0x40 or 0x04), and unless flag 2 the gradient edges at ot[depth]. An open plain panel is
opaque; every other one semi-transparent.
================
*/
void Menu_DrawPanel( menuPanel_t *panel, u_long *ot, s32 buf, s32 depth )
{
    menuPanelPrims_t *rec;
    SPRT *sprt;
    DR_MODE *win;
    POLY_G4 *edge;
    TILE *tile;
    RECT tw;
    s32 semi;
    u_long *edgeOt;
    s32 style;
    s32 i;

    edgeOt = &ot[depth];
    semi = !( panel->state == PANEL_OPEN && !( panel->flags & PANELF_BG_DIM ) );
    rec = &panelPrims[buf][panelPrimCount++];
    Menu_PlacePanelPrims( rec, &panel->rect, buf );
    if ( panel->state < PANEL_CLOSED && ( panel->flags & PANELF_CLIP ) ) {
        AddPrim( ot, &rec->area );
    }
    if ( !( panel->flags & PANELF_NO_BODY ) ) {
        style = panel->flags >> PANELF_STYLE_SHIFT & 3;
        if ( !( panel->flags & PANELF_BG_DIM ) ) {
            sprt = rec->frame;
            win = rec->frameTw;
            for ( i = 0; i < 9; i++, sprt++, win++ ) {
                sprt->r0 = sprt->g0 = sprt->b0 = panel->bright;
                SetSemiTrans( sprt, semi );
                sprt->clut = panelStyles[style].clut;
                AddPrim( ot, sprt );
                tw.x = frameTwRects[i].x + panelStyles[style].twX;
                tw.y = frameTwRects[i].y + panelStyles[style].twY;
                tw.w = frameTwRects[i].w;
                tw.h = frameTwRects[i].h;
                SetTexWindow( win, &tw );
                AddPrim( ot, win );
            }
            SetDrawMode( &rec->styleMode, 0, 0, panelStyles[style].tpage, NULL );
            AddPrim( ot, &rec->styleMode );
        }
        if ( semi ) {
            tile = &rec->bg;
            if ( panel->flags & PANELF_BG_HALF ) {
                tile->r0 = tile->g0 = tile->b0 = panel->bright / 2;
            } else if ( panel->flags & PANELF_BG_THIRD ) {
                tile->r0 = tile->g0 = tile->b0 = panel->bright / 3;
            } else {
                tile->r0 = tile->g0 = tile->b0 = panel->bright;
            }
            AddPrim( ot, tile );
            AddPrim( ot, &rec->bgMode );
        }
    }
    if ( !( panel->flags & PANELF_NO_SHADOW ) ) {
        edge = rec->edges;
        edge->r2 = edge->g2 = edge->b2 = panel->bright;
        AddPrim( edgeOt, edge++ );
        edge->r0 = edge->g0 = edge->b0 = panel->bright;
        edge->r2 = edge->g2 = edge->b2 = panel->bright;
        AddPrim( edgeOt, edge++ );
        edge->r1 = edge->g1 = edge->b1 = panel->bright;
        AddPrim( edgeOt, edge++ );
        edge->r0 = edge->g0 = edge->b0 = panel->bright;
        edge->r1 = edge->g1 = edge->b1 = panel->bright;
        AddPrim( edgeOt, edge );
        AddPrim( edgeOt, &rec->edgeMode );
    }
}
