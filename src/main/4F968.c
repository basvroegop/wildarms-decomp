// 4F968.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

u8 D_800D26F4 = 0;

// Rank letters, by rank (func_80060588)
char *D_800C8AE8[5] = { "O", "T", "D", "E", "?" };

s32 D_800D270C = 2;     // menu row count
s32 D_800D2710 = 2;     // visible rows
s32 D_800D2714 = 2;

// interim: "" is a string literal of func_8006062C and func_80060B94, which are still asm; it
// becomes the literal again once they are C
char D_800D2718[] = "";

// Window message handlers, run by func_800620B0
unkWindowHandler_t D_800C8AFC[6] = {
    func_800584F8, func_8006062C, func_80060B6C, func_80060B94, func_80061490, func_8005852C,
};

// interim: string literals of func_80061490, which is still asm
char D_800D271C[] = "%4d";
char D_800D2720[] = "%s%02d";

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
#ifdef NON_MATCHING
// not exact: page 5 (retail keeps &D_8012F754 in a register and keeps the D_8012F8B4 store before
// the rect stores, as if both were members of aggregates), where &D_80104E40 is set up on page 9,
// and &D_8010E700 hoisted out of the row loop (retail rebuilds it per row)
/*
================
func_8006062C

Opens a menu page: lays out the window for the page in unk_1C and fills the row lists.
================
*/
void func_8006062C( unkWindow_t *win )
{
    s32 count;
    s32 i;
    s32 rec;
    s32 j;
    u8 *row;

    win->unk_24 = 0;
    win->unk_22 = 0;
    win->unk_20 = ( win->unk_1C >> 24 ) & 0xF;

    switch ( win->unk_20 ) {
    case 0:
        win->unk_0.unk_8.x = 30;
        win->unk_0.unk_8.y = 64;
        win->unk_0.unk_8.w = 256;
        win->unk_0.unk_8.h = 144;
        D_800D270C = 1;
        D_800D2710 = 1;
        D_800D2714 = 1;
        break;

    case 1:
        win->unk_24 = D_80134268.unk_1;
        win->unk_0.unk_8.x = 120;
        win->unk_0.unk_8.y = 80;
        win->unk_0.unk_8.w = 128;
        win->unk_0.unk_8.h = 80;
        D_800D270C = 4;
        D_800D2710 = 4;
        D_800D2714 = 1;
        break;

    case 2:
        i = 1;
        win->unk_24 = D_80134268.unk_0;
        if ( D_800D2C4E & 0x22 ) {
            i = 3;
        }
        win->unk_0.unk_8.x = 120;
        win->unk_0.unk_8.y = 96;
        win->unk_0.unk_8.w = 144;
        win->unk_0.unk_8.h = ( i + 1 ) * 16;
        D_800D270C = i * 2;
        D_800D2710 = i;
        D_800D2714 = 2;
        break;

    case 3:
        win->unk_24 = D_80134268.unk_3;
        win->unk_0.unk_8.x = 120;
        win->unk_0.unk_8.y = 112;
        win->unk_0.unk_8.w = 112;
        win->unk_0.unk_8.h = 48;
        D_800D270C = 2;
        D_800D2710 = 1;
        D_800D2714 = 2;
        break;

    case 4:
        win->unk_24 = D_80134268.unk_2;
        win->unk_0.unk_8.x = 120;
        win->unk_0.unk_8.y = 128;
        win->unk_0.unk_8.w = 144;
        win->unk_0.unk_8.h = 64;
        D_800D270C = 4;
        D_800D2710 = 2;
        D_800D2714 = 2;
        break;

    case 5:
        D_800D2710 = 1;
        D_800D2714 = 1;
        D_800D270C = 0;
        D_8012F754 &= 0x7FFFFFFF;
        D_8012F8B4 &= 0x7FFFFFFF;
        win->unk_0.unk_8.x = 96;
        win->unk_0.unk_8.y = 96;
        win->unk_0.unk_8.w = 128;
        win->unk_24 = 0;
        win->unk_0.unk_8.h = 64;
        break;

    case 9:
    case 10:
        D_800D2710 = 10;
        D_800D2714 = 1;
        count = 0;
        if ( win->unk_20 == 10 ) {
            win->unk_0.unk_8.x = 148;
            win->unk_0.unk_8.y = 24;
            win->unk_0.unk_8.w = 128;
            win->unk_24 = 0;
            win->unk_0.unk_8.h = 176;
            for ( i = 0; i < 15; i++ ) {
                if ( ( func_80050E4C( i + 460 ) || ( D_800D2C4E & 0x22 ) )
                     && D_800186CC[i].unk_1 == ( D_800D2FB4 & 0x7F ) - 1 ) {
                    D_80104E40[count] = i + 1;
                    D_8010E700[count] = D_800186CC[i].unk_0;
                    count++;
                }
            }
        } else {
            win->unk_24 = D_80133DDE;
            win->unk_0.unk_8.x = 114;
            win->unk_0.unk_8.y = 32;
            win->unk_0.unk_8.w = 176;
            win->unk_0.unk_8.h = 176;
            row = D_80104E40;
            for ( i = 0; i < 128; i++ ) {
                D_8010E700[count] = i;
                *row = i + 1;
                for ( j = 0; D_8001879E[j] != 0xFF; j++ ) {
                    if ( D_8001879E[j] == i ) {
                        *row = 0;
                        break;
                    }
                }
                if ( *row ) {
                    if ( D_80133DDE == i ) {
                        win->unk_24 = count;
                    }
                    row++;
                    count++;
                }
            }
        }

        if ( win->unk_24 >= D_800D2710 ) {
            win->unk_22 = win->unk_24 - D_800D2710 / 2;
        }
        D_800D270C = count;
        for ( i = 0; i < D_800D2710; i++ ) {
            if ( i >= D_800D270C ) {
                func_800540F4( D_800D2718, 320, ( i + win->unk_22 ) % D_800D2710 * 16 + 288, 17, 0,
                               D_800D2558 | 0x300 );
            } else {
                func_800540F4( D_80018198[D_8010E700[i + win->unk_22]], 320,
                               ( i + win->unk_22 ) % D_800D2710 * 16 + 288, 17, 0,
                               D_800D2558 | 0x300 );
            }
        }
        break;
    }
    func_80057DEC( win, D_800D29E0, 0 );
}
#endif

/*
================
func_80060B6C
================
*/
void func_80060B6C( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/4F968", func_80060B94);

INCLUDE_RODATA("asm/main/nonmatchings/4F968", D_800118D8);

INCLUDE_ASM("asm/main/nonmatchings/4F968", func_80061490);

/*
================
func_800620B0

Window message dispatcher: runs handler msg of D_800C8AFC. Every menu module ends in one of
these; the others pass a rect list at the start of their own .data, which here is the address
of D_800C8AE8.
================
*/
void func_800620B0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    // interim: the empty rect list (count 0) has no symbol of its own; retail passes the start of
    // this unit's .data, which is D_800C8AE8 (possibly a zero-length RECT array defined there)
    D_800C8AFC[msg]( win, arg2, arg3, D_800D29E0, (RECT *)D_800C8AE8, 0, 2 );
}

/*
================
func_8006210C

First callback of the 515FC menu table (D_800C8B14).
================
*/
void func_8006210C( unkWindow_t *win, s32 arg1, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 numRects, s32 arg6, s32 page )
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
void func_800621F4( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0, 0 );
}
