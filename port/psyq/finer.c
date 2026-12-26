// finer.c -- polygons and lines in the finer picture (port/sys/fine.c), with fineBy dots for each of the console's
//
// raster.c has drawn, or will draw, the same primitive into the console's video memory, and draws by itself what looks
// the same in both: tiles, sprites, letters, whose dots simply become blocks. Here is what gains from more dots.
//
// The rules differ from the console's where those would show:
// - A dot belongs to a polygon when its middle lies inside, and takes the texel its middle lies on. The console looks at
//   the dot's corner and at the nearest texel, so along an edge it can show a texel from beside the texture. With more
//   dots that would be a thin line around everything.
// - The corners may have a fraction of a dot (corners.h). Two polygons that share an edge have the same corners, so they
//   share it without a gap, and no dot is drawn twice.
// - An upright rectangle keeps to the console's rules, or it would not lie exactly on what is drawn in blocks: its
//   dots take what the console's dots around them show, and nothing beyond the first and the last of those.
// - Dithering has the console's pattern in finer dots, where it can hardly be seen.
#include <string.h>
#include "port.h"
#include "raster.h"
#include "dots.h"
#include "finer.h"

#define FRACTION        20              // bits behind the point of the running values
#define ONE             ( 1 << FRACTION )

#define MIDDLE          0.515625        // of a dot; a little off, so that no edge ever goes right through it

/* ===== Eight dots at a time ===== */

// A row is made in steps: its texels are gathered, light is put on them, and the result goes into the picture, blended
// with what is there where it is semi-transparent. The last two work on eight dots at once: a dot is 16 bits, and all that
// is calculated with them fits in that.
typedef short dots_t __attribute__(( vector_size( 16 ) ));
typedef short dotsAt_t __attribute__(( vector_size( 16 ), aligned( 2 ), may_alias ));     // the same anywhere in memory

#define ALL( n )        ( (dots_t){ n, n, n, n, n, n, n, n } )

#ifdef __wasm__                                 // the 64-bit program: port/wasm.mk
#define LEAST           __builtin_elementwise_min
#define MOST            __builtin_elementwise_max
#else
#define LEAST           __builtin_ia32_pminsw128
#define MOST            __builtin_ia32_pmaxsw128
#endif

INLINE dots_t Least( dots_t a, dots_t b )
{
    return LEAST( a, b );
}

INLINE dots_t Most( dots_t a, dots_t b )
{
    return MOST( a, b );
}

// one where mask is all ones, other where it is 0
INLINE dots_t Choose( dots_t mask, dots_t one, dots_t other )
{
    return ( mask & one ) | ( ~mask & other );
}

INLINE dots_t BlendAll( int mode, dots_t back, dots_t front )
{
    switch ( mode ) {
    case 0:
        return ( back + front ) >> 1;
    case 1:
        return Least( back + front, ALL( 31 ) );
    case 2:
        return Most( back - front, ALL( 0 ) );
    default:
        return Least( back + ( front >> 2 ), ALL( 31 ) );
    }
}

INLINE dots_t BlendDots( int mode, dots_t back, dots_t front )
{
    dots_t low = ALL( 31 );

    return BlendAll( mode, back & low, front & low ) | BlendAll( mode, back >> 5 & low, front >> 5 & low ) << 5
           | BlendAll( mode, back >> 10 & low, front >> 10 & low ) << 10;
}

// Puts count colours into the picture. from: their texels, which say where nothing is drawn (0) and what blends (bit 15);
// NULL when there is no texture, and then all or nothing blends. mode is a constant in each caller, -1: nothing blends.
INLINE void PutRowAs( unsigned mask, int mode, unsigned short *dot, const unsigned short *colour, const unsigned short *from, int count )
{
    int i;

    for ( i = 0; i < count; i += AT_ONCE ) {
        dots_t  front = *(const dots_t *)&colour[i], back = *(const dotsAt_t *)&dot[i];
        dots_t  high = ALL( 0 ), put = ALL( -1 );

        if ( from ) {
            dots_t texel = *(const dots_t *)&from[i];

            put = texel != ALL( 0 );
            high = texel >> 15;                                 // all ones where bit 15 is
        }
        if ( mode >= 0 ) {
            dots_t mixed = BlendDots( mode, back, front );

            front = from ? Choose( high, mixed, front ) : mixed;
        }
        front |= high & ALL( -0x8000 );
        if ( mask & 1 ) {
            front |= ALL( -0x8000 );
        }
        if ( mask & 2 ) {
            put &= ~( back >> 15 );
        }
        if ( count - i < AT_ONCE ) {
            put &= (dots_t){ 0, 1, 2, 3, 4, 5, 6, 7 } < ALL( (short)( count - i ) );
        }
        *(dotsAt_t *)&dot[i] = Choose( put, front, back );
    }
}

