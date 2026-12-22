// menu_prim.c -- the primitive pools and the draw helpers that take from them: sprites, draw modes,
// the cursor bar, printed text; the help line, and the opening and closing of a window with its
// panels (invented names, R7)
// Starts at file offset 0x46018 of WILDARMS.EXE; split from menu_window.c (formerly 41554.c) in lane
// 140; the cut is shown by EU's object layout (the statics drawOt and textSprtPool follow
// menu_window's commons), see reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

s32 textSprtCount = 0;
s32 sprtCount = 0;
s32 tpageCount = 0;
s32 cursorCount = 0;
s32 semiSprtCount = 0;
s32 semiTPageCount = 0;

u_long *drawOt;
menuPanel_t *drawPanel;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
SPRT *nextTextSprt;
SPRT *nextSprt;
DR_MODE *nextTPage;
menuCursorPrims_t *nextCursor;
SPRT *nextSemiSprt;
DR_MODE *nextSemiTPage;

/*
================
Menu_InitPrimPools

Sets up the primitive pools of both frame buffers: the sprites, the draw modes and the window
frames (white and dark border lines, the frame sprite, a grey semi-transparent background).
================
*/
void Menu_InitPrimPools( void )
{
    menuCursorPrims_t *frame;
    SPRT *sprt;
    DR_MODE *mode;
    RECT tw;
    s32 i;
    s32 j;

    cursorSounds = CURSND_MOVE | CURSND_PICK | CURSND_CANCEL;
    for ( i = 0; i < 2; i++ ) {
        sprt = textSprtPool[i];
        for ( j = 0; j < 500; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 0 );
            sprt++;
        }
        sprt = sprtPool[i];
        for ( j = 0; j < 100; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 0 );
            sprt++;
        }
        sprt = fadeSprts[i];
        for ( j = 0; j < 1; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 1 );
            sprt++;
        }
        mode = tpagePool[i];
        for ( j = 0; j < 30; j++ ) {
            SetDrawMode( mode, 0, 0, 0, &noTexWindow );
            mode++;
        }
        frame = cursorPool[i];
        for ( j = 0; j < 4; j++, frame++ ) {
            SetLineF3( &frame->lines[0] );
            SetShadeTex( &frame->lines[0], 0 );
            SetSemiTrans( &frame->lines[0], 1 );
            frame->lines[0].r0 = frame->lines[0].g0 = frame->lines[0].b0 = 0x80;
            SetLineF3( &frame->lines[1] );
            SetShadeTex( &frame->lines[1], 0 );
            SetSemiTrans( &frame->lines[1], 1 );
            frame->lines[1].r0 = frame->lines[1].g0 = frame->lines[1].b0 = 0x10;
            SetLineF3( &frame->lines[2] );
            SetShadeTex( &frame->lines[2], 0 );
            SetSemiTrans( &frame->lines[2], 1 );
            frame->lines[2].r0 = frame->lines[2].g0 = frame->lines[2].b0 = 0x80;
            SetLineF3( &frame->lines[3] );
            SetShadeTex( &frame->lines[3], 0 );
            SetSemiTrans( &frame->lines[3], 1 );
            frame->lines[3].r0 = frame->lines[3].g0 = frame->lines[3].b0 = 0x10;
            SetSprt( &frame->sprt );
            SetShadeTex( &frame->sprt, 0 );
            SetSemiTrans( &frame->sprt, 0 );
            frame->sprt.r0 = frame->sprt.g0 = frame->sprt.b0 = 0x80;
            frame->sprt.u0 = 0;
            frame->sprt.v0 = 0;
            setRECT( &tw, 0, 208, 32, 16 );
            SetDrawMode( &frame->sprtMode, 0, 0, GetTPage( 0, 0, 832, 496 ), &tw );
            SetTile( &frame->box );
            SetShadeTex( &frame->box, 0 );
            SetSemiTrans( &frame->box, 1 );
            frame->box.r0 = frame->box.g0 = frame->box.b0 = 0x2F;
            SetDrawMode( &frame->boxMode, 0, 0, GetTPage( 0, 1, 832, 496 ), &noTexWindow );
        }
        sprt = semiSprtPool[i];
        for ( j = 0; j < 2; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 1 );
            sprt++;
        }
        mode = semiTPagePool[i];
        for ( j = 0; j < 2; j++ ) {
            SetDrawMode( mode, 0, 0, 0, &noTexWindow );
            mode++;
        }
    }
}

