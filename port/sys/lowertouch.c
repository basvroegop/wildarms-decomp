// lowertouch.c -- a finger on the second screen: the menu of a battle, the main menu, and a few buttons
//
// A finger does what the game's own menus can do, through the game's own cursor (port/game/lowermenu.c):
//   an icon of the ring     a tap is the direction and the button that says yes. Whoever stays on it reads what it is for, and then letting go does nothing
//   a line of a list        they are buttons of their own, 8 to 10 mm high on the AYN Thor (lowerlist.c). A tap takes one. When the game would ask nothing more after that,
//                           not whom it is for either, the first tap only puts the cursor there, and a second one on it, or on "OK", says yes. Whoever stays on
//                           it puts the cursor there and reads what it is for. Up and down goes through a longer list, which runs on a little when it is let go
//   a card                  while the game asks for a target: a tap takes it. "All enemies" and "The whole party" when it is for all of them
//   "Back"                  the button that says no
//   "Trade"                 the next two lines that are tapped change places
//   the arrows              the same window for the next member
//   a tool, "Leader"        whoever has it takes it into their hand; and goes first
//   the pad                 while a page is open above that has no other below (lowerpad.c): each of its buttons is that of the controller for as long as a finger is on it
// The buttons that are there everywhere:
//   "Menu", "Tools"         on the map: they open the main menu and the game's menu with the tools
//   "Speed"                 what the Speed button does: fast forward on and off, in a battle the next speed. When fast forward is "Off" it becomes twice as fast
//   "States"                opens the page of the save states, above
//   "Quick"                 a tap saves. Who holds it until the bar is full and then lets go loads, but not who just rests there
//
// What must not press anything: a finger that lies at the rim, where the hand holds the device; one that stays longer than a tap; one that has slid away; a second one;
// one that was there before the window it is on; and one that wakes the screen from black. Everything counts when the finger is lifted.
//
// The fingers come from the window's thread (window.c), on Android from the app's (Second.java), and go through a short list to the game's.
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "../include/controller.h"
#include "../include/option.h"
#include "lowertouch.h"
#include "setmenu.h"
#ifdef __wasm__
#include "../wasm/inside/host.h"
#endif

#define TAP_AT_MOST     30                      // vertical blanks
#define RIM             20                      // of the screen's 1240 dots: 1 mm and a half
#define SLIP            7                       // of the console's dots, that a finger may move in a tap
#define RESTED          6                       // vertical blanks without a move: then a list does not run on
#define QUICK_BAR       20                      // vertical blanks: the bar comes, as with the button (quicksave.c),
#define QUICK_FULL      60                      // and is full
#define QUICK_OVER      180                     // it only rests there
#define OLD             ( 400 * 1000u )         // microseconds: the game stood still meanwhile
#define CHOSEN          0xFFE070

/* ===== The list ===== */

#define EVENTS          64

typedef struct {
    lowerFinger_t   what;
    int             id, x, y;
    unsigned        at;
} event_t;

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static event_t          events[EVENTS];
static unsigned         given, taken;

void Lower_Finger( lowerFinger_t what, int id, int x, int y )
{
    const event_t e = { what, id, x, y, Clock_Microseconds() };

    Record_Finger( what == LOWER_DOWN || what == LOWER_MOVE, x, y );
    pthread_mutex_lock( &lock );
    if ( given - taken < EVENTS ) {
        events[given++ % EVENTS] = e;
    } else if ( what != LOWER_MOVE ) {
        events[( given - 1 ) % EVENTS] = e;     // nobody has looked for long
    }
    pthread_mutex_unlock( &lock );
}

static int Next( event_t *to )
{
    int is;

    pthread_mutex_lock( &lock );
    is = given != taken;
    if ( is ) {
        *to = events[taken++ % EVENTS];
    }
    pthread_mutex_unlock( &lock );
    return is;
}

/* ===== The finger ===== */

static struct {
    int             isDown, id;
    int             isDead;                     // it does nothing any more
    int             isScrolling;
    int             hasStopped;                 // a list that was still running: it does only that
    int             hasExplained;
    float           speed;                      // of the list under it, in dots of the screen in a vertical blank
    int             movedAt;
    int             x, y, beganX, beganY;
    int             beganAt;                    // vertical blank
    lowerSpot_t     on;                         // what it went down on
    int             which;                      // of the menu's question then
    unsigned        line;                       // what stood in the line then
} finger;

