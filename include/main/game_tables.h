// game_tables.h -- the const game tables 0x80011A90-0x8001E50C (names, items, ARMs, stats, menu
// texts) and the fonts in the zero table 0x8001F110-0x80020910
//
// Owner: open. The tables sit in the unattributed rodata block between 53710's and 55710's
// .rodata (config/main.yaml: data-only object(s), AGENTS.md section 2), so no unit defines them
// yet; the shared-headers lane keeps this header until that block is split.

#ifndef MAIN_GAME_TABLES_H
#define MAIN_GAME_TABLES_H

#include "common.h"
#include "main/game_state.h"

// the 8-byte per-level records listed by D_800187A4 (one table per character)
typedef struct {
    u32     unk_0;          // the gameChar_t exp the level starts at (compared unsigned)
    u8      unk_4_0;        // subtracted from gameChar_t hp and maxHp (func_80046CE8
                            // walks the column with a byte pointer, so a byte, not a field)
    u8      unk_4_8;        // ... mp and maxMp (likewise)
    u32     unk_4_16 : 4;   // ... unk_C
    u32     unk_4_20 : 4;   // ... unk_E
    u32     unk_4_24 : 4;   // ... unk_10
    u32     unk_4_28 : 4;   // ... unk_12
} unkLevel_t;

// A halfword of UnkStruct_800139CC that retail reads both whole (lhu, flag bits and fields above
// bit 7) and by its bytes (lbu): a union (placeholder names, R7)
typedef union {
    u16 half;
    u8  byte[2];
} unk800139CCHalf_t;

// 0x24-byte records per entry id (read by 33EE8, 5BA18, 6C9EC, 712B4, 83188, 97C70; 83188's
// func_800950C8 returns one); placeholder names, R7
typedef struct {
    u8                  unk_0_0 : 4;    // bit per character id 0..3 (func_80046178, 97C70).
                                        // u8 container: US (2.7.2) reads it with lhu either
                                        // way, EU (cdk) with lbu, which only u8 gives
                                        // (func_800A8D44 and the func_800A9FBC draft EU-exact,
                                        // func_80046178 one word closer; lane 91)
    u8                  unk_0_4 : 4;
    u8                  unk_1;          // flags: bit 0 makes unk_8 percentages
                                        // (func_800461DC), bits 4.. per party slot
                                        // (func_80046178, 97C70)
    unk800139CCHalf_t   unk_2;          // half: bit 0 used up (func_800470BC), bits 1-2 tested by
                                        // func_800950E4, bits 3-7 a field; byte[1]: a status
                                        // mask (func_800487F0), with unk_4..unk_7 or-ed into a
                                        // battle unit's unk_F0..unk_F4 (func_80080018)
    u8                  unk_4;
    u8                  unk_5;
    u8                  unk_6;
    u8                  unk_7;
    u16                 unk_8[9];       // per stat, as UnkStruct_800A8950.unk_C: func_800461DC
                                        // indexes it, func_800475B8 adds [0..3] and [8] to a
                                        // character's unk_C..unk_12 and unk_1C
    u16                 unk_1A;         // price: func_800AB3B0 pays 3/4 of it per entry sold, 0 =
                                        // cannot be sold
    unk800139CCHalf_t   unk_1C;         // byte[0]: a percentage (func_80046BFC); half: bits 9-10
                                        // and 11-15 as unk_2's bits 1-2 and 3-7, for character 2
                                        // with unk_F9 set (83188, 712B4)
    u8                  unk_1E;
    u8                  unk_1F;         // the sort key of the entry list (func_80045E74)
    u8                  unk_20[4];      // copied to a battle unit's unk_F5 (func_800703AC);
                                        // [1], [2]: flags (func_80046908, func_80046BFC)
} UnkStruct_800139CC;

// 0xC-byte records (used by 8B14C, 97C70; func_8009D824 returns one)
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u16 unk_2;
    u16 unk_4_0 : 2;            // flags 0x1, 0x2 (func_8009D840)
    u16 unk_4_2 : 5;            // a 5-bit value (func_8009D888; 858BC tests it against a mask)
    u16 unk_4_7 : 1;
    u8  unk_5;                  // copied to the unit's unk_10E (func_80070B78)
    u8  unk_6[0x2];
    u8  unk_8;
    u8  unk_9[0x3];
} UnkEntry_80015F2C;

