// 7EDCC.h -- what 7EDCC.c defines: the battle menus (their sprites and windows)

#ifndef MAIN_7EDCC_H
#define MAIN_7EDCC_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"
#include "main/btl_local.h"

// the window descriptors of this unit's windows (UnkWinDesc_800C885C records, still asm data);
// func_80090A9C opens them
extern UnkWinDesc_800C885C D_800CA3A8[11];

// command handlers by unkCmd unk_1, with all = 1 for character 2 with unk_F9 set (entries in
// 7D52C and 7EDCC; still asm data)
extern s32 (*D_800C9FCC[])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                            s32 all );
// battle overlay handlers, by unkCmd unk_1 modulo 21 (still asm data)
extern s32 (*D_800CA2A0[21])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit,
                              UnkObj_8008E14C *obj );

// the window of this unit: its handlers (still asm data) and its empty rect list at the same
// address
extern RECT                 D_800CA458_rects[];
extern unkWindowHandler_t   D_800CA458[6];

// this unit's .sbss
extern s16          D_800D2AE8;
extern s16          D_800D2AEC;
extern unkPanel_t   D_800D2AF0_panels[];    // the window's empty panel list (zero-length list)
extern s32          D_800D2AF0;
extern s32          D_800D2AF4;
extern u8           D_800D2AF8[];
extern u8           D_800D2B00[];

// the menu record of the battle menus (.sbss common). Units compiled against loose fields of it
// (decision N in AGENTS.md: 712B4, 74684 read +6 as D_800D2DFA) define D_800D2DF4_AS_FIELDS and
// declare the field themselves
#ifndef D_800D2DF4_AS_FIELDS
extern UnkStruct_800D2E04 D_800D2DF4;
#endif
extern UnkIcon_800C87F0 D_800CA2F4[10];     // still asm data
extern UnkPrims_800DC548 D_800DCCE8[10];    // this unit's .bss
extern unkParty_t       D_800DD2D8;         // this unit's .bss: the party, saved

// read only by this unit's C so far (owners open)
extern UnkSprite_8012F4A8 D_8012F390[10];   // ten 0x1C-byte sprites right before D_8012F4A8
extern unkWindow_t      D_8012F550[11];     // the battle menus' windows

//
// 7EDCC.c
//
s32  func_8008FCF8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008FDC0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
UnkEffect_800877E8 *func_8008FE78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 slot, s32 n,
                                   s32 flags, s32 arg5, s32 arg6, s32 kind, s32 mode );
UnkEffect_800877E8 *func_80090054( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 slot );
void func_8009007C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
// guess: ot and buf unused: the body reads neither, and func_80069128 passes them
void func_800903C0( u_long **ot, s32 buf );
void func_80090540( void );
s32  func_80090584( s32 index );               // x of window index's placement in D_800CA3A8
void func_8009059C( UnkSprite_8012F4A8 *sprite, s32 on );
void func_80090624( s32 group, s32 on );
void func_800906C8( unkWindow_t *win, s32 flags );
void func_80090A9C( void );
void func_80090C0C( s32 pad );

#endif /* MAIN_7EDCC_H */
