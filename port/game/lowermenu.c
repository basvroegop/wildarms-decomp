// lowermenu.c -- the menu of a battle under a finger, on the second screen (port/sys/lowertouch.c has the fingers)
//
// The game itself knows nothing of fingers. What one chooses comes in where a button would: the ring gets the direction of an icon and the button that says yes, in the
// game's own bits for them; a window gets its cursor on the line, as the direction buttons would bring it there, and in the next frame the button. So all that
// follows is what the game does, with its sounds, its refusals and its messages, and the controller goes on working beside it.
//
// The game asks anew in every frame which way the cursor is to go (Menu_MoveCursor). That call also tells what there is to choose from. What a window looks like below
// is the port's own (lowerlist.c).
//
// Most of what is chosen in a window is asked about once more, whom it is for or whether that is all. A few things are not, and then the turn has begun before one
// has seen what a stray finger did. For those the first tap only puts the cursor there.
//
// Without a finger both functions only look on.
#include "common.h"
#include "main/main.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "main/btl_menu.h"
#include "main/btl_monsterwin.h"
#include "main/menu_main.h"
#include "main/sys_pad.h"
#include "../include/lower.h"
#include "../include/state.h"

// the game's bits for what the player wants (Sys_ReadPads)
#define WANTS_ICONS         0xF
#define WANTS_HELP          0x10
#define WANTS_MOVES         0x3C000
#define WANTS_BACK          0x80000
#define WANTS_YES           0x200000

#define CHOICES_FIRST       1               // of menuRing->state: the party's ring, a window from it, the ring of one member, a window from that
#define CHOICES_FIRST_WIN   2
#define CHOICES_MEMBER      3
#define CHOICES_MEMBER_WIN  4

#define ICONS               5
#define REACH               15              // of the console's dots, from the middle of an icon
#define PICKS_TARGET        802             // the windows' modes, as in lower.c
#define PICKS_MEMBER        900
#define PICKS_ALLY          902
#define ITEM_IS_CHOSEN      100             // the item that is chosen first could still change places with another one: the button is pressed twice to use it
#define ITEM_IS_HELD        101

// the icons of a ring: in the middle, above, below, left, right
static const struct { s16 bit, col, row; } icons[2][ICONS] = {
    { { 0, 1, 1 }, { 0x1, 1, 0 }, { 0x2, 1, 2 }, { 0x4, 0, 1 }, { 0x8, 2, 1 } },
    { { 0, 1, 1 }, { 0x2, 1, 2 }, { 0x1, 1, 0 }, { 0x4, 0, 1 }, { 0x8, 2, 1 } }     // here the game has the one below before the one above
};

typedef struct {
    menuWindow_t    *win;                   // NULL: no window asks
    s32             count, rows, cols, idx;
} list_t;

static list_t       asking, asked;          // in the frame that runs, and in the last whole one
static s32          isInMenu;               // Btl_RunMenu runs
static struct {
    s32             which, line;            // where a finger has put the cursor, and nothing has come of it yet
} pointed = { -1, -1 };

static struct {
    s32             isThere, deed, number, which;
} wish;

extern void __real_Btl_RunMenu( s32 pad );
extern s32  __real_Menu_MoveCursor( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx );

static s32 IsRing( void )
{
    return battleMenuRing.state == CHOICES_FIRST || battleMenuRing.state == CHOICES_MEMBER;
}

static s32 IsAsking( void )
{
    return ( lowerTakes & TAKES_BATTLE ) && ( runFlags & RUNF_BATTLE ) && btlLoadState == -1 && ( runFlags & RUNF_MENU ) && !( runFlags & RUNF_NO_WINDOWS )
           && battleMenuRing.state >= CHOICES_FIRST && battleMenuRing.state <= CHOICES_MEMBER_WIN;
}

/* ===== What it asks ===== */

static s32 Which( const list_t *of )
{
    s32 which = battleMenuRing.state | battleMenuState.slot << 3 | doubleAttackStep << 6 | windowStackDepth << 8;

    // and by the two flags of the window of the skills that ask for something else: an ARM to load, a second spell
    return IsRing() || of->win == NULL ? which : which | ( of->win - battleMenuWindows ) << 12 | of->win->mode << 16 | ( of->win->flags >> 12 & 9 ) << 27;
}

static lowerAsks_t KindOf( const menuWindow_t *win )
{
    if ( win == &battleMenuWindows[BTLWIN_MONSTERS] && win->mode == PICKS_TARGET ) {
        return ASKS_MONSTER;
    }
    if ( win == &battleMenuWindows[BTLWIN_PARTY] && ( win->mode == PICKS_MEMBER || win->mode == PICKS_ALLY ) ) {
        return ASKS_MEMBER;
    }
    return ASKS_LINE;
}

void LowerMenu_Read( lowerAsked_t *to )
{
    memset( to, 0, sizeof( *to ) );
    if ( !IsAsking() ) {
        return;
    }
    if ( IsRing() ) {
        to->what = ASKS_ICON;
        to->canGoBack = battleMenuRing.state == CHOICES_MEMBER;
    } else if ( asked.win && asked.win->panel.state == PANEL_OPEN ) {
        to->what = KindOf( asked.win );
        to->canGoBack = 1;
        to->isAll = ( asked.win->flags & WINF_SELECT_ALL ) != 0;
    }
    to->which = to->what ? Which( &asked ) : 0;
}

