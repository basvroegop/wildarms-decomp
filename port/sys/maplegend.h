// maplegend.h -- what the signs on the large maps mean (maplegend.c)
#ifndef MAPLEGEND_H
#define MAPLEGEND_H

#include "mapdraw.h"
#include "mappage.h"
#include "mapshops.h"

// In the order of the legend. A set of them is an unsigned, a bit for each.
typedef enum {
    SIGN_PARTY, SIGN_CHOSEN, SIGN_PARTYS_ROOM, SIGN_WAYS, SIGN_DOOR, SIGN_KNOWN, SIGN_UNKNOWN, SIGN_CHEST, SIGN_OPEN_CHEST, SIGN_HIDDEN,
    SIGN_FASTDRAW, SIGN_LOOSE, SIGN_DONE, SIGN_PERSON, SIGN_TRAIL,
    SIGN_FAINT, SIGN_BLUISH,                    // not seen yet, on the map of a room and among all rooms
    SIGN_MORE,
    SIGN_SHOPS, SIGNS = SIGN_SHOPS + SERVICES
} sign_t;

int  MapLegend_IsOpen( void );
int  MapLegend_Look( const mapPage_t *page );           // cross opens and closes it; 1 when it has done so now
int  MapLegend_Button( mapPage_t *page, int x, int y ); // on the line with the buttons; where the next thing goes

// Those on the map of a part of the place, seen or whole, and what is switched on: all but SIGN_FAINT and what only one of the pages has.
unsigned MapLegend_Of( const mapDrawing_t *how, const mapView_t *view, const viewRoom_t *part );
unsigned MapLegend_OfCounters( void );                  // and those of the counters at the top

// While it is open: the console's dots that it takes, and onto the page, the last line ending at bottom.
int  MapLegend_Height( const mapPage_t *page, unsigned signs );
void MapLegend_Draw( mapPage_t *page, unsigned signs, int bottom );

#endif
