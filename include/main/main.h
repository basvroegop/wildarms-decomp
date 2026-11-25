#ifndef MAIN_MAIN_H
#define MAIN_MAIN_H

#include "common.h"

/* Unknown 0x18-byte record tested by func_800267E4 (names are open work, R7). */
typedef struct {
    s32 unk_0;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
} UnkStruct_800267E4;

extern s16 D_800D2D58;              /* entry count for D_800F7EE8 */
extern u8  D_800F7EE8[];

//
// 13CAC.c
//
s32 func_800267E4( UnkStruct_800267E4 *rec );
s32 func_8002F328( void );

//
// 48D0C.c
//

// shared: PsyQ libgpu.h RECT, verbatim; move to the SDK header once include/psyq exists
typedef struct {
    short x, y;     /* offset point on VRAM */
    short w, h;     /* width and height */
} RECT;

// shared: used by 33EE8, 41554, 472B0, 4F968, 515FC, 53710, 97C70, 9E058, 9EC7C. A 0x18-byte
// menu panel record; a window starts with the same layout, and the 41554 helpers step through
// arrays of them (placeholder names, R7)
typedef struct {
    s16     unk_0;      // state, 0..6: func_8005537C sets 4 unless it is 6
    s16     unk_2;
    s16     unk_4;
    s16     unk_6;      // brightness: func_80057260 copies it into a primitive's r, g, b
    RECT    unk_8;      // placement; func_80057F6C adds the window origin, func_80057D28
                        // offsets child rects by its x, y
    s32     unk_10;
    s32     unk_14;
} unkPanel_t;

// shared: used by 472B0, 4F968 (window message dispatchers in D_800C8868; message 0..5 indexes
// a six-entry handler table). Unprototyped: each handler takes the leading arguments it uses of
// (window, arg, arg, panels, rects, panel count, arg6)
typedef void (*unkWindowHandler_t)();

// shared: used by 472B0, 4F968, 515FC, 53710, 97C70
typedef struct unkWindow_s {
    unkPanel_t  unk_0;
    s32         (*unk_18)();    // message dispatcher. Unprototyped: func_80056510 and
                                // func_80058A98 call it with (msg, win) and use the result of
                                // message 3; the drawing callers also pass the OT
    u32         unk_1C;     // flags; bits 24-27: menu page (func_8006062C), bit 31 cleared by
                            // func_8005852C, 0x400 locks the cursor (func_80057FF0). One word,
                            // not a bitfield: 48D0C tests it with word masks, and GCC reads
                            // the page ( >> 24 & 0xF ) with the same lbu
    u16         unk_20;     // mode or menu page (always read unsigned)
    s16         unk_22;     // first visible row
    s16         unk_24;     // cursor row; with unk_26 the cursor pair func_80057FF0 indexes
    s16         unk_26;     // (an s16[2] in retail; respelling it is open)
    u8          unk_28;
} unkWindow_t;

// shared: defined in 41554.c
void func_8005529C( unkPanel_t *panel, s32 arg1, RECT *rect, s32 arg3 );  // arg1 unused
void func_8005530C( unkPanel_t *panel, RECT *rect, s32 arg2 );
void func_8005537C( unkPanel_t *panel );
s32  func_80055398( unkPanel_t *panel );        // 1 when the panel's state is 6
void func_800555A8( unkPanel_t *panel, u_long *ot, s32 arg2, s32 arg3 );
void func_80057DEC( unkWindow_t *win, unkPanel_t *panels, s32 count );
void func_80057E68( unkWindow_t *win, unkPanel_t *panels, s32 count );

// shared: empty panel list passed by the windows without panels (used by 48D0C, 4F968, 515FC,
// 53710)
extern unkPanel_t   D_800D29E0[];

extern unkPanel_t   D_800DC8D8[2];
extern unkPanel_t   D_800DC908[2];
extern unkPanel_t   D_800DC938[2];
extern unkPanel_t   D_800DC968[2];
extern unkPanel_t   D_800DC998[4];

extern RECT         D_800C8938[2];
extern RECT         D_800C8990[2];
extern RECT         D_800C89B8[2];
extern RECT         D_800C89E0[2];
extern RECT         D_800C8A08[4];

extern unkWindowHandler_t   D_800C8948[6];
extern unkWindowHandler_t   D_800C8960[6];
extern unkWindowHandler_t   D_800C8978[6];
extern unkWindowHandler_t   D_800C89A0[6];
extern unkWindowHandler_t   D_800C89C8[6];
extern unkWindowHandler_t   D_800C89F0[6];
extern unkWindowHandler_t   D_800C8AA0[6];
extern unkWindowHandler_t   D_800C8AB8[6];
extern unkWindowHandler_t   D_800C8AD0[6];

// the empty rect lists of the windows without panels: each sits at the address of the handler
// table after it, and the dispatcher passes it as its own symbol (placeholder names, R7)
extern RECT         D_800C8960_rects[];
extern RECT         D_800C8978_rects[];
extern RECT         D_800C8AB8_rects[];
extern RECT         D_800C8AD0_rects[];

// 48D0C .sdata: string literals of functions still in asm (func_8005A3EC, func_8005B5F8,
// func_8005CBB8, func_8005E17C, func_8005F278), named until those functions are C
extern char         D_800D267C[];
extern char         D_800D2680[];
extern char         D_800D2684[];
extern char         D_800D268C[];
extern char         D_800D2690[];
extern char         D_800D2698[];
extern char         D_800D269C[];
extern char         D_800D26A4[];
extern char         D_800D26A8[];
extern char         D_800D26B0[];
extern char         D_800D26B8[];
extern char         D_800D26BC[];
extern char         D_800D26C0[];
extern char         D_800D26C8[];
extern char         D_800D26CC[];
extern char         D_800D26D4[];
extern char         D_800D26D8[];
extern char         D_800D26E0[];
extern char         D_800D26E4[];
extern char         D_800D26EC[];

