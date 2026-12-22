// game_tables.h -- the const game tables 0x80011A90-0x8001E50C (names, items, ARMs, stats, menu
// texts) and the fonts in the zero table 0x8001F110-0x80020910
//
// Owner: open. The tables sit in the unattributed rodata block between sys_print's and btl_main's
// .rodata (config/main.yaml: data-only object(s), AGENTS.md section 2), so no unit defines them
// yet; the shared-headers lane keeps this header until that block is split.
//
// The tables name themselves: their strings ("Heal Berry", "Hand Cann.", "Shield", "Gagison",
// ...) give the record tables next to them their meaning. The types and the table names are
// invented (R7) from those strings and from how the code reads them. Name tables whose entries
// start with a flag or icon byte are shown from their second character ("the first character is
// skipped")

#ifndef MAIN_GAME_TABLES_H
#define MAIN_GAME_TABLES_H

#include "common.h"
#include "main/game_state.h"

// the 8-byte per-level records listed by charLevels, one table per character (invented names,
// R7)
typedef struct {
    u32     exp;            // the gameChar_t exp the level starts at (compared unsigned)
    u8      hp;             // the HP it adds: subtracted from gameChar_t hp and maxHp
                            // (Game_CalcMaxHpMp walks the column with a byte pointer, so a
                            // byte, not a field)
    u8      mp;             // ... the MP, likewise
    u32     strength : 4;   // ... added to gameChar_t strength (Game_RaiseLevelStats)
    u32     vitality : 4;   // ... vitality
    u32     sorcery : 4;    // ... sorcery
    u32     response : 4;   // ... response
} charLevel_t;

// A halfword of itemDef_t that retail reads both whole (lhu, flag bits and fields above bit 7)
// and by its bytes (lbu): a union (invented names, R7)
typedef union {
    u16 half;
    u8  byte[2];
} itemDefHalf_t;

// Where an item or skill can be used and on whom: the halfword of itemDefs, armDefs, spellDefs and
// fastDrawDefs that holds both as bit fields (invented names, R7; the targets are those of the
// spells' help lines, "Increase defense/ally", "Make enemy sleep/group", "Blind all enemies",
// ..). enemySkillDefs has the targets too, but seen from the party: the monsters' Heal has
// TARGET_ENEMY, their blows TARGET_ALLY
#define ITEMF_USED_UP           0x1     // itemDef_t.use: one less after its use (Game_UseUpItem)
#define USABLE_IN_BATTLE        0x1
#define USABLE_ON_FIELD         0x2
#define TARGET_GROUP            0x01    // "/group": every enemy of a group
#define TARGET_ENEMIES          0x02    // "/all enemies": every group
#define TARGET_ENEMY            0x04    // "/enemy"
#define TARGET_PARTY            0x08    // "/party"
#define TARGET_ALLY             0x10    // "/ally"
#define TARGETS_FOES            ( TARGET_GROUP | TARGET_ENEMIES | TARGET_ENEMY )
#define TARGETS_ALLIES          ( TARGET_PARTY | TARGET_ALLY )
#define TARGETS_MANY            ( TARGET_GROUP | TARGET_ENEMIES | TARGET_PARTY )  // no single unit

