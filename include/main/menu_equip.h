// menu_equip.h -- what menu_equip.c defines: the main menu's Equip window and the equipment list
// (split off menu_skill, reports/units.md; invented names, R7)

#ifndef MAIN_MENU_EQUIP_H
#define MAIN_MENU_EQUIP_H

#include "common.h"
#include "main/menu_window.h"

/* ===== The Equip window ===== */

// this unit's .bss and .data: the window's panels, their rects and its handler table
extern menuPanel_t          equipWinPanels[2];
extern RECT                 equipWinRects[2];
extern menuWindowHandler_t  equipWinHandlers[6];

s32  Menu_GetMemberBright( menuWindow_t *win, s32 value );

// the window handler its table lists ahead of its C definition: an implicit int (falls off its end)
s32  Menu_EquipWinDraw( menuWindow_t *win, u_long *ot );

/* ===== The equipment list ===== */

extern menuPanel_t          equipListWinPanels[2];
extern RECT                 equipListWinRects[2];
extern menuWindowHandler_t  equipListWinHandlers[6];

#endif /* MAIN_MENU_EQUIP_H */
