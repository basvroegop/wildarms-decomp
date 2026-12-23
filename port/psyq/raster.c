// raster.c -- the software rasterizer: polygons, lines and rectangles into the 16-bit video memory
//
// The rules are the console's, so that a picture is the same dot for dot:
// - Corners lie on whole dots. A dot belongs to a polygon when it is on its left or top edge or inside, not when it is
//   on the right or bottom edge; two polygons that share an edge never draw a dot twice.
// - Four corners are two triangles, 0 1 2 and 1 2 3. A triangle or line that spans 1024 dots or more across, or 512 or
//   more down, is not drawn.
// - Colours and texture places run linearly over the screen (no perspective), with 12 bits behind the point. They start
//   half a step up at the leftmost corner, so a dot takes the nearest texel. (The recomp rounds down instead: its
//   textures on slanted faces differ from these by up to a texel.)
// - A texel times a colour counts 0x80 as 1. Texel 0 is not drawn. Bit 15 of a texel says whether it blends, when the
//   primitive is semi-transparent.
// - Dithering is only for what is shaded: gouraud or a texture times a colour, never for rectangles.
#include "port.h"
#include "raster.h"

#define INLINE          static inline __attribute__(( always_inline ))

#define FRACTION        12              // bits behind the point of the running values
#define ONE             ( 1 << FRACTION )

// command bits
#define CODE_RAW        0x01            // the texels as they are, without the colour
#define CODE_SEMI       0x02
#define CODE_TEXTURE    0x04
#define CODE_QUAD       0x08            // polygons: four corners; lines: more than two points
#define CODE_GOURAUD    0x10

#define MODE_DITHER     0x200           // command E1
#define MODE_PAGE       0x9FF           // what a textured polygon brings itself

int             noDither;

typedef enum { TEX_4BIT, TEX_8BIT, TEX_15BIT, TEX_NONE, TEX_COUNT } texture_t;

typedef struct {
    int     x, y;
    int     v[5];                       // the running values: r, g, b, u, v
} corner_t;

enum { RED, GREEN, BLUE, TEX_U, TEX_V, VALUES };

// how the dots of a primitive are made
typedef struct {
    texture_t               texture;
    int                     raw, semi, blend, dither;
    const unsigned short    *clut;
    int                     pageX, pageY;
    int                     andU, orU, andV, orV;   // the texture window
} paint_t;

static const int ditherTable[4][4] = {
    { -4,  0, -3,  1 },
    {  2, -2,  3, -1 },
    { -3,  1, -4,  0 },
    {  3, -1,  2, -2 }
};

/* ===== One dot ===== */

INLINE unsigned Texel( const paint_t *p, texture_t texture, unsigned u, unsigned v )
{
    const unsigned short *line;

    u = ( u & p->andU ) | p->orU;
    v = ( v & p->andV ) | p->orV;
    line = vram[p->pageY + v];                          // a page is 256 high and starts at 0 or 256
    switch ( texture ) {
    case TEX_4BIT:
        return p->clut[line[( p->pageX + ( u >> 2 ) ) & ( VRAM_W - 1 )] >> ( u & 3 ) * 4 & 0xF];
    case TEX_8BIT:
        return p->clut[line[( p->pageX + ( u >> 1 ) ) & ( VRAM_W - 1 )] >> ( u & 1 ) * 8 & 0xFF];
    default:
        return line[( p->pageX + u ) & ( VRAM_W - 1 )];
    }
}

INLINE int Min( int a, int b )
{
    return a < b ? a : b;
}

INLINE int Max( int a, int b )
{
    return a > b ? a : b;
}

// 8 bits and what dithering adds, to 5 bits
INLINE int Shade( int value, int dither )
{
    return Min( Max( value + dither, 0 ), 255 ) >> 3;
}