static s32 IconAt( s32 x, s32 y )
{
    s32 first = battleMenuRing.state == CHOICES_FIRST ? 0 : ICONS, best = -1, least = REACH * REACH, i;

    for ( i = 0; i < ICONS; i++ ) {
        s32 dx = x - ( gameSettings.screenX + battleMenuSprites[first + i].x + 8 ), dy = y - ( gameSettings.screenY + battleMenuSprites[first + i].y + 8 );

        if ( dx * dx + dy * dy < least ) {
            least = dx * dx + dy * dy;
            best = i;
        }
    }
    return best;
}

int LowerMenu_At( int x, int y )
{
    return IsAsking() && IsRing() ? IconAt( x, y ) : -1;
}

/* ===== What a finger wants ===== */

void LowerMenu_Do( lowerDeed_t deed, int number, int which )
{
    wish.isThere = 1;
    wish.deed = deed;
    wish.number = number;
    wish.which = which;
}

// The buttons for it. What the player holds on the controller at the same time counts less.
static s32 WithIcon( s32 pad )
{
    s32 ring = battleMenuRing.state == CHOICES_MEMBER;

    if ( wish.deed > DEED_CONFIRM || wish.deed == DEED_CHOOSE || wish.number < 0 || wish.number >= ICONS ) {
        return pad;
    }
    if ( gameSettings.cmdCursorFixed != 0 ) {
        ringCol = icons[ring][wish.number].col;
        ringRow = icons[ring][wish.number].row;
    }
    pad = ( pad & ~( WANTS_ICONS | WANTS_MOVES ) ) | icons[ring][wish.number].bit;
    return wish.deed == DEED_CONFIRM ? pad | WANTS_YES : wish.deed == DEED_EXPLAIN ? pad | WANTS_HELP : pad;
}

static s32 WithWish( s32 pad )
{
    if ( wish.deed == DEED_BACK ) {
        return battleMenuRing.state == CHOICES_FIRST ? pad : pad | WANTS_BACK;
    }
    if ( IsRing() ) {
        return WithIcon( pad );
    }
    return wish.deed == DEED_CONFIRM ? pad | WANTS_YES : wish.deed == DEED_EXPLAIN ? pad | WANTS_HELP : pad;
}

void __wrap_Btl_RunMenu( s32 pad )
{
    s32 before = padActions, isItem = 0, which = 0;

    if ( wish.isThere && ( !IsAsking() || wish.which != Which( &asked ) ) ) {
        wish.isThere = 0;                   // the game has gone on
    }
    if ( IsRing() ) {
        pointed.which = -1;
    } else if ( wish.isThere && asked.win && KindOf( asked.win ) == ASKS_LINE && wish.deed <= DEED_TAKE ) {
        s32 isThere = pointed.which == wish.which && pointed.line == wish.number && asked.win->cursor[asked.idx] == wish.number;

        if ( wish.deed == DEED_TAKE && LowerList_IsLast( wish.number ) && !isThere ) {
            wish.deed = DEED_CHOOSE;
        }
        pointed.which = wish.deed == DEED_CHOOSE ? wish.which : -1;
        pointed.line = wish.number;
    }
    if ( wish.isThere ) {
        pad = WithWish( pad );
        padActions = WithWish( padActions );
        isItem = wish.deed == DEED_CONFIRM && !IsRing() && asked.win == &battleMenuWindows[MENU_ITEM] && asked.win->mode == ITEM_IS_CHOSEN;
        which = wish.deed == DEED_TAKE ? wish.which : 0;
        if ( wish.deed != DEED_CHOOSE && wish.deed != DEED_TAKE ) {
            wish.isThere = 0;               // the others are for Menu_MoveCursor
        }
    }
    asking.win = NULL;
    isInMenu = 1;
    __real_Btl_RunMenu( pad );
    isInMenu = 0;
    padActions = before;
    asked = asking;
    wish.isThere = 0;
    if ( isItem && asked.win && asked.win->mode == ITEM_IS_HELD ) {
        LowerMenu_Do( DEED_CONFIRM, 0, Which( &asked ) );
    } else if ( which && asked.win && which == Which( &asked ) ) {
        LowerMenu_Do( DEED_CONFIRM, 0, which );
    }
}

// The part that the game's window shows goes along, as with the buttons: it is above again when the second screen goes.
static void Show( const list_t *of, s32 line )
{
    menuWindow_t    *win = of->win;
    s32             row = line / of->cols, first = win->top / of->cols;

    if ( of->rows > 0 && row < first ) {
        win->top = row * of->cols;
    } else if ( of->rows > 0 && row >= first + of->rows ) {
        win->top = ( row - of->rows + 1 ) * of->cols;
    }
}

static s32 Choose( const list_t *of, s32 number )
{
    s16 *cursor = &of->win->cursor[of->idx];
    s32 isUp = number < *cursor;

    if ( number < 0 || number >= of->count || number == *cursor || ( of->win->flags & WINF_SELECT_ALL ) ) {
        return CURSOR_NONE;
    }
    *cursor = number;
    Show( of, number );
    Snd_Play( 0 );
    return isUp ? CURSOR_UP : CURSOR_DOWN;
}

s32 __wrap_Menu_MoveCursor( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx )
{
    list_t  of = { win, count, rows, cols, idx };
    s32     result = CURSOR_NONE;

    if ( !isInMenu ) {
        return __real_Menu_MoveCursor( win, count, rows, cols, idx );
    }
    asking = of;
    if ( wish.isThere ) {
        wish.isThere = 0;
        result = Choose( &of, wish.number );
    }
    return result != CURSOR_NONE ? result : __real_Menu_MoveCursor( win, count, rows, cols, idx );
}

STATE_OUT( "seen again in the next frame of the menu", asking, asked, isInMenu, pointed, wish );
