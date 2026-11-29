// 827E4.h -- what 827E4.c defines: menu windows (likely several source files, AGENTS.md section 6)

#ifndef MAIN_827E4_H
#define MAIN_827E4_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_tables.h"

// this unit's .sbss: the empty panel lists of the windows without panels (zero-length lists at
// the address of the next .sbss variable), and its .sbss variables
extern unkPanel_t   D_800D2B08_panels[];
extern unkPanel_t   D_800D2B18_panels[];
extern unkPanel_t   D_800D2B20_panels[];   // (at 8CCB8's D_800D2B20; 858BC uses it as well)
extern s32          D_800D2B08;
extern s32          D_800D2B0C;
extern s32          D_800D2B10;
extern u8           D_800D2B18;

// this unit's .bss: the panels of its windows and the party order lists of func_80093E68
extern unkPanel_t   D_800DD2E8[2];
extern s32          D_800DD318[3];      // party, in the old order
extern s32          D_800DD324[3];      // party, in the new order (-1: not placed yet)
extern s32          D_800DD330[4];
extern unkPanel_t   D_800DD340[2];
extern POLY_G4      D_800DD370[2][2];
extern unkPanel_t   D_800DD400[2];

// this unit's .data: the rect lists and the handler tables of its windows
extern RECT                 D_800CA470_rects[];
extern unkWindowHandler_t   D_800CA470[6];
extern RECT                 D_800CA488[2];
extern unkWindowHandler_t   D_800CA498[6];
extern RECT                 D_800CA4B0[2];
extern unkWindowHandler_t   D_800CA4C0[6];
extern RECT                 D_800CA4D8_rects[];
extern unkWindowHandler_t   D_800CA4D8[6];
extern RECT                 D_800CA4F0[2];
extern unkWindowHandler_t   D_800CA500[6];

extern s32  D_800D28BC;             // .sdata

// .sbss commons this unit reaches through $gp
extern s32  D_800D2EAC;
extern s32  D_800D2EC0;

// interim: .sdata literals of functions still in asm
extern char D_800D28A0[];
extern char D_800D28A4[];
extern char D_800D28A8[];
extern char D_800D28AC[];
extern char D_800D28B0[];
extern char D_800D28B4[];
extern char D_800D28B8[];

// read only by this unit's C so far (owners open)
extern s32  D_800D2F08;
extern s32  D_800D2F28;             // set while the window picks a slot

//
// 827E4.c
//
UnkStruct_800139CC *func_800950C8( s32 id );
s32  func_800950E4( s32 id );
s32  func_800951A8( s32 id );
s32  func_80095904( s32 slot, s32 value, unkPanel_t *panel );
void func_8009648C( unkWindow_t *win );    // window handler 1 (open) of 858BC's D_800CA518

// window handlers of this unit that its handler tables list ahead of their C definitions
s32  func_800934A8( unkWindow_t *win );
void func_80093834( unkWindow_t *win, u_long *ot );
s32  func_80093E68( unkWindow_t *win );
void func_800942A8( unkWindow_t *win, u_long *ot );
void func_800945F4( unkPanel_t *base );
void func_8009488C( unkWindow_t *win, u_long *ot );
s32  func_800952EC( unkWindow_t *win );
s32  func_80095BF4( unkWindow_t *win );

#endif /* MAIN_827E4_H */
