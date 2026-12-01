// 48D0C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E28;
s16 D_800D2E68;
s32 D_800D2F4C;
s32 D_800D2E80;
s32 D_800D2E94;
s16 D_800D2D50;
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

/*
================
func_8005AFAC

Returns 0 if entry id is currently unavailable, else 1
================
*/
s32 func_8005AFAC( s32 id )
{
    s32 ok;

    ok = 1;
    switch ( id ) {
    case 0x14:
        if ( D_800D2FB4 == 0 ) {
            ok = 0;
        }
        break;
    case 0xF2:
        if ( !( D_800D2FB4 & 1 ) || D_80133DD8.unk_410->unk_12 != 0 ) {
            ok = 0;
        }
        break;
    }
    return ok;
}

/*
================
func_8005B028

Window handler 1 (open)
================
*/
void func_8005B028( unkWindow_t *win )
{
    win->unk_20 = 100;
    win->unk_22 = D_800D2C58->unk_A;
    win->unk_24[0] = D_800D2C58->unk_C;
    func_80057DEC( win, D_800D29E0_panels, 0 );
    func_80045B58( win );
    D_800D2F88 = D_800D2E80 = ( win->unk_0.unk_8.h - 16 ) / 12 * 2;
}

/*
================
func_8005B0B8

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005B0B8( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_8005B0E0

Window handler 3 (update): the D_8010E6C0 list. Mode 100 picks an entry, mode 101 picks a
second one: the same entry is used, another one swaps the two in D_80133DD8.unk_174/unk_274
================
*/
s32 func_8005B0E0( unkWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    s32 b;
    s32 id;
    s32 n;
    u8 idB;
    u8 countB;
    char *text;

    refresh = 0;
    D_800D2C58->unk_A = win->unk_22;
    cursor = -1;
    D_800D2C58->unk_C = win->unk_24[0];
    changed = 0;
    D_800D2C58->unk_8 = D_8010E6C0[win->unk_24[0]];
    result = 0;
    switch ( win->unk_20 ) {
    case 100:
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / 2, 2, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            win->unk_20 = 101;
            D_800D2C88 = 1;
            win->unk_24[1] = win->unk_24[0];
            break;
        case 2:
            win->unk_20 = 103;
            result = 0x40002;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
        break;
    case 101:
        prev = win->unk_24[1];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / 2, 2, 1 ) ) {
        case -1:
            cursor = win->unk_24[1];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( win->unk_24[0] == win->unk_24[1] ) {
                win->unk_20 = 102;
                if ( D_80104E00[win->unk_24[0]] != 0 && func_80047048( id = D_8010E6C0[win->unk_24[0]] ) != 0
                     && func_8005AFAC( id ) != 0 ) {
                    if ( id == 25 || id == 26 ) {
                        n = func_8003050C( id - 25 );
                        if ( n != 0 ) {
                            result = 0x68003;
                            D_800D2C88 = 1;
                            D_800D2C58->unk_2 = n - 1;
                        } else {
                            D_800D2C88 = 3;
                        }
                    } else if ( func_80047090( id ) != 0 ) {
                        D_800D2C88 = 1;
                        result = 0x40200;
                        if ( func_80047090( id ) & 8 ) {
                            result = 0x40600;
                        }
                    } else {
                        result = 0x280000;
                    }
                } else {
                    D_800D2C88 = 3;
                }
            } else {
                D_800D2C88 = 1;
                win->unk_20 = 100;
                b = win->unk_24[1];
                idB = D_80133DD8.unk_174[b];
                countB = D_80133DD8.unk_274[b];
                D_80133DD8.unk_174[b] = D_80133DD8.unk_174[win->unk_24[0]];
                D_80133DD8.unk_274[win->unk_24[1]] = D_80133DD8.unk_274[win->unk_24[0]];
                D_80133DD8.unk_174[win->unk_24[0]] = idB;
                D_80133DD8.unk_274[win->unk_24[0]] = countB;
                refresh = 1;
                win->unk_24[0] = win->unk_24[1];
            }
            break;
        case 2:
            win->unk_20 = 100;
            win->unk_24[0] = win->unk_24[1];
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
        break;
    case 102:
    case 103:
        win->unk_20 = 100;
        break;
    }
    if ( refresh ) {
        func_80045B58( win );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        if ( D_80104E00[cursor] != 0 ) {
            text = D_80012B18[D_8010E6C0[cursor]];
        } else {
            text = NULL;
        }
        func_8005715C( text, changed, win->unk_0.unk_8.x,
                       win->unk_0.unk_8.y + win->unk_0.unk_8.h - 32, win->unk_0.unk_8.w, 32, 10 );
        D_800D2F88 = D_800D2E80 - 4;
        if ( cursor - win->unk_22 >= D_800D2F88 ) {
            win->unk_22 += 2;
        }
    } else {
        func_80057208();
        D_800D2F88 = D_800D2E80;
    }
    return result;
}

/*
================
func_8005B55C

Returns value, halved when entry index of D_8010E6C0 is unavailable
================
*/
s32 func_8005B55C( s32 index, s32 value )
{
    s32 id;

    id = D_8010E6C0[index];
    if ( D_800D2C50 & 0x40000000 ) {
        if ( func_8007E640( index ) == 0 || func_800950E4( id ) == 0 ) {
            value /= 2;
            return value;
        }
    } else {
        if ( func_80047048( id ) == 0 || func_8005AFAC( id ) == 0 ) {
            value /= 2;
            return value;
        }
    }
    return value;
}

// interim: the .sdata literal of func_8005B5F8, named while it is still asm (its draft below
// uses the literal)
char D_800D2698[] = "%2d";

