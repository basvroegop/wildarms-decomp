// lowermenu.c -- the menu of a battle and the main menu under a finger, on the second screen (port/sys/lowertouch.c has the fingers)
//
// The game itself knows nothing of fingers. What one chooses comes in where a button would: the ring gets the direction of an icon and the button that says yes, in the
// game's own bits for them; a window gets its cursor on the line, as the direction buttons would bring it there, and in the next frame the button. So all that
// follows is what the game does, with its sounds, its refusals and its messages, and the controller goes on working beside it.
//
// There are three that ask, and never two at once: the menu of a battle, the main menu, and the party menu with the tools. Each has its turn in every frame, and before it
// what a finger wants of it is put into that turn (LowerMenu_Begin).
//
// The game asks anew in every frame which way the cursor is to go (Menu_MoveCursor). That call also tells what there is to choose from. What a window looks like below
// is the port's own (lowerlist.c, lowermain.c).
//
// Most of what is chosen in a window is asked about once more, whom it is for or whether that is all. A few things are not, and then it has been done before one
// has seen what a stray finger did. For those the first tap only puts the cursor there.
//
// To change the places of two things the game wants the button on the first and then on another. A finger that only taps would never do so, for a tap is the button twice,
// which uses the thing. So there is "Trade": with it the next two taps are the button once each.
//
// Below, those among whom to choose stand beside each other and not below each other: so in the main menu left and right on the controller are up and down for
// that question. In a battle the game has it so itself.
//
// Without a finger all of it only looks on.
#include "common.h"
#include "main/main.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "main/btl_menu.h"
#include "main/btl_monsterwin.h"
#include "main/menu_main.h"
#include "main/menu_party.h"
#include "main/sys_pad.h"
#include "../include/lower.h"
#include "../include/option.h"
#include "../include/state.h"

// the game's bits for what the player wants (Sys_ReadPads)
#define WANTS_ICONS         0xF
#define WANTS_HELP          0x10
#define WANTS_UP            0x4000
#define WANTS_DOWN          0x8000
#define WANTS_LEFT          0x10000
#define WANTS_RIGHT         0x20000
#define WANTS_MOVES         0x3C000
#define WANTS_MENU          0x40000
#define WANTS_BACK          0x80000
#define WANTS_YES           0x200000
#define WANTS_PREVIOUS      0x400000        // member
#define WANTS_NEXT          0x1000000
#define WANTS_SWITCH        0x3C00000       // those two, and from page to page
#define WANTS_PARTY         0x8000000

#define CHOICES_FIRST       1               // of menuRing->state: the party's ring, a window from it, the ring of one member, a window from that
#define CHOICES_FIRST_WIN   2
#define CHOICES_MEMBER      3
#define CHOICES_MEMBER_WIN  4
#define HAS_ICONS           1               // and of the main menu's: its icons, a window from them. The party menu has only the first
#define HAS_WINDOW          2

#define ICONS               5
#define REACH               15              // of the console's dots, from the middle of an icon
#define PICKS_TARGET        802             // the windows' modes, as in lower.c
#define PICKS_MEMBER        900
#define PICKS_ALLY          902
#define ITEM_IS_CHOSEN      100             // the item that is chosen first could still change places with another one: the button is pressed twice to use it
#define ITEM_IS_HELD        101
#define SKILL_IS_CHOSEN     200             // the same with the spells, outside a battle
#define SKILL_IS_HELD       201
#define FOR_AN_ITEM         0x8000          // a flag of the window of the skills: which ARM a Bullet Clip loads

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
static struct {
    lowerMenu_t     of;                     // whose turn it is; 0: nobody's
    s32             padBefore;
    s32             isFirstOfTwo;           // the button has to come a second time
    s32             which;                  // the button comes in the next frame, when this is still asked
    s32             goesOn, number;         // to another member of the party menu, and then to this tool
    s32             opens;                  // the bit that was to open a menu
    s32             wasHeld;
} turn;
static struct {
    s32             which, line;            // where a finger has put the cursor, and nothing has come of it yet
} pointed = { -1, -1 };
static struct {
    const menuWindow_t  *win;               // NULL: nothing is to change places
    s32                 slot;
} trading;

