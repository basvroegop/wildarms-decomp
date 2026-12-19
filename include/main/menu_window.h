// menu_window.h -- the window system: panels, windows, menu sprites and the text box
//
// Owner: 41554, the unit that defines the panel, window, sprite, text and text box helpers
// declared at the end. Every menu unit (472B0, 48D0C, 4A38C, 4E220, 4F968, 515FC, 53710, 7EDCC,
// 827E4, 83188, 97C70, 9E058, 9EC7C) builds on these types.

#ifndef MAIN_MENU_WINDOW_H
#define MAIN_MENU_WINDOW_H

#include "common.h"
#include <stdarg.h>

// The panel states (invented names, R7): a panel opens through 1, 2 (fading in) to 3 and closes
// through 4, 5 (fading out) to 6. func_80055518 runs the handlers D_800C87D4 of states below 6;
// state 0 has no handler and a closed panel rests.
enum {
    PANEL_OPENING = 1,      // func_800553AC: start opening (at once with PANELF_INSTANT)
    PANEL_FADE_IN,          // func_800553F8: brightness up to 0x80
    PANEL_OPEN,             // func_8005546C
    PANEL_CLOSING,          // func_80055478: start closing (func_8005537C)
    PANEL_FADE_OUT,         // func_800554C4: brightness down to 0
    PANEL_CLOSED            // func_80055508; func_80055398 tests it
};

// Panel flags (invented names, R7; func_80055244, func_8005530C and func_800555A8 read them)
#define PANELF_NO_BODY      0x0001  // no frame sprites and no background
#define PANELF_NO_SHADOW    0x0002  // no shaded edges (with PANELF_NO_BODY: opens at once)
#define PANELF_BG_THIRD     0x0004  // no frame sprites; the background at a third
#define PANELF_INSTANT      0x0008  // opens and closes without fading
#define PANELF_START_OPEN   0x0010  // func_80055244 strips it: the panel does not start closed
#define PANELF_CLIP         0x0020  // limits drawing to the inside of the frame (a DR_AREA)
#define PANELF_BG_HALF      0x0040  // no frame sprites; the background at half
#define PANELF_STYLE_SHIFT  14      // bits 14-15: the frame style, D_800C87BC
#define PANELF_STYLE( n )   ( ( n ) << PANELF_STYLE_SHIFT )
#define PANELF_HIDDEN       ( PANELF_NO_BODY | PANELF_NO_SHADOW )   // nothing to fade
#define PANELF_BG_DIM       ( PANELF_BG_THIRD | PANELF_BG_HALF )

// A menu panel (0x18 bytes; invented name, R7): a framed box that fades in and out. Used by 33EE8,
// 41554, 472B0, 4F968, 515FC, 53710, 97C70, 9E058, 9EC7C; a window starts with one, and the 41554
// helpers step through arrays of them
typedef struct {
    s16     state;      // PANEL_OPENING..PANEL_CLOSED
    s16     flags;      // PANELF_*
    s16     unk_4;
    s16     bright;     // 0..0x80: func_80057260 copies it into a primitive's r, g, b
    RECT    rect;       // placement; func_80057F6C adds the window origin, func_80057D28
                        // offsets child rects by its x, y
    s32     unk_10;
    s32     unk_14;
} menuPanel_t;

// The window messages (invented names, R7): the index into a window's six-entry handler table
// (menuWindowHandler_t), which its dispatcher (menuWindow_t dispatch) runs
enum {
    WINMSG_SETUP,           // func_80056510: adds the window's panels (func_800584F8)
    WINMSG_OPEN,            // func_80058A98, on a WINR_OPEN result
    WINMSG_CLOSE,           // on WINR_CLOSE, WINR_CLOSE_STACK and WINR_EXIT
    WINMSG_UPDATE,          // the window with WINF_FOCUS: takes the pad, returns WINR_* bits
    WINMSG_DRAW,            // func_80056990: the contents, with the OT
    WINMSG_DRAW_PANELS      // func_80056990: the panels (func_8005852C)
};