// six 20-entry byte tables read by func_8005F278 (placeholder names, R7)
extern u8           D_800C8A28[20];
extern u8           D_800C8A3C[20];
extern u8           D_800C8A50[20];
extern u8           D_800C8A64[20];
extern u8           D_800C8A78[20];
extern u8           D_800C8A8C[20];

// shared: used by 33EE8, 472B0, 6C9EC, 7EDCC, 827E4, 858BC, 8CCB8. Target of D_800D2C58
// (records at D_80117698/D_801176B8; placeholder names, R7)
typedef struct {
    s16     unk_0;
    s16     unk_2;      // party slot, indexes D_80133DE0
    s16     unk_4;
    s16     unk_6;
    s16     unk_8;
    s16     unk_A;
    s16     unk_C;
    s16     unk_E[3];   // per character id
    s16     unk_14[3];  // per character id
    s16     unk_1A[3];  // per character id
} unkMenuState_t;

// shared: the 0x34-byte character records at D_80133DEC, indexed by character id (0..2)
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

// shared: the 8-byte per-level records listed by D_800187A4 (one table per character)
typedef struct {
    s32     unk_0;
    u32     unk_4_0 : 8;    // subtracted from unkCharacter_t unk_4 and unk_6
    u32     unk_4_8 : 8;    // ... unk_8 and unk_A
    u32     unk_4_16 : 4;   // ... unk_C
    u32     unk_4_20 : 4;   // ... unk_E
    u32     unk_4_24 : 4;   // ... unk_10
    u32     unk_4_28 : 4;   // ... unk_12
} unkLevel_t;

// shared: the per-character lists in the game state at D_80133DD8 (placeholder names, R7)
// 6-byte records (97C70: the ARM list; func_800AB91C..func_800AB9D0 read them)
typedef struct {
    u8      unk_0;          // id, indexes D_80015F2C; 0xFF = empty
    u8      unk_1[3];       // level per stat, 0..7 (func_800AC2B0 raises them)
    u16     unk_4;          // last value of func_800AB9D0 (func_800ABA18)
} unkList0_t;

typedef struct {
    s8      unk_0[2];
} unkList1_t;

// shared: the game state at D_80133DD8. 48D0C reaches the party, the character records and the
// two per-entry lists as its members: only member addressing gives retail's frames there (the
// separate D_80133DE0 spelling leaves GCC one stack slot short). The separate declarations of
// D_80133DE0, D_80133DEC, D_80133F4C, D_8013404C and the other D_80133xxx/D_80134xxx symbols
// below are still used by other units (open: AGENTS.md section 6, item 6)
typedef struct {
    u8              unk_0[0x6];
    s16             unk_6;          // 4F968 page 9: the entry the cursor starts on
    s32             unk_8[3];       // party: character id per slot (= D_80133DE0)
    unkCharacter_t  unk_14[3];      // per character id (= D_80133DEC)
    u8              unk_B0[0xC4];
    u8              unk_174[0x100]; // per entry id, indexes D_80012B18 (= D_80133F4C)
    u8              unk_274[0x100]; // kept in step with unk_174 (= D_8013404C)
    unkList0_t  unk_374[8];     // character 0
    unkList1_t  unk_3A4[16];    // character 1
    u8          unk_3C4[64];    // character 2; entry ids, 0xFF = empty
    s32         unk_404;        // money? 97C70 pays and charges it, capped at 9999999
} unkGame_t;

// shared: target of D_801341E8 (placeholder names, R7); func_80058A08 and func_80058A98 test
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

// shared: one argument of the message text at D_8010DFB8: a number or a string, by what the
// message expects (placeholder names, R7)
typedef union {
    s32     n;
    char    *str;
} unkMessageArg_t;

// shared: used by 33EE8, 41554, 48D0C, 6C9EC, 827E4, 858BC, 97C70. The block at D_8010DFB8
// (stores to it are ordered like struct member stores in retail, so it is modelled as one
// object; its extent is open; placeholder names, R7)
typedef struct {
    unkMessageArg_t unk_0[10];      // message arguments: func_800AE788 stores a price,
                                    // func_800ADF9C an item name and number
    u8              unk_28[0xC];
    s32             unk_34;         // func_800588A4 stores a D_80133F4C entry
    u8              unk_38[0xA4];
    char            *unk_DC[22];    // string table indexed by func_800A9D50
} unk8010DFB8_t;

// shared: target of D_8012D130 (placeholder names, R7)
typedef struct {
    u8      unk_0[0x10];
    u8      unk_10;
} unk8012D130_t;

extern s32              D_800D2C50;         // shared: system flags; defined in 10770
extern u8               D_800D2C4E;         // shared
extern unkMenuState_t   *D_800D2C58;        // shared
extern s16              D_800D2D00[];
extern u8               D_800D2E12;         // shared
extern s16              D_800D2E28;
extern s32              D_800D2F4C;
extern s16              D_800D2E68;         // shared: party size, entries used in D_80134BD8;
                                            // a common, defined by 48D0C and 7D52C ($gp)
extern s32              D_800D2E80;
extern s32              D_800D2E94;
extern s32              D_800D2F88;
extern u8               D_800D2FB4;         // shared
extern u8               D_8010E6C0[];       // shared: filled by func_80098BBC (858BC)
extern unk8012D130_t    *D_8012D130;        // shared
extern unk8010DFB8_t    D_8010DFB8;         // shared
extern unkGame_t        D_80133DD8;         // shared
extern s32              D_80133DE0[];       // shared: party, character id per slot
extern unkCharacter_t   D_80133DEC[];       // shared
extern unk801341E8_t    *D_801341E8;        // shared
extern s32              D_80134BD8[];       // shared: party list; func_800729F8 (5BA18)