// The item records itemDefs, 0x24 bytes per item id (256; the ids of itemNames, gameState.items and
// gameChar_t.equip). Read by menu_list, game_item, game_spell, btl_turn, btl_unit, btl_party,
// btl_memberwin, menu_shop; Game_GetItemDef and btl_memberwin's Menu_GetItemDef return one. Type
// and member names invented (R7) from the bytes next to the names: "Heal Berry" ("Recover 200HP.")
// has stats[0] 200 and price 20, "Power Apple" ("Increase Strength 1 point.") stats[0] 1, a sword
// ("Arctic Blade") stats[4], a vest stats[5]
typedef struct {
    u8              chars : 4;      // bit per character id that can equip or use it (1 << CHAR_*;
                                    // Game_CanEquip, menu_shop). u8 container: US (2.7.2) reads it
                                    // with lhu either way, EU (cdk) with lbu, which only u8 gives
                                    // (Menu_DrawShopBuy and the Menu_ShopBuyInput draft EU-exact,
                                    // Game_CanEquip one word closer; lane 91)
    u8              unk_0_4 : 4;
    u8              slots;          // the equipment slots it fits: bit EQUIP_BIT( slot ), 0 for
                                    // none (Game_CanEquip, menu_shop). EQUIP_RUNE's bit 0 also
                                    // makes stats percentages (Game_GetEquipStat)
    itemDefHalf_t   use;            // half: ITEMF_USED_UP, from bit 1 where it can be used
                                    // (USABLE_*, Menu_CanUseItem), from bit 3 its target
                                    // (TARGET_*, Menu_GetItemTarget); byte[1] of what is worn:
                                    // the elements of its attack (ELEM_*, Btl_LoadElements,
                                    // Spell_Field), of a cure: the states it keeps, the first
                                    // eight UST_* (Game_UseCureItem)
    u8              weakElements;   // or-ed into the wearer's (Btl_LoadElements); of a cure: the
                                    // states it keeps, the second eight
    u8              resistElements;
    u8              absorbElements;
    u8              nullElements;
    u16             stats[STAT_COUNT]; // by STAT_*, as charEquip_t.stats: what it adds
                                    // when equipped (Game_GetEquipStat; Game_UseStatItem adds
                                    // the first four and STAT_LUCK to a character's stats for
                                    // good); for a healing item [0] is the HP and [1] the MP it
                                    // restores
    u16             price;          // in Gella; the shop pays 3/4 of it (Menu_ShopSellInput),
                                    // 0 = cannot be sold
    itemDefHalf_t   mysticUse;      // byte[0] of an accessory: the percentage it adds to the HP
                                    // or MP (Game_AddHpMpBonus); half: from bit 9 and from bit 11
                                    // USABLE_* and TARGET_* while Cecilia uses FORCE_MYSTIC, the
                                    // item's hidden power (btl_memberwin). Bit 10 is clear for the
                                    // ones that cast their spell, set for the berries, cures and
                                    // charms (btl_party)
    u8              spell;          // the spell it casts under FORCE_MYSTIC (Game_UseSpellItem)
    u8              sortKey;        // the order of "Arrange" (Menu_SortItems)
    u8              abilities[4];   // bits ABIL_*, copied to a battle unit's abilities
                                    // (Btl_LoadAccessoryAbilities); in the field ABIL_REGEN_HP and
                                    // the like are tested by their byte and bit (Fld_CountSteps,
                                    // Game_AddHpMpBonus)
} itemDef_t;

// The elements of an attack, the bits of the element members below (armDef_t, fastDrawDef_t,
// spellDef_t, ...; copied to a battle unit's hitElements, matched against the targets by
// Btl_PickWeakUnit). From the spells and their help lines: "Break" ("Earth magic") has 0x80,
// "Freeze" ("Water") 0x40, "Flame" ("Fire") 0x20, "Vortex" ("Wind") 0x10, "Spark" ("Thunder")
// 0x08, "Saint" ("Holy") 0x04, "Darkness" ("Evil") 0x02, and "Rainbow" ("All 7 attr.") 0xFE.
// Invented names, R7
#define ELEM_EARTH              0x80
#define ELEM_WATER              0x40
#define ELEM_FIRE               0x20
#define ELEM_WIND               0x10
#define ELEM_THUNDER            0x08
#define ELEM_HOLY               0x04
#define ELEM_EVIL               0x02

// Item ids the code names (itemNames; invented names, R7): the berries that do not wake a fallen
// character (game_item), the items the field allows only on the world map (menu_skill's
// Menu_CanUseItemHere), the two coins of the battle's item sound (btl_party), the items of the Auto
// Battle (btl_auto's Btl_FindAutoItem, btl_auto_cecilia), the battle item window's two special
// cases (btl_memberwin), and the 21 Guardian runes "Earth Rune" .. "Hope Rune", ITEM_FIRST_RUNE on,
// worn in the EQUIP_RUNE slot (a rune index is id - ITEM_FIRST_RUNE; btl_unit,
// btl_forcewin, btl_auto, btl_auto_cecilia)
#define ITEM_HEAL_BERRY         0x00        // "Heal Berry"
#define ITEM_POTION_BERRY       0x01        // "Potion Berry"
#define ITEM_MEGA_BERRY         0x02        // "Mega Berry"
#define ITEM_REVIVE_FRUIT       0x04        // "Revive Fruit"
#define ITEM_ANTIDOTE           0x06        // "Antidote": "Cure ~Poison^.", the first of the
                                            // eight items that cure a state (btl_itemcmd)
