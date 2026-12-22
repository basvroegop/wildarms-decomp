// boot_main.h -- what boot's boot_main.c defines (SCUS_946.08, the boot program): the logos and the
// start of the next program (invented names, R7)

#ifndef BOOT_BOOT_MAIN_H
#define BOOT_BOOT_MAIN_H

#include "common.h"
#include <libcd.h>
// The objects boot shares with WILDARMS.EXE keep main's declarations: the setting bytes at
// 0x80011018 that boot writes and main reads (bootSettings_t), the system flags sysFlags and
// demoMode that the file layer reads, the LZSS ring buffer lzRing and the texture window
// noTexWindow (boot_main's .sdata has the layout of sys_main's), and the STEP_UP/STEP_DOWN fades
#include "main/sys_main.h"
#include "main/sys_init.h"         // the system start-up and shut-down, linked after this file
#include "main/gfx_screen.h"         // frameEnv_t, frameEnvs: this program has its own
#include "main/cd_file.h"         // the file layer, linked into this program too
#include "main/snd_driver.h"         // SNDF_*
#include "main/sys_print.h"         // the printer
#include "main/sys_lz.h"         // the LZSS expander

/* ===== The stand-ins for main's functions ===== */

s32  Fld_GetArea( void );
void Fld_RequestReload( void );
void Fld_ReloadMap( void );
void Sys_InitPads( void );
void Sys_StopPads( void );
void *Sys_GetResource( s32 id );

/* ===== The screen ===== */

#define BOOT_SCREEN_W           640
#define BOOT_SCREEN_H           480

// The CLUT at the start of each image block in the rodata: 256 colours of 16 bits, followed by
// the LZSS-compressed image (Sys_LzLoadImage)
#define IMAGE_CLUT_SIZE         0x200

extern u8               fontImage[];        // .rodata: the font: CLUT, then the image
extern u_long           frameOts[2][512];   // .bss: the ordering tables

void Gfx_InitDisplay( void );
void Gfx_CopyEnvs( DISPENV *disp, DRAWENV *draw, s32 buf );
void Gfx_LoadFont( void );

/* ===== The logos ===== */

// .rodata: the images, each a CLUT, then the image (Boot_LoadLogos)
extern u8               presentsImage[];    // "Sony Computer Entertainment America Presents"
extern u8               logoImage[];        // Media.Vision's logo, its two words
extern u8               curveImage[];       // the logo's curve

// .data: the draw areas: [0] the screen, for the publisher's line, [1] the part of the logo's curve
// shown, which opens upwards (one object: main keeps &[1].y in a register, which GCC 2.7 does only
// for an object above small data)
extern RECT             logoAreas[2];

// .sbss commons this unit reaches through $gp
extern s32              D_80034860;         // cleared (Boot_LoadLogos), never read
extern s32              presentsBright;     // the publisher's line: its brightness (0-128); the
                                            // logo fades in as it fades out
extern s32              presentsTime;       // frames it is still held for, the fade-in included
extern s32              logoHalfHeight;     // the logo opens from a line: half its height (0-64)
extern s32              curveSpeed;         // the curve's opening speed, in eighths of a line
extern s32              logoTime;           // frames before the logo may fade out
extern s32              logoFade;           // the fade-out (0-128); at 128 the next program starts
extern s32              bootFrames;         // frames (Boot_CountFrame), never read
extern u32              padHeldLast;        // the pad, the frame before
extern u32              padPressed;         // the pad buttons pressed this frame
extern u32              padHeld;            // the pad

void Boot_LoadLogos( s32 fade, s32 height );
void Boot_Reset( void );
void Boot_CountFrame( void );

/* ===== The files ===== */

// One file of boot's file list. A negative directory ends the list, 0 skips the entry
typedef struct {
    s8      dir;                    // its directory in bootDirs; 0: none, negative: the end
    s8      ext;                    // its extension in bootExts
    u16     onDemo;                 // nonzero: also on the demo disc (demoMode)
    char    *name;
} bootFile_t;

// .rodata (still assembly)
extern char             *bootDirs[];        // the directories ("\\EXE\\", "\\SYS\\", ...)
extern char             *bootExts[];        // the extensions (";1", ".BIN", ".EXE", ...)
extern bootFile_t       bootFiles[];        // the file list, in the order of main's file ids:
                                            // [EXE_OPENING] OPENING.EXE, [EXE_WILDARMS]
                                            // WILDARMS.EXE, ...

extern char             cdDevice[];         // .sdata: "cdrom:"

// .sbss commons this unit reaches through $gp
extern bootFile_t       *nextBootFile;      // the next file of the list
extern s32              bootFilesDone;      // files looked up so far, never read
// the next entry of the CD position table at 0x80011020 that boot fills for main (fileLocs
// in both programs), as words: a CdlLOC (Cd_FindFile), 0 for a file not on the disc, -1 at the
// end. A word, not a union with CdlLOC: retail reloads demoMode after the stores of 0, which
// GCC 2.7 does only for a store that is no struct member
extern s32              *nextFileLoc;

extern char             nextProgram[];      // .bss: the path of the next program (and of each file
                                            // as it is looked up)

#endif /* BOOT_BOOT_MAIN_H */
