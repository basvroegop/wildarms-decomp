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
#include <string.h>
#include "port.h"
#include "raster.h"
#include "dots.h"
#include "finer.h"
#include "laid.h"
#include "corners.h"
#include "middle.h"
#include "zoomed.h"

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

static unsigned short   (*memory)[VRAM_W] = vram;       // where the textures are, and where the dots go
static rowSpace_t       spaces[ROWS_THREADS];           // the first is the game's thread's

/* ===== A row of dots ===== */

// Texels as they are, one for each dot, which is what nearly all of the field consists of: the way through Row for them, without
// what it does for light and blending. "keep": dots whose bit 15 is set stay.
INLINE void Copy( const paint_t *p, unsigned short *dot, int count, unsigned u, unsigned v, texture_t texture, int keep )
{
    const unsigned short    *line = p->memory[p->pageY + v];
    const unsigned          set = ( p->mask & 1 ) << 15;
    int                     i;

    for ( i = 0; i < count; i++ ) {
        const unsigned  at = ( u + i ) & 0xFF;
        const unsigned  texel = texture == TEX_4BIT ? p->clut[line[( p->pageX + ( at >> 2 ) ) & ( VRAM_W - 1 )] >> ( at & 3 ) * 4 & 0xF]
                                : p->clut[line[( p->pageX + ( at >> 1 ) ) & ( VRAM_W - 1 )] >> ( at & 1 ) * 8 & 0xFF];

        if ( texel && !( keep && dot[i] & 0x8000 ) ) {
            dot[i] = texel | set;
        }
    }
}

// whether a row of a textured primitive of one colour is that simple
INLINE int IsCopy( const paint_t *p, const unsigned *value, const int *step )
{
    return !p->semi && step[TEX_U] == ONE && step[TEX_V] == 0 && p->andU == 0xFF && p->andV == 0xFF
           && ( p->raw || ( !p->dither && value[RED] >> FRACTION == 0x80 && value[GREEN] >> FRACTION == 0x80
                            && value[BLUE] >> FRACTION == 0x80 ) );
}

