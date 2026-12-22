// menu_window.h -- the window system: panels, windows, menu sprites and the text box
//
// Owners: menu_text, menu_panel, menu_sprite, menu_window and menu_prim, the units that define the
// text box, panel, sprite, window and draw helpers declared at the end (one unit, menu_window,
// until lane 140). Every menu unit (menu_main, menu_party, menu_item, menu_skill, menu_equip,
// menu_status, menu_optionpage, menu_tools, sys_print, btl_menu, btl_partywin, btl_memberwin,
// menu_shop, menu_controller, menu_map, menu_saver) builds on these types.

#ifndef MAIN_MENU_WINDOW_H
#define MAIN_MENU_WINDOW_H

#include "common.h"
#include <stdarg.h>

// The panel states (invented names, R7): a panel opens through 1, 2 (fading in) to 3 and closes
// through 4, 5 (fading out) to 6. Menu_StepPanels runs the handlers panelStateHandlers of states
// below 6; state 0 has no handler and a closed panel rests.
enum {
    PANEL_OPENING = 1,      // Menu_PanelOpening: start opening (at once with PANELF_INSTANT)
    PANEL_FADE_IN,          // Menu_PanelFadeIn: brightness up to 0x80
    PANEL_OPEN,             // Menu_PanelOpen
    PANEL_CLOSING,          // Menu_PanelClosing: start closing (Menu_ClosePanel)
    PANEL_FADE_OUT,         // Menu_PanelFadeOut: brightness down to 0
    PANEL_CLOSED            // Menu_PanelClosed; Menu_IsPanelClosed tests it
};

// Panel flags (invented names, R7; Menu_SetupPanel, Menu_OpenPanel and Menu_DrawPanel read them)
#define PANELF_NO_BODY      0x0001  // no frame sprites and no background
#define PANELF_NO_SHADOW    0x0002  // no shaded edges (with PANELF_NO_BODY: opens at once)
#define PANELF_BG_THIRD     0x0004  // no frame sprites; the background at a third
#define PANELF_INSTANT      0x0008  // opens and closes without fading
#define PANELF_START_OPEN   0x0010  // Menu_SetupPanel strips it: the panel does not start closed
#define PANELF_CLIP         0x0020  // limits drawing to the inside of the frame (a DR_AREA)
#define PANELF_BG_HALF      0x0040  // no frame sprites; the background at half
#define PANELF_STYLE_SHIFT  14      // bits 14-15: the frame style, panelStyles
#define PANELF_STYLE( n )   ( ( n ) << PANELF_STYLE_SHIFT )
#define PANELF_HIDDEN       ( PANELF_NO_BODY | PANELF_NO_SHADOW )   // nothing to fade
#define PANELF_BG_DIM       ( PANELF_BG_THIRD | PANELF_BG_HALF )

// A menu panel (0x18 bytes; invented name, R7): a framed box that fades in and out. Used by
// menu_panel and every menu unit; a window starts with one, and the helpers Menu_AddPanels,
// Menu_OpenWindow and Menu_CloseWindow step through arrays of them
typedef struct {
    s16     state;      // PANEL_OPENING..PANEL_CLOSED
    s16     flags;      // PANELF_*
    s16     unk_4;
    s16     bright;     // 0..0x80: Menu_SetSprt copies it into a primitive's r, g, b
    RECT    rect;       // placement; Menu_PlacePanels adds the window origin, Menu_AddPanels
                        // offsets child rects by its x, y
    s32     unk_10;
    s32     unk_14;
} menuPanel_t;

// The window messages (invented names, R7): the index into a window's six-entry handler table
// (menuWindowHandler_t), which its dispatcher (menuWindow_t dispatch) runs
enum {
    WINMSG_SETUP,           // Menu_AddWindow: adds the window's panels (Menu_WinSetup)
    WINMSG_OPEN,            // Menu_RunMainMenu, on a WINR_OPEN result
    WINMSG_CLOSE,           // on WINR_CLOSE, WINR_CLOSE_STACK and WINR_EXIT
    WINMSG_UPDATE,          // the window with WINF_FOCUS: takes the pad, returns WINR_* bits
    WINMSG_DRAW,            // Menu_DrawWindows: the contents, with the OT
    WINMSG_DRAW_PANELS      // Menu_DrawWindows: the panels (Menu_WinDrawPanels)
};