/*
================
Menu_BeginFrame

Starts a frame: rewinds the primitive pools to this frame buffer's half and clears their counts.
================
*/
void Menu_BeginFrame( void )
{
    textSprtCount = 0;
    sprtCount = 0;
    tpageCount = 0;
    cursorCount = 0;
    semiSprtCount = 0;
    semiTPageCount = 0;
    nextTextSprt = textSprtPool[displayState.buffer];
    nextSprt = sprtPool[displayState.buffer];
    nextTPage = tpagePool[displayState.buffer];
    nextCursor = cursorPool[displayState.buffer];
    nextSemiSprt = semiSprtPool[displayState.buffer];
    nextSemiTPage = semiTPagePool[displayState.buffer];
}

/*
================
Menu_OpenHelp

Opens the message panel of menuHelp on text at x, y, w, h; with show set, draws the text
right away.
================
*/
void Menu_OpenHelp( char *text, s32 show, s32 x, s32 y, s32 w, s32 h, s32 flags )
{
    RECT rect;

    menuHelp->shown = 1;
    menuHelp->text = text;
    if ( show ) {
        Menu_DrawText( (u8 *)text, 0, 500, 30, 0, textColour | 0x300 );
    }
    setRECT( &rect, x, y, w, h );
    Menu_OpenPanel( &menuHelp->panel, &rect, flags );
}

/*
================
Menu_CloseHelp
================
*/
void Menu_CloseHelp( void )
{
    menuHelp->shown = -1;
    Menu_ClosePanel( &menuHelp->panel );
}

/*
================
Menu_IsHelpClosed
================
*/
s32 Menu_IsHelpClosed( void )
{
    return Menu_IsPanelClosed( &menuHelp->panel );
}

/*
================
Menu_SetSprt

Sets up sprt as a w x h sprite at x, y in the current panel, in the panel's brightness, and adds
it to the current OT. Returns the next sprite.
================
*/
SPRT *Menu_SetSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY, SPRT *sprt )
{
    sprt->r0 = sprt->g0 = sprt->b0 = drawPanel->bright;
    sprt->x0 = gameSettings.screenX + ( drawPanel->rect.x + x );
    sprt->y0 = gameSettings.screenY + ( drawPanel->rect.y + y );
    sprt->u0 = u;
    sprt->v0 = v;
    sprt->w = w;
    sprt->h = h;
    sprt->clut = GetClut( clutX, clutY );
    AddPrim( drawOt, sprt++ );
    return sprt;
}

/*
================
Menu_DrawSprt

Draws a sprite from the sprite pool nextSprt.
================
*/
void Menu_DrawSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    SPRT *next;

    next = Menu_SetSprt( x, y, w, h, u, v, clutX, clutY, nextSprt );
    sprtCount += next - nextSprt;
    nextSprt = next;
}

/*
================
Menu_DrawSprtFade

Draws a sprite; a panel that is fading uses this frame's single sprite fadeSprts instead of
the pool.
================
*/
void Menu_DrawSprtFade( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    if ( drawPanel->bright == 0x80 ) {
        Menu_DrawSprt( x, y, w, h, u, v, clutX, clutY );
    } else {
        Menu_SetSprt( x, y, w, h, u, v, clutX, clutY, fadeSprts[displayState.buffer] );
    }
}

/*
================
Menu_SetTPage

Adds a draw mode with the texture page at VRAM x, y to the current OT.
================
*/
void Menu_SetTPage( s32 x, s32 y )
{
    DR_MODE *mode;

    mode = nextTPage;
    SetDrawMode( mode, 0, 0, GetTPage( 0, 1, x, y ), &noTexWindow );
    AddPrim( drawOt, mode );
    mode++;
    tpageCount += mode - nextTPage;
    nextTPage = mode;
}