// Window flags (menuWindow_t flags; invented names, R7). The bits below 0x10000 that the
// windows test (0x100, 0x200, 0x800, 0x1000, 0x8000) are options the opener passes on through
// its WINR_OPEN result, each window its own
#define WINF_SELECT_ALL     0x00000400  // the cursor spans the whole list and stays put
                                        // (func_80057FF0): a pick for the whole party
#define WINF_PAGE_SHIFT     24          // bits 24-27: a page the opener passes (func_8006062C)
#define WINF_HOVER          0x20000000  // under the mouse (func_800565FC)
#define WINF_FOCUS          0x40000000  // gets WINMSG_UPDATE (the pad)
#define WINF_SHOWN          0x80000000  // gets WINMSG_DRAW; cleared once its panel is closed

// The result bits of WINMSG_UPDATE (invented names, R7; func_80058A98 acts on them)
#define WINR_WINDOW_MASK    0x000000FF  // with WINR_OPEN: the window to open (D_8012F738)
#define WINR_BACK           0x00010000  // give the focus back to the window under it
#define WINR_CLOSE          0x00020000  // and close (WINMSG_CLOSE)
#define WINR_OPEN           0x00040000  // open window WINR_WINDOW_MASK on top, with focus
#define WINR_ACTION         0x00080000  // the menu acts on the choice (by menuWindow_t menu)
#define WINR_CLOSE_STACK    0x00100000  // close this window and every one under it
#define WINR_EXIT           0x00200000  // close the menu
#define WINR_PASS_MASK      0x0F008700  // the bits a WINR_OPEN result hands on as WINF_ flags

// A window message handler (the dispatchers of 472B0's D_800C8868 and of the menu units: message
// 0..5 indexes a six-entry handler table; invented name, R7). Unprototyped: each handler takes the
// leading arguments it uses of (window, arg, arg, panels, rects, panel count, arg6)
typedef void (*menuWindowHandler_t)();

// A menu window (invented name, R7): a panel with a message dispatcher, a mode and a cursor (used
// by 472B0, 48D0C, 4A38C, 4E220, 4F968, 515FC, 53710, 7EDCC, 827E4, 83188, 97C70)
typedef struct menuWindow_s {
    menuPanel_t panel;
    s32         (*dispatch)();  // message dispatcher (WINMSG_*). Unprototyped: func_80056510 and
                                // func_80058A98 call it with (msg, win) and use the result of
                                // WINMSG_UPDATE; the drawing callers also pass the OT
    u32         flags;      // WINF_*. One word, not a bitfield: 48D0C and 4A38C test it with
                            // word masks, and GCC reads the page ( >> 24 & 0xF ) with the same lbu
    u16         mode;       // the window's own state (100, 101, ... or 900, ...; 4F968: the
                            // page); always read unsigned
    s16         top;        // first visible row
    s16         cursor[2];  // [0] the cursor, [1] the second cursor (the first pick of a swap);
                            // func_80057FF0 moves the one its idx names
    u8          menu;       // the menu the window belongs to: menuSprite_t kind of the icon that
                            // opened it, handed on to the windows it opens (func_80058A98)
} menuWindow_t;

// A window descriptor (0x10 bytes; invented name, R7): 472B0's D_800C885C, one per D_8012F738
// window; 7EDCC's D_800CA3A8
typedef struct {
    RECT    rect;               // the window's placement (func_80055204 copies it)
    u16     flags;              // its panel's PANELF_*; func_80058610 adds PANELF_INSTANT
    s16     unk_A;
    s32     (*dispatch)();      // the window's message dispatcher (menuWindow_t dispatch)
} menuWindowDesc_t;

// A menu icon descriptor (0x12 bytes; invented name, R7): 472B0's D_800C87F0, one per D_8012F4A8
// icon; 7EDCC's D_800CA2F4
typedef struct {
    s16     pos[4];             // x, y (func_80055A04 reads pos[0], pos[1])
    s16     tex[4];             // u, v, then the CLUT's x, y (func_80055A04)
    u8      menu;               // menuSprite_t menu
    u8      help;               // menuSprite_t help
} menuIconDesc_t;

