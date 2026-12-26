// touch.c -- buttons on the screen of a phone or a tablet, for who has no controller: where they are, what the fingers do, and their picture
//
// Everything here is counted in cells of about half a millimetre, a whole number of the screen's dots each. So the buttons are as large on a small
// screen as on a large one, and look like the port's other symbols (buttonart.c). window.c tells what screen there is and what the fingers do, takes
// the buttons from here, and lays the picture over the game's.
//
// Where they are: the directions under the left thumb and the four faces under the right one, in the black sides of a 4:3 picture when these are wide
// enough, but clear of the camera and the round corners. Above them L1 and L2, R1 and R2, beside each other, below them SELECT and START. At the top
// the port's own: the settings on the left, the speed and the quick save on the right. When the screen is too low for all of that, everything is smaller.
//
// What the fingers do: a finger belongs to the group of buttons it came down on until it is lifted. Within the group it can slide from one to the
// next: from direction to direction and between the shoulders. One that came down beside the buttons never presses any, wherever it goes. In the port's
// own menus a short tap picks a line, and that is all that such a finger can do.
//
// When they are there: the setting "Touch buttons". By itself: while no controller is connected and no keyboard is used (window.c knows).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "port.h"
#include "touch.h"

int                 touchMode, touchSize = 1, touchGlass = 1;           // the settings (settings.c)

/* ===== The screen ===== */

#define CELLS_PER_MM    2
#define USUAL_DPI       400
#define LEAST_CELL      1

static struct {
    int     w, h;                               // dots
    double  dpi;
    int     left, top, right, bottom;           // dots that the camera or a round corner takes
    int     side;                               // the black strip on each side of the picture
    int     picture[4];                         // where 320 x 240 of the port's menus are: x, y, w, h
} screen;

static int          byOption;                   // --touch-screen: buttons on a computer, for tests
static double       optionDpi;
static int          optionEdges[4];

int Touch_ChooseScreen( const char *text )
{
    int count = sscanf( text, "%lf,%d,%d,%d,%d", &optionDpi, &optionEdges[0], &optionEdges[1], &optionEdges[2], &optionEdges[3] );

    byOption = ( count == 1 || count == 5 ) && optionDpi >= 40 && optionDpi <= 2000;
    return byOption;
}

int Touch_IsPossible( void )
{
    return byOption || Port_OnAndroid();
}

/* ===== The buttons ===== */

#define PAD_SIDE        56                      // cells
#define PAD_REST        8                       // from the middle: no direction yet
#define PAD_STAYS       6                       // but one that is held stays till here
#define FACE_SIDE       22
#define FACE_AWAY       17                      // from the middle of the four to the middle of each
#define SHOULDER_W      28
#define SHOULDER_H      16
#define MIDDLE_W        48                      // room for the word SELECT
#define SMALL_W         22
#define SMALL_H         11
#define GAP             5
#define EDGE            4                       // to the rim of the screen
#define SLOP            6                       // so far beside a button a finger still means it
#define COLUMN_W        ( 2 * SHOULDER_W + 2 )  // the widest of a side
#define COLUMN_H        ( EDGE + SMALL_H + GAP + SHOULDER_H + GAP + PAD_SIDE + GAP + SMALL_H + EDGE )

typedef enum { NO_GROUP, DIRECTIONS, FACES, LEFT_SHOULDERS, RIGHT_SHOULDERS, ALONE } group_t;       // ALONE: no other to slide to

enum { PAD, TRIANGLE, CIRCLE, CROSS, SQUARE, L1, L2, R1, R2, SELECT, START, SETTINGS, SPEED, SAVE, PLACES };

