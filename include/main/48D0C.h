// 48D0C.h -- what 48D0C.c defines: the party menu frame (func_80059A3C) and the first window of
// the main menu (the rest of the old 48D0C is 4A38C.c and 4E220.c, reports/units.md)

#ifndef MAIN_48D0C_H
#define MAIN_48D0C_H

#include "common.h"
#include "main/menu_window.h"

// this unit's .bss: the panels of its window
extern unkPanel_t   D_800DC8D8[2];

// this unit's .data: by party size n, [n - 1][0] is added to both the x and the y of the party
// windows (func_80059A3C); guess: an x, y pair per size
extern s16         D_800C892C[3][2];

// this unit's .data: the rect list and the handler table of its window
extern RECT                 D_800C8938[2];
extern unkWindowHandler_t   D_800C8948[6];

// 48D0C .sdata: string literals of func_8005A3EC, named until it is C
extern char         D_800D267C[];
extern char         D_800D2680[];
extern char         D_800D2684[];
extern char         D_800D268C[];
extern char         D_800D2690[];

// read only by this unit's C so far (owners open)
extern s16              D_800D2D00[];
extern u8               D_800D2E12;

//
// 48D0C.c
//
s32  func_8005992C( void );
s32  func_80059A3C( s32 pad );        // the party menu for one frame (main); returns pad

// window handlers of this unit that its handler table lists ahead of their C definitions
void func_8005A3EC( unkWindow_t *win, u_long *ot );

#endif /* MAIN_48D0C_H */
