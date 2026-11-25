// game_state.h -- the game state D_80133DD8 (party, characters, entries), the menu state and
// the message block
//
// Owner: open. These objects are .bss/.sbss commons in the unattributed rest of the bss, so no
// unit is proven to define them; the shared-headers lane keeps this header until one is. Units
// that only read them include it through main.h.

#ifndef MAIN_GAME_STATE_H
#define MAIN_GAME_STATE_H

#include "common.h"

// The menu state: the target of D_800D2C58 (records D_801176B8 for the main menu, D_80117698 for
// the battle menus; used by 33EE8, 472B0, 6C9EC, 7EDCC, 827E4, 858BC, 8CCB8; placeholder names,
// R7)
typedef struct {
    s16     unk_0;
    s16     unk_2;      // party slot, indexes D_80133DD8.unk_8
    s16     unk_4;
    s16     unk_6;
    s16     unk_8;
    s16     unk_A;
    s16     unk_C;
    s16     unk_E[3];   // per character id
    s16     unk_14[3];  // per character id
    s16     unk_1A[3];  // per character id
} unkMenuState_t;

// 8-byte menu records (used by 472B0, 48D0C (func_80059A3C, still asm), 7EDCC); D_800D2C6C points
// at the current one. .sbss commons: each unit that reaches them through $gp defines them
typedef struct {
    u16 unk_0;                  /* menu state 0..2 (func_80058A98 switches on it unsigned) */
    s16 unk_2;                  /* selected icon, 0..5 */
    s16 unk_4;                  /* blink timer, 0..31 */
    s16 unk_6;                  /* 7EDCC: a sound id in the low byte, -1 for none */
} UnkStruct_800D2E04;

// the 0x34-byte character records at D_80133DD8.unk_14, indexed by character id (0..2)
typedef struct {
    u8      unk_0;
    u8      unk_1;      // flags
    s16     unk_2;      // level
    s16     unk_4;
    s16     unk_6;
    s16     unk_8;
    s16     unk_A;
    s16     unk_C;
    s16     unk_E;
    s16     unk_10;
    s16     unk_12;
    s16     unk_14;
    s16     unk_16;
    s16     unk_18;
    s16     unk_1A;
    s16     unk_1C;
    s16     unk_1E;
    s32     unk_20;     // from unkLevel_t.unk_0 of the current level
    s16     unk_24[5];  // per equipment slot: entry id, < 0 for none
    u8      unk_2E;
    u8      unk_2F[0x5];
} unkCharacter_t;

// Record passed to func_800A8950 (97C70) and func_800461DC (33EE8): nine s16 values from 0x0C,
// five s16 slots from 0x24 (-1 empty). Its offsets are those of unkCharacter_t; whether it is one
// is open
typedef struct {
    u8  unk_0[0xC];
    s16 unk_C[9];
    u8  unk_1E[6];
    s16 unk_24[5];
} UnkStruct_800A8950;

// the per-character lists in the game state at D_80133DD8 (placeholder names, R7)
// 6-byte records (97C70: the ARM list; func_800AB91C..func_800AB9D0 read them)
typedef struct {
    u8      unk_0;          // id, indexes D_80015F2C; 0xFF = empty
    u8      unk_1[3];       // level per stat, 0..7 (func_800AC2B0 raises them)
    u16     unk_4;          // last value of func_800AB9D0 (func_800ABA18)
} unkList0_t;

typedef struct {
    s8      unk_0[2];
} unkList1_t;

// The party: character id per slot (D_80133DD8.unk_8, D_80134BD8, 7EDCC's D_800DD2D8). Copied
// as one 12-byte object (func_80093E68, func_800906C8, func_8007E934), so a struct
typedef struct {
    s32     unk_0[3];
} unkParty_t;

// target of D_80133DD8.unk_408 (472B0)
typedef struct {
    u32 unk_0;
    u8  unk_4[0x24];
    s16 unk_28;
} UnkStruct_801341E0;

// target of D_80133DD8.unk_410 (placeholder names, R7); func_80058A08 and func_80058A98 test
// unk_60 to unk_14A
typedef struct {
    u8      unk_0[0x12];
    s16     unk_12;
    u8      unk_14[0x4C];
    s16     unk_60;
    s16     unk_62;
    u8      unk_64[0x10];
    s16     unk_74;
    u8      unk_76[0x6];
    s32     unk_7C;
    u8      unk_80[0x60];
    s16     unk_E0;
    u8      unk_E2[0x10];
    s16     unk_F2;
    u8      unk_F4[0x56];
    s16     unk_14A;
} unk801341E8_t;

// 4-byte entries at D_80133DD8.unk_414, indexed by the arg2 of the 8B14C handlers (used by
// 6C9EC, 858BC, 8B14C)
typedef struct {
    u8  unk_0;
    u8  unk_1[0x3];
} UnkEntry_801341EC;