#ifdef NON_MATCHING
/*
================
func_8005B5F8

Window handler 4 (draw): two columns of D_8010E6C0 entries from row unk_22 with icon, count and
name, the scroll bar and the cursors
================
*/
void func_8005B5F8( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    s32 shade;
    s32 height;
    s32 i;
    s32 slot;
    s32 id;
    s32 count;
    s32 x;
    s32 y;
    s32 w;

    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.unk_6;
        if ( win->unk_20 < 103 ) {
            height = ( D_800D2F88 - 2 ) / 2 * 12;
            func_80057A7C( ( win->unk_20 == 100 ? win->unk_24[0] : win->unk_24[1] ) * height
                           / ( D_800D2D5A - 1 ) + 12 );
        }
        for ( i = 0; i < D_800D2F88; i++ ) {
            slot = i + win->unk_22;
            if ( D_80104E00[slot] != 0 && slot < 256 ) {
                id = D_8010E6C0[slot];
                panel->unk_6 = func_8005B55C( slot, shade );
                func_80057310( ( ( i % 2 ) << 7 ) | 12, i / 2 * 12 + 12, 12, 12, id % 20 * 12,
                               id / 20 * 12, D_80011C3C[id]->unk_0 * 16, 0x1F3 );
            }
        }
        // R36 guess: retail counts on to D_800D2E80 here with an empty body (code compiled out)
        for ( ; i < D_800D2E80; i++ ) {
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = 8;
        for ( i = 0; i < D_800D2F88; i++ ) {
            if ( D_80104E00[i + win->unk_22] != 0 && i + win->unk_22 < 256 ) {
                panel->unk_6 = func_8005B55C( i + win->unk_22, shade );
                if ( D_800D2C50 & 0x40000000 ) {
                    count = func_8007E640( i + win->unk_22 );
                } else {
                    count = D_80104E00[i + win->unk_22];
                }
                func_80057704( ( ( i % 2 ) << 7 ) | 116, i / 2 * 12 + 13, D_800D2558, 0, "%2d", count );
            }
        }
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < D_800D2F88; i++ ) {
            if ( D_80104E00[i + win->unk_22] != 0 && i + win->unk_22 < 256 ) {
                id = D_8010E6C0[i + win->unk_22];
                panel->unk_6 = func_8005B55C( i + win->unk_22, shade );
                func_80057704( ( ( i % 2 ) << 7 ) | 24, i / 2 * 12 + 13, D_800D2558, 0,
                               D_80011C3C[id]->unk_1 );
            }
        }
        func_80057424( 0x3C0, 0x100 );
        panel->unk_6 = shade;
        x = ( ( ( win->unk_24[0] - win->unk_22 ) % 2 ) << 7 ) + 10;
        y = ( win->unk_24[0] - win->unk_22 ) / 2 * 12 + 12;
        w = 124;
        if ( win->unk_20 == 100 ) {
            func_800574CC( x, y, w, 12, 2 );
        }
        if ( win->unk_20 == 101 ) {
            if ( win->unk_24[0] >= win->unk_22 && win->unk_24[0] < win->unk_22 + D_800D2E80 ) {
                func_800574CC( x, y, w, 12, 1 );
            }
            x = ( ( ( win->unk_24[1] - win->unk_22 ) % 2 ) << 7 ) + 10;
            y = ( win->unk_24[1] - win->unk_22 ) / 2 * 12 + 12;
            func_800574CC( x, y, w, 12, 2 );
        }
        if ( win->unk_20 == 102 ) {
            func_800574CC( x, y, w, 12, 1 );
        }
    }
}
#else
// Not matched (register/frame: the call set, CFG and loops match. Left: retail keeps the
// entry id (loops 1, 3) and the count (loop 2) in one pseudo, and x, y in the same registers as
// i and that pseudo; reusing i and id for them (R30) brings it to the frame and one move. Retail's
// frame is also 8 bytes larger, one more dead pseudo (see func_8005D658). Open: the local census
// or helper that explains both.)
INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005B5F8);
#endif

RECT D_800C8960_rects[] = {};
unkWindowHandler_t D_800C8960[6] = {
    func_800584F8,
    func_8005B028,
    func_8005B0B8,
    func_8005B0E0,
    func_8005B5F8,
    func_8005852C
};

/*
================
func_8005BB6C

Window message dispatcher: runs handler msg of D_800C8960 (no panels, no rects)
================
*/
void func_8005BB6C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8960[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8960_rects, 0, 2 );
}

/*
================
func_8005BBC8

Window handler 1 (open)
================
*/
void func_8005BBC8( unkWindow_t *win )
{
    win->unk_20 = 5;
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800D29E0_panels, 0 );
}

/*
================
func_8005BC00

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005BC00( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_8005BC28

Window handler 3 (update): runs the cursor and shows the help line of the entry under it
================
*/
s32 func_8005BC28( unkWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;

    cursor = -1;
    changed = 0;
    result = 0;
    if ( win->unk_20 == 5 ) {
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, 2, 2, 1, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            D_800D2C88 = 1;
            result = 0x20000;
            if ( win->unk_24[0] != 0 ) {
                func_80045D3C();
                func_80045E74();
                func_80045DC8();
                func_80045B58( win );
                win->unk_24[0] = 0;
            }
            break;
        case 2:
            result = 0x100000;
            break;
        }
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        func_8005715C( D_80017EF4[cursor], changed, 24, 190, 272, 32, 8 );
        return result;
    }
    func_80057208();
    return result;
}

/*
================
func_8005BDA8

Window handler 4 (draw): the two entries of D_80017D70 with their icons, and the cursor
================
*/
void func_8005BDA8( unkWindow_t *win, u_long *ot )
{
    s32 i;

    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        for ( i = 0; i < 2; i++ ) {
            func_80057310( 10, i * 20 + 16, 12, 12, D_80017D70[i]->unk_0 * 12,
                           D_80017D70[i]->unk_1 * 12, D_80017D70[i]->unk_2 * 16, 0x1F3 );
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = -8;
        for ( i = 0; i < 2; i++ ) {
            func_80057704( 22, i * 20 + 17, D_800D2558, 0, D_80017D70[i]->unk_3 );
        }
        func_80057424( 0x3C0, 0x100 );
        func_800574CC( 8, win->unk_24[0] * 20 + 16, 90, 12, 2 );
    }
}

RECT D_800C8978_rects[] = {};
unkWindowHandler_t D_800C8978[6] = {
    func_800584F8,
    func_8005BBC8,
    func_8005BC00,
    func_8005BC28,
    func_8005BDA8,
    func_8005852C
};

/*
================
func_8005BF18

Window message dispatcher: runs handler msg of D_800C8978 (no panels, no rects)
================
*/
void func_8005BF18( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8978[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8978_rects, 0, 2 );
}

/*
================
func_8005BF74

Returns 0 if entry id is currently unavailable, else 1
================
*/
s32 func_8005BF74( s32 id )
{
    s32 ok;

    ok = 1;
    switch ( id ) {
    case 0x0E:
        if ( D_8012D108.unk_28->unk_10 == 0 ) {
            ok = 0;
        }
        if ( func_80058A08() == 0 ) {
            ok = 0;
        }
        if ( D_80133DD8.unk_410->unk_60.unk_0 != 0 ) {
            ok = 0;
        }
        break;
    case 0x23:
        if ( D_80133DD8.unk_410->unk_12 != 0 ) {
            ok = 0;
        }
        break;
    case 0x2F:
        if ( D_800D2FB4 == 0 || D_80133DD8.unk_410->unk_12 != 0 ) {
            ok = 0;
        }
        break;
    }
    return ok;
}

