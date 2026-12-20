// 4A38C.h -- what 4A38C.c defines: windows of the main menu (split off 48D0C, reports/units.md)

#ifndef MAIN_4A38C_H
#define MAIN_4A38C_H

#include "common.h"
#include "main/menu_window.h"

// this unit's .bss: the panels of its windows
extern menuPanel_t   D_800DC908[2];

// this unit's .data: the rect lists and the handler tables of its windows
extern RECT         D_800C8990[2];

extern menuWindowHandler_t   D_800C8960[6];
extern menuWindowHandler_t   D_800C8978[6];
extern menuWindowHandler_t   D_800C89A0[6];

// the empty rect lists of the windows without panels: each sits at the address of the handler
// table after it, and the dispatcher passes it as its own symbol (placeholder names, R7)
extern RECT         D_800C8960_rects[];
extern RECT         D_800C8978_rects[];

// this unit's .sbss commons (it reaches them through $gp)
extern s32              D_800D2F4C;

//
// 4A38C.c
//
s32  Menu_CanUseItemHere( s32 id );
s32  func_8005B55C( s32 index, s32 value );
s32  Menu_CanCastSpellHere( s32 id );
void func_8005C054( s32 id, s32 arg1 );
s32  func_8005C05C( menuWindow_t *win );

// window handlers of this unit that its handler tables list ahead of their C definitions
s32  func_8005B5F8( menuWindow_t *win, u_long *ot );   // implicit int (falls off its end)
s32  func_8005BC28( menuWindow_t *win );
void func_8005C130( menuWindow_t *win );
s32  func_8005C2A0( menuWindow_t *win );
void func_8005CBB8( menuWindow_t *win, u_long *ot );

#endif /* MAIN_4A38C_H */