// The game state at D_80133DD8. Its members are reached only as members (R2): the symbols
// D_80133DE0, D_80133DEC, D_80133F4C, D_8013404C, D_801341E0, D_801341E8, D_801341EC, D_801341F8
// and D_80134208 that the asm still uses are addresses inside it. Member addressing is also what
// retail shows: 48D0C's frames need it (the separate D_80133DE0 spelling leaves GCC one stack
// slot short), and 55710/827E4 reach unk_8 and unk_420 from one base
typedef struct {
    u8                  unk_0[0x6];
    s16                 unk_6;          // 4F968 page 9: the entry the cursor starts on; 62670
                                        // sets it
    unkParty_t          unk_8;          // the party (= D_80133DE0)
    unkCharacter_t      unk_14[3];      // per character id (= D_80133DEC)
    u8                  unk_B0[0xC4];
    u8                  unk_174[0x100]; // per entry id, indexes D_80012B18 (= D_80133F4C)
    u8                  unk_274[0x100]; // kept in step with unk_174 (= D_8013404C)
    unkList0_t          unk_374[8];     // character 0
    unkList1_t          unk_3A4[16];    // character 1
    u8                  unk_3C4[64];    // character 2; entry ids, 0xFF = empty
    s32                 unk_404;        // money? 97C70 pays and charges it, capped at 9999999
    UnkStruct_801341E0  *unk_408;       // (= D_801341E0)
    u8                  unk_40C[0x4];
    unk801341E8_t       *unk_410;       // (= D_801341E8)
    UnkEntry_801341EC   unk_414[3];     // per party slot (= D_801341EC; 858BC reads [2] as
                                        // D_801341F4)
    s32                 unk_420[3];     // character id per slot, in the order func_80093E68
                                        // sets (= D_801341F8)
    u8                  unk_42C[0x4];
    u16                 unk_430;        // counted up by 62670 (capped at 9999 by 55710;
                                        // = D_80134208)
} unkGame_t;

// Settings block at 0x80134268 (the 4F968 menu pages edit it; used by 11D28, 12B34, 13CAC, 41554,
// 4F968, 55710, ...). Its start is not known: 0x80134250 is also referenced
typedef struct {
    u8  unk_0;                      // page 2 choice
    u8  unk_1;                      // page 1 choice
    u8  unk_2;                      // page 4 choice
    u8  unk_3;                      // page 3 choice
    u8  unk_4;                      // D_800D2F5C / 3600
    u8  unk_5;                      // D_800D2F5C % 3600 / 60
    s16 unk_6;
    s16 unk_8;                      // clamped to -32..32 on page 5
    s16 unk_A;                      // clamped to -32..32 on page 5
    s16 unk_C;
    s16 unk_E;
} UnkStruct_80134268;

// one argument of the message text at D_8010DFB8: a number or a string, by what the message
// expects (placeholder names, R7)
typedef union {
    s32     n;
    char    *str;
} unkMessageArg_t;

// The block at D_8010DFB8 (used by 33EE8, 41554, 48D0C, 6C9EC, 827E4, 858BC, 97C70; stores to it
// are ordered like struct member stores in retail, so it is modelled as one object; its extent is
// open; placeholder names, R7)
typedef struct {
    unkMessageArg_t unk_0[10];      // message arguments: func_800AE788 stores a price,
                                    // func_800ADF9C an item name and number
    u8              unk_28[0xC];
    s32             unk_34;         // func_800588A4 stores a D_80133DD8.unk_174 entry
    u8              unk_38[0x9C];
    s32             unk_D4;         // func_80058A98 tests it for 0 (= D_8010E08C)
    s32             unk_D8;         // 62670: set to 1, then waited on until 0 (= D_8010E090)
    char            *unk_DC[22];    // string table indexed by func_800A9D50
} unk8010DFB8_t;

// the game state and the party
extern unkGame_t        D_80133DD8;
extern unkParty_t       D_80134BD8;         // party list; func_800729F8 (5BA18)
extern s16              D_800D2E68;         // party size, entries used in D_80134BD8; a .sbss
                                            // common, defined by each unit that reaches it
                                            // through $gp (472B0, 48D0C, 62670, 7D52C, 7EDCC,
                                            // 827E4)

// the settings
extern UnkStruct_80134268 D_80134268;
extern s32              D_800D2F5C;         // 10770, 1EEF4; seconds, 3599..324000 on page 3

// the message block
extern unk8010DFB8_t    D_8010DFB8;

// the menu state
extern unkMenuState_t   *D_800D2C58;        // D_801176B8 or D_80117698
extern unkMenuState_t   D_801176B8;         // the main menu's state
extern unkMenuState_t   D_80117698;         // the battle menus' state
extern UnkStruct_800D2E04 *D_800D2C6C;

// the entry list the item windows show (48D0C, 4F968, 827E4, 97C70)
extern u8               D_8010E6C0[];       // filled by func_80098BBC (858BC)
extern u8               D_80104E00[];       // count per D_8010E6C0 slot

// menu globals shared by the menu units
extern u8               D_800D2C4E;         // 48D0C, 4F968: flags 0x22
extern s16              D_800D2C88;         // 472B0, 48D0C, 4F968
extern u8               D_800D2CB4;         // 472B0, 827E4: flags 0x1, 0x2, 0x4
extern s16              D_800D2D5A;         // 48D0C, 827E4, 97C70: entries in the list
extern s32              D_800D2E80;         // 48D0C, 827E4: rows of the list window (.sbss
extern s32              D_800D2E94;         // commons, defined by both)
extern s32              D_800D2F88;         // 48D0C, 827E4: rows shown
extern u8               D_800D2FB4;         // 472B0, 48D0C, 4F968

#endif /* MAIN_GAME_STATE_H */