static const struct {
    group_t     group;
    int         w, h;
    unsigned    button;
    int         symbol;                         // SYMBOL_ of port.h, or -1
} kinds[PLACES] = {
    [PAD] = { DIRECTIONS, PAD_SIDE, PAD_SIDE, 0, -1 },
    [TRIANGLE] = { FACES, FACE_SIDE, FACE_SIDE, BUTTON_TRIANGLE, SYMBOL_TRIANGLE },
    [CIRCLE] = { FACES, FACE_SIDE, FACE_SIDE, BUTTON_CIRCLE, SYMBOL_CIRCLE },
    [CROSS] = { FACES, FACE_SIDE, FACE_SIDE, BUTTON_CROSS, SYMBOL_CROSS },
    [SQUARE] = { FACES, FACE_SIDE, FACE_SIDE, BUTTON_SQUARE, SYMBOL_SQUARE },
    [L1] = { LEFT_SHOULDERS, SHOULDER_W, SHOULDER_H, BUTTON_L1, SYMBOL_L1 },
    [L2] = { LEFT_SHOULDERS, SHOULDER_W, SHOULDER_H, BUTTON_L2, SYMBOL_L2 },
    [R1] = { RIGHT_SHOULDERS, SHOULDER_W, SHOULDER_H, BUTTON_R1, SYMBOL_R1 },
    [R2] = { RIGHT_SHOULDERS, SHOULDER_W, SHOULDER_H, BUTTON_R2, SYMBOL_R2 },
    [SELECT] = { ALONE, MIDDLE_W, SMALL_H, BUTTON_SELECT, SYMBOL_SELECT },
    [START] = { ALONE, MIDDLE_W, SMALL_H, BUTTON_START, SYMBOL_START },
    [SETTINGS] = { ALONE, SMALL_W, SMALL_H, BOTH_STICKS, -1 },
    [SPEED] = { ALONE, SMALL_W, SMALL_H, BUTTON_SPEED, -1 },
    [SAVE] = { ALONE, SMALL_W, SMALL_H, 0, -1 },                // the player has chosen its button, see ButtonOf
};

static struct { int x, y; }     places[PLACES]; // the upper left corners, in cells
static int                      cell;           // dots; 0: there is no layout
static int                      cols, rows;     // of the screen, in cells

static unsigned FirstOf( const int numbers[2] )
{
    return Input_ButtonOf( numbers[0] ? numbers[0] : numbers[1] );
}

// 0: the player has given it no button, and then it is not there.
static unsigned ButtonOf( int place )
{
    return place == SAVE ? FirstOf( quickSaveButtons ) : kinds[place].button;
}

static int IsThere( int place )
{
    return place == PAD || ButtonOf( place );
}

static void Put( int place, int centreX, int y )
{
    places[place].x = centreX - kinds[place].w / 2;
    places[place].y = y;
}

static int Cells( int dots )
{
    return ( dots + cell - 1 ) / cell;
}

static int Least( int a, int b )
{
    return a < b ? a : b;
}

static int Most( int a, int b )
{
    return a > b ? a : b;
}

// For tests, and for who sees the buttons at a strange place: their middles, in dots.
static void LogPlaces( void )
{
    static const char *const    names[PLACES] = { "pad", "triangle", "circle", "cross", "square", "l1", "l2", "r1", "r2", "select", "start", "settings",
                                                  "speed", "save" };
    char                        line[300];
    int                         i, at = 0;

    for ( i = 0; i < PLACES; i++ ) {
        at += snprintf( line + at, sizeof( line ) - at, " %s %d,%d", names[i], ( places[i].x * 2 + kinds[i].w ) * cell / 2, ( places[i].y * 2 + kinds[i].h ) * cell / 2 );
    }
    Log_Print( LOG_PAD, "touch: %dx%d, cells of %d:%s", screen.w, screen.h, cell, line );
}

