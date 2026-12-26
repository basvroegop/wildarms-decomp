// controller.h -- what "Controller Config." with the port's rows (port/game/controller.c) and what those rows are for (port/sys/forward.c,
// battlespeed.c, minimap.c, quicksave.c) need of each other. Buttons are numbers here, as in that screen, or bits as in port.h
#ifndef PORT_CONTROLLER_H
#define PORT_CONTROLLER_H

extern int  controllerOpen;                         // the screen is open: its buttons are for no other use
unsigned Controller_Needs( unsigned buttons );      // those of them that are the only button of one of the game's actions

// The six actions of the game, in the order of its screen (port/sys/actions.c), each with two buttons by number or 0
enum { ACTION_MENU, ACTION_TOOLS, ACTION_ACCEPT, ACTION_CANCEL, ACTION_ROLE, ACTION_DASH, ACTIONS };
typedef int actionButtons_t[ACTIONS][2];

extern int  ownActions, actionButtons[ACTIONS][2];  // settings: the player has chosen, and what
int  Actions_Chosen( actionButtons_t to );          // that choice; 0 when there is none, and the save's count
void Actions_Choose( const actionButtons_t chosen );
int  Actions_AreSound( const actionButtons_t of );  // each has a button, one of the game's, and only "Dash" shares one
int  Controller_Read( actionButtons_t to );         // those the running game has in force
#define NUMBER_IS_GAMES( n )    ( ( n ) >= 1 && ( n ) <= 12 && ( n ) != 10 && ( n ) != 11 )     // the last one the game knows is 12; L3 and R3 are its too, but it has no picture of them

// For the port's own pages, on which cross is "Accept", circle "Cancel", square "Tools" and triangle "Menu", whichever buttons those are
void Actions_Now( actionButtons_t to );             // in force: the player's, else the save's, else the game's
unsigned Actions_Roles( unsigned held );            // what these buttons are there
unsigned Actions_Buttons( unsigned roles );         // all buttons that are one of these there
int  Actions_Number( int symbol );                  // the button to be shown for this one; 0: none is left for it

int  Buttons_DrawExtra( int number, unsigned char picture[12][40] );
void ButtonArt_Colours( unsigned short *to );
int  Forward_FoundButton( void );
int  Settings_Default( const int *value );
extern int  speedButtons[2], quickSaveButtons[2], quickLoadButtons[2];
extern int  largeMap, smallMap, mapButtons[2];

#endif
