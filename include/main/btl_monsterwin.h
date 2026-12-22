// btl_monsterwin.h -- what btl_monsterwin.c defines: the battle menu's monsters' window
// (battleMenuWindows[BTLWIN_MONSTERS]). Invented names (R7)

#ifndef MAIN_BTL_MONSTERWIN_H
#define MAIN_BTL_MONSTERWIN_H

#include "common.h"
#include "main/menu_window.h"

/* ===== The monsters' window ===== */

// its handlers (still asm data) and its empty rect list at the same address
extern RECT                 btlMonsterWinRects[];
extern menuWindowHandler_t  btlMonsterWinHandlers[6];

// this unit's .sbss
extern menuPanel_t  btlMonsterWinPanels[];  // the window's empty panel list (zero-length list)
extern s32          monsterWinCount;        // its entries: the monsters, or the groups
extern s32          monsterWinRows;
extern u8           monsterWinGroups[];     // the group place and the slot place of each monster
extern u8           monsterWinSlots[];      // (Btl_ListMonsters)

#endif /* MAIN_BTL_MONSTERWIN_H */
