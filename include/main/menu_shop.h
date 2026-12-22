// menu_shop.h -- what menu_shop.c defines: the shops' menu screens (btl_uppereffect's
// Menu_EnterScreen)

#ifndef MAIN_MENU_SHOP_H
#define MAIN_MENU_SHOP_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"

// Invented names (R7) in this header; the texts, choices and crests after the texts the map
// programs' scripts put in scriptBlock.texts before they open a screen

/* ===== The panels of the shops ===== */

// The panels, shared by the screens, and their placements (.sdata)
extern menuWindow_t shopListWin;        // the list; only its panel, top and cursor are used
extern menuPanel_t  shopMoneyPanel;     // the money; the Magic Guild: its menu
extern menuPanel_t  shopEntryPanel;     // the picked item, or the members' stats; Yes/No (the ARM
                                        // upgrade, the ammunition); the Magic Guild: the magic type
extern menuPanel_t  shopHelpPanel;      // the help line; the Magic Guild: the grid of the crests
extern menuPanel_t  shopAskPanel;       // Yes/No; the Magic Guild: what is picked so far
extern menuPanel_t  guildAskPanel;      // the Magic Guild: Yes/No, or a spell's help line
extern RECT         shopListRect;
extern RECT         shopMoneyRect;
extern RECT         shopEntryRect;
extern RECT         shopHelpRect;
extern RECT         shopAskRect;
extern RECT         guildAskRect;
extern RECT         reloadTextRect;     // the ammunition shop's text box

// The state the screens share (.sbss)
extern s16  shopMode;               // the screen's step; 0 its list or menu
extern s16  shopCount;              // how many to buy or sell; the ARM upgrade: the stat, 0..2
extern s16  shopTextTime;           // frames until the prompt is back after a refusal, -1 none
extern s16  shopHelpEntry;          // the entry whose help line shows (CURSOR_HELP), -1 none
extern s16  shopTraded;             // set once something is bought or sold: "Anything else?"
extern s16  shopChoice;             // 0 Yes, 1 No; the Magic Guild: GUILD_*

void Menu_AddShopPanels( void );
void Menu_ShowShopText( s16 i );

/* ===== Buying and selling ===== */

// The texts of the buying and the selling screen
enum {
    SHOPTEXT_BUY,               // "What would you like?"
    SHOPTEXT_BUY_COUNT,         // "How many would you like?"
    SHOPTEXT_NO_GELLA,          // "Sorry... Not enough gella."
    SHOPTEXT_FULL,              // "Sorry... You can't carry any more."
    SHOPTEXT_THANKS,            // "Thank you.  Come again!"
    SHOPTEXT_BUY_MORE,          // "Anything else?"
    SHOPTEXT_SELL,              // "What would you like to sell?"
    SHOPTEXT_CANT_SELL,         // "Sorry... I can't buy that."
    SHOPTEXT_SELL_COUNT,        // "How many do you want to sell?"
    SHOPTEXT_SELL_MORE,         // "Anything else?"
    SHOPTEXT_EQUIP,             // "Equip?"
    SHOPTEXT_YES,               // "Yes"
    SHOPTEXT_NO,                // "No"
    SHOPTEXT_HAVE_ONE           // "You already have one. Do you still want to buy it?"
};

// buyFits: whether a member can wear the item under the cursor
#define BUYFIT_OK           0
#define BUYFIT_WORN         1000    // wears it
#define BUYFIT_NOT_WORN     0x7FFE  // the item is no equipment
#define BUYFIT_CANT_WEAR    0x7FFF

// a member's first eight stats (STAT_STRENGTH .. STAT_PARRY) as equipped and with the item
typedef struct {
    s16 now[8];
    s16 after[8];
} buyStats_t;

extern s16          wornMarkFrames[6];  // .data
extern s16          buyFits[3];         // .sbss: BUYFIT_*, by party place
extern buyStats_t   buyStats[3];        // .bss: by party place

void Menu_CalcBuyStats( charEquip_t *rec, s32 slot, s32 idx, s32 part );
void Menu_DrawShopBuy( u_long *ot, s32 buf );
void Menu_OpenBuyList( void );
void Menu_OpenBuyCount( void );
void Menu_OpenShopBuy( void );
void Menu_CloseShopBuy( void );
void Menu_ShopBuyInput( s32 pad );
void Menu_DrawShopSell( u_long *ot, s32 arg1 );
void Menu_OpenShopSell( void );
void Menu_CloseShopSell( void );
void Menu_ShopSellInput( s32 pad );

/* ===== The ARMs' stats and the ARM upgrade ===== */

