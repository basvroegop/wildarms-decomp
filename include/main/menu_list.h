// menu_list.h -- what menu_list.c defines: the list the item, skill and equipment windows show, the
// text colours of a character's values

#ifndef MAIN_MENU_LIST_H
#define MAIN_MENU_LIST_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"

//
// menu_list.c
//

/* ===== Menus: the item windows' list and the text colours ===== */
void Menu_SetAutoBattleListLen( s32 slot );
void Menu_DrawCharName( s32 slot );
s32  Menu_FillSkillList( menuWindow_t *win, s32 slot );    // implicit int (no return value)
void Menu_FillItemList( menuWindow_t *win );        // the callee does not read win
void Menu_FillEquipList( menuWindow_t *win, s32 ch, s32 slot );
void Menu_FillHeldItems( void );
void Menu_StoreItemList( void );
void Menu_SortItems( void );
s32  Game_GetCharLook( s32 n );
s32  Menu_WarnColour( s32 value, s32 max, s32 status );   // 2 when value <= max / 10 or status
s32  Menu_CharColour( gameChar_t *ch );           // text colour flags for ch
s32  Menu_ValueColour( s32 value, s32 max );       // text colour of value out of max: 6 at 0, 5 at
                                                // max, 2 at or below a tenth, else textColour

#endif /* MAIN_MENU_LIST_H */