static lowerSpot_t At( const lowerSheet_t *to, const lowerPage_t *page, int x, int y )
{
    static const lowerSpot_t nothing;

    return page->At ? page->At( to, x, y ) : nothing;
}

static unsigned pressedKeys;                     // of the pad, since somebody last asked: a short tap is not lost

static int IsMenus( lowerOn_t what )
{
    return ( what >= ON_ICON && what <= ON_YES ) || ( what >= ON_PREVIOUS && what <= ON_TOOL );
}

static void Down( const lowerSheet_t *to, const lowerPage_t *page, const event_t *e, int isBlack )
{
    lowerAsked_t    asked;
    int             rim = RIM * to->w / 1240;

    if ( finger.isDown ) {
        return;                                 // one at a time
    }
    memset( &finger, 0, sizeof( finger ) );
    finger.isDown = 1;
    finger.id = e->id;
    finger.x = finger.beganX = e->x;
    finger.y = finger.beganY = e->y;
    finger.beganAt = Clock_HostVBlanks();
    finger.on = At( to, page, e->x, e->y );
    LowerMenu_Read( &asked );
    finger.which = asked.which;
    finger.line = finger.on.what == ON_LINE ? LowerList_Sum( finger.on.number ) : 0;
    finger.hasStopped = LowerList_Stop() && finger.on.what == ON_LINE;
    finger.isDead = isBlack || finger.on.what == ON_NOTHING || Clock_Microseconds() - e->at > OLD || e->x < rim || e->y < rim || e->x >= to->w - rim || e->y >= to->h - rim;
    if ( finger.on.what == ON_KEY && !finger.isDead ) {
        pressedKeys |= finger.on.number;
    }
}

// The list follows the finger. Its speed is a mean of the last few moves, for a finger that rests before it is lifted leaves the list where it is.
static void Scroll( int by )
{
    int now = Clock_HostVBlanks(), took = now - finger.movedAt;

    if ( by ) {
        LowerList_Drag( by );
        finger.speed = ( finger.speed + (float)by / ( took > 0 ? took : 1 ) ) / 2;
        finger.movedAt = now;
    }
}

static void Move( const lowerSheet_t *to, const lowerPage_t *page, int fromY )
{
    int         dx = finger.x - finger.beganX, dy = finger.y - finger.beganY, slip = SLIP * to->by;
    lowerSpot_t now;

    if ( finger.isScrolling ) {
        Scroll( finger.y - fromY );
        return;
    }
    if ( finger.on.what == ON_KEY ) {           // a finger may go from one direction to the next
        now = At( to, page, finger.x, finger.y );
        if ( now.what == ON_KEY && now.number != finger.on.number ) {
            finger.on = now;
            pressedKeys |= now.number;
        }
        return;
    }
    if ( dx * dx + dy * dy <= slip * slip ) {
        return;
    }
    if ( finger.on.what == ON_LINE && dy * dy > dx * dx ) {
        finger.isScrolling = 1;
        finger.movedAt = Clock_HostVBlanks();
        return;
    }
    now = At( to, page, finger.x, finger.y );
    finger.isDead = now.what != finger.on.what || now.number != finger.on.number;
}

static void Say( const char *what )
{
    Log_Print( LOG_SYS, "second screen: a finger, %s", what );
}

