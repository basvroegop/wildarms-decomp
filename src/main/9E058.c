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

#ifdef NON_MATCHING
// NON_MATCHING: same calls and branches; 4 bytes short, from the rebinding block on: register
// and address-order differences (retail holds the D_800DD5D0 base in $t0 and the found bit in
// $a3, and builds the slot address as row + base, then column + that). Class: register/schedule
// (permuter candidate) after a lifetime pass on slot and the loop pointers.
/*
================
func_800AF0F4

The pad input of the panel: moves the cursor (rows 0..7, columns 0..1), binds the pressed
button to the entry under the cursor (taking it off the entry that had it), resets the bindings
(row 6) or applies them to D_800C7654 (row 7, refused while an entry has none)
================
*/
void func_800AF0F4( s32 pad )
{
    s32     i;
    s32     j;
    s32     bit;
    s32     *slot;

    if ( D_800D2B84 == 8 ) {
        D_800D2B84 = 7;
        return;
    }
    if ( pad & 0x4000 ) {
        if ( --D_800D2B84 < 0 ) {
            D_800D2B84 = 0;
        } else {
            func_800641E0( 0 );
        }
    }
    if ( pad & 0x8000 ) {
        if ( ++D_800D2B84 >= 8 ) {
            D_800D2B84 = 7;
        } else {
            func_800641E0( 0 );
        }
        if ( D_800D2B84 >= 6 ) {
            D_800D2B80 = 0;
        }
    }
    if ( pad & 0x10000 ) {
        if ( --D_800D2B80 < 0 ) {
            D_800D2B80 = 0;
        } else {
            func_800641E0( 0 );
        }
    }
    if ( ( pad & 0x20000 ) && D_800D2B84 < 6 ) {
        if ( ++D_800D2B80 >= 2 ) {
            D_800D2B80 = 1;
        } else {
            func_800641E0( 0 );
        }
    }
    if ( D_800D2FF4 != 0 && D_800D2FF4 < 0x1000 && D_800D2B84 < 6 ) {
        func_800641E0( 1 );
        bit = func_800AEFA8( D_800D2FF4 );
        slot = &D_800DD5D0[D_800D2B84][D_800D2B80];
        if ( *slot == bit ) {
            *slot = 0;
            return;
        }
        if ( D_800D2B84 < 5 ) {
            for ( i = 0; i < 5; i++ ) {
                for ( j = 0; j < 2; j++ ) {
                    if ( D_800DD5D0[i][j] == bit ) {
                        D_800DD5D0[i][j] = D_800DD5D0[D_800D2B84][D_800D2B80];
                    }
                }
            }
        } else {
            for ( j = 0; j < 2; j++ ) {
                if ( D_800DD5D0[5][j] == bit ) {
                    D_800DD5D0[5][j] = *slot;
                }
            }
        }
        D_800DD5D0[D_800D2B84][D_800D2B80] = bit;
    }
    if ( ( pad & 0x200000 ) && D_800D2B84 == 6 ) {
        func_800641E0( 1 );
        for ( i = 0; i < 6; i++ ) {
            for ( j = 0; j < 2; j++ ) {
                D_800DD5D0[i][j] = func_800AEFA8( D_800CAD20[i][j] );
            }
        }
    }
    if ( ( pad & 0x280000 ) && D_800D2B84 == 7 ) {
        if ( pad & 0x200000 ) {
            for ( i = 0; i < 6; i++ ) {
                if ( D_800DD5D0[i][0] == 0 && D_800DD5D0[i][1] == 0 ) {
                    func_800641E0( 3 );
                    return;
                }
            }
            func_800641E0( 1 );
            for ( i = 0; i < 6; i++ ) {
                for ( j = 0; j < 2; j++ ) {
                    if ( D_800DD5D0[i][j] != 0 ) {
                        D_800C7654[D_800CAD14[i]][j] = 1 << ( D_800DD5D0[i][j] - 1 );
                    } else {
                        D_800C7654[D_800CAD14[i]][j] = 0;
                    }
                }
            }
        } else {
            func_800641E0( 2 );
        }
        func_800A6DE8();
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/9E058", func_800AF0F4);
#endif

INCLUDE_ASM("asm/main/nonmatchings/9E058", func_800AF580);
