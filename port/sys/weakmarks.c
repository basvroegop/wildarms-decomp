// weakmarks.c -- the small marks of the seven elements, drawn for the port: what an enemy is weak against (hpbars.c)
//
// The game has no pictures of the elements: its rings and runes differ by colour or not at all. So these are our own, and each is another
// shape, for those who cannot tell the colours apart: a mountain, a drop, a flame, three lines that curl, a zigzag, a star with four rays, a
// crescent. They are light, on a round dark plate, so they stand out from a light ground and from a dark one.
//
// At the console's own resolution a mark has 11 x 11 dots, and there every dot counts: those are drawn by hand, below. The finer ones are
// worked out from the same shapes as lines and circles, with soft edges, as large as the resolution wants them.
#include <math.h>
#include <string.h>
#include "port.h"
#include "weakmarks.h"
#include "../include/state.h"

#define FINEST          4                       // the largest resolution
#define FINEST_SIDE     ( MARK_SIDE * FINEST )
#define PLATE           0x101018                // as the edge of a bar
#define PARTS           4                       // a dot of a finer one is looked at in so many places across and down

static const unsigned colours[MARKS][2] = {     // bright, and its shade
    { 0xD898FF, 0xA058E0 },                     // evil
    { 0xFFFFE8, 0xF8E078 },                     // holy
    { 0xFFE838, 0xE8A810 },                     // thunder
    { 0xA0F8C0, 0x50C888 },                     // wind
    { 0xFF7030, 0xFFD850 },                     // fire: and its heart
    { 0x78C8FF, 0x3890F0 },                     // water
    { 0xE0A868, 0xA87038 },                     // earth
    { 0xFFFFFF, 0xB0B0C0 },                     // "?"
};

/* ===== Dot for dot ===== */

static const char *const small[MARKS][MARK_SIDE] = {
    { "...kkkkk...",
      ".kkkkAAkkk.",
      ".kkAAakkkk.",
      "kkAAakkkkkk",
      "kkAAakkkkkk",
      "kkAAakkkkkk",
      "kkAAAakkkAk",
      "kkkAAAaaAAk",
      ".kkAAAAAAk.",
      ".kkkkAAAkk.",
      "...kkkkk..." },
    { "...kkkkk...",
      ".kkkkAkkkk.",
      ".kkkkAkkkk.",
      "kkkkAAAkkkk",
      "kkkAAAAAkkk",
      "kAAAAAAAAAk",
      "kkkAAAAAkkk",
      "kkkkAAAkkkk",
      ".kkkkAkkkk.",
      ".kkkkAkkkk.",
      "...kkkkk..." },
    { "...kkkkk...",
      ".kkkkAAAkk.",
      ".kkkAAAkkk.",
      "kkkAAAkkkkk",
      "kkAAAAAAkkk",
      "kkkkkAAAkkk",
      "kkkkAAakkkk",
      "kkkAAakkkkk",
      ".kkAakkkkk.",
      ".kkakkkkkk.",
      "...kkkkk..." },
    { "...kkkkk...",
      ".kkkkkkkkk.",
      ".kkkkkAAkk.",
      "kkkkkkkkAkk",
      "kAAAAAAAkkk",
      "kkkkkkkkkkk",
      "kAAAAAAAAkk",
      "kkkkkkkkkAk",
      ".kaaakkAAk.",
      ".kkkkkkkkk.",
      "...kkkkk..." },
    { "...kkkkk...",
      ".kkkkAkkkk.",
      ".kkkkAAkkk.",
      "kkAkAAAkkkk",
      "kkAAAAAkAkk",
      "kAAAaAAAAkk",
      "kAAaaaAAAkk",
      "kAAaaaaAAkk",
      ".kAAaaAAkk.",
      ".kkAAAAkkk.",
      "...kkkkk..." },
    { "...kkkkk...",
      ".kkkkAkkkk.",
      ".kkkkAkkkk.",
      "kkkkAAAkkkk",
      "kkkkAAAkkkk",
      "kkkAAAAAkkk",
      "kkAaAAAAAkk",
      "kkAaAAAAAkk",
      ".kAaaAAAAk.",
      ".kkAAAAAkk.",
      "...kkkkk..." },
    { "...kkkkk...",
      ".kkkkkkkkk.",
      ".kkkkkkkkk.",
      "kkkAkkkkkkk",
      "kkAAakkkkkk",
      "kkAAakkAkkk",
      "kAAAaaAAakk",
      "kAAAaaAAaak",
      ".AAAAaAAaa.",
      ".kkkkkkkkk.",
      "...kkkkk..." },
    { "...kkkkk...",
      ".kkkAAAkkk.",
      ".kkAAkAAkk.",
      "kkkkkkAAkkk",
      "kkkkkAAkkkk",
      "kkkkAAkkkkk",
      "kkkkAAkkkkk",
      "kkkkkkkkkkk",
      ".kkkAAkkkk.",
      ".kkkAAkkkk.",
      "...kkkkk..." },
};

