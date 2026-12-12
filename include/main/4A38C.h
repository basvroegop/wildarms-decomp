// 4A38C.h -- what 4A38C.c defines: windows of the main menu (split off 48D0C, reports/units.md)

#ifndef MAIN_4A38C_H
#define MAIN_4A38C_H

#include "common.h"
#include "main/menu_window.h"

// this unit's .bss: the panels of its windows
extern unkPanel_t   D_800DC908[2];

// this unit's .data: the rect lists and the handler tables of its windows
extern RECT         D_800C8990[2];

extern unkWindowHandler_t   D_800C8960[6];
extern unkWindowHandler_t   D_800C8978[6];
extern unkWindowHandler_t   D_800C89A0[6];

// the empty rect lists of the windows without panels: each sits at the address of the handler
// table after it, and the dispatcher passes it as its own symbol (placeholder names, R7)
extern RECT         D_800C8960_rects[];
extern RECT         D_800C8978_rects[];

// 4A38C .sdata: string literals of func_8005CBB8 (still asm), named until it is C
extern char         D_800D269C[];
extern char         D_800D26A4[];
extern char         D_800D26A8[];
extern char         D_800D26B0[];

// this unit's .sbss commons (it reaches them through $gp)
extern s32              D_800D2F4C;

//
// 4A38C.c
//
s32  func_8005AFAC( s32 id );
s32  func_8005B55C( s32 index, s32 value );
s32  func_8005BF74( s32 id );
void func_8005C054( s32 id, s32 arg1 );
s32  func_8005C05C( unkWindow_t *win );

// window handlers of this unit that its handler tables list ahead of their C definitions
s32  func_8005B5F8( unkWindow_t *win, u_long *ot );   // implicit int (falls off its end)
s32  func_8005BC28( unkWindow_t *win );
void func_8005C130( unkWindow_t *win );
s32  func_8005C2A0( unkWindow_t *win );
void func_8005CBB8( unkWindow_t *win, u_long *ot );

#endif /* MAIN_4A38C_H */