#define ITEM_MEDICINE           0x07        // "Medicine"
#define ITEM_MAGIC_MAP          0x14        // "Magic Map"
#define ITEM_GELLA_COIN         0x15        // "1 Gella Coin"
#define ITEM_BULLET_CLIP        0x19        // "Bullet Clip": "Supply ARMs' ammo to MAX." (the
                                            // item windows of menu_skill and btl_memberwin open
                                            // Rudy's ARM list for it)
#define ITEM_SECRET_SIGN        0x1A        // "Secret Sign": "Consume 1 less MP/Fast Draw."
                                            // (menu_skill's item window opens Jack's list for it)
#define ITEM_CREST_GRAPH        0x1B        // "Crest Graph": "Bind magic to this crest." (the Magic
                                            // Guild, menu_shop)
#define ITEM_POWER_APPLE        0x1C        // "Power Apple" .. "Agile Apple" (0x1F): "Increase
                                            // Strength 1 point." .., STAT_STRENGTH .. RESPONSE
                                            // (menu_party marks the stat)
#define ITEM_LUCKY_CARD         0x21        // "Lucky Card"
#define ITEM_DIST_DIMS          0x47        // "Dist Dims": "Weapon for the right arm."
                                            // (btl_memberwin)
#define ITEM_FIRST_CHARM        0x48        // "Moon Stone": "Nullify ~Poison^.", the first of the
                                            // eight accessories that keep a state off, in the
                                            // order of the cures from ITEM_ANTIDOTE
                                            // (btl_itemcmd)
#define ITEM_FIRST_RUNE         0xB5        // "Earth Rune"
#define ITEM_DEATH_RUNE         0xBC
#define ITEM_CASTLE_RUNE        0xC4
#define ITEM_LIFE_RUNE          0xC5
#define ITEM_LOVE_RUNE          0xC7
#define RUNE_COUNT              21
#define ITEM_SMALL_FLOWER       0xF0        // "Small Flower": raises the luck (menu_party)
#define ITEM_OCARINA            0xF2        // "Ocarina"

// The ARMs, Rudy's guns ("Hand Cann.", "Prism Ray", .. armNames): 0xC-byte records armDefs by ARM
// id (8). Used by fld_party, fld_expr, btl_turn, btl_auto, btl_auto_rudy, btl_auto_cecilia,
// menu_shop; Btl_GetArmDef returns one. The upgrade shop (menu_shop) adds a level per stat:
// Game_GetArmAttack, Game_GetArmHit and Game_GetArmBullets. Type and member names invented (R7)
typedef struct {
    u8  hit;                    // accuracy: 85 for the "Hand Cann."; +2 per level
                                // (Game_GetArmHit)
    u8  bullets;                // the ammo: 8, 8, 5, 5, 5, 8, 3; +1 per level, refilled into
                                // armSlot_t.bullets (Game_GetArmBullets, fld_party)
    u16 attack;                 // with armAttackUps per level (Game_GetArmAttack)
    u16 usable : 2;             // USABLE_* (Game_IsArmUsable)
    u16 targets : 5;            // TARGET_* (Game_GetArmTarget)
    u16 unk_4_7 : 1;
    u8  element;                // ELEM_* (Btl_CalcDamage)
    u8  unk_6[0x2];
    u8  unk_8;                  // 81, 1 or 7; only func_8009D8B4 reads it
    u8  unk_9;
    u8  sound;                  // the voice of the skill (battleMenuRingSound,
                                // Btl_CueSkillSound), as in the three tables below, which number
                                // the sounds alike; 0xFF none
    u8  unk_B;
} armDef_t;

