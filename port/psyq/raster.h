// raster.h -- drawing polygons, lines and rectangles into video memory (raster.c), for libgpu.c
#ifndef PORT_RASTER_H
#define PORT_RASTER_H

// what the drawing commands work with; commands E1 to E6 set it
typedef struct {
    int         clipX0, clipY0, clipX1, clipY1;     // the dots that may change, the last ones included
    int         ofsX, ofsY;                         // added to every corner
    unsigned    mode;                               // E1: texture page, blending, dithering
    unsigned    window;                             // E2: texture window
    unsigned    mask;                               // E6: bit 0 sets bit 15 of every dot, bit 1 keeps dots that have it
} drawState_t;

extern drawState_t draw;                        // libgpu.c

// word points at the command (0x20 and up), length is its number of words
void Raster_Polygon( const unsigned long *word );
void Raster_Line( const unsigned long *word, int length );
void Raster_Rectangle( const unsigned long *word );

#endif
