// menu_window.h -- the window system: panels, windows, menu sprites and the text box
//
// Owner: 41554, the unit that defines the panel, window, sprite, text and text box helpers
// declared at the end. Every menu unit (472B0, 48D0C, 4F968, 515FC, 53710, 7EDCC, 827E4,
// 97C70, 9E058, 9EC7C) builds on these types.

#ifndef MAIN_MENU_WINDOW_H
#define MAIN_MENU_WINDOW_H

#include "common.h"

// A 0x18-byte menu panel record (used by 33EE8, 41554, 472B0, 4F968, 515FC, 53710, 97C70, 9E058,
// 9EC7C); a window starts with the same layout, and the 41554 helpers step through arrays of them
// (placeholder names, R7)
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

// A window message handler (the dispatchers of 472B0's D_800C8868 and of the menu units: message
// 0..5 indexes a six-entry handler table). Unprototyped: each handler takes the leading arguments
// it uses of (window, arg, arg, panels, rects, panel count, arg6)
typedef void (*unkWindowHandler_t)();

// A window (used by 472B0, 48D0C, 4F968, 515FC, 53710, 7EDCC, 827E4, 97C70)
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
    s16         unk_24[2];  // cursor pair: [0] the cursor row, [1] the second cursor (the
                            // first pick of a swap); func_80057FF0 moves the one its idx names
    u8          unk_28;
} unkWindow_t;

// 0x10-byte window descriptors (472B0's D_800C885C, one per D_8012F738 window; 7EDCC's
// D_800CA3A8)
typedef struct {
    RECT    unk_0;              /* the window's placement (func_80055204 copies it) */
    u16     unk_8;              /* flags; func_80058610 adds 0x8 */
    s16     unk_A;
    s32     (*unk_C)();         /* the window's message dispatcher (unkWindow_t unk_18) */
} UnkWinDesc_800C885C;

// 0x12-byte menu icon descriptors (472B0's D_800C87F0, one per D_8012F4A8 entry; 7EDCC's
// D_800CA2F4)
typedef struct {
    s16 unk_0[4];               /* func_80055A04 reads unk_0[0], unk_0[1] */
    s16 unk_8[4];               /* func_80055A04 passes unk_8[2], unk_8[3] to GetClut */
    u8  unk_10;
    u8  unk_11;
} UnkIcon_800C87F0;

// 0x1C-byte menu sprites, set up by func_80055A04 (472B0's D_8012F4A8: the six menu icons that
// func_80058A98 cycles through; 7EDCC's D_8012F390)
typedef struct {
    u8  unk_0[0x10];
    u16 unk_10;                 /* flags: 0x1, 0x3800, 0x4000 (func_80058A98) */
    u8  unk_12[0x2];
    u8  unk_14;                 /* 1..8: which D_8012F738 window the icon opens */
    u8  unk_15;                 /* index into D_80011B74 */
    u8  unk_16[0x6];
} UnkSprite_8012F4A8;

// 0x98-byte primitive buffers of the menu sprites, filled by func_80055A04 (472B0's D_800DC548,
// 7EDCC's D_800DCCE8)
typedef struct {
    u8  unk_0[0x98];
} UnkPrims_800DC548;

// Text box driven by func_800525DC / func_80052684; a panel record sits at +0x08 (used by 33EE8,
// 41554, 97C70, 9E058, 9EC7C)
typedef struct {
    u8  unk_0[8];
    unkPanel_t unk_8;
    u8  unk_20[0x7E];
    s16 unk_9E;                     // 1 and 4 tested by func_800AE974
} UnkStruct_8012CC18;

// the empty panel list passed by the windows without panels (used by 48D0C, 4F968, 515FC,
// 53710): a zero-length list at the start of 48D0C's .sbss, which defines it
extern unkPanel_t   D_800D29E0[];

// the window list of func_80056510 (41554 owns the count, it reaches it through $gp), in the
// order of D_8012FA18, and the stack of windows under the active one (lists: owner open)
extern s16          D_800D2660;         /* windows in D_8012F978 */
extern unkWindow_t  *D_8012F978[];
extern s16          D_8012FA18[];
extern s16          D_800D2F60;         /* windows on D_801044F8 */
extern unkWindow_t  *D_801044F8[];

extern unkWindow_t  D_8012F738[];       /* the main menu's windows, 0x2C-byte stride (472B0,
                                           4F968); owner open */
extern UnkStruct_8012CC18 D_8012CC18;   // the text box (33EE8, 41554, 97C70, 9E058, 9EC7C); owner
                                        // open
extern unkPanel_t   D_800DFF40;         // a panel (97C70, 9E058, 9EC7C); owner open

//
// 41554.c
//
void func_800525DC( UnkStruct_8012CC18 *box, char *str, RECT *rect, s32 color );
void func_80052684( UnkStruct_8012CC18 *box );
void func_800540F4( char *str, s32 x, s32 y, s32 arg3, s32 arg4, s32 arg5 );
void func_8005529C( unkPanel_t *panel, s32 arg1, RECT *rect, s32 arg3 );  // arg1 unused
void func_8005530C( unkPanel_t *panel, RECT *rect, s32 arg2 );
void func_8005537C( unkPanel_t *panel );
s32  func_80055398( unkPanel_t *panel );        // 1 when the panel's state is 6
void func_800555A8( unkPanel_t *panel, u_long *ot, s32 arg2, s32 arg3 );
void func_80055998( UnkSprite_8012F4A8 *sprite, s32 arg1, s32 arg2 );
void func_800559A4( UnkSprite_8012F4A8 *sprite, s32 arg1, s32 arg2 );
void func_80055A04( UnkSprite_8012F4A8 *sprite, UnkPrims_800DC548 *prims, s16 *pos, s16 *tex );
void func_80056510( unkWindow_t *win, s32 (*fn)(), RECT *rect, s16 flags );
void func_8005715C( char *text, s32 arg1, s32 x, s32 y, s32 w, s32 h, s32 arg6 );
void func_80057208( void );
s32  func_80057238( void );
void func_80057310( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY );  // GetClut
void func_80057424( s32 x, s32 y );             // texture page at VRAM x, y (GetTPage)
void func_800574CC( s32 x, s32 y, s32 w, s32 h, s32 arg4 );
void func_80057704( s32 x, s32 y, s32 colour, s32 arg3, char *fmt, ... );
void func_80057A7C( s32 y );                    // the callee reads only y
void func_80057ADC( u_long *ot, unkPanel_t *panel );    // the OT and panel the draw helpers use
void func_80057D28( unkPanel_t *base, unkPanel_t *panels, RECT *rects, s32 arg3, s32 count );
void func_80057DEC( unkWindow_t *win, unkPanel_t *panels, s32 count );
void func_80057E68( unkWindow_t *win, unkPanel_t *panels, s32 count );

#endif /* MAIN_MENU_WINDOW_H */