// The spells, Cecilia's magic ("Shield", "Protect", .. spellNames, with their help lines
// spellHelp): 0xE-byte records spellDefs by spell id (110; the last ten, "Poison" .. "Senseless",
// are the states that items and enemies cast). Used by menu_list, game_spell, btl_turn, btl_unit,
// btl_party, btl_monster, btl_ai .. btl_auto_cecilia; Game_GetSpellDef returns one. Type and member
// names invented (R7)
typedef struct {
    u8  guild;                  /* 0, 1: the Magic Guild that binds it (the row of bindSpells);
                                   0x10 for the spells no guild has. No reader */
    u8  cost;                   /* the MP it takes (Game_PaySpell, Btl_CanPaySpell): "Heal" 3,
                                   "Revive" 12 */
    u16 crests;                 /* the two crests that bind it, 0x80, 0x20, 0x10, 0x40 for
                                   crest 0..3 (Geo, Fray, Wing, Muse): the first in the low
                                   byte, the second in the high (bindSpells has the same, but for
                                   "Dummy Doll" and "Eraser"). No reader */
    u16 power;                  /* multiplies a unit's stats[STAT_SORCERY] (Btl_GetSpellAmount,
                                   btl_unit: lhu);
                                   the amount of a healing spell ("Heal" 100, "Hi-Heal" 9999) */
    u16 usable : 2;             /* USABLE_* (Game_IsSpellUsable) */
    u16 targets : 5;            /* TARGET_* (Game_GetSpellTarget) */
    u16 unk_6_7 : 1;
    u8  mask;                   /* an attack's ELEM_* (passed to Btl_PickWeakUnit, copied to the
                                   unit's hitElements); a cure's: the states it keeps, the first
                                   eight UST_* (Spell_Heal) */
    u8  timer;                  /* a state's stateTimers value, negative as the states count
                                   (Spell_Sleep, ..); a healing spell's HP per point of
                                   STAT_SORCERY (Spell_Heal) */
    u8  chance;                 /* out of 100 (Btl_Chance) */
    u8  keepStates;             /* a cure's: the states it keeps, the second eight */
    u8  unk_B;
    u8  sound;                  /* as armDef_t.sound */
    u8  absorbable;             /* set: UST_SUCTION and ABIL_ABSORB_MAGIC turn the spell
                                   into MP (btl_party's Btl_AbsorbsSpell); also picks the cast's
                                   ring (Btl_StartAbsorbableCastRing or Btl_StartCastRing) */
} spellDef_t;

// Spell ids the code names (spellNames; invented names, R7): the healing spells of game_spell, the
// field spells menu_skill's Menu_CanCastSpellHere restricts and the spells of Cecilia's Auto Battle
// (btl_auto_cecilia)
#define SPELL_SHIELD            0x00        // "Shield"
#define SPELL_REVIVE            0x04        // "Revive"
#define SPELL_HEAL              0x05        // "Heal"
#define SPELL_DARK_BLOW         0x09        // "Dark Blow"
#define SPELL_LIGHT_BLOW        0x0A        // "Light Blow"
#define SPELL_ESCAPE            0x0E        // "Escape": "Warp to dungeon entrance"
#define SPELL_SLEEP             0x13        // "Sleep"
#define SPELL_CONFUSION         0x1B        // "Confusion"
#define SPELL_HI_SHIELD         0x20        // "Hi-Shield"
#define SPELL_HYPER             0x22        // "Hyper"
#define SPELL_INVISIBLE         0x23        // "Invisible": "Decrease encounter rate"
#define SPELL_HI_REVIVE         0x24        // "Hi-Revive"
#define SPELL_HI_HEAL           0x25        // "Hi-Heal"
#define SPELL_REMEDY            0x26        // "Remedy"
#define SPELL_RESTORE           0x27        // "Restore"
#define SPELL_TELEPORT          0x2F        // "Teleport": "Warp to a known town"
#define SPELL_RANDOMIZER        0x36        // "Randomizer": draws another spell (Btl_StartCmd)
#define SPELL_HI_REMEDY         0x57        // "Hi-Remedy"

