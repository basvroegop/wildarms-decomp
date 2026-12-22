// 472B0.h -- what 472B0.c defines: the main menu, and the window helpers the menu units share
// (panel drawing, the cursor, the default handler)

#ifndef MAIN_472B0_H
#define MAIN_472B0_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"

// the help panel at mainMenuHelp (invented name, R7): the line under the menu that explains the
// icon or entry under the cursor (menuHelp points at it; Menu_OpenHelp opens it)
typedef struct {
    s16         shown;      // 1 while open, -1 closed (Menu_CloseHelp); Menu_DrawWindows draws
                            // it while above 0
    u8          unk_2[0x2];
    char        *text;      // the help text
    menuPanel_t panel;
} menuHelp_t;

// this unit's .data and .bss
extern menuIconDesc_t       mainMenuIcons[6];
extern menuWindowDesc_t     mainMenuWindowDescs[13];
extern menuSpritePrims_t    mainMenuSpritePrims[6];

// this unit's .sbss commons (it reaches them through $gp). Units compiled against loose fields of
// a record (decision N in AGENTS.md: 1EEF4 and 2D704 use mainMenuRing's +6 as D_800D2E0A, 33EE8
// and 515FC partyMenuRing's low byte at +6 as D_800D2E12) define MAIN_MENU_RING_AS_FIELDS or
// PARTY_MENU_RING_AS_FIELDS and declare the field themselves
#ifndef MAIN_MENU_RING_AS_FIELDS
extern menuRing_t          mainMenuRing;
#endif
#ifndef PARTY_MENU_RING_AS_FIELDS
extern menuRing_t          partyMenuRing;
#endif

// read only by this unit's C so far (owners open)
extern menuSprite_t         mainMenuSprites[];
extern menuHelp_t           mainMenuHelp;
extern menuHelp_t           *menuHelp;

// tested or set by Menu_RunMainMenu (owners open)
extern s16 D_800D2C38;
extern u8  D_800D2C7C;
extern u8  toolRequest;                 // also defined by 1EEF4 (.sbss common)
extern s16 windowsOn;
extern u8  D_800D2DD0;
extern s32 D_800D2F0C;

//
// 472B0.c
//
// (Menu_* names: invented from what the code does, R7)
void Menu_DrawPanels( u_long *ot, s32 arg1, menuPanel_t *panel, menuPanel_t *panels, s32 count );
void Menu_PlacePanels( menuPanel_t *base, menuPanel_t *panels, RECT *rects, s32 count, s32 arg4 );
s32  Menu_MoveCursor( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx );
s32  Menu_NextIndex( s32 slot, s32 count );
s32  Menu_PrevIndex( s32 slot, s32 count );
// in 4F968's window handler table D_800C8AFC (menuWindowHandler_t)
void Menu_WinSetup( menuPanel_t *base, s32 arg1, s32 arg2, menuPanel_t *panels, RECT *rects,
                    s32 count, s32 arg6 );
void Menu_WinDrawPanels( menuWindow_t *win, u_long *ot, s32 arg2, menuPanel_t *panels,
                         RECT *rects, s32 count );
void func_800585CC( menuState_t *state );
void Menu_InitMainMenu( void );
s32  func_800588A4( menuWindow_t *win );     // win unused
s32  func_80058998( menuWindow_t *win );     // win unused
s32  func_80058A08( void );                 // also called by 48D0C, 4A38C
s32  Menu_RunMainMenu( s32 pad );

#endif /* MAIN_472B0_H */
