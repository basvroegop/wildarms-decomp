// 3B9C.h -- what opening's 3B9C.c defines (OPENING.EXE, the opening program; placeholder unit
// name, R7)

#ifndef OPENING_3B9C_H
#define OPENING_3B9C_H

#include "common.h"
#include <kernel.h>
#include <libcd.h>
#include <libpress.h>
#include <libsnd.h>
// The objects opening shares with WILDARMS.EXE keep main's declarations: the system flags and
// settings (D_800D2C4E, D_800D2C50, D_800D2C7A, D_800D2C7B, D_800D300C), the LZSS ring buffer
// D_800D2540 and the texture window D_800D2548 (3B9C's .sdata has the layout of 10770's), and
// the objects of the units linked into this program
#include "main/10770.h"
#include "main/123A8.h"         // the file layer
#include "main/1E30C.h"         // the VRAM queue and the animated colours
#include "main/51BE4.h"         // the sound driver
#include "main/53710.h"         // the printer
#include "main/53D38.h"         // the LZSS expander

// The CLUT at the start of each image block in the rodata: 256 colours of 16 bits, followed by
// the LZSS-compressed image (func_80064958)
#define IMAGE_CLUT_SIZE         0x200

// The movie player is the PsyQ movie sample's (psyq/addons/cd/MOVIE/TUTO0.C), function for
// function: its 24-bit mode, its buffers and its time-out
#define WAIT_TIME               0x800000    // the sample's time-out, in loop passes
#define PPW                     3 / 2       // pixels per 16-bit word: 24-bit colour
#define DCT_MODE                3           // DecDCTin: 24-bit decoding
#define RING_SIZE               32          // the stream ring buffer, in sectors

// The decoding state: the movie sample's DECENV, with its member names
typedef struct {
    u_long  *vlcbuf[2];             // the VLC-decoded frames (double)
    int     vlcid;                  // the one being decoded
    u_short *imgbuf[2];             // the MDEC output slices (double)
    int     imgid;                  // the one in use
    RECT    rect[2];                // the two frame positions in VRAM
    int     rectid;                 // the one being transferred
    RECT    slice;                  // the slice one DecDCTout() takes
    int     isdone;                 // the whole frame is decoded
} decEnv_t;

// The two display buffers (placeholder name, R7; boot's func_80019BC0 builds the same pair)
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} unkDisplayBuffer_t;

// libcd's flag that the stream library sets when it defers its CD interrupt; no SDK header
// declares it. The movie sample declares it the same way, an int (TUTO0.C, strCallback)
// RULE-EXCEPTION: R6, a PsyQ object that libcd.h does not declare
extern int              StCdIntrFlag;

// .rodata (still assembly)
extern u8               D_80140004[];       // the font: CLUT, then the image (func_801435DC)

// .data (still assembly)
extern char             *D_8015F4C4;        // ".BIN"
extern s32              D_8015F4E8[3];      // the last frame of each movie (func_80143668)
// the button sequence that toggles the debug mode: 24 buttons of the pad, then -1
extern s32              D_8015F4F4[1][30];

// .sdata
extern unk80011018_t    *D_801767BC;        // the setting bytes at 0x80011018
extern s32              D_801767F8[1];      // the next button of each D_8015F4F4 sequence
extern s32              D_801767FC[1];      // what each sequence returns
extern char             D_80176800[];       // "OP0", the file of the images and the sounds
extern s32              D_80176804;         // the movie's width and height, in pixels
extern s32              D_80176808;

// .sbss (still assembly): the movie reached its last frame (the sample's Rewind_Switch, a static
// there; 3B9C's .sbss is 0x10 bytes, of which only this word has a user)
extern s32              D_80176858;

// .sbss commons this unit reaches through $gp (placeholder names, R7)
extern u8               *D_8017691C;        // the setting bytes 3, 5, 6 and 7
extern u8               *D_80176920;        // bit 0x1: debug mode
extern u8               *D_80176928;        // bit 0x1, bit 0x2: return to the menu
extern u8               *D_80176930;
extern u8               *D_80176934;        // the images in OP0 (CLUT, then the image)
extern u8               *D_80176938;
extern u8               *D_8017693C;
extern u8               *D_80176940;
extern u8               *D_80176944;        // the animated colours (func_8002F6E8)
extern u32              D_80176960;         // the movie's last frame
extern s32              D_801769B8;         // the title's brightness (0-128)
extern s32              D_801769BC;
extern s16              D_801769D4;         // the master volume
extern u32              D_801769D8;         // the pad, the frame before
extern u32              D_801769F4;         // the pad buttons pressed this frame
extern s32              D_801769FC;
extern s32              D_80176A08;
extern u32              D_80176A20;         // the pad
extern s32              D_80176A24;
extern u8               *D_80176A30;        // the sounds in OP0: the VAB body, the VAB head
extern u8               *D_80176A3C;

// .bss (still assembly)
extern u16              D_80176A40[256];    // the toned CLUT of func_801436AC
extern u_long           D_80176C40[];       // the sample's vlcbuf0, vlcbuf1
extern u_long           D_8019EC40[];
extern u_short          D_801C6C40[];       // the sample's imgbuf0, imgbuf1
extern u_short          D_801C9940[];

// .bss commons (still assembly)
extern unkDisplayBuffer_t D_801CF5E8[2];    // the display buffers
extern u_long           D_801D0BC8[2][0x3C0]; // the printer's primitives, per display buffer
extern u_long           D_801D2A50[2][512]; // the ordering tables
extern s32              D_801DCAD0[4][32];
extern decEnv_t         D_801DD6A0;         // the sample's dec
extern u_long           D_801DDA38[RING_SIZE * 512]; // the sample's Ring_Buff

//
// 3B9C.c
//
s32  func_8004CF6C( void );
void func_800248B8( void );
void func_800248CC( void );
void func_801433B4( void );
void func_801433BC( void );
void *func_80025208( s32 id );
void func_80026980( s32 arg0 );
void func_801433DC( s16 vol );
void func_80143408( void );
void func_801434E8( DISPENV *disp, DRAWENV *draw, s32 buf, DVECTOR *ofs );
void func_801435DC( void );
void func_80143668( s32 id );
u16  *func_801436AC( u16 *clut, s32 n, s32 step );
void func_80143820( s32 step );
void func_80143904( s32 fade, s32 arg1 );
void func_80143AE8( SVECTOR *rot, VECTOR *trans, VECTOR *scale, DVECTOR *ofs );
s32  func_80143B28( u32 pressed );
void func_80143BD8( void );
void func_80143C38( void );
s32  func_80143C60( void );
void func_80145498( decEnv_t *dec, s32 x0, s32 y0, s32 x1, s32 y1 );
void func_80145500( CdlLOC *loc );
void func_8014554C( CdlLOC *loc, u_long endframe, void (*callback)() );
void func_801455C8( void );
void func_8014573C( decEnv_t *dec );
u_long *func_801457C4( decEnv_t *dec );
void func_801458D4( decEnv_t *dec, s32 mode );
void func_8014596C( void );
void func_80145974( CdlLOC *loc, u32 endframe, s32 kind );
void func_80145A84( void );
void func_80145AAC( void );
s32  func_80145B04( void );
void func_80145BC4( DISPENV *disp, DRAWENV *draw );
void func_80145C40( s32 arg0, s32 arg1 );
void func_80145CCC( s32 arg0, s32 arg1 );
void func_80145D28( void );
void func_80145D74( void );

#endif /* OPENING_3B9C_H */
