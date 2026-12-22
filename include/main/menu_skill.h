// menu_skill.h -- what menu_skill.c defines: the main menu's Skill window (split off menu_item,
// reports/units.md; invented names, R7)

#ifndef MAIN_MENU_SKILL_H
#define MAIN_MENU_SKILL_H

#include "common.h"
#include "main/menu_window.h"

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
