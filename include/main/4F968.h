// 4F968.h -- what 4F968.c defines: the menu pages that edit the settings block gameSettings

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
extern char D_800D2718[];           // a string literal of Menu_OptionPageUpdate, still in asm
extern menuWindowHandler_t D_800C8AFC[6];

// read only by this unit's C so far (owners open)
extern s32  D_800D2D18;

//
// 4F968.c
//
char *func_80060588( s32 n );
s32  func_800605D8( s32 n );
void Menu_OptionPageOpen( menuWindow_t *win );
void Menu_OptionPageClose( menuWindow_t *win );
s32  Menu_OptionPageUpdate( menuWindow_t *win );
s32  Menu_OptionPageDraw( menuWindow_t *win, u_long *ot );
void Menu_OptionPageWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 );

#endif /* MAIN_4F968_H */