// one colour of a semi-transparent dot: back is in video memory, front is drawn
INLINE int Blend( int mode, int back, int front )
{
    switch ( mode ) {
    case 0:
        return ( back + front ) >> 1;
    case 1:
        return Min( back + front, 31 );
    case 2:
        return Max( back - front, 0 );
    default:
        return Min( back + ( front >> 2 ), 31 );
    }
}

// r, g, b: 5 bits each; high: bit 15 of the new dot
INLINE void PutDot( const paint_t *p, unsigned short *dot, int r, int g, int b, int semi, unsigned high )
{
    if ( ( draw.mask & 2 ) && ( *dot & 0x8000 ) ) {
        return;
    }
    if ( semi ) {
        r = Blend( p->blend, *dot & 31, r );
        g = Blend( p->blend, *dot >> 5 & 31, g );
        b = Blend( p->blend, *dot >> 10 & 31, b );
    }
    *dot = r | g << 5 | b << 10 | high | ( draw.mask & 1 ) << 15;
}

/* ===== A row of dots ===== */

// Draws count dots from x to the right. value holds the running values at the first dot, step what a dot adds. texture
// and gouraud are constants in each caller, so each kind of row gets its own loop.
INLINE void Row( const paint_t *p, int x, int y, int count, const unsigned *value, const int *step, texture_t texture,
                 int gouraud )
{
    unsigned short  *dot = &vram[y][x], *end = dot + count;
    const int       *dither = ditherTable[y & 3];
    unsigned        red = value[RED], green = value[GREEN], blue = value[BLUE];
    unsigned        u = value[TEX_U], v = value[TEX_V];

    if ( texture == TEX_NONE && !gouraud ) {            // one colour
        int r = red >> ( FRACTION + 3 ), g = green >> ( FRACTION + 3 ), b = blue >> ( FRACTION + 3 );

        if ( !p->semi && !draw.mask ) {
            unsigned short colour = r | g << 5 | b << 10;

            while ( dot < end ) {
                *dot++ = colour;
            }
        }
        for ( ; dot < end; dot++ ) {
            PutDot( p, dot, r, g, b, p->semi, 0 );
        }
        return;
    }
    for ( ; dot < end; dot++, x++ ) {
        int r = red >> FRACTION & 0xFF, g = green >> FRACTION & 0xFF, b = blue >> FRACTION & 0xFF;
        int add = p->dither ? dither[x & 3] : 0;

        if ( texture == TEX_NONE ) {
            PutDot( p, dot, Shade( r, add ), Shade( g, add ), Shade( b, add ), p->semi, 0 );
        } else {
            unsigned texel = Texel( p, texture, u >> FRACTION & 0xFF, v >> FRACTION & 0xFF );

            u += step[TEX_U];
            v += step[TEX_V];
            if ( texel ) {
                int tr = texel & 31, tg = texel >> 5 & 31, tb = texel >> 10 & 31;

                if ( !p->raw ) {
                    tr = Shade( tr * r >> 4, add );
                    tg = Shade( tg * g >> 4, add );
                    tb = Shade( tb * b >> 4, add );
                }
                PutDot( p, dot, tr, tg, tb, p->semi && ( texel & 0x8000 ), texel & 0x8000 );
            }
        }
        if ( gouraud ) {
            red += step[RED];
            green += step[GREEN];
            blue += step[BLUE];
        }
    }
}

typedef void row_t( const paint_t *p, int x, int y, int count, const unsigned *value, const int *step );

#define ROW( name, texture, gouraud )                                                                               \
    static void name( const paint_t *p, int x, int y, int count, const unsigned *value, const int *step )           \
    {                                                                                                               \
        Row( p, x, y, count, value, step, texture, gouraud );                                                       \
    }

