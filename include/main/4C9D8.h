// 4C9D8.h -- what 4C9D8.c defines: the equipment slot window and the equipment picker
// (split off 4A38C, reports/units.md)

#ifndef MAIN_4C9D8_H
#define MAIN_4C9D8_H

#include "common.h"
#include "main/menu_window.h"

// this unit's .bss: the panels of its windows
extern menuPanel_t   D_800DC938[2];
extern menuPanel_t   D_800DC968[2];

// this unit's .data: the rect lists and the handler tables of its windows
extern RECT         D_800C89B8[2];
extern RECT         D_800C89E0[2];

extern menuWindowHandler_t   D_800C89C8[6];
extern menuWindowHandler_t   D_800C89F0[6];

//
// 4C9D8.c
//
s32  func_8005D9F4( menuWindow_t *win, s32 value );

// window handlers of this unit that its handler tables list ahead of their C definitions
s32  func_8005DA60( menuWindow_t *win, u_long *ot );   // implicit int (falls off its end)

#endif /* MAIN_4C9D8_H */
