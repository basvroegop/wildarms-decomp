// 472B0.h -- what 472B0.c defines: the main menu, and the window helpers the menu units share
// (panel drawing, the cursor, the default handler)

#ifndef MAIN_472B0_H
#define MAIN_472B0_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"

typedef struct {
    s16         unk_0;
    u8          unk_2[0x2];
    s32         unk_4;
    unkPanel_t  unk_8;
} UnkStruct_801176F8;

// this unit's .data and .bss
extern UnkIcon_800C87F0     D_800C87F0[6];
extern UnkWinDesc_800C885C  D_800C885C[13];
extern UnkPrims_800DC548    D_800DC548[6];

// this unit's .sbss commons (it reaches them through $gp)
extern UnkStruct_800D2E04   D_800D2E04;
extern UnkStruct_800D2E04   D_800D2E0C;

// read only by this unit's C so far (owners open)
extern UnkSprite_8012F4A8   D_8012F4A8[];
extern UnkStruct_801176F8   D_801176F8;
extern UnkStruct_801176F8   *D_800D2C64;
extern s16 D_800D2DA0;

// tested or set by func_80058A98 (owners open)
extern s16 D_800D2C38;
extern u8  D_800D2C7C;
extern u8  D_800D2D44;
extern s16 D_800D2D8C;
extern u8  D_800D2DD0;
extern s32 D_800D2F0C;
// the frame step that the main loop copies from the VSync counter D_801322C0. Retail loads it
// twice for the two arguments of one func_80055998 call in func_80058A98, with no store between:
// only a volatile object gives that, so the original declared it volatile
extern volatile s32 D_800D300C; // volatile: two loads in one argument list (func_80058A98)

//
// 472B0.c
//
void func_80057ED0( u_long *ot, s32 arg1, unkPanel_t *panel, unkPanel_t *panels, s32 count );
void func_80057F6C( unkPanel_t *base, unkPanel_t *panels, RECT *rects, s32 count, s32 arg4 );
s32  func_80057FF0( unkWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx );
s32  func_800584A8( s32 slot, s32 count );
s32  func_800584E0( s32 slot, s32 count );
// in 4F968's window handler table D_800C8AFC (unkWindowHandler_t)
void func_800584F8( unkPanel_t *base, s32 arg1, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 count, s32 arg6 );
void func_8005852C( unkWindow_t *win, u_long *ot, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 count );
void func_800585CC( unkMenuState_t *state );
void func_80058610( void );
s32  func_800588A4( unkWindow_t *win );     // win unused
s32  func_80058998( unkWindow_t *win );     // win unused
s32  func_80058A08( void );                 // also called by 48D0C
s32  func_80058A98( s32 pad );

#endif /* MAIN_472B0_H */
