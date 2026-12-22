// sys_main.h -- what sys_main.c defines: the main loop's flags, timing and OTs, the map change, the
// boot settings and the parameters of the text

#ifndef MAIN_SYS_MAIN_H
#define MAIN_SYS_MAIN_H

#include "common.h"
#include <setjmp.h>
#include "main/game_state.h"     // view_t

// runFlags: what runs in the frame. The map programs toggle bits of the low 24 (Fld_DoMapRequests)
// (invented names, R7). In OPENING.EXE the word is its main's step, not these flags
#define RUNF_TEXTBOX            0x00000001  // the text box is open (Menu_OpenTextBox)
#define RUNF_SCRIPT             0x00000002  // a script of the map runs (it may start a battle)
#define RUNF_MENU               0x00000004  // the main, party or battle menu is open
#define RUNF_FIELD_HELD         0x00000100  // the field stands still, hidden (Fld_ShowLayers)
#define RUNF_NO_WINDOWS         0x00000200  // no windows and sprites on this menu screen
#define RUNF_ACTORS_HELD        0x00000400  // the actors stand still (a map program toggles it)
#define RUNF_DEFEATED           0x00008000  // the party lost: Fld_Resume starts again
#define RUNF_TARGET_KEYS        0x02000000  // a target is picked: two more buttons move the cursor
#define RUNF_WIPE               0x04000000  // the wipe into a battle (Btl_StartWipe)
#define RUNF_KEY_REPEAT         0x08000000  // held buttons repeat (Sys_GetPadActions)
#define RUNF_SCREEN             0x20000000  // a menu screen is open (Menu_EnterScreen)
#define RUNF_BATTLE             0x40000000  // a battle (Btl_Enter)
#define RUNF_DEBUG_VIEW         0x80000000  // the free view of the debug keys (Sys_DebugKeys)

// mapChangeFlags (invented names, R7)
#define MAPCHGF_SET             0x1         // set by every map change, read by none
#define MAPCHGF_LOAD            0x2         // another map: read it from the CD

// startChoice, what the player did on the memory card's screen (invented names, R7)
#define START_LOAD              1           // loaded a save
#define START_NEW               2           // a new game, with startChar
#define START_NONE              3           // left it (Options, "Load")

// The frame timing frameTimer, kept by the VSync and DrawSync callbacks (invented names, R7).
// One aggregate of at least 12 bytes: retail reaches vsyncs (and drawn) through a register
// holding the address, as GCC does only for a volatile BLKmode object, and frameVsyncs directly as
// a member of the same object. The lines are horizontal-sync counts, for the debug meter
// (Sys_DrawMeter)
typedef struct {
    u32     vsyncs;                 // VSyncs; unsigned: its readers shift and divide it with
                                    // srl/divu (Fld_RunPlayer, fld_effect's Fld_StartScatter,
                                    // Menu_DrawShopBuy)
    u8      unk_4[0x4];
    u32     frameVsyncs;            // VSyncs since the main loop last took them; the type of
                                    // vsyncs: Gfx_InitScreen (gfx_screen) clears both in one
                                    // chained assignment, exact only with one type
    u8      unk_C[0x4];
    s32     vsyncLine;              // at the last VSync
    u8      unk_14[0x4];
    s32     workLine;               // at the end of the frame's work (Sys_MarkWorkEnd)
    u8      unk_1C[0x4];
    s32     drawLine;               // at the first DrawSync of a frame
    s32     drawn;                  // set by main after its DrawSync
} frameTimer_t;

// The text spacing textSpacing (.sdata: 8, then 10; invented names, R7). An aggregate:
// retail keeps the stores of advance above loads through struct pointers (Btl_DrawPartyStatus,
// Menu_ToolsWinDraw), which GCC 2.7 does only for an in-struct object; a scalar's store moves past
// them. The colour textColour after it is not a member: as one, it moves Menu_DrawReload's load.
// Whether this is a struct or an s16[2], and where the aggregate starts, the bytes do not say
typedef struct {
    s16     advance;                // pixels per character (negative: double-byte; menu_text)
    s16     unk_2;                  // no user found yet
} textSpacing_t;

// bootSettings_t.demo, demoMode (invented names, R7)
#define DEMOF_DEMO              0x1         // the demo version: opening shows a badge, "DEMO"
#define DEMOF_DISC              0x2         // on a disc of demos, in its directory \DEMO1:
                                            // START+SELECT leaves to the disc's menu, MAINMENU

