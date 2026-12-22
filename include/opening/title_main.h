// title_main.h -- what opening's title_main.c defines (OPENING.EXE, the opening program): the
// title and the start of the game (invented names, R7)

#ifndef OPENING_TITLE_MAIN_H
#define OPENING_TITLE_MAIN_H

#include "common.h"
#include <kernel.h>
#include <libcd.h>
#include <libsnd.h>
// The objects opening shares with WILDARMS.EXE keep main's declarations: the system flags and
// settings (sysFlags, runFlags, sndFlags, cdAudio, frameStep), the LZSS ring buffer
// lzRing and the texture window noTexWindow (title_main's .sdata has the layout of sys_main's), and
// the objects of the units linked into this program
#include "main/sys_main.h"
#include "main/sys_init.h"         // the system start-up and shut-down, linked after movie_play
#include "main/gfx_screen.h"         // frameEnv_t, frameEnvs: this program has its own
#include "main/cd_file.h"         // the file layer
#include "main/gfx_vram.h"         // the VRAM queue and the animated colours
#include "main/snd_driver.h"         // the sound driver
#include "main/sys_print.h"         // the printer
#include "main/sys_lz.h"         // the LZSS expander

/* ===== The stand-ins for main's functions ===== */

s32  Fld_GetArea( void );
void Fld_RequestReload( void );
void Fld_ReloadMap( void );
void Sys_InitPads( void );
void Sys_StopPads( void );
void *Sys_GetResource( s32 id );
void Fld_RedrawLayers( s32 arg0 );

/* ===== The screen and the volume ===== */

#define TITLE_SCREEN_W          512
#define TITLE_SCREEN_H          480

// The CLUT at the start of each image block: 256 colours of 16 bits, followed by the
// LZSS-compressed image (Sys_LzLoadImage)
#define IMAGE_CLUT_SIZE         0x200

extern u8               fontImage[];        // .rodata: the font: CLUT, then the image
extern s16              fadeVol;            // the master volume, faded after a movie

// .bss commons (still assembly)
extern u_long           printPrims[2][0x3C0];   // the printer's primitives, per buffer
extern u_long           frameOts[2][512];       // the ordering tables

void Snd_SetFadeVol( s16 vol );
void Gfx_InitDisplay( void );
void Gfx_CopyEnvs( DISPENV *disp, DRAWENV *draw, s32 buf, DVECTOR *ofs );
void Gfx_LoadFont( void );

/* ===== The title ===== */

// runFlags holds the step of main here, not main's RUNF_* flags: OPSTEP_*, or OPSTEP_MOVIE with the
// step of the movie in the low bits (0 decodes its first frame, 1 plays, 2 fades the sound out, 3
// goes to the title)
#define OPSTEP_TITLE            0           // the title, until START or the end of its music
#define OPSTEP_FADE             1           // the title fades out, before OPSTEP_LEAVE
#define OPSTEP_LOAD             2           // 2..9: loads WILDARMS.EXE while the title fades out,
                                            // and runs it
#define OPSTEP_SEEK             3           // the seek to its header again, after a CD error
#define OPSTEP_SEEK_BODY        6           // the seek to its body
#define OPSTEP_LEAVE            101         // a movie, or the game's own demonstration
#define OPSTEP_MOVIE            0x80

// OP0.BIN, which main loads whole to OP0_BUFFER (op0Data in the draft of main points into it)
#define OP0_BUFFER              0x80080000

// The setting bytes that opening reads and sets, in bootSettings (main sets the pointers)
extern u8               *attractSetting;    // attract: WILDARMS.EXE is to play its demonstration
extern u8               *debugSetting;      // debug; bit 0x1: debug mode
extern u8               *demoSetting;       // demo: DEMOF_*
extern u8               *endingSetting;     // ending: play the ending movie first

// The images of OP0 (CLUT, then the image), and its sounds
extern u8               *titleImage;        // "WILD ARMS" in stone, the whole screen
extern u8               *promptImage;       // "PUSH START BUTTON"
extern u8               *demoImage;         // the badge "DEMO", shown with DEMOF_DEMO
extern u8               *glowImage;         // a red band, drawn behind the title; the US title has
                                            // no transparent colour, so it is never seen
extern u8               *glowClutAnim;      // its animated colours (Gfx_StartClutAnim)
extern u8               *vabHead;           // the VAB: its head and its body
extern u8               *vabBody;

extern s32              titleBright;        // the title's brightness (0-128)
extern s32              D_801769BC;         // counts down from 255 by 4 on the title, and nothing
                                            // else reads it
extern s32              D_80176A24;         // set to 1 with the title, never read
// "PUSH START BUTTON" appears in 4 rows of 32 tiles, two more tiles per frame at random places
extern s32              promptTiles[4][32]; // each tile's brightness: 0 not lit yet, 8 to 128
extern s32              promptTilesLit;     // the tiles lit; at 128 the prompt is whole and blinks
extern s32              promptGlow;         // the whole prompt, over the tiles: brightness (0-96)
extern u16              tonedClut[256];     // .bss: the CLUT Title_ToneClut toned

// the pad
extern u32              padHeld;            // the pad
extern u32              padHeldLast;        // the frame before
extern u32              padPressed;         // the pad buttons pressed this frame

// The button sequences: the one there is toggles the debug mode
extern s32              debugCodes[1][30];      // .data: 24 buttons of the pad, then -1
extern s32              debugCodePos[1];        // .sdata: the next button of each
extern s32              debugCodeResults[1];    // .sdata: Title_StepDebugCodes' result for each:
                                                // 0x1 toggles the debug mode, 0x2 the demo
extern char             op0FileName[];          // .sdata: "OP0", the PCsim host's file

u16  *Title_ToneClut( u16 *clut, s32 n, s32 step );
void Title_ToneImages( s32 step );
void Title_Open( s32 bright, s32 arg1 );
void Title_ResetView( SVECTOR *rot, VECTOR *trans, VECTOR *scale, DVECTOR *ofs );
s32  Title_StepDebugCodes( u32 pressed );
void Title_OpenVab( void );
void Title_CloseVab( void );
s32  Title_FadeOut( void );

/* ===== The movies' ends ===== */

extern s32              movieEnds[3];       // .data: the last frame of each movie, by MOVIE_*
                                            // (movie_play.h)

void Movie_Start( s32 id );

#endif /* OPENING_TITLE_MAIN_H */