// shared: used by 8B14C, 97C70. 0xC-byte records in the unowned table block (func_8009D824
// returns one)
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u16 unk_2;
    u16 unk_4;      // bits 0x1, 0x2; bits 2..6 a 5-bit value (8B14C)
    u8  unk_6[0x2];
    u8  unk_8;
    u8  unk_9[0x3];
} UnkEntry_80015F2C;

extern UnkEntry_80015F2C D_80015F2C[];  // shared: in the unowned table rodata

// shared: the menu entries listed by D_80017D70: an icon cell and its text
typedef struct {
    u8      unk_0;      // icon column
    u8      unk_1;      // icon row
    u8      unk_2;      // icon palette
    char    unk_3[1];   // text, NUL-terminated
} unkMenuEntry_t;

// shared: the entries listed by D_80011C3C: an icon palette and the name
typedef struct {
    u8      unk_0;      // icon palette
    char    unk_1[1];   // name, NUL-terminated
} unkEntryName_t;

extern unkLevel_t       *D_800187A4[];      // shared: in the unowned table rodata; per character
extern u8               D_800D2C5C;         // shared
extern unkEntryName_t   *D_80011C3C[];      // shared: in the unowned table rodata
extern s16              D_800D2554;         // shared: text spacing
extern s32              D_800D2558;         // shared: text colour
extern s16              D_800D2C88;         // shared
extern unkMenuEntry_t   *D_80017D70[];      // shared: in the unowned table rodata
extern char             *D_80017EF4[];      // shared: in the unowned table rodata
extern char             *D_80017C7C[];      // shared: in the unowned table rodata
extern unkMenuEntry_t   *D_80017BEC[];      // shared: in the unowned table rodata
extern char             *D_800179EC[];      // shared: in the unowned table rodata; six per character
extern u8               D_800D2C86;         // shared

extern s16              D_800D2D5A;         // shared
extern s32              D_80017BC4[];       // shared: in the unowned table rodata; per character
extern char             *D_80017ACC[];      // shared: in the unowned table rodata; six per character

extern u8               D_80104E00[];       // shared: count per D_8010E6C0 slot
extern u8               D_80133F4C[];       // shared: per entry id, indexes D_80012B18
extern u8               D_8013404C[];       // shared: kept in step with D_80133F4C
extern char             *D_80012B18[];      // shared: in the unowned table rodata
extern char             **D_800C7608[];     // shared: per character id, texts per entry
extern char             *D_80017EFC[];      // shared: in the unowned table rodata

// shared: defined in other units (signatures from the call sites)
s32  func_80026520( void );
s32  func_8003050C( s32 arg0 );
void func_800641E0( s32 arg0 );         // defined in 515FC
s32  func_80047090( s32 id );
void func_800465D8( s32 id, s32 level );
void func_80046EE0( unkCharacter_t *ch, s32 arg1, s32 id );
void func_80045D3C( void );
void func_80045DC8( void );
void func_80045E74( void );
s32  func_80047F00( s32 id );
s32  func_80047F48( s32 id );
s32  func_80047F74( s32 id );
void func_8005715C( char *text, s32 arg1, s32 x, s32 y, s32 w, s32 h, s32 arg6 );
void func_80057208( void );
s32  func_80057238( void );
void func_80057310( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY );  // GetClut
void func_80057424( s32 x, s32 y );             // texture page at VRAM x, y (GetTPage)
void func_800574CC( s32 x, s32 y, s32 w, s32 h, s32 arg4 );
void func_80057704( s32 x, s32 y, s32 colour, s32 arg3, char *fmt, ... );
void func_80057A7C( s32 y );                    // the callee reads only y
void func_80057ADC( u_long *ot, unkPanel_t *panel );    // the OT and panel the draw helpers use
s32  func_8007E220( s32 id, s32 member );
s32  func_8007E340( s32 index, s32 id, s32 member );
void func_800458BC( s32 slot );
void func_800458D0( s32 slot );
void func_80045954( unkWindow_t *win, s32 slot );
void func_80045B58( unkWindow_t *win );        // the callee does not read win
void func_80045BC0( unkWindow_t *win, s32 id, s32 arg2 );
s32  func_80047048( s32 id );
s32  func_80050E4C( s32 arg0 );
s32  func_8007E640( s32 slot );
s32  func_800950E4( s32 id );

s32  func_8005992C( void );
s32  func_8005AFAC( s32 id );
s32  func_8005B55C( s32 index, s32 value );
s32  func_8005BF74( s32 id );
void func_8005C054( s32 id, s32 arg1 );
s32  func_8005C05C( unkWindow_t *win );
s32  func_8005D9F4( unkWindow_t *win, s32 value );

// window handlers of this unit that its handler tables list ahead of their C definitions
void func_8005A3EC( unkWindow_t *win, u_long *ot );
void func_8005B5F8( unkWindow_t *win, u_long *ot );
s32  func_8005BC28( unkWindow_t *win );
void func_8005C130( unkWindow_t *win );
s32  func_8005C2A0( unkWindow_t *win );
void func_8005CBB8( unkWindow_t *win, u_long *ot );
void func_8005DA60( unkWindow_t *win, u_long *ot );
void func_8005E17C( unkWindow_t *win, u_long *ot );
void func_8005F278( unkWindow_t *win, u_long *ot );
void func_8005FE24( unkWindow_t *win, u_long *ot );

//
// 4F968.c
//

void func_800540F4( char *str, s32 x, s32 y, s32 arg3, s32 arg4, s32 arg5 );   // shared: 41554

extern s16  D_8013420C[];
extern char *D_80017FAC[];         // shared: { "-------", "Cannot select." }, also read by 48D0C
extern char *D_80018198[];          // shared: string table in the game-table block

/* Settings block at 0x80134268 (the 4F968 menu pages edit it). Its start is not known: 0x80134250
   is also referenced. */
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
} UnkStruct_80134268;               // shared: used by 11D28, 12B34, 13CAC, 41554, 4F968, 55710, ...