/*
================
Menu_DrawCursor

Draws a w x h window frame at x, y in the current panel from the frame pool nextCursor: flag 1
(or flags of 1000 and up) a shaded box with a raised border one pixel out, else flag 2 an
inset border with the frame sprite.
================
*/
void Menu_DrawCursor( s32 x, s32 y, s32 w, s32 h, s32 flags )
{
    menuPanel_t *panel;
    menuCursorPrims_t *frame;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    panel = drawPanel;
    frame = nextCursor;
    x0 = gameSettings.screenX + ( panel->rect.x + x );
    y0 = gameSettings.screenY + ( panel->rect.y + y );
    x1 = x0 + w;
    y1 = y0 + h;
    right = x1 - 1;
    bottom = y1 - 1;
    if ( flags >= 1000 || ( flags & 1 ) ) {
        left = x0 - 1;
        top = y0 - 1;
        frame->lines[2].x0 = frame->lines[2].x1 = left;
        frame->lines[2].x2 = x1;
        frame->lines[2].y0 = y1;
        frame->lines[2].y1 = frame->lines[2].y2 = top;
        AddPrim( drawOt, &frame->lines[2] );
        frame->lines[3].x0 = frame->lines[3].x1 = x1;
        frame->lines[3].x2 = left;
        frame->lines[3].y0 = top;
        frame->lines[3].y1 = frame->lines[3].y2 = y1;
        AddPrim( drawOt, &frame->lines[3] );
        AddPrim( drawOt, &frame->sprtMode );
        setXY0( &frame->box, left, top );
        setWH( &frame->box, w + 2, h + 2 );
        AddPrim( drawOt, &frame->box );
        AddPrim( drawOt, &frame->boxMode );
        flags = 0;
    }
    if ( flags & 2 ) {
        frame->lines[0].x0 = frame->lines[0].x1 = x0;
        frame->lines[0].x2 = right;
        frame->lines[0].y0 = bottom;
        frame->lines[0].y1 = frame->lines[0].y2 = y0;
        AddPrim( drawOt, &frame->lines[0] );
        frame->lines[1].x0 = frame->lines[1].x1 = right;
        frame->lines[1].x2 = x0;
        frame->lines[1].y0 = y0;
        frame->lines[1].y1 = frame->lines[1].y2 = bottom;
        AddPrim( drawOt, &frame->lines[1] );
        frame->sprt.clut = GetClut( 960, 256 );
        setXY0( &frame->sprt, x0, y0 );
        setWH( &frame->sprt, w, h );
        AddPrim( drawOt, &frame->sprt );
        AddPrim( drawOt, &frame->sprtMode );
    }
    frame++;
    cursorCount += frame - nextCursor;
    nextCursor = frame;
}

INCLUDE_ASM("asm/main/nonmatchings/menu_prim", Menu_Printf);
#ifdef NON_MATCHING
// not exact (draft, 20 words, all from two linked 2.7.2 artefacts): retail's frame is 8 bytes
// larger (unread; make why: artefact, cdk frames agree) and it copies textSpacing.advance into a
// pseudo of its own ($a1, in the bgez delay slot) that both arms take step from. Lane 101: c as
// s32 (retail's signed % 32 and / 32, range tests without masking) and the colour assignment
// first in the body closed the rest (110 -> 20 words). Tried for the copy/slot: step = width
// first, a width local (s16, s32), ( step = ... ) < 0, ?: and abs() before the test,
// while ( ( c = *p++ ) != 0 ), setRGB0. Open.
/*
================
Menu_Printf

Prints fmt at x, y in the current panel from the text sprite pool nextTextSprt, in palette
colour of the font CLUTs, textSpacing pixels per character (negative: double-byte characters
show as '*'). With digits set, the digits and ' ', '/', '%' come from the small digit font.
================
*/
void Menu_Printf( s32 x, s32 y, s32 colour, s32 digits, char *fmt, ... )
{
    va_list args;
    SPRT *sprt;
    u8 *p;
    s32 c;
    s32 step;
    s16 x0;
    s16 y0;
    u16 clut;

    clut = getClut( 960, fontClutRows[colour] + 256 );
    p = (u8 *)printfText;
    va_start( args, fmt );
    Sys_VSprintf( (char *)p, fmt, args );
    sprt = nextTextSprt;
    x0 = gameSettings.screenX + ( drawPanel->rect.x + x );
    y0 = gameSettings.screenY + ( drawPanel->rect.y + y );
    step = textSpacing.advance;
    if ( step < 0 ) {
        step = -step;
        while ( *p ) {
            c = *p++;
            if ( ( c >= 0x81 && c < 0xA0 ) || ( c >= 0xE0 && c < 0xFD ) ) {
                p++;
                c = '*';
            }
            sprt->r0 = sprt->g0 = sprt->b0 = drawPanel->bright;
            sprt->x0 = x0;
            x0 += step;
            sprt->clut = clut;
            sprt->y0 = y0;
            if ( digits && c != ' ' ) {
                if ( c == '/' ) {
                    c = ';';
                }
                if ( c == '%' ) {
                    c = ':';
                }
                sprt->u0 = ( c - '0' ) * 6 - 72;
                sprt->v0 = 144;
                sprt->w = 6;
                sprt->h = 8;
            } else {
                sprt->u0 = c % 32 * 8;
                sprt->v0 = c / 32 * 16;
                sprt->w = 8;
                sprt->h = 12;
            }
            addPrim( drawOt, sprt );
            sprt++;
        }
    } else {
        while ( *p ) {
            c = *p++;
            sprt->r0 = sprt->g0 = sprt->b0 = drawPanel->bright;
            sprt->x0 = x0;
            x0 += step;
            sprt->clut = clut;
            sprt->y0 = y0;
            if ( digits && c != ' ' ) {
                if ( c == '/' ) {
                    c = ';';
                }
                if ( c == '%' ) {
                    c = ':';
                }
                sprt->u0 = ( c - '0' ) * 6 - 72;
                sprt->v0 = 144;
                sprt->w = 6;
                sprt->h = 8;
            } else {
                sprt->u0 = c % 32 * 8;
                sprt->v0 = c / 32 * 16;
                sprt->w = 8;
                sprt->h = 12;
            }
            addPrim( drawOt, sprt );
            sprt++;
        }
    }
    textSprtCount += sprt - nextTextSprt;
    nextTextSprt = sprt;
}
#endif