static void PlaceAll( void )
{
    static const double sizes[] = { 0.85, 1, 1.2 };
    double              dpi = byOption ? optionDpi : screen.dpi > 0 ? screen.dpi : USUAL_DPI;
    int                 leftEdge, rightEdge, side, left, right, y, middle, lift;

    cell = dpi / 25.4 / CELLS_PER_MM * sizes[touchSize] + 0.5;
    for ( cell = Most( cell, LEAST_CELL ); cell > LEAST_CELL; cell-- ) {
        if ( screen.h - screen.top - screen.bottom >= COLUMN_H * cell && screen.w - screen.left - screen.right >= 2 * ( COLUMN_W + 2 * EDGE ) * cell ) {
            break;
        }
    }
    cols = screen.w / cell;
    rows = screen.h / cell;
    leftEdge = Cells( screen.left ) + EDGE + COLUMN_W / 2;
    rightEdge = cols - Cells( screen.right ) - EDGE - COLUMN_W / 2;
    side = screen.side / cell / 2;                              // the middle of a black strip
    left = Most( leftEdge, side );
    right = Least( rightEdge, cols - side );
    lift = ( rows - 75 * CELLS_PER_MM ) / 4;                    // a tablet is held higher up
    lift = lift < 0 ? 0 : Least( lift, 25 * CELLS_PER_MM );

    y = rows - Cells( screen.bottom ) - EDGE - SMALL_H - lift;
    Put( SELECT, left, y );
    Put( START, right, y );
    y -= GAP + PAD_SIDE;
    Put( PAD, left, y );
    middle = y + PAD_SIDE / 2 - FACE_SIDE / 2;
    Put( TRIANGLE, right, middle - FACE_AWAY );
    Put( CROSS, right, middle + FACE_AWAY );
    Put( SQUARE, right - FACE_AWAY, middle );
    Put( CIRCLE, right + FACE_AWAY, middle );
    y -= GAP + SHOULDER_H;
    Put( L2, left - SHOULDER_W / 2 - 1, y );                    // as on a controller the second ones are further out
    Put( L1, left + SHOULDER_W / 2 + 1, y );
    Put( R1, right - SHOULDER_W / 2 - 1, y );
    Put( R2, right + SHOULDER_W / 2 + 1, y );
    y = Cells( screen.top ) + EDGE;
    Put( SETTINGS, left, y );
    Put( SPEED, right - SMALL_W / 2 - 2, y );
    Put( SAVE, right + SMALL_W / 2 + 2, y );
    LogPlaces();
}

/* ===== The fingers ===== */

#define FINGERS         10
#define AT_LEAST        50000                   // microseconds: a battle looks at the buttons every second or third blank, and is to see each press
#define TAP_AT_MOST     700000
#define TAP_MOVES       ( 4 * CELLS_PER_MM )

static struct {
    int         isDown;
    long long   id;
    group_t     group;
    int         place;                          // the button under it
    unsigned    directions;
    int         x, y;                           // where it came down, for a tap
    unsigned    downAt;
    int         hasMoved;
} fingers[FINGERS];

static unsigned     lastUntil[32];              // for each button: held till then at least
static unsigned     lingering;                  // the ones for which that has not come yet
static unsigned     pressed;                    // since the last look, by a finger that may be gone again
static int          isShown;
static int          mayTap;                     // no controller plays: a finger on the port's menus counts
static int          hasChanged = 1;
static int          tapped;                     // for the game's thread: 1 << 31 | x << 16 | y of the menus' 320 x 240

static double DistanceTo( int place, double x, double y )
{
    double  w = kinds[place].w, h = kinds[place].h, dx, dy;

    x -= places[place].x + w / 2;
    y -= places[place].y + h / 2;
    if ( place == PAD || kinds[place].group == FACES ) {
        return sqrt( x * x + y * y ) - w / 2;
    }
    dx = fabs( x ) - w / 2;
    dy = fabs( y ) - h / 2;
    dx = dx > 0 ? dx : 0;
    dy = dy > 0 ? dy : 0;
    return sqrt( dx * dx + dy * dy );
}

