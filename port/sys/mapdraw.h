// mapdraw.h -- a map of a place of the game, drawn into a picture (mapdraw.c)
#ifndef MAPDRAW_H
#define MAPDRAW_H

#include "../include/mapview.h"

typedef enum { LOOK_TILES, LOOK_FLAT, LOOK_MIXED, LOOKS } mapLook_t;

typedef struct {
    unsigned            *dots;                  // 0xAARRGGBB, alpha 0 where there is nothing
    int                 w, h;
    int                 size;                   // dots for a tile, 1 to 16
    int                 left, top;              // which dot of the whole part's map the picture's first one is
    int                 mark;                   // how large a door is at least, in dots; the leader goes by it too
    int                 line;                   // the edges around them
    mapLook_t           look;
    const unsigned char *seen;                  // a bit for each tile of the part, row by row; NULL: all of it is shown
} mapDrawing_t;

// part: the room or the house that is drawn, view->bounds or another one of the same map
void MapDraw( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );

#endif
