// setmenu.h -- what the pages of the settings menu draw with (setmenu.c), and the page of the save states (statemenu.c)
#ifndef SYS_SETMENU_H
#define SYS_SETMENU_H

/* ===== The look: 320 x 240 dots, each a block of them where the game's picture is finer ===== */

#define ROW_H           16
#define LIST_X          16                      // the window with the list
#define LIST_Y          34
#define LIST_W          288

typedef enum { PUT, MIX, DARKEN } blend_t;      // over what is there; half of each; less light
enum { WHITE = 1, GREY = 6, HEADING_COLOUR = 3 };       // the game's numbers for the letters' colours

void SetMenu_Dot( int x, int y, unsigned colour, blend_t blend );
void SetMenu_DrawText( int x, int y, int colour, const char *text );
void SetMenu_DrawWindow( int x, int y, int w, int h );
void SetMenu_DrawCursor( int x, int y, int w, int frame );
void SetMenu_DrawArrow( int x, int y, int up );             // there is more above (up) or below
void SetMenu_ReadPicture( unsigned char *to, int w, int h );
void SetMenu_DrawPicture( int x, int y, int wide, int high, const unsigned char *from, int w, int h );

#define TONE_MOVE       1100
#define TONE_CHANGE     1650
#define TONE_NO         300

/* ===== The save states ===== */

enum { STATES_STAY, STATES_BACK, STATES_DONE };             // DONE: the whole menu closes

void StateMenu_Open( void );
void StateMenu_Draw( int frame );
int  StateMenu_Press( unsigned pressed );

#endif
