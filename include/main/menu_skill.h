// menu_skill.h -- what menu_skill.c defines: the main menu's Item window, its item menu and the
// Skill window (split off menu_party, reports/units.md; invented names, R7)

#ifndef MAIN_MENU_SKILL_H
#define MAIN_MENU_SKILL_H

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

/* ===== The Skill window ===== */

// this unit's .bss and .data: the window's panels, their rects and its handler table
extern menuPanel_t          skillWinPanels[2];
extern RECT                 skillWinRects[2];
extern menuWindowHandler_t  skillWinHandlers[6];

// this unit's .sbss commons (it reaches them through $gp)
extern s32                  skillHelpShown;     // the help line covers the second panel

s32  Menu_CanCastSpellHere( s32 id );
void func_8005C054( s32 id, s32 arg1 );
s32  Menu_GetSkillWinChar( menuWindow_t *win );

// window handlers that the table lists ahead of their C definitions
void Menu_SkillWinOpen( menuWindow_t *win );
s32  Menu_SkillWinUpdate( menuWindow_t *win );
void Menu_SkillWinDraw( menuWindow_t *win, u_long *ot );

#endif /* MAIN_MENU_SKILL_H */