/*
================
Menu_DrawScrollMark
================
*/
void Menu_DrawScrollMark( s32 y )
{
    Menu_DrawSprt( drawPanel->rect.w - 11, y, 12, 12, 24, 180, 96, 499 );
    Menu_SetTPage( 832, 256 );
}

/*
================
Menu_SetDrawTarget
================
*/
void Menu_SetDrawTarget( u_long *ot, menuPanel_t *panel )
{
    drawOt = ot;
    drawPanel = panel;
}

/*
================
Menu_DrawSemiSprt

Menu_SetSprt on the sprite pool nextSemiSprt.
================
*/
void Menu_DrawSemiSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    menuPanel_t *panel;
    SPRT *sprt;
    u_long *ot;

    panel = drawPanel;
    sprt = nextSemiSprt;
    ot = drawOt;
    sprt->r0 = sprt->g0 = sprt->b0 = panel->bright;
    sprt->x0 = gameSettings.screenX + ( panel->rect.x + x );
    sprt->y0 = gameSettings.screenY + ( panel->rect.y + y );
    sprt->u0 = u;
    sprt->v0 = v;
    sprt->w = w;
    sprt->h = h;
    sprt->clut = GetClut( clutX, clutY );
    AddPrim( ot, sprt );
    sprt++;
    semiSprtCount += sprt - nextSemiSprt;
    nextSemiSprt = sprt;
}

/*
================
Menu_SetSemiTPage

Menu_SetTPage on the draw mode pool nextSemiTPage.
================
*/
void Menu_SetSemiTPage( s32 x, s32 y )
{
    DR_MODE *mode;
    u_long *ot;

    mode = nextSemiTPage;
    ot = drawOt;
    SetDrawMode( mode, 0, 0, GetTPage( 0, 1, x, y ), &noTexWindow );
    AddPrim( ot, mode );
    mode++;
    semiTPageCount += mode - nextSemiTPage;
    nextSemiTPage = mode;
}

/*
================
Menu_DrawHelp
================
*/
void Menu_DrawHelp( u_long *ot, s32 arg1 )
{
    Menu_SetDrawTarget( ot, &menuHelp->panel );
    Menu_DrawSprt( 16, 10, 240, 12, 0, 244, 960, 271 );
    Menu_SetTPage( 0, 500 );
    Menu_DrawPanel( &menuHelp->panel, ot, arg1, 0 );
}

/*
================
Menu_AddPanels

Adds count panels to the panel list, placed at rects relative to base.
================
*/
void Menu_AddPanels( menuPanel_t *base, menuPanel_t *panels, RECT *rects, s32 flags, s32 count )
{
    RECT rect;

    while ( --count >= 0 ) {
        rect.x = rects[count].x + base->rect.x;
        rect.y = rects[count].y + base->rect.y;
        rect.w = rects[count].w;
        rect.h = rects[count].h;
        Menu_AddPanel( &panels[count], 0, &rect, flags );
    }
}

/*
================
Menu_OpenWindow

Opens the window's count panels, then the window itself, each with its own flags.
================
*/
void Menu_OpenWindow( menuWindow_t *win, menuPanel_t *panels, s32 count )
{
    while ( --count >= 0 ) {
        Menu_OpenPanel( &panels[count], NULL, panels[count].flags );
    }
    Menu_OpenPanel( &win->panel, NULL, win->panel.flags );
}

/*
================
Menu_CloseWindow

Closes the window's count panels, then the window itself.
================
*/
void Menu_CloseWindow( menuWindow_t *win, menuPanel_t *panels, s32 count )
{
    while ( --count >= 0 ) {
        Menu_ClosePanel( &panels[count] );
    }
    Menu_ClosePanel( &win->panel );
}