// The Fast Draws, Jack's techniques ("Psycho Crack", "Sonic Buster", .. fastDrawNames): the
// 0xC-byte records fastDrawDefs, one per kind (the low four bits of an id of Jack's list,
// gameState.fastDraws; Btl_GetFastDrawDef returns one). Read by fld_party, fld_expr, btl_turn,
// btl_auto, btl_auto_jack and btl_uppereffect. The halfword at +4 is split like spellDef_t's at +6:
// btl_auto and btl_auto_jack read it with lhu as a 5-bit field at bit 2, and btl_turn's
// Btl_CalcDamage reads +5 as a byte, next to spellDef_t's element. Type and member names
// invented (R7)
typedef struct {
    u8  chanceClass;            /* 0..4: how hard it is to learn (Btl_GetFastDrawClass,
                                   Btl_RollFastDraw) */
    u8  cost;                   /* copied to fastDrawSlot_t.cost */
    u16 power;                  /* the amount passed to Btl_FastDrawDamage (btl_uppereffect) */
    u16 usable : 2;             /* USABLE_* (Game_IsFastDrawUsable) */
    u16 targets : 5;            /* TARGET_* (Game_GetFastDrawTarget) */
    u16 unk_4_7 : 1;
    u8  element;                /* ELEM_*; copied to the unit's hitElements (Btl_CalcDamage) */
    u8  timer;                  /* the stateTimers value of UST_CONFUSION ("Psycho Crack") or
                                   UST_NULLIFY ("Shadow Bind"); of FASTDRAW_BLAST_CHARGE an
                                   amount (btl_uppereffect) */
    u8  chance;                 /* out of 100 (Btl_Chance, Btl_FastDrawChance) */
    u8  hitChance;              /* 100, but 50 for FASTDRAW_SLASH_RAVE: its chance of each further
                                   hit (Btl_RollSlashRaveHit) */
    u8  unk_9;
    u8  sound;                  /* as armDef_t.sound */
    u8  unk_B;
} fastDrawDef_t;

// Fast Draw kinds the code tests (fastDrawNames; invented names, R7)
#define FASTDRAW_HEAL_BLADE     4           // "Heal Blade": Jack's heal (btl_auto_jack)
#define FASTDRAW_BLAST_CHARGE   6           // "Blast Charge"
#define FASTDRAW_SLASH_RAVE     7           // "Slash Rave": up to ten hits (Btl_RollSlashRaveHit)
#define FASTDRAW_TRUMP_CARD     15          // "Trump Card": power by Jack's hp (trumpCardLevel)

// The files an action of the battle needs from the disc (invented names, R7): the lists
// actionFileLists (btl_status), one per kind of action, by the action's id. Btl_LoadActionFiles reads
// the effect overlay, Btl_LoadImages (btl_main) loads its images
typedef struct {
    u16 bin;                    /* 0: none; else the archive BIN_CDEF + bin - 1 (1 in every list) */
    u8  ids[6];                 /* 0xFF: none. [0] the overlay in it, cdef00..cdef12; [1] the CLUT
                                   and [2] the image, files of Btl_GetFile's kind 5 */
} actionFiles_t;

// the entries of a short icon list (optionEntries, itemMenuEntries): an icon cell and its text
// (invented names, R7)
typedef struct {
    u8      col;        // icon column (* 12)
    u8      row;        // icon row (* 12)
    u8      palette;    // icon palette (* 16)
    char    text[1];    // NUL-terminated ("Controller", "Use/Trade", ..)
} menuEntry_t;

// one entry of itemNames: the item's icon palette and its name (invented names, R7)
typedef struct {
    u8      palette;    // the clut column of its icon (GetClut( palette * 16, 0x1F3 ));
                        // 0xFF: no item (an unused id)
    char    name[1];    // NUL-terminated ("Heal Berry", ..)
} itemName_t;

// A place of the world map the spell Teleport goes to ("Surf Village", "Curan Abbey", ..; 15, each
// with a flag from 460 on that lists it; invented names, R7): the list of menu_optionpage's
// OPTION_TELEPORT, the dots on menu_controller's map, and where fld_player's Fld_StepEscape puts
// the party and the vehicles
typedef struct {
    u8  map;            // its name in placeNames
    u8  world;          // the world map's number (worldMode's less 1)
    s16 x;
    s16 z;
    s16 vehicle0X;      // for gameState.vehicles[0] and [1]
    s16 vehicle0Z;
    s16 vehicle1X;
    s16 vehicle1Z;
} teleportPlace_t;

#define TELEPORT_PLACES     15
#define FLAG_TELEPORT       460     // gameFlags: + i once place i is known

