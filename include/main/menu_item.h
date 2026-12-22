// menu_item.h -- what menu_item.c defines: the main menu's Item window and its item menu (split off
// menu_party, reports/units.md; invented names, R7)

#ifndef MAIN_MENU_ITEM_H
#define MAIN_MENU_ITEM_H

#include "common.h"
#include "main/menu_window.h"

// The rect lists of the windows without panels are empty: each sits at the address of the handler
// table after it, and the dispatcher passes it as its own symbol

/* ===== The Item window ===== */

extern RECT                 itemWinRects[];
extern menuWindowHandler_t  itemWinHandlers[6];

s32  Menu_CanUseItemHere( s32 id );
s32  Menu_GetItemBright( s32 index, s32 value );

// a window handler that its table lists ahead of its C definition: an implicit int (falls off its
// end)
s32  Menu_ItemWinDraw( menuWindow_t *win, u_long *ot );

/* ===== The item menu ===== */

extern RECT                 itemMenuWinRects[];
extern menuWindowHandler_t  itemMenuWinHandlers[6];

s32  Menu_ItemMenuWinUpdate( menuWindow_t *win );

#endif /* MAIN_MENU_ITEM_H */
