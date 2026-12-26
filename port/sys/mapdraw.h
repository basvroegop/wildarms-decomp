// mapdraw.h -- a map of a place of the game, drawn into a picture (mapdraw.c)
#ifndef MAPDRAW_H
#define MAPDRAW_H

#include "../include/mapview.h"
#include "trail.h"

typedef enum { LOOK_TILES, LOOK_FLAT, LOOKS } mapLook_t;

// How much a dot of the map covers what is behind it: 0 nothing, MAP_COVERS or more all of it, MAP_UNSEEN half
#define MAP_COVERS      0x80
#define MAP_UNSEEN      0x60

#define MAP_FLOOR       0x5070A8                // the ground of LOOK_FLAT

#define MAP_SIZE_MOST   64                      // dots for a tile

// a place where the party has stood and which no door leads to on foot: behind a jump, off a platform
typedef struct {
    int x, z, height;                           // in dots of the map
} mapStart_t;

typedef struct {
    unsigned            *dots;                  // 0xAARRGGBB, AA as above
    int                 w, h;
    int                 size;                   // dots for a tile, up to MAP_SIZE_MOST
    int                 left, top;              // which dot of the whole part's map the picture's first one is
    int                 mark;                   // how large the leader's arrow and a door are, in dots; 0: neither is drawn
    int                 line;                   // the edges around them
    mapLook_t           look;
    int                 plain;                  // as dark as the game has it: else a dark place is made lighter
    const unsigned char *seen;                  // a bit for each tile of the map, seenCols to a row; NULL: all of it has been seen
    int                 seenCols;
    int                 whole;                  // 1: what has not been seen is there too, see-through; its doors, chests and people as well
    int                 chests, hidden, people; // whether they are marked
    int                 shops, symbol;          // MAPSHOPS_*, and the dots for one of their symbols' dots (mapshops.h)
    const trail_t       *trail;                 // NULL: none is drawn
    const mapStart_t    *starts;                // startCount of them
    int                 startCount;
    int                 apart;                  // 1: for the second screen. Its tiles have another size, and are kept beside the others. Whoever walks about, the
                                                // leader and the people, is not among the signs then: lowermap.c puts them on it itself
} mapDrawing_t;

// part: the room or the house that is drawn, view->bounds or another one of the same map
void MapDraw( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );
// In two steps: only the ground, and what is marked on it over a picture that has the ground.
void MapDraw_Ground( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );
void MapDraw_Signs( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );
// For LOOK_FLAT: whether the leader stands on ground that one gets to neither from a door nor from the starts.
int  MapDraw_IsNewGround( const mapView_t *view, const viewRoom_t *part, const mapStart_t *starts, int startCount );

// One mark by itself, size x size dots and an edge of line dots around it, its upper left corner at x, z of a picture of w x h dots.
void MapDraw_Mark( unsigned *dots, int w, int h, markKind_t kind, int x, int z, int size, int line );
// The leader's arrow, a dot of the trail (steps ago) and a door of w x h dots, their middle at x, z of the drawing.
void MapDraw_Leader( const mapDrawing_t *to, int x, int z, int direction );
void MapDraw_LeaderAt( const mapDrawing_t *to, float x, float z, int direction );    // of the second screen: a place between two dots counts
void MapDraw_PersonAt( const mapDrawing_t *to, float x, float z );
void MapDraw_Step( const mapDrawing_t *to, int x, int z, int size, int ago );
void MapDraw_Door( const mapDrawing_t *to, int x, int z, int w, int h );
// Where in the drawing the middle of one of the map's marks is; 0 when it is not drawn.
int  MapDraw_MarkPlace( const mapDrawing_t *to, const viewRoom_t *part, const viewMark_t *mark, int *x, int *z );

// What the map of this part has on it, for the legend: a door that is marked, a step of the trail, ground that has not been seen.
int  MapDraw_HasDoor( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );
int  MapDraw_HasStep( const mapDrawing_t *to, const viewRoom_t *part );
int  MapDraw_HasUnseen( const mapDrawing_t *to, const viewRoom_t *part );

void MapDraw_Forget( void );                    // the tiles kept from earlier drawings: the game may have changed their colours

#endif