// Window flags (menuWindow_t flags; invented names, R7). The bits below 0x10000 that the
// windows test (0x100, 0x200, 0x800, 0x1000, 0x8000) are options the opener passes on through
// its WINR_OPEN result, each window its own
#define WINF_SELECT_ALL     0x00000400  // the cursor spans the whole list and stays put
                                        // (Menu_MoveCursor): a pick for the whole party
#define WINF_PAGE_SHIFT     24          // bits 24-27: a page the opener passes (Menu_OptionPageOpen)
#define WINF_HOVER          0x20000000  // under the mouse (Menu_HitWindow)
#define WINF_FOCUS          0x40000000  // gets WINMSG_UPDATE (the pad)
#define WINF_SHOWN          0x80000000  // gets WINMSG_DRAW; cleared once its panel is closed

// The result bits of WINMSG_UPDATE (invented names, R7; Menu_RunMainMenu acts on them)
#define WINR_WINDOW_MASK    0x000000FF  // with WINR_OPEN: the window to open (mainMenuWindows)
#define WINR_BACK           0x00010000  // give the focus back to the window under it
#define WINR_CLOSE          0x00020000  // and close (WINMSG_CLOSE)
#define WINR_OPEN           0x00040000  // open window WINR_WINDOW_MASK on top, with focus
#define WINR_ACTION         0x00080000  // the menu acts on the choice (by menuWindow_t menu)
#define WINR_CLOSE_STACK    0x00100000  // close this window and every one under it
#define WINR_EXIT           0x00200000  // close the menu
#define WINR_PASS_MASK      0x0F008700  // the bits a WINR_OPEN result hands on as WINF_ flags

// A window message handler (the dispatchers of menu_main's D_800C8868 and of the menu units:
// message 0..5 indexes a six-entry handler table; invented name, R7). Unprototyped: each handler
// takes the leading arguments it uses of (window, arg, arg, panels, rects, panel count, arg6)
typedef void (*menuWindowHandler_t)();

// The menus of the field menu's six icons (menuSprite_t menu, handed on as menuWindow_t menu).
// Named after the icon captions menuCaptions ("Item: Use item", "Skill: Use innate skill", "Equip:
// Equip weapons and armor", "Auto Battle: Form battle plans", "Status: Display status", "Options:
// Adjust options"), by the menu each icon of mainMenuIcons opens. The value is also the index of
// the menu's window in mainMenuWindows: Item and Options open theirs directly, the others through
// the party window MAINWIN_PARTY (Menu_PartyWinUpdate returns WINR_OPEN | menu). The windows the
// menus open further are MAINWIN_* (menu_main.h)
enum {
    MENU_ITEM = 1,
    MENU_SKILL = 3,
    MENU_EQUIP,
    MENU_AUTO_BATTLE = 6,
    MENU_STATUS,
    MENU_OPTIONS
};

// The battle rings' other menus (menuIconDesc_t menu of btl_menu's battleMenuIcons; invented names,
// R7, after btlCmdCaptions: "Fight", "Unit: Change unit formation.", "Force", "Attack", "Defend",
// "Run"). Item, Skill, Equip and Auto Battle use the values above; a menu below 50 is also the
// index of its window in battleMenuWindows
enum {
    MENU_UNIT = 9,          // the unit formation window (btl_memberwin)
    MENU_FORCE,             // the Force window (btl_forcewin)
    MENU_FIGHT = 50,        // the first ring: on to the second
    MENU_ATTACK = 60,
    MENU_DEFEND,
    MENU_RUN = 99
};