/*
================
func_8005C054

Empty in retail; func_8005C130 calls it with a character id and a row
================
*/
void func_8005C054( s32 id, s32 arg1 )
{
}

/*
================
func_8005C05C
================
*/
s32 func_8005C05C( unkWindow_t *win )
{
    s32 pos;

    if ( D_800D2C50 & 0x40000000 ) {
        if ( win->unk_20 == 200 ) {
            pos = win->unk_24[0];
        } else {
            pos = win->unk_24[1];
        }
        if ( pos < win->unk_22 || pos >= win->unk_22 + D_800D2E94 ) {
            win->unk_22 = pos & ~1;
        }
        if ( win->unk_1C & 0x8000 ) {
            return 0;
        }
        return D_80134BD8.unk_0[D_800D2C58->unk_2];
    }
    return D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
}

#ifdef NON_MATCHING
/*
================
func_8005C130

Window handler 1 (open)
================
*/
void func_8005C130( unkWindow_t *win )
{
    s32 scale;
    s16 mode;

    if ( func_8005C05C( win ) != 0 ) {
        scale = 2;
    } else {
        scale = 1;
    }
    mode = 200;
    if ( win->unk_1C & 0x8000 ) {
        mode = 201;
    }
    win->unk_20 = mode;
    win->unk_22 = D_800D2C58->unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    win->unk_24[0] = win->unk_24[1] = D_800D2C58->unk_1A[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    func_80057DEC( win, D_800DC908, 2 );
    func_80045954( win, D_800D2C58->unk_2 );
    D_800D2F88 = D_800D2E94 = ( win->unk_0.unk_8.h - 48 ) / 12 * scale;
    func_8005C054( D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], win->unk_24[0] );
}
#else
// Not matched (schedule; closes with a header change). Retail saves s1 in the first jal slot, so
// scale = 1 lands in the beqz slot. sched1 here gives the func_8005C05C call the top priority,
// because it births $v0 and $v0 is set only once in the function (sched.c birthing_insn_p:
// reg_n_sets == 1). Any second $v0 set ends that: all five permuter families reach exact only
// by giving func_8005C054, func_80045954 or func_80057DEC a return value (ignored here). With
// any one of them non-void in main.h, this draft matches and the other 143 C functions still
// match. Which callee returns a value is open: none of their bodies or asm callers shows it.
// Rechecked under the ruling of 2026-11-27 (implicit int accepted where proven): still open.
// func_8005C054 is empty, func_80057DEC ends in a call, func_80045954 (asm) leaves $v0 a scratch
// value, and no asm caller (func_8005C2A0, func_80095BF4) reads $v0 after any of them.
INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005C130);
#endif

/*
================
func_8005C278

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005C278( unkWindow_t *win )
{
    func_80057E68( win, D_800DC908, 2 );
}

#ifdef NON_MATCHING
/*
================
func_8005C2A0

Window handler 3 (update): the list of the current character (D_8010E6C0 view). Mode 200 picks
an entry, mode 201 picks a second one: the same entry is used, another one swaps the two in
the character's list in D_80133DD8
================
*/
s32 func_8005C2A0( unkWindow_t *win )
{
    unkGame_t *game;
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 row;
    s32 result;
    s32 list;
    s32 scale;
    s32 prev;
    s32 id;
    s32 entry;
    char **texts;
    char *text;
    union {
        unkList0_t  e0;
        unkList1_t  e1;
        u8          e2;
    } tmp;

    game = &D_80133DD8;
    refresh = 0;
    cursor = -1;
    changed = 0;
    row = -1;
    result = 0;
    if ( win->unk_1C & 0x8000 ) {
        win->unk_24[0] = win->unk_24[1];
    }
    list = func_8005C05C( win );
    scale = 1;
    if ( list != 0 ) {
        scale = 2;
    }
    D_800D2C58->unk_14[list] = win->unk_22;
    D_800D2C58->unk_1A[list] = win->unk_24[0];
    D_800D2C58->unk_E[list] = D_8010E6C0[win->unk_24[0]];
    switch ( win->unk_20 ) {
    case 200:
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / scale, scale, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            win->unk_20 = 201;
            D_800D2C88 = 1;
            win->unk_24[1] = win->unk_24[0];
            break;
        case 2:
            win->unk_20 = 200;
            result = 0x20000;
            break;
        case 5:
            D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_22 = D_800D2C58->unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
            win->unk_24[0] = D_800D2C58->unk_1A[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
            scale = 1;
            if ( D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2] != 0 ) {
                scale = 2;
            }
            refresh = 1;
            D_800D2F88 = D_800D2E94 = ( win->unk_0.unk_8.h - 48 ) / 12 * scale;
            break;
        case 6:
            D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_22 = D_800D2C58->unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
            win->unk_24[0] = D_800D2C58->unk_1A[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
            scale = 1;
            if ( D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2] != 0 ) {
                scale = 2;
            }
            refresh = 1;
            D_800D2F88 = D_800D2E94 = ( win->unk_0.unk_8.h - 48 ) / 12 * scale;
            break;
        }
        row = win->unk_24[0];
        break;
    case 201:
        prev = win->unk_24[1];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / scale, scale, 1 ) ) {
        case -1:
            cursor = win->unk_24[1];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( win->unk_24[0] == win->unk_24[1] || ( win->unk_1C & 0x8000 ) ) {
                if ( win->unk_1C & 0x8000 ) {
                    if ( D_8010E6C0[win->unk_24[0]] != 0xFF ) {
                        win->unk_20 = 203;
                        result = 0x80000;
                    } else {
                        D_800D2C88 = 3;
                    }
                } else {
                    win->unk_20 = 202;
                    id = D_8010E6C0[win->unk_24[0]];
                    if ( id != 0xFF && list == 2 && func_80047F74( id ) != 0 && func_80047F00( id ) != 0
                         && func_8005BF74( id ) != 0 ) {
                        D_800D2C88 = 1;
                        if ( func_80047F48( id ) != 0 ) {
                            result = 0x40200;
                            if ( func_80047F48( id ) & 8 ) {
                                result = 0x40600;
                            }
                        } else {
                            result = 0x280000;
                            if ( id == 0x2F ) {
                                result = 0xA04000C;
                            }
                        }
                    } else {
                        D_800D2C88 = 3;
                    }
                }
            } else {
                D_800D2C88 = 1;
                win->unk_20 = 200;
                switch ( list ) {
                case 0:
                    tmp.e0 = game->unk_374[win->unk_24[1]];
                    game->unk_374[win->unk_24[1]] = game->unk_374[win->unk_24[0]];
                    game->unk_374[win->unk_24[0]] = tmp.e0;
                    break;
                case 1:
                    tmp.e1 = game->unk_3A4[win->unk_24[1]];
                    game->unk_3A4[win->unk_24[1]] = game->unk_3A4[win->unk_24[0]];
                    game->unk_3A4[win->unk_24[0]] = tmp.e1;
                    break;
                case 2:
                    tmp.e2 = game->unk_3C4[win->unk_24[1]];
                    game->unk_3C4[win->unk_24[1]] = game->unk_3C4[win->unk_24[0]];
                    game->unk_3C4[win->unk_24[0]] = tmp.e2;
                    break;
                }
                refresh = 1;
                win->unk_24[0] = win->unk_24[1];
            }
            break;
        case 2:
            if ( win->unk_1C & 0x8000 ) {
                win->unk_20 = 200;
                result = 0x60001;
            } else {
                win->unk_20 = 200;
                win->unk_24[0] = win->unk_24[1];
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
        row = win->unk_24[1];
        break;
    case 202:
        row = win->unk_24[1];
        win->unk_20 = 200;
        break;
    case 203:
        refresh = 1;
        row = win->unk_24[1];
        win->unk_20 = 201;
        break;
    }
    if ( refresh ) {
        func_80045954( win, D_800D2C58->unk_2 );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        D_800D2F4C = 1;
        entry = D_8010E6C0[cursor];
        texts = D_800C7608[list];
        if ( entry != 0xFF ) {
            text = texts[entry];
        } else {
            text = NULL;
        }
        func_8005715C( text, changed, win->unk_0.unk_8.x,
                       win->unk_0.unk_8.y + win->unk_0.unk_8.h - 32, win->unk_0.unk_8.w, 32, 10 );
        func_80057208();
    } else {
        D_800D2F4C = 0;
        func_8005C054( list, row );
    }
    return result;
}
#else
// Not matched (schedule, registers and frame, all in the one-byte swap of case 2). A/B: retail
// reads unk_3C4[unk_24] before the tmp store, which GCC only allows when that store is not a
// struct/union MEM (sched.c MEM_IN_STRUCT_P); `*(u8 *)&tmp` there gives retail's schedule. Retail
// also adds index + base, and has one more reload slot above tmp (a dead pseudo, see
// func_8005D658, not an unused local: a RECT lands below tmp). The permuter families only
// finds temporaries around the unk_24 read. Open: the case-2 spelling that gives all three.
INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005C2A0);
#endif

