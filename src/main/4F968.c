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

/*
================
func_800620B0

Dispatcher for this module's menu callbacks (D_800C8AFC). Every menu module ends in one of
these; the others pass a rect list at the start of their own .data, which here is the address
of D_800C8AE8.
================
*/
s32 func_800620B0( s32 page, UnkStruct_8006062C *win, s32 arg1, s32 arg2 )
{
    // the rect list is empty (count 0); it has no symbol of its own until 4F968's .data is in C
    return D_800C8AFC[page]( win, arg1, arg2, D_800D29E0, (UnkStruct_80057D28 *)D_800C8AE8, 0, 2 );
}

/*
================
func_8006210C

First callback of the 515FC menu table (D_800C8B14).
================
*/
void func_8006210C( UnkStruct_8006062C *win, s32 arg1, s32 arg2, UnkStruct_8005537C *children,
                    UnkStruct_80057D28 *rects, s32 numRects, s32 arg6, s32 page )
{
    char *str;

    win->unk_20 = page;
    win->unk_24 = D_80133DEC[win->unk_20].unk_0;
    win->unk_26 = -1;
    func_80057DEC( win, D_800D29E0, 0 );

    func_80050E4C( win->unk_20 + 500 );
    if ( func_80050E4C( win->unk_20 + 500 ) ) {
        str = D_80017FAC[1];
    } else {
        str = D_80018198[D_8013420C[win->unk_20]];
    }
    func_800540F4( str, 320, win->unk_20 * 16 + 288, 15, 0, 0x303 );
}

/*
================
func_800621F4
================
*/
void func_800621F4( UnkStruct_8006062C *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}
