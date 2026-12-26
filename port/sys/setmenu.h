// setmenu.h -- what the pages of the settings menu draw with (setmenu.c), and the pages that are more than a list of options (statemenu.c, achievemenu.c, modmenu.c)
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
int  SetMenu_DrawLines( int x, int y, int lines, int letters, const char *text );        // so many at most, broken between words; how many it took
int  SetMenu_DrawSymbol( int x, int y, int symbol );       // of the button that is this one on the port's pages (Actions_Number): its width, or 0
int  SetMenu_SymbolWidth( int symbol );
void SetMenu_DrawWindow( int x, int y, int w, int h );
void SetMenu_DrawCursor( int x, int y, int w, int frame );
void SetMenu_DrawArrow( int x, int y, int up );             // there is more above (up) or below
void SetMenu_DrawHeading( const char *title, int y );       // in a list, with a line behind it
void SetMenu_ReadPicture( unsigned char *to, int w, int h );
void SetMenu_Shrink( unsigned char *to, int w, int h, const unsigned *from, int stride, int fullW, int fullH );
void SetMenu_DrawPicture( int x, int y, int wide, int high, const unsigned char *from, int w, int h );

#define FACE_W          24                      // the pictures of the game's save screen: Rudy, Jack, Cecilia and Cecilia in her other clothes
#define FACE_H          32
// The same two into a picture of w x h dots, by x by of them for each of the console's. wide and high are the console's.
void SetMenu_WriteFace( unsigned *dots, int w, int h, int x, int y, int by, int look );
void SetMenu_WriteWindow( unsigned *dots, int w, int h, int x, int y, int by, int wide, int high );
void SetMenu_DrawFace( int x, int y, int look, int lines );         // so many lines of it, from the top
int  SetMenu_PageJump( int at, int by, int rows, int page );        // where a list's cursor comes to, a page further (1) or back (-1)

#define TONE_MOVE       1100
#define TONE_CHANGE     1650
#define TONE_NO         300

/* ===== The save states ===== */

enum { STATES_STAY, STATES_BACK, STATES_DONE };             // DONE: the whole menu closes

void StateMenu_Open( void );
void StateMenu_Draw( int frame );
int  StateMenu_Press( unsigned pressed );

/* ===== The achievements (achievemenu.c), in the same way ===== */

void AchieveMenu_Open( int isList );                         // of the two pages
void AchieveMenu_Draw( int frame );
int  AchieveMenu_Press( unsigned pressed );                 // every frame, also when nothing is pressed
void AchieveMenu_Close( void );                             // the menu is closed, whatever the page was doing

/* ===== The mods (modmenu.c), in the same way ===== */

void ModMenu_Open( void );
void ModMenu_Draw( int frame );
const char *ModMenu_Title( void );                          // the open mod's name, when that has a page of its own
int  ModMenu_Press( unsigned pressed );                     // every frame, also when nothing is pressed
void ModMenu_Close( void );                                 // the menu is closed, whatever the page was doing

#endif