// The nearest button of a group, or of all; -1: the finger is beside them.
static int FindPlace( group_t group, double x, double y )
{
    double  best = SLOP, distance;
    int     found = -1, i;

    for ( i = 0; i < PLACES; i++ ) {
        if ( IsThere( i ) && ( group == NO_GROUP || kinds[i].group == group ) ) {
            distance = DistanceTo( i, x, y );
            if ( distance < best ) {
                best = distance;
                found = i;
            }
        }
    }
    return found;
}

// Eight directions. The straight ones have more room (54 degrees) than the slanting ones (36), for most of the game's menus know only those; and the one
// that is held keeps a little of its neighbours', or a thumb on the border would press again and again.
static unsigned DirectionsAt( double x, double y, unsigned held )
{
    static const unsigned   around[8] = {
        BUTTON_RIGHT, BUTTON_RIGHT | BUTTON_DOWN, BUTTON_DOWN, BUTTON_DOWN | BUTTON_LEFT,
        BUTTON_LEFT, BUTTON_LEFT | BUTTON_UP, BUTTON_UP, BUTTON_UP | BUTTON_RIGHT
    };
    double                  away, angle, off;
    int                     i;

    x -= places[PAD].x + PAD_SIDE / 2;
    y -= places[PAD].y + PAD_SIDE / 2;
    away = sqrt( x * x + y * y );
    if ( away < ( held ? PAD_STAYS : PAD_REST ) ) {
        return 0;
    }
    angle = atan2( y, x ) * 180 / 3.14159265358979;
    for ( i = 0; i < 8; i++ ) {
        off = fabs( remainder( angle - i * 45, 360 ) );
        if ( around[i] == held && off < ( i % 2 ? 18 : 27 ) + 5 ) {
            return held;
        }
    }
    for ( i = 0; i < 7; i++ ) {
        if ( fabs( remainder( angle - i * 45, 360 ) ) <= ( i % 2 ? 18 : 27 ) ) {
            break;
        }
    }
    return around[i];
}

static void Follow( int i, double x, double y )
{
    int place;

    if ( fingers[i].group == DIRECTIONS ) {
        fingers[i].directions = DirectionsAt( x, y, fingers[i].directions );
    } else if ( fingers[i].group != NO_GROUP && fingers[i].group != ALONE ) {
        place = FindPlace( fingers[i].group, x, y );
        fingers[i].place = place >= 0 ? place : fingers[i].place;       // a thumb that has slipped off still holds it
    }
}

static unsigned HeldBy( int i )
{
    return fingers[i].group == NO_GROUP ? 0 : fingers[i].group == DIRECTIONS ? fingers[i].directions : ButtonOf( fingers[i].place );
}

static int FindFinger( long long id )
{
    int i;

    for ( i = 0; i < FINGERS && !( fingers[i].isDown && fingers[i].id == id ); i++ ) {
    }
    return i;
}

static void Tap( int x, int y )
{
    const int   *at = screen.picture;
    int         menuX, menuY;

    if ( !setMenuOpen || !at[2] || !at[3] || x < at[0] || y < at[1] ) {
        return;
    }
    menuX = ( x - at[0] ) * 320 / at[2];
    menuY = ( y - at[1] ) * 240 / at[3];
    if ( menuX < 320 && menuY < 240 ) {
        __atomic_store_n( &tapped, 1 << 30 | menuX << 12 | menuY, __ATOMIC_SEQ_CST );
    }
}

int Touch_TakeTap( int *x, int *y )
{
    int tap = __atomic_exchange_n( &tapped, 0, __ATOMIC_SEQ_CST );

    *x = tap >> 12 & 0xFFF;
    *y = tap & 0xFFF;
    return tap != 0;
}