// The eight setting bytes at 0x80011018, outside the three programs: boot fills them, main and
// opening copy them into their globals (invented names, R7)
typedef struct {
    u8      sysFlags;               // SYSF_*
    u8      map;                    // the map of a new game (gameState.map)
    u8      sndFlags;
    u8      attract;                // attractMode; opening sets it
    u8      cdAudio;
    u8      debug;                  // debugFlags; opening's button sequence toggles it
    u8      ending;                 // showEnding: opening plays the ending movie, then clears it
    u8      demo;                   // demoMode: DEMOF_*
} bootSettings_t;

// the settings and the flags
extern bootSettings_t   *bootSettings;      // .sdata: the setting bytes
extern u8               sndFlags;           // the Sound page's switches: SNDF_SE, SNDF_BGM
                                            // (snd_driver.h; soundSwitchLabels)
extern u8               attractMode;        // .sbss common: the scene that opening's title starts
                                            // when it is left alone, on map 76: libetc's pads, no
                                            // memory card, SY1/PC1.BIN; the end of a script or
                                            // the menu's button leads back (invented name, R7)
extern u8               demoMode;           // .sbss common; nonzero on a demo disc (boot's
                                            // setting byte 7); bit 0x2: the \DEMO1 directory
extern u8               debugFlags;         // .sbss common: the debug keys, from boot's setting
                                            // byte 5: 0x1 the levels in the Status window
                                            // (menu_status), the free view (sys_meter) and the
                                            // debug battle camera (btl_main)
extern u8               showEnding;         // .sbss common; main reaches it through $gp, no code
                                            // reads it (Fld_ScrEnding sets the setting byte too)
extern s32              runFlags;           // RUNF_*

// the start and the map change
extern u8               startState;         // .sbss common: 1 opens the memory card's screen (if
                                            // SYSF_CARD_SCREEN asks for it), 2 waits for
                                            // startChoice, 3 loads the map, 0 the game runs
extern s16              startChoice;        // .sbss common; START_*, set by UT0.OVR before
                                            // Menu_LeaveScreen; main reads it absolutely
                                            // (Fld_StepMapChange, main), so another unit defines it
extern s16              startChar;          // .sbss common: whose story starts first (charStarts),
                                            // picked in UT0.OVR; main reads it absolutely (so
                                            // another unit defines it)
extern s16              mapChange;          // .sbss common: the state of Fld_StepMapChange, 0 none
extern u8               mapChangeFlags;     // .sbss common: MAPCHGF_*
extern u8               reloadMap;          // .sbss common; Fld_ReloadMap has work to do
                                            // (Fld_RequestReload; a battle clears it)
extern u8               newGame;            // .sbss common: nonzero clears the flags and script
                                            // variables when a map starts (Fld_StartMap)
extern s32              saverIdle;          // .sbss common: frames without input, counted up to
                                            // saverDelay (fld_player's Sys_ResetSaver clears it
                                            // absolutely; invented name, R7)
extern jmp_buf          mainJmpBuf;         // main's setjmp, longjmp'd to by Game_Restart

// the timing
// volatile: shared with the VSync and DrawSync callbacks
extern volatile frameTimer_t frameTimer;
// true on every (mask + 1)th VSync, mask 2^n - 1 (invented name, R7). A macro: fld_player tests the
// counter this way with masks 7, 3 and 0, and with 0 retail still loads the volatile counter for
// nothing (Fld_StepEscape, fld_effect's Fld_StartScatter, which then loads it again for its % 24)
#define VSYNC_EVERY( mask )     ( !( frameTimer.vsyncs & ( mask ) ) )
// the frame step: main copies it from the VSync counter frameTimer.frameVsyncs each frame. Retail
// loads it twice for the two arguments of one Menu_SetSpriteSize call in Menu_RunMainMenu
// (menu_main), with no store between: only a volatile object gives that, so the original declared
// it volatile. Unsigned: menu_panel's fades compare the sum with it unsigned (sltiu), gfx_fade
// divides by it (divu)
extern volatile u32     frameStep;          // .sbss common; volatile: two loads in one argument
                                            // list (Menu_RunMainMenu)

// the view
extern s16              scaleX;             // .sbss common; main reaches it through $gp
                                            // (fld_player, fld_actorstate absolutely)