static void PutRow( const paint_t *p, unsigned short *dot, const unsigned short *colour, const unsigned short *from, int count )
{
    switch ( p->semi ? p->blend : -1 ) {
    case 0:
        PutRowAs( p->mask, 0, dot, colour, from, count );
        break;
    case 1:
        PutRowAs( p->mask, 1, dot, colour, from, count );
        break;
    case 2:
        PutRowAs( p->mask, 2, dot, colour, from, count );
        break;
    case 3:
        PutRowAs( p->mask, 3, dot, colour, from, count );
        break;
    default:
        PutRowAs( p->mask, -1, dot, colour, from, count );
        break;
    }
}

// The light on a row: a colour that runs along it, times the texels when there are any, with dithering. In p->space->lit.
#define LIGHT_BITS      6                       // behind the point

static void LightRow( const paint_t *p, int x, int y, int count, const int *value, const int *step, int textured )
{
    const int               *d = ditherTable[y & 3];
    const unsigned short    *texels = p->space->texels;
    unsigned short          *lit = p->space->lit;
    dots_t      dither = ALL( 0 ), low = ALL( 31 ), light[3] = { 0 }, more[3] = { 0 }, further[3] = { 0 };
    int         i, k;

    if ( p->dither ) {
        dither = (dots_t){ d[x & 3], d[( x + 1 ) & 3], d[( x + 2 ) & 3], d[( x + 3 ) & 3],
                           d[x & 3], d[( x + 1 ) & 3], d[( x + 2 ) & 3], d[( x + 3 ) & 3] };
    }
    for ( i = 0; i < count; i += AT_ONCE ) {
        dots_t texel = *(const dots_t *)&texels[i], out[3];

        if ( i % 64 == 0 ) {                            // afresh now and then: the vectors have few bits
            for ( k = RED; k <= BLUE; k++ ) {
                int start = ( value[k] + (long long)step[k] * i ) >> ( FRACTION - LIGHT_BITS ), j;

                for ( j = 0; j < AT_ONCE; j++ ) {
                    more[k][j] = (long long)step[k] * j >> ( FRACTION - LIGHT_BITS );
                }
                light[k] = ALL( (short)start ) + more[k];
                further[k] = ALL( (short)( (long long)step[k] * AT_ONCE >> ( FRACTION - LIGHT_BITS ) ) );
            }
        }
        for ( k = RED; k <= BLUE; k++ ) {
            dots_t now = light[k] >> LIGHT_BITS;

            if ( textured ) {
                now = ( texel >> k * 5 & low ) * now >> 4;
            }
            out[k] = Least( Most( now + dither, ALL( 0 ) ), ALL( 255 ) ) >> 3;
            light[k] += further[k];
        }
        *(dots_t *)&lit[i] = out[RED] | out[GREEN] << 5 | out[BLUE] << 10;
    }
}

/* ===== Texels ===== */

typedef enum { FROM_4BIT, FROM_8BIT, FROM_15BIT, FROM_FINE } source_t;

INLINE unsigned FineTexel( const paint_t *p, unsigned u, unsigned v )
{
    unsigned x = u >> FRACTION, y = v >> FRACTION;

    x = p->pageX + ( ( x & p->andU & 0xFF ) | p->orU );
    y = p->pageY + ( ( y & p->andV & 0xFF ) | p->orV );
    x = x * fineBy + ( ( u & ( ONE - 1 ) ) * fineBy >> FRACTION );
    y = y * fineBy + ( ( v & ( ONE - 1 ) ) * fineBy >> FRACTION );
    return fineDots[y * fineStride + x];
}

INLINE void Gather( const paint_t *p, int count, unsigned u, unsigned v, int stepU, int stepV, source_t source )
{
    unsigned short *to = p->space->texels, *end = to + count;

    for ( ; to < end; to++, u += stepU, v += stepV ) {
        *to = source == FROM_FINE ? FineTexel( p, u, v ) : Texel( p, (texture_t)source, u >> FRACTION & 0xFF, v >> FRACTION & 0xFF );
    }
}

