// menu_main.h -- what menu_main.c defines: the main menu, and the window helpers the menu units
// share (panel drawing, the cursor, the default handler)

#ifndef MAIN_MENU_MAIN_H
#define MAIN_MENU_MAIN_H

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

// The windows of mainMenuWindows (mainMenuWindowDescs) besides the menus' own, which are at their
// MENU_* value (menu_window.h). Invented names, R7
enum {
    MAINWIN_PARTY,          // the party: picks a member, or the target of an item or spell
                            // (menu_party)
    MAINWIN_ITEM_MENU = 2,  // "Use/Trade", "Arrange", over the item window (menu_skill)
    MAINWIN_EQUIP_LIST = 5, // the items for the picked equipment slot (menu_equip)
    MAINWIN_TOOLS = 9,      // the Tools windows of the party menu, one per character (menu_tools)
    MAINWIN_OPTION_PAGE = 12 // the option pages (menu_optionpage): the page in WINF_PAGE_SHIFT's
                             // bits
};

// The results of Menu_MoveCursor (invented names, R7)
enum {
    CURSOR_HELP = -1,       // the help button is held (pad 0x10): the window shows the help line
                            // of the entry under the cursor
    CURSOR_NONE,
    CURSOR_PICK,
    CURSOR_CANCEL,
    CURSOR_SCROLL,          // moved up or down, and the list scrolled a row
    CURSOR_PAGE,            // scrolled by up to a page
    CURSOR_NEXT,            // pad 0x1000000: the menus step to the next party member
    CURSOR_PREV,            // pad 0x400000: to the previous one
    CURSOR_UP,              // moved without scrolling
    CURSOR_DOWN,
    CURSOR_LEFT,
    CURSOR_RIGHT,
    CURSOR_PAGE_KEY         // a page button with nothing left to scroll
};

// cursorSounds (game_state.h): the sounds Menu_MoveCursor plays itself (invented names, R7). A
// window that plays its own pick sound (menuSound, Snd_Play) clears CURSND_PICK around it
#define CURSND_MOVE         0x1
#define CURSND_PICK         0x2
#define CURSND_CANCEL       0x4

// this unit's .data and .bss
extern menuIconDesc_t       mainMenuIcons[6];
extern menuWindowDesc_t     mainMenuWindowDescs[13];
extern menuSpritePrims_t    mainMenuSpritePrims[6];

// this unit's .sbss commons (it reaches them through $gp). Units compiled against loose fields of a
// record (decision N in AGENTS.md: fld_player and fld_effect use mainMenuRing's +6 as grappleStepZ,
// fld_script and menu_tools partyMenuRing's low byte at +6 as partyMenuRequest) define
// MAIN_MENU_RING_AS_FIELDS or PARTY_MENU_RING_AS_FIELDS and declare the field themselves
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
extern u8  toolRequest;                 // also defined by fld_player (.sbss common)
extern s16 windowsOn;
extern s32 keepPartyPlace;                  // the next map starts the party at gameState.partyX..,
                                            // not at its header's place (Fld_StartMap; invented
                                            // name, R7)

//
// menu_main.c
//
// (Menu_* names: invented from what the code does, R7)
void Menu_DrawPanels( u_long *ot, s32 arg1, menuPanel_t *panel, menuPanel_t *panels, s32 count );
void Menu_PlacePanels( menuPanel_t *base, menuPanel_t *panels, RECT *rects, s32 count, s32 arg4 );
s32  Menu_MoveCursor( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx ); // CURSOR_*
s32  Menu_NextIndex( s32 slot, s32 count );
s32  Menu_PrevIndex( s32 slot, s32 count );
// in menu_optionpage's window handler table optionPageWinHandlers (menuWindowHandler_t)
void Menu_WinSetup( menuPanel_t *base, s32 arg1, s32 arg2, menuPanel_t *panels, RECT *rects,
                    s32 count, s32 arg6 );
void Menu_WinDrawPanels( menuWindow_t *win, u_long *ot, s32 arg2, menuPanel_t *panels,
                         RECT *rects, s32 count );
void Menu_ClearState( menuState_t *state );
void Menu_InitMainMenu( void );
s32  Menu_UseItem( menuWindow_t *win );      // win unused
s32  Menu_CastSpell( menuWindow_t *win );    // win unused
s32  Menu_IsPlayerFree( void );              // also called by menu_party, menu_skill
s32  Menu_RunMainMenu( s32 pad );

#endif /* MAIN_MENU_MAIN_H */
