// 53710.h -- what 53710.c defines

#ifndef MAIN_53710_H
#define MAIN_53710_H

#include "common.h"

#include <stdarg.h>

// a state block at 0x800E10F8 (rest_bss, owner open; only this unit reaches it)
typedef struct {
    u8  unk_0;                  /* flags: 0x2, 0x4 (func_800653E0) */
    u8  unk_1;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s32 unk_8;
    s32 unk_C;
    u8  unk_10;
} UnkStruct_800E10F8;

// this unit's .bss: the texture page that func_800646E0 sets up
typedef struct {
    s16 unk_0;                  /* VRAM x */
    s16 unk_2;                  /* VRAM y */
    s32 unk_4;                  /* GetTPage of unk_0, unk_2 */
    s32 unk_8;                  /* u within the page */
    s32 unk_C;                  /* v within the page */
    s32 unk_10;
} UnkStruct_800DC9F8;

// this unit's .sdata
extern char *D_800D2738;        // the digits of func_80064330 and func_800643BC
extern s32  D_800D273C;

// this unit's .bss
extern UnkStruct_800DC9F8 D_800DC9F8;

// this unit's .sbss: the effect of func_80065310 and func_80065B20 (placeholder names, R7). The
// empty panel list D_800D29E0_panels (menu_window.h) shares D_800D29E0's address
extern s32  D_800D29E0;         // mode
extern s32  D_800D29E4;
extern s32  D_800D29E8;
extern s32  D_800D29EC;
extern s32  D_800D29F0;
extern s32  D_800D29F4;
extern s32  D_800D29F8;         // random phase, 0..127
extern s32  D_800D29FC;         // random direction, 1 or -1
extern s32  D_800D2A00;
extern s32  D_800D2A04;
extern s32  D_800D2A08;
extern s32  D_800D2A0C;
extern s32  D_800D2A10;
extern s32  D_800D2A14;
extern s32  D_800D2A18;
extern RECT D_800D2A1C;

// .sbss commons this unit reaches through $gp: the LZSS stream of func_80064EE0 and
// func_80065010
extern u8   D_800D2C94;         // also 10770, 1EEF4
extern u8   *D_800D2E78;        // the ring buffer position
extern u8   *D_800D2EC8;        // the compressed data still to read
extern RECT D_800D2ED0;         // the VRAM rect of the next LoadImage
extern u8   *D_800D2EF4;        // the position in D_80105460
extern u16  D_800D2F96;         // the flag bits still to use
extern s32  D_800D2FBC;         // bytes in D_80105460
extern s32  D_800D2FC4;         // bytes per LoadImage
extern s32  D_800D3004;         // bytes still to expand

// read only by this unit's C so far (owners open)
extern char D_8012D730[];       // func_8006440C's one-character string (%c and unknown
                                // conversions)
extern u8   D_80105460[];       // the LZSS stream's output, loaded to VRAM by func_80065010
extern char D_8012D744[];       // the last digit of the number buffer: func_80064330 and
                                // func_800643BC write the digits backwards from here
extern UnkStruct_800E10F8 D_800E10F8;
extern s16  D_800D2EBE;
extern u8   D_800D2D3C;

//
// 53710.c
//
char *func_80064330( s32 value, s16 base );
char *func_800643BC( u32 n, s16 base );
char *func_8006440C( char *dst, char *fmt, va_list ap );
void func_800646E0( s16 x, s16 y );
void *func_800647A0( u16 x, s16 y, u_long *ot, void *prim, char *fmt, ... );
void func_80064958( RECT *r, u8 *src );
void func_80064C44( RECT *rect, u8 *src );
void func_80064DA8( s32 *src, u8 *dst, s32 size );
void func_80064EE0( RECT *rect, u8 *src, s32 size );
s32  func_80065010( void );
void func_800652D4( void );
void func_80065310( s32 mode );
s32  func_800653D0( void );
void func_800654CC( void );
void func_800654E0( void );
s32  func_800657C8( void );
void func_800659B0( void );
void func_800656DC( s16 arg0, s16 arg1, u8 arg2, s32 arg3, s32 arg4 );

#endif /* MAIN_53710_H */