void Touch_Finger( long long id, touchEvent_t what, int x, int y, unsigned now )
{
    int     i = FindFinger( id );
    double  cellX, cellY;

    if ( !cell ) {
        return;
    }
    cellX = (double)x / cell;
    cellY = (double)y / cell;
    if ( what == TOUCH_DOWN ) {
        for ( i = 0; i < FINGERS && fingers[i].isDown; i++ ) {
        }
        if ( i == FINGERS ) {
            return;
        }
        memset( &fingers[i], 0, sizeof( fingers[i] ) );
        fingers[i].isDown = 1;
        fingers[i].id = id;
        fingers[i].x = x;
        fingers[i].y = y;
        fingers[i].downAt = now;
        fingers[i].place = isShown ? FindPlace( NO_GROUP, cellX, cellY ) : -1;
        fingers[i].group = fingers[i].place >= 0 ? kinds[fingers[i].place].group : NO_GROUP;
        Follow( i, cellX, cellY );
        pressed |= HeldBy( i );
    } else if ( i < FINGERS ) {
        fingers[i].hasMoved |= abs( x - fingers[i].x ) > TAP_MOVES * cell || abs( y - fingers[i].y ) > TAP_MOVES * cell;
        if ( what == TOUCH_MOVE ) {
            Follow( i, cellX, cellY );
        } else {
            fingers[i].isDown = 0;
            if ( fingers[i].group == NO_GROUP && !fingers[i].hasMoved && mayTap && now - fingers[i].downAt < TAP_AT_MOST ) {
                Tap( x, y );
            }
        }
    }
}

void Touch_LetGo( void )
{
    memset( fingers, 0, sizeof( fingers ) );
    lingering = pressed = 0;
}

unsigned Touch_Buttons( unsigned now )
{
    static unsigned last;
    unsigned        held = pressed;
    int             i;

    pressed = 0;
    for ( i = 0; i < FINGERS; i++ ) {
        held |= fingers[i].isDown ? HeldBy( i ) : 0;
    }
    for ( i = 0; i < 32; i++ ) {
        if ( held & ~last & 1u << i ) {
            lastUntil[i] = now + AT_LEAST;
            lingering |= 1u << i;
        } else if ( lingering & 1u << i && (int)( now - lastUntil[i] ) >= 0 ) {
            lingering &= ~( 1u << i );
        }
    }
    held |= lingering;
    hasChanged |= held != last;
    last = held;
    return held;
}

/* ===== What window.c tells ===== */

void Touch_SetScreen( int w, int h, double dpi, const int edges[4] )
{
    static int      lastSize = -1, lastButtons;
    const int       *e = byOption ? optionEdges : edges;
    int             buttons = !FirstOf( quickSaveButtons );

    if ( w == screen.w && h == screen.h && dpi == screen.dpi && e[0] == screen.left && e[1] == screen.top && e[2] == screen.right && e[3] == screen.bottom
         && touchSize == lastSize && buttons == lastButtons ) {
        return;
    }
    lastSize = touchSize;
    lastButtons = buttons;
    screen.w = w;
    screen.h = h;
    screen.dpi = dpi;
    screen.left = e[0];
    screen.top = e[1];
    screen.right = e[2];
    screen.bottom = e[3];
    PlaceAll();
    hasChanged = 1;
}

void Touch_SetPicture( int x, int y, int w, int h, int side )
{
    screen.picture[0] = x;
    screen.picture[1] = y;
    screen.picture[2] = w;
    screen.picture[3] = h;
    if ( side != screen.side ) {
        screen.side = side;
        if ( cell ) {
            PlaceAll();
        }
        hasChanged = 1;
    }
}

int Touch_Update( int othersPlay )
{
    int is = Touch_IsPossible() && ( touchMode == TOUCH_ALWAYS || ( touchMode == TOUCH_ALONE && !othersPlay ) );

    mayTap = Touch_IsPossible() && !othersPlay;
    if ( is != isShown ) {
        isShown = is;
        hasChanged = 1;
        Touch_LetGo();
        Log_Print( LOG_PAD, "touch buttons: %s", is ? "shown" : "not shown" );
    }
    return is;
}

int Touch_IsShown( void )
{
    return isShown && cell;
}