/*
================
func_8005CA40

Returns value, halved when entry index of D_8010E6C0 is unavailable to the current character
================
*/
s32 func_8005CA40( unkWindow_t *win, s32 index, s32 value )
{
    s32 id;
    s32 member;
    s32 ok;
    s32 result;

    id = D_8010E6C0[index];
    if ( D_800D2C50 & 0x40000000 ) {
        if ( win->unk_1C & 0x8000 ) {
            member = 0;
        } else {
            member = D_80134BD8.unk_0[D_800D2C58->unk_2];
        }
        ok = 1;
        if ( !( win->unk_1C & 0x8000 ) ) {
            ok = func_8007E220( id, member );
            if ( ok != 0 && func_8007E340( index, id, member ) == 0 ) {
                ok = 0;
            }
        }
    } else {
        ok = 1;
        if ( !( win->unk_1C & 0x8000 ) ) {
            ok = 0;
            if ( D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2] == 2 ) {
                ok = func_80047F00( id );
                if ( ok != 0 ) {
                    if ( func_80047F74( id ) == 0 ) {
                        ok = 0;
                    }
                    if ( func_8005BF74( id ) == 0 ) {
                        ok = 0;
                    }
                }
            }
        }
    }
    result = value;
    if ( ok == 0 ) {
        result /= 2;
    }
    return result;
}

// interim: the .sdata literals of func_8005CBB8, named while it is still asm (its C will
// use them as string literals)
char D_800D269C[] = "%10s";
char D_800D26A4[] = "%3d";
char D_800D26A8[] = "%2d%%";
char D_800D26B0[] = "%3d/%d";

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005CBB8);

RECT D_800C8990[2] = {
    { 0, 0, 240, 144 },
    { 0, 144, 240, 32 }
};

unkWindowHandler_t D_800C89A0[6] = {
    func_800584F8,
    func_8005C130,
    func_8005C278,
    func_8005C2A0,
    func_8005CBB8,
    func_8005852C
};

/*
================
func_8005D59C

Window message dispatcher: runs handler msg of D_800C89A0
================
*/
void func_8005D59C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89A0[msg]( win, arg2, arg3, D_800DC908, D_800C8990, 2, 2 );
}

/*
================
func_8005D5F8

Window handler 1 (open)
================
*/
void func_8005D5F8( unkWindow_t *win )
{
    win->unk_20 = 300;
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800DC938, 2 );
}

/*
================
func_8005D630

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005D630( unkWindow_t *win )
{
    func_80057E68( win, D_800DC938, 2 );
}

/*
================
func_8005D658

Window handler 3 (update): the five equipment slots of the current character; entry 5 fills the
slots other than 1 and 4 from D_8010E6C0, left/right step through the party

Its stack frame has bytes no instruction touches: GCC 2.7.2 gives a stack slot to every pseudo
that combine leaves dead (a folded slt or sign extension, or the address of a member of
D_80133DD8), so the frame records how the source was written
================
*/
s32 func_8005D658( unkWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    unkCharacter_t *ch;
    s32 slot;
    s32 id;
    char *text;

    cursor = -1;
    changed = 0;
    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    result = 0;
    switch ( win->unk_20 ) {
    case 300:
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, 6, 6, 1, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( ch->unk_1 & 0x10 ) {
                D_800D2C88 = 3;
            } else {
                D_800D2C88 = 1;
                if ( win->unk_24[0] == 5 ) {
                    for ( slot = 0; slot < 5; slot++ ) {
                        if ( slot != 1 && slot != 4 ) {
                            func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], slot );
                            func_80045E74();
                            while ( D_800D2D5A != 0 ) {
                                D_800D2D5A--;
                                if ( D_80104E00[D_800D2D5A] != 0 ) {
                                    id = D_8010E6C0[D_800D2D5A];
                                    if ( ch->unk_24[slot] < D_80133DD8.unk_174[id] ) {
                                        func_80046EE0( ch, slot, id );
                                    }
                                }
                            }
                        }
                    }
                    win->unk_24[0] = 5;
                } else {
                    result = 0x40005;
                    win->unk_20 = 301;
                    D_800D2C58->unk_6 = win->unk_24[0];
                }
            }
            break;
        case 2:
            win->unk_20 = 300;
            result = 0x20000;
            break;
        case 5:
            D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_24[0] = 0;
            win->unk_22 = 0;
            break;
        case 6:
            D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_24[0] = 0;
            win->unk_22 = 0;
            break;
        }
        break;
    case 301:
        win->unk_20 = 300;
        break;
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        if ( cursor == 5 || ch->unk_24[cursor] < 0 ) {
            text = D_80017EFC[cursor];
        } else {
            text = D_80012B18[ch->unk_24[cursor]];
        }
        func_8005715C( text, changed, 24, 190, 272, 32, 8 );
    } else {
        func_80057208();
    }
    return result;
}

