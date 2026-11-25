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

// shared: used by 41554, 472B0, 4F968, 515FC, 53710. A 0x18-byte menu panel record; a window
// starts with the same layout (placeholder names, R7)
typedef struct {
    s16     unk_0;      // state, 0..6
    s16     unk_2;
    s16     unk_4;
    s16     unk_6;
    RECT    unk_8;      // placement; func_80057F6C adds the window origin
    s32     unk_10;
    s32     unk_14;
} unkPanel_t;

// shared: used by 472B0 (window message dispatchers in D_800C8868; message 0..5 indexes a
// six-entry handler table). Unprototyped: each handler takes the leading arguments it uses of
// (window, arg, arg, panels, rects, panel count, arg6)
typedef void (*unkWindowHandler_t)();

// shared: used by 472B0, 4F968, 515FC, 53710
typedef struct unkWindow_s {
    unkPanel_t  unk_0;
    void        (*unk_18)( s32 msg, struct unkWindow_s *win, s32 arg2, s32 arg3 );
    s32         unk_1C;     // flags
    u16         unk_20;     // mode (always read unsigned)
    s16         unk_22;
    s16         unk_24;
    s16         unk_26;
    u8          unk_28;
} unkWindow_t;

// shared: defined in 41554.c
void func_80057DEC( unkWindow_t *win, unkPanel_t *panels, s32 count );
void func_80057E68( unkWindow_t *win, unkPanel_t *panels, s32 count );

// shared: empty panel list passed by the windows without panels (used by 4F968, 515FC, 53710)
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
typedef struct {
    s16     unk_0[3];
} unkList0_t;

typedef struct {
    s8      unk_0[2];
} unkList1_t;

// shared: the game state at D_80133DD8; D_80133DE0, D_80133DEC, D_80133F4C and the other
// D_80133xxx/D_80134xxx symbols are members of it and still declared on their own (open)
typedef struct {
    u8          unk_0[0x374];
    unkList0_t  unk_374[8];     // character 0
    unkList1_t  unk_3A4[16];    // character 1
    u8          unk_3C4[1];     // character 2; length open
} unkGame_t;

// shared: target of D_801341E8 (placeholder names, R7)
typedef struct {
    u8      unk_0[0x12];
    s16     unk_12;
    u8      unk_14[0x4C];
    s16     unk_60;
} unk801341E8_t;

// shared: the words at D_8010DFB8 (stores to them are ordered like struct member stores in
// retail, so they are modelled as one object; placeholder names, R7)
typedef struct {
    s32     unk_0;
    s32     unk_4;
    s32     unk_8;
} unk8010DFB8_t;

// shared: target of D_8012D130 (placeholder names, R7)
typedef struct {
    u8      unk_0[0x10];
    u8      unk_10;
} unk8012D130_t;

extern s32              D_800D2C50;         // shared: system flags
extern u8               D_800D2C4E;         // shared
extern unkMenuState_t   *D_800D2C58;        // shared
extern s16              D_800D2D00[];
extern u8               D_800D2E12;         // shared
extern s16              D_800D2E28;
extern s32              D_800D2F4C;
extern s16              D_800D2E68;         // shared: party size
extern s32              D_800D2E80;
extern s32              D_800D2E94;
extern s32              D_800D2F88;
extern u8               D_800D2FB4;         // shared
extern u8               D_8010E6C0[];       // shared
extern unk8012D130_t    *D_8012D130;        // shared
extern unk8010DFB8_t    D_8010DFB8;         // shared
extern unkGame_t        D_80133DD8;         // shared
extern s32              D_80133DE0[];       // shared: party, character id per slot
extern unkCharacter_t   D_80133DEC[];       // shared
extern unk801341E8_t    *D_801341E8;        // shared
extern s32              D_80134BD8[];       // shared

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
s32  func_80047090( s32 id );
void func_800465D8( s32 id, s32 level );
void func_80046EE0( unkCharacter_t *ch, s32 arg1, s32 id );
s16  func_800584A8( s32 slot, s32 count );
s16  func_800584E0( s32 slot, s32 count );
void func_80045D3C( void );
void func_80045DC8( void );
void func_80045E74( void );
s32  func_80047F00( s32 id );
s32  func_80047F48( s32 id );
s32  func_80047F74( s32 id );
void func_8005715C( char *text, s32 arg1, s32 x, s32 y, s32 w, s32 h, s32 arg6 );
void func_80057208( void );
s32  func_80057238( void );
void func_80057310( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clut, s32 arg7 );
void func_80057424( s32 arg0, s32 arg1 );
void func_800574CC( s32 x, s32 y, s32 w, s32 h, s32 arg4 );
void func_80057704( s32 x, s32 y, s32 colour, s32 arg3, char *fmt, ... );
void func_80057A7C( s32 y, s32 h, s32 mode );
void func_80057ADC( s32 arg0, unkWindow_t *win );
s32  func_80057FF0( unkWindow_t *win, s32 arg1, s32 arg2, s32 arg3, s32 arg4 );
s32  func_8007E220( s32 id, s32 member );
s32  func_8007E340( s32 index, s32 id, s32 member );
void func_800458BC( s32 slot );
void func_800458D0( s32 slot );
void func_80045954( unkWindow_t *win, s32 slot );
void func_80045B58( unkWindow_t *win );
void func_80045BC0( unkWindow_t *win, s32 id, s32 arg2 );
s32  func_80047048( s32 id );
s32  func_80050E4C( s32 arg0 );
s32  func_80058A08( void );
s32  func_8007E640( s32 slot );
s32  func_800950E4( s32 id );

