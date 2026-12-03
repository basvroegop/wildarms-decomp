// 48D0C.c -- purpose open (placeholder unit name, R7): the party menu frame and its first window
// (boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;
UnkStruct_800D2E04 D_800D2E0C;

/*
================
func_8005992C

Fills D_800D2D00 with character ids 0..2 in party order (-1 for an absent one) and returns
the entry of the party leader
================
*/
s32 func_8005992C( void )
{
    s32 n;
    s32 leader;
    s32 id;
    s32 i;

    n = 0;
    leader = 0;
    for ( id = 0; id < 3; id++ ) {
        if ( D_800D2E12 != 0 || func_80050E4C( 0x1F7 ) != 0 ) {
            D_800D2D00[n++] = id;
            leader = D_80133DD8.unk_8.unk_0[0];
        } else {
            D_800D2D00[n] = -1;
            for ( i = 0; i < D_800D2E68; i++ ) {
                if ( D_80133DD8.unk_8.unk_0[i] == id ) {
                    if ( i == 0 ) {
                        leader = n;
                    }
                    D_800D2D00[n++] = id;
                }
            }
        }
    }
    return leader;
}

s16 D_800C892C[3][2] = {
    { 24, 32 },
    { 12, 16 },
    { 0, 0 }
};

/*
================
func_80059A3C

Runs the party menu for one frame (the twin of 472B0's func_80058A98 for the record D_800D2E0C):
state 0 opens the n party windows (three in the flag-0x1F7 case, else the party size) on pad
0x8000000, placed by the party size; state 1 hands the pad to the active window, picks the
character (func_80030568) or cancels, and moves the cursor with 0x4000/0x8000. Returns the pad
bits left over
================
*/
s32 func_80059A3C( s32 pad )
{
    unkWindow_t *win;
    s32 n;
    s32 i;
    s32 ok;

    if ( !( D_800D2C50 & 0x20000000 ) ) {
        if ( D_800D2E12 != 0 || func_80050E4C( 0x1F7 ) != 0 ) {
            n = 3;
        } else {
            n = D_800D2E68;
        }
        D_800D2C6C = &D_800D2E0C;
        switch ( D_800D2C6C->unk_0 ) {
        case 0:
            if ( func_80058A08() == 0 ) {
                break;
            }
            if ( D_800D2E12 == 0
                 && ( ( D_800D2C50 & 0x60000006 ) || D_800D2C38 != 0 || D_8010DFB8.unk_D4 != 0
                      || ( D_800D25FA | D_800D25FC ) != 0 || D_800D2638 != 0
                      || D_80133DD8.unk_410->unk_14A.unk_0 != 0 || D_800D2D44 != 0
                      || D_80133DD8.unk_410->unk_F2 != 0
                      || ( D_80133DD8.unk_410->unk_60.unk_0 != 0
                           && D_80133DD8.unk_410->unk_60.unk_2 != 3 ) ) ) {
                if ( D_800D2C4F != 0 && ( pad & 0x8000000 ) ) {
                    func_80024F48();
                }
                break;
            }
            if ( !( pad & 0x8000000 ) && D_800D2E12 == 0 ) {
                break;
            }
            D_800D2C6C->unk_2 = func_8005992C();
            D_800D2C50 |= 0x8000004;
            D_800D2C6C->unk_0 = 1;
            for ( i = 0; i < n; i++ ) {
                win = &D_8012F738[9 + i];
                win->unk_1C = ( i == D_800D2C6C->unk_2 ) ? 0xC0000000 : 0x80000000;
                win->unk_18( 1, win, 0, 0, D_800D2D00[i] );
                // the y adds the same first entry of the row as the x (retail reads offset 0 for
                // both). The row is dereferenced (*row): written [n - 1][0], GCC keeps an addiu -1
                // that retail folds into the table address
                win->unk_0.unk_8.x = D_800C885C[9 + i].unk_0.x
                                     + ( ( D_800D2E12 != 0 || func_80050E4C( 0x1F7 ) != 0 )
                                             ? 0 : *D_800C892C[n - 1] );
                win->unk_0.unk_8.y = D_800C885C[9 + i].unk_0.y
                                     + ( ( D_800D2E12 != 0 || func_80050E4C( 0x1F7 ) != 0 )
                                             ? 0 : *D_800C892C[n - 1] );
            }
            func_800641E0( 0x18 );
            break;
        case 1:
            D_800D2CB4 &= ~0x4;
            for ( i = 0; i < D_800D2660; i++ ) {
                win = D_8012F978[D_8012FA18[i]];
                if ( !( win->unk_1C & 0x40000000 ) ) {
                    continue;
                }
                win->unk_18( 3, win );
                if ( pad & 0x8280000 ) {
                    ok = 1;
                    if ( pad & 0x8200000 ) {
                        if ( func_80050E4C( D_800D2D00[D_800D2C6C->unk_2] + 0x1F4 ) != 0 ) {
                            func_800641E0( 3 );
                            ok = 0;
                        } else {
                            func_800641E0( 1 );
                            D_8010DFB8.unk_12C = D_800D2D00[D_800D2C6C->unk_2];
                            func_80030568( D_800D2D00[D_800D2C6C->unk_2] );
                            pad &= ~0x28200000;
                        }
                    } else {
                        func_800641E0( 0x19 );
                        D_8010DFB8.unk_12C = D_80133DD8.unk_8.unk_0[0];
                    }
                    if ( ok ) {
                        D_800D2C6C->unk_0 = 0;
                        D_800D2C50 &= ~0x8000005;
                        for ( i = 0; i < D_800D2660; i++ ) {
                            win = D_8012F978[D_8012FA18[i]];
                            if ( win->unk_1C & 0x80000000 ) {
                                win->unk_1C &= 0x3FFFFFFF;
                                win->unk_18( 2, win );
                            }
                        }
                        pad = 0;
                        D_800D2E12 = 0;
                    }
                }
                if ( pad & 0xC000 ) {
                    for ( i = 0; i < D_800D2660; i++ ) {
                        win = D_8012F978[D_8012FA18[i]];
                        if ( win->unk_1C & 0x40000000 ) {
                            win->unk_1C &= ~0x40000000;
                        }
                    }
                    if ( ( pad & 0x4000 ) && D_800D2C6C->unk_2 > 0 ) {
                        D_800D2C6C->unk_2--;
                        func_800641E0( 0 );
                    }
                    if ( ( pad & 0x8000 ) && D_800D2C6C->unk_2 < n - 1 ) {
                        D_800D2C6C->unk_2++;
                        func_800641E0( 0 );
                    }
                    for ( i = 0; i < n; i++ ) {
                        win = &D_8012F738[9 + i];
                        win->unk_1C = ( i == D_800D2C6C->unk_2 ) ? 0xC0000000 : 0x80000000;
                        win->unk_18( 1, win, 0, 0, D_800D2D00[i] );
                    }
                }
                break;
            }
            D_800D2CB4 |= 0x4;
            break;
        }
        if ( D_800D2C50 & 0x4 ) {
            D_800D2C50 |= 0x8000000;
        }
    }
    return pad;
}

