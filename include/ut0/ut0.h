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

// ===== .rodata still assembly: strings whose first users are asm =====

extern char             D_801B0354[];       // "bu%02X:"
extern char             D_801B035C[];       // "bu%02X:*.*"
extern char             D_801B0368[];       // "bu%02X:%s"

// ===== main's objects that main's headers do not declare yet (header request: game_tables.h) =====

extern char             *D_80019978[3];     // .rodata: [1], [2] the Shift-JIS titles of a save
                                            // (func_801B8794)
extern s16              D_800D2C5E;         // .sbss: 1..3, set before func_800A6DE8; state 5
                                            // goes back to it (func_801B6F28; header
                                            // request: main's 10770.h)
extern DR_MODE          D_800DFF28[2];      // .bss: the mode of the colour square, per frame
                                            // (func_801B0AD4; header request: 8CCB8.h)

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
    s16                 unk_0;              // 1: in use, 0 empty, -1 unreadable, -2 not looked at
    u8                  unk_2;              // the play time: minutes
    u8                  unk_3;              // and hours (func_801B5A48)
    char                unk_4[0x12];        // the leader's name (printed with "%8s")
    s16                 unk_16;             // the location's name, in D_80018198 (func_801B8430)
    s32                 unk_18[3];          // the party: a character per place, -1 for none
    u16                 unk_24[3];          // their levels, less one
    u8                  unk_2A[0x2];
    u32                 unk_2C;             // 0: character 2 shows face 3 (func_801B5A48)
} unkCardSave_t;

// A 4-bit 16 x 16 icon in the colour screen's buffers: as words for func_800A7318/func_800A735C, and as
// bytes, 8 a row, two pixels each (the low nibble is the left pixel), for func_801BBA8C's edits
// (placeholder names, R7)
typedef union {
    u_long              w[0x20];
    u8                  px[0x80];
} unkCardIcon_t;

// The primitives of the memory card screen, per frame buffer, in the data block D_80110630
// (func_801B98AC sets them up; placeholder names, R7)
typedef struct {
    POLY_FT4            unk_0[2];
    POLY_FT4            unk_50[2];
    TILE                unk_A0[2];
    TILE                unk_C0[2][15];
    DR_AREA             unk_2A0[2][2];      // the screen's and the preview's drawing areas
    lineF5_t            unk_2D0[2][6];
    TILE                unk_450[2];
    TILE                unk_470[2];         // red
    TILE                unk_490[2];         // green
    TILE                unk_4B0[2];         // blue
    s16                 unk_4D0[15][3];     // the fade: colours 1..15, r, g, b times 32
    s16                 unk_52A[15][3];     // and their steps (func_801BBA8C)
    unkCardIcon_t       unk_584;            // image buffers: a 4 x 16 icon (func_801BB6D8)
    unkCardIcon_t       unk_604;
    u_short             unk_684[16];        // and a 16 x 1 CLUT
    u_short             unk_6A4[16];
} unkCardPrims_t;

// The header of a memory card file, its first 0x200 bytes (the layout of the card samples'
// header, bytes only: retail copies the magic byte by byte; placeholder names, R7).
// guess: the member layout follows the SDK card samples' header from memory, not a header file
// (decision D)
typedef struct {
    char                unk_0[2];           // the magic, "SC"
    u8                  unk_2;              // the icon: 0x11..0x13 for 1..3 frames
    u8                  unk_3;              // the size in blocks
    char                unk_4[0x40];        // the title, Shift-JIS
    u8                  unk_44[0x1C];
    u8                  unk_60[0x20];       // the icon's 16 x 1 CLUT
    u8                  unk_80[3][0x80];    // and its 4 x 0x30 image, three frames
} unkCardHeader_t;

// The save data in the block D_80110630: the save file after its header, 0x1E00 bytes
// (func_801B8794 writes it; main's func_800A73A0 reads it back with the same offsets; placeholder
// names, R7)
typedef struct {
    u_long              unk_0[0x80];        // the save's image, 8 x 32 (VRAM 0x382, 0x108)
    u_long              unk_200[8];         // and its CLUT (0x3D0, 0x100)
    unkCardSave_t       unk_220;            // the record the file list shows (D_801BF408)
    u_long              unk_250[20][0x20];  // the images of VRAM 0x380, 0x128 and 0x140, 4 x 16
    u_long              unk_C50[20][8];     // and their CLUTs
    char                unk_ED0[4][17];     // D_80011ABC, the character names
    char                unk_F14[0x580];     // the item names (D_80016524)
    char                unk_1494[0x16];     // D_80015DD0[7]
    u8                  unk_14AA[0x2];
    u_long              unk_14AC[0x11F];    // D_80133DD8, the game state
    u_long              unk_1928[4];        // D_80134268, the settings
    s32                 unk_1938[40];       // D_80104570
    u_long              unk_19D8[0x80];     // D_8010DFB8
    s32                 unk_1BD8[20][2];    // D_800C7654
    u8                  unk_1C78[0x5A];     // D_80019A98
    u8                  unk_1CD2[0x12C];    // cleared
} unkSaveData_t;

