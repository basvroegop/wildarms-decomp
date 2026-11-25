// 9E058.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

RECT    D_800D29B4 = { 48, 40, 224, 160 };

s16     D_800D2B80;                 /* .sbss: this unit reaches them through $gp */
s16     D_800D2B84;

INCLUDE_ASM("asm/main/nonmatchings/9E058", func_800AEC78);

/*
================
func_800AEFA8

The number of the lowest set bit of mask, 1..31; 0 if none of bits 0..30 is set
================
*/
s32 func_800AEFA8( s32 mask )
{
    s32     i;

    for ( i = 0; i < 31; i++ ) {
        if ( ( mask >> i ) & 1 ) {
            return i + 1;
        }
    }
    return 0;
}

/*
================
func_800AEFD8

Opens the panel at D_800D29B4 and takes the bit numbers of the D_800C7654 masks of the six
entries of D_800CAD14
================
*/
void func_800AEFD8( void )
{
    s32     i;
    s32     j;

    D_800D29B4.x = 48;
    D_800D29B4.y = 40;
    D_800D29B4.w = 224;
    D_800D29B4.h = 160;
    func_8005530C( &D_800DFF40, &D_800D29B4, 8 );
    D_800D2B80 = 0;
    D_800D2B84 = 8;
    for ( i = 0; i < 6; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            D_800DD5D0[i][j] = func_800AEFA8( D_800C7654[D_800CAD14[i]][j] );
        }
    }
}

/*
================
func_800AF0CC
================
*/
void func_800AF0CC( void )
{
    func_8005537C( &D_800DFF40 );
}

INCLUDE_ASM("asm/main/nonmatchings/9E058", func_800AF0F4);

INCLUDE_ASM("asm/main/nonmatchings/9E058", func_800AF580);
