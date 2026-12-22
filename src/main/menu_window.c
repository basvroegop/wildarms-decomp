// menu_window.c -- the window list: adding, moving, sorting, hitting and drawing the windows
// (invented names, R7; boundary evidence in reports/units.md)
// Starts at file offset 0x458E0 of WILDARMS.EXE, formerly 41554.c, which started with menu_text,
// menu_panel and menu_sprite until lane 140; the cut is a group boundary that EU's object layout
// shows, see reports/units.md, section 11; the file name is invented (R7).

// guess: decision T, the definition of Menu_AddWindow did not see menu_window.h's s16 prototype
#define FUNC_80056510_UNPROTOTYPED   // see Menu_AddWindow (BUG, R25)

#include "common.h"
#include <abs.h>
#include <libapi.h>
#include "main/main.h"

s16 windowCount = 0;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s32 windowX;
s32 windowY;
s16 windowStackDepth;

/*
================
Menu_ClearWindows

Empties the window list and the window stack.
================
*/
void Menu_ClearWindows( void )
{
    windowCount = 0;
    windowStackDepth = 0;
}

/*
================
Menu_AddWindow

Adds the window to the window list, places its panel and sends it WINMSG_SETUP. Returns
the window's index in the list.

BUG: the callers' prototype (menu_window.h) has an s16 flags and this definition an int, out of
sight of it: the callers (menu_main Menu_InitMainMenu, btl_menu Btl_InitMenu) sign-extend flags to a
short, and the body passes it on to Menu_AddPanel without extending it again.
guess: decision T. The other source with the same bytes in US and EU is an s32 prototype with
(s16)( unk_8 | 0x8 ) at the four calls; four casts nobody needed read less like the original.
================
*/
// RULE-EXCEPTION: R25, a definition that does not match its callers' prototype (see above)
s32 Menu_AddWindow( menuWindow_t *win, s32 (*fn)(), RECT *rect, s32 flags )
{
    windowList[windowCount] = win;
    windowOrder[windowCount] = windowCount;
    Menu_AddPanel( &win->panel, 0, rect, flags );
    win->flags = 0;
    win->mode = 0;
    win->top = 0;
    win->cursor[1] = 0;
    win->cursor[0] = 0;
    win->dispatch = fn;
    fn( 0, win );
    return windowCount++;
}

/*
================
Menu_UnhoverWindow
================
*/
void Menu_UnhoverWindow( s32 i )
{
    windowList[i]->flags &= ~WINF_HOVER;
}

/*
================
Menu_MoveWindow
================
*/
void Menu_MoveWindow( s32 i, s32 x, s32 y )
{
    menuWindow_t *win;

    win = windowList[i];
    win->panel.rect.x = x - windowX;
    win->panel.rect.y = y - windowY;
}

/*
================
Menu_HitWindow

Finds the first shown, unclosed window whose box holds x, y and marks it hovered
(WINF_HOVER), clearing the mark on all others. Returns minus (that window's index + 1) and keeps
x, y relative to it in windowX, windowY; 0 when none.
================
*/
s32 Menu_HitWindow( s32 x, s32 y )
{
    menuWindow_t *win;
    s32 hit;
    s32 i;
    s32 id;
    s32 dx;
    s32 dy;

    hit = 0;
    for ( i = 0; i < windowCount; i++ ) {
        id = windowOrder[i];
        win = windowList[id];
        dx = ABS( x - ( win->panel.rect.x + win->panel.rect.w / 2 ) );
        dy = ABS( y - ( win->panel.rect.y + win->panel.rect.h / 2 ) );
        if ( win->flags & WINF_SHOWN ) {
            if ( !Menu_IsPanelClosed( &win->panel ) && dx < win->panel.rect.w / 2
                 && dy < win->panel.rect.h / 2 && !hit ) {
                hit = id + 1;
                win->flags |= WINF_HOVER;
            } else {
                win->flags &= ~WINF_HOVER;
            }
        } else {
            win->flags &= ~WINF_HOVER;
        }
    }
    if ( hit ) {
        win = windowList[hit - 1];
        windowX = ABS( x - win->panel.rect.x );
        windowY = ABS( y - win->panel.rect.y );
    }
    return -hit;
}

