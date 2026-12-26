// window.c -- the window, the keyboard and the game controllers, with SDL2
//
// The window lives on the program's first thread and the game runs on a second one (main.c). The game never waits for
// the screen: it hands a picture over at each change of the display, by its own 59.94 Hz clock, and goes on. The window
// shows the pictures in order at its screen's own pace, whatever that is: on a 60 Hz screen one picture in about 17
// seconds stays a frame longer, on 90 Hz every second one does. When the screen is slower the oldest is skipped.
// The log's last lines say how that went.
//
// One picture may be handed over ahead of its time (port/psyq/middle.c): it joins the others when that has come.
//
// Below a second screen (lower.c) is shown as well: on a desktop, with --second, in another window; on Android on the other display, by Java and a thread for it.
//
// SDL2 is loaded when the window opens, so tests without one need neither SDL2 nor a display.
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <dlfcn.h>
#include <pthread.h>
#include <unistd.h>
#include "port.h"
#include "../include/controller.h"
#include "sdl.h"
#include "touch.h"
#ifdef __wasm__
#include "../wasm/inside/host.h"
#include "../wasm/inside/sdl.h"
#endif

int             windowOpen;
int             windowFull, windowWhole;        // settings (settings.c); keys change them too
int             windowKeyboard;                 // a setting: the keyboard plays beside a controller
volatile int    screenW, screenH;               // what there is to fill: the option "as the screen" (stage.c) goes by it

/* ===== SDL2 ===== */

#define DECLARE( name )     __typeof__( &SDL_##name ) name;

static struct {
    SDL_FUNCTIONS( DECLARE )
} sdl;                  // sdl.Init and so on