// Menu sprite flags (menuSprite_t flags; invented names, R7: func_80055D04, func_80056068)
#define SPRF_SHOWN          0x0001  // drawn, and the mouse can hit it (func_80055BA4)
#define SPRF_NO_ICON        0x0002  // the icon is not drawn (its shadow still is)
#define SPRF_SEMI           0x0004  // the icon is semi-transparent
#define SPRF_SHADOW         0x0008  // a drop shadow, a layer deeper unless SPRF_HOVER
#define SPRF_GROW_H         0x0800  // the height steps toward 16
#define SPRF_GROW_W         0x1000  // the width steps toward 16
#define SPRF_FADE           0x2000  // the brightness steps toward bright[1]
#define SPRF_RAISE          0x4000  // moves to the front of the sprite order once
#define SPRF_HOVER          0x8000  // under the mouse (func_80055BA4); kept at the front

// One frame buffer's primitives of a menu sprite (0x4C bytes; invented name, R7): func_80055A04
// sets them up, func_80056068 draws them
typedef struct {
    DR_MODE     shadowMode;     // the shadow's draw mode
    POLY_FT4    icon;           // the icon (texture page 896, 256)
    POLY_F4     shadow;         // semi-transparent, grey 0x20, 3 right and 2 down of the icon
} menuSpriteFrame_t;

// A menu sprite's primitives in both frame buffers (0x98 bytes; invented name, R7): 472B0's
// D_800DC548, 7EDCC's D_800DCCE8
typedef struct {
    menuSpriteFrame_t   frame[2];
} menuSpritePrims_t;

// A menu sprite (0x1C bytes; invented name, R7), set up by func_80055A04: 472B0's D_8012F4A8,
// the six icons of the main menu that func_80058A98 cycles through; 7EDCC's D_8012F390
typedef struct {
    s16     x;                  // x, y: func_8005597C stores them relative to D_800D2CB0,
    s16     y;                  // D_800D2CB8
    s16     w;                  // size (func_80055998; 16, 16 by default)
    s16     h;
    menuSpriteFrame_t *prims[2];    // per frame buffer
    u16     flags;              // SPRF_*
    u8      unk_12[0x2];
    u8      menu;               // 1..8: the menu the icon opens (func_80058A98 picks its window)
    u8      help;               // its help text, an index into D_80011B74
    u8      bright[2];          // brightness and its target (func_800559A4), 0x80 by default
    u8      u;                  // texture u, v (func_80055970)
    u8      v;
    u8      unk_1A[0x2];
} menuSprite_t;

// The primitives of one cursor box (0x9C bytes; invented name, R7): func_800574CC draws it,
// func_80056C38 sets it up
typedef struct {
    LINE_F3     lines[4];       // the border lines: [0], [1] inset, [2], [3] raised
    SPRT        sprt;           // the inset cursor's texture
    DR_MODE     sprtMode;
    TILE        box;            // the raised cursor's background, grey 0x2F
    DR_MODE     boxMode;
} menuCursorPrims_t;

// The primitives of one panel in one frame buffer (0x1F0 bytes; invented name, R7), set up by
// func_80054AA8, placed by func_80054CD8 and drawn by func_800555A8
typedef struct {
    DR_AREA     area;           // inside the frame; added first with PANELF_CLIP
    SPRT        frame[9];       // the frame: corners, edges and middle
    DR_MODE     frameTw[9];     // their texture windows
    POLY_G4     edges[4];       // gradient edges, each with two black corners
    TILE        bg;             // semi-transparent
    DR_MODE     styleMode;      // the frame style's texture page
    DR_MODE     bgMode;
    DR_MODE     edgeMode;
} menuPanelPrims_t;

// A panel frame style (6 bytes; invented name, R7): 41554's D_800C87BC, by PANELF_STYLE
typedef struct {
    s16     tpage;              // texture page
    u16     clut;
    u8      twX;                // texture window offset x, y
    u8      twY;
} menuPanelStyle_t;

// One glyph sprite of a text line and its texture page (0x20 bytes; invented name, R7)
typedef struct {
    SPRT        sprt;
    DR_MODE     mode;
} menuGlyphPrim_t;

// One line of a text box (0x14 bytes; invented name, R7)
typedef struct {
    char            *text;      // the text (func_80052458)
    s16             pos;        // offset into text, advanced by each glyph's step (func_800526D0)
    s16             glyphs;     // glyphs so far
    s16             unk_8;
    s16             unk_A;
    menuGlyphPrim_t *prims[2];  // per frame buffer (func_800524C8)
} menuTextLine_t;

