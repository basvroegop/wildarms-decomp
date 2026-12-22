// btl_partywin.h -- what btl_partywin.c defines: the battle menu's party window
// (battleMenuWindows[0])

#ifndef MAIN_BTL_PARTYWIN_H
#define MAIN_BTL_PARTYWIN_H

#include "common.h"
#include "main/menu_window.h"

// the empty panel list of its window without panels (a zero-length list at the address of the
// next .sbss variable, btl_memberwin's formationLeft)
extern menuPanel_t   btlPartyWinPanels[];

/* ===== The party window ===== */

// this unit's .data: the rect list and the handler table of its window
extern RECT                 btlPartyWinRects[];
extern menuWindowHandler_t   btlPartyWinHandlers[6];

// read only by this unit's C so far (owners open)
// (invented names, R7)
extern s32  doubleAttackStep;       // Jack's Force "Double Attack" (btl_forcewin sets 1): 1 picking
                                    // the first of the member's two commands, here and in
                                    // btl_memberwin, 2 the second; 0 one command (btl_menu steps
                                    // it)
extern s32  pickingTarget;          // set while the party's or the monsters' window picks a member
                                    // or a target: the status window makes room (btl_memberwin)

//
// btl_partywin.c
//

// window handlers of this unit that its handler table lists ahead of their C definitions
s32  Btl_PartyWinUpdate( menuWindow_t *win );
s32  Btl_PartyWinDraw( menuWindow_t *win, u_long *ot );

#endif /* MAIN_BTL_PARTYWIN_H */
