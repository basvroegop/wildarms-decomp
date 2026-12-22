// menu_tools.h -- what menu_tools.c defines: the Tools windows of the party menu (invented names,
// R7)

#ifndef MAIN_MENU_TOOLS_H
#define MAIN_MENU_TOOLS_H

#include "common.h"
#include "main/menu_window.h"

// this unit's .data: the window's empty rect list and its handler table
extern RECT                 toolsWinRects[];
extern menuWindowHandler_t  toolsWinHandlers[6];

// the tool tables, by TOOL_* (unattributed game tables, 0x80011A90-0x8001E50C; owners open)
extern char *toolNames[12];             // the names ("Bombs", "Radar", ... "Wand")
extern char *toolHelp[12];              // the help lines ("Blow obstacles away.", ...)

// the window's handlers and its dispatcher
void Menu_ToolsWinOpen( menuWindow_t *win, s32 arg1, s32 arg2, menuPanel_t *panels, RECT *rects,
                        s32 numRects, s32 arg6, s32 page );
void Menu_ToolsWinClose( menuWindow_t *win );
s32  Menu_ToolsWinUpdate( menuWindow_t *win );
void Menu_ToolsWinDraw( menuWindow_t *win, u_long *ot );
void Menu_ToolsWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3, s32 page );

#endif /* MAIN_MENU_TOOLS_H */