static struct {
    s32             isThere, deed, number, which;
} wish;

extern void __real_Btl_RunMenu( s32 pad );
extern s32  __real_Menu_RunPartyMenu( s32 pad );
extern s32  __real_Menu_MoveCursor( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx );

lowerMenu_t LowerMenu_Now( void )
{
    if ( !( runFlags & RUNF_MENU ) || ( runFlags & RUNF_NO_WINDOWS ) ) {
        return MENU_OF_NONE;
    }
    if ( runFlags & RUNF_BATTLE ) {
        return ( lowerTakes & TAKES_BATTLE ) && btlLoadState == -1 && battleMenuRing.state >= CHOICES_FIRST && battleMenuRing.state <= CHOICES_MEMBER_WIN ? MENU_OF_BATTLE : MENU_OF_NONE;
    }
    if ( !( lowerTakes & TAKES_MENU ) || ( runFlags & RUNF_SCREEN ) ) {
        return MENU_OF_NONE;
    }
    return mainMenuRing.state != 0 ? MENU_OF_FIELD : partyMenuRing.state != 0 ? MENU_OF_PARTY : MENU_OF_NONE;
}

static s32 IsRing( void )
{
    lowerMenu_t now = LowerMenu_Now();

    return now == MENU_OF_BATTLE ? battleMenuRing.state == CHOICES_FIRST || battleMenuRing.state == CHOICES_MEMBER : now == MENU_OF_FIELD && mainMenuRing.state == HAS_ICONS;
}

/* ===== What it asks ===== */

static s32 IsIn( const menuWindow_t *win, const menuWindow_t *windows, s32 which )
{
    return win == &windows[which];
}

static lowerAsks_t KindOf( const menuWindow_t *win )
{
    if ( IsIn( win, battleMenuWindows, BTLWIN_MONSTERS ) && win->mode == PICKS_TARGET ) {
        return ASKS_MONSTER;
    }
    if ( ( IsIn( win, battleMenuWindows, BTLWIN_PARTY ) || IsIn( win, mainMenuWindows, MAINWIN_PARTY ) ) && ( win->mode == PICKS_MEMBER || win->mode == PICKS_ALLY ) ) {
        return ASKS_MEMBER;
    }
    return LowerMain_IsAbove( win - mainMenuWindows ) ? ASKS_NOTHING : ASKS_LINE;
}

static s32 IsSpells( const menuWindow_t *win )
{
    return IsIn( win, mainMenuWindows, MENU_SKILL ) && !( win->flags & FOR_AN_ITEM );
}

static s32 IsItems( const menuWindow_t *win )
{
    return IsIn( win, mainMenuWindows, MENU_ITEM ) || IsIn( win, battleMenuWindows, MENU_ITEM );
}

// Two of what is in it can change places, and one of them has been chosen.
static s32 IsHeld( const menuWindow_t *win )
{
    return ( IsItems( win ) && win->mode == ITEM_IS_HELD ) || ( IsSpells( win ) && win->mode == SKILL_IS_HELD );
}

static s32 CanTrade( const menuWindow_t *win )
{
    return IsHeld( win ) || ( IsItems( win ) && win->mode == ITEM_IS_CHOSEN ) || ( IsSpells( win ) && win->mode == SKILL_IS_CHOSEN );
}

static s32 CanSwitch( const menuWindow_t *win )
{
    if ( partySize > 1 && IsSpells( win ) ) {
        return win->mode == SKILL_IS_CHOSEN ? 1 : 2;
    }
    return partySize > 1 && ( IsIn( win, mainMenuWindows, MENU_EQUIP ) || IsIn( win, mainMenuWindows, MAINWIN_EQUIP_LIST )
                              || IsIn( win, mainMenuWindows, MENU_AUTO_BATTLE ) || IsIn( win, mainMenuWindows, MENU_STATUS ) );
}

