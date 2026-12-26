// finer.h -- drawing into the finer picture (finer.c), for raster.c
#ifndef PORT_FINER_H
#define PORT_FINER_H

#include "dots.h"

// Whether all corners are on whole dots, for all that is known.
INLINE int IsWhole( const corner_t *c, int count )
{
    int i, fraction = 0;

    for ( i = 0; i < count; i++ ) {
        fraction |= c[i].fractionX | c[i].fractionY;
    }
    return !fraction;
}

// The corners are the console's, in its dots. fromFine: the texture is a picture that lies in the finer one as well.
void Finer_Polygon( const paint_t *p, const corner_t *corners, int count, int gouraud, int fromFine );
void Finer_Triangles( const paint_t *p, const corner_t *corners, int count, int gouraud, int fromFine );    // also an upright rectangle
void Finer_Line( const paint_t *p, const corner_t *from, const corner_t *to );
// count of the console's dots from x, y to the right, as blocks: of one colour (5 bits each), or with the texels they come from
void Finer_FlatRow( const paint_t *p, int x, int y, int count, int r, int g, int b );
void Finer_BlockRow( const paint_t *p, int x, int y, int count, const unsigned short *colour, const unsigned short *from );

#endif