// The enemies' skills ("Brutal Attack!", "Powerful Blow!", "Paralysis!", .. enemySkillNames):
// 0xA-byte records enemySkillDefs by the action of a command of kind 0xFD (214; used by btl_turn,
// btl_unit, btl_uppereffect; Btl_GetEnemySkillDef returns one). Type and member names invented (R7)
typedef struct {
    u16 power;                  /* a percentage of the damage (Btl_SkillHit) or of the target's
                                   maxHp (Btl_SkillMaxHpHit); times STAT_SORCERY for magic
                                   (Btl_SkillMagicHit) */
    u16 kind : 2;               /* 0x1 a skill, 0x2 a spell (Btl_IsEnemySkillSpell) */
    u16 targets : 5;            /* TARGET_*, seen from the party (Btl_GetEnemySkillTarget) */
    u16 unk_2_7 : 1;
    u8  element;                /* ELEM_*: copied to the unit's hitElements (Btl_CalcDamage) */
    u8  unk_4;                  /* the spells': as spellDef_t.timer; no reader */
    u8  chance;                 /* out of 100 (Btl_SkillSetState); the amount of a boost
                                   (Btl_SkillBustis) */
    u8  unk_6[0x2];
    u8  sound;                  /* as armDef_t.sound */
    u8  unk_9;
} enemySkillDef_t;

// The Guardians: 0xA-byte records guardianDefs by rune index (the Guardian rune in the EQUIP_RUNE
// slot less ITEM_FIRST_RUNE, Btl_GetRuneIndex; used by btl_auto .. btl_auto_cecilia,
// btl_uppereffect, btl_party; Btl_GetGuardianDef returns one). The element follows the rune: "Earth
// Rune" ELEM_EARTH, "Water Rune" ELEM_WATER, "Fire Rune" ELEM_FIRE, "Wind Rune" ELEM_WIND, "Thunder
// Rune" ELEM_THUNDER. Retail reads every byte from +4 on as its own u8 (Btl_PartySummon,
// Btl_SummonGuardian, Btl_GuardianSetState). Type and member names invented (R7)
typedef struct {
    u16 power;                  /* an amount (Btl_GuardianCastleRune, Btl_GuardianLifeRune) */
    u8  element;                /* ELEM_*: passed to Btl_CountByElements as its mask, copied to the
                                   unit's hitElements (Btl_CalcDamage) */
    u8  unk_3;                  /* no reader seen */
    u8  chance;                 /* in percent (Btl_GuardianSetState) */
    u8  sound;                  /* as armDef_t.sound (Btl_PartySummon) */
    u8  fieldR;                 /* the field's colour while it is there (Btl_PartySummon) */
    u8  fieldG;
    u8  fieldB;
    u8  onParty;                /* not 0: works on the party, not on the monsters
                                   (Btl_SummonGuardian): the Life Rune, .. */
} guardianDef_t;

// in address order
extern s16              floorDamage[3];     // 10, 100, 500 (Fld_StepDamageFloor)
extern s16              knockBackDamage;    // 8 (Fld_KnockBack)
extern char             charNames[][17];    // by character id (CHAR_*): "Rudy", "Jack",
                                            // "Cecilia", "Hanpan"; 17 bytes each (also read by
                                            // menu_list, menu_window, menu_party, menu_skill,
                                            // btl_status, btl_unit, btl_partywin, btl_memberwin,
                                            // menu_name, menu_shop)
extern char             classNames[4][19];  // the class names ("Outcast", "Swordsman",
                                            // "Magician", "Mouse"; menu_status's
                                            // Menu_StatusWinDraw)
extern char             conditionNames[5][7]; // the condition words ("WORST" .. "BEST";
                                            // Menu_StatusWinDraw)
extern char             *menuCaptions[];    // the main menu icons' captions ("Item: Use item",
                                            // "Skill: Use innate skill", ..; menu_main)
extern char             *btlCmdCaptions[11]; // the captions of the battle commands, by their
                                            // unk_15 ("Fight: Attack the enemy." ..; btl_menu)
extern char             *forceOnceText;     // "Force limited to once a turn!" (btl_menu)
extern itemName_t       *itemNames[256];    // by item id: icon palette and name
extern char             *itemHelp[256];     // by item id: "Recover 200HP.", ..
extern itemDef_t        itemDefs[256];      // by item id
extern char             *armNames[];        // by ARM id: "Hand Cann.", "Prism Ray", ..
extern char             *armHelp[];         // by ARM id: "Portable cannon/Single", ..
                                            // (Menu_ArmUpgradeInput)
