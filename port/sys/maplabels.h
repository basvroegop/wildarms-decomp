// maplabels.h -- words written beside marks on a map: what is in the chests, what the towns are called (maplabels.c)
#ifndef MAPLABELS_H
#define MAPLABELS_H

#include "mapdraw.h"

// A rectangle in dots of the whole part's map: x1 and z1 not included.
typedef struct {
    int x0, z0, x1, z1;
} labelSpace_t;

// by: dots for one of the console's; mark, line: as in mapDrawing_t; farthest: from a mark to its label, in the console's dots
void MapLabels_Begin( int by, int mark, int line, int farthest );
int  MapLabels_Number( void );                              // another one than before: somebody has begun anew
void MapLabels_Avoid( int x, int z, int half );             // no label lies over this square
// A label, and its mark that no label lies over. Of a town that the player does not know yet it is see-through.
void MapLabels_Add( const char *text, int x, int z, markKind_t kind );
void MapLabels_AddIn( const char *text, int x, int z, markKind_t kind, int letters );       // in another colour (LETTERS_DONE)
void MapLabels_Name( int length );                          // of the last one's letters so many are the name; the others are numbers, which
void MapLabels_ShowNumbers( int areShown );                 // come and go without a label finding another place. They are there at first
void MapLabels_Services( unsigned services );               // the last one gets the symbols of these under its text (mapshops.h)
void MapLabels_Arrange( const labelSpace_t *space );        // finds a place in space for each of them

// All of it for the chests of a room. Reads the contents and finds a place in space for each label. to: the drawing, at left and top 0; by: dots for one of the console's.
void MapLabels_Place( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part, const labelSpace_t *space, int by );
// Onto a picture of w x h dots, where the whole part's map begins at x, z; only for the marks in what is shown of it.
void MapLabels_Draw( unsigned *dots, int w, int h, int x, int z, const labelSpace_t *shown );
int  MapLabels_Covers( int x0, int y0, int x1, int y1 );    // whether a label or its mark lies in this part of that picture

#endif
