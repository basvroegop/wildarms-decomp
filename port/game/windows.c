// windows.c -- the game's windows in a wider picture: as far from its edge as they are from the edge of the original one
//
// The game keeps its places, and all that goes by them: only on the stage (port/psyq/wide.c) is what a window consists of drawn
// some columns to the left or to the right. So this has to know, of a primitive in the list, to which window it belongs.
//
// All windows are drawn into one entry of the ordering table, one after the other, and each puts what it draws in front of what was
// there. port/sys/before.S writes down what was in front whenever the game goes on to another window (windowMarks). In the list, everything
// from the entry to the last of these notes is of the last window, then up to the one before it of the window before it, and so on.
// The frames go by the number of their record instead, because a part of them lies in other entries.
//
// Which windows: SideOf. Those stay in the middle that take almost all of the width or stand in the middle, and with them the text box, the
// messages and the ring of a battle, and the screens that are made as a whole, such as the shops. The marks over the figures in a
// battle belong to the figures.
#include "common.h"
#include "main/main.h"
#include "option.h"
#include "sides.h"
#include "../psyq/wide.h"

enum { MIDDLE, LEFT, RIGHT };

#define LOW_BITS        0xFFFFFF        // the part of an address that a tag has

extern windowMark_t windowMarks[];      // port/sys/before.S
extern int          windowMarkCount;
extern menuPanel_t  figureMark;         // stands for the marks over the figures (Btl_DrawTargetCursor),
extern menuPanel_t  helpMark;           // and for the line of help (Menu_DrawHelp)
extern int          windowsInMiddle;    // port/sys/stage.c
s32 *const      windowFrames = &panelPrimCount;     // for port/sys/before.S, which knows no names of the console's memory
static int      current = -1;           // the mark the packets that come now belong to; -1: none

static s32 IsIn( const void *p, const void *from, u32 size )
{
    return (u32)p - (u32)from < size;
}

/* ===== To which side ===== */

static s32 SideOf( const menuPanel_t *panel )
{
    s32 i;

    if ( IsIn( panel, battleMenuWindows, 11 * sizeof( menuWindow_t ) ) ) {
        switch ( (const menuWindow_t *)panel - battleMenuWindows ) {
        case BTLWIN_PARTY:
            return RIGHT;
        case BTLWIN_MONSTERS:
        case MENU_STATUS:
        case MENU_EQUIP:
            return LEFT;
        }
    } else if ( IsIn( panel, mainMenuWindows, 13 * sizeof( menuWindow_t ) ) ) {
        switch ( (const menuWindow_t *)panel - mainMenuWindows ) {
        case MAINWIN_PARTY:
        case MENU_EQUIP:                // these two open against the party's right side
        case MENU_AUTO_BATTLE:
            return LEFT;
        }
    } else if ( panel == &helpMark ) {      // where it stands at the foot of a window
        const RECT *help = &menuHelp->panel.rect;

        for ( i = 0; i < windowCount; i++ ) {
            const menuWindow_t *win = windowList[i];

            if ( ( win->flags & WINF_SHOWN ) && win->panel.rect.x == help->x && win->panel.rect.w == help->w ) {
                return SideOf( &win->panel );
            }
        }
    }
    return MIDDLE;
}

// How many columns further to the right all of this window is, in a picture from left to right.
s32 Windows_ShiftOf( const menuPanel_t *panel, s32 left, s32 right )
{
    s32 side = windowsInMiddle ? MIDDLE : SideOf( panel );

    return side == MIDDLE ? 0 : side == LEFT ? left : right - 320;
}

/* ===== In the list ===== */

// An entry of the ordering table for the screen: what the last window has drawn into it comes first.
void Windows_Entry( const unsigned long *entry )
{
    for ( current = windowMarkCount - 1; current >= 0 && windowMarks[current].ot != entry; current-- ) {
    }
}