extern armDef_t         armDefs[8];         // by ARM id
extern char             *fastDrawNames[];   // by Fast Draw id: "Psycho Crack", ..
extern fastDrawDef_t    fastDrawDefs[16];   // by kind (the id's low four bits)
extern char             *spellNames[];      // by spell id: "Shield", "Protect", ..
extern char             *spellHelp[];       // by spell id: "Increase defense/ally", ..
extern spellDef_t       spellDefs[];        // by spell id
extern char             *autoBattleNames[]; // the Auto Battle plans, six per character:
                                            // "Manual", "All Out", "Balanced", "Defense",
                                            // "Survival", "Reserve" (menu_status)
extern char             *autoBattleHelp[];  // their help lines, six per character
extern s32              skillNames[];       // per character id, the name of its skill list:
                                            // "ARMs", "Fast Draw", "Magic" (pointers; read as
                                            // a message argument's n, menu_status)
extern menuEntry_t      *optionEntries[];   // the options list ("Controller", "MVS", "Sound",
                                            // "Screen Svr", "Cursor", "Screen", "Icon",
                                            // "Window", "Load"; menu_status's Menu_OptionsWindow)
extern char             *optionHelp[];      // their help lines ("Change sound options.", ..)
extern menuEntry_t      *itemMenuEntries[]; // the item window's list: "Use/Trade", "Arrange"

// the labels of the option pages (Menu_OptionPageDraw), page n for entry n of optionEntries; the
// first character of each is skipped when shown
extern char             *stereoText;        // page 0: "Stereo", a leftover (the entry opens
                                            // MSCREEN_CONTROLLER instead)
extern char             *soundLabels[2];    // page 2: "Stereo", "Mono" (gameSettings.soundMode)
extern char             *cursorLabels[2];   // page 4, first row: "Return", "Memory"
                                            // (gameSettings.cursorMemory)
extern char             *screenUpDownLabel; // page 5: "Up/Down"
extern char             *screenLeftRightLabel; // page 5: "Left/Right"
extern char             *saverLabels[2];    // page 3: "OFF", "ON" (gameSettings.screenSaver)
extern char             *screenEntryLabels[3]; // page 5, per entry: "Main Screen", "Sub Screen
                                            // 1", "Sub Screen 2"
extern char             *soundSwitchLabels[2]; // page 2, the option bits of sndFlags: "SE
                                            // OFF ON", "BGM OFF ON"
extern char             *cmdCursorLabel;    // page 4: "Battle Command"
extern char             *cmdCursorLabels[2]; // page 4, second row: "Neutral", "Fixed"
                                            // (gameSettings.cmdCursorFixed)
extern char             *saverTimeLabel;    // page 3: "Time"
extern char             *mvsLabels[5];      // page 1: "Motion View" .. "Top View" (MVS_*)

extern char             *itemMenuHelp[];    // help of itemMenuEntries: "Item management.",
                                            // "Automatically arrange items."
extern char             *equipTexts[];      // the equip window's help: [EQUIP_*] "Nothing
                                            // equipped.", [5] "Auto equip weapons and armor.",
                                            // [6] "Remaining bullets", [7], [8] "MP consumption"
extern char             *noneTexts[];       // { "-------", "Cannot select." } (menu_status,
                                            // menu_tools)
extern char             *placeNames[];      // the place names, "Filgaia", "Elw World", "Surf
                                            // Village", .., by map (menu_optionpage's pages
                                            // OPTION_MAP and OPTION_TELEPORT)
extern char             *cardMessages[];    // "Copy save data to..", ..: a flag byte (1: with sound
                                            // 3), then the text (UT0.OVR's Card_ShowMessage)
extern char             *iconEditorTexts[21];  // the icon editor's names of the menu icons (UT0);
                                            // [20] is its title, "Icon"
extern char             *windowEditorTexts[10];  // the window editor's names of the parts of the
                                            // frame ("Corner" ..); [9] is its title, "Window"
extern teleportPlace_t teleportPlaces[];
extern u8               hiddenMaps[];       // the maps the page OPTION_MAP leaves out: 25 (no
                                            // program), then 0xFF
