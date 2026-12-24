// controller.h -- what "Controller Config." with fast forward's rows (port/game/controller.c) and fast forward itself
// (port/sys/forward.c) need of each other. Buttons are numbers here, as in that screen, or bits as in port.h
#ifndef PORT_CONTROLLER_H
#define PORT_CONTROLLER_H

extern int  controllerOpen;                         // the screen is open: its buttons are for no other use
unsigned Controller_Needs( unsigned buttons );      // those of them that are the only button of one of the game's actions

int  Buttons_DrawExtra( int number, unsigned char picture[12][40] );
void ButtonArt_Colours( unsigned short *to );
int  Forward_FoundButton( void );
int  Settings_Default( const int *value );
extern int  forwardSpeed, forwardButtons[2][2];

#endif
