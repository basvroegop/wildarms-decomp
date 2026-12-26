// touch_test.c -- the buttons on a phone's screen without the game (port/tests/touch.py builds it): where they are on many screens, what fingers do to them,
// and that their picture is as large as it says
#include <stdarg.h>
#include "../sys/touch.c"

int                 quickSaveButtons[2] = { 2 };
volatile int        setMenuOpen;
static char         said[1000];

/* ===== What touch.c wants of the port ===== */

void Log_Print( logKind_t kind, const char *format, ... )
{
    va_list args;

    va_start( args, format );
    vsnprintf( said, sizeof( said ), format, args );
    va_end( args );
}

unsigned Input_ButtonOf( int number )
{
    return number == 2 ? BUTTON_L3 : 0;
}

int Buttons_Set( void )
{
    return SYMBOLS_PLAYSTATION;
}

/* ===== The checks ===== */

#define SECOND  1000000

static int      failed;
static unsigned now = 5 * SECOND;

static void Fail( const char *format, ... )
{
    va_list args;

    if ( failed++ < 20 ) {
        va_start( args, format );
        vprintf( format, args );
        va_end( args );
        printf( "\n    %s\n", said );
    }
}

static void Expect( const char *what, unsigned is, unsigned wanted )
{
    if ( is != wanted ) {
        Fail( "%s: buttons %04X instead of %04X", what, is, wanted );
    }
}

static int MiddleX( int place )
{
    return ( places[place].x * 2 + kinds[place].w ) * cell / 2;
}

static int MiddleY( int place )
{
    return ( places[place].y * 2 + kinds[place].h ) * cell / 2;
}

static int DoOverlap( int a, int b )
{
    if ( kinds[a].group == FACES && kinds[b].group == FACES ) {         // round ones
        double dx = places[a].x - places[b].x, dy = places[a].y - places[b].y;

        return dx * dx + dy * dy < FACE_SIDE * FACE_SIDE;
    }
    return places[a].x < places[b].x + kinds[b].w && places[b].x < places[a].x + kinds[a].w && places[a].y < places[b].y + kinds[b].h
        && places[b].y < places[a].y + kinds[a].h;
}

static const struct { const char *name; int w, h; double dpi; int edges[4]; int isTooSmall; } devices[] = {
    { "a phone of 20:9", 2400, 1080, 400, { 90, 0, 0, 0 } },
    { "the same turned round", 2400, 1080, 400, { 0, 0, 90, 0 } },
    { "a phone with round corners", 3120, 1440, 515, { 110, 20, 110, 60 } },
    { "a phone of 16:9", 1920, 1080, 420 },
    { "a cheap phone", 1600, 720, 270, { 60, 0, 0, 0 } },
    { "an old one", 1280, 720, 320 },
    { "a very small one", 854, 480, 240, { 0 }, 1 },
    { "a handheld of 4:3", 1280, 960, 400, { 0 }, 1 },
    { "a tablet of 4:3", 2048, 1536, 264 },
    { "a tablet of 16:10", 2560, 1600, 276 },
    { "a large tablet", 2960, 1848, 239 },
    { "a phone that folds, open", 2208, 1840, 374, { 0, 40, 0, 0 } },
    { "a television", 3840, 2160, 320 },
};

static void SetDevice( int i )
{
    int     strip = ( devices[i].w - devices[i].h * 4 / 3 ) / 2;
    char    text[100];

    snprintf( text, sizeof( text ), "%f,%d,%d,%d,%d", devices[i].dpi, devices[i].edges[0], devices[i].edges[1], devices[i].edges[2], devices[i].edges[3] );
    Touch_ChooseScreen( text );
    screen.w = 0;                               // so that it is a new one, whatever the last was
    Touch_SetScreen( devices[i].w, devices[i].h, devices[i].dpi, devices[i].edges );
    Touch_SetPicture( strip, 0, devices[i].h * 4 / 3, devices[i].h, strip );
    Touch_Update( 0 );
}