// the line's text at its current position (invented name, R7: func_80052814 reads the control
// code arguments through it, re-read after every store, as a macro use is)
#define TEXT_POS( line )    ( ( line )->text + ( line )->pos )

// The typing speed of the text box (code 21 of func_80052814; invented names, R7). One object:
// 41554 reaches count absolutely (a common's sym+4, AGENTS.md section 2, aspsx 2.6x), and
// stores to rate are ordered like struct stores
typedef struct {
    s32     rate;           // frames per character
    s32     count;          // frames since the last character (func_80053358)
} menuTextDelay_t;

// The text box (invented name, R7), driven by func_800525DC / func_80052684 (used by 33EE8,
// 41554, 97C70, 9E058, 9EC7C)
typedef struct {
    RECT            glyphRect;  // the VRAM rectangle of the next glyph (func_800526D0)
    menuPanel_t     panel;
    menuPanel_t     unk_20;
    menuTextLine_t  lines[5];
    s16             open;       // 1 while open (func_800525DC)
    s16             unk_9E;     // 1 and 4 tested by func_800AE974
    s16             color;      // text colour; 0x80 picks the 16-line font (func_80052210)
    s16             lineCount;  // lines, at most 5
    s16             unk_A4;
    s16             unk_A6;
    s16             unk_A8;
    s16             unk_AA;
    s16             unk_AC;
    s16             unk_AE;
    s16             unk_B0;
    s16             unk_B2;
    s16             unk_B4;
    s16             unk_B6;
    s16             unk_B8;
} menuTextBox_t;

// the empty panel list passed by the windows without panels (used by 4A38C, 4E220, 4F968,
// 515FC, 546B4): a zero-length list at the address of the .sbss variable D_800D29E0 (546B4.h)
extern menuPanel_t  D_800D29E0_panels[];

// the window list of func_80056510 (41554 owns the count, it reaches it through $gp), in the
// order of D_8012FA18, and the stack of windows under the active one (lists: owner open)
extern s16          D_800D2660;         /* windows in D_8012F978 */
extern menuWindow_t *D_8012F978[];
extern s16          D_8012FA18[];
extern s16          D_800D2F60;         /* windows on D_801044F8 */
extern menuWindow_t *D_801044F8[];

extern menuWindow_t D_8012F738[];       /* the main menu's windows, 0x2C-byte stride (472B0,
                                           4F968); owner open */
extern menuTextBox_t D_8012CC18;        // the text box (33EE8, 41554, 97C70, 9E058, 9EC7C); owner
                                        // open
extern menuPanel_t  D_800DFF40;         // a panel (97C70, 9E058, 9EC7C); owner open

//
// 41554.c
//

// 41554 .sdata
extern s32          D_800D2644;
extern s32          D_800D2648;
extern s32          D_800D264C;
extern u8           D_800D2655;         /* the font of D_8001F110 (func_80054A38) */
extern s32          D_800D2658;         /* panels in D_8012CF20 */
extern s32          D_800D265C;         /* sprites in D_8012F2C0 */
extern s32          D_800D2664;
extern s32          D_800D2668;
extern s32          D_800D266C;
extern s32          D_800D2670;
extern s32          D_800D2674;
extern s32          D_800D2678;

// 41554 .data: the frame sprites' texture windows (func_800555A8) and the frame styles
extern RECT             D_800C872C[9];
extern RECT             D_800C8774[9];  /* the frame sprites' places and sizes on a panel: a negative
                                           value counts from the far edge (func_80054CD8) */
extern menuPanelStyle_t  D_800C87BC[4];

// 41554 .data: the panel state handlers, by state (func_80055518 runs states below 6; 0 is
// unused)
extern void         (*D_800C87D4[7])( menuPanel_t *panel );

// 41554 .sbss: the OT and panel the draw helpers use (func_80057ADC)
extern u_long       *D_800D29D8;
extern menuPanel_t   *D_800D29DC;