ROW( RowFlat4, TEX_4BIT, 0 )
ROW( RowFlat8, TEX_8BIT, 0 )
ROW( RowFlat15, TEX_15BIT, 0 )
ROW( RowFlat, TEX_NONE, 0 )
ROW( RowGouraud4, TEX_4BIT, 1 )
ROW( RowGouraud8, TEX_8BIT, 1 )
ROW( RowGouraud15, TEX_15BIT, 1 )
ROW( RowGouraud, TEX_NONE, 1 )

static row_t *const rows[2][TEX_COUNT] = {
    { RowFlat4, RowFlat8, RowFlat15, RowFlat },
    { RowGouraud4, RowGouraud8, RowGouraud15, RowGouraud }
};

/* ===== What a primitive is painted with ===== */

static void SetPaint( paint_t *p, int code, unsigned clut )
{
    static unsigned short   wrapped[256];
    int                     depth = draw.mode >> 7 & 3;

    p->texture = !( code & CODE_TEXTURE ) ? TEX_NONE : depth == 0 ? TEX_4BIT : depth == 1 ? TEX_8BIT : TEX_15BIT;
    p->raw = ( code & CODE_TEXTURE ) && ( code & CODE_RAW );
    p->semi = ( code & CODE_SEMI ) != 0;
    p->blend = draw.mode >> 5 & 3;
    p->dither = ( draw.mode & MODE_DITHER ) && !noDither;
    p->pageX = ( draw.mode & 0xF ) * 64;
    p->pageY = ( draw.mode >> 4 & 1 ) * 256;
    if ( p->texture == TEX_4BIT || p->texture == TEX_8BIT ) {
        int x = ( clut & 0x3F ) * 16, i;
        const unsigned short *line = vram[clut >> 6 & 0x1FF];

        p->clut = &line[x];
        if ( p->texture == TEX_8BIT && x + 256 > VRAM_W ) {     // goes on at the left
            for ( i = 0; i < 256; i++ ) {
                wrapped[i] = line[( x + i ) & ( VRAM_W - 1 )];
            }
            p->clut = wrapped;
        }
    }
    // steps of 8 texels: which bits are replaced, and by what
    p->andU = ~( ( draw.window & 0x1F ) * 8 ) & 0xFF;
    p->andV = ~( ( draw.window >> 5 & 0x1F ) * 8 ) & 0xFF;
    p->orU = ( draw.window >> 10 & draw.window & 0x1F ) * 8;
    p->orV = ( draw.window >> 15 & draw.window >> 5 & 0x1F ) * 8;
}

INLINE int Signed11( int n )
{
    return (int)( (unsigned)n << 21 ) >> 21;
}

static void SetPlace( corner_t *c, unsigned long word )
{
    c->x = Signed11( word ) + draw.ofsX;
    c->y = Signed11( word >> 16 ) + draw.ofsY;
}

static void SetColour( corner_t *c, unsigned long word )
{
    c->v[RED] = word & 0xFF;
    c->v[GREEN] = word >> 8 & 0xFF;
    c->v[BLUE] = word >> 16 & 0xFF;
}

static void SetTexel( corner_t *c, unsigned long word )
{
    c->v[TEX_U] = word & 0xFF;
    c->v[TEX_V] = word >> 8 & 0xFF;
}

/* ===== Polygons ===== */

// the first whole x at or to the right of the edge a..b, on line y; a is above b
static int EdgeAt( const corner_t *a, const corner_t *b, int y )
{
    int n = ( b->x - a->x ) * ( y - a->y );
    int d = b->y - a->y;

    return a->x + ( n >= 0 ? ( n + d - 1 ) / d : -( -n / d ) );
}