static void CheckPlaces( int i )
{
    const int   *edges = devices[i].edges;
    double      mm = cell / devices[i].dpi * 25.4;
    int         a, b, top, bottom;

    for ( a = 0; a < PLACES; a++ ) {
        int x = places[a].x * cell, y = places[a].y * cell;

        if ( x < edges[0] || y < edges[1] || x + kinds[a].w * cell > devices[i].w - edges[2] || y + kinds[a].h * cell > devices[i].h - edges[3] ) {
            Fail( "%s, size %d: button %d is not all on the free part", devices[i].name, touchSize, a );
        }
        for ( b = 0; b < a; b++ ) {
            if ( DoOverlap( a, b ) ) {
                Fail( "%s, size %d: buttons %d and %d lie over each other", devices[i].name, touchSize, a, b );
            }
        }
    }
    if ( !devices[i].isTooSmall && touchSize > 0 && ( FACE_SIDE * mm < 9 || PAD_SIDE * mm < 24 || SHOULDER_H * mm < 7 ) ) {
        Fail( "%s, size %d: too small, a face is %.1f mm", devices[i].name, touchSize, FACE_SIDE * mm );
    }
    Touch_ThumbRoom( &top, &bottom );
    if ( top < 0 || bottom > devices[i].h || ( touchSize < 2 && ( bottom - top ) * 160 > 200 * devices[i].dpi * 1.1 ) ) {      // Android gives away 200 dp of an edge
        Fail( "%s, size %d: the room for thumbs is %d to %d", devices[i].name, touchSize, top, bottom );
    }
    if ( touchSize == 1 ) {
        printf( "    %-28s a face %4.1f mm, the directions %4.1f, a shoulder %4.1f x %.1f, of the picture %2.0f%% covered on each side\n", devices[i].name, FACE_SIDE * mm,
                PAD_SIDE * mm, SHOULDER_W * mm, SHOULDER_H * mm,
                100.0 * Most( 0, places[L1].x * cell + SHOULDER_W * cell - screen.side ) / ( devices[i].w - 2 * screen.side ) );
    }
}

static void CheckPicture( int i )
{
    unsigned    *dots = malloc( ( cols * rows + 1 ) * sizeof( *dots ) );
    int         x, y, ends[4], outside = 0, inside = 0;

    dots[cols * rows] = 0x12345678;
    Touch_Draw( dots, BUTTON_CROSS | BUTTON_UP );
    Touch_Sides( &ends[0], &ends[1], &ends[2], &ends[3] );
    for ( y = 0; y < rows; y++ ) {
        for ( x = 0; x < cols; x++ ) {
            if ( dots[y * cols + x] >> 24 ) {
                if ( ( x >= ends[0] && x < ends[1] ) || ( x >= ends[2] && x < ends[3] ) ) {
                    inside++;
                } else {
                    outside++;
                }
            }
        }
    }
    if ( outside || !inside || dots[cols * rows] != 0x12345678 ) {
        Fail( "%s, size %d: %d cells of the picture are not in the two parts that are shown", devices[i].name, touchSize, outside );
    }
    free( dots );
}

// Presses the button that "place" stands for and lifts the finger again.
static void CheckPress( int place, unsigned wanted )
{
    char what[40];

    snprintf( what, sizeof( what ), "button %d", place );
    Touch_Finger( 7, TOUCH_DOWN, MiddleX( place ), MiddleY( place ), now );
    Expect( what, Touch_Buttons( now ), wanted );
    Touch_Finger( 7, TOUCH_UP, MiddleX( place ), MiddleY( place ), now += 10000 );
    Expect( "lifted at once: it stays for a moment", Touch_Buttons( now ), wanted );
    Expect( "and then it is gone", Touch_Buttons( now += AT_LEAST ), 0 );
}

static void AtPad( touchEvent_t what, double angle, double away )
{
    angle *= 3.14159265358979 / 180;
    Touch_Finger( 1, what, MiddleX( PAD ) + cos( angle ) * away * cell, MiddleY( PAD ) + sin( angle ) * away * cell, now += SECOND / 10 );
}