/*
================
func_8005D9F4

Halves value when the current character has flag 0x10 set
================
*/
s32 func_8005D9F4( unkWindow_t *win, s32 value )
{
    if ( D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_1 & 0x10 ) {
        value /= 2;
    }
    return value;
}

#ifdef NON_MATCHING
/*
================
func_8005DA60

Window handler 4 (draw): the five equipment slots of the current character, their entries
from D_80011C3C, and the cursor
================
*/
void func_8005DA60( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    unkCharacter_t *ch;
    s32 shade;
    s32 i;
    s32 y;
    // R17: unused 8-byte stack object, as in func_8005FE24 and func_800602F8
    RECT rect;

    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.unk_6;
        win->unk_0.unk_6 = func_8005D9F4( win, shade );
        for ( i = 0; i < 5; i++ ) {
            func_80057310( 8, i * 16 + 16, 32, 8, 80, i * 8, 0x3C0, 0x107 );
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057310( 38, i * 16 + 12, 12, 12, ch->unk_24[i] % 20 * 12, ch->unk_24[i] / 20 * 12,
                               D_80011C3C[ch->unk_24[i]]->unk_0 * 16, 0x1F3 );
            }
        }
        func_80057424( 0x340, 0x100 );
        func_80057310( 36, 108, 72, 8, 176, 0, 0x3C0, 0x107 );
        func_80057424( 0x380, 0x100 );
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057704( 50, i * 16 + 13, D_800D2558, 0, D_80011C3C[ch->unk_24[i]]->unk_1 );
            }
        }
        func_80057424( 0x3C0, 0x100 );
        panel->unk_6 = shade;
        if ( win->unk_24[0] != 5 ) {
            y = win->unk_24[0] * 16 + 12;
        } else {
            y = 106;
        }
        if ( win->unk_20 == 300 ) {
            func_800574CC( 8, y, 129, 12, 2 );
        }
        if ( win->unk_20 == 301 ) {
            func_800574CC( 8, y, 129, 12, 1 );
        }
    }
}
#else
// Not matched (closes with a header change). With an s32 shade (shade in s7, as retail) and the
// unused RECT of func_8005FE24 the frame and registers match; left is the last bne slot, which
// retail fills with li a0 because $v0 is live at the exit. Every permuter family (stack diffs)
// tops out at that state plus a non-void return type: declared s32 (falling off its end, R36)
// in main.h and here, this draft is byte-exact and the other C functions still match.
INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005DA60);
#endif

RECT D_800C89B8[2] = {
    { 0, 0, 144, 96 },
    { 0, 96, 144, 32 }
};

unkWindowHandler_t D_800C89C8[6] = {
    func_800584F8,
    func_8005D5F8,
    func_8005D630,
    func_8005D658,
    func_8005DA60,
    func_8005852C
};

/*
================
func_8005DDB0

Window message dispatcher: runs handler msg of D_800C89C8
================
*/
void func_8005DDB0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89C8[msg]( win, arg2, arg3, D_800DC938, D_800C89B8, 2, 2 );
}

/*
================
func_8005DE0C

Window handler 1 (open)
================
*/
void func_8005DE0C( unkWindow_t *win )
{
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800DC968, 2 );
    func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], D_800D2C58->unk_6 );
    D_800D2F88 = 14;
}

/*
================
func_8005DE80

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005DE80( unkWindow_t *win )
{
    func_80057E68( win, D_800DC968, 2 );
}

/*
================
func_8005DEA8

Window handler 3 (update): picks an entry of D_8010E6C0 for the current character and shows its
D_80012B18 text; left/right step through the party
================
*/
s32 func_8005DEA8( unkWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    unkCharacter_t *ch;
    s32 slot;
    char *text;

    refresh = 0;
    cursor = -1;
    changed = 0;
    result = 0;
    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    prev = win->unk_24[0];
    switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88, 1, 0 ) ) {
    case -1:
        cursor = win->unk_24[0];
        if ( prev != cursor || func_80057238() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        slot = win->unk_24[0];
        D_800D2C88 = 1;
        func_80046EE0( ch, D_800D2C58->unk_6, D_80104E00[slot] != 0 ? D_8010E6C0[slot] : -1 );
        refresh = 1;
        // fall through
    case 2:
        result = 0x20000;
        break;
    case 5:
        refresh = 1;
        D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
        win->unk_24[0] = 0;
        win->unk_22 = 0;
        break;
    case 6:
        refresh = 1;
        D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
        win->unk_24[0] = 0;
        win->unk_22 = 0;
        break;
    }
    if ( refresh ) {
        func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], D_800D2C58->unk_6 );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        if ( D_80104E00[cursor] != 0 ) {
            text = D_80012B18[D_80133DD8.unk_174[D_8010E6C0[cursor]]];
        } else {
            text = NULL;
        }
        func_8005715C( text, changed, win->unk_0.unk_8.x,
                       win->unk_0.unk_8.y + win->unk_0.unk_8.h - 32, win->unk_0.unk_8.w, 32, 10 );
        D_800D2F88 = 12;
        if ( cursor - win->unk_22 >= 12 ) {
            win->unk_22++;
        }
    } else {
        func_80057208();
        D_800D2F88 = 14;
    }
    return result;
}

// interim: the .sdata literals of func_8005E17C, named while it is still asm (its C will
// use them as string literals)
char D_800D26B8[] = "%8s";
char D_800D26BC[] = "%2d";
char D_800D26C0[] = "%4d/%4d";
char D_800D26C8[] = "%3d";
char D_800D26CC[] = "%2d%%";

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005E17C);