extern charLevel_t      *charLevels[];      // per character id, its table of levels
extern char             *cardTexts[22];     // "Checking Memory card.", ..; [20] and [21] are
                                            // menu_shop's titles, [0] and [2]..[7] the load
                                            // screen's (UT0.OVR)
extern s16              armAttackUps[][8];  // the attack an ARM's attack level adds, per ARM
                                            // id and level (Game_GetArmAttack)
extern u16              armUpgradeCosts[][7][3]; // the Gella of the next level, per ARM id,
                                            // level and stat (Menu_ArmUpgradeInput)
extern u8               bindSpells[][2][4][4];  // the spells a Magic Guild binds: per guild, magic
                                            // type (White, Black), crest one and crest two
                                            // (Geo, Fray, Wing, Muse; Menu_BindSpellInput)
extern char             *saveTitles[3];     // [1], [2] the Shift-JIS titles of a save
                                            // (UT0.OVR's Card_Save); [0] holds its own
                                            // address
extern u8               runnerNames[0x5A];  // the names of the best five runners, 18 bytes each
                                            // ("McDullen", "Peter", ..; NAME_RUNNER; in the
                                            // save data)
extern char             runnersTitle[];     // "Best 5 Runners!!", their title
                                            // (Menu_DrawBestRunners, menu_saver)
extern u8               *commonScripts[];   // scripts Fld_StartCommonScript starts by number
extern actorDef_t       vehicleDefs[4];     // the vehicles' actor definitions, [v + 1], and
extern actorKind_t      vehicleKinds[4];    // their kind records (Fld_PlaceVehicle, the only
                                            // user; invented names, R7)
// Btl_ShowMessage (btl_unit), the battle messages:
extern char             *btlMessages[];     // by message id: "Preemptive Strike!!!",
                                            // "Ambushed!!!", " runs away.", ..; the first
                                            // character is skipped by some (D_80019DB0 is
                                            // entry 1)
extern char             (*elementNames[])[8]; // [0]: "None", "Mind", "Evil", ..,
                                            // 8 bytes each; the entry after
                                            // btlMessages[20]
extern char             *monsterNames[256]; // the enemies' names ("Gagison", "Flurity", ..),
                                            // by a battle group's name (btl_unit, btl_menu)
extern u8               *enemySkillNames[214]; // by skill id: a kind byte (indexes enemySkillKinds,
                                            // btl_enemycmd), then the name ("Brutal Attack!", ..)
extern actionFiles_t    *enemySkillFiles[214]; // by enemy skill id; [0], without files, stands in
                                            // for any other empty entry (Btl_LoadActionFiles)
extern enemySkillDef_t  enemySkillDefs[214]; // by skill id (btl_turn, btl_unit, btl_uppereffect)
extern char             *forceHelp[];       // per party id, the help texts of its four Force
                                            // commands (btl_forcewin Btl_ForceWinUpdate:
                                            // [id * 4 + command])
extern char             *forceNames[13];    // the Force commands, four per character id: "ARM
                                            // Lock On", "Summon Guardian", "Protector", "Fury
                                            // Shot" (Rudy), "Accelerator", .. (Jack), "Mystic",
                                            // .. (Cecilia); [12] the missing one (btl_forcewin);
                                            // also message arguments (Btl_ShowMessage)
extern s16              forceGains[];       // Btl_GainForce (btl_unit)
extern s16              forceLevelPcts[5];  // 0, 10, ... 40, by a battle unit's forceLevel
                                            // (btl_turn, btl_target, btl_unit)
extern char             *guardianNames[RUNE_COUNT]; // "Gurdijeff", ..; the first byte is skipped
                                            // (Btl_ShowMessage)
extern actionFiles_t    *summonFiles[RUNE_COUNT]; // by summonPlace, the Guardian summoned
                                            // (Btl_PartySummon)
extern guardianDef_t    guardianDefs[];     // by rune index
extern u_long *const    ut0Buffer;          // the last word of the tables: a load buffer,
                                            // 0x801B0000 (Menu_EnterOverlayScreen, btl_main)

// the fonts, in the unattributed zero table 0x8001F110-0x80020910 after the tables (read by
// menu_window)
extern u8               fontGlyphs[][96 * 16]; // 96 glyphs of 8x16 pixels (16 bytes) per font

#endif /* MAIN_GAME_TABLES_H */
