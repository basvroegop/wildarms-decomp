// ut0.h -- the declarations of SYS\UT0.OVR, the memory-card and utility overlay (module ut0)
//
// The overlay links against WILDARMS.EXE: it includes main's headers for main's objects and
// functions. Its own .data is still one assembly block (asm/ut0/data/E23C.data.s), not
// attributed to the units yet, so its objects are declared here, in address order; the units'
// prototypes follow, one group per unit.

#ifndef UT0_UT0_H
#define UT0_UT0_H

#include "common.h"
#include "main/main.h"

#include <kernel.h>
#include <libapi.h>
#include <sys/file.h>
#include <stdio.h>
#include <memory.h>
#include <strings.h>

// ===== main's objects that main's headers do not declare yet =====
// Header request: these belong in main's headers (8CCB8, the menu block from func_800A6548,
// and game_tables.h); move them there and drop them here.

extern char             *D_800195B0[22];    // messages; game_tables.h has entries 20 and 21 as
                                            // D_80019600 and D_80019604: fold them into this
extern char             *D_8001945C[21];    // the colour screen's texts ("Item" .. "Icon");
                                            // [20] is a message argument (func_801BB6D8)
extern char             *D_80019528[10];    // the button screen's texts ("0 Corner" ..
                                            // "Window"); [9] is a message argument
                                            // (func_801BD84C)
extern char             *D_80019128[];      // messages: a flag byte (1: with sound 3), then the
                                            // text (func_801B2300)
extern unkPanel_t       D_800DFE48;         // panels of func_800A6548 (8CCB8)
extern unkPanel_t       D_800DFE60;
extern unkPanel_t       D_800DFE80;
extern unkPanel_t       D_800E0560;
extern unkPanel_t       D_80104420;
extern unkPanel_t       D_80104440;
extern unkPanel_t       D_80114DF0[3];
extern unkPanel_t       D_8012DB20;
extern unkPanel_t       D_8012DB78;
extern unkPanel_t       D_8012DB90;
extern unkPanel_t       D_8012F2A8;
extern RECT             D_800CAC6C[3];      // the rects of the panels D_80114DF0 (966F8 .data)
extern s16              D_800D2CA8;
extern s16              D_800D2C40;         // the file and card of the menus of 5A48
extern s16              D_800D2C4A;
extern s16              D_800D2DF0;

// ===== .rodata still assembly: strings whose first users are asm =====

extern char             D_801B0368[];       // "bu%02X:%s"

// ===== .data (still assembly, owners open) =====

// One file of a memory card's directory (0x5C bytes; placeholder names, R7)
typedef struct {
    char                unk_0[0x16];        // the file name (func_801B5144)
    u16                 unk_16;             // its size in blocks (func_801B2574)
    char                unk_18[0x20];       // the title's two lines (func_801B2300)
    char                unk_38[0x20];
    u16                 unk_58;
    u16                 unk_5A;             // its slot in D_801BF2E4 (func_801B5144)
} unkCardFile_t;

// One save of a memory card (0x30 bytes; placeholder names, R7)
typedef struct {
    s16                 unk_0;              // 1: in use
    u8                  unk_2;
    u8                  unk_3;
    u8                  unk_4[0x12];
    s16                 unk_16;             // the location's name, in D_80018198 (func_801B8430)
    u8                  unk_18[0x14];
    u32                 unk_2C;
} unkCardSave_t;

// The primitives of the memory card screen, per frame buffer, in the data block D_80110630
// (func_801B98AC sets them up; placeholder names, R7)
typedef struct {
    POLY_FT4            unk_0[2];
    POLY_FT4            unk_50[2];
    TILE                unk_A0[2];
    TILE                unk_C0[2][15];
    u8                  unk_2A0[0x30];
    lineF5_t            unk_2D0[2][6];
    TILE                unk_450[2];
    TILE                unk_470[2];         // red
    TILE                unk_490[2];         // green
    TILE                unk_4B0[2];         // blue
    u8                  unk_4D0[0xB4];
    u_long              unk_584[0x20];      // image buffers: a 4 x 16 icon (func_801BB6D8)
    u_long              unk_604[0x20];
    u_long              unk_684[8];         // and a 16 x 1 CLUT
    u_long              unk_6A4[8];
} unkCardPrims_t;

// A sprite: its screen rectangle and its texture position (placeholder name, R7)
typedef struct {
    s16                 x;
    s16                 y;
    s16                 w;
    s16                 h;
    s16                 u;
    s16                 v;
} unkCardSprite_t;

extern char             *D_801BE23C[64];    // the item names (func_801B599C)
extern char             *D_801BE33C[4];     // the character names
extern char             *D_801BE37C;        // "bu%02X:BASCUS-94609WILDARM%X" (D_800D2C86 set)
extern char             *D_801BE380;        // "bu%02X:BASCUS-94608WILDARM%X"
extern char             *D_801BE384;        // "bu%02X:__tmp_file"
extern RECT             D_801BE388;         // the message box (func_801B20A0)
extern u_short          D_801BE390[3][2];   // the sample's ascii_table: the Shift-JIS code of
                                            // '0', 'A' and 'a', and that ASCII code
extern u_short          D_801BE39C[33];     // the sample's ascii_k_table: the Shift-JIS codes
                                            // of the ASCII symbols