RECT D_800C89E0[2] = {
    { 0, 0, 128, 192 },
    { 128, 0, 144, 192 }
};

unkWindowHandler_t D_800C89F0[6] = {
    func_800584F8,
    func_8005DE0C,
    func_8005DE80,
    func_8005DEA8,
    func_8005E17C,
    func_8005852C
};

/*
================
func_8005EDE4

Window message dispatcher: runs handler msg of D_800C89F0
================
*/
void func_8005EDE4( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89F0[msg]( win, arg2, arg3, D_800DC968, D_800C89E0, 2, 2 );
}

/*
================
func_8005EE40

Window handler 1 (open)
================
*/
void func_8005EE40( unkWindow_t *win )
{
    win->unk_20 = 500;
    func_80057DEC( win, D_800DC998, 4 );
    func_800458D0( D_800D2C58->unk_2 );
}

/*
================
func_8005EE88

Window handler 2 (release): releases the window and its 4 panels
================
*/
void func_8005EE88( unkWindow_t *win )
{
    func_80057E68( win, D_800DC998, 4 );
}

/*
================
func_8005EEB0

Window handler 3 (update). While D_800D2C5C bit 0 is set, pad bit 0x1000 with 0x8000000,
0x200000 or 0x80000 cycles unk_1C, raises or lowers the current character's level (unk_2)
================
*/
s32 func_8005EEB0( unkWindow_t *win )
{
    s32 refresh;
    s32 result;
    s32 pad;
    s32 id;
    unkCharacter_t *ch;
    unkLevel_t *levels;
    s32 i;

    refresh = 0;
    result = 0;
    if ( ( D_800D2C5C & 1 ) && ( ( pad = func_80026520() ) & 0x1000 ) ) {
        id = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
        ch = &D_80133DD8.unk_14[id];
        levels = D_800187A4[id];
        if ( pad & 0x8000000 ) {
            ch->unk_1C++;
            if ( ch->unk_1C >= 5 ) {
                ch->unk_1C = 0;
            }
        }
        if ( pad & 0x200000 ) {
            if ( ch->unk_2 < 98 ) {
                ch->unk_2++;
                func_800465D8( id, ch->unk_2 );
                ch->unk_20 = levels[ch->unk_2].unk_0;
            }
        }
        if ( pad & 0x80000 ) {
            if ( ch->unk_2 > 0 ) {
                ch->unk_4 -= levels[ch->unk_2].unk_4_0;
                ch->unk_6 -= levels[ch->unk_2].unk_4_0;
                ch->unk_8 -= levels[ch->unk_2].unk_4_8;
                ch->unk_A -= levels[ch->unk_2].unk_4_8;
                ch->unk_C -= levels[ch->unk_2].unk_4_16;
                ch->unk_E -= levels[ch->unk_2].unk_4_20;
                ch->unk_10 -= levels[ch->unk_2].unk_4_24;
                ch->unk_12 -= levels[ch->unk_2].unk_4_28;
                ch->unk_14 = ch->unk_C;
                ch->unk_16 = ch->unk_E / 2;
                ch->unk_18 = ch->unk_10 / 2;
                ch->unk_1A = ch->unk_12 / 10;
                ch->unk_2--;
                ch->unk_20 = levels[ch->unk_2].unk_0;
            }
        }
    } else {
        switch ( func_80057FF0( win, 1, 1, 1, 0 ) ) {
        case -1:
            break;
        case 1:
            if ( D_800D2C4E & 0x22 ) {
                // R36 guess: retail counts an empty three-pass loop here (a body compiled out,
                // such as a debug macro that expands to nothing); without the loop it does not match
                for ( i = 0; i < 3; i++ ) {
                }
            }
            break;
        case 2:
            result = 0x20000;
            break;
        case 5:
            D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
            refresh = 1;
            break;
        case 6:
            D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
            refresh = 1;
            break;
        }
    }
    if ( refresh ) {
        func_800458D0( D_800D2C58->unk_2 );
    }
    return result;
}

// interim: the .sdata literals of func_8005F278, named while it is still asm (its C will
// use them as string literals)
char D_800D26D4[] = "%2d";
char D_800D26D8[] = "%4d/%4d";
char D_800D26E0[] = "%3d";
char D_800D26E4[] = "%2d%%";
char D_800D26EC[] = "%7ld";

