// lowertouch.h -- fingers on the second screen (lowertouch.c), for its pages
#ifndef SYS_LOWERTOUCH_H
#define SYS_LOWERTOUCH_H

#include "lowerpage.h"

typedef struct {
    lowerOn_t   what;                           // a button: ON_BACK, ON_YES, ON_PREVIOUS and what follows
    int         x, y, w, h;                     // in the screen's dots
    const char  *name;                          // NULL: the usual one
    int         number;
} lowerButton_t;

unsigned LowerTouch_Key( void );                // a number for how the buttons look now
int  LowerTouch_IsPressed( lowerOn_t what );
lowerSpot_t LowerTouch_Pressed( void );         // where a tap would be, if the finger were lifted now
int  LowerTouch_PressedLine( void );            // of a list; -1: none
void LowerTouch_DrawButton( const lowerSheet_t *to, const lowerButton_t *button );

// lower.c, in each frame of the game. 1: a finger is there, so somebody looks at it. isBlack: it only wakes the screen
int  LowerTouch_Frame( const lowerSheet_t *whole, const lowerPage_t *page, int isBlack );

void LowerTouch_Forget( void );                 // the second screen has gone

#endif