// Draws count dots from x to the right. value holds the running values at the first dot, step what a dot adds. texture,
// gouraud and block (into the finer picture as well, port/sys/fine.c) are constants in each caller, so each kind of row
// gets its own loop.
INLINE void Row( const paint_t *p, int x, int y, int count, const unsigned *value, const int *step, texture_t texture,
                 int gouraud, int block )
{
    unsigned short  *colours = p->space->colours, *from = p->space->from;
    unsigned short  *dot = &p->memory[y][x], *start = dot, *end = dot + count;
    const int       *dither = ditherTable[y & 3];
    unsigned        red = value[RED], green = value[GREEN], blue = value[BLUE];
    unsigned        u = value[TEX_U], v = value[TEX_V];

    if ( texture == TEX_NONE && !gouraud ) {            // one colour
        int r = red >> ( FRACTION + 3 ), g = green >> ( FRACTION + 3 ), b = blue >> ( FRACTION + 3 );

        if ( block ) {
            Finer_FlatRow( p, x, y, count, r, g, b );
        }
        if ( !p->semi && !p->mask ) {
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
    if ( ( texture == TEX_4BIT || texture == TEX_8BIT ) && !gouraud && !block && IsCopy( p, value, step ) ) {
        u = u >> FRACTION & 0xFF;
        v = v >> FRACTION & 0xFF;
        if ( p->mask & 2 ) {
            Copy( p, dot, count, u, v, texture, 1 );
        } else {
            Copy( p, dot, count, u, v, texture, 0 );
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
                if ( block ) {
                    colours[dot - start] = tr | tg << 5 | tb << 10;
                }
            }
            if ( block ) {
                from[dot - start] = texel;
            }
        }
        if ( gouraud ) {
            red += step[RED];
            green += step[GREEN];
            blue += step[BLUE];
        }
    }
    if ( block && texture != TEX_NONE ) {
        Finer_BlockRow( p, x - count, y, count, colours, from );
    }
}

typedef void row_t( const paint_t *p, int x, int y, int count, const unsigned *value, const int *step );

#define ROW( name, texture, gouraud, block )                                                                        \
    static void name( const paint_t *p, int x, int y, int count, const unsigned *value, const int *step )           \
    {                                                                                                               \
        Row( p, x, y, count, value, step, texture, gouraud, block );                                                \
    }

ROW( RowFlat4, TEX_4BIT, 0, 0 )
ROW( RowFlat8, TEX_8BIT, 0, 0 )
ROW( RowFlat15, TEX_15BIT, 0, 0 )
ROW( RowFlat, TEX_NONE, 0, 0 )
ROW( RowGouraud4, TEX_4BIT, 1, 0 )
ROW( RowGouraud8, TEX_8BIT, 1, 0 )
ROW( RowGouraud15, TEX_15BIT, 1, 0 )
ROW( RowGouraud, TEX_NONE, 1, 0 )

ROW( BlocksFlat4, TEX_4BIT, 0, 1 )
ROW( BlocksFlat8, TEX_8BIT, 0, 1 )
ROW( BlocksFlat15, TEX_15BIT, 0, 1 )
ROW( BlocksFlat, TEX_NONE, 0, 1 )
ROW( BlocksGouraud4, TEX_4BIT, 1, 1 )
ROW( BlocksGouraud8, TEX_8BIT, 1, 1 )
ROW( BlocksGouraud15, TEX_15BIT, 1, 1 )
ROW( BlocksGouraud, TEX_NONE, 1, 1 )

#define WIDE_SCREEN     512                     // drawing for a screen of 640 x 480: that is fine enough as it is
#define HIGH_SCREEN     256

typedef enum { DOTS, DOTS_AND_BLOCKS } sink_t;     // the console's video memory, or the finer picture as well

static row_t *const rows[2][2][TEX_COUNT] = {
    { { RowFlat4, RowFlat8, RowFlat15, RowFlat }, { RowGouraud4, RowGouraud8, RowGouraud15, RowGouraud } },
    { { BlocksFlat4, BlocksFlat8, BlocksFlat15, BlocksFlat }, { BlocksGouraud4, BlocksGouraud8, BlocksGouraud15, BlocksGouraud } }
};

INLINE int IsFiner( void )
{
    return fineBy > 1 && draw.part != DRAW_CONSOLE && draw.part != DRAW_ZOOMED;
}

/* ===== What a primitive is painted with ===== */

static unsigned short   wrapped[256];           // a colour table that goes on at the other side of video memory

static int              isApart;                // into a memory that nobody else draws in (Raster_DrawApart)
static int              set;                    // which of the pictures the draw area is, for Laid_Add; -1: none of them

// A picture of 320 dots, or something else: a texture that is made, or a screen of 640 x 480.
static void FindSet( void )
{
    int height = draw.clipY1 - draw.clipY0;

    if ( isApart ) {
        set = -1;
    } else if ( draw.part == DRAW_MIDDLE ) {
        set = LAID_MIDDLE;
    } else if ( draw.part == DRAW_ZOOMED ) {
        set = LAID_ZOOMED + ( draw.clipY0 >= ZOOMED_TOP + ZOOMED_ROWS );
    } else if ( draw.part == DRAW_STAGE ) {
        set = LAID_STAGE + ( draw.clipY0 >= VRAM_H + STAGE_STEP );
    } else {
        set = draw.clipX1 >= PICTURES_W || draw.clipY1 >= PICTURES_H || height >= HIGH_SCREEN ? -1
              : LAID_CONSOLE + Stage_Second( draw.clipY0, draw.clipY1 );
    }
}

static int              isAtOnce;               // it cannot wait: its colour table will not

static void SetPaint( paint_t *p, int code, unsigned clut )
{
    int                     depth = draw.mode >> 7 & 3;

    FindSet();
    isAtOnce = 0;
    p->clipX0 = draw.clipX0;
    p->clipY0 = draw.clipY0;
    p->clipX1 = draw.clipX1;
    p->clipY1 = draw.clipY1;
    p->mask = draw.mask;
    p->space = &spaces[0];
    p->memory = memory;
    p->clut = NULL;
    p->fine = fineDots;
    p->fineStride = fineStride;
    p->fineBy = fineBy;
    p->texture = !( code & CODE_TEXTURE ) ? TEX_NONE : depth == 0 ? TEX_4BIT : depth == 1 ? TEX_8BIT : TEX_15BIT;
    p->raw = ( code & CODE_TEXTURE ) && ( code & CODE_RAW );
    p->semi = ( code & CODE_SEMI ) != 0;
    p->blend = draw.mode >> 5 & 3;
    p->dither = ( draw.mode & MODE_DITHER ) && !noDither;
    p->pageX = ( draw.mode & 0xF ) * 64;
    p->pageY = ( draw.mode >> 4 & 1 ) * 256;
    if ( p->texture == TEX_4BIT || p->texture == TEX_8BIT ) {
        int x = ( clut & 0x3F ) * 16, i;
        int row = clut >> 6 & 0x1FF, goesOn = p->texture == TEX_8BIT && x + 256 > VRAM_W;       // at the left
        const unsigned short *line = memory[row];

        isAtOnce = goesOn || ( x < PICTURES_W && row < PICTURES_H );
        if ( isAtOnce ) {
            Laid_Read( 0, row, VRAM_W - 1, row );
        }
        p->clut = &line[x];
        if ( goesOn ) {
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

struct drawScale_s drawScale;

// x and y are places before the scale. Among the dots of DRAW_ZOOMED finer.c draws such a shape, for its rules let it have any size.
static void Scale( corner_t *c, double x, double y )
{
    x = x * drawScale.by + drawScale.x;
    y = y * drawScale.by + drawScale.y;
    c->x = (int)( x + 4096 ) - 4096;                    // rounded down
    c->y = (int)( y + 4096 ) - 4096;
    c->fractionX = ( x - c->x ) * 65536;
    c->fractionY = ( y - c->y ) * 65536;
}

static int IsScaled( void )
{
    return drawScale.by != 0 && draw.part != DRAW_CONSOLE;
}

static finer_t BeginFiner( const box_t *box, int flat, int fromFine );

static finer_t BeginScaled( paint_t *p, const box_t *box, int fromFine )
{
    if ( draw.part != DRAW_ZOOMED ) {
        return BeginFiner( box, 0, fromFine );
    }
    p->fine = vram[0];
    p->fineStride = VRAM_W;
    p->fineBy = 1;
    return FINER_SCALED;
}

static void SetPlace( corner_t *c, const unsigned long *word )
{
    if ( IsScaled() ) {
        Scale( c, Signed11( *word ), Signed11( *word >> 16 ) );
        return;
    }
    c->x = Signed11( *word ) + draw.ofsX;
    c->y = Signed11( *word >> 16 ) + draw.ofsY;
    c->fractionX = c->fractionY = 0;
    if ( IsFiner() ) {
        Corner_Find( word, &c->fractionX, &c->fractionY );
    }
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

/* ===== The finer picture ===== */

// The part of the texture page these corners show, the last texels included.
static box_t TextureBox( const paint_t *p, const corner_t *c, int count, int outside )
{
    int     u0 = 255, v0 = 255, u1 = 0, v1 = 0, i;
    box_t   box;

    for ( i = 0; i < count; i++ ) {
        u0 = Min( u0, c[i].v[TEX_U] );
        v0 = Min( v0, c[i].v[TEX_V] );
        u1 = Max( u1, c[i].v[TEX_U] - outside );
        v1 = Max( v1, c[i].v[TEX_V] - outside );
    }
    if ( u1 > 255 || v1 > 255 || p->orU || p->orV || p->andU != 0xFF || p->andV != 0xFF ) {
        u0 = v0 = 0;
        u1 = v1 = 255;
    }
    box.x0 = p->pageX + u0;
    box.y0 = p->pageY + v0;
    box.x1 = p->pageX + u1;
    box.y1 = p->pageY + v1;
    return box;
}

// On the stage, a texture that lies in the game's picture is taken from the stage as well: from the wider one.
static void TakeFromStage( paint_t *p, const corner_t *c, int count, int outside )
{
    if ( draw.part == DRAW_MIDDLE && p->texture == TEX_15BIT && p->pageX < 320 ) {
        box_t box = TextureBox( p, c, count, outside );

        if ( box.x1 < 320 ) {
            Middle_TakePicture( box.y0, box.y1, &p->pageX, &p->pageY );
        }
        return;
    }
    if ( draw.part == DRAW_STAGE && p->texture == TEX_15BIT && p->pageX < 320 ) {
        box_t box = TextureBox( p, c, count, outside );

        if ( box.x1 < 320 && box.y1 < PICTURES_H ) {
            p->pageX += draw.stageX;
            p->pageY += Stage_Down( Stage_Second( box.y0, box.y1 ) ) - draw.stageRise;
        }
    }
}

// Whether the texture of these corners is one of the pictures, or has finer dots. Then it is ready to be read. from: at least all that is read.
static int IsFromPicture( const paint_t *p, const corner_t *c, int count, int outside, box_t *from, int *isFine )
{
    int shift = p->texture == TEX_4BIT ? 2 : p->texture == TEX_8BIT ? 1 : 0;

    *isFine = 0;
    if ( p->texture == TEX_NONE ) {
        return 0;
    }
    *from = TextureBox( p, c, count, outside );
    if ( p->texture == TEX_15BIT && IsFiner() && from->x0 >= 0 && from->x1 < VRAM_W && Fine_Any( from->x0, from->y0, from->x1, from->y1 ) ) {
        *isFine = 1;                                    // it was drawn, not loaded
        Laid_Read( from->x0 & ~15, from->y0 & ~15, from->x1 | 15, from->y1 | 15 );
        Fine_Need( from->x0, from->y0, from->x1, from->y1 );
    }
    // a texel more, for one may be rounded up; and a page goes round after 256
    from->x0 = from->x1 - p->pageX == 255 ? p->pageX : p->pageX + ( ( from->x0 - p->pageX ) >> shift );
    from->x1 = p->pageX + ( Min( from->x1 - p->pageX + 1, 255 ) >> shift );
    from->y0 = from->y1 - p->pageY == 255 ? p->pageY : from->y0;
    from->y1 = Min( from->y1 + 1, p->pageY + 255 );
    if ( from->x1 >= VRAM_W ) {                         // so does video memory
        from->x0 = 0;
        from->x1 = VRAM_W - 1;
    }
    if ( !*isFine && from->y1 < VRAM_H && ( from->x0 >= PICTURES_W || from->y0 >= PICTURES_H ) ) {
        return 0;
    }
    Laid_Read( from->x0, from->y0, from->x1, from->y1 );
    return 1;
}

// An upright rectangle whose texels are as large as the dots (or one is left over, as in tiles at the end of a page): a flat
// picture, which stays on whole dots even when more is known of its corners. One without a texture may be a face of a model.
static int IsFlat( const paint_t *p, const corner_t *c, int count, int gouraud )
{
    int w = c[1].x - c[0].x, h = c[2].y - c[0].y;
    int du = c[1].v[TEX_U] - c[0].v[TEX_U], dv = c[2].v[TEX_V] - c[0].v[TEX_V];

    if ( count != 4 || c[0].x != c[2].x || c[1].x != c[3].x || c[0].y != c[1].y || c[2].y != c[3].y ) {
        return 0;
    }
    if ( p->texture == TEX_NONE ) {
        return !gouraud && IsWhole( c, count );
    }
    w = w < 0 ? -w : w;
    h = h < 0 ? -h : h;
    du = du < 0 ? -du : du;
    dv = dv < 0 ? -dv : dv;
    return ( du == w || du == w - 1 ) && ( dv == h || dv == h - 1 ) && c[0].v[TEX_U] == c[2].v[TEX_U]
           && c[1].v[TEX_U] == c[3].v[TEX_U] && c[0].v[TEX_V] == c[1].v[TEX_V] && c[2].v[TEX_V] == c[3].v[TEX_V];
}

static void LayTiles( int x0, int y0, int x1, int y1, int before )
{
    const box_t box = { x0, y0, x1, y1 };
    laid_t      *l = Laid_Add( set, TILES, &box );

    l->count = before;
}

// box: what a primitive may cover, in and out: the same within the draw area. 0: nothing of it.
static int Clip( box_t *box )
{
    box->x0 = Max( box->x0, draw.clipX0 );
    box->y0 = Max( box->y0, draw.clipY0 );
    box->x1 = Min( box->x1, draw.clipX1 );
    box->y1 = Min( box->y1, draw.clipY1 );
    return box->x0 <= box->x1 && box->y0 <= box->y1;
}

// Before the primitive is drawn, or laid down.
static finer_t BeginFiner( const box_t *box, int flat, int fromFine )
{
    if ( !IsFiner() ) {
        return FINER_NOT;
    }
    if ( draw.part < DRAW_STAGE
         && ( draw.clipX1 - draw.clipX0 >= WIDE_SCREEN || draw.clipY1 - draw.clipY0 >= HIGH_SCREEN ) ) {
        return FINER_COARSE;
    }
    if ( flat && !fromFine ) {
        if ( draw.part == DRAW_MIDDLE ) {
            return FINER_BLOCKS;
        }
        return Fine_Flat( box->x0, box->y0, box->x1, box->y1 ) ? FINER_BLOCKS : FINER_NOT;
    }
    if ( set < 0 ) {
        Fine_Need( box->x0, box->y0, box->x1, box->y1 );
    } else {
        Fine_NeedLater( box->x0, box->y0, box->x1, box->y1, LayTiles );
    }
    return fromFine ? FINER_FROM_FINE : FINER_DRAWN;
}

// A shape that goes into one of the pictures is laid down, and drawn with the others of its picture (port/sys/laid.c). Others are drawn at once:
static void Lay( kind_t kind, const paint_t *p, const corner_t *corners, int count, int gouraud, finer_t finer, const box_t *box, const box_t *from );

/* ===== Polygons ===== */

// the first whole x at or to the right of the edge a..b, on line y; a is above b
static int EdgeAt( const corner_t *a, const corner_t *b, int y )
{
    int n = ( b->x - a->x ) * ( y - a->y );
    int d = b->y - a->y;

    return a->x + ( n >= 0 ? ( n + d - 1 ) / d : -( -n / d ) );
}

static void Triangle( const paint_t *p, const corner_t *c0, const corner_t *c1, const corner_t *c2, int gouraud, sink_t sink )
{
    const corner_t  *top = c0, *mid = c1, *low = c2, *from, *t;
    row_t           *row = rows[sink][gouraud][p->texture];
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
    if ( left > p->clipX1 || right <= p->clipX0 || top->y > p->clipY1 || low->y <= p->clipY0 ) {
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

    last = Min( low->y - 1, p->clipY1 );
    for ( y = Max( top->y, p->clipY0 ); y <= last; y++ ) {
        int         edge = EdgeAt( top, low, y );
        int         bend = y < mid->y ? EdgeAt( top, mid, y ) : EdgeAt( mid, low, y );
        int         x0 = Max( area > 0 ? edge : bend, p->clipX0 );
        int         x1 = Min( ( area > 0 ? bend : edge ) - 1, p->clipX1 );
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

static box_t PolygonBox( const corner_t *c, int count )
{
    box_t   box = { c[0].x, c[0].y, c[0].x, c[0].y };
    int     i;

    for ( i = 1; i < count; i++ ) {
        box.x0 = Min( box.x0, c[i].x );
        box.y0 = Min( box.y0, c[i].y );
        box.x1 = Max( box.x1, c[i].x );                 // one more than whole dots cover, for a corner with a fraction
        box.y1 = Max( box.y1, c[i].y );
    }
    return box;
}

static void Polygon( const unsigned long *word )
{
    int         code = *word >> 24;
    int         gouraud = ( code & CODE_GOURAUD ) != 0;
    int         count = code & CODE_QUAD ? 4 : 3, i;
    unsigned    clut = 0;
    corner_t    corners[4];
    paint_t     paint;
    finer_t     finer;
    box_t       box, from;
    int         isFrom, isFine;
    unsigned long colour = *word++;

    for ( i = 0; i < count; i++ ) {
        if ( i > 0 && gouraud ) {
            colour = *word++;
        }
        SetColour( &corners[i], colour );
        SetPlace( &corners[i], word++ );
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
    TakeFromStage( &paint, corners, count, 0 );
    box = PolygonBox( corners, count );
    if ( !Clip( &box ) ) {
        return;
    }
    isFrom = IsFromPicture( &paint, corners, count, 0, &from, &isFine );
    finer = IsScaled() ? BeginScaled( &paint, &box, isFine ) : BeginFiner( &box, IsFlat( &paint, corners, count, gouraud ), isFine );
    Lay( POLYGON, &paint, corners, count, gouraud, finer, &box, isFrom ? &from : NULL );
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

        if ( x < p->clipX0 || x > p->clipX1 || y < p->clipY0 || y > p->clipY1 ) {
            continue;
        }
        for ( k = RED; k <= BLUE; k++ ) {
            value[k] = a->v[k] * ONE + ONE / 2 + ( steps ? ( b->v[k] - a->v[k] ) * ONE / steps * i : 0 );
        }
        RowGouraud( p, x, y, 1, value, noStep );
    }
}

static void Line( const unsigned long *word, int length )
{
    const unsigned long *end = word + length;
    int                 code = *word >> 24;
    corner_t            from, to;
    paint_t             paint;

    SetPaint( &paint, code & ~CODE_TEXTURE, 0 );
    SetColour( &from, *word++ );
    SetPlace( &from, word++ );
    while ( word < end && !( ( code & CODE_QUAD ) && ( *word & 0xF000F000 ) == 0x50005000 ) ) {
        to = from;
        if ( code & CODE_GOURAUD ) {
            SetColour( &to, *word++ );
        }
        SetPlace( &to, word++ );
        {
            corner_t    corners[2] = { from, to };
            box_t       box = PolygonBox( corners, 2 );

            box.x0--;
            box.y0--;
            box.x1++;
            box.y1++;
            if ( Clip( &box ) ) {
                Lay( LINE, &paint, corners, 2, 1, BeginFiner( &box, 0, 0 ), &box, NULL );
            }
        }
        from = to;
    }
}

/* ===== Rectangles ===== */

// w x h dots from the corner on, which has the first texel
static void Sprite( const paint_t *p, const corner_t *corner, int w, int h, sink_t sink )
{
    static const int    step[VALUES] = { 0, 0, 0, ONE, 0 };
    int                 x0 = Max( corner->x, p->clipX0 ), x1 = Min( corner->x + w - 1, p->clipX1 );
    int                 last = Min( corner->y + h - 1, p->clipY1 ), i;
    unsigned            value[VALUES];

    if ( x0 > x1 ) {
        return;
    }
    for ( i = 0; i < VALUES; i++ ) {
        value[i] = corner->v[i] * ONE;
    }
    value[TEX_U] += ( x0 - corner->x ) * ONE;
    for ( i = Max( corner->y, p->clipY0 ); i <= last; i++ ) {
        value[TEX_V] = ( corner->v[TEX_V] + i - corner->y ) * ONE;
        rows[sink][0][p->texture]( p, x0, i, x1 - x0 + 1, value, step );
    }
}

static void Rectangle( const unsigned long *word )
{
    static const int    sizes[4] = { 0, 1, 8, 16 };
    int                 code = *word >> 24;
    int                 w = sizes[code >> 3 & 3], h = w, i;
    unsigned            clut = 0;
    corner_t            corner, corners[4];
    paint_t             paint;
    finer_t             finer;
    box_t               box, from;
    int                 isFrom, isFine, x = Signed11( word[1] ), y = Signed11( word[1] >> 16 );

    SetColour( &corner, *word++ );
    SetPlace( &corner, word++ );
    corner.x = Signed11( corner.x - draw.stageX ) + draw.stageX;
    corner.y = Signed11( corner.y - draw.stageY ) + draw.stageY;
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
    box.x0 = corner.x;
    box.y0 = corner.y;
    box.x1 = corner.x + w - 1;
    box.y1 = corner.y + h - 1;
    for ( i = 0; i < 4; i++ ) {
        corners[i] = corner;
        corners[i].x += i % 2 * w;
        corners[i].y += i / 2 * h;
        corners[i].v[TEX_U] += i % 2 * w;
        corners[i].v[TEX_V] += i / 2 * h;
    }
    if ( IsScaled() ) {
        for ( i = 0; i < 4; i++ ) {
            Scale( &corners[i], x + i % 2 * w, y + i / 2 * h );
        }
        box = PolygonBox( corners, 4 );
    }
    if ( !Clip( &box ) ) {
        return;
    }
    TakeFromStage( &paint, corners, 4, 1 );
    isFrom = IsFromPicture( &paint, corners, 4, 1, &from, &isFine );
    if ( IsScaled() ) {
        Lay( POLYGON, &paint, corners, 4, 0, BeginScaled( &paint, &box, isFine ), &box, isFrom ? &from : NULL );
        return;
    }
    finer = BeginFiner( &box, 1, isFine );
    Lay( SPRITE, &paint, corners, 4, 0, finer, &box, isFrom ? &from : NULL );
}

/* ===== Now or later ===== */

static void Paint( const laid_t *l, const paint_t *p )
{
    const corner_t  *c = l->corners;
    sink_t          sink = l->finer == FINER_BLOCKS ? DOTS_AND_BLOCKS : DOTS;

    if ( l->finer == FINER_DRAWN || l->finer == FINER_FROM_FINE ) {
        if ( l->kind == LINE ) {
            Finer_Line( p, &c[0], &c[1] );
        } else {
            Finer_Polygon( p, c, l->count, l->gouraud, l->finer == FINER_FROM_FINE );
        }
    }
    if ( l->finer == FINER_SCALED ) {
        Finer_Triangles( p, c, l->count, l->gouraud, 0 );
        return;
    }
    if ( l->isFinerOnly ) {
        return;
    }
    switch ( l->kind ) {
    case LINE:
        Segment( p, &c[0], &c[1] );
        break;
    case SPRITE:
        Sprite( p, c, c[3].x - c[0].x, c[3].y - c[0].y, sink );
        break;
    default:
        Triangle( p, &c[0], &c[1], &c[2], l->gouraud, sink );
        if ( l->count == 4 ) {
            Triangle( p, &c[1], &c[2], &c[3], l->gouraud, sink );
        }
        break;
    }
}

void Raster_Paint( const laid_t *l, int firstRow, int lastRow, int who )
{
    paint_t paint;

    firstRow = Max( firstRow, l->box.y0 );
    lastRow = Min( lastRow, l->box.y1 );
    if ( l->kind == TILES ) {
        Fine_Copy( l->box.x0, firstRow, l->box.x1, lastRow );
        return;
    }
    if ( l->kind == ZOOMED ) {
        Zoomed_Paint( l->count, firstRow, lastRow );
        return;
    }
    paint = l->paint;
    paint.clipY0 = Max( paint.clipY0, firstRow );
    paint.clipY1 = Min( paint.clipY1, lastRow );
    paint.space = &spaces[who];
    Paint( l, &paint );
}

// from: what it reads, when that is a picture or has finer dots; else NULL.
static void Lay( kind_t kind, const paint_t *p, const corner_t *corners, int count, int gouraud, finer_t finer, const box_t *box, const box_t *from )
{
    laid_t  now, *l = &now;
    int     isNow = set < 0 || isAtOnce || ( from && IsTouching( from, box ) );     // it may take dots it has drawn itself

    if ( isNow && !isApart ) {
        Laid_Change( box->x0, box->y0, box->x1, box->y1 );
    }
    if ( isNow ) {
        now.box = *box;
        now.kind = kind;
    } else {
        l = Laid_Add( set, kind, box );
        if ( from ) {
            Laid_Reads( set, from );
        }
    }
    l->finer = finer;
    l->isFinerOnly = draw.part == DRAW_MIDDLE && fineBy > 1 && finer != FINER_BLOCKS;
    l->count = count;
    l->gouraud = gouraud;
    l->paint = *p;
    memcpy( l->corners, corners, count * sizeof( *corners ) );
    if ( isNow ) {
        Raster_Paint( l, 0, VRAM_ALL - 1, 0 );
        if ( finer == FINER_COARSE ) {
            Fine_Coarse( box->x0, box->y0, box->x1, box->y1 );
        }
    }
}

void Raster_LayZoomed( int second, const box_t *box )
{
    laid_t *l;

    set = LAID_STAGE + second;
    if ( fineBy > 1 ) {
        Fine_NeedLater( box->x0, box->y0, box->x1, box->y1, LayTiles );
    }
    l = Laid_Add( set, ZOOMED, box );
    l->count = second;
}

/* ===== Any of them ===== */

static void Shape( const unsigned long *word, int length )
{
    int code = *word >> 24;

    if ( code < 0x40 ) {
        Polygon( word );
    } else if ( code < 0x60 ) {
        Line( word, length );
    } else {
        Rectangle( word );
    }
}

void Raster_Draw( const unsigned long *word, int length )
{
    if ( middleTakes ) {
        Middle_Take( word, length );
    }
    Shape( word, length );
}

// Not vram, but another memory of the same size, by the console's rules.
void Raster_DrawIn( unsigned short (*other)[VRAM_W], const unsigned long *word, int length )
{
    drawState_t before = draw;

    draw.part = DRAW_CONSOLE;
    memory = other;
    Raster_Draw( word, length );
    memory = vram;
    draw = before;
}

// The same, but it is there when this returns, and nothing else changes.
void Raster_DrawApart( unsigned short (*other)[VRAM_W], const unsigned long *word, int length )
{
    drawState_t before = draw;

    draw.part = DRAW_CONSOLE;
    memory = other;
    isApart = 1;
    Shape( word, length );
    isApart = 0;
    memory = vram;
    draw = before;
}