// A menu window (invented name, R7): a panel with a message dispatcher, a mode and a cursor (used
// by menu_main, menu_party, menu_item, menu_skill, menu_equip, menu_status, menu_optionpage,
// menu_tools, sys_print, btl_menu, btl_partywin, btl_memberwin, menu_shop)
typedef struct menuWindow_s {
    menuPanel_t panel;
    s32         (*dispatch)();  // message dispatcher (WINMSG_*). Unprototyped: Menu_AddWindow and
                                // Menu_RunMainMenu call it with (msg, win) and use the result of
                                // WINMSG_UPDATE; the drawing callers also pass the OT
    u32         flags;      // WINF_*. One word, not a bitfield: menu_party and menu_skill test it
                            // with word masks, and GCC reads the page ( >> 24 & 0xF ) with the same
                            // lbu
    u16         mode;       // the window's own state (100, 101, ... or 900, ...; menu_optionpage:
                            // the page); always read unsigned
    s16         top;        // first visible row
    s16         cursor[2];  // [0] the cursor, [1] the second cursor (the first pick of a swap);
                            // Menu_MoveCursor moves the one its idx names
    u8          menu;       // the menu the window belongs to: menuSprite_t kind of the icon that
                            // opened it, handed on to the windows it opens (Menu_RunMainMenu)
} menuWindow_t;

// A window descriptor (0x10 bytes; invented name, R7): menu_main's mainMenuWindowDescs, one per
// mainMenuWindows window; btl_menu's battleMenuWindowDescs
typedef struct {
    RECT    rect;               // the window's placement (Menu_SetPanelRect copies it)
    u16     flags;              // its panel's PANELF_*; Menu_InitMainMenu adds PANELF_INSTANT
    s16     unk_A;
    s32     (*dispatch)();      // the window's message dispatcher (menuWindow_t dispatch)
} menuWindowDesc_t;

// A menu icon descriptor (0x12 bytes; invented name, R7): menu_main's mainMenuIcons, one per
// mainMenuSprites icon; btl_menu's battleMenuIcons
typedef struct {
    s16     pos[4];             // x, y (Menu_AddSprite reads pos[0], pos[1])
    s16     tex[4];             // u, v, then the CLUT's x, y (Menu_AddSprite)
    u8      menu;               // menuSprite_t menu
    u8      help;               // menuSprite_t help
} menuIconDesc_t;

// Menu sprite flags (menuSprite_t flags; invented names, R7: Menu_StepSprites, Menu_DrawSprites)
#define SPRF_SHOWN          0x0001  // drawn, and the mouse can hit it (Menu_HitSprite)
#define SPRF_NO_ICON        0x0002  // the icon is not drawn (its shadow still is)
#define SPRF_SEMI           0x0004  // the icon is semi-transparent
#define SPRF_SHADOW         0x0008  // a drop shadow, a layer deeper unless SPRF_HOVER
#define SPRF_GROW_H         0x0800  // the height steps toward 16
#define SPRF_GROW_W         0x1000  // the width steps toward 16
#define SPRF_FADE           0x2000  // the brightness steps toward bright[1]
#define SPRF_RAISE          0x4000  // moves to the front of the sprite order once
#define SPRF_HOVER          0x8000  // under the mouse (Menu_HitSprite); kept at the front

// One frame buffer's primitives of a menu sprite (0x4C bytes; invented name, R7): Menu_AddSprite
// sets them up, Menu_DrawSprites draws them
typedef struct {
    DR_MODE     shadowMode;     // the shadow's draw mode
    POLY_FT4    icon;           // the icon (texture page 896, 256)
    POLY_F4     shadow;         // semi-transparent, grey 0x20, 3 right and 2 down of the icon
} menuSpriteFrame_t;

// A menu sprite's primitives in both frame buffers (0x98 bytes; invented name, R7): menu_main's
// mainMenuSpritePrims, btl_menu's battleMenuSpritePrims
typedef struct {
    menuSpriteFrame_t   frame[2];
} menuSpritePrims_t;

// A menu sprite (0x1C bytes; invented name, R7), set up by Menu_AddSprite: menu_main's
// mainMenuSprites, the six icons of the main menu that Menu_RunMainMenu cycles through; btl_menu's
// battleMenuSprites
typedef struct {
    s16     x;                  // x, y: Menu_SetSpritePos stores them relative to spriteX,
    s16     y;                  // spriteY
    s16     w;                  // size (Menu_SetSpriteSize; 16, 16 by default)
    s16     h;
    menuSpriteFrame_t *prims[2];    // per frame buffer
    u16     flags;              // SPRF_*
    u8      unk_12[0x2];
    u8      menu;               // 1..8: the menu the icon opens (Menu_RunMainMenu picks its window)
    u8      help;               // its help text, an index into menuCaptions
    u8      bright[2];          // brightness and its target (Menu_SetSpriteBright), 0x80 by default
    u8      u;                  // texture u, v (Menu_SetSpriteUV)
    u8      v;
    u8      unk_1A[0x2];
} menuSprite_t;