static void LetGo( int held )
{
    int n = finger.on.number, which = finger.which;

    if ( finger.on.what == ON_QUICK ) {
        if ( held < QUICK_BAR ) {
            Say( "quick save" );
            QuickSave_Ask( 0 );
        } else if ( held >= QUICK_FULL && held < QUICK_OVER ) {
            Say( "quick load" );
            QuickSave_Ask( 1 );
        }
        return;
    }
    if ( finger.isScrolling ) {
        LowerList_LetGo( Clock_HostVBlanks() - finger.movedAt < RESTED ? finger.speed : 0 );
    }
    if ( held >= TAP_AT_MOST || finger.isScrolling || finger.hasStopped ) {
        return;
    }
    switch ( finger.on.what ) {
    case ON_ICON:
        LowerMenu_Do( DEED_CONFIRM, n, which );
        break;
    case ON_LINE:
        if ( LowerList_Sum( n ) == finger.line ) {          // else the list has changed under it
            LowerMenu_Do( DEED_TAKE, n, which );
        }
        break;
    case ON_CARD:
        LowerMenu_Do( DEED_TAKE, n, which );
        break;
    case ON_YES:
        LowerMenu_Do( DEED_CONFIRM, 0, which );
        break;
    case ON_BACK:
        LowerMenu_Do( DEED_BACK, 0, which );
        break;
    case ON_PREVIOUS:
        LowerMenu_Do( DEED_PREVIOUS, 0, which );
        break;
    case ON_NEXT:
        LowerMenu_Do( DEED_NEXT, 0, which );
        break;
    case ON_TRADE:
        LowerMenu_Do( DEED_TRADE, 0, which );
        break;
    case ON_TOOL:
        LowerMenu_Do( DEED_TOOL, n, which );
        break;
    case ON_MENU:
        LowerMenu_Do( DEED_MENU, 0, 0 );
        break;
    case ON_PARTY:
        LowerMenu_Do( DEED_PARTY, 0, 0 );
        break;
    case ON_SPEED:
        Say( "speed" );
        if ( BattleSpeed_InBattle() ) {
            BattleSpeed_Next();
        } else {
            Forward_Toggle();
        }
        break;
    case ON_STATES:
        Say( "states" );
        SetMenu_AskPage( PAGE_STATES );
        break;
    default:
        break;
    }
}

// While it lies there.
static void Hold( int held )
{
    if ( finger.on.what == ON_ICON ) {
        LowerMenu_Do( held < TAP_AT_MOST ? DEED_POINT : DEED_EXPLAIN, finger.on.number, finger.which );
    } else if ( finger.on.what == ON_LINE && held >= TAP_AT_MOST && !finger.isScrolling && !finger.hasExplained ) {
        finger.hasExplained = 1;
        LowerMenu_Do( DEED_CHOOSE, finger.on.number, finger.which );
    } else if ( finger.on.what == ON_QUICK ) {
        finger.isDead = held >= QUICK_OVER;
    }
}

int LowerTouch_Frame( const lowerSheet_t *to, const lowerPage_t *page, int isBlack )
{
    int             isThere = finger.isDown, held;
    event_t         e;
    lowerAsked_t    asked;
#ifdef __wasm__
    int             what, id, x, y;

    while ( Port_OnAndroid() && Host_SecondTouch( &what, &id, &x, &y ) ) {
        Lower_Finger( what, id, x, y );
    }
#endif
    while ( Next( &e ) ) {
        isThere = 1;
        if ( e.what == LOWER_DOWN ) {
            Down( to, page, &e, isBlack );
        } else if ( finger.isDown && e.id == finger.id ) {
            int fromY = finger.y;

            finger.x = e.x;
            finger.y = e.y;
            LowerMenu_Read( &asked );
            finger.isDead |= ( finger.on.what != ON_KEY && ( !Program_IsPlayed() || setMenuOpen || controllerOpen ) ) || ( IsMenus( finger.on.what ) && asked.which != finger.which );
            if ( !finger.isDead ) {
                Move( to, page, fromY );
            }
            if ( e.what != LOWER_MOVE ) {
                finger.isDown = 0;
                if ( !finger.isDead && e.what == LOWER_UP ) {
                    LetGo( Clock_HostVBlanks() - finger.beganAt );
                    return 1;                   // what comes next is for the next frame
                }
            }
        }
    }
    finger.isDead |= finger.on.what == ON_KEY && page != &lowerPadPage;        // it has gone
    held = Clock_HostVBlanks() - finger.beganAt;
    if ( finger.isDown && !finger.isDead ) {
        Hold( held );
    }
    return isThere;
}

void LowerTouch_Forget( void )
{
    memset( &finger, 0, sizeof( finger ) );
    pressedKeys = 0;
}

unsigned Lower_Keys( void )
{
    unsigned keys = pressedKeys | ( finger.isDown && !finger.isDead && finger.on.what == ON_KEY ? finger.on.number : 0 );

    pressedKeys = 0;
    return keys;
}

/* ===== The buttons ===== */

int LowerTouch_IsPressed( lowerOn_t what )
{
    return finger.isDown && !finger.isDead && finger.on.what == what && ( what == ON_QUICK || Clock_HostVBlanks() - finger.beganAt < TAP_AT_MOST );
}