static s32 Which( const list_t *of )
{
    lowerMenu_t now = LowerMenu_Now();
    s32         isField = now == MENU_OF_FIELD, which;

    if ( now == MENU_OF_PARTY ) {
        return (s32)0xC0000000;
    }
    which = isField ? mainMenuRing.state | (s32)0x80000000 : battleMenuRing.state | battleMenuState.slot << 3 | doubleAttackStep << 6;
    which |= windowStackDepth << 8;
    if ( IsRing() || of->win == NULL ) {
        return which;
    }
    if ( isField && KindOf( of->win ) != ASKS_MEMBER ) {        // there that is what the cursor is on
        which |= mainMenuState.slot << 3;
    }
    // and by the two flags of the window of the skills that ask for something else: an ARM to load, a second spell
    return which | ( of->win - ( isField ? mainMenuWindows : battleMenuWindows ) ) << 12 | of->win->mode << 16 | ( of->win->flags >> 12 & ( isField ? 8 : 9 ) ) << 27;
}

void LowerMenu_Read( lowerAsked_t *to )
{
    lowerMenu_t now = LowerMenu_Now();

    memset( to, 0, sizeof( *to ) );
    if ( now == MENU_OF_NONE ) {
        return;
    }
    if ( now == MENU_OF_PARTY ) {
        to->what = ASKS_TOOL;
        to->canGoBack = 1;
    } else if ( IsRing() ) {
        to->what = ASKS_ICON;
        to->canGoBack = now == MENU_OF_FIELD || battleMenuRing.state == CHOICES_MEMBER;
    } else if ( asked.win && asked.win->panel.state == PANEL_OPEN ) {
        to->what = KindOf( asked.win );
        to->canGoBack = 1;
        to->isAll = ( asked.win->flags & WINF_SELECT_ALL ) != 0;
        to->canTrade = CanTrade( asked.win );
        to->isTrading = to->canTrade && ( trading.win != NULL || IsHeld( asked.win ) );
        to->canSwitch = CanSwitch( asked.win );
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
    return LowerMenu_Now() == MENU_OF_BATTLE && IsRing() ? IconAt( x, y ) : -1;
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

    if ( wish.deed > DEED_CONFIRM || wish.deed == DEED_CHOOSE ) {
        return pad;
    }
    if ( LowerMenu_Now() == MENU_OF_FIELD ) {       // there the cursor stays on the icon, and has been put there
        return wish.deed == DEED_CONFIRM ? ( pad & ~WANTS_MOVES ) | WANTS_YES : pad & ~WANTS_MOVES;
    }
    if ( wish.number < 0 || wish.number >= ICONS ) {
        return pad;
    }
    if ( gameSettings.cmdCursorFixed != 0 ) {
        ringCol = icons[ring][wish.number].col;
        ringRow = icons[ring][wish.number].row;
    }
    pad = ( pad & ~( WANTS_ICONS | WANTS_MOVES ) ) | icons[ring][wish.number].bit;
    return wish.deed == DEED_CONFIRM ? pad | WANTS_YES : wish.deed == DEED_EXPLAIN ? pad | WANTS_HELP : pad;
}

static s32 WithTool( s32 pad )
{
    s32 member = wish.number / LOWER_TOOLS;

    if ( member != partyMenuRing.icon ) {
        return ( pad & ~WANTS_MOVES ) | ( member < partyMenuRing.icon ? WANTS_UP : WANTS_DOWN );
    }
    return wish.number % LOWER_TOOLS == LOWER_TOOLS - 1 ? pad | WANTS_YES : pad & ~WANTS_MOVES;
}

static s32 WithWish( s32 pad )
{
    switch ( wish.deed ) {
    case DEED_BACK:
        return LowerMenu_Now() == MENU_OF_BATTLE && battleMenuRing.state == CHOICES_FIRST ? pad : pad | WANTS_BACK;
    case DEED_PREVIOUS:
        return ( pad & ~( WANTS_MOVES | WANTS_SWITCH ) ) | WANTS_PREVIOUS;
    case DEED_NEXT:
        return ( pad & ~( WANTS_MOVES | WANTS_SWITCH ) ) | WANTS_NEXT;
    case DEED_TOOL:
        return WithTool( pad );
    default:
        break;
    }
    if ( IsRing() ) {
        return WithIcon( pad );
    }
    return wish.deed == DEED_CONFIRM ? pad | WANTS_YES : wish.deed == DEED_EXPLAIN ? pad | WANTS_HELP : pad;
}

// The next tap is the button for one of two that change places, and not to use it.
static s32 IsForTrade( const menuWindow_t *win, s32 line )
{
    return IsHeld( win ) ? line != win->cursor[0] : trading.win == win;
}

static void Trade( void )
{
    if ( IsHeld( asked.win ) ) {
        wish.deed = DEED_BACK;                  // that one goes back to its place
        trading.win = NULL;
        return;
    }
    trading.win = trading.win == NULL && CanTrade( asked.win ) ? asked.win : NULL;
    trading.slot = mainMenuState.slot;
    wish.isThere = 0;
    Snd_Play( 1 );
}

// Of a window with lines: what becomes of a wish by what the window is about.
static void InWindow( void )
{
    menuWindow_t *win = asked.win;

    if ( wish.deed == DEED_TRADE ) {
        Trade();
    } else if ( wish.deed == DEED_BACK && trading.win != NULL ) {
        wish.isThere = IsHeld( win );
        trading.win = NULL;
    } else if ( wish.deed == DEED_TAKE ) {
        s32 isThere = pointed.which == wish.which && pointed.line == wish.number && win->cursor[asked.idx] == wish.number, isTrade = IsForTrade( win, wish.number );

        if ( trading.win != NULL && IsHeld( win ) && !isTrade ) {       // with itself
            wish.deed = DEED_BACK;
            trading.win = NULL;
        } else if ( !isTrade && ( ( LowerList_IsLast( wish.number ) && !isThere ) || !LowerList_IsToTake( wish.number ) ) ) {
            wish.deed = DEED_CHOOSE;
        }
    }
    if ( wish.isThere && wish.deed <= DEED_TAKE ) {
        pointed.which = wish.deed == DEED_CHOOSE ? wish.which : -1;
        pointed.line = wish.number;
    }
}

static s32 IsAsked( lowerDeed_t deed )
{
    return wish.isThere && wish.deed == deed && LowerMenu_Now() == MENU_OF_NONE && ( lowerTakes & TAKES_MENU );
}

s32 LowerMenu_Begin( lowerMenu_t of, s32 pad )
{
    static const s32    nobodys[] = { [MENU_OF_FIELD] = DEED_MENU, [MENU_OF_PARTY] = DEED_PARTY, [MENU_OF_BATTLE] = -1 };
    s32                 which = Which( &asked );

    memset( &turn, 0, sizeof( turn ) );
    if ( nobodys[of] >= 0 && IsAsked( nobodys[of] ) ) {
        wish.isThere = 0;
        turn.opens = of == MENU_OF_FIELD ? WANTS_MENU : attractMode == 0 ? WANTS_PARTY : 0;
        return pad | turn.opens;
    }
    if ( LowerMenu_Now() != of ) {
        if ( of == MENU_OF_BATTLE && LowerMenu_Now() == MENU_OF_NONE ) {        // the last one of the frame: nobody asks
            wish.isThere = 0;
            asked.win = NULL;
            trading.win = NULL;
        }
        return pad;
    }
    turn.of = of;
    turn.padBefore = padActions;
    if ( wish.isThere && wish.which != which ) {
        wish.isThere = 0;                       // the game has gone on
    }
    if ( asked.win != trading.win || ( asked.win && !CanTrade( asked.win ) ) || trading.slot != mainMenuState.slot ) {
        trading.win = NULL;
    }
    if ( IsRing() ) {
        pointed.which = -1;
        if ( wish.isThere && of == MENU_OF_FIELD && wish.deed <= DEED_CONFIRM ) {
            MainMenu_PutOn( wish.number );
        }
    } else if ( asked.win && KindOf( asked.win ) == ASKS_LINE ) {
        turn.wasHeld = IsHeld( asked.win );
        if ( wish.isThere ) {
            InWindow();
        }
    } else if ( asked.win && of == MENU_OF_FIELD && KindOf( asked.win ) == ASKS_MEMBER ) {
        s32 isLeft = padActions & WANTS_LEFT, isRight = padActions & WANTS_RIGHT;

        padActions = ( padActions & ~( WANTS_LEFT | WANTS_RIGHT ) ) | ( isLeft ? WANTS_UP : 0 ) | ( isRight ? WANTS_DOWN : 0 );
    }
    if ( wish.isThere ) {
        pad = WithWish( pad );
        padActions = WithWish( padActions );
        turn.isFirstOfTwo = wish.deed == DEED_CONFIRM && !IsRing() && asked.win && CanTrade( asked.win ) && !IsHeld( asked.win ) && trading.win == NULL;
        turn.which = wish.deed == DEED_TAKE ? wish.which : 0;
        if ( wish.deed == DEED_TOOL ) {
            turn.goesOn = wish.number / LOWER_TOOLS != partyMenuRing.icon;
            turn.number = wish.number;
            wish.isThere = !turn.goesOn && wish.number % LOWER_TOOLS != LOWER_TOOLS - 1;
            wish.number %= LOWER_TOOLS;
        } else if ( wish.deed != DEED_CHOOSE && wish.deed != DEED_TAKE ) {
            wish.isThere = 0;                   // the others are for Menu_MoveCursor
        }
    }
    asking.win = NULL;
    return pad;
}

s32 LowerMenu_End( s32 pad )
{
    s32 opens = turn.opens;

    turn.opens = 0;
    if ( opens ) {
        return LowerMenu_Now() == MENU_OF_NONE ? pad & ~opens : pad;
    }
    if ( turn.of == MENU_OF_NONE ) {
        return pad;
    }
    turn.of = MENU_OF_NONE;
    padActions = turn.padBefore;
    asked = asking;
    wish.isThere = 0;
    if ( trading.win && turn.wasHeld && !IsHeld( trading.win ) ) {
        trading.win = NULL;                     // they have changed places
    }
    if ( turn.isFirstOfTwo && asked.win && IsHeld( asked.win ) ) {
        LowerMenu_Do( DEED_CONFIRM, 0, Which( &asked ) );
    } else if ( turn.which && asked.win && turn.which == Which( &asked ) ) {
        LowerMenu_Do( DEED_CONFIRM, 0, turn.which );
    } else if ( turn.goesOn ) {
        LowerMenu_Do( DEED_TOOL, turn.number, Which( &asked ) );
    }
    return pad;
}

void __wrap_Btl_RunMenu( s32 pad )
{
    __real_Btl_RunMenu( LowerMenu_Begin( MENU_OF_BATTLE, pad ) );
    LowerMenu_End( 0 );
}

s32 __wrap_Menu_RunPartyMenu( s32 pad )
{
    return LowerMenu_End( __real_Menu_RunPartyMenu( LowerMenu_Begin( MENU_OF_PARTY, pad ) ) );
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
    s32 isUp = number < *cursor, top = of->win->top;

    if ( number < 0 || number >= of->count || number == *cursor || ( of->win->flags & WINF_SELECT_ALL ) ) {
        return CURSOR_NONE;
    }
    *cursor = number;
    Show( of, number );
    Snd_Play( 0 );
    if ( turn.of == MENU_OF_FIELD && top != of->win->top ) {
        return CURSOR_PAGE;                     // the window writes all of its lines again
    }
    return turn.of == MENU_OF_PARTY ? ( isUp ? CURSOR_LEFT : CURSOR_RIGHT ) : isUp ? CURSOR_UP : CURSOR_DOWN;
}

s32 __wrap_Menu_MoveCursor( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx )
{
    list_t  of = { win, count, rows, cols, idx };
    s32     result = CURSOR_NONE;

    if ( turn.of == MENU_OF_NONE ) {
        return __real_Menu_MoveCursor( win, count, rows, cols, idx );
    }
    asking = of;
    if ( wish.isThere ) {
        wish.isThere = 0;
        result = Choose( &of, wish.number );
    }
    return result != CURSOR_NONE ? result : __real_Menu_MoveCursor( win, count, rows, cols, idx );
}

STATE_OUT( "seen again in the next frame of the menu", asking, asked, turn, pointed, trading, wish );