INCLUDE_ASM("asm/main/nonmatchings/48D0C", func_8005F278);
#ifdef NON_MATCHING
/*
================
func_8005F278

Window handler 4 (draw): the status of the current character. The frame pieces of
D_800C8A28.., the face (func_80045F84, func_80045FB0), the state icons of unk_1, the equipment
icons, the tool of unk_2F[unk_0]; then the level, the two value pairs coloured by
func_8004600C, the nine stats of D_801064C0 (func_80046274), the experience and what the next
level needs (D_800187A4; none at the top level D_800D2D50), the class name, the equipment
names, the tool name and, with unk_1 clear, the character's D_800179EC text

NON_MATCHING (same size, calls, CFG and data; 34 of 488 words): (1) the frame: retail's is 0x58,
GCC makes 0x50; retail has 8 bytes below the saved registers that no instruction touches, the
48D0C window-draw family of func_8005FE24, func_800602F8 and func_8005DA60 (an unused RECT
gives it, which is the deferred case, so it is not used here); (2) registers in the face's
texture u: retail computes face / 2 into $t0, face % 2 * 9 into $t1 and pose * 3 into $v1,
GCC here pose * 3 first. Tried: the call inside the argument, pose * 24 + face % 2 * 72,
(face % 2 * 3 + pose) * 24, both operand orders, `<< 4` and hex constants. With the RECT in
place only those 12 words of (2) are left. Its literals are string literals; while it is
asm, 48D0C keeps them as the named arrays below
================
*/
void func_8005F278( unkWindow_t *win, u_long *ot )
{
    unkCharacter_t  *ch;
    s32             id;
    unkLevel_t      *levels;
    s32             i;
    s32             face;
    s32             pose;
    s32             tool;

    id = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
    ch = &D_80133DD8.unk_14[id];
    levels = D_800187A4[id];
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        func_80046274( ch, -1, -1 );
        for ( i = 0; i < 20; i++ ) {
            func_80057310( D_800C8A28[i], D_800C8A3C[i], D_800C8A50[i], D_800C8A64[i], D_800C8A78[i],
                           D_800C8A8C[i], 0x3C0, 0x107 );
        }
        func_80057424( 0x380, 0x100 );
        func_80057310( 20, 10, 96, 12, 0, 244, 0x3C0, 0x10F );
        func_80057424( 0, 0x1F4 );
        face = func_80045F84( id );
        pose = func_80045FB0( ch->unk_4, ch->unk_6, ch->unk_1 );
        func_80057310( 136, 8, 24, 32, ( pose * 3 + face % 2 * 9 ) * 8, face / 2 * 32 + 192,
                       face * 16, 0x1EC );
        func_80057424( 0x3C0, 0x1C0 );
        for ( i = 0; i < 8; i++ ) {
            if ( ch->unk_1 & ( 0x80 >> i ) ) {
                func_80057310( i * 8 + 192, 32, 8, 8, i * 8, 56, 0x3D0, 0x101 );
            }
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057310( 40, i * 16 + 56, 12, 12, ch->unk_24[i] % 20 * 12,
                               ch->unk_24[i] / 20 * 12, D_80011C3C[ch->unk_24[i]]->unk_0 * 16,
                               0x1F3 );
            }
        }
        func_80057424( 0x340, 0x100 );
        tool = ch->unk_2F[ch->unk_0];
        if ( tool != 0xFF ) {
            func_80057310( 40, 152, 16, 16, tool * 16, 104, 0x3F0, tool + 0x100 );
            func_80057424( 0x380, 0x100 );
        }
        D_800D2554.unk_0 = 8;
        func_80057704( 28, 28, D_800D2558, 0, "%2d", ch->unk_2 + 1 );
        func_80057704( 184, 6, func_8004600C( ch->unk_4, ch->unk_6 ), 0, "%4d/%4d", ch->unk_4,
                       ch->unk_6 );
        func_80057704( 184, 16, func_8004600C( ch->unk_8, ch->unk_A ), 0, "%4d/%4d", ch->unk_8,
                       ch->unk_A );
        D_800D2554.unk_0 = 7;
        for ( i = 0; i < 4; i++ ) {
            func_80057704( 192, i * 18 + 56, D_800D2558, 0, "%3d", D_801064C0[0][i] );
        }
        for ( ; i < 7; i++ ) {
            func_80057704( 244, i * 18 - 16, D_800D2558, 0, "%3d", D_801064C0[0][i] );
        }
        func_80057704( 244, 110, D_800D2558, 0, "%2d%%", D_801064C0[0][7] );
        func_80057704( 200, 128, D_800D2558, 0, D_80011B4C[D_801064C0[0][8]] );
        func_80057704( 208, 146, D_800D2558, 0, "%7ld", ch->unk_20 );
        if ( ch->unk_2 == D_800D2D50 ) {
            func_80057704( 208, 158, D_800D2558, 0, D_80017FAC[0] );
        } else {
            func_80057704( 208, 158, D_800D2558, 0, "%7ld", levels[ch->unk_2 + 1].unk_0 - ch->unk_20 );
        }
        D_800D2554.unk_0 = -8;
        func_80057704( 48, 28, D_800D2558, 0, D_80011B00[id] );
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057704( 56, i * 16 + 57, D_800D2558, 0, D_80011C3C[ch->unk_24[i]]->unk_1 );
            }
        }
        D_800D2554.unk_0 = -8;
        if ( tool != 0xFF ) {
            func_80057704( 60, 156, D_800D2558, 0, D_80017FD0[tool] );
        }
        if ( ch->unk_1 == 0 ) {
            func_80057704( 192, 30, D_800D2558, 0, D_800179EC[id * 6 + ch->unk_2E] );
        }
        func_80057424( 0x3C0, 0x100 );
    }
}
#endif

RECT D_800C8A08[4] = {
    { 0, 0, 272, 48 },
    { 0, 48, 160, 96 },
    { 0, 144, 160, 32 },
    { 160, 48, 112, 128 }
};

// read by func_8005F278
u8 D_800C8A28[20] = { 12, 168, 168, 8, 8, 8, 8, 8, 8, 168, 168, 168, 168, 220, 220, 220, 220, 168, 176, 176 };
u8 D_800C8A3C[20] = { 30, 8, 18, 60, 76, 92, 108, 124, 159, 58, 76, 94, 112, 58, 76, 94, 112, 130, 148, 160 };
u8 D_800C8A50[20] = { 16, 16, 16, 32, 32, 32, 32, 32, 32, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24 };
u8 D_800C8A64[20] = { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8 };
u8 D_800C8A78[20] = { 40, 40, 40, 80, 80, 80, 80, 80, 112, 112, 112, 112, 112, 144, 144, 144, 144, 56, 56, 56 };
u8 D_800C8A8C[20] = { 16, 0, 8, 0, 8, 16, 24, 32, 0, 8, 16, 24, 32, 0, 8, 16, 24, 0, 8, 16 };

unkWindowHandler_t D_800C8AA0[6] = {
    func_800584F8,
    func_8005EE40,
    func_8005EE88,
    func_8005EEB0,
    func_8005F278,
    func_8005852C
};

/*
================
func_8005FA18

Window message dispatcher: runs handler msg of D_800C8AA0
================
*/
void func_8005FA18( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AA0[msg]( win, arg2, arg3, D_800DC998, D_800C8A08, 4, 2 );
}

/*
================
func_8005FA78

Window handler 1 (open)
================
*/
void func_8005FA78( unkWindow_t *win )
{
    win->unk_20 = 400;
    win->unk_22 = 0;
    win->unk_24[0] = D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_2E;
    func_80057DEC( win, D_800D29E0_panels, 0 );
    func_800458BC( D_800D2C58->unk_2 );
}

