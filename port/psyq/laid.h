// laid.h -- shapes that are laid down to be drawn later (port/sys/laid.c), as raster.c makes and draws them
#ifndef PORT_LAID_H
#define PORT_LAID_H

#include "dots.h"

typedef struct {
    int     x0, y0, x1, y1;                     // dots of the console's, the last ones included
} box_t;

typedef enum {
    POLYGON, LINE, SPRITE,
    TILES,                                      // no shape: tiles of the finer picture begin with the console's dots (Fine_NeedLater)
    ZOOMED                                      // nor this: the field's picture that zoomed.c has made is put on the stage
} kind_t;

// With a higher resolution every primitive is also drawn into the finer picture (port/sys/fine.c), and here is said how:
typedef enum {
    FINER_NOT,                                  // there is none, nothing of it can be seen, or it needs nothing of its own
    FINER_COARSE,                               // the finer picture just takes over the console's dots
    FINER_BLOCKS,                               // the console's dots as blocks
    FINER_DRAWN,                                // drawn with more dots (finer.c)
    FINER_FROM_FINE,                            // the same, and its texture is a picture that has more dots as well
    FINER_SCALED                                // not for the finer picture: larger or smaller among the console's dots (zoomed.c)
} finer_t;

typedef struct {
    box_t       box;                            // the dots it may change
    kind_t      kind;
    finer_t     finer;
    int         isFinerOnly;                    // nobody reads the console's dots of it
    int         count, gouraud;                 // of the corners; TILES: what they were before
    paint_t     paint;
    corner_t    corners[4];
} laid_t;

// The two pictures of the game's in the console's video memory, the same two on the stage, the one between two of a battle's, and the field from
// nearer or farther (zoomed.c), which becomes a part of those on the stage.
enum { LAID_CONSOLE, LAID_STAGE = 2, LAID_MIDDLE = 4, LAID_ZOOMED = 6, LAID_SETS = 8 };

laid_t *Laid_Add( int set, kind_t kind, const box_t *box );     // room for one more; the caller fills in the rest
void Laid_Reads( int set, const box_t *box );       // the last one's texture is a picture, or has finer dots
void Raster_LayZoomed( int second, const box_t *box );       // all of the zoomed picture goes to these dots of the stage
void Raster_Paint( const laid_t *l, int firstRow, int lastRow, int who );   // the part of it in these rows; who: of the threads

INLINE int IsTouching( const box_t *a, const box_t *b )
{
    return a->x0 <= b->x1 && b->x0 <= a->x1 && a->y0 <= b->y1 && b->y0 <= a->y1;
}

INLINE void WidenBox( box_t *box, const box_t *by )
{
    box->x0 = Min( box->x0, by->x0 );
    box->y0 = Min( box->y0, by->y0 );
    box->x1 = Max( box->x1, by->x1 );
    box->y1 = Max( box->y1, by->y1 );
}

#endif