// The primitives of one cursor box (0x9C bytes; invented name, R7): Menu_DrawCursor draws it,
// Menu_InitPrimPools sets it up
typedef struct {
    LINE_F3     lines[4];       // the border lines: [0], [1] inset, [2], [3] raised
    SPRT        sprt;           // the inset cursor's texture
    DR_MODE     sprtMode;
    TILE        box;            // the raised cursor's background, grey 0x2F
    DR_MODE     boxMode;
} menuCursorPrims_t;

// The primitives of one panel in one frame buffer (0x1F0 bytes; invented name, R7), set up by
// Menu_InitPanelPrims, placed by Menu_PlacePanelPrims and drawn by Menu_DrawPanel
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

// A panel frame style (6 bytes; invented name, R7): menu_panel's panelStyles, by PANELF_STYLE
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
    char            *text;      // the text (Menu_StartText)
    s16             pos;        // offset into text, advanced by each glyph's step (Menu_LoadGlyph)
    s16             glyphs;     // glyphs so far
    s16             endW;       // 0 while the line is being typed, then 1 + its width in pixels
    s16             unk_A;
    menuGlyphPrim_t *prims[2];  // per frame buffer (Menu_SetupTextBox)
} menuTextLine_t;

// the line's text at its current position (invented name, R7: Menu_RunTextCode reads the control
// code arguments through it, re-read after every store, as a macro use is)
#define TEXT_POS( line )    ( ( line )->text + ( line )->pos )

// The typing speed of the text box (code 21 of Menu_RunTextCode; invented names, R7). One object:
// menu_text reaches count absolutely (a common's sym+4, AGENTS.md section 2, aspsx 2.6x), and
// stores to rate are ordered like struct stores
typedef struct {
    s32     rate;           // frames per character
    s32     count;          // frames since the last character (Menu_TypeText)
} menuTextDelay_t;

// menuTextBox_t state (invented names, R7): a choice is answered in fld_script's Fld_ScrText
#define TEXTBOX_TYPING      0
#define TEXTBOX_ENDED       1   // all of the text is there; it waits for a button
#define TEXTBOX_ASK_FIRST   2   // the two answers follow, the cursor on the first
#define TEXTBOX_ASK_SECOND  3   // or on the second
#define TEXTBOX_DONE        4   // read, or answered (Menu_EndText)

// The text box (invented names, R7), driven by Menu_OpenTextBox / Menu_CloseTextBox (used by
// fld_script, menu_text, menu_shop, ut0's card_files)
typedef struct {
    RECT            glyphRect;  // the VRAM rectangle of the next glyph (Menu_LoadGlyph)
    menuPanel_t     panel;
    menuPanel_t     choicePanel; // the two answers (Fld_ScrText)
    menuTextLine_t  lines[5];
    s16             open;       // 1 while open (Menu_OpenTextBox)
    s16             state;      // TEXTBOX_*
    s16             color;      // text colour; 0x80 picks the 16-line font (Menu_SetGlyphLayout)
    s16             lineCount;  // lines, at most 5
    s16             lastLine;   // the last line started, counted from the top of the text
    s16             scrolled;   // the lines that scrolled out as new ones came
    s16             skipLines;  // Menu_TypeText passes over this many lines (only ever 0)
    s16             scrollY;    // how far the lines have scrolled, up to textLineH
    s16             iconW;      // the room for the icon: 14 or 18, 0 without one; negative once
                                // the text is done
    s16             icon;       // an item id; + 0x100 a spell, + 0x200 a tool (codes 8, 9, 11)
    s16             choice;     // the answer under the cursor, 1 or 2; 0 before, 3 and 4 as the
                                // panel closes (Fld_ScrText)
    s16             choiceW;    // the width of the answers' cursor
    s16             prompt;     // 1 waits for a button, 2 the text has ended
    s16             promptTime; // frames, for the prompt's blinking
    s16             dropped;    // the lines scrolled out without a new one (code 15)
} menuTextBox_t;

// the empty panel list passed by the windows without panels (used by menu_item, menu_status,
// menu_optionpage, menu_tools; invented name, R7): a zero-length list at the address of the .sbss
// variable wipeMode (fld_encounter.h)
extern menuPanel_t  noPanels[];