extern unkCardSprite_t  D_801BE424[9];      // the buttons of the colour screen (func_801BD438)
extern u32              D_801BE490;         // the last memory card event, a bit (func_801B583C)
extern s16              D_801BE494;         // 1 while the memory card events are open
extern s16              D_801BE498;
extern s16              D_801BE49C;
extern s16              D_801BE4A0;
extern s16              D_801BE4A4;
extern s16              D_801BE4A8;
extern s16              D_801BE4AC;
extern s16              D_801BE4B0;
extern s16              D_801BE4B4;         // the save being loaded (func_801B9660)
extern s16              D_801BE4B8;
extern unkCardFile_t    D_801BE6C0[2][15];  // the directory of each card
extern char             D_801BF188[15][0x16]; // the names of the files erased (func_801B5144)
extern s16              D_801BF2D4;         // files in D_801BF188
extern s16              D_801BF2D8;         // their card
extern s16              D_801BF2E0[2];      // files in each card's D_801BE6C0
extern s16              D_801BF2E4[2][15];
extern char             D_801BF35C[0x28];   // a file name (func_801B9660)
extern s16              D_801BF3AC;         // a count down, or the file of func_801B5144
extern s16              D_801BF3B0;         // the card func_801B2830 checks
extern long             D_801BF3B4;         // its descriptor
extern u_long           D_801BF3C4;         // the memory card events: SwCARD (func_801B1DB4)
extern u_long           D_801BF3C8;
extern u_long           D_801BF3CC;
extern u_long           D_801BF3D0;
extern u_long           D_801BF3D4;         // and HwCARD
extern u_long           D_801BF3D8;
extern u_long           D_801BF3DC;
extern u_long           D_801BF3E0;
extern s32              D_801BF3E4;
extern s16              D_801BF3E8;
extern s16              D_801BF3EC;
extern s16              D_801BF3F0;
extern s16              D_801BF3F4;
extern s16              D_801BF3F8;
extern s16              D_801BF3FC;
extern s16              D_801BF400;
extern s16              D_801BF404;
extern unkCardSave_t    D_801BF408[2][15];
extern unkCardPrims_t   *D_801BF9A8;
extern s16              D_801BF9AC;         // the angles of the cursor's pulsing colour
extern s16              D_801BF9B0;
extern s16              D_801BF9B4;
extern s16              D_801BF9B8;
extern s16              D_801BF9C0;
extern s16              D_801BF9C4;
extern s16              D_801BF9C8;
extern s16              D_801BF9DC;         // the colour picked in the 4 x 4 grid; the button
                                            // in D_801BE424 (func_801BD438)
extern s16              D_801BF9E0[6];      // the buttons' states: 1 when clicked
                                            // (func_801BCEAC)
extern s16              D_801BF9EC;         // the mouse position on the screen
extern s16              D_801BF9F0;
extern s16              D_801BF9F4;
extern s16              D_801BF9F8;
extern s16              D_801BFA02;
extern s16              D_801BFA08[2];      // per card, the state of func_801B55E0: 100 ready,
                                            // 50 unformatted, -1 none
extern s16              D_801BFA0C;         // the first file chosen, and the count after it
extern s16              D_801BFA0E;
extern s16              D_801BFA10;         // erase retries (func_801B09AC)
extern s16              D_801BFA12;         // frames waited for the card's info (func_801B2830)
extern s16              D_801BFA14;         // a frame counter: the cursor's pulse (func_801B0A7C)
extern s16              D_801BFA16;
extern s32              D_801BFA18;
extern s16              D_801BFA1C;
extern s16              D_801BFA1E;

//
// 9AC.c
//
s32  func_801B09AC( char *path, s32 retry );
void func_801B0A1C( void );
s32  func_801B0A7C( void );
void func_801B0AC4( void );
void func_801B1DB4( void );
void func_801B1F68( void );

//
// 20A0.c
//
void func_801B20A0( void );
void func_801B2204( void );
void func_801B2280( void );
void func_801B2300( s16 id, s16 file, s16 card );
s32  func_801B252C( s32 card );
s32  func_801B2574( s32 card, s32 block );
int  func_801B260C( u_char ascii_code );
void func_801B2740( u_char *dst, u_char *src );
void func_801B2830( s32 inMenu );
void func_801B5144( void );
s32  func_801B55E0( s32 card );
u32  func_801B5818( void );
s32  func_801B583C( void );
s32  func_801B5924( void );
void func_801B599C( void );

//
// 5A48.c
//
void func_801B6BCC( u8 arg0 );
void func_801B6EAC( void );
void func_801B8430( void );
s32  func_801B85A4( void );
void func_801B86CC( u_char *p, s16 n, s16 oneBased );

//
// 8794.c
//
void func_801B9660( void );
void func_801B98AC( void );
void func_801B9C80( lineF5_t *line, u_long *ot, unkPanel_t *panel, s32 x, s32 y, s32 w, s32 h,
                    s16 r, s16 g, s16 b );

//
// 9E5C.c
//
void func_801B9E5C( u_long *ot, s32 buf );
void func_801BB41C( u_long *ot, s32 buf );
void func_801BB6D8( void );
void func_801BBA8C( void );
void func_801BCEAC( void );
void func_801BD438( u_long *ot, s32 buf );
void func_801BD84C( void );
void func_801BDB78( void );
void func_801BBA3C( void );
void func_801BDB18( void );

#endif /* UT0_UT0_H */