// The usual case, without a texture window: u and v are moved up until they run round by themselves after 256.
#define ROUND           ( 32 - 8 - FRACTION )

INLINE void GatherWhole( const paint_t *p, int count, unsigned u, unsigned v, int stepU, int stepV, int bits )
{
    const unsigned char     *page = (const unsigned char *)&vram[p->pageY][p->pageX], *at;
    const unsigned short    *clut = p->clut;
    unsigned short          *to = p->space->texels, *end = to + count;

    u <<= ROUND;
    v <<= ROUND;
    stepU = (unsigned)stepU << ROUND;
    stepV = (unsigned)stepV << ROUND;
    for ( ; to < end; to++, u += stepU, v += stepV ) {
        at = &page[( v >> 24 ) * sizeof( vram[0] )];
        if ( bits == 4 ) {
            *to = clut[at[u >> 25] >> ( u >> 24 & 1 ) * 4 & 0xF];
        } else {
            *to = clut[at[u >> 24]];
        }
    }
}

static void GatherTexels( const paint_t *p, int count, const int *value, const int *step, int fromFine )
{
    unsigned    u = value[TEX_U], v = value[TEX_V];
    int         stepU = step[TEX_U], stepV = step[TEX_V];
    int         whole = p->andU == 0xFF && p->andV == 0xFF && !p->orU && !p->orV;

    if ( whole && p->texture == TEX_4BIT ) {
        GatherWhole( p, count, u, v, stepU, stepV, 4 );
    } else if ( whole && p->texture == TEX_8BIT && p->pageX <= VRAM_W - 128 ) {
        GatherWhole( p, count, u, v, stepU, stepV, 8 );
    } else if ( fromFine ) {
        Gather( p, count, u, v, stepU, stepV, FROM_FINE );
    } else if ( p->texture == TEX_4BIT ) {
        Gather( p, count, u, v, stepU, stepV, FROM_4BIT );
    } else if ( p->texture == TEX_8BIT ) {
        Gather( p, count, u, v, stepU, stepV, FROM_8BIT );
    } else {
        Gather( p, count, u, v, stepU, stepV, FROM_15BIT );
    }
}

/* ===== Rows ===== */

// count dots of one colour, 5 bits each
static void ColourRow( const paint_t *p, unsigned short *dot, int count, int r, int g, int b )
{
    unsigned short  colour = r | g << 5 | b << 10, *lit = p->space->lit;
    int             i;

    if ( p->semi || p->mask ) {
        for ( i = 0; i < count; i++ ) {
            lit[i] = colour;
        }
        PutRow( p, dot, lit, NULL, count );
    } else {
        for ( i = 0; i < count; i++ ) {
            dot[i] = colour;
        }
    }
}

// count dots from x, y to the right, in dots of the finer picture. value holds the running values at the first one, step
// what each dot adds. The texels are there already.
static void DrawRow( const paint_t *p, int x, int y, int count, const int *value, const int *step, int gouraud )
{
    unsigned short  *dot = &p->fine[y * p->fineStride + x], *texels = p->space->texels;
    int             textured = p->texture != TEX_NONE;

    if ( !textured && !gouraud ) {
        ColourRow( p, dot, count, value[RED] >> ( FRACTION + 3 ), value[GREEN] >> ( FRACTION + 3 ), value[BLUE] >> ( FRACTION + 3 ) );
        return;
    }
    if ( !p->raw ) {
        LightRow( p, x, y, count, value, step, textured );
    }
    PutRow( p, dot, p->raw ? texels : p->space->lit, textured ? texels : NULL, count );
}

void Finer_FlatRow( const paint_t *p, int x, int y, int count, int r, int g, int b )
{
    int i;

    for ( i = 0; i < fineBy; i++ ) {
        ColourRow( p, &fineDots[( y * fineBy + i ) * fineStride + x * fineBy], count * fineBy, r, g, b );
    }
}

INLINE void Widen( unsigned short *to, const unsigned short *from, int count, int by )
{
    int i, j;

    for ( i = 0; i < count; i++ ) {
        for ( j = 0; j < by; j++ ) {
            *to++ = from[i];
        }
    }
}