/*
================
Menu_SortWindows

Reorders the window list windowOrder: windows with WINF_FOCUS move to the front, in their
order, and the first window with WINF_HOVER moves to the very front.
================
*/
void Menu_SortWindows( void )
{
    s32 front;
    s32 i;
    s32 j;
    s32 id;

    if ( runFlags & RUNF_SCREEN ) {
        return;
    }
    if ( runFlags & RUNF_MENU ) {
        front = 0;
        for ( i = 0; i < windowCount; i++ ) {
            if ( windowList[windowOrder[i]]->flags & WINF_FOCUS ) {
                j = i;
                id = windowOrder[i];
                while ( j > front ) {
                    windowOrder[j] = windowOrder[j - 1];
                    j--;
                }
                windowOrder[j] = id;
                front = i + 1;
            }
        }
        for ( i = 0; i < windowCount; i++ ) {
            if ( windowList[windowOrder[i]]->flags & WINF_HOVER ) {
                j = i;
                id = windowOrder[i];
                while ( j > 0 ) {
                    windowOrder[j] = windowOrder[j - 1];
                    j--;
                }
                windowOrder[j] = id;
                break;
            }
        }
    }
}

/*
================
Menu_DrawWindows

Draws the windows in list order, on the scratchpad stack: each shown window (WINF_SHOWN)
gets WINMSG_DRAW and WINMSG_DRAW_PANELS with the OT. An open window without WINF_FOCUS dims to
0x60.
================
*/
void Menu_DrawWindows( u_long *ot, s32 arg1 )
{
    menuWindow_t *win;
    s32 i;

    if ( runFlags & RUNF_NO_WINDOWS ) {
        return;
    }
    if ( runFlags & RUNF_MENU ) {
        if ( menuHelp->shown > 0 ) {
            Menu_DrawHelp( ot, arg1 );
        }
        savedSp = SetSp( 0x1F8003C0 );
        for ( i = 0; i < windowCount; i++ ) {
            win = windowList[windowOrder[i]];
            if ( win->flags & WINF_SHOWN ) {
                if ( win->panel.state == PANEL_OPEN ) {
                    if ( win->flags & WINF_FOCUS ) {
                        win->panel.bright = 0x80;
                    } else {
                        win->panel.bright -= 8;
                        if ( win->panel.bright < 0x60 ) {
                            win->panel.bright = 0x60;
                        }
                    }
                }
                win->dispatch( WINMSG_DRAW, win, ot, arg1 );
                win->dispatch( WINMSG_DRAW_PANELS, win, ot, arg1 );
            }
        }
        SetSp( savedSp );
    }
}

/*
================
Menu_WindowCovers

Returns 1 when an open window (WINF_SHOWN, PANEL_OPEN) holds the box x0, y0 to x1, y1.
================
*/
s32 Menu_WindowCovers( s32 x0, s32 y0, s32 x1, s32 y1 )
{
    menuWindow_t *win;
    s32 i;

    for ( i = 0; i < windowCount; i++ ) {
        win = windowList[i];
        if ( ( win->flags & WINF_SHOWN ) && win->panel.state == PANEL_OPEN
             && win->panel.rect.x <= x0 && x1 <= win->panel.rect.x + win->panel.rect.w
             && win->panel.rect.y <= y0 && y1 <= win->panel.rect.y + win->panel.rect.h ) {
            return 1;
        }
    }
    return 0;
}

/*
================
Menu_FrontWindowX
================
*/
s32 Menu_FrontWindowX( void )
{
    return windowList[windowOrder[0]]->panel.rect.x;
}

/*
================
Menu_FrontWindowY
================
*/
s32 Menu_FrontWindowY( void )
{
    return windowList[windowOrder[0]]->panel.rect.y;
}
