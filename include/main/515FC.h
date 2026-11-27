// 515FC.h -- what 515FC.c defines

#ifndef MAIN_515FC_H
#define MAIN_515FC_H

#include "common.h"
#include "main/menu_window.h"

/* 515FC .data */
extern RECT D_800C8B14_rects[];             // the empty rect list (func_800627A0)
extern unkWindowHandler_t D_800C8B14[6];    // window message handlers (func_800627A0)

// read only by this unit's C so far (owners open): unattributed game tables
// (0x80011A90-0x8001E50C)
extern char *D_80017FD0[12];            // the tool names ("Bombs", "Radar", ... "Wand")
extern char *D_80018054[12];            // the tool descriptions ("Blow obstacles away.", ...)

//
// 515FC.c
//
void func_8006210C( unkWindow_t *win, s32 arg1, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 numRects, s32 arg6, s32 page );
void func_800621F4( unkWindow_t *win );
s32  func_8006221C( unkWindow_t *win );
void func_800623DC( unkWindow_t *win, u_long *ot );
void func_800627A0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3, s32 page );

#endif /* MAIN_515FC_H */