void Finer_BlockRow( const paint_t *p, int x, int y, int count, const unsigned short *colour, const unsigned short *from )
{
    unsigned short  *texels = p->space->texels, *lit = p->space->lit;
    int             i;

    switch ( fineBy ) {                                     // a constant in each makes loops of a fixed length
    case 2:
        Widen( lit, colour, count, 2 );
        Widen( texels, from, count, 2 );
        break;
    case 3:
        Widen( lit, colour, count, 3 );
        Widen( texels, from, count, 3 );
        break;
    default:
        Widen( lit, colour, count, 4 );
        Widen( texels, from, count, 4 );
        break;
    }
    for ( i = 0; i < fineBy; i++ ) {
        PutRow( p, &fineDots[( y * fineBy + i ) * fineStride + x * fineBy], lit, texels, count * fineBy );
    }
}

/* ===== Triangles ===== */

typedef struct {
    double      x, y;                   // in dots of the finer picture
    const int   *v;
} point_t;

// the first row or column whose middle is at or behind a place
INLINE int FirstFrom( double place )
{
    int n = (int)( place - MIDDLE + 4096.0 ) - 4096;            // rounded down

    return n + ( n < place - MIDDLE );
}

// The steps round off a little, and just outside its corners' places a polygon has no texels of its own any more: a row that
// would begin or end there is moved in.
INLINE int KeepIn( int value, int gain, int least, int most )
{
    int first = Min( value, value + gain ), last = Max( value, value + gain );

    return last > most ? value - ( last - most ) : first < least ? value + ( least - first ) : value;
}

static void Triangle( const paint_t *p, const corner_t *c0, const corner_t *c1, const corner_t *c2, int gouraud, int fromFine )
{
    const corner_t  *corners[3] = { c0, c1, c2 };
    point_t         points[3], *top = &points[0], *mid = &points[1], *low = &points[2], *t;
    double          area, perX[VALUES] = { 0 }, perY[VALUES] = { 0 };
    int             step[VALUES] = { 0 }, value[VALUES];
    int             by = p->fineBy, clipX0 = p->clipX0 * by, clipX1 = p->clipX1 * by + by - 1;
    int             least[2], most[2];
    int             y, last, i;

    if ( Max( Max( c0->x, c1->x ), c2->x ) - Min( Min( c0->x, c1->x ), c2->x ) >= 1024
         || Max( Max( c0->y, c1->y ), c2->y ) - Min( Min( c0->y, c1->y ), c2->y ) >= 512 ) {
        return;                                                 // the console does not draw it
    }
    for ( i = 0; i < 3; i++ ) {
        points[i].x = ( corners[i]->x + corners[i]->fractionX / 65536.0 ) * by;
        points[i].y = ( corners[i]->y + corners[i]->fractionY / 65536.0 ) * by;
        points[i].v = corners[i]->v;
    }
    if ( mid->y < top->y ) { t = top; top = mid; mid = t; }
    if ( low->y < mid->y ) { t = mid; mid = low; low = t; }
    if ( mid->y < top->y ) { t = top; top = mid; mid = t; }
    // twice the area; its sign says on which side of the long edge the middle corner lies
    area = ( mid->x - top->x ) * ( low->y - top->y ) - ( low->x - top->x ) * ( mid->y - top->y );
    if ( area == 0 ) {
        return;
    }
    for ( i = gouraud ? RED : TEX_U; i < VALUES; i++ ) {
        double a = mid->v[i] - top->v[i], b = low->v[i] - top->v[i];

        perX[i] = ( a * ( low->y - top->y ) - b * ( mid->y - top->y ) ) / area;
        perY[i] = ( b * ( mid->x - top->x ) - a * ( low->x - top->x ) ) / area;
        step[i] = perX[i] * ONE;
    }
    for ( i = 0; i < 2; i++ ) {
        int a = c0->v[TEX_U + i], b = c1->v[TEX_U + i], c = c2->v[TEX_U + i];

        least[i] = Min( Min( a, b ), c ) * ONE;
        most[i] = Max( Max( Max( a, b ), c ) * ONE - 1, least[i] );
    }
    last = Min( FirstFrom( low->y ) - 1, p->clipY1 * by + by - 1 );
    for ( y = Max( FirstFrom( top->y ), p->clipY0 * by ); y <= last; y++ ) {
        double          at = y + MIDDLE;
        const point_t   *from = at < mid->y ? top : mid, *to = at < mid->y ? mid : low;
        int             edge = FirstFrom( top->x + ( at - top->y ) * ( ( low->x - top->x ) / ( low->y - top->y ) ) );
        int             bend = FirstFrom( from->x + ( at - from->y ) * ( ( to->x - from->x ) / ( to->y - from->y ) ) );
        int             x0 = Max( area > 0 ? edge : bend, clipX0 );
        int             x1 = Min( ( area > 0 ? bend : edge ) - 1, clipX1 );

        if ( x0 > x1 ) {
            continue;
        }
        for ( i = 0; i < VALUES; i++ ) {
            value[i] = ( top->v[i] + perX[i] * ( x0 + MIDDLE - top->x ) + perY[i] * ( at - top->y )
                         + ( i < TEX_U ? 0.5 : 0 ) ) * ONE;
        }
        if ( p->texture != TEX_NONE ) {
            for ( i = 0; i < 2; i++ ) {
                value[TEX_U + i] = KeepIn( value[TEX_U + i], step[TEX_U + i] * ( x1 - x0 ), least[i], most[i] );
            }
            GatherTexels( p, x1 - x0 + 1, value, step, fromFine );
        }
        DrawRow( p, x0, y, x1 - x0 + 1, value, step, gouraud );
    }
}

