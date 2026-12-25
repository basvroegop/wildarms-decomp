// dots.h -- how one dot is made: the texel, the light on it, dithering, blending. For raster.c, which draws the console's
// picture, and finer.c, which draws the same with more dots.
#ifndef PORT_DOTS_H
#define PORT_DOTS_H

#include "../sys/port.h"
#include "raster.h"

#define INLINE          static inline __attribute__(( always_inline ))

typedef enum { TEX_4BIT, TEX_8BIT, TEX_15BIT, TEX_NONE, TEX_COUNT } texture_t;

typedef struct {
    int     x, y;
    int     v[5];                       // the running values: r, g, b, u, v
    int     fractionX, fractionY;       // of x and y, in 65536ths of a dot; 0 when it is not known (corners.h)
} corner_t;

enum { RED, GREEN, BLUE, TEX_U, TEX_V, VALUES };

#define FINE_W          ( VRAM_W * FINE_MOST )
#define AT_ONCE         8                       // dots that finer.c works on together

// where rows are put together; each thread that draws has its own
typedef struct {
    unsigned short  texels[FINE_W + AT_ONCE] __attribute__(( aligned( 16 ) ));      // finer.c
    unsigned short  lit[FINE_W + AT_ONCE] __attribute__(( aligned( 16 ) ));
    int             across[2][FINE_W];
    unsigned short  colours[VRAM_W], from[VRAM_W];                                  // raster.c
} rowSpace_t;

// how the dots of a primitive are made, and which may change
typedef struct {
    int                     clipX0, clipY0, clipX1, clipY1;     // the last ones included
    unsigned                mask;               // command E6 (raster.h)
    rowSpace_t              *space;
    texture_t               texture;
    int                     raw, semi, blend, dither;
    unsigned short          (*memory)[VRAM_W];  // the video memory with the texture
    const unsigned short    *clut;
    int                     pageX, pageY;
    int                     andU, orU, andV, orV;   // the texture window
    unsigned short          *fine;              // the dots of the finer picture, or of what finer.c draws into instead of it,
    int                     fineStride, fineBy; // and how they lie
} paint_t;

static const int ditherTable[4][4] = {
    { -4,  0, -3,  1 },
    {  2, -2,  3, -1 },
    { -3,  1, -4,  0 },
    {  3, -1,  2, -2 }
};

INLINE unsigned Texel( const paint_t *p, texture_t texture, unsigned u, unsigned v )
{
    const unsigned short *line;

    u = ( u & p->andU ) | p->orU;
    v = ( v & p->andV ) | p->orV;
    line = p->memory[p->pageY + v];                          // a page is 256 high and starts at 0 or 256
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
    if ( ( p->mask & 2 ) && ( *dot & 0x8000 ) ) {
        return;
    }
    if ( semi ) {
        r = Blend( p->blend, *dot & 31, r );
        g = Blend( p->blend, *dot >> 5 & 31, g );
        b = Blend( p->blend, *dot >> 10 & 31, b );
    }
    *dot = r | g << 5 | b << 10 | high | ( p->mask & 1 ) << 15;
}

#endif
