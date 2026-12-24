// mapdraw.h -- a map of a place of the game, drawn into a picture (mapdraw.c)
#ifndef MAPDRAW_H
#define MAPDRAW_H

#include "../include/mapview.h"
#include "trail.h"

typedef enum { LOOK_TILES, LOOK_FLAT, LOOK_MIXED, LOOKS } mapLook_t;

#define MAP_SIZE_MOST   64                      // dots for a tile

// a place where the party has stood and which no door leads to on foot: behind a jump, off a platform
typedef struct {
    int x, z, height;                           // in dots of the map
} mapStart_t;

typedef struct {
    unsigned            *dots;                  // 0xAARRGGBB, alpha 0 where there is nothing
    int                 w, h;
    int                 size;                   // dots for a tile, up to MAP_SIZE_MOST
    int                 left, top;              // which dot of the whole part's map the picture's first one is
    int                 mark;                   // how large the leader's arrow and a door are, in dots; 0: neither is drawn
    int                 line;                   // the edges around them
    mapLook_t           look;
    int                 plain;                  // as dark as the game has it: else a dark place is made lighter
    const unsigned char *seen;                  // a bit for each tile of the map, seenCols to a row; NULL: all of it is shown
    int                 seenCols;
    int                 chests, people;         // whether they are marked
    const trail_t       *trail;                 // NULL: none is drawn
    const mapStart_t    *starts;                // startCount of them
    int                 startCount;
} mapDrawing_t;

// part: the room or the house that is drawn, view->bounds or another one of the same map
void MapDraw( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );
// For LOOK_FLAT and LOOK_MIXED: whether the leader stands on ground that one gets to neither from a door nor from the starts.
int  MapDraw_IsNewGround( const mapView_t *view, const viewRoom_t *part, const mapStart_t *starts, int startCount );

void MapDraw_Forget( void );                    // the tiles kept from earlier drawings: the game may have changed their colours

#endif
