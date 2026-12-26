// raster.h -- drawing polygons, lines and rectangles into video memory (raster.c), for libgpu.c
#ifndef PORT_RASTER_H
#define PORT_RASTER_H

#include "../sys/port.h"

// Without a wider picture everything is drawn once. With one (wide.c) what goes into the game's picture is drawn once by
// the console's rules alone, and once more on the stage, which has the finer dots as well. And a picture between two of the game's
// (middle.c) is drawn from what was drawn into the one the window shows.
// The field from nearer or farther is drawn into rows of its own first, from which it is put on the stage (zoomed.c).
typedef enum { DRAW_USUAL, DRAW_CONSOLE, DRAW_STAGE, DRAW_MIDDLE, DRAW_ZOOMED } drawPart_t;

// what the drawing commands work with; commands E1 to E6 set it
typedef struct {
    int         clipX0, clipY0, clipX1, clipY1;     // the dots that may change, the last ones included
    int         ofsX, ofsY;                         // added to every corner
    unsigned    mode;                               // E1: texture page, blending, dithering
    unsigned    window;                             // E2: texture window
    unsigned    mask;                               // E6: bit 0 sets bit 15 of every dot, bit 1 keeps dots that have it
    drawPart_t  part;
    int         stageX, stageY;                     // DRAW_STAGE and DRAW_MIDDLE: this is in ofsX and ofsY for the place on the stage
    int         stageRise;                          // so many rows of stageY are less than usual
} drawState_t;

extern drawState_t draw;                        // libgpu.c

// for DRAW_ZOOMED and DRAW_STAGE, unless "by" is 0: a corner's place times that, and then x and y are added
extern struct drawScale_s {
    double      by, x, y;
} drawScale;                                    // raster.c

// What goes into a picture is not drawn before somebody looks at it, or changes video memory: port/sys/laid.c.
// a polygon, line or rectangle: word points at the command (0x20 to 0x7F), length is its number of words
void Raster_Draw( const unsigned long *word, int length );

// The same by the console's rules alone, with another video memory in the place of vram; the state stays as it was.
void Raster_DrawApart( unsigned short (*memory)[VRAM_W], const unsigned long *word, int length );
void Raster_DrawIn( unsigned short (*memory)[VRAM_W], const unsigned long *word, int length );

#endif
