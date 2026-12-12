// 8F70.h -- what boot's 8F70.c defines (SCUS_946.08, the boot program; placeholder unit name, R7)

#ifndef BOOT_8F70_H
#define BOOT_8F70_H

#include "common.h"
#include <libcd.h>
// The objects boot shares with WILDARMS.EXE keep main's declarations: the setting bytes at
// 0x80011018 that boot writes and main reads (unk80011018_t), the system flags D_800D2C4E and
// D_800D2C86 that the file layer reads, the LZSS ring buffer D_800D2540 and the texture window
// D_800D2548 (8F70's .sdata has the layout of 10770's), and the STEP_UP/STEP_DOWN fades
#include "main/10770.h"
#include "main/11BCC.h"         // the system start-up and shut-down, linked after this file
#include "main/123A8.h"         // the file layer, linked into this program too
#include "main/53710.h"         // the printer
#include "main/53D38.h"         // the LZSS expander

// The CLUT at the start of each image block in the rodata: 256 colours of 16 bits, followed by
// the LZSS-compressed image (func_80064958)
#define IMAGE_CLUT_SIZE         0x200

// One file of boot's file list (placeholder names, R7): the directory and extension index into
// D_80011430/D_80011478 and the name. A negative directory ends the list, 0 skips the entry
typedef struct {
    s8      unk_0;                  // directory (D_80011430); 0: none, negative: the end
    s8      unk_1;                  // extension (D_80011478)
    u16     unk_2;                  // nonzero: also on the demo disc (D_800D2C86)
    char    *unk_4;                 // the name
} unkBootFile_t;

// The two display buffers (placeholder name, R7; opening's func_80143408 builds the same pair)
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} unkDisplayBuffer_t;

// .rodata (still assembly)
extern char             *D_80011430[];      // the directories ("\\EXE\\", "\\SYS\\", ...)
extern char             *D_80011478[];      // the extensions (";1", ".BIN", ".EXE", ...)
extern unkBootFile_t    D_800114B0[];       // the file list from OPENING.EXE on
extern unkBootFile_t    D_800114B8[];       // the file list from WILDARMS.EXE on (START held)
extern u8               D_80011740[];       // the font: CLUT, then the image (func_80019D64)
extern u8               D_800137A4[];       // the logo images: CLUT, then the image
extern u8               D_80014EE0[];       // (func_80019DF0)
extern u8               D_8001780C[];

// .data (still assembly)
extern RECT             D_800326A8[2];      // the draw areas: [0] the logo, [1] the title, opened
                                            // downwards (one object: main keeps &[1].y in a register,
                                            // which GCC 2.7 does only for an object above small data)

// .sdata
extern unk80011018_t    *D_80034788;        // the setting bytes at 0x80011018
extern char             D_800347C4[];       // "cdrom:"

// .sbss commons this unit reaches through $gp (placeholder names, R7)
extern s32              D_80034860;
extern unkBootFile_t    *D_800348D4;        // the next file of the list
extern s32              D_800348D8;         // files found
// the next entry of the CD position table at 0x80011020 that boot fills for main (D_800D2580
// in both programs), as words: a CdlLOC (func_80023134), 0 for a file not on the disc, -1 at the
// end. A word, not a union with CdlLOC: retail reloads D_800D2C86 after the stores of 0, which
// GCC 2.7 does only for a store that is no struct member
extern s32              *D_800348E0;
extern s32              D_80034940;         // the logo's brightness (0-128)
extern s32              D_80034944;         // the fade-out (0-128); at 128 the next program starts
extern s32              D_80034948;         // the title's half height (0-64)
extern s32              D_80034950;         // frames the logo stays at full brightness
extern s32              D_80034954;         // frames (func_80019F9C)
extern u32              D_80034968;         // the pad, the frame before
extern s32              D_8003496C;         // the title's opening speed
extern s32              D_80034974;         // frames before the fade-out may start
extern u32              D_8003498C;         // the pad buttons pressed this frame
extern u32              D_800349B0;         // the pad

// .bss (still assembly)
extern unkDisplayBuffer_t D_80037728[2];    // the display buffers
extern u_long           D_8003AB90[2][512]; // the ordering tables
extern char             D_80046F60[];       // the path of the next program

//
// 8F70.c
//
s32  func_8004CF6C( void );
void func_800248B8( void );
void func_800248CC( void );
void func_80025504( void );
void func_80025584( void );
void *func_80025208( s32 id );
void func_80019BC0( void );
void func_80019CA0( DISPENV *disp, DRAWENV *draw, s32 buf );
void func_80019D64( void );
void func_80019DF0( s32 fade, s32 height );
void func_80019F38( void );
void func_80019F9C( void );

#endif /* BOOT_8F70_H */