s32  func_8005992C( void );
s32  func_8005AFAC( s32 id );
s32  func_8005B55C( s32 index, s32 value );
void func_8005B5F8( unkWindow_t *win, s32 arg1 );
s32  func_8005BF74( s32 id );
void func_8005C054( s32 id, s32 arg1 );
s32  func_8005C05C( unkWindow_t *win );
s32  func_8005D9F4( unkWindow_t *win, s32 value );

//
// 4F968.c
//

/* Screen widget record walked by the 41554 helpers (func_8005537C, func_80057DEC, func_80057D28),
   which step through arrays of them 0x18 bytes at a time. Names are open work (R7). */
typedef struct {
    s16 unk_0;                      // state: func_8005537C sets 4 unless it is 6
    s16 unk_2;
    u8  unk_4[2];
    s16 unk_6;                      // 64 or 128 while func_800AC9D4 draws (a brightness?)
    s16 x;                          // func_80057D28 offsets child rects by x, y
    s16 y;
    s16 w;
    s16 h;
    u8  unk_10[8];
} UnkStruct_8005537C;               // shared: used by 41554, 48D0C, 4F968, 515FC, 53710

/* Menu window: a widget record followed by the menu state the 4F968/515FC callbacks keep. */
typedef struct {
    UnkStruct_8005537C base;
    u8  unk_18[4];
    u32 unk_1C_0 : 24;
    u32 unk_1C_24 : 4;              // menu page, copied to unk_20 (func_8006062C)
    u32 unk_1C_28 : 3;
    u32 unk_1C_31 : 1;              // cleared through word ops by func_8005852C
    u16 unk_20;                     // menu page
    s16 unk_22;                     // first visible row
    s16 unk_24;                     // cursor row
    s16 unk_26;
} UnkStruct_8006062C;               // shared: used by 48D0C, 4F968, 515FC

/* Child rect of a menu window, relative to the window's x, y (func_80057D28). */
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UnkStruct_80057D28;               // shared: used by 41554, 48D0C, 4F968, 515FC

/* Menu page callback, called through each menu module's table by its dispatcher. */
typedef s32 (*UnkFunc_800620B0)( UnkStruct_8006062C *win, s32 arg1, s32 arg2,
                                  UnkStruct_8005537C *children, UnkStruct_80057D28 *rects,
                                  s32 numRects, s32 arg6 );   // shared: used by 48D0C, 4F968, 515FC

extern UnkStruct_8005537C D_800D29E0[];     // shared: empty child list passed by 48D0C, 4F968, 515FC, 53710

s32  func_80050E4C( s32 flag );      // shared: 33EE8; nonzero when bit flag of D_80104570 is set
void func_800540F4( char *str, s32 x, s32 y, s32 arg3, s32 arg4, s32 arg5 );   // shared: 41554
void func_80057DEC( UnkStruct_8006062C *win, UnkStruct_8005537C *children, s32 numChildren );
void func_80057E68( UnkStruct_8006062C *win, UnkStruct_8005537C *children, s32 numChildren );