int Touch_HasChanged( void )
{
    static int  lastGlass, lastSet;
    int         is = hasChanged || touchGlass != lastGlass || Buttons_Set() != lastSet;

    lastGlass = touchGlass;
    lastSet = Buttons_Set();
    hasChanged = 0;
    return is;
}

int Touch_Grid( int *w, int *h )
{
    *w = cols;
    *h = rows;
    return cell;
}

// The part of the screen's height, in dots, where a thumb lies near the rim: no gesture of the system is to begin there.
void Touch_ThumbRoom( int *top, int *bottom )
{
    *top = isShown ? ( places[PAD].y - EDGE ) * cell : 0;
    *bottom = isShown ? ( places[PAD].y + PAD_SIDE + EDGE ) * cell : 0;
}

/* ===== The picture ===== */

// 0xAARRGGBB. The bodies let the game through, by the setting; what is on them less, or nobody could read it.
static const struct { unsigned char body, ink; } glasses[] = { { 235, 255 }, { 150, 215 }, { 80, 150 } };

static unsigned     *grid;                      // cols x rows

static void PutCell( int x, int y, unsigned colour, int alpha )
{
    if ( x >= 0 && y >= 0 && x < cols && y < rows ) {
        grid[y * cols + x] = (unsigned)alpha << 24 | colour;
    }
}

static int IsInside( int x, int y, int w, int h, int round )
{
    double dx = x + 0.5 < round ? round - x - 0.5 : x + 0.5 > w - round ? x + 0.5 - w + round : 0;
    double dy = y + 0.5 < round ? round - y - 0.5 : y + 0.5 > h - round ? y + 0.5 - h + round : 0;

    return x >= 0 && y >= 0 && x < w && y < h && dx * dx + dy * dy <= round * round;
}

// Which sign of buttonart.c's shading a cell of a round-cornered shape has: light from the upper left. 0: it is outside.
static char SignOf( int (*isIn)( int x, int y ), int x, int y )
{
    if ( !isIn( x, y ) ) {
        return 0;
    }
    if ( !isIn( x + 1, y ) || !isIn( x, y + 1 ) ) {
        return !isIn( x - 1, y ) || !isIn( x, y - 1 ) ? 'l' : 'k';
    }
    if ( !isIn( x - 1, y ) || !isIn( x, y - 1 ) ) {
        return 'r';
    }
    if ( !isIn( x + 2, y ) || !isIn( x, y + 2 ) ) {
        return 'd';
    }
    return !isIn( x - 2, y ) || !isIn( x, y - 2 ) ? 'l' : 'b';
}

static struct { int w, h, round; } shape;       // for the next two

static int InShape( int x, int y )
{
    return IsInside( x, y, shape.w, shape.h, shape.round );
}

// The four directions are one shape, a cross with round ends.
#define ARM             20                      // how wide
#define ARM_ROUND       4

static int InPad( int x, int y )
{
    int from = ( PAD_SIDE - ARM ) / 2;

    return IsInside( x - from, y, ARM, PAD_SIDE, ARM_ROUND ) || IsInside( x, y - from, PAD_SIDE, ARM, ARM_ROUND );
}

static void DrawBody( int place, int (*isIn)( int x, int y ), int (*isLit)( int x, int y ) )
{
    int x, y, w = kinds[place].w, h = kinds[place].h;

    for ( y = 0; y < h; y++ ) {
        for ( x = 0; x < w; x++ ) {
            char    sign = SignOf( isIn, x, y );
            int     lit = sign && isLit( x, y );

            if ( sign ) {
                PutCell( places[place].x + x, places[place].y + y, ButtonArt_Rgb( lit && sign != 'k' ? 'w' : sign ),
                         lit ? glasses[touchGlass].ink : glasses[touchGlass].body );
            }
        }
    }
}

static int Always( int x, int y )
{
    return 1;
}

static int Never( int x, int y )
{
    return 0;
}