/*
================
func_8005A164

Window handler 1 (open)
================
*/
void func_8005A164( unkWindow_t *win )
{
    win->unk_20 = 0;
    if ( win->unk_1C & 0x100 ) {
        win->unk_20 = 900;
        win->unk_22 = 0;
        win->unk_24[0] = D_800D2C58->unk_2;
    }
    if ( win->unk_1C & 0x200 ) {
        win->unk_20 = 902;
        win->unk_22 = 0;
        win->unk_24[1] = 0;
    }
    func_80057DEC( win, D_800DC8D8, 2 );
}

/*
================
func_8005A1E0

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005A1E0( unkWindow_t *win )
{
    func_80057E68( win, D_800DC8D8, 2 );
}

/*
================
func_8005A208

Window handler 3 (update): modes 900/901 pick a party slot, 902/903 pick a second one
================
*/
s32 func_8005A208( unkWindow_t *win )
{
    s32 result;

    result = 0;
    switch ( win->unk_20 ) {
    case 900:
        D_800D2C58->unk_2 = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2E68, 3, 1, 0 ) ) {
        case 1:
            D_800D2C88 = 1;
            switch ( win->unk_28 ) {
            case 3:
                result = 0x40003;
                break;
            case 4:
                result = 0x40004;
                break;
            case 6:
                result = 0x40006;
                break;
            case 7:
                result = 0x40007;
                break;
            default:
                result = 0x80000;
                break;
            }
            if ( result != 0 ) {
                win->unk_20 = 901;
            }
            break;
        case 2:
            win->unk_20 = 0;
            result = 0x10000;
            break;
        case 3:
            break;
        }
        break;
    case 901:
        win->unk_20 = 900;
        break;
    case 902:
        D_800D2C58->unk_4 = win->unk_24[1];
        switch ( func_80057FF0( win, D_800D2E68, 3, 1, 1 ) ) {
        case 1:
            result = 0x80000;
            win->unk_20 = 903;
            break;
        case 2:
            D_800D2C58->unk_4 = -1;
            result = 0x10000;
            win->unk_20 = ( win->unk_28 != 1 ) ? 901 : 0;
            break;
        case 3:
            break;
        }
        break;
    case 903:
        win->unk_20 = 902;
        break;
    }
    return result;
}

// interim: the .sdata literals of func_8005A3EC, named while it is still asm (its C will
// use them as string literals)
char D_800D267C[] = "%8s";
char D_800D2680[] = "%2d";
char D_800D2684[] = "%4d/%4d";
char D_800D268C[] = "%3d";
char D_800D2690[] = "%7ld";

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005A3EC);

RECT D_800C8938[2] = {
    { 0, 0, 128, 160 },
    { 0, 160, 128, 32 }
};

unkWindowHandler_t D_800C8948[6] = {
    func_800584F8,
    func_8005A164,
    func_8005A1E0,
    func_8005A208,
    func_8005A3EC,
    func_8005852C
};

/*
================
func_8005AF50

Window message dispatcher: runs handler msg of D_800C8948
================
*/
void func_8005AF50( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8948[msg]( win, arg2, arg3, D_800DC8D8, D_800C8938, 2, 2 );
}