/* ===== As shapes ===== */

// Below, x and y go from 0 to MARK_SIDE, to the right and down. A shape gives 1 where it is bright, 2 where it has its shade, else 0.

typedef struct {
    float   x, y;
} point_t;

static int IsInCircle( float x, float y, float midX, float midY, float r )
{
    return ( x - midX ) * ( x - midX ) + ( y - midY ) * ( y - midY ) < r * r;
}

static int IsInPolygon( float x, float y, const point_t *corners, int count )
{
    int i, j, isIn = 0;

    for ( i = 0, j = count - 1; i < count; j = i++ ) {
        const point_t *a = &corners[i], *b = &corners[j];

        if ( ( a->y > y ) != ( b->y > y ) && x < a->x + ( b->x - a->x ) * ( y - a->y ) / ( b->y - a->y ) ) {
            isIn = !isIn;
        }
    }
    return isIn;
}

#define IS_IN( x, y, corners )      IsInPolygon( x, y, corners, sizeof( corners ) / sizeof( corners[0] ) )

static int Evil( float x, float y )
{
    return !IsInCircle( x, y, 5.6f, 5.5f, 4.1f ) || IsInCircle( x, y, 7.4f, 4.4f, 3.5f ) ? 0 : IsInCircle( x, y, 6.4f, 5.0f, 4.2f ) ? 2 : 1;
}

static int Holy( float x, float y )
{
    float across = fabsf( x - 5.5f ) / 5.0f, down = fabsf( y - 5.5f ) / 5.0f, far = powf( across, 0.6f ) + powf( down, 0.6f );

    return far < 0.9f ? 1 : far < 1 ? 2 : 0;
}

static int Thunder( float x, float y )
{
    static const point_t bolt[] = { { 5.2f, 0.9f }, { 8.4f, 0.9f }, { 6.6f, 4.0f }, { 8.8f, 4.0f }, { 3.4f, 10.3f }, { 4.8f, 6.0f }, { 2.4f, 6.0f } };

    return !IS_IN( x, y, bolt ) ? 0 : y > 4.0f && x > 8.9f - y * 0.42f ? 2 : 1;
}

// A line of the wind goes to the right, and there turns up or down and back in a hook.
static int IsOnGust( float x, float y, float from, float to, float level, float r )
{
    float midY = level + r, far = hypotf( x - to, y - midY );   // r is below 0 when the hook goes up
    int   isHook = fabsf( far - fabsf( r ) ) < 0.55f && ( x > to || ( r > 0 ? y > midY : y < midY ) );

    if ( isHook && x < to - fabsf( r ) * 0.55f ) {
        isHook = 0;
    }
    return isHook || ( x >= from && x <= to && fabsf( y - level ) < 0.55f );
}

static int Wind( float x, float y )
{
    return IsOnGust( x, y, 1.4f, 6.2f, 4.3f, -1.4f ) || IsOnGust( x, y, 0.9f, 7.9f, 6.0f, -1.5f ) ? 1 : IsOnGust( x, y, 2.0f, 5.6f, 7.6f, 1.1f ) ? 2 : 0;
}

static int Fire( float x, float y )
{
    static const point_t tongues[] = { { 1.6f, 6.4f }, { 2.3f, 3.0f }, { 3.6f, 4.7f }, { 5.2f, 0.7f }, { 7.0f, 4.2f }, { 8.4f, 2.6f }, { 9.2f, 6.4f } };
    static const point_t heart[] = { { 3.5f, 7.6f }, { 5.3f, 4.6f }, { 7.2f, 7.6f } };

    if ( IS_IN( x, y, heart ) || IsInCircle( x, y, 5.35f, 7.6f, 1.85f ) ) {
        return 2;
    }
    return IS_IN( x, y, tongues ) || ( y > 6.4f && IsInCircle( x, y, 5.4f, 6.4f, 3.8f ) );
}

