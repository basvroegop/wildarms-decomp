// largemap.h -- the maps that lie over the whole picture and hold the game: of a room (largemap.c), of the world (mapworld.c)
#ifndef LARGEMAP_H
#define LARGEMAP_H

#include "mapdraw.h"

// how: the look, what is marked, and what has been seen of the map; the rest is worked out here
void LargeMap_Run( const mapView_t *view, const mapDrawing_t *how );
void MapWorld_Run( const mapView_t *view );

// Where a map of size dots begins that shows so many of all: the middle in its middle, but never beyond the edges.
int  LargeMap_First( int middle, int dots, int all );

#endif
