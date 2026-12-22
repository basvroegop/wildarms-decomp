// menu_status.h -- what menu_status.c defines: the main menu's Status, Auto Battle and Options
// windows (split off menu_party, reports/units.md; invented names, R7)

#ifndef MAIN_MENU_STATUS_H
#define MAIN_MENU_STATUS_H

#include "common.h"
#include "main/menu_window.h"

// The rect lists of the windows without panels are empty: each sits at the address of the handler
// table after it, and the dispatcher passes it as its own symbol

/* ===== The Status window ===== */

// this unit's .bss and .data: the window's panels, their rects and its handler table
extern menuPanel_t          statusWinPanels[4];
extern RECT                 statusWinRects[4];
extern menuWindowHandler_t  statusWinHandlers[6];

// the window's captions: place, size, and the cell in the sheet
extern u8                   statusSprtX[20];
extern u8                   statusSprtY[20];
extern u8                   statusSprtW[20];
extern u8                   statusSprtH[20];
extern u8                   statusSprtU[20];
extern u8                   statusSprtV[20];

// the debug keys, from boot's setting byte 5 (.sbss common of sys_main): 0x1 the levels in the
// Status window, the free view (sys_meter) and the debug battle camera (btl_main)
extern u8                   debugFlags;

// the window handler its table lists ahead of its C definition
void Menu_StatusWinDraw( menuWindow_t *win, u_long *ot );

/* ===== The Auto Battle window ===== */

extern RECT                 autoBattleWinRects[];
extern menuWindowHandler_t  autoBattleWinHandlers[6];

void Menu_AutoBattleWinDraw( menuWindow_t *win, u_long *ot );

/* ===== The Options window ===== */

// The entries of optionEntries, by their texts; also the option pages of menu_optionpage, which
// have one more
enum {
    OPTION_CONTROLLER,      // "Controller"
    OPTION_MVS,             // "MVS": "Change Motion View System."
    OPTION_SOUND,           // "Sound"
    OPTION_SAVER,           // "Screen Svr"
    OPTION_CURSOR,          // "Cursor"
    OPTION_SCREEN,          // "Screen": "Adjust screen position."
    OPTION_ICON,            // "Icon"
    OPTION_WINDOW,          // "Window"
    OPTION_LOAD,            // "Load"
    OPTION_MAP,             // "Map", without a help line: only with SYSF_DEBUG (debug)
    OPTION_TELEPORT         // no entry: the page the spell "Teleport" opens (menu_skill)
};

extern RECT                 optionsWinRects[];
extern menuWindowHandler_t  optionsWinHandlers[6];

// this unit's .sbss commons (it reaches them through $gp)
extern s16                  optionCount;    // the entries shown: OPTION_MAP + 0 or 1

#endif /* MAIN_MENU_STATUS_H */
