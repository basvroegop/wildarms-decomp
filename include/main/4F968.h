// 4F968.h -- what 4F968.c defines: the menu pages that edit the settings block D_80134268

#ifndef MAIN_4F968_H
#define MAIN_4F968_H

#include "common.h"
#include "main/menu_window.h"

/* 4F968 .data and .sdata */
extern u8   D_800D26F4;             // shared: 13CAC reads it
extern char *D_800C8AE8[5];         // rank letters "O", "T", "D", "E", "?"
extern s32  D_800D270C;             // menu row count
extern s32  D_800D2710;             // visible rows
extern s32  D_800D2714;
extern char D_800D2718[];           // string literals of functions still in asm
extern unkWindowHandler_t D_800C8AFC[6];
extern char D_800D271C[];
extern char D_800D2720[];

// read only by this unit's C so far (owners open)
extern s32  D_800D2D18;
extern s16  D_8013420C[];

//
// 4F968.c
//
char *func_80060588( s32 n );
s32  func_800605D8( s32 n );
void func_8006062C( unkWindow_t *win );
void func_80060B6C( unkWindow_t *win );
s32  func_80060B94( unkWindow_t *win );
void func_80061490( unkWindow_t *win, u_long *ot );
void func_800620B0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 );
void func_8006210C( unkWindow_t *win, s32 arg1, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 numRects, s32 arg6, s32 page );
void func_800621F4( unkWindow_t *win );

#endif /* MAIN_4F968_H */
