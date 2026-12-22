// 10770.h -- what 10770.c defines: the system globals and the text drawing parameters

#ifndef MAIN_10770_H
#define MAIN_10770_H

#include "common.h"
#include <setjmp.h>
#include "main/game_state.h"     // view_t

// The frame timing at D_801322B8, kept by the VSync and DrawSync callbacks (placeholder names,
// R7). One aggregate of at least 12 bytes: retail reaches unk_0 (and unk_24) through a register
// holding the address, as GCC does only for a volatile BLKmode object, and unk_8 directly as a
// member of the same object
typedef struct {
    u32     unk_0;                  // VSyncs; unsigned: its readers shift and divide it with
                                    // srl/divu (Fld_RunPlayer, 2D704's Fld_StartScatter,
                                    // Menu_DrawShopBuy)
    u8      unk_4[0x4];
    u32     unk_8;                  // VSyncs since the main loop last took them; the type of
                                    // unk_0: func_8002298C (11D28) clears both in one chained
                                    // assignment, exact only with one type
    u8      unk_C[0x4];
    s32     unk_10;                 // horizontal-sync count at the last VSync
    u8      unk_14[0x4];
    s32     unk_18;                 // horizontal-sync count, taken by func_800215D8
    u8      unk_1C[0x4];
    s32     unk_20;                 // horizontal-sync count at the first DrawSync of a frame
    s32     unk_24;                 // set by main after its DrawSync
} unk801322B8_t;

// The text spacing at 0x800D2554 (.sdata: 8, then 10; placeholder names, R7). An aggregate:
// retail keeps the stores of unk_0 above loads through struct pointers (Btl_DrawPartyStatus,
// Menu_ToolsWinDraw), which GCC 2.7 does only for an in-struct object; a scalar's store moves past
// them. The colour textColour after it is not a member: as one, it moves Menu_DrawReload's load.
// Whether this is a struct or an s16[2], and where the aggregate starts, the bytes do not say
typedef struct {
    s16     unk_0;                  // pixels per character (negative: double-byte; 41554)
    s16     unk_2;                  // no user found yet
} unk800D2554_t;

// the eight setting bytes at 0x80011018, outside this program, that D_800D2544 points at: main
// copies them into sysFlags, D_80133DDE, sndFlags, D_800D2C4F, cdAudio, debugFlags,
// D_800D2CAB and demoMode (placeholder names, R7)
typedef struct {
    u8      unk_0;
    u8      unk_1;
    u8      unk_2;
    u8      unk_3;
    u8      unk_4;
    u8      unk_5;
    u8      unk_6;                  // 33EE8's func_8004FFDC sets it with D_800D2CAB
    u8      unk_7;
} unk80011018_t;

extern char             **skillHelpTables[]; // .data: per CHAR_*, the help line per entry
extern unk800D2554_t    textSpacing;        // .sdata: text spacing
extern u8               *D_800D2540;        // .sdata: the 4 KB LZSS ring buffer (53D38,
                                            // 13CAC, 33EE8)
extern RECT             D_800D2548;         // .sdata: the texture window of Sys_Print's
                                            // draw mode (53710)
extern s32              textColour;         // .sdata: text colour
extern char             *D_800D2564;        // .sdata: the default text (Menu_DrawText)
extern s32              dimTextColour;         // .sdata
extern s32              D_800D2C50;         // system flags
extern u8               sndFlags;           // the Sound page's switches: SNDF_SE, SNDF_BGM
                                            // (51BE4.h; soundSwitchLabels)
extern u8               D_800D2C4F;         // .sbss common; passed as Sys_Init's noCard
extern u8               demoMode;           // .sbss common; nonzero on a demo disc (boot's
                                            // setting byte 7); bit 0x2: the \DEMO1 directory
extern u8               D_800D2CAB;         // .sbss common; main reaches it through $gp
extern unk80011018_t    *D_800D2544;        // .sdata: the setting bytes
extern u8               reloadMap;          // .sbss common; Fld_ReloadMap has work to do
                                            // (Fld_RequestReload; a battle clears it)
extern s16              D_800D2CA8;         // .sbss common; main reads it absolutely (so another
                                            // unit defines it), UT0.OVR clears it
extern s16              scaleX;             // .sbss common; main reaches it through $gp
                                            // (1EEF4, 281D4 absolutely)
