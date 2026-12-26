// ui.h -- buttons and a list, for a controller, touch, a mouse and the keyboard alike
//
// Each picture is made anew by the page (pages.c), which calls Ui_Button and so on for all that it shows. What the player did since the last one is told before that with
// Ui_Press, Ui_Point and Ui_Wheel; the button it was about gives 1 this once. Without a pointer one thing always has the focus, and goes from one to the next by where they lie.
#ifndef SETUP_UI_H
#define SETUP_UI_H

typedef enum { PRESS_UP, PRESS_DOWN, PRESS_LEFT, PRESS_RIGHT, PRESS_PAGE_UP, PRESS_PAGE_DOWN, PRESS_FIRST, PRESS_LAST, PRESS_ACCEPT, PRESS_BACK, PRESS_EXTRA,
    PRESS_NEXT, PRESS_BEFORE } press_t;
typedef enum { POINT_MOVES, POINT_DOWN, POINT_UP, POINT_LEAVES } point_t;
typedef enum { DEVICE_POINTER, DEVICE_KEYS, DEVICE_PAD, DEVICE_PAD_SONY } device_t;
typedef enum { BUTTON_PLAIN, BUTTON_MAIN, BUTTON_FLAT, BUTTON_CHOICE, BUTTON_CHOSEN, BUTTON_TICK, BUTTON_TICKED } button_t;
                                                                            // the last four: one out of several, with a ring before it; yes or no, with a box

#define INK             0x1F2328
#define INK_PALE        0x5B6470
#define INK_RED         0xB3261E
#define INK_GREEN       0x1A7F37
#define PAPER           0xF3F4F6
#define PAPER_WHITE     0xFFFFFF
#define EDGE            0xD0D7DE
#define BLUE            0x0B5CAD

void    Ui_Press( press_t press, device_t device );
void    Ui_Point( point_t what, float x, float y );
void    Ui_Wheel( float rows );                                             // up is more than 0

void    Ui_Begin( int isCovered );                                          // a picture; something will lie over it (Ui_Over), so "back" is not for the page
int     Ui_End( void );                                                     // what was pressed is over. 1: something was, so this picture may be of before it
void    Ui_Focus( int id );
int     Ui_HasFocus( int id );
void    Ui_Over( void );                                                    // what follows lies over the page: nothing of that can be reached
int     Ui_Back( void );                                                    // whether the player wants to go back
int     Ui_Extra( void );                                                   // the button X, or F2

// One line about the keys or the buttons of the controller that the player uses; nothing for a pointer. What Ui_Back and Ui_Extra are for, or NULL.
void    Ui_Hints( float x, float y, const char *back, const char *extra );

int     Ui_Button( int id, float x, float y, float w, float h, const char *text, button_t kind );
float   Ui_ButtonWidth( const char *text );

typedef struct {
    float   scroll;                                                         // in units
} list_t;

#define ROW_HIGH        44
// Rows from "id" on; "row" draws one. Gives the one that was chosen, or -1.
int     Ui_List( int id, list_t *list, float x, float y, float w, float h, int count, void (*row)( int i, float x, float y, float w, int isOn ) );

#endif
