// menu_optionpage.h -- what menu_optionpage.c defines: the option pages of the main menu
// (MAINWIN_OPTION_PAGE)

#ifndef MAIN_MENU_OPTIONPAGE_H
#define MAIN_MENU_OPTIONPAGE_H

#include "common.h"
#include "main/menu_window.h"

// Invented names (R7) in this header; the pages are the entries OPTION_* (menu_status.h), whose
// texts and labels are in game_tables.h

// .sdata
extern u8   screenEntry;            // OPTION_SCREEN: the entry being moved (screenEntryLabels), 0
                                    // for the main screen; fld_layer draws the outline of 1 and 2
extern s32  optionPageCount;        // the page's entries, visible rows and columns
extern s32  optionPageRows;
extern s32  optionPageCols;
extern char D_800D2718[];           // a string literal of Menu_OptionPageUpdate, still in asm

// .data
extern char *mapLetters[5];         // "O", "T", "D", "E", "?" (Menu_GetMapLetter)
extern menuWindowHandler_t optionPageWinHandlers[6];

// read only by this unit's C so far (owners open)
extern s32  fldMusic;               // the field's music (Fld_ScrMusic, fld_script), played again
                                    // when the field resumes (fld_layer) and when "BGM" is set on

/* ===== The list of maps ===== */

char *Menu_GetMapLetter( s32 n );
s32  Menu_GetMapNumber( s32 n );

/* ===== The option pages ===== */

void Menu_OptionPageOpen( menuWindow_t *win );
void Menu_OptionPageClose( menuWindow_t *win );
s32  Menu_OptionPageUpdate( menuWindow_t *win );
s32  Menu_OptionPageDraw( menuWindow_t *win, u_long *ot );
void Menu_OptionPageWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 );

#endif /* MAIN_MENU_OPTIONPAGE_H */