/* ===== Upright rectangles ===== */

// How far finer dot i of a side is from the first of the console's dots, in those: not before it and not behind the last.
static double Along( int i, int length )
{
    double at = ( i - ( fineBy - 1 ) * 0.5 ) / fineBy;

    return at < 0 ? 0 : at > length - 1 ? length - 1 : at;
}

static void GatherAcross( const paint_t *p, int count, const int *value, int fromFine )
{
    const int       (*across)[FINE_W] = p->space->across;
    unsigned short  *texels = p->space->texels;
    unsigned        u = value[TEX_U], v = value[TEX_V];
    int             i;

    for ( i = 0; i < count; i++ ) {
        unsigned atU = u + across[0][i], atV = v + across[1][i];

        texels[i] = fromFine ? FineTexel( p, atU, atV ) : Texel( p, p->texture, atU >> FRACTION & 0xFF, atV >> FRACTION & 0xFF );
    }
}

// 0 when it is none, or its values do not run evenly from side to side: then it is two triangles.
static int Rectangle( const paint_t *p, const corner_t *c, int gouraud, int fromFine )
{
    const corner_t  *left, *right, *below;          // from the upper left corner to the right, and down
    int             (*across)[FINE_W] = p->space->across;          // what u and v gain from the left side on
    int             w, h, i, k, x0, x1, y, last, step[VALUES] = { 0 };

    if ( c[0].x != c[2].x || c[1].x != c[3].x || c[0].y != c[1].y || c[2].y != c[3].y || c[0].x == c[1].x || c[0].y == c[2].y ) {
        return 0;
    }
    for ( i = gouraud ? RED : TEX_U; i < VALUES; i++ ) {
        if ( c[0].v[i] + c[3].v[i] != c[1].v[i] + c[2].v[i] ) {
            return 0;
        }
    }
    i = ( c[0].x > c[1].x ) + ( c[0].y > c[2].y ) * 2;
    left = &c[i];
    right = &c[i ^ 1];
    below = &c[i ^ 2];
    w = right->x - left->x;
    h = below->y - left->y;
    if ( w >= 1024 || h >= 512 ) {
        return 1;
    }
    x0 = Max( left->x, p->clipX0 ) * fineBy;
    x1 = Min( right->x - 1, p->clipX1 ) * fineBy + fineBy - 1;
    last = Min( below->y - 1, p->clipY1 ) * fineBy + fineBy - 1;
    for ( k = RED; k <= BLUE; k++ ) {
        step[k] = (double)( right->v[k] - left->v[k] ) / w / fineBy * ONE;
    }
    if ( p->texture != TEX_NONE ) {
        for ( i = x0; i <= x1; i++ ) {
            double at = Along( i - left->x * fineBy, w ) / w * ONE;

            across[0][i - x0] = ( right->v[TEX_U] - left->v[TEX_U] ) * at;
            across[1][i - x0] = ( right->v[TEX_V] - left->v[TEX_V] ) * at;
        }
    }
    for ( y = Max( left->y, p->clipY0 ) * fineBy; y <= last; y++ ) {
        double  at = Along( y - left->y * fineBy, h );
        int     value[VALUES];

        for ( k = 0; k < VALUES; k++ ) {
            value[k] = ( left->v[k] + 0.5 + (double)( below->v[k] - left->v[k] ) / h * at ) * ONE;
        }
        for ( k = RED; k <= BLUE; k++ ) {
            value[k] += step[k] * ( x0 - left->x * fineBy ) - step[k] / 2 * ( fineBy - 1 );
        }
        if ( p->texture != TEX_NONE ) {
            GatherAcross( p, x1 - x0 + 1, value, fromFine );
        }
        DrawRow( p, x0, y, x1 - x0 + 1, value, step, gouraud );
    }
    return 1;
}

