// 827E4.h -- what 827E4.c defines: one menu window (the rest of the old 827E4 is 83188.c,
// reports/units.md)

#ifndef MAIN_827E4_H
#define MAIN_827E4_H

#include "common.h"
#include "main/menu_window.h"

// the empty panel list of its window without panels (a zero-length list at the address of the
// next .sbss variable, 83188's formationLeft)
extern menuPanel_t   D_800D2B08_panels[];

// this unit's .data: the rect list and the handler table of its window
extern RECT                 btlPartyWinRects[];
extern menuWindowHandler_t   btlPartyWinHandlers[6];

// read only by this unit's C so far (owners open)
extern s32  D_800D2F08;
extern s32  D_800D2F28;             // set while the window picks a slot

//
// 827E4.c
//

// window handlers of this unit that its handler table lists ahead of their C definitions
s32  Btl_PartyWinUpdate( menuWindow_t *win );
s32  Btl_PartyWinDraw( menuWindow_t *win, u_long *ot );

#endif /* MAIN_827E4_H */