void Windows_Packet( const unsigned long *packet )
{
    while ( current >= 0 && ( ( windowMarks[current].front ^ (u32)packet ) & LOW_BITS ) == 0 ) {
        const u_long *entry = windowMarks[current].ot;

        while ( --current >= 0 && windowMarks[current].ot != entry ) {
        }
    }
}

// The window, or one of the two marks, that a primitive of the list belongs to, while that is gone through; or NULL.
const menuPanel_t *Windows_PanelOf( const unsigned long *word )
{
    s32 buf, number, i;

    for ( buf = 0; buf < 2; buf++ ) {
        if ( IsIn( word, panelPrims[buf], sizeof( panelPrims[buf] ) ) ) {
            number = ( (u32)word - (u32)panelPrims[buf] ) / sizeof( menuPanelPrims_t );
            for ( i = windowMarkCount - 1; i >= 0 && windowMarks[i].frames > number; i-- ) {
            }
            return i >= 0 ? windowMarks[i].panel : NULL;
        }
    }
    return current >= 0 ? windowMarks[current].panel : NULL;
}

s32 Windows_IsHelp( const menuPanel_t *panel )
{
    return panel == &helpMark;
}

// How many columns further to the right this primitive of the screen is drawn, in a picture from left to right. *isFree: it belongs
// to a figure, which may stand beside the original picture.
int Windows_Shift( const unsigned long *word, int left, int right, int *isFree )
{
    const menuPanel_t   *panel;
    s32                 side;

    *isFree = 0;
    if ( IsIn( word, mainMenuSpritePrims, 6 * sizeof( menuSpritePrims_t ) ) || MainMenu_HasDrawn( word ) ) {     // the icons of the main menu
        side = RIGHT;
    } else {
        panel = Windows_PanelOf( word );
        *isFree = panel == &figureMark;
        side = panel == NULL || *isFree ? MIDDLE : SideOf( panel );
    }
    return windowsInMiddle || side == MIDDLE ? 0 : side == LEFT ? left : right - 320;
}

/* ===== The text box over the leader ===== */

// The game puts the box of a talk at the foot of the picture, or at its head when the leader stands low. Seen from farther off (zoom.c) the leader
// can stand lower than in the original's picture, and would be under it. Then the box is drawn at the head, where the
// game has its other place for it. Where it is does not change while it is open.
static s32      isLifted;

// Once for each picture. isLow: the leader stands low in this one, and not in the original's. isFirst: there was none of the field before it.
void Windows_LiftBox( s32 isLow, s32 isFirst )
{
    const menuPanel_t *panel = &textBox.panel;

    if ( isFirst || panel->state < PANEL_OPENING || panel->state >= PANEL_CLOSED || !( runFlags & RUNF_TEXTBOX ) || panel->bright == 0 ) {
        isLifted = isLow;
    }
    isLifted &= panel->rect.y == textPanelRects[0].y;
}

// How many rows further up this primitive of the screen is drawn.
int Windows_Lift( const unsigned long *word )
{
    const menuPanel_t   *panel;
    s32                 buf, number;

    if ( !isLifted || !( runFlags & RUNF_TEXTBOX ) || ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
        return 0;
    }
    for ( buf = 0; buf < 2; buf++ ) {
        if ( IsIn( word, panelPrims[buf], sizeof( panelPrims[buf] ) ) ) {       // no other frame stands so low
            number = ( (u32)word - (u32)panelPrims[buf] ) / sizeof( menuPanelPrims_t );
            return panelPrims[buf][number].bg.y0 == textPanelRects[0].y + gameSettings.screenY ? textPanelRects[0].y - textPanelRects[1].y : 0;
        }
    }
    panel = current >= 0 ? windowMarks[current].panel : NULL;
    return panel == &textBox.panel || IsIn( word, textBoxPrims, sizeof( textBox.lines ) / sizeof( textBox.lines[0] ) * 2 * sizeof( menuGlyphPrim_t ) ) ? textPanelRects[0].y - textPanelRects[1].y : 0;
}

void Windows_EndFrame( void )
{
    windowMarkCount = 0;
    current = -1;
}
