// mapshops.h -- the symbols on the maps for inns, shops and the like (mapshops.c)
#ifndef MAPSHOPS_H
#define MAPSHOPS_H

#include "mapdraw.h"
#include "mappage.h"

#define SHOP_SYMBOL     11                      // dots of a symbol, across and down, with its dark edge
#define SYMBOL_STEP     ( SHOP_SYMBOL - 1 )     // from one to the next: they share an edge

// One symbol, each of its dots by x by of the picture of w x h; its upper left corner at x, z.
void MapShops_Symbol( unsigned *dots, int w, int h, service_t service, int x, int z, int by );

// Those of a room, onto its map; to->shops says which.
void MapShops_Draw( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );
void MapShops_DrawOnto( mapPage_t *page, int left, int top, const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );   // of a map that lies there on a page
void MapShops_Forget( void );                   // before the first room of a page
int  MapShops_Covers( int x0, int y0, int x1, int y1 );     // whether one of those drawn since then, or of MapShops_Draw, lies in this rectangle
unsigned MapShops_In( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part );      // a bit for each service that has one there
// The part of a room with all of its symbols in it, when those are told that the player has not seen yet.
viewRoom_t MapShops_Widen( const mapDrawing_t *how, const mapView_t *view, const viewRoom_t *room, viewRoom_t part );

const char *MapShops_Name( service_t service );             // for the legend (maplegend.c)

#endif