// the window list of Menu_AddWindow (menu_window owns the count, it reaches it through $gp), in the
// order of windowOrder, and the stack of windows under the active one (lists: owner open)
extern s16          windowCount;        /* windows in windowList */
extern menuWindow_t *windowList[];
extern s16          windowOrder[];
extern s16          windowStackDepth;   /* windows on windowStack */
extern menuWindow_t *windowStack[];

extern menuWindow_t mainMenuWindows[];  /* the main menu's windows, 0x2C-byte stride (menu_main,
                                           menu_optionpage); owner open */
extern menuTextBox_t textBox;           // the text box (fld_script, menu_text, menu_shop);
                                        // owner open
extern menuPanel_t  screenPanel;        // a panel of the menu screens (menu_shop: the Crest Graphs
                                        // left; menu_controller, menu_map, menu_saver: the
                                        // screen's own);
                                        // owner open

//
// menu_text.c
//

// .sdata
extern s32          textBoxCount;       /* boxes in textBoxList */
extern s32          textReturnDepth;    /* strings on textReturns */
extern s32          loadReturnDepth;    /* strings on loadReturns */
extern u8           fontIndex;          /* the font of fontGlyphs (Menu_GetGlyph) */

// the glyph layout in VRAM (Menu_SetGlyphLayout) and the text state: .sbss commons menu_text
// reaches through $gp
extern s16              glyphVramX;         /* VRAM x, y of the first line */
extern s16              glyphVramY;
extern s16              glyphH;             /* glyph height: 16 or 12 */
extern s16              glyphStepX;         /* VRAM x, y step per line */
extern s16              glyphStepY;
extern s16              glyphW;             /* glyph width */
extern s16              textLineH;          /* line height of the text box: 16 */
extern menuTextDelay_t  typeSpeed;
extern s32              textWait;           /* frames left of a wait (code 22) */

// read only by menu_text so far (owners open: commons and bss without an owner)
extern menuGlyphPrim_t  textBoxPrims[];     /* the text box's glyph sprites, 2 per line */
extern u_long           glyphBuf[];         /* glyph buffers (Menu_ResetGlyphs clears them) */
extern u_long           glyphShadow[];      /* the glyph's shadow (Menu_RenderGlyph) */
extern menuPanel_t      infoPanel;          /* the play time and money panel (Menu_DrawTextBoxes);
                                               also the text box's panel (fld_script) */
extern s32              showGella;          /* script variable 103: the text box shows the money
                                               panel too (Menu_DrawTextBoxes; invented, R7) */
extern char             *textReturns[20];   /* Menu_RunTextCode's return stack of strings */
extern u8               *loadReturns[4];    /* Menu_LoadText's return stack of strings */
extern char             numberText[0x30];   /* Menu_LoadText's number text */
extern menuTextBox_t    *textBoxList[];     /* the text box list (Menu_SetupTextBox) */

//
// menu_panel.c
//

// .data: the frame sprites' texture windows (Menu_DrawPanel) and the frame styles
extern RECT             frameTwRects[9];
extern RECT             framePlaces[9];     /* the frame sprites' places and sizes on a panel: a
                                               negative value counts from the far edge
                                               (Menu_PlacePanelPrims) */
extern menuPanelStyle_t panelStyles[4];

// .data: the panel state handlers, by state (Menu_StepPanels runs them below PANEL_CLOSED; 0 is
// unused)
extern void             (*panelStateHandlers[7])( menuPanel_t *panel );

// .sdata, a .sbss common it reaches through $gp, and .bss: the panel records (12 per frame buffer)
extern s32              panelCount;         /* panels in panelList */
extern s32              panelPrimCount;     /* records of panelPrims used this frame */
extern menuPanelPrims_t panelPrims[2][12];

// read only by menu_panel so far (owner open)
extern menuPanel_t      *panelList[];       /* the panel list (Menu_AddPanel) */

//
// menu_sprite.c
//

// .sdata, and .sbss commons it reaches through $gp
extern s32              spriteCount;        /* sprites in spriteList */
extern s32              spriteX;            /* sprite origin x, y (Menu_SetSpritePos) */
extern s32              spriteY;