// .sbss commons 41554 reaches through $gp (owners open)
extern s32          D_800D2D64;
extern s32          D_800D2CB0;         /* sprite origin x, y (func_8005597C) */
extern s32          D_800D2CB8;
extern s32          D_800D2CF0;         /* window origin x, y (func_800565D0) */
extern s32          D_800D2CFC;

// 41554 .bss: the panel records (12 per frame buffer), then the primitive pools, one half per
// frame buffer (func_80056C38 sets them up, func_8005708C rewinds the cursors below to the
// current half)
extern menuPanelPrims_t  D_800D30B0[2][12];
extern SPRT             D_800D5F30[2][500];
extern SPRT             D_800DAD50[2][100];
extern SPRT             D_800DBCF0[2][1];
extern DR_MODE          D_800DBD18[2][30];
extern menuCursorPrims_t  D_800DBFE8[2][4];
extern SPRT             D_800DC4C8[2][2];
extern DR_MODE          D_800DC518[2][2];

// the pool cursors: .sbss commons 41554 reaches through $gp (owners open)
extern SPRT             *D_800D2DB4;
extern SPRT             *D_800D2DA4;
extern DR_MODE          *D_800D2D84;
extern menuCursorPrims_t  *D_800D2DAC;
extern SPRT             *D_800D2DBC;
extern DR_MODE          *D_800D2DC8;

// the glyph layout in VRAM (func_80052210) and the text state: .sbss commons 41554 reaches
// through $gp (owners open)
extern s16          D_800D2EE2;         /* VRAM x, y of the first line */
extern s16          D_800D2EE4;
extern s16          D_800D2F82;         /* glyph height: 16 or 12 */
extern s16          D_800D2EC6;         /* VRAM x, y step per line */
extern s16          D_800D2ED8;
extern s16          D_800D2F94;         /* glyph width */
extern s16          D_800D2F98;
extern menuTextDelay_t D_800D2E38;
extern s32          D_800D2E44;

// read only by 41554 so far (owners open: commons and bss without an owner)
extern u_long           D_800D2F04;         /* the stack pointer func_80056990 saves (absolute) */
extern DR_MODE          D_80134BC0[2];      /* the sprites' texture window, per frame buffer */
extern menuGlyphPrim_t    D_800DFD00[];       /* the text box's glyph sprites, 2 per line */
extern u_long           D_800DFF58[];       /* glyph buffers (func_80052288 clears them) */
extern u_long           D_800DFE98[];       /* the glyph's shadow (func_800546A4) */
extern menuPanel_t       D_80117A18;         /* the play time and money panel (func_80053598); also the text box's panel (33EE8) */
extern s32              D_8010E154;         /* func_80053598 shows the money panel while set */
extern char             *D_801064E8[20];   /* func_80052814's return stack of strings */
extern u8               *D_8010EB10[4];     /* func_800542C0's return stack of strings */
extern char             D_8012F310[0x30];   /* func_800542C0's number text */
extern menuTextBox_t *D_8012CB50[];    /* the text box list (func_800524C8) */
extern char             D_8012D2B0[];       /* func_80057704's text buffer */
extern menuPanel_t           *D_8012CF20[];  /* the panel list (func_8005529C) */
extern menuSprite_t   *D_8012F2C0[];  /* the sprite list (func_80055A04) */
extern s32                  D_8012F340[];   /* the sprite list's indices */

