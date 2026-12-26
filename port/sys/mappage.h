// mappage.h -- a screen of the port's own over the game's picture, for the large map, all rooms and the world (mappage.c)
#ifndef MAPPAGE_H
#define MAPPAGE_H

#include "mapdraw.h"

#define PAGE_LINE       14                      // of the console's dots: the line at the bottom that names the buttons

typedef struct {
    unsigned    *dots;                          // what is drawn on, w x h
    int         w, h;                           // dots, of which by make one of the console's
    int         by;
    int         below;                          // dots that the legend takes at the bottom, above the lines (maplegend.h)
    unsigned    held, pressed;                  // the buttons: now, and those that were not held a frame ago. BUTTON_CROSS is the player's "Accept", and
                                                // so on (Actions_Roles)
    int         frames;                         // that the page has been open
    unsigned    uses;                           // the buttons that do something on it, in the same way; one of the map's among them does not close it
} mapPage_t;

typedef enum {
    PAGE_STAYS,
    PAGE_CLOSES,
    PAGE_TO_GAME,                               // it closes too, and the game is to see the buttons
    PAGE_BACK, PAGE_ON                          // from one map to another (largemap.c)
} pageEnd_t;

int  MapPage_Open( mapPage_t *page );           // holds the game; 0 when the screen shows nothing that a page could lie over
void MapPage_Clear( mapPage_t *page );          // the game's picture, dark
pageEnd_t MapPage_Show( mapPage_t *page );      // to the screen, for one frame, and what the player did
void MapPage_Close( pageEnd_t end );            // the game goes on

// The game's letters, or the picture of the player's button for what SYMBOL_CROSS and so on do on a page, from x, y on; where the next thing goes.
int  MapPage_Write( mapPage_t *page, int x, int y, const char *text );
int  MapPage_Button( mapPage_t *page, int x, int y, int symbol );
void MapPage_CloseButton( mapPage_t *page, int x, int y );  // the last on the line: the one that closes it, and "Close"
void MapPage_Line( mapPage_t *page );           // a dark strip at the bottom to write on, from MapPage_LineTop on
void MapPage_Strip( mapPage_t *page, int from, int end );   // rows of the page with nothing on them any more, darker than its background
int  MapPage_LineTop( const mapPage_t *page );
// At the edges of its upper h dots: there is more. covers: whether something to be read lies in a rectangle, which no arrow is put on; or NULL.
typedef int covers_t( int x0, int y0, int x1, int y1 );
void MapPage_Arrows( mapPage_t *page, int h, int left, int right, int up, int down, covers_t *covers );
void MapPage_Arrow( mapPage_t *page, int x, int y, int toX, int toY );       // one of those by itself, its point at x, y
void MapPage_PutDot( mapPage_t *page, int x, int y, unsigned colour );
int  MapPage_Counters( mapPage_t *page, int x );            // of the chests, at the top; where they end

unsigned MapPage_Over( unsigned dot, unsigned behind );     // a dot of a map over what is behind it
unsigned MapPage_Unseen( unsigned dot );                    // of ground that nobody has seen, where nothing is behind it

// The counters that are to be there, of two at most: the chests, and what is hidden when that is marked too.
typedef struct {
    markKind_t  kind;
    char        text[12];                       // "1/29"
} counter_t;

int MapPage_ReadCounters( counter_t counters[2] );

#endif