// What is on a button: cells that are full, with a shade under them, a cell further right and down.
#define INK_W           48
#define INK_H           12

typedef struct {
    int     w, h;
    char    isFull[INK_H][INK_W];
} ink_t;

static void DrawInk( const ink_t *ink, int x, int y, unsigned colour, int isLit )
{
    int i, j, shade;

    for ( shade = !isLit; shade >= 0; shade-- ) {
        for ( j = 0; j < ink->h; j++ ) {
            for ( i = 0; i < ink->w; i++ ) {
                if ( ink->isFull[j][i] ) {
                    PutCell( x + i + shade, y + j + shade, shade || isLit ? ButtonArt_Rgb( 'k' ) : colour, glasses[touchGlass].ink );
                }
            }
        }
    }
}

static void InkOfRows( ink_t *ink, const char *const *art, int h )
{
    int i, j;

    ink->w = strlen( art[0] );
    ink->h = h;
    for ( j = 0; j < h; j++ ) {
        for ( i = 0; i < ink->w; i++ ) {
            ink->isFull[j][i] = art[j][i] == '#';
        }
    }
}

static void InkOfText( ink_t *ink, const char *text )
{
    int i, j;

    ink->w = Least( ButtonArt_TextWidth( text ), INK_W );
    ink->h = ART_LETTER_H;
    for ( j = 0; j < ink->h; j++ ) {
        for ( i = 0; i < ink->w; i++ ) {
            ink->isFull[j][i] = ButtonArt_HasInk( text, i, j );
        }
    }
}

#define MARK_SIDE       12

static const char *const marks[4][MARK_SIDE] = {                // in the order of SYMBOL_FACES
    { ".....##.....", ".....##.....", "....####....", "....#..#....", "...##..##...", "...#....#...", "..##....##..", "..#......#..", ".##......##.",
      ".#........#.", "############", "############" },
    { "....####....", "..########..", ".###....###.", ".##......##.", "##........##", "##........##", "##........##", "##........##", ".##......##.",
      ".###....###.", "..########..", "....####...." },
    { "##........##", "###......###", ".###....###.", "..###..###..", "...######...", "....####....", "....####....", "...######...", "..###..###..",
      ".###....###.", "###......###", "##........##" },
    { "............", ".##########.", ".##########.", ".##......##.", ".##......##.", ".##......##.", ".##......##.", ".##......##.", ".##......##.",
      ".##########.", ".##########.", "............" },
};
static const unsigned markColours[4] = { 0x60D850, 0xF85048, 0x6098F8, 0xF088C8 };      // as on the first controllers

#define ICON_H          9

static const char *const icons[3][ICON_H] = {                   // SETTINGS, SPEED, SAVE
    { "...###...", ".#.###.#.", "..#####..", "####.####", "###...###", "####.####", "..#####..", ".#.###.#.", "...###..." },
    { ".............", "##....##.....", "####..####...", "######.######", "#############", "######.######", "####..####...", "##....##.....", "............." },
    { "########.", "#.#..#.##", "#.#..#..#", "#.####..#", "#.......#", "#.#####.#", "#.#...#.#", "#.#...#.#", "#########" },
};