/* 0x0E-byte record table in the game-table block, 15 entries scanned by page 10. */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2[12];
} UnkStruct_800186CC;

/* Globals that other units define; this unit reaches them absolutely (AGENTS.md, $gp-model). */
extern u8   D_800D2C7A;           // shared: defined in 10770; bit per option
extern s32  D_800D255C;
extern s32  D_800D2F5C;           // shared: 10770, 1EEF4; seconds, 3599..324000 on page 3
extern s32  D_800D2D18;

/* 0x60-byte records at D_80120280 (13CAC): D_801202E0 and D_80120340 are elements 1 and 2. The
   page 5 test reads element 1 through the table (retail keeps &D_80120280[1] for the call);
   count open (placeholder names, R7) */
typedef struct {
    u32 unk_0;                      // flags; func_8002A488 sets 0xC000
    u8  unk_4[0x5C];
} unk80120280_t;

extern unk80120280_t D_80120280[];  // shared: 13CAC

/* 0x14-byte records at D_8012D288 (13CAC); page 5 moves the x/y of entries 1 and 2 through
   D_8012D288[unk_24 - 1] (placeholder names, R7) */
typedef struct {
    u8  unk_0[0x8];
    s16 unk_8;                      // x, 0..223 on page 5
    s16 unk_A;                      // y, 8..167 on page 5
    u8  unk_C[0x8];
} unk8012D288_t;

extern unk8012D288_t D_8012D288[];  // shared: 13CAC

void func_80022980( s32 arg0 );     // defined in 11D28
void func_80022BB8( void );         // defined in 11D28
void func_80026980( s32 arg0 );     // defined in 13CAC
void func_8002A488( unk80120280_t *rec );   // defined in 13CAC
void func_8002A6F4( void );         // defined in 13CAC
void func_800309A0( s32 n );        // defined in 1EEF4
void func_800628F0( u8 mono );      // defined in 515FC: SsSetMono or SsSetStereo
void func_80063B00( s32 arg0 );     // defined in 515FC

extern UnkStruct_80134268 D_80134268;
extern UnkStruct_800186CC D_800186CC[];

/* Option labels in the game-table block; the first character of each is skipped when shown */
extern char *D_80017D90;            // page 0
extern char *D_80017D94[2];         // page 2
extern char *D_80017D9C[2];         // page 4, first row
extern char *D_80017DA4;            // page 5
extern char *D_80017DA8;            // page 5
extern char *D_80017DAC[2];         // page 3
extern char *D_80017DB4[3];         // page 5, per entry
extern char *D_80017DC0[2];         // page 2, option bits
extern char *D_80017DC8;            // page 4
extern char *D_80017DCC[2];         // page 4, second row
extern char *D_80017DD4;            // page 3
extern char *D_80017DD8[5];         // page 1
extern u8   D_8001879E[];           // 0xFF-terminated list of excluded entries

/* 4F968 .data and .sdata */
extern u8   D_800D26F4;             // shared: 13CAC reads it
extern char *D_800C8AE8[5];         // rank letters "O", "T", "D", "E", "?"
extern s32  D_800D270C;             // menu row count
extern s32  D_800D2710;             // visible rows
extern s32  D_800D2714;
extern char D_800D2718[];           // string literals of functions still in asm
extern unkWindowHandler_t D_800C8AFC[6];
extern char D_800D271C[];
extern char D_800D2720[];

char *func_80060588( s32 n );
s32  func_800605D8( s32 n );
void func_8006062C( unkWindow_t *win );
void func_80060B6C( unkWindow_t *win );
s32  func_80060B94( unkWindow_t *win );
void func_80061490( unkWindow_t *win, u_long *ot );
void func_800620B0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 );
void func_8006210C( unkWindow_t *win, s32 arg1, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 numRects, s32 arg6, s32 page );
void func_800621F4( unkWindow_t *win );

//
// 97C70.c
//

/* Text box driven by func_800525DC / func_80052684 (41554); a panel record sits at +0x08. */
typedef struct {
    u8  unk_0[8];
    unkPanel_t unk_8;
    u8  unk_20[0x7E];
    s16 unk_9E;                     // 1 and 4 tested by func_800AE974
} UnkStruct_8012CC18;               // shared: used by 33EE8, 41554, 97C70, 9E058, 9EC7C

void func_800525DC( UnkStruct_8012CC18 *box, char *str, RECT *rect, s32 color );
void func_80052684( UnkStruct_8012CC18 *box );


extern UnkStruct_8012CC18 D_8012CC18;   // shared: 33EE8, 41554, 9E058, 9EC7C
extern char *D_80016D18[];
extern u8   D_80019938[][2][4][4];


extern char *D_80015DD0[];          // names; the first character is skipped when shown
extern char D_8001F0F0[];           // "%2ld/%2d", this unit's own .rodata string
extern char *D_80016524[];          // item names; the first character is skipped when shown
extern s32  D_800D2D98;
extern char *D_80019600;            // shared: rodata string pointer
extern char *D_80019604;            // shared: rodata string pointer (D_80019600 and D_80019604 look
                                    // like entries 20 and 21 of a 22-pointer table at 0x800195B0)

s32  func_800460CC( s32 arg0 );     // shared: 33EE8
void func_800A6DE8( void );         // shared: 8CCB8
extern unkPanel_t D_800DFF40;       // shared: 9E058, 9EC7C
extern RECT D_800D29B4;             // shared: defined in 9E058's .sdata

extern s16  D_80019760[][8];          // stat value per ARM id and level
extern u16  D_800197E4[][7][3];       // upgrade cost per ARM id, level and stat
extern char *D_80015E4C[];            // ARM descriptions (func_800AC2B0)