static int Water( float x, float y )
{
    static const point_t tip[] = { { 5.5f, 0.6f }, { 6.3f, 2.8f }, { 8.35f, 5.4f }, { 2.65f, 5.4f }, { 4.7f, 2.8f } };

    if ( !IS_IN( x, y, tip ) && !IsInCircle( x, y, 5.5f, 6.8f, 3.2f ) ) {
        return 0;
    }
    return IsInCircle( x, y, 5.5f, 6.8f, 2.3f ) && !IsInCircle( x, y, 6.3f, 6.1f, 2.3f ) ? 2 : 1;
}

static int Earth( float x, float y )
{
    static const point_t front[] = { { 4.6f, 1.4f }, { 8.6f, 9.0f }, { 0.9f, 9.0f } }, back[] = { { 8.0f, 4.6f }, { 10.2f, 9.0f }, { 5.8f, 9.0f } };
    static const point_t dark[] = { { 4.6f, 1.4f }, { 8.6f, 9.0f }, { 5.0f, 9.0f }, { 5.6f, 6.4f }, { 4.7f, 4.6f } };

    return IS_IN( x, y, dark ) ? 2 : IS_IN( x, y, front ) || IS_IN( x, y, back );
}

static int Asks( float x, float y )
{
    float far = hypotf( x - 5.5f, y - 3.7f );

    return ( fabsf( far - 1.9f ) < 0.75f && ( y < 3.7f || ( x > 5.5f && y < 5.6f ) ) ) || ( fabsf( x - 5.5f ) < 0.75f && y > 5.0f && y < 7.1f )
           || IsInCircle( x, y, 5.5f, 8.7f, 0.95f );
}

static int (*const shapes[MARKS])( float x, float y ) = { Evil, Holy, Thunder, Wind, Fire, Water, Earth, Asks };

/* ===== All of them, once ===== */

static markDot_t    marks[MARKS][FINEST][FINEST_SIDE][FINEST_SIDE];
static int          areMade;

static void MakeDot( markDot_t *to, int mark, int by, int x, int y )
{
    int sums[3] = { 0, 0, 0 }, covered = 0, i, k;

    for ( i = 0; i < PARTS * PARTS; i++ ) {
        float       atX = ( x + ( i % PARTS + 0.5f ) / PARTS ) / by, atY = ( y + ( i / PARTS + 0.5f ) / PARTS ) / by;
        int         shade;
        unsigned    colour;

        if ( !IsInCircle( atX, atY, MARK_SIDE / 2.0f, MARK_SIDE / 2.0f, MARK_SIDE / 2.0f ) ) {
            continue;
        }
        shade = shapes[mark]( atX, atY );
        colour = shade ? colours[mark][shade - 1] : PLATE;
        for ( k = 0; k < 3; k++ ) {
            sums[k] += colour >> 8 * k & 0xFF;
        }
        covered++;
    }
    for ( k = 0; covered && k < 3; k++ ) {
        to->colour |= (unsigned)( sums[k] / covered ) << 8 * k;
    }
    to->part = covered * 256 / ( PARTS * PARTS );
}

void WeakMarks_Make( void )
{
    int mark, by, x, y;

    if ( areMade ) {
        return;
    }
    for ( mark = 0; mark < MARKS; mark++ ) {
        for ( y = 0; y < MARK_SIDE; y++ ) {
            for ( x = 0; x < MARK_SIDE; x++ ) {
                char sign = small[mark][y][x];

                marks[mark][0][y][x].part = sign == '.' ? 0 : 256;
                marks[mark][0][y][x].colour = sign == 'k' ? PLATE : colours[mark][sign == 'a'];
            }
        }
        for ( by = 2; by <= FINEST; by++ ) {
            for ( y = 0; y < MARK_SIDE * by; y++ ) {
                for ( x = 0; x < MARK_SIDE * by; x++ ) {
                    MakeDot( &marks[mark][by - 1][y][x], mark, by, x, y );
                }
            }
        }
    }
    areMade = 1;
}

const markDot_t *WeakMarks_Dot( int element, int by, int x, int y )
{
    return &marks[element][by - 1][y][x];
}

STATE_OUT( "drawings, made once", marks, areMade );