// The texts of the ARM upgrade
enum {
    ARMTEXT_ARM,                // "Which do you want to upgrade?"
    ARMTEXT_STAT,               // "What do you want to upgrade?"
    ARMTEXT_COST,               // "It'll cost ya <n> gella. You still wanna upgrade it?"
    ARMTEXT_MAX_LEVEL,          // "You can't upgrade it anymore."
    ARMTEXT_DONE,               // "Hold on... Here ya go."
    ARMTEXT_NO_GELLA,           // "Hey! You don't have enough gella!"
    ARMTEXT_YES,                // "Yes"
    ARMTEXT_NO,                 // "No"
    ARMTEXT_STATS               // "ATP", "HIT%", "Bullet"
};

// RULE-EXCEPTION: R25, Game_GetArmAttack and Game_GetArmHit (s16 here) have no declaration:
// btl_auto's Btl_ListAutoArms and btl_uppereffect's Btl_RollArmShot use their results without
// sign-extending them, as undeclared (int) calls menu_skill calls it without this prototype: its
// Menu_SkillWinDraw stores the result unextended
#ifndef FUNC_800AB9D0_UNPROTOTYPED
s16  Game_GetArmBullets( s32 i );
#endif
s32  Game_UpdateArmBullets( s32 i );
void Menu_DrawArmUpgrade( u_long *ot, s32 arg1 );
void Menu_OpenArmUpgrade( void );
void Menu_CloseArmUpgrade( void );
void Menu_ArmUpgradeInput( s32 pad );

/* ===== The Magic Guild ===== */

// The texts of the Magic Guild ("The Magic Guild will assist you in binding a spell.")
enum {
    GUILDTEXT_MENU,             // "Bind", "Dissolve", "Name Spell"
    GUILDTEXT_BIND,             // "White", "Black", "Magic Type", "Crest One", "Crest Two", "Yes",
                                // "No"
    GUILDTEXT_PICKED,           // the names of the two picked crests (the script's variables 8, 9)
    GUILDTEXT_CRESTS,           // "Geo", "Fray", "Wing", "Muse"
    GUILDTEXT_MORE = 7,         // "Anything else?"
    GUILDTEXT_NO_GRAPH,         // "You don't have a Crest Graph... Without it... you can't bind a
                                // spell."
    GUILDTEXT_TYPE,             // "Choose a magic type, then choose each of the elemental crests."
    GUILDTEXT_CHANGED_MIND,     // "Oh... changed your mind eh..."
    GUILDTEXT_KNOWN,            // "Oh... You already have that spell."
    GUILDTEXT_DISSOLVE,         // "Which spell would you like to dissolve?"
    GUILDTEXT_RENAME,           // "Which name would you like to change?"
    GUILDTEXT_CONFIRM,          // "It will be bound to a Crest Graph. Is this the right spell?"
                                // (not used here)
    GUILDTEXT_EFFECT,           // "Spell effect: <help line>."
    GUILDTEXT_EFFECT_ASK        // the same and "Is this the spell you want?"
};

// The choices of the Magic Guild's menu (shopChoice, and scriptResult once the screen is left)
enum {
    GUILD_BIND,
    GUILD_DISSOLVE,
    GUILD_RENAME,
    GUILD_LEAVE                 // scriptResult only: the menu was backed out of
};

// .sbss
extern s16  bindChoice;             // binding: 0 Yes, 1 No
extern s16  crestOne;               // the picked crests, 0..3 (Geo, Fray, Wing, Muse)
extern s16  crestTwo;
extern s16  magicType;              // 0 White, 1 Black
extern s32  magicGuild;             // the guild's row of bindSpells

s32  Game_KnowsSpell( s32 id );
void Menu_DrawBindSpell( u_long *ot, s32 arg1 );
void Menu_DrawSpellList( u_long *ot, s32 arg1 );
void Menu_DrawMagicGuild( u_long *ot, s32 arg1 );
void Menu_OpenMagicGuild( u8 n );
void Menu_CloseMagicGuild( void );
void Menu_ShowBindSpell( void );
void Menu_BindSpellInput( s32 pad );
void Menu_SpellListInput( s32 pad );
void Menu_MagicGuildInput( s32 pad );

/* ===== The ammunition ===== */

// The texts of the ammunition shop
enum {
    RELOADTEXT_ASK,             // "Reload the ammunition? That'll be <n> gella."
    RELOADTEXT_DONE,            // "It's full. Come back soon."
    RELOADTEXT_NO_GELLA,        // "No gella, no ammo."
    RELOADTEXT_NO_AMMO,         // "An ARM without ammo is just a hunk a metal."
    RELOADTEXT_FULL,            // "Your ARM can't hold anymore ammo."
    RELOADTEXT_YES,             // "Yes"
    RELOADTEXT_NO               // "No"
};

void Menu_DrawReload( u_long *ot, s32 arg1 );
void Menu_OpenReload( void );
void Menu_CloseReload( void );
void Menu_ReloadInput( s32 pad );
void Menu_AddScreenPanel( void );   // screenPanel

// read only by this unit's C so far (owners open)
extern s32  scriptResult;

#endif /* MAIN_MENU_SHOP_H */