void func_80052174( void );
void func_80052210( s32 color );
void func_80052288( menuTextBox_t *box, s32 first, s32 last );
void func_80052458( menuTextBox_t *box, char *str, s32 color, s32 lines );
void func_800524C8( menuTextBox_t *box, menuGlyphPrim_t *prims, s32 color, s32 lines );
void func_800525DC( menuTextBox_t *box, char *str, RECT *rect, s32 color );
void func_80052684( menuTextBox_t *box );
void func_800526B0( menuTextBox_t *box );
s32  func_800526D0( menuTextBox_t *box, menuTextLine_t *line, u16 c, s32 col, s32 step );
s32  func_80052814( menuTextBox_t *box, menuTextLine_t *line, u16 code, s32 col );
void func_80053358( void );
s32  func_8005403C( s32 flags );
s32  func_800540F4( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags );
s32  func_800542C0( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags );
u_long *func_800546A4( u16 c, u_long *buf, s16 color );
s32  func_80054950( u8 *str, s32 *len, u16 *code );
u8   *func_80054A38( u16 c );
void func_80054A9C( void );
void func_80054AA8( void );
void func_80054CD8( menuPanelPrims_t *rec, RECT *rect, s32 buf );
void func_80055204( menuPanel_t *panel, RECT *rect );
void func_80055234( menuPanel_t *panel, s16 bright );
void func_8005523C( void );
void func_80055244( menuPanel_t *panel, RECT *rect, s32 flags );
void func_8005529C( menuPanel_t *panel, s32 arg1, RECT *rect, s32 flags );  // arg1 unused
void func_800552DC( menuPanel_t *panel, RECT *rect, s32 flags );
void func_8005530C( menuPanel_t *panel, RECT *rect, s32 flags );
void func_8005537C( menuPanel_t *panel );
s32  func_80055398( menuPanel_t *panel );        // 1 when the panel's state is 6
void func_800553AC( menuPanel_t *panel );
void func_800553F8( menuPanel_t *panel );
void func_8005546C( menuPanel_t *panel );
void func_80055478( menuPanel_t *panel );
void func_800554C4( menuPanel_t *panel );
void func_80055508( menuPanel_t *panel );
void func_80055518( void );
void func_800555A8( menuPanel_t *panel, u_long *ot, s32 buf, s32 depth );
void func_80055944( void );
menuSprite_t *func_80055958( s32 i );
void func_80055970( menuSprite_t *sprite, s32 u, s32 v );
void func_8005597C( menuSprite_t *sprite, s32 x, s32 y );
void func_80055998( menuSprite_t *sprite, s32 w, s32 h );
void func_800559A4( menuSprite_t *sprite, s32 bright, s32 idx );
void func_800559B0( menuSprite_t *sprite, s32 on );
void func_80055A04( menuSprite_t *sprite, menuSpritePrims_t *prims, s16 *pos, s16 *tex );
void func_80055B7C( s32 i );
s32  func_80055BA4( s32 x, s32 y );
void func_80055D04( void );
void func_80056068( u_long *ot, s32 buf );
void func_80056500( void );
#ifndef FUNC_80056510_UNPROTOTYPED    // 41554 defines it with an int flags (see there)
s32  func_80056510( menuWindow_t *win, s32 (*fn)(), RECT *rect, s16 flags );
#endif
void func_800565A8( s32 i );
void func_800565D0( s32 i, s32 x, s32 y );
s32  func_800565FC( s32 x, s32 y );
void func_80056808( void );
void func_80056990( u_long *ot, s32 arg1 );
s32  func_80056B0C( s32 x0, s32 y0, s32 x1, s32 y1 );
s32  func_80056BE0( void );
s32  func_80056C0C( void );
void func_80056C38( void );
void func_8005708C( void );
void func_8005715C( char *text, s32 show, s32 x, s32 y, s32 w, s32 h, s32 flags );
void func_80057208( void );
s32  func_80057238( void );
SPRT *func_80057260( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY, SPRT *sprt );
void func_80057310( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY );  // GetClut
void func_80057394( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY );
void func_80057424( s32 x, s32 y );             // texture page at VRAM x, y (GetTPage)
void func_800574CC( s32 x, s32 y, s32 w, s32 h, s32 flags );
void func_80057704( s32 x, s32 y, s32 colour, s32 digits, char *fmt, ... );
void func_80057A7C( s32 y );                    // the callee reads only y
void func_80057ADC( u_long *ot, menuPanel_t *panel );    // the OT and panel the draw helpers use
void func_80057AEC( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY );
void func_80057BDC( s32 x, s32 y );
void func_80057C90( u_long *ot, s32 arg1 );
void func_80057D28( menuPanel_t *base, menuPanel_t *panels, RECT *rects, s32 flags, s32 count );
void func_80057DEC( menuWindow_t *win, menuPanel_t *panels, s32 count );
void func_80057E68( menuWindow_t *win, menuPanel_t *panels, s32 count );

#endif /* MAIN_MENU_WINDOW_H */
