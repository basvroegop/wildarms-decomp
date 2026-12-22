// menu_screen.h -- what menu_screen.c defines: the menu screens and their stack

#ifndef MAIN_MENU_SCREEN_H
#define MAIN_MENU_SCREEN_H

#include "common.h"
#include "main/menu_window.h"
#include "main/fld_layer.h"          // lineF5_t, setLineF5

// The menu screens of the screen stack (Menu_EnterScreen, by screenStack entry; invented names, R7,
// only where the screen's functions say what it is: UT0.OVR's card screens and editors, menu_name's
// name entry, menu_shop's shops, menu_controller's button configuration, menu_map's
// "Magic Map", menu_saver's screen saver and menu_runners's "Best 5 Runners!!")
#define MSCREEN_CARD_FILES      1       // Card_OpenFileScreen (UT0.OVR)
#define MSCREEN_NAME            2       // the name entry (menu_name)
#define MSCREEN_SHOP_BUY        3       // Menu_ShopBuyInput (menu_shop)
#define MSCREEN_SHOP_SELL       4       // Menu_ShopSellInput (menu_shop)
#define MSCREEN_ICON_EDITOR     5       // Menu_OpenIconEditor (UT0.OVR)
#define MSCREEN_WINDOW_EDITOR   6       // Menu_OpenWindowEditor (UT0.OVR)
#define MSCREEN_ARM_UPGRADE     7       // Menu_ArmUpgradeInput (menu_shop)
#define MSCREEN_MAGIC_GUILD     8       // Menu_MagicGuildInput (menu_shop): binding spells
#define MSCREEN_CARD_SAVE       9       // Card_OpenSaveScreen (UT0.OVR); its argument SAVEMODE_*
#define MSCREEN_RELOAD          10      // Menu_ReloadInput (menu_shop): "Reload the ammunition?"
#define MSCREEN_CONTROLLER      11      // "Controller Config." (menu_controller): the option
                                        // "Controller"
#define MSCREEN_MAGIC_MAP       12      // the Magic Map (menu_map), opened by
                                        // Game_UseMagicMap
#define MSCREEN_SAVER           13      // the screen saver (menu_saver): main() at saverDelay
#define MSCREEN_BEST_RUNNERS    14      // "Best 5 Runners!!" (menu_runners)

// what MSCREEN_CARD_SAVE is opened for: its first argument, saveScreenMode (invented names, R7).
// The last item of each menu opens MSCREEN_CARD_FILES
#define SAVEMODE_START          0       // the start of the game: load, or a new game
#define SAVEMODE_SAVE           1       // a script (Fld_ScrScreen): save
#define SAVEMODE_LOAD           2       // the main menu's Options: load

// this unit's .data (still asm)
extern RECT             startCharRects[3];  // the rects of the panels startCharPanels
                                            // (Menu_InitScreens)

// this unit's .sdata
extern RECT             editorTileRect;     // the rects of Menu_InitScreens
extern RECT             editorPickRect;
extern RECT             editorFrameRect;
extern RECT             cardAskRect;
extern RECT             cardOneRect;
extern RECT             cardTwoRect;
extern RECT             cardIconsRect;
extern RECT             saveSlotsRect;
extern RECT             saveInfoRect;
extern RECT             saveAskRect;

// .bss commons the menu screens set up (owners open; UT0.OVR's Card_DrawFileScreen draws them)
extern POLY_G4          cardBackdrops[2];   // a colour square, per frame
extern lineF5_t         cardFrames[2][2];   // outlines, per frame

// The screen stack. screenDepth is a .sbss common only this unit reaches through $gp (defined
// here); gfx_screen, sys_pad, fld_layer and fld_player read it and screenStack, a .bss common the
// EU release keeps among this unit's (reports/units.md, section 11)
extern s16              screenDepth;        // the menu screens open, indexes screenStack
extern s32              screenStack[];      // the menu screen ids (MSCREEN_*) by depth, from 1
                                            // (Menu_EnterScreen); 13: the geometry offset is not
                                            // shaken

// this unit's .bss (still asm)
extern s32              screenArgs[5];      // the screen stack's second argument per level (the
                                            // screen ids are screenStack); a byte

// Main's view of the UT0.OVR menu functions the screen stack runs (the prototypes of
// include/ut0/ut0.h, which declares them for the overlay's own units)
void Card_DrawFileScreen( u_long *ot, s32 buf );
void Card_OpenFileScreen( void );
void Card_CloseFileScreen( void );
void Card_FileScreenFrame( s32 pad );
void Card_DrawSaveScreen( u_long *ot, s32 buf );
void Card_OpenSaveScreen( u8 mode );
void Card_CloseSaveScreen( void );
void Card_SaveScreenFrame( s32 pad );
void Menu_DrawIconEditor( u_long *ot, s32 buf );
void Menu_OpenIconEditor( void );
void Menu_IconEditorFrame( s32 pad );
void Menu_DrawWindowEditor( u_long *ot, s32 buf );
void Menu_OpenWindowEditor( void );
void Menu_WindowEditorFrame( s32 pad );
void Menu_CloseIconEditor( void );
void Menu_CloseWindowEditor( void );

// the panels of the menu screens (Menu_InitScreens) and the file and card of the load and save
// screens, which UT0.OVR uses as well (.sbss/.bss commons; Menu_InitScreens reaches saveSlot
// and saveCard through $gp, so this unit defines them)
extern s16              saveSlot;           // the file of the screens (ut0's card_savescreen)
extern s16              saveCard;           // and the card
extern menuPanel_t       saveSlotsPanel;
extern menuPanel_t       saveInfoPanel;
extern menuPanel_t       saveAskPanel;
extern DR_MODE          cardBackdropModes[2];  // the mode of UT0.OVR's colour square, per frame
                                            // (Card_DrawFileScreen); main has no user. It follows
                                            // menu_text's glyph shadow glyphShadow, whose 0x90
                                            // bytes (glyphH * 9) end here
extern menuPanel_t       cardAskPanel;
extern menuPanel_t       cardOnePanel;
extern menuPanel_t       cardTwoPanel;
extern menuPanel_t       startCharPanels[3];
extern menuPanel_t       editorTilePanel;
extern menuPanel_t       editorPickPanel;
extern menuPanel_t       editorFramePanel;
extern menuPanel_t       cardIconsPanel;

//
// menu_screen.c
//
void *Menu_GetScreenImage( s32 i );
void Menu_InitScreens( void );
void Menu_EnterScreen( s16 id, u8 arg1, u8 arg2 );   // id: MSCREEN_*
void Menu_LeaveScreen( void );
s32  Menu_ScreenInput( s32 pad );
void Menu_DrawScreen( u_long **ot, s32 buf );
void *Menu_PrintDebug( u_long *ot, void *prim );    // returns the next free primitive

#endif /* MAIN_MENU_SCREEN_H */