extern s16              D_800D2C5E;         // .sbss common; 1..3, set by UT0.OVR before
                                            // Menu_LeaveScreen; main reads it absolutely
                                            // (func_8002198C, main), so another unit defines it
// the frame step: main copies it from the VSync counter D_801322B8.unk_8 each frame. Retail
// loads it twice for the two arguments of one Menu_SetSpriteSize call in Menu_RunMainMenu (472B0),
// with no store between: only a volatile object gives that, so the original declared it volatile.
// Unsigned: 41554's fades compare the sum with it unsigned (sltiu), 13CAC divides by it (divu)
extern volatile u32     D_800D300C;         // .sbss common; volatile: two loads in one argument
                                            // list (Menu_RunMainMenu)
extern u32              D_800C75AC[7];      // .data: the text palette (Menu_RenderGlyph)
extern s32              D_800C75C8[8];      // .data: the font CLUT rows (Menu_Printf)
extern s16              D_800C75E8[][3];    // .data: three halfwords per record for D_800D2D9C
                                            // (33EE8's Fld_StartMap, 1EEF4's Fld_StepInput,
                                            // which reaches [i][2] as D_800C75EC); [1][2] is
                                            // the D_800D2D9C[2] threshold of 2D704's
                                            // Fld_LoadQuarterAttrs
extern char             **skillNameTables[3]; // .data: per CHAR_*, the names armNames,
                                            // fastDrawNames, spellNames (Btl_ShowMessage, 4A38C)
extern char             *D_800C7614[3];     // .data: three names (.sdata strings; [0]: the
                                            // PCsim file of Menu_EnterOverlayScreen; [0] and
                                            // [2]: the files of 55710's Btl_LoadFile)
extern s8               shakeOffsets[];     // .data: screen shake offsets
extern VECTOR           D_800C7640;         // .data: the scale Gfx_SetView uses while
                                            // worldMode bit 0x80 is set

// read only by this unit's C so far (owners open: .bss commons)
extern s32              D_800D2EE8;         // subtracted from the view's translation z
// volatile: shared with the VSync and DrawSync callbacks
extern volatile unk801322B8_t D_801322B8;
// true on every (mask + 1)th VSync, mask 2^n - 1 (invented name, R7). A macro: 1EEF4 tests the
// counter this way with masks 7, 3 and 0, and with 0 retail still loads the volatile counter
// for nothing (Fld_StepEscape, 2D704's Fld_StartScatter, which then loads it again for its % 24)
#define VSYNC_EVERY( mask )     ( !( D_801322B8.unk_0 & ( mask ) ) )
extern jmp_buf          mainJmpBuf;         // main's setjmp, longjmp'd to by func_80021D14

extern u32              D_800D3010;         // .sbss common: the OTs in use this frame, bit i for
                                            // ot[i] (main copies it from D_800D3014)
// main()'s OTs and primitive buffer, per frame buffer (owners open: .bss)
extern u_long           D_80117AA0[2][2][0x800];    // ot[0], ot[2]: [i / 2][buf]
extern u_long           D_80115698[2][2][0x200];    // ot[1], ot[3]: [i / 2][buf]
extern u_long           D_80117A48[2][10];          // ot[4]
extern u_long           D_80114E40[2][250];         // func_80022684's primitives; guess: u_long
                                                    // words (1000 bytes per buffer)

// main()'s OTs (decision F): a local array u_long *ot[5] of main, which it fills each frame with
// ClearOTagR and hands to the draw functions as u_long **ot with the buffer buf (Fld_AddLayers,
// Fld_Frame, Btl_Draw, Fld_RunMapProgram, Menu_DrawScreen, Fld_AddQuadLists): [0] and [2] OTs of
// 0x800 entries (the second at D_8011BAA0), [1] and [3] of 0x200 (the second at D_80116698), [4]
// the 10 entries of D_80117A48 for the buffer (55710's Fld_DrawModeChars draws into it). guess: 5
// words; main writes words 0..4, and the word after them is the frame's padding either way

//
// 10770.c
//
void func_80021390( void );
void func_800213B8( void );
void func_800213D8( void );
void func_800215B0( void );
void func_800215D8( void );
void func_80021604( void );
void Gfx_SetView( view_t *view );
void Gfx_SetViewOwnScale( view_t *view );
void func_8002184C( void );
void func_800218A4( void );
void func_80021904( void );
void func_8002198C( void );
void func_80021D14( void );
void func_80022684( u_long *ot, void *prim );

#endif /* MAIN_10770_H */