/*
================
func_8005FB08

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005FB08( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_8005FB30

Window handler 3 (update): picks one of the six D_80017ACC entries for the current character;
left/right step through the party
================
*/
s32 func_8005FB30( unkWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    unkCharacter_t *ch;

    refresh = 0;
    cursor = -1;
    changed = 0;
    result = 0;
    prev = win->unk_24[0];
    switch ( func_80057FF0( win, D_800D2D5A, 6, 1, 0 ) ) {
    case -1:
        cursor = win->unk_24[0];
        if ( prev != cursor || func_80057238() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
        if ( ( ch->unk_1 & 0x10 ) || ( D_800D2C86 != 0 && win->unk_24[0] != 0 ) ) {
            D_800D2C88 = 3;
        } else {
            D_800D2C88 = 1;
            ch->unk_2E = win->unk_24[0];
        }
        break;
    case 2:
        result = 0x20000;
        break;
    case 4:
        refresh = 1;
        break;
    case 5:
        D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
        refresh = 1;
        win->unk_24[0] = D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_2E;
        break;
    case 6:
        D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
        refresh = 1;
        win->unk_24[0] = D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_2E;
        break;
    }
    if ( refresh ) {
        func_800458BC( D_800D2C58->unk_2 );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        D_8010DFB8.unk_0[0].n = D_80017BC4[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
        func_8005715C( D_80017ACC[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2] * 6 + win->unk_24[0]], changed, 24, 190, 272,
                       32, 8 );
    } else {
        func_80057208();
    }
    return result;
}

/*
================
func_8005FE24

Window handler 4 (draw): the six D_800179EC texts of the current character and the cursor
================
*/
void func_8005FE24( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    s32 id;
    unkCharacter_t *ch;
    s32 shade;
    s32 i;
    s32 colour;
    // MATCH-PENDING, R17: same unused 8-byte stack object as func_800602F8 (and func_8005DA60).
    // Retail's frame starts with a slot no instruction touches, below the reload slot of panel:
    // it is a stack object made when the locals are expanded, not a pseudo spilled later. The
    // unused RECT gives exactly that; the source behind it is still open
    RECT rect;

    id = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
    ch = &D_80133DD8.unk_14[id];
    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.unk_6;
        win->unk_0.unk_6 = func_8005D9F4( win, shade );
        func_80057310( 10, ( ch->unk_2E * 16 ) | 10, 12, 12, 0, 180, 32, 0x1F3 );
        for ( i = 0; i < 6; i++ ) {
            func_80057310( 10, i * 16 + 10, 12, 12, 12, 180, 48, 0x1F3 );
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = -8;
        for ( i = 0; i < 6; i++ ) {
            if ( i == 0 || D_800D2C86 == 0 ) {
                colour = D_800D2558;
            } else {
                colour = 6;
            }
            func_80057704( 22, i * 16 + 11, colour, 0, D_800179EC[id * 6 + i] );
        }
        func_80057424( 0x3C0, 0x100 );
        panel->unk_6 = shade;
        if ( win->unk_20 == 400 ) {
            func_800574CC( 8, ( ( win->unk_24[0] - win->unk_22 ) * 16 ) | 10, 80, 12, 2 );
        }
    }
}

RECT D_800C8AB8_rects[] = {};
unkWindowHandler_t D_800C8AB8[6] = {
    func_800584F8,
    func_8005FA78,
    func_8005FB08,
    func_8005FB30,
    func_8005FE24,
    func_8005852C
};

/*
================
func_80060060

Window message dispatcher: runs handler msg of D_800C8AB8 (no panels, no rects)
================
*/
void func_80060060( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AB8[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8AB8_rects, 0, 2 );
}

/*
================
func_800600BC

Window handler 1 (open)
================
*/
void func_800600BC( unkWindow_t *win )
{
    s16 rows;

    win->unk_20 = 600;
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800D29E0_panels, 0 );
    rows = 9;
    if ( D_800D2C4E & 0x22 ) {
        rows = 10;
    }
    D_800D2E28 = rows;
    win->unk_0.unk_8.h = ( rows + 1 ) * 16;
}

/*
================
func_8006012C

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8006012C( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_80060154

Window handler 3 (update): runs the cursor over D_800D2E28 rows and shows the help line of the
entry under it
================
*/
s32 func_80060154( unkWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;

    cursor = -1;
    changed = 0;
    result = 0;
    prev = win->unk_24[0];
    switch ( func_80057FF0( win, D_800D2E28, D_800D2E28, 1, 0 ) ) {
    case -1:
        cursor = win->unk_24[0];
        if ( prev != cursor || func_80057238() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        if ( win->unk_24[0] == 0 || win->unk_24[0] == 6 || win->unk_24[0] == 7 ) {
            D_800D2C88 = 1;
            result = 0x80000;
        } else if ( win->unk_24[0] == 8 ) {
            if ( func_80050E4C( 0x1FC ) != 0 ) {
                D_800D2C88 = 3;
            } else {
                D_800D2C88 = 1;
                result = 0x680000;
            }
        } else {
            result = ( win->unk_24[0] << 24 ) | 0x4000C;
        }
        break;
    case 2:
        result = 0x20000;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        func_8005715C( D_80017C7C[cursor], changed, 24, 190, 272, 32, 8 );
    } else {
        func_80057208();
    }
    return result;
}

/*
================
func_800602F8

Window handler 4 (draw): the D_800D2E28 entries of D_80017BEC with their icons, and the cursor;
entry 8 is dimmed while flag 0x1FC is set
================
*/
void func_800602F8( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    s32 i;
    s32 shade;
    s32 colour;
    // MATCH-PENDING, R17: retail's frame has 8 bytes more that no instruction touches. GCC 2.7.2
    // reserves such a slot for a pseudo that combine leaves dead (see func_8005D658); retail has
    // one more of them than this source. The unused RECT stands in for it until the source is found
    RECT rect;

    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.unk_6;
        for ( i = 0; i < D_800D2E28; i++ ) {
            panel->unk_6 = ( i == 8 && func_80050E4C( 0x1FC ) != 0 ) ? shade / 2 : shade;
            func_80057310( 10, i * 16 + 10, 12, 12, D_80017BEC[i]->unk_0 * 12, D_80017BEC[i]->unk_1 * 12,
                           D_80017BEC[i]->unk_2 * 16, 0x1F3 );
        }
        func_80057424( 0x340, 0x100 );
        panel->unk_6 = shade;
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < D_800D2E28; i++ ) {
            if ( i != 8 || func_80050E4C( 0x1FC ) == 0 ) {
                colour = D_800D2558;
            } else {
                colour = 6;
            }
            func_80057704( 22, i * 16 + 11, colour, 0, D_80017BEC[i]->unk_3 );
        }
        func_80057424( 0x3C0, 0x100 );
        if ( win->unk_1C & 0x40000000 ) {
            func_800574CC( 8, ( ( win->unk_24[0] - win->unk_22 ) * 16 ) | 10, 96, 13, 2 );
        } else {
            func_800574CC( 8, ( ( win->unk_24[0] - win->unk_22 ) * 16 ) | 10, 96, 13, 1 );
        }
    }
}

RECT D_800C8AD0_rects[] = {};
unkWindowHandler_t D_800C8AD0[6] = {
    func_800584F8,
    func_800600BC,
    func_8006012C,
    func_80060154,
    func_800602F8,
    func_8005852C
};

/*
================
func_8006052C

Window message dispatcher: runs handler msg of D_800C8AD0 (no panels, no rects)
================
*/
void func_8006052C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8AD0[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8AD0_rects, 0, 2 );
}
