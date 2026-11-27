// 53D38.h -- what 53D38.c defines

#ifndef MAIN_53D38_H
#define MAIN_53D38_H

#include "common.h"

// this unit's .sdata
extern s32  D_800D273C;

// .sbss commons this unit reaches through $gp: the LZSS stream of func_80064EE0 and
// func_80065010
extern u8   *D_800D2E78;        // the ring buffer position
extern u8   *D_800D2EC8;        // the compressed data still to read
extern RECT D_800D2ED0;         // the VRAM rect of the next LoadImage
extern u8   *D_800D2EF4;        // the position in D_80105460
extern u16  D_800D2F96;         // the flag bits still to use
extern s32  D_800D2FBC;         // bytes in D_80105460
extern s32  D_800D2FC4;         // bytes per LoadImage
extern s32  D_800D3004;         // bytes still to expand

// read only by this unit's C so far (owners open)
extern u8   D_80105460[];       // the LZSS stream's output, loaded to VRAM by func_80065010

//
// 53D38.c
//
void func_80064958( RECT *r, u8 *src );
void func_80064C44( RECT *rect, u8 *src );
void func_80064DA8( s32 *src, u8 *dst, s32 size );
void func_80064EE0( RECT *rect, u8 *src, s32 size );
s32  func_80065010( void );

#endif /* MAIN_53D38_H */
