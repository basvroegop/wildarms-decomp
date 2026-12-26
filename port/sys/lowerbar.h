// lowerbar.h -- the bar at the top of the second screen (lowerbar.c), for lower.c and lowertouch.c
#ifndef SYS_LOWERBAR_H
#define SYS_LOWERBAR_H

#include "lowerpage.h"

// "whole" is the sheet of the whole screen everywhere here; the bar takes the first rows of it.
int  LowerBar_Choose( const lowerSheet_t *whole );       // which bar there is to be by the setting and the battery: how high it is now, in the screen's dots, or 0
void LowerBar_Frame( void );                            // in each frame of the game: what is dark now, and whether a first tap still waits
unsigned LowerBar_Key( const lowerSheet_t *whole );      // a number for all that is on it now
void LowerBar_Draw( const lowerSheet_t *whole );
lowerSpot_t LowerBar_At( const lowerSheet_t *whole, int x, int y );      // a dark button is none

int  LowerBar_Has( lowerOn_t what );                    // one of its buttons
void LowerBar_Down( lowerOn_t what );                   // a finger has come down on that, there or on a page: a first tap on another button is taken back
void LowerBar_Tap( lowerOn_t what );
void LowerBar_Disarm( void );                           // the page is another one

#endif