// 0xE-byte entries at 0x800173E4 (used by 5BA18, 712B4, 74684, 858BC, 8B14C)
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u16 unk_2;
    u16 unk_4;                  /* multiplies a unit's unk_DE[2] (func_80081D3C, 6C9EC: lhu) */
    u16 unk_6_0 : 2;
    u16 unk_6_2 : 5;            /* 5BA18 tests 0x18, 8B14C tests 0x1 and 0x2 */
    u16 unk_6_7 : 1;
    u8  unk_7;                  /* passed to func_800724FC as its mask */
    u8  unk_8[0x5];
    u8  unk_D;                  /* read by 712B4 and 74684 */
} UnkEntry_800173E4;

// the 0xC-byte records at 0x80016460, one per kind (the low four bits of a character-1 list id,
// unkList1_t; func_8009DFD8 returns one). Read by 1EEF4, 33EE8, 5BA18, 858BC and 8CCB8. The
// halfword at +4 is split like UnkEntry_800173E4's at +6: 858BC reads it with lhu as a 5-bit
// field at bit 2, and 5BA18's func_80070B78 reads +5 as a byte, next to unk_7 of D_800173E4.
// Placeholder names, R7
typedef struct {
    u8  unk_0;                  /* 0..4: the chance class of func_8009E06C */
    u8  unk_1;                  /* the cost copied to unkList1_t.unk_1 */
    u16 unk_2;                  /* the amount passed to func_8009E1A0 (8CCB8) */
    u16 unk_4_0 : 2;
    u16 unk_4_2 : 5;            /* 858BC tests 0x1 and 0x2 */
    u16 unk_4_7 : 1;
    u8  unk_5;                  /* copied to the unit's unk_10E (func_80070B78) */
    u8  unk_6;                  /* 8CCB8 stores it in unk_24[3] or unk_24[4] */
    u8  unk_7;                  /* a chance out of 100 (Btl_Chance, func_8009E164) */
    u8  unk_8;                  /* (func_8009E090) */
    u8  unk_9[0x3];
} UnkEntry_80016460;

// the 8-byte records the pointers of D_8001C8D8 point at (D_8001B10C, D_8001CC30, ...): a count
// and up to six ids, 0xFF = none. func_80071740 (5BA18) tests unk_0 and takes unk_2[0];
// func_80069CE0 (55710) reads unk_2[1] and unk_2[2]. Placeholder names, R7
typedef struct {
    u16 unk_0;                  /* entries in unk_2; 0 = none */
    u8  unk_2[6];
} UnkEntry_8001C8D8;

// the menu entries listed by D_80017D70: an icon cell and its text
typedef struct {
    u8      unk_0;      // icon column
    u8      unk_1;      // icon row
    u8      unk_2;      // icon palette
    char    unk_3[1];   // text, NUL-terminated
} unkMenuEntry_t;

// the entries listed by D_80011C3C: an icon palette and the name
typedef struct {
    u8      unk_0;      // icon palette
    char    unk_1[1];   // name, NUL-terminated
} unkEntryName_t;

// 0x0E-byte records, 15 entries scanned by 4F968's page 10; 1EEF4's func_800349A4 reads the six
// halfwords of record D_800D2D0C as three pairs: the first goes to func_8004CF78, the other two
// to records 0 and 1 at gameState.vehicles (their x, z)
typedef struct {
    u8  unk_0;
    u8  unk_1;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
} UnkStruct_800186CC;

// the 0xA-byte records at 0x8001CC84, by id (used by 5BA18, 6C9EC, 8CCB8; 8CCB8's func_8009EEB8
// returns one; placeholder names, R7)
typedef struct {
    u16 unk_0;                  /* a percentage of the target's (func_8009F188, func_8009F660) */
    u16 unk_2_0 : 2;            /* flags 0x1, 0x2 (func_8009EED4, func_8009EEF8) */
    u16 unk_2_2 : 5;            /* a 5-bit value (func_8009EF1C) */
    u16 unk_2_7 : 1;
    u8  unk_3;                  /* copied to the unit's unk_10E (func_80070B78) */
    u8  unk_4;
    u8  unk_5;                  /* a chance out of 100 (func_8009EF48) */
    u8  unk_6[0x4];
} UnkEntry_8001CC84;