// read only by menu_sprite so far (owners open)
extern DR_MODE          spriteTw[2];        /* the sprites' texture window, per frame buffer */
extern menuSprite_t     *spriteList[];      /* the sprite list (Menu_AddSprite) */
extern s32              spriteOrder[];      /* the sprite list's indices */

//
// menu_window.c
//

// .sbss commons it reaches through $gp, and a common only it reads (owner open)
extern s32              windowX;            /* window origin x, y (Menu_MoveWindow) */
extern s32              windowY;
extern u_long           savedSp;            /* the stack pointer Menu_DrawWindows saves */

//
// menu_prim.c
//

// .sdata: what the last frame took from each pool below: Menu_BeginFrame clears the counts, and
// nothing reads them (invented names, R7)
extern s32              textSprtCount;
extern s32              sprtCount;
extern s32              tpageCount;
extern s32              cursorCount;
extern s32              semiSprtCount;
extern s32              semiTPageCount;

// .sbss: the OT and panel the draw helpers use (Menu_SetDrawTarget)
extern u_long           *drawOt;
extern menuPanel_t      *drawPanel;

// .bss: the primitive pools, one half per frame buffer (Menu_InitPrimPools sets them up,
// Menu_BeginFrame rewinds the cursors below to the current half)
extern SPRT             textSprtPool[2][500]; /* Menu_Printf */
extern SPRT             sprtPool[2][100];   /* Menu_DrawSprt */
extern SPRT             fadeSprts[2][1];    /* Menu_DrawSprtFade, on a fading panel */
extern DR_MODE          tpagePool[2][30];   /* Menu_SetTPage */
extern menuCursorPrims_t cursorPool[2][4];  /* Menu_DrawCursor */
extern SPRT             semiSprtPool[2][2]; /* Menu_DrawSemiSprt */
extern DR_MODE          semiTPagePool[2][2]; /* Menu_SetSemiTPage */

// the pool cursors: .sbss commons it reaches through $gp
extern SPRT             *nextTextSprt;
extern SPRT             *nextSprt;
extern DR_MODE          *nextTPage;
extern menuCursorPrims_t *nextCursor;
extern SPRT             *nextSemiSprt;
extern DR_MODE          *nextSemiTPage;

// read only by Menu_Printf (owner open)
extern char             printfText[];       /* its text buffer */

// The function names below are invented from what the code does (R7): the text box, the panels,
// the sprites, the windows and the draw helpers of the current panel (Menu_SetDrawTarget)

// menu_text.c
void Menu_InitTextBox( void );
void Menu_SetGlyphLayout( s32 color );
void Menu_ResetGlyphs( menuTextBox_t *box, s32 first, s32 last );
void Menu_StartText( menuTextBox_t *box, char *str, s32 color, s32 lines );
void Menu_SetupTextBox( menuTextBox_t *box, menuGlyphPrim_t *prims, s32 color, s32 lines );
void Menu_OpenTextBox( menuTextBox_t *box, char *str, RECT *rect, s32 color );
void Menu_CloseTextBox( menuTextBox_t *box );
void Menu_EndText( menuTextBox_t *box );
s32  Menu_LoadGlyph( menuTextBox_t *box, menuTextLine_t *line, u16 c, s32 col, s32 step );
s32  Menu_RunTextCode( menuTextBox_t *box, menuTextLine_t *line, u16 code, s32 col );
void Menu_TypeText( void );
s32  Menu_DrawTextLines( s32 flags );
s32  Menu_DrawText( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags );
s32  Menu_LoadText( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags );
u_long *Menu_RenderGlyph( u16 c, u_long *buf, s16 color );
s32  Menu_ReadChar( u8 *str, s32 *len, u16 *code );
u8   *Menu_GetGlyph( u16 c );

