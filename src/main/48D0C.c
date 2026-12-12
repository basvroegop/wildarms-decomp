// 48D0C.c -- purpose open (placeholder unit name, R7): the party menu frame and its first window
// (boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;
UnkStruct_800D2E04 D_800D2E0C;

// BUG: besides the record itself, this unit was compiled against a loose byte at D_800D2E0C + 6 (the low byte of the record's
// sound field unk_6), not the record (decision N in AGENTS.md): retail reads and writes it with
// lbu/sb, which no access to the s16 member gives
extern u8               D_800D2E12;     // RULE-EXCEPTION: R2, decision N (see above)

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
#ifdef NON_MATCHING
// NON_MATCHING: same calls, constants and data; three register/schedule walls left.
// (1) Entry: retail copies ot to $a0 at once and reloads win into $a1 for the early field reads
//     (the call's own argument register); this gives $t2 and the copy in the bne delay slot.
// (2) Closed by one local for the portrait index and the status bit counter (permuter decl,
//     lane perm-19: 2935 -> 2500; the merged pseudo gets retail's $s2). Two meanings in one
//     local: needs RULE-EXCEPTION: R30 with this evidence once the function matches.
//     The portrait column as ( face % 2 * 9 + pose * 3 ) * 8 (permuter control): 2140. Left
//     there: t0/t1 swapped and retail sums into pose * 3's register (a temp for face % 2 * 9
//     gives 2040: not source).
// (3) Lane perm-19: retail hoists ' ', the table base and row * 7 out of the loop and adds
//     (row * 7 + i) + base each round, i never reduced. Scores of loop forms (base 2500):
//     do { if ( c == ' ' || c == '\0' ) break; i++; } while ( 1 ) 1940, the goto loop 1980,
//     for ( i = 0; i < 7; i++ ) with the tests as a break 2150; the permuter's states hold ' '
//     in a local or make the table volatile (fakes, 2375 / 2105).
//     Earlier: the word search: retail's loop is unrotated (test at the top, j back) and indexes
//     (row * 7 + i) + base without strength reduction. A for (;;) with the tests as a break gives
//     the unrotated shape but still a pointer giv; the for/while forms here are rotated.
/*
================
func_8005A3EC

Window handler 4 (draw)
================
*/
void func_8005A3EC( unkWindow_t *win, u_long *ot )
{
    RECT            rect;
    unkPanel_t      *panel;
    unkCharacter_t  *ch;
    s32             i;
    s32             id;
    s32             face;
    s32             pose;
    s32             col;
    s32             tool;
    s32             stat;
    s32             pick;
    s32             word;

    panel = &win->unk_0;
    if ( panel->unk_0 == 3 ) {
        pick = win->unk_20 == 902 || win->unk_20 == 903;
        if ( pick ) {
            word = 0;
            if ( win->unk_28 == 1 && D_80133DD8.unk_274[D_800D2C58->unk_C] != 0 ) {
                word = D_80133DD8.unk_174[D_800D2C58->unk_C] == 0xF0;
            }
        }
        func_80057ADC( ot, panel );
        if ( !( win->unk_1C & 0x40000000 ) && D_800D2C58->unk_2 >= 0 ) {
            win->unk_24[0] = D_800D2C58->unk_2;
        }
        for ( i = 0; i < D_800D2E68; i++ ) {
            func_80057310( 14, i * 48 + 44, 16, 8, 40, 16, 0x3C0, 0x107 );
            func_80057310( 46, i * 48 + 21, 16, 8, 40, 0, 0x3C0, 0x107 );
            func_80057310( 46, i * 48 + 31, 16, 8, 40, 8, 0x3C0, 0x107 );
        }
        if ( pick ) {
            if ( word ) {
                func_80057310( 12, 172, 24, 8, 56, 0, 0x3C0, 0x107 );
            } else {
                for ( i = 0; i < 4; i++ ) {
                    func_80057310( i % 2 * 56 + 12, i / 2 * 12 + 166, 24, 8, 112, i * 8 + 8, 0x3C0,
                                   0x107 );
                }
            }
        } else {
            func_80057310( 96, 176, 24, 8, 144, 32, 0x3C0, 0x107 );
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80133DD8.unk_8.unk_0[i];
            ch = &D_80133DD8.unk_14[id];
            face = func_80045F84( id );
            pose = func_80045FB0( ch->unk_4, ch->unk_6, ch->unk_1 );
            col = face % 2 * 9;
            func_80057310( 16, i * 48 + 8, 24, 32, ( pose * 3 + col ) * 8,
                           face / 2 * 32 + 192, face * 16, 0x1EC );
            func_80057424( 0x3C0, 0x1C0 );
        }
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80133DD8.unk_8.unk_0[i];
            ch = &D_80133DD8.unk_14[id];
            for ( face = 0; face < 8; face++ ) {
                if ( ch->unk_1 & ( 0x80 >> face ) ) {
                    func_80057310( face * 8 + 52, i * 48 + 45, 8, 8, face * 8, 56, 0x3D0,
                                   0x101 );
                }
            }
        }
        func_80057424( 0x380, 0x100 );
        ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[0]];
        tool = ch->unk_2F[ch->unk_0];
        if ( !pick && tool != 0xFF ) {
            func_80057310( 14, 168, 16, 16, tool * 16, 104, 0x3F0, tool + 0x100 );
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80133DD8.unk_8.unk_0[i];
            D_800D2554.unk_0 = -8;
            ch = &D_80133DD8.unk_14[id];
            func_80057704( 52, i * 48 + 7, func_80045FEC( ch ), 0, "%8s", D_80011ABC[id] );
            D_800D2554.unk_0 = 8;
            func_80057704( 30, i * 48 + 42, D_800D2558, 0, "%2d", ch->unk_2 + 1 );
            D_800D2554.unk_0 = 6;
            func_80057704( 62, i * 48 + 19, func_8004600C( ch->unk_4, ch->unk_6 ), 0, "%4d/%4d",
                           ch->unk_4, ch->unk_6 );
            func_80057704( 62, i * 48 + 29, func_8004600C( ch->unk_8, ch->unk_A ), 0, "%4d/%4d",
                           ch->unk_8, ch->unk_A );
            D_800D2554.unk_0 = -8;
            if ( ch->unk_1 == 0 ) {
                func_80057704( 52, i * 48 + 42, D_800D2558, 0, D_800179EC[id * 6 + ch->unk_2E] );
            }
        }
        D_800D2554.unk_0 = 8;
        if ( pick ) {
            id = D_80133DD8.unk_8.unk_0[win->unk_24[1]];
            func_80046274( &D_80133DD8.unk_14[id], -1, -1 );
            if ( win->unk_28 == 1 && D_80133DD8.unk_274[D_800D2C58->unk_C] != 0 ) {
                if ( word ) {
                    for ( i = 0; ; i++ ) {
                        if ( D_80011B4C[0][D_801064C0[0][8] * 7 + i] == ' '
                             || D_80011B4C[0][D_801064C0[0][8] * 7 + i] == '\0' ) {
                            break;
                        }
                    }
                    if ( D_801064C0[0][8] < 4 ) {
                        func_80057424( 0x3C0, 0x100 );
                        func_80057310( i * 8 + 40, 172, 6, 8, ( D_801322B8.unk_0 << 1 & 0x18 ) + 208, 8,
                                       0x3D0, 0x109 );
                        func_80057424( 0x380, 0x100 );
                    }
                } else {
                    if ( D_80133DD8.unk_174[D_800D2C58->unk_C] >= 28
                         && D_80133DD8.unk_174[D_800D2C58->unk_C] < 32 ) {
                        stat = D_80133DD8.unk_174[D_800D2C58->unk_C] - 28;
                        if ( D_801064C0[0][stat] < 999 ) {
                            func_80057424( 0x3C0, 0x100 );
                            func_80057310( stat % 2 * 56 + 60, stat / 2 * 12 + 166, 6, 8,
                                           ( D_801322B8.unk_0 << 1 & 0x18 ) + 208, 8, 0x3D0,
                                           0x109 );
                            func_80057424( 0x380, 0x100 );
                        }
                    }
                }
            }
            if ( word ) {
                func_80057704( 40, 170, D_800D2558, 0, D_80011B4C[D_801064C0[0][8]] );
            } else {
                for ( i = 0; i < 4; i++ ) {
                    func_80057704( i % 2 * 56 + 36, i / 2 * 12 + 164, D_800D2558, 0, "%3d",
                                   D_801064C0[0][i] );
                }
            }
        } else {
            func_80057704( 38, 174, D_800D2558, 0, "%7ld", D_80133DD8.unk_404 );
        }
        func_80057424( 0x3C0, 0x100 );
        if ( win->unk_20 != 0 ) {
            if ( win->unk_20 == 900 ) {
                if ( win->unk_1C & 0x400 ) {
                    func_800574CC( 8, 8, 112, D_800D2E68 * 48, 2 );
                } else {
                    func_800574CC( 8, win->unk_24[0] * 48 | 8, 112, 48, 2 );
                }
            }
            if ( win->unk_20 == 901 ) {
                func_800574CC( 8, win->unk_24[0] * 48 | 8, 112, 48, 1 );
            }
            if ( win->unk_20 == 902 || win->unk_20 == 903 ) {
                if ( win->unk_28 != 1 ) {
                    func_800574CC( 8, win->unk_24[0] * 48 | 8, 112, 48, 1 );
                }
                if ( win->unk_1C & 0x400 ) {
                    func_800574CC( 8, 8, 112, D_800D2E68 * 48, 2 );
                } else {
                    func_800574CC( 8, win->unk_24[1] * 48 | 8, 112, 48, 2 );
                }
            }
        }
    }
}
#endif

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