extern s32              leaderScreenX;      // .sbss common: the leader's x from the screen's
                                            // centre, where the leader's sounds are heard
                                            // (Snd_PlayPanned: fld_player, fld_effect, fld_tool)
extern s8               shakeOffsets[];     // .data: screen shake offsets
extern s32              viewZoom;           // how much nearer the view is, near a place of the
                                            // world map (fld_contact)
extern VECTOR           flightScale;        // .data: the view's scale in flight (WORLDF_FLYING)
extern s16              flightViews[][3];   // .data: per flightLevel the view's tilt, distance and
                                            // height, where flightView goes (fld_script's
                                            // Fld_StartMap, fld_player's Fld_StepInput, which
                                            // reaches [i][2] as D_800C75EC); [1][2] is the
                                            // flightView[2] threshold of fld_ground's
                                            // Fld_LoadQuarterAttrs

// the text and the files
extern u8               *lzRing;            // .sdata: the 4 KB LZSS ring buffer (sys_lz; fld_layer
                                            // and fld_script keep tiles in it)
extern RECT             noTexWindow;        // .sdata: the whole texture page, the window of most
                                            // draw modes (Sys_Print, menu_text,
                                            // menu_sprite, menu_prim)
extern textSpacing_t    textSpacing;        // .sdata: text spacing
extern s32              textColour;         // .sdata: text colour
extern s32              dimTextColour;      // .sdata
extern char             *emptyText;         // .sdata: the default text (Menu_DrawText)
extern u32              textPalette[7];     // .data: per colour, the text's and the shadow's
                                            // colour index (Menu_RenderGlyph)
extern s32              fontClutRows[8];    // .data: the font CLUT rows (Menu_Printf)
extern char             **skillNameTables[3]; // .data: per CHAR_*, the names armNames,
                                            // fastDrawNames, spellNames (Btl_ShowMessage,
                                            // menu_skill)
extern char             **skillHelpTables[]; // .data: per CHAR_*, the help line per entry
extern char             *fileExts[3];       // .data: ".OVR", ".ADR", ".BIN" (.sdata strings; [0]:
                                            // the PCsim file of Menu_EnterOverlayScreen; [0] and
                                            // [2]: the files of btl_main's Btl_LoadFile)

// main()'s OTs and primitive buffer, per frame buffer (owners open: .bss)
extern u32              otMask;             // .sbss common: the OTs in use this frame, bit i for
                                            // ot[i] (main copies it from nextOtMask)
extern u_long           bigOts[2][2][0x800];    // ot[0], ot[2]: [i / 2][buf]
extern u_long           smallOts[2][2][0x200];  // ot[1], ot[3]: [i / 2][buf]
extern u_long           rootOts[2][10];         // ot[4]
extern u_long           debugPrims[2][250];     // Sys_DrawDebugLine's primitives; guess: u_long
                                                // words (1000 bytes per buffer)

// main()'s OTs (decision F): a local array u_long *ot[5] of main, which it fills each frame with
// ClearOTagR and hands to the draw functions as u_long **ot with the buffer buf (Fld_AddLayers,
// Fld_Frame, Btl_Draw, Fld_RunMapProgram, Menu_DrawScreen, Fld_AddQuadLists): [0] and [2] OTs of
// 0x800 entries (the second at D_8011BAA0), [1] and [3] of 0x200 (the second at D_80116698), [4]
// the 10 entries of rootOts for the buffer (sys_meter's Fld_DrawModeChars draws into it). guess: 5
// words; main writes words 0..4, and the word after them is the frame's padding either way

//
// sys_main.c
//

// the frame callbacks
void Sys_SetVSyncCallback( void );
void Sys_ClearVSyncCallback( void );
void Sys_VSyncCallback( void );
void Sys_SetDrawSyncCallback( void );
void Sys_MarkWorkEnd( void );
void Sys_DrawSyncCallback( void );

// the view
void Gfx_SetView( view_t *view );
void Gfx_SetViewOwnScale( view_t *view );

// starting up
void Sys_StartUp( void );
void Sys_LoadCommonFiles( void );
void Game_Init( void );

// the map change
void Fld_StepMapChange( void );
void Game_Restart( void );

// the main loop
void Sys_DrawDebugLine( u_long *ot, void *prim );

#endif /* MAIN_SYS_MAIN_H */
