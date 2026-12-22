// btl_menu.h -- what btl_menu.c defines: the skill's sound and the battle menu with its rings.
// Invented names (R7), unless marked

#ifndef MAIN_BTL_MENU_H
#define MAIN_BTL_MENU_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"
#include "main/btl_local.h"

/* ===== The skill's sound ===== */

void Btl_CueSkillSound( void );                 // battleMenuRing sound, held until the command

/* ===== The battle menu's rings ===== */

// What Btl_CloseMenu closes
#define MENUCLOSE_WINDOWS   0x1     // the open windows and the menu itself
#define MENUCLOSE_RINGS     0x2     // the icons of both rings
#define MENUCLOSE_PARTY     0x4     // the party as before the menu (savedParty)
#define MENUCLOSE_ALL       ( MENUCLOSE_WINDOWS | MENUCLOSE_RINGS | MENUCLOSE_PARTY )

// the icons, five per ring: Fight, Equip, Unit, Auto Battle, Run; then Attack, Force, Skill, Item,
// Defend
extern menuIconDesc_t       battleMenuIcons[10];        // still asm data
extern menuSpritePrims_t    battleMenuSpritePrims[10];  // this unit's .bss
extern menuSprite_t         battleMenuSprites[10];      // right before mainMenuSprites; read only
                                                        // by this unit's C so far (owner open)

// this unit's .sbss: the ring cursor in the 3x3 grids of Btl_MoveRingCursor
extern s16          ringCol;
extern s16          ringRow;

// the menu record of the battle menus (.sbss common). Units compiled against loose fields of it
// (decision N in AGENTS.md: btl_party, btl_monster read +6 as battleMenuRingSound) define
// BATTLE_MENU_RING_AS_FIELDS and declare the field themselves
#ifndef BATTLE_MENU_RING_AS_FIELDS
extern menuRing_t   battleMenuRing;
#endif

s32  Btl_GetWindowX( s32 index );               // window index's placement in battleMenuWindowDescs
void Btl_ShowMenuIcon( menuSprite_t *sprite, s32 on );
void Btl_ShowMenuRing( s32 group, s32 on );     // group: ring 1 or 2
void Btl_CloseMenu( menuWindow_t *win, s32 flags );     // MENUCLOSE_*

/* ===== The battle menu ===== */

// The windows of battleMenuWindows besides the menus' own, which are at their MENU_* value
// (menu_window.h); the item menu, Equip, the equipment list and Auto Battle are the main menu's
enum {
    BTLWIN_PARTY,               // the party: picks a member, or the target of a command
                                // (btl_partywin)
    BTLWIN_ITEM_MENU = 2,       // menu_item's Menu_ItemMenuWindow
    BTLWIN_EQUIP_LIST = 5,      // menu_equip's Menu_EquipListWindow
    BTLWIN_MONSTERS = 8         // the monsters: picks the target of a command
                                // (btl_monsterwin)
};

extern menuWindowDesc_t battleMenuWindowDescs[11];  // still asm data
extern menuWindow_t     battleMenuWindows[11];      // read only by this unit's C so far (owner
                                                    // open)
extern gameParty_t      savedParty;                 // this unit's .bss: gameState.party while the
                                                    // menu is open (Btl_RunMenu, Btl_CloseMenu)

void Btl_InitMenu( void );
void Btl_RunMenu( s32 pad );

#endif /* MAIN_BTL_MENU_H */