static void Triangle( const paint_t *p, const corner_t *c0, const corner_t *c1, const corner_t *c2, int gouraud )
{
    const corner_t  *top = c0, *mid = c1, *low = c2, *from, *t;
    row_t           *row = rows[gouraud][p->texture];
    int             stepX[VALUES] = { 0 }, stepY[VALUES] = { 0 };
    int             area, y, last, i;
    int             left, right;

    if ( mid->y < top->y ) { t = top; top = mid; mid = t; }
    if ( low->y < mid->y ) { t = mid; mid = low; low = t; }
    if ( mid->y < top->y ) { t = top; top = mid; mid = t; }
    left = Min( Min( c0->x, c1->x ), c2->x );
    right = Max( Max( c0->x, c1->x ), c2->x );
    if ( right - left >= 1024 || low->y - top->y >= 512 ) {
        return;                                         // too big for the chip
    }
    if ( left > draw.clipX1 || right <= draw.clipX0 || top->y > draw.clipY1 || low->y <= draw.clipY0 ) {
        return;
    }
    // twice the area; its sign says on which side of the long edge the middle corner lies
    area = ( mid->x - top->x ) * ( low->y - top->y ) - ( low->x - top->x ) * ( mid->y - top->y );
    if ( area == 0 ) {
        return;
    }
    for ( i = gouraud ? RED : TEX_U; i < VALUES; i++ ) {       // the products just fit in 32 bits
        int a = mid->v[i] - top->v[i], b = low->v[i] - top->v[i];

        stepX[i] = ( a * ( low->y - top->y ) - b * ( mid->y - top->y ) ) * ONE / area;
        stepY[i] = ( b * ( mid->x - top->x ) - a * ( low->x - top->x ) ) * ONE / area;
    }
    // the values run from the leftmost corner, so that what the steps round off is the same as on the console
    from = c0;
    if ( c1->x <= from->x ) { from = c1; }
    if ( c2->x < from->x || ( c2->x == from->x && from == c1 ) ) { from = c2; }

    last = Min( low->y - 1, draw.clipY1 );
    for ( y = Max( top->y, draw.clipY0 ); y <= last; y++ ) {
        int         edge = EdgeAt( top, low, y );
        int         bend = y < mid->y ? EdgeAt( top, mid, y ) : EdgeAt( mid, low, y );
        int         x0 = Max( area > 0 ? edge : bend, draw.clipX0 );
        int         x1 = Min( ( area > 0 ? bend : edge ) - 1, draw.clipX1 );
        unsigned    value[VALUES];

        if ( x0 > x1 ) {
            continue;
        }
        for ( i = 0; i < VALUES; i++ ) {
            value[i] = from->v[i] * ONE + ONE / 2 + stepX[i] * ( x0 - from->x ) + stepY[i] * ( y - from->y );
        }
        row( p, x0, y, x1 - x0 + 1, value, stepX );
    }
}

void Raster_Polygon( const unsigned long *word )
{
    int         code = *word >> 24;
    int         gouraud = ( code & CODE_GOURAUD ) != 0;
    int         count = code & CODE_QUAD ? 4 : 3, i;
    unsigned    clut = 0;
    corner_t    corners[4];
    paint_t     paint;
    unsigned long colour = *word++;

    for ( i = 0; i < count; i++ ) {
        if ( i > 0 && gouraud ) {
            colour = *word++;
        }
        SetColour( &corners[i], colour );
        SetPlace( &corners[i], *word++ );
        if ( code & CODE_TEXTURE ) {
            SetTexel( &corners[i], *word );
            if ( i == 0 ) {
                clut = *word >> 16;
            } else if ( i == 1 ) {                      // the page stays for what comes after
                draw.mode = ( draw.mode & ~MODE_PAGE ) | ( *word >> 16 & MODE_PAGE );
            }
            word++;
        } else {
            corners[i].v[TEX_U] = corners[i].v[TEX_V] = 0;
        }
    }
    SetPaint( &paint, code, clut );
    Triangle( &paint, &corners[0], &corners[1], &corners[2], gouraud );
    if ( count == 4 ) {
        Triangle( &paint, &corners[1], &corners[2], &corners[3], gouraud );
    }
}

/* ===== Lines ===== */

