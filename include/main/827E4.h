// 827E4.h -- what 827E4.c defines: one menu window (the rest of the old 827E4 is 83188.c,
// reports/units.md)

#ifndef MAIN_827E4_H
#define MAIN_827E4_H

#include "common.h"
#include "main/menu_window.h"

// the empty panel list of its window without panels (a zero-length list at the address of the
// next .sbss variable, 83188's D_800D2B08)
extern unkPanel_t   D_800D2B08_panels[];

// this unit's .data: the rect list and the handler table of its window
extern RECT                 D_800CA470_rects[];
extern unkWindowHandler_t   D_800CA470[6];

// interim: .sdata literals of func_80093834, still in asm
extern char D_800D28A0[];
extern char D_800D28A4[];

// read only by this unit's C so far (owners open)
extern s32  D_800D2F08;
extern s32  D_800D2F28;             // set while the window picks a slot

//
// 827E4.c
//

// window handlers of this unit that its handler table lists ahead of their C definitions
s32  func_800934A8( unkWindow_t *win );
void func_80093834( unkWindow_t *win, u_long *ot );

#endif /* MAIN_827E4_H */