static void DrawButton( int place, unsigned held )
{
    int         symbol = kinds[place].symbol, set = Buttons_Set(), isLit;
    unsigned    button = ButtonOf( place ), colour = ButtonArt_Rgb( 'W' );
    char        sign;
    const char  *text;
    ink_t       ink;

    isLit = ( held & button ) == button;
    if ( place != SETTINGS && ( held & BOTH_STICKS ) == BOTH_STICKS && button & BOTH_STICKS ) {
        isLit = 0;                              // the sticks are its two buttons, and the quick save may have one of them
    }
    set = set == SYMBOLS_KEYBOARD ? SYMBOLS_PLAYSTATION : set;
    if ( symbol < 0 ) {
        InkOfRows( &ink, icons[place - SETTINGS], ICON_H );
    } else if ( kinds[place].group == FACES && ( set == SYMBOLS_PLAYSTATION || set == SYMBOLS_PS5 ) ) {
        InkOfRows( &ink, marks[symbol - SYMBOL_FACES], MARK_SIDE );
        colour = set == SYMBOLS_PS5 ? colour : markColours[symbol - SYMBOL_FACES];
    } else {
        text = ButtonArt_Name( set, symbol, &sign );
        InkOfText( &ink, text );
        colour = ButtonArt_Rgb( sign );
    }
    shape.w = kinds[place].w;
    shape.h = kinds[place].h;
    shape.round = kinds[place].group == FACES ? FACE_SIDE / 2 : kinds[place].group == ALONE ? SMALL_H / 2 : 4;
    DrawBody( place, InShape, isLit ? Always : Never );
    DrawInk( &ink, places[place].x + ( shape.w - ink.w ) / 2, places[place].y + ( shape.h - ink.h ) / 2, colour, isLit );
}

static unsigned litDirections;                  // for the next one

// The arm of a direction that is held, but not the middle.
static int IsLitArm( int x, int y )
{
    int from = ( PAD_SIDE - ARM ) / 2, to = from + ARM;

    return ( y < from && litDirections & BUTTON_UP ) || ( y >= to && litDirections & BUTTON_DOWN )
        || ( x < from && litDirections & BUTTON_LEFT ) || ( x >= to && litDirections & BUTTON_RIGHT );
}

#define ARROW           6                       // cells from its top to its foot

static void DrawArrows( unsigned held )
{
    static const struct { unsigned button; int x, y; } ways[4] = { { BUTTON_UP, 0, -1 }, { BUTTON_DOWN, 0, 1 }, { BUTTON_LEFT, -1, 0 }, { BUTTON_RIGHT, 1, 0 } };
    int     i, j, k;
    ink_t   ink;

    for ( i = 0; i < 4; i++ ) {
        int isUpright = ways[i].y != 0, away = PAD_SIDE / 2 - 5 - ARROW;       // of its foot from the middle

        memset( &ink, 0, sizeof( ink ) );
        ink.w = isUpright ? 2 * ARROW : ARROW;
        ink.h = isUpright ? ARROW : 2 * ARROW;
        for ( j = 0; j < ARROW; j++ ) {
            for ( k = ARROW - 1 - j; k <= ARROW + j; k++ ) {
                int along = ways[i].x + ways[i].y < 0 ? j : ARROW - 1 - j;

                ink.isFull[isUpright ? along : k][isUpright ? k : along] = 1;
            }
        }
        DrawInk( &ink, places[PAD].x + PAD_SIDE / 2 + ( ways[i].x < 0 ? -away - ARROW : ways[i].x > 0 ? away : -ARROW ),
                 places[PAD].y + PAD_SIDE / 2 + ( ways[i].y < 0 ? -away - ARROW : ways[i].y > 0 ? away : -ARROW ), ButtonArt_Rgb( 'W' ),
                 ( held & ways[i].button ) != 0 );
    }
}

void Touch_Draw( unsigned *to, unsigned held )
{
    int i;

    grid = to;
    memset( grid, 0, cols * rows * sizeof( *grid ) );
    litDirections = held;
    DrawBody( PAD, InPad, IsLitArm );
    DrawArrows( held );
    for ( i = PAD + 1; i < PLACES; i++ ) {
        if ( IsThere( i ) ) {
            DrawButton( i, held );
        }
    }
}

// The two parts of the grid that have something in them: from column "left" to "leftEnd" and from "right" to the end.
void Touch_Sides( int *left, int *leftEnd, int *right, int *rightEnd )
{
    *left = Most( places[L2].x, 0 );
    *leftEnd = Least( places[L1].x + SHOULDER_W + 1, cols );
    *right = Most( places[R1].x, 0 );
    *rightEnd = Least( places[R2].x + SHOULDER_W + 1, cols );
}