// Returns what is wrong, or NULL.
static const char *LoadSdl( void )
{
#ifdef __wasm__                                 // the 64-bit program: its outside loads it, from the same places
#define TAKE( name )    sdl.name = SDL_##name;
    SDL_FUNCTIONS( TAKE )
    return Sdl_Load();
#else
    char    path[PATH_MAX];
    void    *library = NULL;

    if ( Package_Path( OWN_SDL, path ) ) {
        library = dlopen( path, RTLD_NOW | RTLD_LOCAL );
    }
    if ( !library ) {
        library = dlopen( Port_OnWindows() ? WINDOWS_SDL : SYSTEM_SDL, RTLD_NOW | RTLD_LOCAL );
    }
    if ( !library ) {
        return dlerror();
    }
#define LOAD( name )                                                    \
    *(void **)&sdl.name = dlsym( library, "SDL_" #name );               \
    if ( !sdl.name ) {                                                  \
        return "it has no SDL_" #name;                                  \
    }
    SDL_FUNCTIONS( LOAD )
    return NULL;
#endif
}

/* ===== The pictures on their way from the game to the window ===== */

#define WAITING         2
#define LOOK_AROUND     4000000         // nanoseconds without a picture before the window looks at the buttons again

typedef struct {
    int         blank;                  // the vertical blank it belongs to
    int         w, h, by;               // by dots for each of the console's, across and down
    int         more;                   // so many of w are more than the 4:3 of a television has
    unsigned    *dots;                  // each picture has room of its own; the pictures change hands, not the dots
} picture_t;

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t   arrived;
static picture_t        waiting[WAITING];       // the oldest first
static picture_t        next;                   // the one the game is making
static int              waitingFirst, waitingCount;
static picture_t        ahead;                  // one whose time has not come
static int              hasAhead;
static unsigned         aheadDue;               // that time, as Clock_Microseconds has it
static int              shown, uneven;      // pictures; see CountPicture
int                     windowSkipped;

static void OpenQueue( void )
{
    pthread_condattr_t clock;

    pthread_condattr_init( &clock );
    pthread_condattr_setclock( &clock, CLOCK_MONOTONIC );
    pthread_cond_init( &arrived, &clock );
}

static void SwapPictures( picture_t *a, picture_t *b )
{
    picture_t t = *a;

    *a = *b;
    *b = t;
}

static void MakeRoom( picture_t *p )
{
    if ( !p->dots && !( p->dots = malloc( PICTURE_DOTS * sizeof( *p->dots ) ) ) ) {
        Port_Stop( "no memory for a picture" );
    }
}

// Both on the game's thread.
unsigned *Window_Buffer( void )
{
    MakeRoom( &next );
    return next.dots;
}

static void Describe( int blank, int w, int h, int more, int by )
{
    next.blank = blank;
    next.w = w;
    next.h = h;
    next.more = more;
    next.by = by;
}

// With the lock, as the next two. When the screen is behind, the oldest one goes.
static void Join( picture_t *p )
{
    if ( waitingCount == WAITING ) {
        waitingFirst = ( waitingFirst + 1 ) % WAITING;
        waitingCount--;
        windowSkipped++;
    }
    SwapPictures( &waiting[( waitingFirst + waitingCount++ ) % WAITING], p );
}

static int UntilAhead( void )
{
    return aheadDue - Clock_Microseconds();
}

static void JoinAhead( void )
{
    if ( hasAhead && UntilAhead() <= 0 ) {
        hasAhead = 0;
        Join( &ahead );
    }
}

void Window_Show( int w, int h, int more, int by )
{
    Describe( Clock_HostVBlanks(), w, h, more, by );
    pthread_mutex_lock( &lock );
    if ( hasAhead && ahead.blank >= next.blank ) {
        hasAhead = 0;                           // it is overtaken
    } else if ( hasAhead ) {
        aheadDue = Clock_Microseconds();
        JoinAhead();
    }
    Join( &next );
    pthread_cond_signal( &arrived );
    pthread_mutex_unlock( &lock );
}

void Window_ShowAhead( int w, int h, int more, int by, int blank, unsigned due )
{
    Describe( blank, w, h, more, by );
    pthread_mutex_lock( &lock );
    if ( hasAhead && ahead.blank < blank ) {
        aheadDue = Clock_Microseconds();
        JoinAhead();
    }
    SwapPictures( &ahead, &next );
    hasAhead = 1;
    aheadDue = due;
    pthread_cond_signal( &arrived );
    pthread_mutex_unlock( &lock );
}

int Window_TakeBack( int from )
{
    int has;

    pthread_mutex_lock( &lock );
    has = hasAhead && ahead.blank >= from;
    hasAhead &= !has;
    pthread_mutex_unlock( &lock );
    return has;
}

// Waits a short while for a picture; 0 when none came. The one before it goes back.
static int TakePicture( picture_t *to )
{
    struct timespec until;
    int             taken, wait = LOOK_AROUND;

    pthread_mutex_lock( &lock );
    JoinAhead();
    if ( waitingCount == 0 ) {
        if ( hasAhead && UntilAhead() < LOOK_AROUND / 1000 ) {
            wait = UntilAhead() * 1000;
        }
        clock_gettime( CLOCK_MONOTONIC, &until );
        until.tv_nsec += wait > 0 ? wait : 0;
        until.tv_sec += until.tv_nsec / 1000000000;
        until.tv_nsec %= 1000000000;
        pthread_cond_timedwait( &arrived, &lock, &until );
        JoinAhead();
    }
    taken = waitingCount > 0;
    if ( taken ) {
        SwapPictures( to, &waiting[waitingFirst] );
        waitingFirst = ( waitingFirst + 1 ) % WAITING;
        waitingCount--;
    }
    pthread_mutex_unlock( &lock );
    return taken;
}

// A picture is on the screen now. Uneven: the time since the one before it is more than a quarter of a vertical blank
// from what it is in the game.
static void CountPicture( const picture_t *p )
{
    static unsigned last;
    static int      lastBlank;
    unsigned        now = Clock_Microseconds();
    int             off = (int)( now - last ) - ( p->blank - lastBlank ) * 16683;

    if ( shown++ && ( off > 4171 || off < -4171 ) ) {
        uneven++;
    }
    Log_Print( LOG_WIN, "blank %d shown at %u: %d late, %d after it", p->blank, now, off, (int)( now - Clock_BlankTime( p->blank ) ) );
    last = now;
    lastBlank = p->blank;
}

void Window_LogPictures( void )
{
    if ( shown ) {
        Log_Always( "pictures: %d shown, %d of them at an uneven pace; %d skipped", shown, uneven, windowSkipped );
    }
}

/* ===== Drawing the window ===== */

static SDL_Window       *window;
static SDL_Renderer     *renderer;
static SDL_Texture      *source, *enlarged;     // the picture, and the picture a whole number of times as large
static int              sourceW, sourceH, enlargedBy;

// by 1: the picture goes straight to the screen, and there is no enlarged one.
static void MakeTextures( int w, int h, int by )
{
    if ( w == sourceW && h == sourceH && by == enlargedBy ) {
        return;
    }
    if ( source ) {
        sdl.DestroyTexture( source );
    }
    if ( enlarged ) {
        sdl.DestroyTexture( enlarged );
        enlarged = NULL;
    }
    source = sdl.CreateTexture( renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, w, h );
    if ( by > 1 ) {
        enlarged = sdl.CreateTexture( renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_TARGET, w * by, h * by );
    }
    if ( !source || ( by > 1 && !enlarged ) ) {
        Port_Stop( "no texture for the window: %s", sdl.GetError() );
    }
    sdl.SetTextureScaleMode( source, by > 1 ? SDL_ScaleModeNearest : SDL_ScaleModeLinear );
    if ( enlarged ) {
        sdl.SetTextureScaleMode( enlarged, SDL_ScaleModeLinear );
    }
    sourceW = w;
    sourceH = h;
    enlargedBy = by;
}

/* ===== The buttons for fingers (touch.c), over the picture ===== */

static SDL_Texture      *touchPicture;          // a dot for each of its cells
static int              touchW, touchH;
static int              touchIsOld;             // the texture, or what is on the screen of it
static unsigned         touchHeld;              // the buttons that fingers hold

static void MakeTouchPicture( int w, int h )
{
    static unsigned *cells;

    if ( !touchPicture || w != touchW || h != touchH ) {
        if ( touchPicture ) {
            sdl.DestroyTexture( touchPicture );
        }
        touchPicture = sdl.CreateTexture( renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, w, h );
        free( cells );
        cells = malloc( w * h * sizeof( *cells ) );
        touchW = w;
        touchH = h;
        if ( !touchPicture || !cells ) {
            Port_Stop( "no texture for the buttons on the screen: %s", sdl.GetError() );
        }
        sdl.SetTextureBlendMode( touchPicture, SDL_BLENDMODE_BLEND );
        sdl.SetTextureScaleMode( touchPicture, SDL_ScaleModeNearest );
    }
    Touch_Draw( cells, touchHeld );
    sdl.UpdateTexture( touchPicture, NULL, cells, w * sizeof( *cells ) );
}

static void DrawTouch( void )
{
    int         w, h, by, ends[4], i;
    SDL_Rect    from, to;

    if ( !Touch_IsShown() ) {
        touchIsOld = 0;
        return;
    }
    by = Touch_Grid( &w, &h );
    if ( touchIsOld || !touchPicture ) {
        MakeTouchPicture( w, h );
        touchIsOld = 0;
    }
    Touch_Sides( &ends[0], &ends[1], &ends[2], &ends[3] );
    for ( i = 0; i < 4; i += 2 ) {
        from.x = ends[i];
        from.y = 0;
        from.w = ends[i + 1] - ends[i];
        from.h = h;
        to.x = from.x * by;
        to.y = 0;
        to.w = from.w * by;
        to.h = h * by;
        sdl.RenderCopy( renderer, touchPicture, &from, &to );
    }
}

/* ===== The picture ===== */

// The television's picture is 4:3 and 240 lines high, or 480; fewer lines leave a black bar above and below. A wider picture
// (stage.c) has its dots in the same proportion. When all of it does not fit the screen, it is made smaller. The dots
// are first enlarged a whole number of times, to at least the size on the screen and less than twice that, and then
// smoothly brought to size: sharp, and all equally large. (That comes near to dots that cover exactly their share of the
// screen, whichever whole number it is.) A picture with more dots needs less enlarging, or none.
static void DrawPicture( const picture_t *p )
{
    int         outW, outH, usual, w, h, by, lines = p->h > 256 ? 480 : 240;
    SDL_Rect    to;

    sdl.GetRendererOutputSize( renderer, &outW, &outH );
    if ( p->w == 0 || p->h == 0 || outW == 0 || outH == 0 ) {
        return;
    }
    screenW = outW;
    screenH = outH;
    usual = p->w - p->more;
    h = outW * 3 * usual / ( 4 * p->w );
    if ( h > outH || ( p->more && h + h / 200 >= outH ) ) {     // a whole number of dots is not quite the screen's shape
        h = outH;
    }
    if ( windowWhole && h >= lines ) {
        h -= h % lines;
    }
    w = h * 4 * p->w / ( 3 * usual );
    if ( w > outW ) {
        w = outW;
    }
    to.w = w;
    to.h = h * p->h / lines;
    to.x = ( outW - to.w ) / 2;
    to.y = ( outH - to.h ) / 2;

    by = ( h + lines * p->by - 1 ) / ( lines * p->by );
    MakeTextures( p->w * p->by, p->h * p->by, by );
    sdl.UpdateTexture( source, NULL, p->dots, p->w * p->by * sizeof( *p->dots ) );
    if ( by > 1 ) {
        sdl.SetRenderTarget( renderer, enlarged );
        sdl.RenderCopy( renderer, source, NULL, NULL );
        sdl.SetRenderTarget( renderer, NULL );
    }
    sdl.SetRenderDrawColor( renderer, 0, 0, 0, 255 );
    sdl.RenderClear( renderer );
    sdl.RenderCopy( renderer, by > 1 ? enlarged : source, NULL, &to );
    if ( Touch_IsPossible() ) {
        w = to.w * usual / p->w;                // without what a wider one has at its sides: there the port's menus are, 240 lines high
        Touch_SetPicture( ( outW - w ) / 2, ( outH - h ) / 2, w, h, to.x );
        DrawTouch();
    }
    sdl.RenderPresent( renderer );              // waits for the screen, against tearing
}

/* ===== The second screen ===== */

static SDL_Window       *lowerWindow;           // only on a desktop
static SDL_Renderer     *lowerRenderer;
static SDL_Texture      *lowerTexture;
static int              lowerW, lowerH;

// Before the game's own window, so that that one is in front and has the keyboard. It shows a picture at once and never waits for the screen: only the one above has a pace to keep.
static void OpenLower( int w, int h )
{
    lowerWindow = sdl.CreateWindow( GAME_TITLE " - the second screen", 0, 0, w * 3 / 4, h * 3 / 4, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI );
    lowerRenderer = lowerWindow ? sdl.CreateRenderer( lowerWindow, -1, 0 ) : NULL;
    if ( !lowerRenderer ) {
        Log_Always( "no window for the second screen: %s", sdl.GetError() );
    }
}

static int IsOnLower( unsigned windowId )
{
    return lowerWindow && windowId == sdl.GetWindowID( lowerWindow );
}

#define MOUSE       -1                  // the finger that the mouse is there

// The mouse, on a desktop. What SDL makes of a real finger for programs that know only mice comes a second time as that finger.
static void OnMouse( lowerFinger_t what, unsigned windowId, unsigned mouse, int x, int y )
{
    int w, h;

    if ( IsOnLower( windowId ) && mouse != SDL_TOUCH_MOUSEID && lowerW ) {
        sdl.GetWindowSize( lowerWindow, &w, &h );
        Lower_Finger( what, MOUSE, x * lowerW / ( w ? w : 1 ), y * lowerH / ( h ? h : 1 ) );
    }
}

static void DrawLower( void )
{
    const unsigned  *dots;
    int             w, h, part[4];
    SDL_Rect        changed;

    if ( !lowerRenderer || !( dots = Lower_Take( &w, &h, part ) ) ) {
        return;
    }
    if ( w != lowerW || h != lowerH ) {
        if ( lowerTexture ) {
            sdl.DestroyTexture( lowerTexture );
        }
        lowerTexture = sdl.CreateTexture( lowerRenderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, w, h );
        lowerW = w;
        lowerH = h;
        part[0] = part[1] = 0;
        part[2] = w;
        part[3] = h;
    }
    if ( lowerTexture && part[2] > 0 && part[3] > 0 ) {
        changed.x = part[0];
        changed.y = part[1];
        changed.w = part[2];
        changed.h = part[3];
        sdl.UpdateTexture( lowerTexture, &changed, &dots[part[1] * w + part[0]], w * sizeof( *dots ) );
        sdl.RenderCopy( lowerRenderer, lowerTexture, NULL, NULL );
        sdl.RenderPresent( lowerRenderer );
    }
}

#ifdef __wasm__
#define LOOK_FOR_LOWER  500             // milliseconds: the display may come or go, or the setting change
#define LOOK_WHILE_AWAY 5000
#define ASK_BATTERY     ( 5 * 1000000u )        // microseconds. The system knows it already, but it is a question to another process: so not for each picture

static void AskBattery( void )
{
    static unsigned askedAt;
    static int      hasAsked;
    unsigned        now = Clock_Microseconds();
    int             percent = -1, state;

    if ( hasAsked && now - askedAt < ASK_BATTERY ) {
        return;
    }
    hasAsked = 1;
    askedAt = now;
    state = sdl.GetPowerInfo( NULL, &percent );
    Lower_SetBattery( state == SDL_POWERSTATE_UNKNOWN || state == SDL_POWERSTATE_NO_BATTERY ? -1 : percent, state == SDL_POWERSTATE_CHARGING || state == SDL_POWERSTATE_CHARGED );
}

// On Android: Java has the display (port/android/app/Second.java), and this thread brings it the pictures. How long that takes, the game does not notice.
static void *RunLower( void *unused )
{
    const unsigned  *dots;
    int             w, h, part[4];

    (void)unused;
    for ( ;; ) {
        Host_SecondSize( secondScreen, &w, &h );
        Lower_SetSize( w, h );
        if ( w && secondScreen ) {
            AskBattery();
        }
        dots = Lower_Wait( Leave_IsAway() ? LOOK_WHILE_AWAY : LOOK_FOR_LOWER ) ? Lower_Take( &w, &h, part ) : NULL;
        if ( dots ) {
            Host_ShowSecond( dots, w, h, part );
        }
    }
    return NULL;
}
#endif

/* ===== The keyboard and the controllers ===== */

#define STICK_REST      12000           // of 32767: how far the stick has to go to count
#define TRIGGER_REST    8000
#define TRIGGER_LET_GO  6000            // a finger on it is not to switch fast forward on and off
#define PUSHED          20000           // the right stick, as a button; it is let go below:
#define NOT_PUSHED      12000
#define MAX_PADS        4

// Enter says yes and Escape no, whatever the player has put these on in "Controller Config."; the other keys have the place of a button.
#define KEY_YES         0x10000000      // above the BUTTON_s
#define KEY_NO          0x20000000

static const struct { SDL_Scancode key; unsigned button; } keys[] = {
    { SDL_SCANCODE_UP, BUTTON_UP }, { SDL_SCANCODE_DOWN, BUTTON_DOWN },
    { SDL_SCANCODE_LEFT, BUTTON_LEFT }, { SDL_SCANCODE_RIGHT, BUTTON_RIGHT },
    { SDL_SCANCODE_Z, BUTTON_CROSS }, { SDL_SCANCODE_X, BUTTON_CIRCLE },
    { SDL_SCANCODE_A, BUTTON_SQUARE }, { SDL_SCANCODE_S, BUTTON_TRIANGLE },
    { SDL_SCANCODE_Q, BUTTON_L1 }, { SDL_SCANCODE_W, BUTTON_R1 },
    { SDL_SCANCODE_1, BUTTON_L2 }, { SDL_SCANCODE_2, BUTTON_R2 },
    { SDL_SCANCODE_RETURN, KEY_YES }, { SDL_SCANCODE_ESCAPE, KEY_NO },
    { SDL_SCANCODE_SPACE, BUTTON_START }, { SDL_SCANCODE_BACKSPACE, BUTTON_SELECT },
    { SDL_SCANCODE_TAB, BUTTON_TAB }, { SDL_SCANCODE_F, BUTTON_F }, { SDL_SCANCODE_RCTRL, BUTTON_RCTRL },
    { SDL_SCANCODE_F5, BUTTON_F5 }, { SDL_SCANCODE_F9, BUTTON_F9 },
};

// By place, as on the console: the lowest of the four buttons is the cross. SDL's names are the letters of an Xbox
// controller, and Window_Init tells it to keep to their places on every other one. (By itself it does so on most, but not on all.)
// Nintendo's own controllers are the exception, see ByLetter, and AYN's handhelds, see SendsLetters. buttonart.c has the letters for both.
static const unsigned padButtons[SDL_CONTROLLER_BUTTON_MAX] = {
    [SDL_CONTROLLER_BUTTON_A] = BUTTON_CROSS,
    [SDL_CONTROLLER_BUTTON_B] = BUTTON_CIRCLE,
    [SDL_CONTROLLER_BUTTON_X] = BUTTON_SQUARE,
    [SDL_CONTROLLER_BUTTON_Y] = BUTTON_TRIANGLE,
    [SDL_CONTROLLER_BUTTON_BACK] = BUTTON_SELECT,
    [SDL_CONTROLLER_BUTTON_START] = BUTTON_START,
    [SDL_CONTROLLER_BUTTON_LEFTSTICK] = BUTTON_L3,
    [SDL_CONTROLLER_BUTTON_RIGHTSTICK] = BUTTON_R3,
    [SDL_CONTROLLER_BUTTON_LEFTSHOULDER] = BUTTON_L1,
    [SDL_CONTROLLER_BUTTON_RIGHTSHOULDER] = BUTTON_R1,
    [SDL_CONTROLLER_BUTTON_DPAD_UP] = BUTTON_UP,
    [SDL_CONTROLLER_BUTTON_DPAD_DOWN] = BUTTON_DOWN,
    [SDL_CONTROLLER_BUTTON_DPAD_LEFT] = BUTTON_LEFT,
    [SDL_CONTROLLER_BUTTON_DPAD_RIGHT] = BUTTON_RIGHT,
    [SDL_CONTROLLER_BUTTON_PADDLE1] = BUTTON_BACK1,
    [SDL_CONTROLLER_BUTTON_PADDLE2] = BUTTON_BACK2,
    [SDL_CONTROLLER_BUTTON_PADDLE3] = BUTTON_BACK3,
    [SDL_CONTROLLER_BUTTON_PADDLE4] = BUTTON_BACK4,
    [SDL_CONTROLLER_BUTTON_MISC1] = BUTTON_MISC,
    [SDL_CONTROLLER_BUTTON_TOUCHPAD] = BUTTON_TOUCHPAD,
};

// On Nintendo's console A, on the right, says yes, and B, below, goes back; X is above and Y on the left. Whoever has such a controller is
// used to that, so there the letters count: A is the cross, B the circle, X the square and Y the triangle, as on an Xbox controller.
static unsigned ByLetter( int button )
{
    switch ( button ) {
    case SDL_CONTROLLER_BUTTON_A:                       // the place below: B
        return BUTTON_CIRCLE;
    case SDL_CONTROLLER_BUTTON_B:                       // right: A
        return BUTTON_CROSS;
    case SDL_CONTROLLER_BUTTON_X:                       // left: Y
        return BUTTON_TRIANGLE;
    case SDL_CONTROLLER_BUTTON_Y:                       // above: X
        return BUTTON_SQUARE;
    }
    return padButtons[button];
}

/* ===== A text from the keyboard, for the settings menu (typing.c) ===== */

// What is typed waits here for the game's thread. It may be a password, so nothing of it stays, and nothing of it is written to the log, the
// buttons of a controller that picks letters neither.
static char         typed[256];
static int          typedFirst, typedCount;         // with the lock
static volatile int textWanted;

void Window_TakeText( int on )
{
    pthread_mutex_lock( &lock );
    textWanted = on;
    memset( typed, 0, sizeof( typed ) );
    typedCount = 0;
    pthread_mutex_unlock( &lock );
}

int Window_NextLetter( void )
{
    int letter = 0;

    pthread_mutex_lock( &lock );
    if ( typedCount ) {
        letter = (unsigned char)typed[typedFirst];
        typed[typedFirst] = 0;
        typedFirst = ( typedFirst + 1 ) % sizeof( typed );
        typedCount--;
    }
    pthread_mutex_unlock( &lock );
    return letter;
}

static void PutText( const char *text )
{
    pthread_mutex_lock( &lock );
    for ( ; *text && textWanted && typedCount < sizeof( typed ); text++ ) {
        typed[( typedFirst + typedCount++ ) % sizeof( typed )] = *text;
    }
    pthread_mutex_unlock( &lock );
}

static unsigned     keysHeld, menuKeyHeld;
static int          keyboardPlays;      // on a phone: the last one to press something was a keyboard, not a finger
static struct {
    SDL_GameController  *handle;
    SDL_JoystickID      id;
    unsigned            buttons, triggers;
    int                 stickX, stickY, rightX, rightY;
    unsigned            pushed;         // BUTTON_RSTICK
    int                 symbols;        // those that suit it
    int                 plays;          // it has what a player needs, or has shown it: some remote controls and keyboards look like a controller too
    int                 byLetter;       // SDL names its buttons by their places, but the letters count: see ByLetter
} pads[MAX_PADS];
static int          playing;            // the controller that was used last

// eight directions of 45 degrees each: a direction counts from 22.5 degrees off the other one
static unsigned StickDirections( int x, int y )
{
    double      length = sqrt( (double)x * x + (double)y * y );
    double      least = length * 0.3827;
    unsigned    held = 0;

    if ( length > STICK_REST ) {
        held |= x > least ? BUTTON_RIGHT : x < -least ? BUTTON_LEFT : 0;
        held |= y > least ? BUTTON_DOWN : y < -least ? BUTTON_UP : 0;
    }
    return held;
}

// Every controller plays as the first one. The keyboard plays only without a controller: on its desktop a Steam Deck
// sends keys along with its buttons (Enter with A, Escape with B), and one press would be two buttons. A setting lets
// both play. In the port's menu the keyboard always counts, and the key that opens it does everywhere.
static void SendButtons( void )
{
    static unsigned last;
    unsigned        held = 0;
    int             i, any = 0;

    for ( i = 0; i < MAX_PADS; i++ ) {
        if ( pads[i].handle ) {
            any = 1;
            held |= pads[i].buttons | pads[i].triggers | pads[i].pushed | StickDirections( pads[i].stickX, pads[i].stickY );
        }
    }
    if ( !any || windowKeyboard || setMenuOpen ) {
        held |= keysHeld & ~( KEY_YES | KEY_NO );
        held |= keysHeld & KEY_YES ? Input_ButtonOf( Actions_Number( SYMBOL_CROSS ) ) : 0;
        held |= keysHeld & KEY_NO ? Input_ButtonOf( Actions_Number( SYMBOL_CIRCLE ) ) : 0;
    }
    held |= menuKeyHeld | touchHeld;
    if ( held != last && !textWanted ) {
        last = held;
        Log_Print( LOG_PRESS, "%s: buttons %04X", any ? "controller" : "keyboard", last );
    }
    Input_SetHeld( held );
}

/* ===== Which symbols suit them: "Automatic" of the button symbols (buttons.c) ===== */

#define VALVE           0x28DE
#define DECK_CONTROLS   0x1205

// Whether its letters are where Nintendo has them: SDL knows other makers' controllers that are so by an entry for each of the
// two ways to read them.
static int HasNintendoLetters( SDL_GameController *pad )
{
    char    *mapping = sdl.GameControllerMapping( pad );
    int     has = mapping && strstr( mapping, SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS );

    sdl.free( mapping );
    return has;
}

// The controls in AYN's handhelds, the Thor and the Odins: Nintendo's letters are printed on them, and a setting of the device says which
// buttons they send. By its own style each button sends its letter, the right one A, so padButtons has it as on Nintendo's console already.
// By Xbox's style the lower one sends A, whatever is printed on it. The names and numbers of both are from others who had the device in hand
// (STUDY-ANDROID.md); the first name is the one that the user's Thor gave.
#define AYN             0x2020
#define AYN_OWN_STYLE   0x0111
#define AYN_XBOX_STYLE  0x0112

static int SendsLetters( SDL_GameController *pad )
{
    const char *name = sdl.GameControllerName( pad );

    return ( sdl.GameControllerGetVendor( pad ) == AYN && sdl.GameControllerGetProduct( pad ) == AYN_OWN_STYLE )
           || ( name && !strcmp( name, "Odin Controller" ) );
}

static int SymbolsOf( SDL_GameController *pad )
{
    const char *onDeck = getenv( "SteamDeck" );         // Steam sets it there; its own controls come as Steam's virtual controller

    if ( SendsLetters( pad ) ) {
        return SYMBOLS_NINTENDO_OWN;
    }
    if ( sdl.GameControllerGetVendor( pad ) == AYN && sdl.GameControllerGetProduct( pad ) == AYN_XBOX_STYLE ) {
        return SYMBOLS_NINTENDO;
    }

    switch ( sdl.GameControllerGetType( pad ) ) {
    case SDL_CONTROLLER_TYPE_PS3:
    case SDL_CONTROLLER_TYPE_PS4:
        return SYMBOLS_PLAYSTATION;
    case SDL_CONTROLLER_TYPE_PS5:                       // a DualSense that Steam does not turn into an Xbox controller
        return SYMBOLS_PS5;
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
        return SYMBOLS_NINTENDO_OWN;
    default:
        if ( sdl.GameControllerGetVendor( pad ) == VALVE
             && ( sdl.GameControllerGetProduct( pad ) == DECK_CONTROLS || ( onDeck && !strcmp( onDeck, "1" ) ) ) ) {
            return SYMBOLS_DECK;
        }
        return HasNintendoLetters( pad ) ? SYMBOLS_NINTENDO_OWN : SYMBOLS_XBOX;
    }
}

// Whether a player has something else than the screen to press on.
static int OthersPlay( void )
{
    int i, any = keyboardPlays;

    for ( i = 0; i < MAX_PADS; i++ ) {
        any |= pads[i].handle && pads[i].plays;
    }
    return any;
}

static void TellSymbols( void )
{
    int i;

    if ( Touch_IsShown() && !OthersPlay() ) {
        Buttons_SetPad( SYMBOLS_PLAYSTATION );
        return;
    }

    for ( i = 0; i < MAX_PADS && !pads[playing].handle; i++ ) {
        playing = ( playing + 1 ) % MAX_PADS;
    }
    Buttons_SetPad( pads[playing].handle ? pads[playing].symbols : SYMBOLS_KEYBOARD );
}

static void PlaysWith( int pad )
{
    if ( pad != playing ) {
        playing = pad;
        TellSymbols();
    }
}

// The keys are known by their place, and what is printed on them depends on the keyboard: Z is W on a French one.
static void TellKeys( void )
{
    int i;

    for ( i = sizeof( keys ) / sizeof( keys[0] ) - 1; i >= 0; i-- ) {
        if ( keys[i].key >= SDL_SCANCODE_A && keys[i].key <= SDL_SCANCODE_Z ) {
            SDL_Keycode code = sdl.GetKeyFromScancode( keys[i].key );

            Buttons_SetKey( keys[i].button, code >= 'a' && code <= 'z' ? code - 'a' + 'A' : 0 );
        }
    }
}

/* ===== What they send ===== */

static int FindPad( SDL_JoystickID id )
{
    int i;

    for ( i = 0; i < MAX_PADS; i++ ) {
        if ( pads[i].handle && pads[i].id == id ) {
            return i;
        }
    }
    return -1;
}

static void AddPad( int device )
{
    SDL_GameController  *handle = sdl.GameControllerOpen( device );
    int                 i;

    if ( !handle ) {
        return;
    }
    for ( i = 0; i < MAX_PADS && pads[i].handle; i++ ) {
    }
    if ( i == MAX_PADS || FindPad( sdl.JoystickInstanceID( sdl.GameControllerGetJoystick( handle ) ) ) >= 0 ) {
        sdl.GameControllerClose( handle );
        return;
    }
    memset( &pads[i], 0, sizeof( pads[i] ) );
    pads[i].handle = handle;
    pads[i].id = sdl.JoystickInstanceID( sdl.GameControllerGetJoystick( handle ) );
    pads[i].symbols = SymbolsOf( handle );
    pads[i].plays = sdl.GameControllerHasButton( handle, SDL_CONTROLLER_BUTTON_A ) && sdl.GameControllerHasButton( handle, SDL_CONTROLLER_BUTTON_B )
                 && sdl.GameControllerHasButton( handle, SDL_CONTROLLER_BUTTON_X ) && sdl.GameControllerHasButton( handle, SDL_CONTROLLER_BUTTON_Y );
    pads[i].byLetter = pads[i].symbols == SYMBOLS_NINTENDO_OWN && !SendsLetters( handle );
    Log_Print( LOG_PAD, "controller: %s, %04x:%04x%s", sdl.GameControllerName( handle ), sdl.GameControllerGetVendor( handle ),
               sdl.GameControllerGetProduct( handle ), pads[i].byLetter ? ", by its letters" : "" );
    playing = i;
    TellSymbols();
}

static void RemovePad( SDL_JoystickID id )
{
    int i = FindPad( id );

    if ( i >= 0 ) {
        sdl.GameControllerClose( pads[i].handle );
        pads[i].handle = NULL;
        Log_Print( LOG_PAD, "a controller is gone" );
        Forward_End();
        TellSymbols();
    }
}

static void OnPadButton( const SDL_ControllerButtonEvent *event )
{
    int         i = FindPad( event->which );
    unsigned    button;

    if ( i >= 0 && event->button < SDL_CONTROLLER_BUTTON_MAX ) {
        button = pads[i].byLetter ? ByLetter( event->button ) : padButtons[event->button];
        if ( event->state == SDL_PRESSED ) {
            pads[i].buttons |= button;
            pads[i].plays |= !( button & ( BUTTON_CROSS | BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT ) );     // those a remote control has too
            PlaysWith( i );
        } else {
            pads[i].buttons &= ~button;
        }
    }
}

static void PushRightStick( int i )
{
    double length = sqrt( (double)pads[i].rightX * pads[i].rightX + (double)pads[i].rightY * pads[i].rightY );

    pads[i].pushed = length > ( pads[i].pushed ? NOT_PUSHED : PUSHED ) ? BUTTON_RSTICK : 0;
}

static void PullTrigger( int i, unsigned button, int far )
{
    if ( far > ( pads[i].triggers & button ? TRIGGER_LET_GO : TRIGGER_REST ) ) {
        pads[i].triggers |= button;
    } else {
        pads[i].triggers &= ~button;
    }
}

static void OnPadAxis( const SDL_ControllerAxisEvent *event )
{
    int i = FindPad( event->which );

    if ( i < 0 ) {
        return;
    }
    switch ( event->axis ) {
    case SDL_CONTROLLER_AXIS_LEFTX:
        pads[i].stickX = event->value;
        break;
    case SDL_CONTROLLER_AXIS_LEFTY:
        pads[i].stickY = event->value;
        break;
    case SDL_CONTROLLER_AXIS_RIGHTX:
        pads[i].rightX = event->value;
        PushRightStick( i );
        break;
    case SDL_CONTROLLER_AXIS_RIGHTY:
        pads[i].rightY = event->value;
        PushRightStick( i );
        break;
    case SDL_CONTROLLER_AXIS_TRIGGERLEFT:
        PullTrigger( i, BUTTON_L2, event->value );
        break;
    case SDL_CONTROLLER_AXIS_TRIGGERRIGHT:
        PullTrigger( i, BUTTON_R2, event->value );
        break;
    }
}

// The window has lost the keyboard: another one, or Steam's overlay, gets the end of a press that began here. And nobody may
// be looking any more.
static void LetGo( void )
{
    int i;

    keysHeld = menuKeyHeld = 0;
    for ( i = 0; i < MAX_PADS; i++ ) {
        pads[i].buttons = pads[i].triggers = 0;
        pads[i].stickX = pads[i].stickY = pads[i].rightX = pads[i].rightY = 0;
        pads[i].pushed = 0;
    }
    Touch_LetGo();
    Forward_End();
}

// A phone or a handheld shows something else now, or the game again (leave.c). SDL2 stops the sound by itself, and its next look for events lasts until the game is back.
static void Seen( int is )
{
    Log_Always( is ? "the game is seen again" : "the game is not seen any more" );
    if ( !is ) {
        LetGo();
    }
    Leave_Seen( is );
}

// The setting may have been changed by the menu, on the game's thread; only this one may touch the window.
static void FollowFull( void )
{
    static int  now = -1;
    int         full = windowFull;

    if ( now < 0 ) {
        now = full;                                         // Window_Open has seen to that
    } else if ( now != full ) {
        now = full;
        sdl.SetWindowFullscreen( window, full ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0 );
        sdl.ShowCursor( full ? SDL_DISABLE : SDL_ENABLE );
    }
}

// How wide a window is around a picture of this height. "Screen Size" goes by the window and leaves it as it is.
static int WidthFor( int shape, int h )
{
    return shape == 1 ? h * 16 / 10 : shape == 2 ? h * 16 / 9 : h * 4 / 3;
}

// A window (not the full screen) gets the shape of the picture when that changes, as high as it was if the screen has room.
static void FollowShape( void )
{
    static int  now = -1;
    int         shape = aspect, w, h, at;
    SDL_Rect    room;

    if ( now < 0 ) {
        now = shape;                                        // as FollowFull
    }
    if ( now == shape || sdl.GetWindowFlags( window ) & ( SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED ) ) {
        return;
    }
    now = shape;
    if ( shape == 3 ) {
        return;
    }
    sdl.GetWindowSize( window, &w, &h );
    w = WidthFor( shape, h );
    at = sdl.GetWindowDisplayIndex( window );
    if ( at >= 0 && !sdl.GetDisplayUsableBounds( at, &room ) && w > room.w ) {
        h = h * room.w / w;
        w = room.w;
    }
    sdl.SetWindowSize( window, w, h );
}

// Only this thread may ask for it.
static void FollowText( void )
{
    static int now;

    if ( now != textWanted ) {
        now = !now;
        keysHeld = 0;                                       // a key that is held was a button until now, or a letter
        if ( now ) {
            sdl.StartTextInput();
        } else {
            sdl.StopTextInput();
        }
    }
}

// The keys that are no letters keep what they do in a menu.
static int IsForText( const SDL_KeyboardEvent *event )
{
    SDL_Scancode    key = event->keysym.scancode;
    char            *text;

    if ( !textWanted || key == SDL_SCANCODE_UP || key == SDL_SCANCODE_DOWN || key == SDL_SCANCODE_LEFT || key == SDL_SCANCODE_RIGHT
         || key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_ESCAPE ) {
        return 0;
    }
    if ( event->state == SDL_PRESSED && key == SDL_SCANCODE_BACKSPACE ) {
        PutText( "\b" );
    } else if ( event->state == SDL_PRESSED && event->keysym.sym == SDLK_v && event->keysym.mod & ( KMOD_CTRL | KMOD_GUI ) ) {
        text = sdl.GetClipboardText();                      // out of a program that keeps passwords
        if ( text ) {
            PutText( text );
            memset( text, 0, strlen( text ) );
        }
        sdl.free( text );
    }
    return 1;
}

static void OnKey( const SDL_KeyboardEvent *event )
{
    SDL_Scancode    key = event->keysym.scancode;
    int             down = event->state == SDL_PRESSED;
    unsigned        i;

    if ( event->repeat ) {
        if ( key == SDL_SCANCODE_BACKSPACE ) {
            IsForText( event );
        }
        return;
    }
    if ( down && ( key == SDL_SCANCODE_F11
                   || ( key == SDL_SCANCODE_RETURN && ( event->keysym.mod & KMOD_ALT ) ) ) ) {
        windowFull = !windowFull;
        return;
    }
    if ( Port_OnMac() && !down && ( key == SDL_SCANCODE_LGUI || key == SDL_SCANCODE_RGUI ) ) {
        keysHeld = menuKeyHeld = 0;                             // with the Command key held a Mac does not always say that another one is let go
    }
    if ( key == SDL_SCANCODE_F1 || ( Port_OnAndroid() && key == SDL_SCANCODE_AC_BACK ) || ( Port_OnMac() && key == SDL_SCANCODE_COMMA && ( !down || event->keysym.mod & KMOD_GUI ) ) ) {
        menuKeyHeld = down ? BUTTON_L3 | BUTTON_R3 : 0;
        return;
    }
    if ( down && key == SDL_SCANCODE_F10 ) {
        windowWhole = !windowWhole;
        return;
    }
    if ( down && key == SDL_SCANCODE_TAB && ( event->keysym.mod & KMOD_ALT ) ) {
        return;                                                 // to another window
    }
    if ( IsForText( event ) ) {
        return;
    }
    for ( i = 0; i < sizeof( keys ) / sizeof( keys[0] ); i++ ) {
        if ( keys[i].key == key ) {
            keyboardPlays = 1;
            keysHeld = down ? keysHeld | keys[i].button : keysHeld & ~keys[i].button;
        }
    }
}

/* ===== Fingers ===== */

#define LOOK_AT_SCREEN      1000000         // microseconds: a phone may be turned round, and then the camera is on the other side

static void OnFinger( const SDL_TouchFingerEvent *event )
{
    touchEvent_t what = event->type == SDL_FINGERDOWN ? TOUCH_DOWN : event->type == SDL_FINGERMOTION ? TOUCH_MOVE : TOUCH_UP;

    if ( IsOnLower( event->windowID ) ) {
        Lower_Finger( what == TOUCH_DOWN ? LOWER_DOWN : what == TOUCH_MOVE ? LOWER_MOVE : LOWER_UP, event->fingerId & 0x7FFFFFFF, event->x * lowerW, event->y * lowerH );
        return;
    }
    if ( !Touch_IsPossible() ) {
        return;
    }
    if ( what == TOUCH_DOWN ) {
        keyboardPlays = 0;
    }
    Touch_Finger( event->fingerId, what, event->x * screenW, event->y * screenH, Clock_Microseconds() );
}

static void LookAtScreen( void )
{
    int dpi = 0, edges[4] = { 0 };
#ifdef __wasm__
    int top, bottom;

    if ( Port_OnAndroid() ) {
        Touch_ThumbRoom( &top, &bottom );
        Host_TouchScreen( top, bottom, &dpi, edges );
    }
#endif
    Touch_SetScreen( screenW, screenH, dpi, edges );
}

// At each turn of the window's thread: a button may have to stay a moment longer than its finger, and a setting may have changed.
static void KeepTouch( void )
{
    static int      lastOthers, lastShown, lastW, lastH, lastSize;
    static unsigned lookedAt;
    unsigned        now = Clock_Microseconds(), held;
    int             others, shown;

    if ( !Touch_IsPossible() || !screenW ) {
        return;
    }
    others = OthersPlay();
    shown = Touch_Update( others );
    if ( screenW != lastW || screenH != lastH || shown != lastShown || touchSize != lastSize || now - lookedAt > LOOK_AT_SCREEN ) {
        LookAtScreen();
        lookedAt = now;
        lastW = screenW;
        lastH = screenH;
        lastSize = touchSize;
    }
    if ( shown != lastShown || others != lastOthers ) {
        lastShown = shown;
        lastOthers = others;
        TellSymbols();
    }
    held = Touch_Buttons( now );
    if ( held != touchHeld ) {
        touchHeld = held;
        SendButtons();
    }
    touchIsOld |= Touch_HasChanged();
}

/* ===== The sound device ===== */

#define SOUND_BUFFER        512             // samples the device takes at a time: 12 ms
#define SOUND_AGAIN         3000000         // microseconds before it looks for a device again

static void                 (*fillSound)( short *out, int count );
static SDL_AudioDeviceID    soundDevice;

static void OnSound( void *unused, Uint8 *out, int bytes )
{
    fillSound( (short *)out, bytes / 4 );
}

// The system's own choice of device; the sound server moves the sound along when that changes.
static void OpenSoundDevice( void )
{
    SDL_AudioSpec want = { .freq = SOUND_RATE, .format = AUDIO_S16SYS, .channels = 2, .samples = SOUND_BUFFER,
                           .callback = OnSound };

    soundDevice = sdl.OpenAudioDevice( NULL, 0, &want, NULL, 0 );
    if ( !soundDevice ) {
        Log_Always( "no sound device: %s", sdl.GetError() );
        return;
    }
    Log_Always( "sound: %s", sdl.GetCurrentAudioDriver() );
    sdl.PauseAudioDevice( soundDevice, 0 );
}

static void StartSound( void )
{
    if ( sdl.InitSubSystem( SDL_INIT_AUDIO ) < 0 ) {
        Log_Always( "no sound: %s", sdl.GetError() );
        return;
    }
    OpenSoundDevice();
    if ( !soundDevice ) {
        sdl.QuitSubSystem( SDL_INIT_AUDIO );            // it may have found another sound system by the next time
    }
}

void Window_OpenSound( void (*fill)( short *out, int count ) )
{
    fillSound = fill;
    sdl.SetHint( SDL_HINT_AUDIO_DEVICE_APP_NAME, GAME_TITLE );
    StartSound();
}

// The device is gone, and with it perhaps the sound system.
static void OnSoundDevice( const SDL_AudioDeviceEvent *event )
{
    if ( event->type == SDL_AUDIODEVICEREMOVED && !event->iscapture && soundDevice && event->which == soundDevice ) {
        Log_Always( "the sound device is gone" );
        sdl.CloseAudioDevice( soundDevice );
        soundDevice = 0;
        sdl.QuitSubSystem( SDL_INIT_AUDIO );
    }
}

// Looks for a device again now and then as long as there is none.
static void KeepSound( void )
{
    static unsigned tried;
    static int      pause;                  // before the next try: longer and longer

    if ( !fillSound || soundDevice ) {
        pause = 0;
    } else if ( !pause ) {
        tried = Clock_Microseconds();
        pause = SOUND_AGAIN;
    } else if ( Clock_Microseconds() - tried > pause ) {
        StartSound();
        tried = Clock_Microseconds();
        pause = pause < 10 * SOUND_AGAIN ? pause * 2 : pause;
    }
}

/* ===== The window ===== */

int Window_Possible( void )
{
    if ( Port_OnMac() || Port_OnWindows() ) {
        return 1;
    }
    const char *x = getenv( "DISPLAY" ), *wayland = getenv( "WAYLAND_DISPLAY" );

    return ( x && *x ) || ( wayland && *wayland );
}

int Window_Message( const char *text )
{
    const char *wrong = LoadSdl();

    if ( wrong || sdl.ShowSimpleMessageBox( SDL_MESSAGEBOX_ERROR, GAME_TITLE, text, NULL ) ) {
        Log_Always( "no message box: %s", wrong ? wrong : sdl.GetError() );     // for one, without X11's own fonts
#if !defined( _WIN32 ) && !defined( __wasm__ )  // there windows/start.c or wasm/outside/say.c shows the box
        unsetenv( "LD_PRELOAD" );               // Steam's, for games; these are programs of the system
        unsetenv( "LD_LIBRARY_PATH" );
        execlp( "kdialog", "kdialog", "--title", GAME_TITLE, "--error", text, NULL );
        execlp( "zenity", "zenity", "--error", "--title", GAME_TITLE, "--text", text, NULL );
#endif
    }
    return 1;
}

void Window_Init( void )
{
    const char *wrong = LoadSdl();

    if ( wrong ) {
        Port_Stop( "The window needs the " BITS "SDL2 library: %s", wrong );
    }
    sdl.SetHint( SDL_HINT_NO_SIGNAL_HANDLERS, "1" );            // crash.c has them
    sdl.SetHint( SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "0" );
    sdl.SetHintWithPriority( SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, "0", SDL_HINT_OVERRIDE );   // see padButtons
    if ( sdl.Init( SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER ) < 0 ) {
        wrong = sdl.GetError();
    } else if ( !getenv( "SDL_VIDEODRIVER" ) && !strcmp( sdl.GetCurrentVideoDriver(), "offscreen" ) ) {
        wrong = "no screen was found";      // SDL's last resort: the game would run with nothing to see
    }
    if ( wrong ) {
        Port_Stop( "No window can be opened: %s.\n\nWithout a screen, or without the system's " BITS "libraries for X11, "
                   "which Steam needs as well, the game cannot run.", wrong );
    }
}

static void MakeRenderer( void )
{
    SDL_RendererInfo info;

    if ( window ) {
        renderer = sdl.CreateRenderer( window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE );
    }
    if ( window && !renderer ) {
        renderer = sdl.CreateRenderer( window, -1, SDL_RENDERER_TARGETTEXTURE );
    }
    if ( !renderer ) {
        Port_Stop( "No window can be opened: %s", sdl.GetError() );
    }
    sdl.GetRendererInfo( renderer, &info );
    Log_Print( LOG_SYS, "window: %s, %s", info.name,
               info.flags & SDL_RENDERER_PRESENTVSYNC ? "waits for the screen" : "does not wait for the screen" );
}

// The graphics system has lost all that it had, as a phone's may while something else is shown. The next picture makes the textures again.
static void MakeRendererAgain( void )
{
    Log_Always( "the window's drawing is made anew" );
    if ( source ) {
        sdl.DestroyTexture( source );
    }
    if ( enlarged ) {
        sdl.DestroyTexture( enlarged );
    }
    if ( touchPicture ) {
        sdl.DestroyTexture( touchPicture );
    }
    source = enlarged = touchPicture = NULL;
    sourceW = sourceH = 0;
    sdl.DestroyRenderer( renderer );
    renderer = NULL;
    MakeRenderer();
}

void Window_Open( void )
{
    int w, h;

    Window_Init();
    if ( !Port_OnAndroid() && Lower_IsPossible() && strcmp( sdl.GetCurrentVideoDriver(), "dummy" ) ) {      // SDL's own for no screen at all
        Lower_GetSize( &w, &h );
        OpenLower( w, h );
    }
    window = sdl.CreateWindow( GAME_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               WidthFor( aspect, 720 ), 720,
                               SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
                               | ( windowFull ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0 ) );
    MakeRenderer();
    sdl.ShowCursor( windowFull ? SDL_DISABLE : SDL_ENABLE );
    TellKeys();
    OpenQueue();
#ifdef __wasm__
    if ( Port_OnAndroid() ) {
        pthread_t lower;

        pthread_create( &lower, NULL, RunLower, NULL );         // without it there is just no second screen
    }
#endif
    windowOpen = 1;
}

static void OnEvent( const SDL_Event *event )
{
    switch ( event->type ) {
    case SDL_QUIT:
        Log_Always( "the window is closed" );
        Port_Exit( 0 );
    case SDL_WINDOWEVENT:
        if ( event->window.event == SDL_WINDOWEVENT_FOCUS_LOST ) {
            LetGo();
        } else if ( event->window.event == SDL_WINDOWEVENT_CLOSE ) {        // either of two: SDL_QUIT comes only with the last one
            Log_Always( "the window is closed" );
            Port_Exit( 0 );
        }
        break;
    case SDL_APP_DIDENTERBACKGROUND:
        Seen( 0 );
        break;
    case SDL_APP_DIDENTERFOREGROUND:
        Seen( 1 );
        break;
    case SDL_RENDER_DEVICE_RESET:
        MakeRendererAgain();
        break;
    case SDL_KEYMAPCHANGED:
        TellKeys();
        break;
    case SDL_KEYDOWN:
    case SDL_KEYUP:
        OnKey( &event->key );
        break;
    case SDL_FINGERDOWN:
    case SDL_FINGERMOTION:
    case SDL_FINGERUP:
        OnFinger( &event->tfinger );
        break;
    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP:
        if ( event->button.button == SDL_BUTTON_LEFT ) {
            OnMouse( event->type == SDL_MOUSEBUTTONDOWN ? LOWER_DOWN : LOWER_UP, event->button.windowID, event->button.which, event->button.x, event->button.y );
        }
        break;
    case SDL_MOUSEMOTION:
        OnMouse( LOWER_MOVE, event->motion.windowID, event->motion.which, event->motion.x, event->motion.y );
        break;
    case SDL_TEXTINPUT:
        PutText( event->text.text );
        break;
    case SDL_AUDIODEVICEADDED:
    case SDL_AUDIODEVICEREMOVED:
        OnSoundDevice( &event->adevice );
        break;
    case SDL_CONTROLLERDEVICEADDED:
        AddPad( event->cdevice.which );
        break;
    case SDL_CONTROLLERDEVICEREMOVED:
        RemovePad( event->cdevice.which );
        break;
    case SDL_CONTROLLERBUTTONDOWN:
    case SDL_CONTROLLERBUTTONUP:
        OnPadButton( &event->cbutton );
        break;
    case SDL_CONTROLLERAXISMOTION:
        OnPadAxis( &event->caxis );
        break;
    }
    SendButtons();
}

// On the first thread, until the window is closed. The events come first, all of them: a slow screen must not keep the
// buttons waiting behind its pictures.
#define TOUCH_WAITS     40000               // microseconds without a new picture: then the last one is shown again with a finger's button lit

void Window_Run( void )
{
    static picture_t    picture;
    static unsigned     drawnAt;
    SDL_Event           event;

    for ( ;; ) {
        while ( sdl.PollEvent( &event ) ) {
            OnEvent( &event );
        }
        FollowFull();
        FollowText();
        FollowShape();
        KeepSound();
        KeepTouch();
        if ( TakePicture( &picture ) ) {
            DrawPicture( &picture );
            CountPicture( &picture );
            drawnAt = Clock_Microseconds();
        } else if ( touchIsOld && picture.dots && Clock_Microseconds() - drawnAt > TOUCH_WAITS ) {
            DrawPicture( &picture );
            drawnAt = Clock_Microseconds();
        }
        DrawLower();
    }
}