/* Record passed to func_800A8950: nine s16 values from 0x0C, five s16 slots from 0x24 (-1 empty). */
typedef struct {
    u8  unk_0[0xC];
    s16 unk_C[9];
    u8  unk_1E[6];
    s16 unk_24[5];
} UnkStruct_800A8950;

/* Two rows of the nine values func_800A8950 sums (row 1: with the candidate in place). */
extern s16  D_801064C0[2][9];

s32  func_800461DC( UnkStruct_800A8950 *rec, s32 i, s32 id );     // shared: 33EE8
s32  func_80046058( s32 id );       // shared: 33EE8; slot of id in D_80133DD8.unk_174, or a free one

/* 0x24-byte records per entry id in the unowned table block (also read by 33EE8, 5BA18, 6C9EC,
   712B4, 827E4); placeholder names, R7 */
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u8  unk_2[0x18];
    u16 unk_1A;     // price: func_800AB3B0 pays 3/4 of it per entry sold, 0 = cannot be sold
    u8  unk_1C[0x8];
} UnkStruct_800139CC;

extern UnkStruct_800139CC D_800139CC[];

/* 97C70 .sdata and .data */
extern RECT D_800D2954;
extern RECT D_800D295C;
extern RECT D_800D2964;
extern RECT D_800D296C;
extern RECT D_800D2974;
extern RECT D_800D297C;
extern char D_800D2984[];           // string literals of func_800A8D44, while it is asm
extern char D_800D2988[];
extern char D_800D2990[];
extern char D_800D2998[];
extern char D_800D299C[];
extern char D_800D29A0[];
extern char D_800D29A4[];
extern RECT D_800D29AC;
extern s16  D_800CAD08[6];

/* 97C70 .sbss */
extern s16  D_800D2B58;
extern s16  D_800D2B5C;
extern s16  D_800D2B60;
extern s16  D_800D2B64;
extern s16  D_800D2B68;
extern s16  D_800D2B6C;
extern s16  D_800D2B70;
extern s16  D_800D2B74;
extern s16  D_800D2B76;
extern s16  D_800D2B78;
extern s32  D_800D2B7C;

extern s16  D_800D2B50[3];

/* 97C70 .bss */
extern unkWindow_t D_800DD4C8;
extern unkPanel_t D_800DD4F4;
extern unkPanel_t D_800DD50C;
extern unkPanel_t D_800DD524;
extern unkPanel_t D_800DD53C;
extern unkPanel_t D_800DD554;

typedef struct {
    s16 unk_0[8];
    s16 unk_10[8];
} UnkStruct_800DD56C;

extern UnkStruct_800DD56C D_800DD56C[3];

void func_800A8890( void );
void func_800A8950( UnkStruct_800A8950 *rec, s32 slot, s32 idx, s32 part );
void func_800A9D50( s16 i );
void func_800A9D98( void );
void func_800A9E4C( void );
void func_800A9ED4( void );
void func_800A9F74( void );
void func_800AB368( void );
s16  func_800AB988( s32 i );
s16  func_800AB9D0( s32 i );
void func_800AB288( void );
s32  func_800ABA18( s32 i );
void func_800ABA94( u_long *ot, s32 arg1 );
void func_800AC0B8( void );
void func_800AC268( void );
s32  func_800AC994( s32 id );
void func_800AC9D4( u_long *ot, s32 arg1 );
void func_800AD114( u_long *ot, s32 arg1 );
void func_800AD4A4( u_long *ot, s32 arg1 );
void func_800AD6F8( u8 n );
void func_800AD900( void );
void func_800AD978( void );
void func_800ADA68( s32 pad );
void func_800ADF9C( s32 pad );
void func_800AE180( s32 pad );
void func_800AE594( u_long *ot, s32 arg1 );
void func_800AE788( void );
void func_800AE92C( void );
void func_800AE974( s32 pad );
void func_800AEC44( void );

//
// 8ACEC.c
//

// shared: used by 5BA18, 858BC, 8ACEC, 8B14C (record behind unit->unk_4; names are open work, R7)
typedef struct {
    u8  unk_0[0x2];
    s16 unk_2;
    u8  unk_4[0x28];
    s16 unk_2C;                 /* 8B14C tests 0xC5 */
    u8  unk_2E;                 /* 1..5, selects the 8ACEC handler */
} UnkUnitDef_8009BA8C;

// shared: used by 5BA18, 8ACEC (record behind unit->unk_8)
typedef struct {
    u8  unk_0[0x50];
    s32 unk_50;
    u8  unk_54[0x4];
    u8  unk_58;
    u8  unk_59[0x2E];
    u8  unk_87;                 /* 7D52C tests 0x80 */
} UnkUnitStat_8009B90C;

// shared: used by 6C9EC, 74684, 7D52C, 8ACEC, 8B14C (record behind unit->unk_128)
typedef struct {
    u8  unk_0;
    u8  unk_1;                  /* index into D_8001BB48 and D_800C9C74 */
    u8  unk_2;
    u8  unk_3;
    s16 unk_4;                  /* group */
    s16 unk_6;                  /* slot, -1 = every party member */
} UnkCmd_8008EE10;

// shared: used by 55710, 6824C, 7D52C (four words; vx, vy, vz, pad in the PsyQ VECTOR manner,
// but not proven to be VECTOR)
typedef struct {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
} UnkVec_8006C250;

// shared: used by 55710, 7D52C (0x3C-byte record stepped by func_8006C250)
typedef struct {
    s32             unk_0;      /* frame count */
    s32             unk_4;      /* frames left */
    s32             unk_8;
    UnkVec_8006C250 unk_C;
    UnkVec_8006C250 unk_1C;
    UnkVec_8006C250 unk_2C;
} UnkMove_8006C250;

