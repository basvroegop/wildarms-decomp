// menu_name.h -- what menu_name.c defines: the save data put back in place, and the name entry
// screen

#ifndef MAIN_MENU_NAME_H
#define MAIN_MENU_NAME_H

#include "common.h"
#include "main/menu_window.h"

// Invented names (R7) in this header

/* ===== The save data ===== */

// read only by this unit's C and UT0.OVR's so far (owners open: .bss commons)
extern u_long           *saveBlock;         // the save data, in workBuffer (UT0.OVR's SAVE_DATA)
extern u_long           workBuffer[];       // a buffer users share: the save data, UT0.OVR's card
                                            // screen, menu_saver's effects
extern s16              savedMap;           // in workBuffer: the map of the saved game state
extern s32              gameFlags[40];      // copied from workBuffer by Game_RestoreSave

// RULE-EXCEPTION: R25, Gfx_LoadImage and Gfx_StoreImage (u_long *data, s16 x, s16 y, s16 w, s16 h)
// have no declaration: ut0 passes halfwords and computed ints into their s16 parameters
// unextended, in 12 functions, which is a call with no prototype in scope. menu_name's own calls
// follow the definitions. (An empty parameter list cannot stand here: it conflicts with the
// s16 parameters of the definitions.)
void Game_RestoreSave( void );
s32  Game_GetSavedMap( void );

/* ===== The name entry (MSCREEN_NAME) ===== */

// What is named (nameKind; Menu_OpenNameEntry's kind)
enum {
    NAME_CHAR,                              // charNames[id]
    NAME_ARM,                               // armNames[id]
    NAME_FASTDRAW,                          // fastDrawNames[id]
    NAME_SPELL,                             // spellNames[id]
    NAME_ARG,                               // the text of message argument id
    NAME_RUNNER                             // an entry of "Best 5 Runners!!" (runnerNames, by
                                            // message argument 9), from charNames[id]
};

#define NAME_COLS           15              // the letters of a row
#define NAME_BUTTON_ROW     6               // nameRow on the buttons under the six letter rows

// The buttons (nameCol on NAME_BUTTON_ROW); 0..2 have a place and a sprite, but are not drawn
enum {
    NAMEBTN_LEFT = 3,                       // move the text cursor
    NAMEBTN_RIGHT,
    NAMEBTN_END                             // take the name
};

// a button's sprite: its place and size and its texture offset
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} nameSprt_t;

extern RECT             nameButtonRects[6]; // .data: the six buttons' places for the mouse
extern nameSprt_t       nameButtonSprts[6]; // .data (asm still)
extern s16              nameButtonCols[6];  // .data (asm still): per button, the letter column
                                            // above it (only 3..5 are used)
extern RECT             nameLetterRect;     // .sdata: the placements of the three panels
extern RECT             nameFaceRect;
extern RECT             nameTextRect;       // set up by Menu_OpenNameEntry
extern s16              namePage;           // .sbss: the page of the letters' image, always 2
extern s16              nameCursor;         // the text cursor: where the next letter goes
extern s16              nameCol;            // the cursor on the letters and buttons
extern s16              nameRow;
extern s16              nameKind;           // NAME_*
extern s16              nameId;
extern s16              nameMax;            // the longest name of its kind: 8 or 10
extern s16              nameArmed;          // set by the first input
extern menuPanel_t      nameLetterPanel;    // .bss: the letters and buttons
extern menuPanel_t      nameFacePanel;      // the character's face
extern menuPanel_t      nameTextPanel;      // the name
extern char             nameText[0x18];     // the name, padded with spaces

// read only by this unit's C so far
extern char             nameLetters[];      // shared .rodata: the letters, NAME_COLS a row

void Menu_AddNamePanels( void );
void Menu_DrawNameEntry( u_long *ot, s32 buf );
void Menu_OpenNameEntry( u8 kind, u8 id );
void Menu_CloseNameEntry( void );
void Menu_NameEntryInput( s32 pad );

#endif /* MAIN_MENU_NAME_H */
