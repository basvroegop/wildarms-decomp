// touch.h -- buttons on the screen of a phone or a tablet (touch.c)
//
// All of it is for the window's thread (window.c), which has the fingers and draws, but Touch_TakeTap, which is for the game's.
#ifndef SYS_TOUCH_H
#define SYS_TOUCH_H

// The settings. When there are buttons: while no controller plays, always, or never. How large: small, normal, large. How much of the game shows through them: little,
// normal, much.
enum { TOUCH_ALONE, TOUCH_ALWAYS, TOUCH_NEVER };
extern int  touchMode, touchSize, touchGlass;

int  Touch_ChooseScreen( const char *text );                // --touch-screen=DPI[,LEFT,TOP,RIGHT,BOTTOM]: as if this were such a phone, with so many dots taken at its edges
int  Touch_IsPossible( void );                              // on this system

void Touch_SetScreen( int w, int h, double dpi, const int edges[4] );       // in dots; edges: that something else has, left, top, right, bottom
void Touch_SetPicture( int x, int y, int w, int h, int side );      // where the 320 x 240 dots of the port's menus are, and how wide the black strip beside the game is
int  Touch_Update( int othersPlay );                        // a controller or a keyboard; whether the buttons are there now
int  Touch_IsShown( void );
void Touch_ThumbRoom( int *top, int *bottom );

typedef enum { TOUCH_DOWN, TOUCH_MOVE, TOUCH_UP } touchEvent_t;

void Touch_Finger( long long id, touchEvent_t what, int x, int y, unsigned now );       // in dots; now: microseconds
void Touch_LetGo( void );                                   // of everything
unsigned Touch_Buttons( unsigned now );                     // held now (BUTTON_ of port.h)
int  Touch_TakeTap( int *x, int *y );                       // on one of the port's menus since the last look, in its 320 x 240 dots

int  Touch_HasChanged( void );                              // since the last question: it is to be drawn again
int  Touch_Grid( int *w, int *h );                          // the picture's size in cells; how many of the screen's dots each is
void Touch_Draw( unsigned *to, unsigned held );             // 0xAARRGGBB for each cell
void Touch_Sides( int *left, int *leftEnd, int *right, int *rightEnd );     // the columns that have something

#endif
