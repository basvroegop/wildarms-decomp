// largemap.h -- the maps that lie over the whole picture and hold the game: of a room (largemap.c), of all rooms (maprooms.c), of the
// world (mapworld.c)
#ifndef LARGEMAP_H
#define LARGEMAP_H

#include "mapdraw.h"
#include "mappage.h"
#include "seen.h"

// how: the look, what is marked, and what has been seen of the map; the rest is worked out here
void LargeMap_Run( const mapView_t *view, const mapDrawing_t *how );
void MapWorld_Run( const mapView_t *view, seenMap_t *explored );
// To the second screen, while the party walks about: what the maps are drawn from (lowermap.c). It is read until the game goes on.
void Lower_SeeMap( const mapView_t *view, seenMap_t *seen, const mapDrawing_t *how );
void MapWorld_Signs( const mapView_t *view, seenMap_t *seen, const mapDrawing_t *to, int by, int isNew );
void MapWorld_Explore( const mapView_t *view, seenMap_t *explored );         // the party is there now
void MapWorld_ReadAhead( void );                // what the page tells of the places, a bit in each frame

// The two that LargeMap_Run goes to and fro between, on a page that is open. They end when the player leaves them: PAGE_BACK, PAGE_ON.
pageEnd_t LargeMap_ShowRoom( mapPage_t *page, const mapView_t *view, const mapDrawing_t *how, int isPartys );   // view->bounds
pageEnd_t MapRooms_Show( mapPage_t *page, const mapView_t *view, const mapDrawing_t *how );
int  MapRooms_HasMore( const mapView_t *view, const mapDrawing_t *how );        // there is another room to show than the party's

// Around the rooms among all of them, and the lines from door to door; the legend has them as well.
#define FRAME_CHOSEN    0xF8F8F8
#define FRAME_PARTY     0xF83020
#define WAY             0x9090A0
#define WAY_CHOSEN      0xFFE070

// The part of a room that is shown: all of it, or what has been seen; that can be nothing, x1 <= x0.
viewRoom_t LargeMap_PartOf( const viewRoom_t *room, const mapDrawing_t *how );
// Where a map of size dots begins that shows so many of all: the middle in its middle, but never beyond the edges.
int  LargeMap_First( int middle, int dots, int all );

#endif