// 0xA-byte entries (used by 858BC, 8B14C, 8CCB8, 712B4; func_800A0D2C returns one). Retail
// reads every byte from +4 on as its own u8 (func_80084A88, func_800A152C, func_800A0D48)
typedef struct {
    u16 unk_0;                  /* an amount (func_800A0F88, func_800A10E8) */
    u8  unk_2;                  /* passed to func_80072460 as its mask */
    u8  unk_3;                  /* no reader seen */
    u8  unk_4;                  /* a chance in percent (func_800A0D48) */
    u8  unk_5;
    u8  unk_6;
    u8  unk_7;
    u8  unk_8;
    u8  unk_9;                  /* tested by func_800A152C */
} UnkEntry_8001DA30;

// in address order
extern s16              D_80011AB0[3];      // 10, 100, 500 (func_800345E4)
extern s16              D_80011AB6;         // 8 (func_80033134)
extern char             D_80011ABC[][17];   // character names, 17 bytes each (also read by
                                            // 33EE8, 41554, 48D0C, 4A38C, 5BA18, 6C9EC, 827E4,
                                            // 83188, 966F8, 97C70)
extern char             D_80011B00[4][19];  // the class names ("Outcast", "Swordsman", "Magician",
                                            // "Mouse"; 4E220's func_8005F278)
extern char             D_80011B4C[5][7];   // the condition words ("WORST" .. "BEST";
                                            // func_8005F278)
extern char             *D_80011B74[];      // icon captions
extern char             *D_8001B000[11];    // the captions of the battle commands, by their
                                            // unk_15 ("Fight: Attack the enemy." ..; 7EDCC)
extern char             *D_8001D5F4;        // "Force limited to once a turn!" (7EDCC, 858BC)
extern unkEntryName_t   *D_80011C3C[];
extern char             *D_80012B18[];
extern UnkStruct_800139CC D_800139CC[];
extern char             *D_80015DD0[];      // names; the first character is skipped when shown
extern char             *D_80015E4C[];      // ARM descriptions (func_800AC2B0)
extern UnkEntry_80015F2C D_80015F2C[];
extern char             *D_80015F90[];      // names; the first character is skipped when
                                            // shown (func_800A7D28)
extern UnkEntry_80016460 D_80016460[16];
extern char             *D_80016524[];      // item names; the first character is skipped when
                                            // shown
extern char             *D_80016D18[];
extern UnkEntry_800173E4 D_800173E4[];
extern char             *D_800179EC[];      // six per character
extern char             *D_80017ACC[];      // six per character
extern s32              D_80017BC4[];       // per character
extern unkMenuEntry_t   *optionEntries[];   // the options list ("Controller", "MVS", "Sound",
                                            // "Screen Svr", "Cursor", "Screen", "Icon",
                                            // "Window", "Load"; 4E220's Menu_OptionsWindow)
extern char             *optionHelp[];      // their help lines ("Change sound options.", ..)
extern unkMenuEntry_t   *D_80017D70[];

// the labels of the option pages (Menu_OptionPageDraw), page n for entry n of optionEntries; the
// first character of each is skipped when shown
extern char             *D_80017D90;        // page 0
extern char             *soundLabels[2];    // page 2: "Stereo", "Mono" (gameSettings.soundMode)
extern char             *cursorLabels[2];   // page 4, first row: "Return", "Memory"
                                            // (gameSettings.cursorMemory)
extern char             *screenUpDownLabel; // page 5: "Up/Down"
extern char             *screenLeftRightLabel; // page 5: "Left/Right"
extern char             *saverLabels[2];    // page 3: "OFF", "ON" (gameSettings.screenSaver)
extern char             *screenEntryLabels[3]; // page 5, per entry: "Main Screen", "Sub Screen
                                            // 1", "Sub Screen 2"
extern char             *soundSwitchLabels[2]; // page 2, the option bits of D_800D2C7A: "SE
                                            // OFF ON", "BGM OFF ON"