lowerSpot_t LowerTouch_Pressed( void )
{
    static const lowerSpot_t    nothing;

    return finger.isDown && !finger.isDead && ( finger.on.what == ON_KEY || LowerTouch_IsPressed( finger.on.what ) ) ? finger.on : nothing;
}

int LowerTouch_PressedLine( void )
{
    return finger.isDown && !finger.isDead && !finger.isScrolling && finger.on.what == ON_LINE && Clock_HostVBlanks() - finger.beganAt < TAP_AT_MOST ? finger.on.number : -1;
}

static int SpeedNow( void )
{
    return BattleSpeed_InBattle() ? battleSpeed + 1 : Forward_IsOn() ? forwardSpeed + 1 : 1;
}

// How much of the bar is full, of 16; -1: there is none.
static int Bar( void )
{
    int held = LowerTouch_IsPressed( ON_QUICK ) ? Clock_HostVBlanks() - finger.beganAt : 0;

    return held < QUICK_BAR ? -1 : held >= QUICK_FULL ? 16 : ( held - QUICK_BAR ) * 16 / ( QUICK_FULL - QUICK_BAR );
}

static const char *NameOf( lowerOn_t what, int isSmall )
{
    static char speed[16];

    switch ( what ) {
    case ON_BACK:
        return "Back";
    case ON_YES:
        return "OK";
    case ON_TRADE:
        return "Trade";
    case ON_PREVIOUS:
    case ON_NEXT:
        return "";                              // an arrow
    case ON_MENU:
        return "Menu";
    case ON_PARTY:
        return "Tools";
    case ON_SPEED:
        snprintf( speed, sizeof( speed ), isSmall ? "%dx" : "Speed %dx", SpeedNow() );
        return speed;
    case ON_STATES:
        return "States";
    default:
        return Bar() < 0 ? "Quick" : Bar() < 16 ? "Load" : "Load!";
    }
}

unsigned LowerTouch_Key( void )
{
    lowerSpot_t on = LowerTouch_Pressed();
    int         all[] = { on.what, on.number, SpeedNow(), Bar(), secondButtons };

    return Lower_Sum( LOWER_SUM, all, sizeof( all ) );
}

#define SMALL_EDGE      4                       // of the console's dots, beside the letters

int LowerTouch_WidthOf( lowerOn_t what )
{
    return (int)strlen( what == ON_QUICK ? "Quick" : NameOf( what, 1 ) ) * MENU_LETTER_STEP + 2 * SMALL_EDGE;
}

void LowerTouch_DrawButton( const lowerSheet_t *to, const lowerButton_t *button, int isSmall )
{
    const char  *name = button->name ? button->name : NameOf( button->what, isSmall );
    int         by = to->by, isPressed = LowerTouch_IsPressed( button->what ), bar = button->what == ON_QUICK ? Bar() : -1;
    int         inside = button->w - 12 * by, y = button->y + ( button->h - MENU_LETTER_H * by ) / 2;

    if ( isSmall ) {
        Lower_Fill( to, button->x, button->y, button->w, button->h, 0x303048 );
        Lower_Edge( to, button->x, button->y, button->w, button->h, by > 1 ? by / 2 : 1, isPressed ? CHOSEN : 0x707088 );
        inside = button->w - 2 * by;
    } else {
        SetMenu_WriteWindow( to->dots, to->w, to->h, button->x, button->y, by, button->w / by, button->h / by );
        if ( isPressed ) {
            Lower_Edge( to, button->x, button->y, button->w, button->h, 2 * by, CHOSEN );
        }
    }
    if ( bar >= 0 ) {
        Lower_Fill( to, button->x + ( button->w - inside ) / 2, button->y + button->h - ( isSmall ? 3 : 7 ) * by, inside * bar / 16, 2 * by, 0xF8F8F8 );
    }
    if ( button->what == ON_PREVIOUS || button->what == ON_NEXT ) {
        Lower_Arrow( to, button->x + button->w / 2, button->y + button->h / 2, 6 * by, button->what == ON_NEXT ? ARROW_RIGHT : ARROW_LEFT );
        return;
    }
    Lower_Write( to, button->x + ( button->w - (int)strlen( name ) * MENU_LETTER_STEP * by ) / 2, y, button->what == ON_SPEED && SpeedNow() > 1 ? LETTERS_DONE : LETTERS_WHITE, name );
}
