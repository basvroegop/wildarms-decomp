// menu_controller.h -- what menu_controller.c defines: the button configuration and the drawing of
// the Magic Map

#ifndef MAIN_MENU_CONTROLLER_H
#define MAIN_MENU_CONTROLLER_H

#include "common.h"

// Invented names (R7) in this header

extern RECT screenPanelRect;            // .sdata: screenPanel's placement (also menu_shop,
                                        // menu_saver)

/* ===== The button configuration (MSCREEN_CONTROLLER) ===== */

// The rows of the cursor (controllerRow), after the texts
enum {
    CTRLROW_MENU,                       // the actions, by controllerActions: "Menu"
    CTRLROW_TOOLS,                      // "Tools"
    CTRLROW_ACCEPT,                     // "Accept"
    CTRLROW_CANCEL,                     // "Cancel"
    CTRLROW_ROLE,                       // "Role"
    CTRLROW_DASH,                       // "Dash": may share a button with the others
    CTRLROW_RESET,                      // "Reset"
    CTRLROW_EXIT,                       // "Exit"
    CTRLROW_COUNT                       // on opening, until the first input
};

// The texts of controllerTexts
enum {
    CTRLTEXT_TITLE,                     // "Controller Config."
    CTRLTEXT_ACTIONS,                   // "Menu" .. "Dash", by CTRLROW_*
    CTRLTEXT_RESET = 7,                 // "Reset", "Exit"
    CTRLTEXT_OPEN = 9,                  // the brackets around a binding
    CTRLTEXT_CLOSE,
    CTRLTEXT_OPTIONS                    // "Option 1", "Option 2"
};

extern s16  controllerActions[6];       // .data: per row, its action in padActionMasks
extern s32  controllerDefaults[6][2];   // .data: the default masks ("Reset")
extern RECT buttonGlyphs[12];           // .data (asm still): by button number - 1, the button's
                                        // glyph (texture x, y and size)
extern RECT controllerCursorRects[8];   // .data (asm still): per row, the cursor box (column 0)
extern s16  controllerCol;              // .sbss: the cursor: "Option 1" or "Option 2"
extern s16  controllerRow;              // CTRLROW_*
extern s32  controllerButtons[6][2];    // .bss: the bindings, as button numbers
                                        // (Menu_GetButtonNumber), 0 none

// read only by this unit's C so far (owners open: the shared .rodata, an .sbss common)
extern char *controllerTexts[13];       // CTRLTEXT_*
extern u32  padPressed;                 // the buttons pressed (one bit each)

void Menu_DrawController( u_long *ot, s32 buf );
s32  Menu_GetButtonNumber( s32 mask );
void Menu_OpenController( void );
void Menu_CloseController( void );
void Menu_ControllerInput( s32 pad );

/* ===== The Magic Map (MSCREEN_MAGIC_MAP; menu_saver opens it) ===== */

void Menu_DrawMagicMap( u_long *ot, s32 buf );

#endif /* MAIN_MENU_CONTROLLER_H */
