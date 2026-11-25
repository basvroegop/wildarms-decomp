// 4F968.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

/*
================
func_80060588

Rank letter for n: 0-1, 2-34, 35-74, 75-115, 116 and up.
================
*/
char *func_80060588( s32 n )
{
    s32 rank;

    if ( n < 2 ) {
        rank = 0;
    } else if ( n < 35 ) {
        rank = 1;
    } else if ( n < 75 ) {
        rank = 2;
    } else if ( n < 116 ) {
        rank = 3;
    } else {
        rank = 4;
    }
    return D_800C8AE8[rank];
}

/*
================
func_800605D8

1-based position of n inside its rank (see func_80060588).
================
*/
s32 func_800605D8( s32 n )
{
    if ( n >= 2 ) {
        if ( n < 35 ) {
            n -= 2;
        } else if ( n < 75 ) {
            n -= 35;
        } else if ( n < 116 ) {
            n -= 75;
        } else {
            n -= 116;
        }
    }
    return n + 1;
}

INCLUDE_ASM("asm/main/nonmatchings/4F968", func_8006062C);

/*
================
func_80060B6C
================
*/
void func_80060B6C( UnkStruct_8006062C *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/4F968", func_80060B94);

INCLUDE_RODATA("asm/main/nonmatchings/4F968", D_800118D8);

INCLUDE_ASM("asm/main/nonmatchings/4F968", func_80061490);

INCLUDE_ASM("asm/main/nonmatchings/4F968", func_800620B0);

INCLUDE_ASM("asm/main/nonmatchings/4F968", func_8006210C);

/*
================
func_800621F4
================
*/
void func_800621F4( UnkStruct_8006062C *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}
