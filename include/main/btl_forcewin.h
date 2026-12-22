// btl_forcewin.h -- what btl_forcewin.c defines: the battle menu's Force window

#ifndef MAIN_BTL_FORCEWIN_H
#define MAIN_BTL_FORCEWIN_H

#include "common.h"
#include "main/btl_local.h"
#include "main/menu_window.h"

// this unit's .data, in order (invented names, R7)
extern RECT                 btlForceWinRects[];     // empty: the Force window has no panels
extern menuWindowHandler_t  btlForceWinHandlers[6]; // the Force window's handlers (WINMSG_*)

// the empty panel list of the Force window (a zero-length list at the address of btl_uppereffect's
// first .sbss variable, the colour effectLightColor)
extern menuPanel_t   btlForceWinPanels[];

//
// btl_forcewin.c (the function names are invented, R7)
//

void Btl_ForceWinOpen( menuWindow_t *win );
void Btl_ForceWinClose( menuWindow_t *win );
s32  Btl_ForceWinUpdate( menuWindow_t *win );
void Btl_ForceWinDraw( menuWindow_t *win, u_long *ot );
void Btl_ForceWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 );

#endif /* MAIN_BTL_FORCEWIN_H */