// n / d to the nearest whole number, a half down
static int NearestDown( int n, int d )
{
    int twice = 2 * n + d - 1;

    return twice >= 0 ? twice / ( 2 * d ) : -( ( -twice + 2 * d - 1 ) / ( 2 * d ) );
}

// one dot for each step along the longer side, both ends included
static void Segment( const paint_t *p, const corner_t *a, const corner_t *b )
{
    static const int    noStep[VALUES];
    int                 dx, dy, steps, i, k;

    if ( a->x > b->x ) {
        const corner_t *t = a;

        a = b;
        b = t;
    }
    dx = b->x - a->x;
    dy = b->y - a->y;
    if ( dx >= 1024 || dy >= 512 || dy <= -512 ) {
        return;
    }
    steps = Max( dx, Max( dy, -dy ) );
    for ( i = 0; i <= steps; i++ ) {
        int         x = a->x + ( steps ? NearestDown( dx * i, steps ) : 0 );
        int         y = a->y + ( steps ? NearestDown( dy * i, steps ) : 0 );
        unsigned    value[VALUES] = { 0 };

        if ( x < draw.clipX0 || x > draw.clipX1 || y < draw.clipY0 || y > draw.clipY1 ) {
            continue;
        }
        for ( k = RED; k <= BLUE; k++ ) {
            value[k] = a->v[k] * ONE + ONE / 2 + ( steps ? ( b->v[k] - a->v[k] ) * ONE / steps * i : 0 );
        }
        RowGouraud( p, x, y, 1, value, noStep );
    }
}

void Raster_Line( const unsigned long *word, int length )
{
    const unsigned long *end = word + length;
    int                 code = *word >> 24;
    corner_t            from, to;
    paint_t             paint;

    SetPaint( &paint, code & ~CODE_TEXTURE, 0 );
    SetColour( &from, *word++ );
    SetPlace( &from, *word++ );
    while ( word < end && !( ( code & CODE_QUAD ) && ( *word & 0xF000F000 ) == 0x50005000 ) ) {
        to = from;
        if ( code & CODE_GOURAUD ) {
            SetColour( &to, *word++ );
        }
        SetPlace( &to, *word++ );
        Segment( &paint, &from, &to );
        from = to;
    }
}

/* ===== Rectangles ===== */

void Raster_Rectangle( const unsigned long *word )
{
    static const int    sizes[4] = { 0, 1, 8, 16 };
    static const int    step[VALUES] = { 0, 0, 0, ONE, 0 };
    int                 code = *word >> 24;
    int                 w = sizes[code >> 3 & 3], h = w;
    int                 x, y, x0, x1, last, i;
    unsigned            clut = 0, value[VALUES];
    corner_t            corner;
    paint_t             paint;

    SetColour( &corner, *word++ );
    SetPlace( &corner, *word++ );
    x = Signed11( corner.x );
    y = Signed11( corner.y );
    corner.v[TEX_U] = corner.v[TEX_V] = 0;
    if ( code & CODE_TEXTURE ) {
        SetTexel( &corner, *word );
        clut = *word++ >> 16;
    }
    if ( w == 0 ) {
        w = *word & 0x3FF;
        h = *word >> 16 & 0x1FF;
    }
    SetPaint( &paint, code, clut );
    paint.dither = 0;
    x0 = Max( x, draw.clipX0 );
    x1 = Min( x + w - 1, draw.clipX1 );
    last = Min( y + h - 1, draw.clipY1 );
    if ( x0 > x1 ) {
        return;
    }
    for ( i = 0; i < VALUES; i++ ) {
        value[i] = corner.v[i] * ONE;
    }
    value[TEX_U] += ( x0 - x ) * ONE;
    for ( i = Max( y, draw.clipY0 ); i <= last; i++ ) {
        value[TEX_V] = ( corner.v[TEX_V] + i - y ) * ONE;
        rows[0][paint.texture]( &paint, x0, i, x1 - x0 + 1, value, step );
    }
}
