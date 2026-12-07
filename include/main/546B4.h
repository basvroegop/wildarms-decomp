// 546B4.h -- what 546B4.c defines

#ifndef MAIN_546B4_H
#define MAIN_546B4_H

#include "common.h"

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
extern SVECTOR D_800D2A1C;     // the tiles' rotation (mode 1)
extern MATRIX  D_800DCA08;     // its matrix (.bss)

// .sbss commons this unit reaches through $gp
extern u8   D_800D2C94;         // also 10770, 1EEF4

// read only by this unit's C so far (owners open)
extern UnkStruct_800E10F8 D_800E10F8;
extern s16  D_800D2EBE;
extern u8   D_800D2D3C;

//
// 546B4.c
//
void func_800652D4( void );
void func_80065310( s32 mode );
s32  func_800653D0( void );
void func_800653E0( void );
void func_800654CC( void );
void func_800654E0( void );
s32  func_800657C8( void );
void func_800659B0( void );
void func_80065B20( u_long *ot, s32 buf );    // main passes ot[4] and the buffer
void func_800656DC( s16 arg0, s16 arg1, u8 arg2, s32 arg3, s32 arg4 );

#endif /* MAIN_546B4_H */