/* 0x34-byte record table indexed by a 515FC menu page. */
typedef struct {
    u8 unk_0;
    u8 unk_1[0x33];
} UnkStruct_80133DEC;

extern UnkStruct_80133DEC D_80133DEC[];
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

/* Globals that other units define.
   EXTERN-RULE: retail addresses every global of another unit absolutely (lui/%lo), and a unit's own
   small data through $gp for loads and stores but never for an address (la). This toolchain hands
   every sized extern of 8 bytes or less to GNU as with .extern, which then uses $gp for it, address
   or not. Functions marked EXTERN-RULE are byte-exact once the rule above holds, and stay parked
   until it does. */
extern u8   D_800D2C4E;           // shared: defined in 10770; flag byte, 0x22 tested
extern u8   D_800D2C7A;           // shared: defined in 10770; bit per option
extern u8   D_800D2FB4;           // shared: defined in 10770
extern s32  D_800D2558;           // shared: text colour, OR-ed with 0x300 for func_800540F4
extern s32  D_800D255C;
extern s16  D_800D2554;           // shared: 41554, 48D0C, 515FC, 5BA18, 97C70, ...
extern s16  D_80133DDE[];
extern u32  D_8012F754[];           // shared: 472B0; bit 31 cleared by page 5
extern u32  D_8012F8B4;
extern s32  D_800D2F5C;           // shared: 10770, 1EEF4; seconds, 3599..324000 on page 3
extern s16  D_800D2C88;           // shared: 472B0, 48D0C
extern s32  D_800D2D18;
extern s32  D_801202E0;

extern UnkStruct_80134268 D_80134268;
extern UnkStruct_800186CC D_800186CC[];
extern u8   D_8001879E[];           // 0xFF-terminated list of excluded entries
extern u8   D_80104E40[];
extern u8   D_8010E700[];

extern s32  D_800D270C;             // menu row count
extern s32  D_800D2710;             // visible rows
extern s32  D_800D2714;
extern char D_800D2718[];           // "" (a string literal in .sdata, until that data is in C)

extern char *D_800C8AE8[5];         // rank letters "O", "T", "D", "E", "?"
extern UnkFunc_800620B0 D_800C8AFC[6];

char *func_80060588( s32 n );
s32  func_800605D8( s32 n );
void func_8006062C( UnkStruct_8006062C *win );
void func_80060B6C( UnkStruct_8006062C *win );
s32  func_800620B0( s32 page, UnkStruct_8006062C *win, s32 arg1, s32 arg2 );
void func_8006210C( UnkStruct_8006062C *win, s32 arg1, s32 arg2, UnkStruct_8005537C *children,
                    UnkStruct_80057D28 *rects, s32 numRects, s32 arg6, s32 page );
void func_800621F4( UnkStruct_8006062C *win );

//
// 97C70.c
//

/* Text box driven by func_800525DC / func_80052684 (41554); a widget record sits at +0x08. */
typedef struct {
    u8  unk_0[8];
    UnkStruct_8005537C unk_8;
    u8  unk_20[0x7E];
    s16 unk_9E;                     // 1 and 4 tested by func_800AE974
} UnkStruct_8012CC18;               // shared: used by 33EE8, 41554, 97C70, 9E058, 9EC7C

void func_800525DC( UnkStruct_8012CC18 *box, char *str, UnkStruct_80057D28 *rect, s32 color );
void func_80052684( UnkStruct_8012CC18 *box );
void func_8005529C( UnkStruct_8005537C *w, s32 arg1, UnkStruct_80057D28 *rect, s32 arg3 );
void func_8005537C( UnkStruct_8005537C *w );
s32  func_80055398( UnkStruct_8005537C *w );     // 1 when the widget's state is 6
void func_800555A8( UnkStruct_8005537C *w, u_long *ot, s32 arg2, s32 arg3 );
void func_80057310( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 tx, s32 clut );
void func_80057424( s32 x, s32 y );
void func_800574CC( s32 x, s32 y, s32 w, s32 h, s32 arg4 );
void func_80057704( s32 x, s32 y, s32 color, s32 arg3, char *fmt, ... );
void func_80057A7C( s32 y );
void func_80057ADC( u_long *ot, UnkStruct_8005537C *w );
s32  func_80057FF0( UnkStruct_8006062C *win, s32 count, s32 rows, s32 cols, s32 arg4 );