// shared: used by 5BA18, 858BC, 8ACEC, 8B14C, 7D52C
// 0x1D8-byte element that func_80071C48 and func_800729F8 return
typedef struct {
    u8                      unk_0[0x4];
    UnkUnitDef_8009BA8C     *unk_4;
    UnkUnitStat_8009B90C    *unk_8;
    s32                     unk_C;
    s32                     unk_10;
    s32                     unk_14;
    s32                     unk_18;
    u8                      unk_1C;
    u8                      unk_1D[0x3F];   /* bit array, tested with func_800705D0; extent open */
    s16                     unk_5C[0x2A];   /* per bit of unk_1D (func_80073064); extent open */
    u8                      unk_B0[0x40];
    u8                      unk_F0;
    u8                      unk_F1;
    u8                      unk_F2[0x7];
    u8                      unk_F9;
    u8                      unk_FA;
    u8                      unk_FB;
    u8                      unk_FC[0x4];
    u32                     unk_100;        /* flags; 7D52C tests 0x2 */
    u8                      unk_104[0xC];
    u8                      unk_110;
    u8                      unk_111[0x5];
    s16                     unk_116;
    u8                      unk_118[0x10];
    UnkCmd_8008EE10         *unk_128;
    u8                      unk_12C[0x61];
    u8                      unk_18D;
    u8                      unk_18E[0x6];
    UnkMove_8006C250        unk_194;
    s16                     unk_1D0;
    u8                      unk_1D2[0x6];
} UnkUnit_80071C48;

// shared: used by 5BA18, 8B14C (0x780-byte group inside UnkCtx_80071C48)
typedef struct {
    u8                  unk_0[0xA];
    s16                 unk_A;          /* entries used in unk_C */
    s32                 unk_C[4];       /* indices into unk_1C */
    UnkUnit_80071C48    unk_1C[4];
    u8                  unk_77C[0x4];
} UnkGroup_80071C48;

// shared: used by 5BA18, 858BC, 8ACEC, 8B14C (searched by func_80071C48)
typedef struct {
    u8                  unk_0[0x50];
    s32                 unk_50;         /* entries used in unk_54 */
    s32                 unk_54[4];      /* indices into unk_64 */
    UnkGroup_80071C48   unk_64[5];      /* 7D52C reaches unk_64[4] directly */
    u8                  unk_25E4[0x4];
    UnkGroup_80071C48   *unk_25E8;      /* party; func_800729F8 indexes its unk_1C */
    u8                  unk_25EC[0x4];  /* bit array, tested with func_800705D0; extent open */
} UnkCtx_80071C48;

// defined in 5BA18.c
UnkUnit_80071C48 *func_80071C48( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, s32 arg3 );
s32 func_80072048( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, u8 arg3 );
s32 func_800724FC( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, u8 mask );
void func_80072AF0( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s16 group, s16 slot );

// defined in 858BC.c
s32 func_8009A8E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009AA2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009AF2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009B500( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009B868( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );

s32 func_8009B90C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009B9F8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009BA8C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8009BBFC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

//
// 8B14C.c
//

// shared: used by 5BA18, 858BC, 8B14C (0xE-byte entries at 0x800173E4 in the unowned table block)
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u16 unk_2;
    s16 unk_4;
    u16 unk_6_0 : 2;
    u16 unk_6_2 : 5;            /* 5BA18 tests 0x18, 8B14C tests 0x1 and 0x2 */
    u16 unk_6_7 : 1;
    u8  unk_7;                  /* passed to func_800724FC as its mask */
    u8  unk_8[0x6];
} UnkEntry_800173E4;

extern UnkEntry_800173E4 D_800173E4[];

extern s16 D_800CA658[6];       /* per unit kind: percentage, 0 = never */
extern s16 D_800CA664[5][3];
extern u8  D_800CA684[4];
extern s16 D_800D28D0[4];

// shared: used by 6C9EC, 858BC, 8B14C (4-byte entries in .bss, indexed by the arg2 of the handlers)
typedef struct {
    u8  unk_0;
    u8  unk_1[0x3];
} UnkEntry_801341EC;

extern UnkEntry_801341EC D_801341EC[];

// shared: used by 858BC, 8B14C, 8CCB8 (0xA-byte entries in the unowned table block; func_800A0D2C
// returns one)
typedef struct {
    u16 unk_0;
    u8  unk_2;                  /* passed to func_80072460 as its mask */
    u8  unk_3[0x7];
} UnkEntry_8001DA30;

extern UnkEntry_8001DA30 D_8001DA30[];

// shared: PsyQ libc <stdlib.h>; belongs in a PsyQ header
int rand( void );

// defined in 5BA18.c
s32 func_8006E36C( void );
s32 func_800705D0( u8 *bits, s32 bit );
void func_80071EAC( UnkCtx_80071C48 *ctx, s16 *group );
s32 func_80072438( UnkCtx_80071C48 *ctx, u8 arg1 );
s32 func_8007281C( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, s32 mask );
UnkUnit_80071C48 *func_800729F8( s32 id );
s32 func_80072460( UnkCtx_80071C48 *ctx, s32 mask, s32 arg2 );
s32 func_80072488( UnkCtx_80071C48 *ctx, s16 group, u8 mask );
void func_80072B28( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
void func_80072B5C( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6 );
void func_80072BE0( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3 );
void func_80072C18( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
void func_80072D1C( UnkCtx_80071C48 *ctx, s16 group, s16 *slot );
s32 func_80072E98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s16 func_80073064( UnkUnit_80071C48 *unit, s16 bit );

// defined in 6C9EC.c
void func_8007EF14( UnkCtx_80071C48 *ctx, s32 arg1 );

// defined in 858BC.c
s32 func_80098BBC( s32 arg0 );
s32 func_80098D48( s32 id );
s32 func_80098DEC( UnkUnit_80071C48 *unit );
s32 func_80098E9C( s32 arg0 );
s32 func_80098F48( UnkUnit_80071C48 *unit, s32 arg1, s32 arg2 );
s32 func_80098F78( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 id, s32 arg5 );
s32 func_800992A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret );
s32 func_80099430( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret );
s32 func_8009953C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 id, s32 arg4,
                   s32 kind, s32 ret );

