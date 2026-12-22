// btl_menu.h -- what btl_menu.c defines: the item and Guardian commands, the effects of a unit's
// states, the battle menu (its rings and the monsters' window)

#ifndef MAIN_BTL_MENU_H
#define MAIN_BTL_MENU_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"
#include "main/btl_local.h"

/* ===== The items' and the Guardians' commands ===== */

// Invented names (R7) in this header, unless marked. The commands of the items, by itemNames id
// (btlCmd_t action; entries in btl_enemycmd and here): all = 1 runs it on the whole party
// (Cecilia's Force "Mystic"). Those of the Guardians, by rune (action modulo RUNE_COUNT): the entry
// functions of the overlays cdgd00..20, Btl_RunGurdijeffCmd .. Btl_RunZephyrCmd
// (reports/overlays.md, section 5), all at 0x8017C01C or 0x8017C020. Both still asm data
extern s32 (*itemCmds[])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
extern s32 (*guardianCmds[RUNE_COUNT])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

s32  Btl_RunItemCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunGuardianCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The effects of a unit's states ===== */

btlEffect_t *Btl_ShowStateEffect( btlCtx_t *ctx, btlUnit_t *unit, s32 slot, s32 n,
                                  s32 flags, s32 arg5, s32 arg6, s32 kind, s32 mode );
btlEffect_t *Btl_EndStateEffect( btlCtx_t *ctx, btlUnit_t *unit, s32 slot );
void Btl_UpdateStateEffects( btlCtx_t *ctx, btlUnit_t *unit );
// guess: ot and buf unused: the body reads neither, and Btl_Draw passes them
void Btl_RunStateEffects( u_long **ot, s32 buf );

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
    BTLWIN_ITEM_MENU = 2,       // menu_skill's Menu_ItemMenuWindow
    BTLWIN_EQUIP_LIST = 5,      // menu_equip's Menu_EquipListWindow
    BTLWIN_MONSTERS = 8         // the monsters: picks the target of a command (this unit)
};

extern menuWindowDesc_t battleMenuWindowDescs[11];  // still asm data
extern menuWindow_t     battleMenuWindows[11];      // read only by this unit's C so far (owner
                                                    // open)
extern gameParty_t      savedParty;                 // this unit's .bss: gameState.party while the
                                                    // menu is open (Btl_RunMenu, Btl_CloseMenu)

void Btl_InitMenu( void );
void Btl_RunMenu( s32 pad );

/* ===== The monsters' window ===== */

// its handlers (still asm data) and its empty rect list at the same address
extern RECT                 btlMonsterWinRects[];
extern menuWindowHandler_t  btlMonsterWinHandlers[6];

// this unit's .sbss
extern menuPanel_t  btlMonsterWinPanels[];  // the window's empty panel list (zero-length list)
extern s32          monsterWinCount;        // its entries: the monsters, or the groups
extern s32          monsterWinRows;
extern u8           monsterWinGroups[];     // the group place and the slot place of each monster
extern u8           monsterWinSlots[];      // (Btl_ListMonsters)

#endif /* MAIN_BTL_MENU_H */
