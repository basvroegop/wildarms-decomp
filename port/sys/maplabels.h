// maplabels.h -- what is in the chests, written beside their marks on the large map (maplabels.c)
#ifndef MAPLABELS_H
#define MAPLABELS_H

#include "mapdraw.h"

// A rectangle in dots of the whole part's map: x1 and z1 not included.
typedef struct {
    int x0, z0, x1, z1;
} labelSpace_t;

// Reads the contents and finds a place in space for each label. to: the drawing, at left and top 0; by: dots for one of the console's.
void MapLabels_Place( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part, const labelSpace_t *space, int by );
// Onto a picture of w x h dots, where the whole part's map begins at x, z; only for the marks in what is shown of it.
void MapLabels_Draw( unsigned *dots, int w, int h, int x, int z, const labelSpace_t *shown );

#endif
