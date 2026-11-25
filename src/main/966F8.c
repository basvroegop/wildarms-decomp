// 966F8.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

u_long  *D_800D3000;                /* .sbss common: this unit reaches it through $gp */

/*
================
func_800A7318

Loads an image to VRAM and waits for it
================
*/
void func_800A7318( u_long *data, s16 x, s16 y, s16 w, s16 h )
{
    RECT    rect;

    setRECT( &rect, x, y, w, h );
    LoadImage( &rect, data );
    DrawSync( 0 );
}

/*
================
func_800A735C

Stores an image from VRAM and waits for it
================
*/
void func_800A735C( u_long *data, s16 x, s16 y, s16 w, s16 h )
{
    RECT    rect;

    setRECT( &rect, x, y, w, h );
    StoreImage( &rect, data );
    DrawSync( 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/966F8", func_800A73A0);

/*
================
func_800A7910
================
*/
s32 func_800A7910( void )
{
    D_800D3000 = D_80110630;
    return D_80111AE2;
}

/*
================
func_800A792C

Opens the three panels
================
*/
void func_800A792C( void )
{
    func_8005529C( &D_800DD468, 0, &D_800D2930, 8 );
    func_8005529C( &D_800DD480, 0, &D_800D2938, 8 );
    func_8005529C( &D_800DD498, 0, &D_800D2940, 8 );
}

INCLUDE_ASM("asm/main/nonmatchings/966F8", func_800A7998);

INCLUDE_RODATA("asm/main/nonmatchings/966F8", D_8001F0A8);

INCLUDE_ASM("asm/main/nonmatchings/966F8", func_800A7D28);

INCLUDE_ASM("asm/main/nonmatchings/966F8", func_800A7FA0);

INCLUDE_ASM("asm/main/nonmatchings/966F8", func_800A7FF0);

INCLUDE_ASM("asm/main/nonmatchings/966F8", func_800A8224);