// The save data block D_800D3000 (= D_80110630) as save data
#define SAVE_DATA       ( (unkSaveData_t *)D_800D3000 )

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
extern RECT             D_801BE34C[6];      // the title sprites of D_801BE4B0's modes: u, v, w, h
                                            // (func_801B0AD4 reads w and h)
extern char             *D_801BE37C;        // "bu%02X:BASCUS-94609WILDARM%X" (D_800D2C86 set)
extern char             *D_801BE380;        // "bu%02X:BASCUS-94608WILDARM%X"
extern char             *D_801BE384;        // "bu%02X:__tmp_file"
extern RECT             D_801BE388;         // the message box (func_801B20A0)
extern u_short          D_801BE390[3][2];   // the sample's ascii_table: the Shift-JIS code of
                                            // '0', 'A' and 'a', and that ASCII code
extern u_short          D_801BE39C[33];     // the sample's ascii_k_table: the Shift-JIS codes
                                            // of the ASCII symbols
extern s16              D_801BE3E0[3][3];   // the party order per D_800D2CA8 (func_801B5A48)
extern s16              D_801BE3F4[8][3];   // the colours of the colour screen: r, g, b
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
extern unkCardHeader_t  D_801BE4C0;         // the header of the save written (func_801B8794); its
                                            // CLUT and icon also hold a file's over a copy
                                            // (func_801B4738)
extern unkCardFile_t    D_801BE6C0[2][15];  // the directory of each card
extern char             D_801BF188[15][0x16]; // the names of the files erased (func_801B5144)
extern s16              D_801BF2D4;         // files in D_801BF188
extern s16              D_801BF2D8;         // their card
extern s16              D_801BF2E0[2];      // files in each card's D_801BE6C0
extern s16              D_801BF2E4[2][15];
extern struct DIRENTRY  D_801BF324;         // firstfile's answer (func_801B4738)
extern char             D_801BF34C[0x10];   // the copy's temporary file name (func_801B4738)
extern char             D_801BF35C[0x28];   // a file name (func_801B9660)
extern char             D_801BF384[0x28];   // the copy's file name (func_801B4738)
extern s16              D_801BF3AC;         // a count down, or the file of func_801B5144
extern s16              D_801BF3B0;         // the card func_801B2830 checks
extern long             D_801BF3B4;         // its descriptor
extern long             D_801BF3B8;         // the copy's descriptor (func_801B4738)
extern u_long           *D_801BF3BC;        // the copy's buffer
extern long             D_801BF3C0;         // the copy's offset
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
extern s16              D_801BF9BC;
extern s16              D_801BF9C0;
extern s16              D_801BF9C4;
extern s16              D_801BF9C8;
extern s16              D_801BF9CC[8];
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
void func_801B0AD4( u_long *ot, s32 buf );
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
void func_801B2B50( s32 pad );
void func_801B5144( void );
s32  func_801B55E0( s32 card );
u32  func_801B5818( void );
s32  func_801B583C( void );
s32  func_801B5924( void );
void func_801B599C( void );

//
// 5A48.c
//
void func_801B5A48( u_long *ot, s32 buf );
void func_801B6BCC( u8 arg0 );
void func_801B6EAC( void );
void func_801B6F28( s32 pad );
void func_801B8430( void );
s32  func_801B85A4( void );
void func_801B86CC( u_char *p, s16 n, s16 oneBased );

//
// 8794.c
//
void func_801B8794( void );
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
void func_801BBA8C( s32 pad );
void func_801BCEAC( s32 pad );
void func_801BD438( u_long *ot, s32 buf );
void func_801BD84C( void );
void func_801BDB78( s32 pad );
void func_801BBA3C( void );
void func_801BDB18( void );

#endif /* UT0_UT0_H */