extern char             *cmdCursorLabel;    // page 4: "Battle Command"
extern char             *cmdCursorLabels[2]; // page 4, second row: "Neutral", "Fixed"
                                            // (gameSettings.cmdCursorFixed)
extern char             *saverTimeLabel;    // page 3: "Time"
extern char             *mvsLabels[5];      // page 1: "Motion View" .. "Top View" (MVS_*)

extern char             *D_80017EF4[];
extern char             *D_80017EFC[];
extern char             *D_80017FAC[];      // { "-------", "Cannot select." } (4E220, 515FC)
extern char             *D_80018198[];      // string table (4F968)
extern char             *D_80019128[];      // messages: a flag byte (1: with sound 3), then the
                                            // text (UT0.OVR's func_801B2300)
extern char             *D_8001945C[21];    // the colour screen's texts ("Item" .. "Icon");
                                            // [20] is a message argument (UT0.OVR)
extern char             *D_80019528[10];    // the button screen's texts ("0 Corner" ..
                                            // "Window"); [9] is a message argument (UT0.OVR)
extern UnkStruct_800186CC D_800186CC[];
extern u8               D_8001879E[];       // 0xFF-terminated list of excluded entries (4F968)
extern unkLevel_t       *D_800187A4[];      // per character
extern char             *D_800195B0[22];    // messages: [20] and [21] are 97C70's titles,
                                            // [0] and [2]..[7] the load screen's (UT0.OVR)
extern s16              D_80019760[][8];    // stat value per ARM id and level
extern u16              D_800197E4[][7][3]; // upgrade cost per ARM id, level and stat
extern u8               D_80019938[][2][4][4];
extern char             *D_80019978[3];     // [1], [2] the Shift-JIS titles of a save
                                            // (UT0.OVR's func_801B8794); [0] holds its own
                                            // address
extern u8               D_80019A98[0x5A];   // copied from D_80110630 by func_800A73A0
extern char             D_80019AF2[];       // "Best 5 Runners!!", the title of the five
                                            // names in D_80019A98 (func_800B02A0, 9EC7C)
extern u8               *D_80019B08[];      // scripts func_800502E0 starts by number
extern UnkActorDef_800588A4 D_80019B34[4];  // the vehicles' actor definitions, [v + 1]
extern unkActorKind_t   D_80019B80[4];      // their kind records alike (Fld_PlaceVehicle,
                                            // the only user)
// func_8007D660 (6C9EC), the battle messages:
extern char             *D_80019DAC[];      // texts by message id; the first character is
                                            // skipped by some (D_80019DB0 is entry 1)
extern char             (*D_80019E00[])[8];// [0]: names of 8 bytes each, copied whole
extern char             *D_8001A434[256];   // the groups' names ("Gagison" ..), by a battle
                                            // group's unk_8 (6C9EC, 7EDCC)
extern u8               *D_8001BB48[];      // (6C9EC, 7D52C)
extern UnkEntry_8001C8D8 *D_8001C8D8[214]; // func_80071740 takes [0] when its own list is empty
extern UnkEntry_8001CC84 D_8001CC84[];      // by command id (5BA18, 6C9EC, 8CCB8)
extern char             *D_8001D5C0[];      // per party id, the help texts of its four commands
                                            // (858BC func_80096504: [id * 4 + command])
extern char             *D_8001D4E4[12];    // message arguments (func_8007D660)
extern s16              D_8001D7CC[];       // func_800808A8 (6C9EC)
extern s16              D_8001D7EA[5];      // 0, 10, ... 40, by a battle unit's unk_FA (5BA18,
                                            // 6C9EC)
extern char             *D_8001D7F8[];      // texts, the first character skipped
                                            // (func_8007D660)
extern UnkEntry_8001C8D8 *D_8001D930[21]; // by summonPlace, the place of a summon (func_80084A88)
extern UnkEntry_8001DA30 D_8001DA30[];
extern u_long *const    D_8001E508;         // the last word of the tables: a load buffer,
                                            // 0x801B0000 (func_80025130, 55710)

// the fonts, in the unattributed zero table 0x8001F110-0x80020910 after the tables (read by 41554)
extern u8               D_8001F110[][96 * 16];  // 96 glyphs of 8x16 pixels (16 bytes) per font

#endif /* MAIN_GAME_TABLES_H */