static void CheckDirections( void )
{
    static const unsigned   around[8] = { BUTTON_RIGHT, BUTTON_RIGHT | BUTTON_DOWN, BUTTON_DOWN, BUTTON_DOWN | BUTTON_LEFT, BUTTON_LEFT, BUTTON_LEFT | BUTTON_UP,
                                          BUTTON_UP, BUTTON_UP | BUTTON_RIGHT };
    unsigned                held, last = 0;
    int                     i, changes = 0;

    AtPad( TOUCH_DOWN, 0, 2 );
    Expect( "the middle of the directions", Touch_Buttons( now ), 0 );
    for ( i = 0; i < 8; i++ ) {
        AtPad( TOUCH_MOVE, i * 45, 20 );
        Touch_Buttons( now );
        Expect( "sliding round", Touch_Buttons( now += SECOND / 10 ), around[i] );
    }
    AtPad( TOUCH_MOVE, 180, 200 );
    Touch_Buttons( now );
    Expect( "a thumb that slides far away still holds it", Touch_Buttons( now += SECOND / 10 ), BUTTON_LEFT );
    for ( i = 0; i < 100; i++ ) {                                       // one that trembles between two
        AtPad( TOUCH_MOVE, 27 + ( i % 2 ? 3 : -3 ), 20 );
        held = Touch_Buttons( now );
        held = Touch_Buttons( now += SECOND / 10 );
        changes += held != last;
        last = held;
    }
    if ( changes > 2 ) {
        Fail( "a thumb on the border of two directions presses %d times", changes );
    }
    AtPad( TOUCH_MOVE, 0, 1 );
    Expect( "back in the middle", Touch_Buttons( now += SECOND / 10 ), 0 );
    AtPad( TOUCH_UP, 0, 1 );
    Touch_Buttons( now += SECOND / 10 );
}

static void CheckFingers( void )
{
    int i, x, y;

    CheckDirections();
    for ( i = PAD + 1; i < PLACES; i++ ) {
        CheckPress( i, ButtonOf( i ) );
    }
    Touch_Finger( 1, TOUCH_DOWN, MiddleX( CROSS ), MiddleY( CROSS ), now );
    Touch_Finger( 1, TOUCH_UP, MiddleX( CROSS ), MiddleY( CROSS ), now );
    Expect( "a tap between two looks", Touch_Buttons( now ), BUTTON_CROSS );
    Touch_Buttons( now += SECOND );
    // several at once
    AtPad( TOUCH_DOWN, 90, 20 );
    Touch_Finger( 2, TOUCH_DOWN, MiddleX( CROSS ), MiddleY( CROSS ), now );
    Touch_Finger( 3, TOUCH_DOWN, MiddleX( R1 ), MiddleY( R1 ), now );
    Expect( "three fingers", Touch_Buttons( now += SECOND ), BUTTON_DOWN | BUTTON_CROSS | BUTTON_R1 );
    Touch_Finger( 2, TOUCH_MOVE, MiddleX( CIRCLE ), MiddleY( CIRCLE ), now );
    Touch_Buttons( now );
    Expect( "one slides from cross to circle", Touch_Buttons( now += SECOND ), BUTTON_DOWN | BUTTON_CIRCLE | BUTTON_R1 );
    Touch_Finger( 2, TOUCH_MOVE, MiddleX( START ), MiddleY( START ), now );
    Touch_Buttons( now );
    Expect( "but not from the faces to START", Touch_Buttons( now += SECOND ) & BUTTON_START, 0 );
    Touch_LetGo();
    Expect( "the game is not seen any more", Touch_Buttons( now += SECOND ), 0 );
    Touch_Finger( 3, TOUCH_UP, MiddleX( R1 ), MiddleY( R1 ), now );
    Expect( "a finger that nobody knows is lifted", Touch_Buttons( now += SECOND ), 0 );
    // beside them
    Touch_Finger( 4, TOUCH_DOWN, screen.w / 2, screen.h / 2, now );
    for ( i = 0; i < PLACES; i++ ) {
        Touch_Finger( 4, TOUCH_MOVE, MiddleX( i ), MiddleY( i ), now += SECOND / 10 );
        Expect( "a finger that came down on the picture", Touch_Buttons( now ), 0 );
    }
    Touch_Finger( 4, TOUCH_UP, MiddleX( CROSS ), MiddleY( CROSS ), now );
    // eleven fingers and more
    for ( i = 0; i < 14; i++ ) {
        Touch_Finger( 20 + i, TOUCH_DOWN, MiddleX( SQUARE ), MiddleY( SQUARE ), now );
    }
    Expect( "a whole class", Touch_Buttons( now += SECOND ), BUTTON_SQUARE );
    for ( i = 0; i < 14; i++ ) {
        Touch_Finger( 20 + i, TOUCH_UP, MiddleX( SQUARE ), MiddleY( SQUARE ), now );
    }
    Touch_Buttons( now );
    Expect( "and none of it left", Touch_Buttons( now += SECOND ), 0 );
    // a tap is for the port's menus only
    x = screen.picture[0] + screen.picture[2] / 2;
    y = screen.picture[1] + screen.picture[3] / 4;
    for ( setMenuOpen = 0; setMenuOpen < 2; setMenuOpen++ ) {
        Touch_Finger( 5, TOUCH_DOWN, x, y, now );
        Touch_Finger( 5, TOUCH_UP, x, y, now += SECOND / 10 );
        if ( Touch_TakeTap( &i, &y ) != setMenuOpen || ( setMenuOpen && ( abs( i - 160 ) > 1 || abs( y - 60 ) > 1 ) ) ) {
            Fail( "a tap with %s menu: %d,%d", setMenuOpen ? "the" : "no", i, y );
        }
        y = screen.picture[1] + screen.picture[3] / 4;
    }
    setMenuOpen = 0;
}