s32 func_8009BD6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 id );
s32 func_8009BE4C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009C564( UnkCtx_80071C48 *ctx, s32 arg1 );
s32 func_8009BF70( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009C0A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009C654( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CA04( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CDD0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009CE78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32 func_8009D60C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009D6A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8009D6CC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
UnkEntry_80015F2C *func_8009D824( s32 id );
s32 func_8009D840( s32 id );
s32 func_8009D888( s32 id );
u8 func_8009D8B4( s32 id );

//
// 472B0.c
//

// 0x12-byte entries of D_800C87F0 (472B0 .data), one per D_8012F4A8 entry
typedef struct {
    s16 unk_0[4];               /* func_80055A04 reads unk_0[0], unk_0[1] */
    s16 unk_8[4];               /* func_80055A04 passes unk_8[2], unk_8[3] to GetClut */
    u8  unk_10;
    u8  unk_11;
} UnkIcon_800C87F0;

// 0x10-byte window descriptors of D_800C885C (472B0 .data), one per D_8012F738 window
typedef struct {
    RECT    unk_0;              /* the window's placement (func_80055204 copies it) */
    u16     unk_8;              /* flags; func_80058610 adds 0x8 */
    s16     unk_A;
    s32     (*unk_C)();         /* the window's message dispatcher (unkWindow_t unk_18) */
} UnkWinDesc_800C885C;

// 0x1C-byte records of D_8012F4A8, set up by func_80055A04: the six menu icons that
// func_80058A98 cycles through
typedef struct {
    u8  unk_0[0x10];
    u16 unk_10;                 /* flags: 0x1, 0x3800, 0x4000 (func_80058A98) */
    u8  unk_12[0x2];
    u8  unk_14;                 /* 1..8: which D_8012F738 window the icon opens */
    u8  unk_15;                 /* index into D_80011B74 */
    u8  unk_16[0x6];
} UnkSprite_8012F4A8;

// 0x98-byte primitive buffers of D_800DC548 (472B0 .bss), filled by func_80055A04
typedef struct {
    u8  unk_0[0x98];
} UnkPrims_800DC548;

typedef struct {
    s16         unk_0;
    u8          unk_2[0x2];
    s32         unk_4;
    unkPanel_t  unk_8;
} UnkStruct_801176F8;

// shared: used by 472B0, 48D0C (func_80059A3C, still asm), 7EDCC. 8-byte records; D_800D2C6C
// points at the current one. .sbss commons: each unit that reaches them through $gp defines them
typedef struct {
    u16 unk_0;                  /* menu state 0..2 (func_80058A98 switches on it unsigned) */
    s16 unk_2;                  /* selected icon, 0..5 */
    s16 unk_4;                  /* blink timer, 0..31 */
    u8  unk_6[0x2];
} UnkStruct_800D2E04;

extern UnkIcon_800C87F0     D_800C87F0[6];
extern UnkWinDesc_800C885C  D_800C885C[13];
extern UnkPrims_800DC548    D_800DC548[6];
extern UnkSprite_8012F4A8   D_8012F4A8[];
extern unkWindow_t          D_8012F738[];       /* 0x2C-byte stride */
extern UnkStruct_801176F8   D_801176F8;
extern unkMenuState_t       D_801176B8;         /* D_800D2C58 points at it */
extern UnkStruct_800D2E04   D_800D2E04;
extern UnkStruct_800D2E04   D_800D2E0C;
extern UnkStruct_800D2E04   *D_800D2C6C;
extern UnkStruct_801176F8   *D_800D2C64;

// shared: used by 281D4, 33EE8, 472B0 (0xA0-byte entries of D_80120350, see func_8003ADE8)
typedef struct {
    u8  unk_0[0xA];
    u8  unk_A;
} UnkActorDef_800588A4;

typedef struct {
    u8                      unk_0[0x4];
    UnkActorDef_800588A4    *unk_4;
    u8                      unk_8[0x5C];
    s16                     unk_64;
    u8                      unk_66[0x2A];
    u32                     unk_90;
    u8                      unk_94[0xC];
} UnkActor_8003ADE8;

// shared: record behind D_801341E0 (owner open)
typedef struct {
    u32 unk_0;
    u8  unk_4[0x24];
    s16 unk_28;
} UnkStruct_801341E0;

// shared: owners open
extern s16 D_800D2DA0;
extern UnkStruct_801341E0 *D_801341E0;

extern u8 D_800D2CB4;           /* flags 0x1, 0x2, 0x4 */

// the window list of func_80056510 (41554 owns the count, it reaches it through $gp), in the
// order of D_8012FA18, and the stack of windows under the active one
extern s16          D_800D2660;         /* windows in D_8012F978 */
extern unkWindow_t  *D_8012F978[];
extern s16          D_8012FA18[];
extern s16          D_800D2F60;         /* windows on D_801044F8 */
extern unkWindow_t  *D_801044F8[];

extern char *D_80011B74[];      /* shared: in the unowned table rodata; icon captions */

// shared: owners open (func_80058A98 tests or sets them)
extern s16 D_800D2C38;
extern s16 D_800D25FA;
extern s16 D_800D25FC;
extern s32 D_800D2638;
extern u8  D_800D2C7C;
extern u8  D_800D2D44;
extern s16 D_800D2D8C;
extern u8  D_800D2DD0;
extern s32 D_800D2F0C;
// the frame step that the main loop copies from the VSync counter D_801322C0. Retail loads it
// twice for the two arguments of one func_80055998 call in func_80058A98, with no store between:
// only a volatile object gives that, so the original declared it volatile
extern volatile s32 D_800D300C; // volatile: two loads in one argument list (func_80058A98)
extern s32 D_8010E08C;

// defined in 13CAC.c
void func_80025130( s32 arg0, s32 arg1, s32 arg2 );

// defined in 281D4.c
UnkActor_8003ADE8 *func_8003ADE8( s32 id );

// defined in 33EE8.c
s32 func_80047D58( void );
s32 func_8004A3B4( void );
void func_800500F4( u8 arg0, s32 arg1, UnkActor_8003ADE8 *actor );
void func_80047874( s32 arg0, s32 arg1, s32 arg2 );

// defined in 41554.c
void func_80055998( UnkSprite_8012F4A8 *sprite, s32 arg1, s32 arg2 );
void func_800559A4( UnkSprite_8012F4A8 *sprite, s32 arg1, s32 arg2 );
void func_80055A04( UnkSprite_8012F4A8 *sprite, UnkPrims_800DC548 *prims, s16 *pos, s16 *tex );
void func_80056510( unkWindow_t *win, s32 (*fn)(), RECT *rect, s16 flags );
void func_80057D28( unkPanel_t *base, unkPanel_t *panels, RECT *rects, s32 arg3, s32 count );

// defined in 53710.c
s32 func_800653D0( void );

// defined in 8CCB8.c
void func_800A67B0( s32 arg0, s32 arg1, s32 arg2 );

void func_80057ED0( u_long *ot, s32 arg1, unkPanel_t *panel, unkPanel_t *panels, s32 count );
void func_80057F6C( unkPanel_t *base, unkPanel_t *panels, RECT *rects, s32 count, s32 arg4 );
s32  func_80057FF0( unkWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx );
s32  func_800584A8( s32 slot, s32 count );
s32  func_800584E0( s32 slot, s32 count );
// shared: in 4F968's window handler table D_800C8AFC (unkWindowHandler_t)
void func_800584F8( unkPanel_t *base, s32 arg1, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 count, s32 arg6 );
void func_8005852C( unkWindow_t *win, u_long *ot, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 count );
void func_800585CC( unkMenuState_t *state );
void func_80058610( void );
s32  func_800588A4( unkWindow_t *win );     // win unused
s32  func_80058998( unkWindow_t *win );     // win unused
s32  func_80058A08( void );     // shared: 48D0C
s32  func_80058A98( s32 pad );

//
// 7D52C.c
//

// shared: used by 74684, 7D52C (third argument of the D_800C9C74 handlers)
typedef struct {
    u8  unk_0[0xA44];
    u8  unk_A44;
    u8  unk_A45[0x7];
    s16 unk_A4C;
} UnkObj_8008E14C;

typedef void (*UnkActFn_8008E25C)( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit,
                                   UnkUnit_80071C48 *target );
typedef void (*UnkSlotFn_8008E25C)( UnkCtx_80071C48 *ctx, s16 group, s16 slot );

typedef struct {
    UnkActFn_8008E25C   unk_0;
    UnkActFn_8008E25C   unk_4;
    UnkSlotFn_8008E25C  unk_8;
    s32                 unk_C;          /* flags */
} UnkEntry_800C9A64;

extern UnkEntry_800C9A64 D_800C9A64[];
extern s32 (*D_800C9C74[])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );

// shared: used by 6C9EC, 7D52C (unowned rodata table block)
extern u8 *D_8001BB48[];

// shared: defined in 55710.c (frame counter waited on by the 7D52C handlers)
extern s16 D_800D3034;

// shared: owner open (tested by the 7D52C state machine)
extern s16 D_80104C88;

// defined in 55710.c
s32 func_8006C250( UnkMove_8006C250 *move );

// defined in 5BA18.c
void func_8006DCA0( UnkCtx_80071C48 *ctx, s16 arg1, s32 arg2, s32 arg3 );
void func_8006DCEC( UnkCtx_80071C48 *ctx, s16 arg1, s32 arg2 );

// defined in 6824C.c
void func_80079324( UnkCtx_80071C48 *ctx, s32 arg1 );
void func_80079AA8( UnkCtx_80071C48 *ctx, UnkVec_8006C250 *pos, s32 arg2 );
void func_80079BE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80079DE0( UnkCtx_80071C48 *ctx, UnkVec_8006C250 *pos, s32 arg2, s32 arg3 );
s32 func_8007BD28( UnkCtx_80071C48 *ctx );

// defined in 7762C.c
void func_8008C35C( UnkCtx_80071C48 *ctx );
void func_8008C3B0( UnkCtx_80071C48 *ctx );
s32 func_8008E11C( UnkObj_8008E14C *obj, u8 arg1 );

// defined in 8CCB8.c
void func_800A0A54( UnkCtx_80071C48 *ctx );

// defined in 6C9EC.c
s32 func_800818B8( UnkUnit_80071C48 *unit );
u8 *func_800818DC( UnkUnit_80071C48 *unit );
s32 func_80081A90( UnkUnit_80071C48 *unit );
s32 func_80081BA0( UnkUnit_80071C48 *unit );

// defined in the battle overlay
void func_8017C290( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C2FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C474( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C494( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );
void func_8017C5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, u8 arg2 );
void func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, u8 arg2 );
void func_8017C654( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target );

s32 func_8008E14C( UnkObj_8008E14C *obj, UnkUnit_80071C48 *unit );
s32 func_8008E1CC( UnkObj_8008E14C *obj, UnkUnit_80071C48 *unit );
s32 func_8008E25C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkActFn_8008E25C act, UnkActFn_8008E25C actAll, UnkSlotFn_8008E25C slotFn,
                   s32 flags );
s32 func_8008EE10( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32 func_8008EE90( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32 func_8008EEBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32 func_8008EF38( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F070( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F1A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F2E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F418( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F550( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F688( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F7D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F924( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );

#endif /* MAIN_MAIN_H */
