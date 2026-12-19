// 472B0.h -- what 472B0.c defines: the main menu, and the window helpers the menu units share
// (panel drawing, the cursor, the default handler)

#ifndef MAIN_472B0_H
#define MAIN_472B0_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"

// the message panel at D_801176F8 (through D_800D2C64; func_8005715C opens it)
typedef struct {
    s16         unk_0;      // 1 while open, -1 closed (func_80057208)
    u8          unk_2[0x2];
    char        *unk_4;     // the message text
    menuPanel_t  unk_8;
} UnkStruct_801176F8;

// this unit's .data and .bss
extern menuIconDesc_t     D_800C87F0[6];
extern menuWindowDesc_t  D_800C885C[13];
extern menuSpritePrims_t    D_800DC548[6];

// this unit's .sbss commons (it reaches them through $gp). Units compiled against loose fields of
// a record (decision N in AGENTS.md: 1EEF4 and 2D704 use D_800D2E04's +6 as D_800D2E0A, 33EE8
// and 515FC D_800D2E0C's low byte at +6 as D_800D2E12) define D_800D2E04_AS_FIELDS or
// D_800D2E0C_AS_FIELDS and declare the field themselves
#ifndef D_800D2E04_AS_FIELDS
extern UnkStruct_800D2E04   D_800D2E04;
#endif
#ifndef D_800D2E0C_AS_FIELDS
extern UnkStruct_800D2E04   D_800D2E0C;
#endif

// read only by this unit's C so far (owners open)
extern menuSprite_t   D_8012F4A8[];
extern UnkStruct_801176F8   D_801176F8;
extern UnkStruct_801176F8   *D_800D2C64;

// tested or set by func_80058A98 (owners open)
extern s16 D_800D2C38;
extern u8  D_800D2C7C;
extern u8  D_800D2D44;                 // also defined by 1EEF4 (.sbss common)
extern s16 D_800D2D8C;
extern u8  D_800D2DD0;
extern s32 D_800D2F0C;

//
// 472B0.c
//
void func_80057ED0( u_long *ot, s32 arg1, menuPanel_t *panel, menuPanel_t *panels, s32 count );
void func_80057F6C( menuPanel_t *base, menuPanel_t *panels, RECT *rects, s32 count, s32 arg4 );
s32  func_80057FF0( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx );
s32  func_800584A8( s32 slot, s32 count );
s32  func_800584E0( s32 slot, s32 count );
// in 4F968's window handler table D_800C8AFC (menuWindowHandler_t)
void func_800584F8( menuPanel_t *base, s32 arg1, s32 arg2, menuPanel_t *panels, RECT *rects,
                    s32 count, s32 arg6 );
void func_8005852C( menuWindow_t *win, u_long *ot, s32 arg2, menuPanel_t *panels, RECT *rects,
                    s32 count );
void func_800585CC( unkMenuState_t *state );
void func_80058610( void );
s32  func_800588A4( menuWindow_t *win );     // win unused
s32  func_80058998( menuWindow_t *win );     // win unused
s32  func_80058A08( void );                 // also called by 48D0C, 4A38C
s32  func_80058A98( s32 pad );

#endif /* MAIN_472B0_H */