/* 0xC-byte record in the unowned table block. 8B14C's lane declares the same record with 0x0-0x3
   as one u8[4]; this unit reads 0x0, 0x1 and 0x2 separately (orchestrator: merge the two). */
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u16 unk_2;
    u16 unk_4;
    u8  unk_6[0x2];
    u8  unk_8;
    u8  unk_9[0x3];
} UnkEntry_80015F2C;                // shared: used by 8B14C, 97C70

/* 6-byte record; unk_0 indexes D_80015F2C. */
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u8  unk_2;
    u8  unk_3;
    u16 unk_4;
} UnkStruct_8013414C;

extern UnkEntry_80015F2C D_80015F2C[];
extern UnkStruct_8013414C D_8013414C[];

extern UnkStruct_8012CC18 D_8012CC18;   // shared: 33EE8, 41554, 9E058, 9EC7C
/* One argument of the text block below: a number or a string, by what the message expects. */
typedef union {
    s32   n;
    char *str;
} UnkUnion_8010DFB8;

/* Text block shared by many units (33EE8, 41554, 48D0C, 858BC, 97C70, ...); its extent is open.
   unk_0 holds message arguments (func_800AE788 stores a price, func_800ADF9C an item name and
   number); unk_DC is the string table func_800A9D50 indexes. */
typedef struct {
    UnkUnion_8010DFB8 unk_0[10];
    u8    unk_28[0xB4];
    char *unk_DC[22];
} UnkStruct_8010DFB8;               // shared: used by 33EE8, 41554, 48D0C, 6C9EC, 827E4, 858BC, ...

extern UnkStruct_8010DFB8 D_8010DFB8;
extern char *D_80016D18[];
extern u8   D_80019938[][2][4][4];

void func_80045B58( s32 arg0 );     // shared: 33EE8
void func_800641E0( s32 arg0 );     // shared: 53710

extern s16  D_800D2D5A;             // shared: 33EE8; entry count of D_8010E6C0
extern u8   D_8010E6C0[];           // shared: 33EE8, 48D0C, ...
extern u8   D_80104E00[];
extern u8   D_80133F4C[];
extern char *D_80015DD0[];          // names; the first character is skipped when shown
extern char D_8001F0F0[];           // "%2ld/%2d", this unit's own .rodata string
extern char *D_80016524[];          // item names; the first character is skipped when shown
extern s32  D_801341DC[];          // shared: a member of an unknown aggregate (gold?); RMW keeps its address in a register
extern s32  D_800D2D98;
extern char *D_80019600;            // shared: rodata string pointer

s32  func_800460CC( s32 arg0 );     // shared: 33EE8
void func_800A6DE8( void );         // shared: 8CCB8
extern UnkStruct_8005537C D_800DFF40;   // shared: 9E058, 9EC7C
extern UnkStruct_80057D28 D_800D29B4;    // shared: defined in 9E058's .sdata
extern u8   D_8013419C[64];

extern u16  D_80019760[][8];

void func_8005530C( UnkStruct_8005537C *w, UnkStruct_80057D28 *rect, s32 arg2 );   // shared: 41554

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

/* 97C70 .sdata */
extern UnkStruct_80057D28 D_800D2954;
extern UnkStruct_80057D28 D_800D295C;
extern UnkStruct_80057D28 D_800D2964;
extern UnkStruct_80057D28 D_800D296C;
extern UnkStruct_80057D28 D_800D2974;
extern UnkStruct_80057D28 D_800D297C;
extern char D_800D2984[];           // string literals in .sdata, until that data is in C
extern char D_800D2988[];
extern char D_800D2990[];
extern char D_800D299C[];
extern char D_800D29A0[];
extern char D_800D29A4[];
extern UnkStruct_80057D28 D_800D29AC;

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
extern UnkStruct_8006062C D_800DD4C8;
extern UnkStruct_8005537C D_800DD4F4;
extern UnkStruct_8005537C D_800DD50C;
extern UnkStruct_8005537C D_800DD524;
extern UnkStruct_8005537C D_800DD53C;
extern UnkStruct_8005537C D_800DD554;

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

#endif /* MAIN_MAIN_H */
