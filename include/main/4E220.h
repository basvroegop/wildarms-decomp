// 4E220.h -- what 4E220.c defines: windows of the main menu (split off 48D0C, reports/units.md)

#ifndef MAIN_4E220_H
#define MAIN_4E220_H

#include "common.h"
#include "main/menu_window.h"

// this unit's .bss: the panels of its window
extern unkPanel_t   D_800DC998[4];

// this unit's .data: the rect lists and the handler tables of its windows
extern RECT         D_800C8A08[4];

extern unkWindowHandler_t   D_800C8AA0[6];
extern unkWindowHandler_t   D_800C8AB8[6];
extern unkWindowHandler_t   D_800C8AD0[6];

// the empty rect lists of the windows without panels: each sits at the address of the handler
// table after it, and the dispatcher passes it as its own symbol (placeholder names, R7)
extern RECT         D_800C8AB8_rects[];
extern RECT         D_800C8AD0_rects[];

// 4E220 .sdata: string literals of func_8005F278, named until it is C
extern char         D_800D26D4[];
extern char         D_800D26D8[];
extern char         D_800D26E0[];
extern char         D_800D26E4[];
extern char         D_800D26EC[];

// six 20-entry byte tables read by func_8005F278 (placeholder names, R7)
extern u8           D_800C8A28[20];
extern u8           D_800C8A3C[20];
extern u8           D_800C8A50[20];
extern u8           D_800C8A64[20];
extern u8           D_800C8A78[20];
extern u8           D_800C8A8C[20];

// this unit's .sbss commons (it reaches them through $gp)
extern s16              D_800D2E28;

// read only by this unit's C so far (owners open)
extern u8               D_800D2C5C;

//
// 4E220.c
//

// window handlers of this unit that its handler tables list ahead of their C definitions
void func_8005F278( unkWindow_t *win, u_long *ot );
void func_8005FE24( unkWindow_t *win, u_long *ot );

#endif /* MAIN_4E220_H */