// Any fingers, anywhere, in any order: at the end nothing may be held.
static void CheckAny( void )
{
    int i;

    for ( i = 0; i < 200000; i++ ) {
        Touch_Finger( rand() % 13, rand() % 3, rand() % ( screen.w + 200 ) - 100, rand() % ( screen.h + 200 ) - 100, now += rand() % 30000 );
        Touch_Buttons( now );
    }
    for ( i = 0; i < 13; i++ ) {
        Touch_Finger( i, TOUCH_UP, 0, 0, now );
    }
    Touch_Buttons( now );
    Expect( "after any fingers", Touch_Buttons( now += SECOND ), 0 );
}

static void CheckModes( void )
{
    static const struct { int mode, others, is; } cases[] = {
        { TOUCH_ALONE, 0, 1 }, { TOUCH_ALONE, 1, 0 }, { TOUCH_ALWAYS, 0, 1 }, { TOUCH_ALWAYS, 1, 1 }, { TOUCH_NEVER, 0, 0 }, { TOUCH_NEVER, 1, 0 }
    };
    int i;

    for ( i = 0; i < 6; i++ ) {
        touchMode = cases[i].mode;
        if ( Touch_Update( cases[i].others ) != cases[i].is ) {
            Fail( "setting %d, %d others: shown is not %d", cases[i].mode, cases[i].others, cases[i].is );
        }
        if ( !cases[i].is ) {
            Touch_Finger( 1, TOUCH_DOWN, MiddleX( CROSS ), MiddleY( CROSS ), now );
            Expect( "buttons that are not there", Touch_Buttons( now += SECOND ), 0 );
            Touch_Finger( 1, TOUCH_UP, MiddleX( CROSS ), MiddleY( CROSS ), now );
        }
    }
    touchMode = TOUCH_ALONE;
    Touch_Update( 0 );
    Touch_Finger( 1, TOUCH_DOWN, MiddleX( CROSS ), MiddleY( CROSS ), now );
    Touch_Update( 1 );
    Expect( "a controller comes while a finger holds one", Touch_Buttons( now += SECOND ), 0 );
    Touch_Update( 0 );
    Expect( "and goes again", Touch_Buttons( now += SECOND ), 0 );
}

int main( void )
{
    int i;

    for ( i = 0; i < sizeof( devices ) / sizeof( devices[0] ); i++ ) {
        for ( touchSize = 0; touchSize < 3; touchSize++ ) {
            SetDevice( i );
            CheckPlaces( i );
            CheckPicture( i );
            CheckFingers();
        }
        touchSize = 1;
    }
    SetDevice( 0 );
    CheckAny();
    CheckModes();
    // a player who has given the quick save no button
    quickSaveButtons[0] = 0;
    SetDevice( 0 );
    Touch_Finger( 1, TOUCH_DOWN, MiddleX( SAVE ), MiddleY( SAVE ), now );
    Expect( "no button for the quick save", Touch_Buttons( now += SECOND ), 0 );
    printf( failed ? "%d checks fail\n" : "all right\n", failed );
    return failed != 0;
}