// menu_panel.c
void Menu_ClearPanelPrims( void );
void Menu_InitPanelPrims( void );
void Menu_PlacePanelPrims( menuPanelPrims_t *rec, RECT *rect, s32 buf );
void Menu_SetPanelRect( menuPanel_t *panel, RECT *rect );
void Menu_SetPanelBright( menuPanel_t *panel, s16 bright );
void func_8005523C( void );
void Menu_SetupPanel( menuPanel_t *panel, RECT *rect, s32 flags );
void Menu_AddPanel( menuPanel_t *panel, s32 arg1, RECT *rect, s32 flags );  // arg1 unused
void Menu_ConfigPanel( menuPanel_t *panel, RECT *rect, s32 flags );
void Menu_OpenPanel( menuPanel_t *panel, RECT *rect, s32 flags );
void Menu_ClosePanel( menuPanel_t *panel );
s32  Menu_IsPanelClosed( menuPanel_t *panel );  // 1 when the panel is PANEL_CLOSED
void Menu_PanelOpening( menuPanel_t *panel );
void Menu_PanelFadeIn( menuPanel_t *panel );
void Menu_PanelOpen( menuPanel_t *panel );
void Menu_PanelClosing( menuPanel_t *panel );
void Menu_PanelFadeOut( menuPanel_t *panel );
void Menu_PanelClosed( menuPanel_t *panel );
void Menu_StepPanels( void );
void Menu_DrawPanel( menuPanel_t *panel, u_long *ot, s32 buf, s32 depth );

// menu_sprite.c
void Menu_ClearSprites( void );
menuSprite_t *Menu_GetSprite( s32 i );
void Menu_SetSpriteUV( menuSprite_t *sprite, s32 u, s32 v );
void Menu_SetSpritePos( menuSprite_t *sprite, s32 x, s32 y );
void Menu_SetSpriteSize( menuSprite_t *sprite, s32 w, s32 h );
void Menu_SetSpriteBright( menuSprite_t *sprite, s32 bright, s32 idx );
void Menu_ShowSprite( menuSprite_t *sprite, s32 on );
void Menu_AddSprite( menuSprite_t *sprite, menuSpritePrims_t *prims, s16 *pos, s16 *tex );
void Menu_UnhoverSprite( s32 i );
s32  Menu_HitSprite( s32 x, s32 y );
void Menu_StepSprites( void );
void Menu_DrawSprites( u_long *ot, s32 buf );

// menu_window.c
void Menu_ClearWindows( void );
#ifndef FUNC_80056510_UNPROTOTYPED    // menu_window defines it with an int flags (see there)
s32  Menu_AddWindow( menuWindow_t *win, s32 (*fn)(), RECT *rect, s16 flags );
#endif
void Menu_UnhoverWindow( s32 i );
void Menu_MoveWindow( s32 i, s32 x, s32 y );
s32  Menu_HitWindow( s32 x, s32 y );
void Menu_SortWindows( void );
void Menu_DrawWindows( u_long *ot, s32 arg1 );
s32  Menu_WindowCovers( s32 x0, s32 y0, s32 x1, s32 y1 );
s32  Menu_FrontWindowX( void );
s32  Menu_FrontWindowY( void );

// menu_prim.c
void Menu_InitPrimPools( void );
void Menu_BeginFrame( void );
void Menu_OpenHelp( char *text, s32 show, s32 x, s32 y, s32 w, s32 h, s32 flags );
void Menu_CloseHelp( void );
s32  Menu_IsHelpClosed( void );
SPRT *Menu_SetSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY, SPRT *sprt );
void Menu_DrawSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY );  // GetClut
void Menu_DrawSprtFade( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY );
void Menu_SetTPage( s32 x, s32 y );             // texture page at VRAM x, y (GetTPage)
void Menu_DrawCursor( s32 x, s32 y, s32 w, s32 h, s32 flags );
void Menu_Printf( s32 x, s32 y, s32 colour, s32 digits, char *fmt, ... );
void Menu_DrawScrollMark( s32 y );              // the callee reads only y
void Menu_SetDrawTarget( u_long *ot, menuPanel_t *panel );  // the OT and panel the helpers use
void Menu_DrawSemiSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY );
void Menu_SetSemiTPage( s32 x, s32 y );
void Menu_DrawHelp( u_long *ot, s32 arg1 );
void Menu_AddPanels( menuPanel_t *base, menuPanel_t *panels, RECT *rects, s32 flags, s32 count );
void Menu_OpenWindow( menuWindow_t *win, menuPanel_t *panels, s32 count );
void Menu_CloseWindow( menuWindow_t *win, menuPanel_t *panels, s32 count );

#endif /* MAIN_MENU_WINDOW_H */
