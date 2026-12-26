// zoomed.h -- the field from nearer or farther (zoomed.c), for port/game/zoom.c, which makes its list, and for wide.c and raster.c
#ifndef PORT_ZOOMED_H
#define PORT_ZOOMED_H

#include "../sys/port.h"

// Places are those of the list's shapes, in the console's dots.
typedef struct {
    double          left, top;                  // what lies at the picture's upper left corner. Its first row is the console's row 0, which the
                                                // game leaves black
    double          by;                         // so many dots of the screen's for one of these
    int             x0, y0, x1, y1;             // nothing is seen beyond these, the last ones left out; for a window round the leader
    int             isDirect;                   // each shape goes on the stage by itself: a ground that leans has no dots to be kept even
    unsigned short  colour;                     // where nothing is drawn
    const void      *follows;                   // shapes of the screen's that belong to a place of the field, and how far they move with it
    int             followsSize, followsX, followsY;
} zoomView_t;

// Where a part of the list lies. A part of the ground is moved by x, y, and only the dots from x0, y0 to x1 - 1, y1 - 1 of it are drawn. One of
// the screen has its size there, whatever the zoom: x, y and the others are dots of the screen's then.
typedef struct {
    int     isOnScreen;
    int     x, y, x0, y0, x1, y1;
} zoomPart_t;

#define ZOOMED_WIDEST   1000                    // dots of the list that a picture may show side by side
#define ZOOMED_HIGHEST  490

void Zoomed_Begin( const zoomView_t *view );    // the next picture's
int  Zoomed_AddPart( const zoomPart_t *part );  // its number
void Zoomed_Add( const unsigned long *word, int length, int part, int kind );       // one command, in the order of drawing. kind: Wide_KindOf
void Zoomed_End( void );                        // the list is complete

int  Zoomed_IsThere( void );                    // the picture that is drawn now has one
void Zoomed_Draw( void );                       // at the place of the field in the game's list
void Zoomed_Forget( void );
void Zoomed_Say( stageRange_t *range );         // where its view stands
int  Zoomed_Follows( const unsigned long *word, int *x, int *y );
void Zoomed_Paint( int second, int row0, int row1 );    // these rows of the stage

#endif
