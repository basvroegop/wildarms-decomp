// 48D0C.h -- what 48D0C.c defines: windows of the main menu (likely one source file per window,
// AGENTS.md section 6)

#ifndef MAIN_48D0C_H
#define MAIN_48D0C_H

#include "common.h"
#include "main/menu_window.h"

// this unit's .bss: the panels of its windows
extern unkPanel_t   D_800DC8D8[2];
extern unkPanel_t   D_800DC908[2];
extern unkPanel_t   D_800DC938[2];
extern unkPanel_t   D_800DC968[2];
extern unkPanel_t   D_800DC998[4];

// this unit's .data: by party size n, [n - 1][0] is added to both the x and the y of the party
// windows (func_80059A3C); guess: an x, y pair per size
extern s16         D_800C892C[3][2];

// this unit's .data: the rect lists and the handler tables of its windows
extern RECT         D_800C8938[2];
extern RECT         D_800C8990[2];
extern RECT         D_800C89B8[2];
extern RECT         D_800C89E0[2];
extern RECT         D_800C8A08[4];

extern unkWindowHandler_t   D_800C8948[6];
extern unkWindowHandler_t   D_800C8960[6];
extern unkWindowHandler_t   D_800C8978[6];
extern unkWindowHandler_t   D_800C89A0[6];
extern unkWindowHandler_t   D_800C89C8[6];
extern unkWindowHandler_t   D_800C89F0[6];
extern unkWindowHandler_t   D_800C8AA0[6];
extern unkWindowHandler_t   D_800C8AB8[6];
extern unkWindowHandler_t   D_800C8AD0[6];

// the empty rect lists of the windows without panels: each sits at the address of the handler
// table after it, and the dispatcher passes it as its own symbol (placeholder names, R7)
extern RECT         D_800C8960_rects[];
extern RECT         D_800C8978_rects[];
extern RECT         D_800C8AB8_rects[];
extern RECT         D_800C8AD0_rects[];

// 48D0C .sdata: string literals of functions still in asm (func_8005A3EC, func_8005B5F8,
// func_8005CBB8, func_8005E17C, func_8005F278), named until those functions are C
extern char         D_800D267C[];
extern char         D_800D2680[];
extern char         D_800D2684[];
extern char         D_800D268C[];
extern char         D_800D2690[];
extern char         D_800D2698[];
extern char         D_800D269C[];
extern char         D_800D26A4[];
extern char         D_800D26A8[];
extern char         D_800D26B0[];
extern char         D_800D26B8[];
extern char         D_800D26BC[];
extern char         D_800D26C0[];
extern char         D_800D26C8[];
extern char         D_800D26CC[];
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
extern s32              D_800D2F4C;

// read only by this unit's C so far (owners open)
extern u8               D_800D2C5C;
extern s16              D_800D2D00[];
extern u8               D_800D2E12;
extern char             D_80011B00[4][19];  // the class names ("Outcast", "Swordsman", "Magician",
                                            // "Mouse"; shared rodata, func_8005F278)
extern char             D_80011B4C[5][7];   // the condition words ("WORST" .. "BEST"; likewise)

//
// 48D0C.c
//
s32  func_8005992C( void );
s32  func_80059A3C( s32 pad );        // the party menu for one frame (main); returns pad
s32  func_8005AFAC( s32 id );
s32  func_8005B55C( s32 index, s32 value );
s32  func_8005BF74( s32 id );
void func_8005C054( s32 id, s32 arg1 );
s32  func_8005C05C( unkWindow_t *win );
s32  func_8005D9F4( unkWindow_t *win, s32 value );

// window handlers of this unit that its handler tables list ahead of their C definitions
void func_8005A3EC( unkWindow_t *win, u_long *ot );
void func_8005B5F8( unkWindow_t *win, u_long *ot );
s32  func_8005BC28( unkWindow_t *win );
void func_8005C130( unkWindow_t *win );
s32  func_8005C2A0( unkWindow_t *win );
void func_8005CBB8( unkWindow_t *win, u_long *ot );
void func_8005DA60( unkWindow_t *win, u_long *ot );
void func_8005E17C( unkWindow_t *win, u_long *ot );
void func_8005F278( unkWindow_t *win, u_long *ot );
void func_8005FE24( unkWindow_t *win, u_long *ot );

#endif /* MAIN_48D0C_H */