void Finer_Polygon( const paint_t *p, const corner_t *corners, int count, int gouraud, int fromFine )
{
    if ( count == 4 && IsWhole( corners, 4 ) && Rectangle( p, corners, gouraud, fromFine ) ) {
        return;
    }
    Finer_Triangles( p, corners, count, gouraud, fromFine );
}

void Finer_Triangles( const paint_t *p, const corner_t *corners, int count, int gouraud, int fromFine )
{
    Triangle( p, &corners[0], &corners[1], &corners[2], gouraud, fromFine );
    if ( count == 4 ) {
        Triangle( p, &corners[1], &corners[2], &corners[3], gouraud, fromFine );
    }
}

/* ===== Lines ===== */

// Where a line's dot begins: a block as large as the console's dot. With a known fraction its middle lies on the place.
static double DotStart( int place, int fraction )
{
    return ( place + ( fraction ? fraction / 65536.0 - 0.5 : 0 ) ) * fineBy;
}

// Along the longer side a finer dot for each step, across it as many as a dot of the console is wide.
void Finer_Line( const paint_t *p, const corner_t *from, const corner_t *to )
{
    double  x = DotStart( from->x, from->fractionX ), y = DotStart( from->y, from->fractionY );
    double  dx = DotStart( to->x, to->fractionX ) - x, dy = DotStart( to->y, to->fractionY ) - y;
    int     steep, first, last, clipX0 = p->clipX0 * fineBy, clipY0 = p->clipY0 * fineBy;
    int     clipX1 = p->clipX1 * fineBy + fineBy - 1, clipY1 = p->clipY1 * fineBy + fineBy - 1;
    int     i, j;

    if ( to->x - from->x >= 1024 || from->x - to->x >= 1024 || to->y - from->y >= 512 || from->y - to->y >= 512 ) {
        return;
    }
    steep = ( dy < 0 ? -dy : dy ) > ( dx < 0 ? -dx : dx );
    if ( steep ? dy < 0 : dx < 0 ) {
        const corner_t *t = from;

        from = to;
        to = t;
        x += dx;
        y += dy;
        dx = -dx;
        dy = -dy;
    }
    first = FirstFrom( ( steep ? y : x ) + MIDDLE );
    last = FirstFrom( ( steep ? y + dy : x + dx ) + MIDDLE ) + fineBy - 1;
    for ( i = Max( first, steep ? clipY0 : clipX0 ); i <= last && i <= ( steep ? clipY1 : clipX1 ); i++ ) {
        double  length = steep ? dy : dx;
        double  part = length ? ( i - first - ( fineBy - 1 ) * 0.5 ) / length : 0;
        int     side, colour[3];

        part = part < 0 ? 0 : part > 1 ? 1 : part;
        side = FirstFrom( ( steep ? x + dx * part : y + dy * part ) + MIDDLE - 0.5 );
        for ( j = RED; j <= BLUE; j++ ) {
            colour[j] = from->v[j] + ( to->v[j] - from->v[j] ) * part + 0.5;
        }
        for ( j = side; j < side + fineBy; j++ ) {
            int atX = steep ? j : i, atY = steep ? i : j;

            if ( atX >= clipX0 && atX <= clipX1 && atY >= clipY0 && atY <= clipY1 ) {
                int add = p->dither ? ditherTable[atY & 3][atX & 3] : 0;

                PutDot( p, &fineDots[atY * fineStride + atX], Shade( colour[RED], add ), Shade( colour[GREEN], add ),
                        Shade( colour[BLUE], add ), p->semi, 0 );
            }
        }
    }
}
