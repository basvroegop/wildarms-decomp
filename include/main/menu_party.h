// menu_party.h -- what menu_party.c defines: the party menu and the main menu's party window
// (invented names, R7)

#ifndef MAIN_MENU_PARTY_H
#define MAIN_MENU_PARTY_H

#include "common.h"
#include "main/menu_window.h"

/* ===== The party menu ===== */

// this unit's .data: by party size n, [n - 1][0] is added to both the x and the y of the Tools
// windows (Menu_RunPartyMenu); guess: an x, y pair per size
extern s16          partyMenuOffsets[3][2];

// the character of each Tools window, -1 for none (read only by this unit's C so far, owner open)
extern s16          partyMenuChars[];

s32  Menu_ListPartyChars( void );
s32  Menu_RunPartyMenu( s32 pad );      // the party menu for one frame (main); returns pad

/* ===== The party window ===== */

// this unit's .bss and .data: the window's panels, their rects and its handler table
extern menuPanel_t          partyWinPanels[2];
extern RECT                 partyWinRects[2];
extern menuWindowHandler_t  partyWinHandlers[6];

// the window handler its table lists ahead of its C definition: an implicit int (R36, menu_party.c)
s32  Menu_PartyWinDraw( menuWindow_t *win, u_long *ot );

#endif /* MAIN_MENU_PARTY_H */
