// 97C70.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Panel placements, passed to func_8005529C and func_8005530C; most menus rewrite them first
RECT D_800D2954 = { 0, 0, 0, 0 };
RECT D_800D295C = { 0, 0, 0, 0 };
RECT D_800D2964 = { 0, 0, 0, 0 };
RECT D_800D296C = { 16, 168, 288, 48 };
RECT D_800D2974 = { 48, 116, 224, 32 };
RECT D_800D297C = { 48, 116, 224, 32 };

s16 D_800CAD08[6] = { 0, 1, 2, 3, 2, 1 };

s16 D_800D2B50[3];
s16 D_800D2B58;
s16 D_800D2B5C;
s16 D_800D2B60;
s16 D_800D2B64;
s16 D_800D2B68;
s16 D_800D2B6C;
s16 D_800D2B70;
s16 D_800D2B74;
s16 D_800D2B76;
s16 D_800D2B78;
s32 D_800D2B7C;

/*
================
func_800A8890

Opens the six panels of this menu.
================
*/
void func_800A8890( void )
{
    func_8005529C( &D_800DD4C8.unk_0, 0, &D_800D2954, 8 );
    func_8005529C( &D_800DD4F4, 0, &D_800D295C, 8 );
    func_8005529C( &D_800DD50C, 0, &D_800D2964, 8 );
    func_8005529C( &D_800DD524, 0, &D_800D296C, 8 );
    func_8005529C( &D_800DD53C, 0, &D_800D2974, 8 );
    func_8005529C( &D_800DD554, 0, &D_800D2974, 8 );
}

/*
================
func_800A8950

Sums the nine values of rec, without and with entry idx in slot part, into D_801064C0, and keeps
both rows for slot.
================
*/
void func_800A8950( UnkStruct_800A8950 *rec, s32 slot, s32 idx, s32 part )
{
    s32 i;
    s32 j;
    s32 k;

    for ( i = 0; i < 9; i++ ) {
        D_801064C0[0][i] = D_801064C0[1][i] = 0;
    }

    for ( j = 0; j < 5; j++ ) {
        for ( i = 0; i < 9; i++ ) {
            if ( rec->unk_24[j] >= 0 ) {
                D_801064C0[0][i] += func_800461DC( rec, i, rec->unk_24[j] );
            }
            if ( part == j ) {
                if ( D_80104E00[idx] ) {
                    D_801064C0[1][i] += func_800461DC( rec, i, D_8010E6C0[idx] );
                }
            } else if ( rec->unk_24[j] >= 0 ) {
                D_801064C0[1][i] += func_800461DC( rec, i, rec->unk_24[j] );
            }
        }
    }

    for ( i = 0; i < 9; i++ ) {
        for ( k = 0; k < 2; k++ ) {
            switch ( i ) {
            case 4:
                D_801064C0[k][i] += D_801064C0[k][0];
                break;
            case 5:
                D_801064C0[k][i] += D_801064C0[k][1] / 2;
                break;
            case 6:
                D_801064C0[k][i] += D_801064C0[k][2] / 2;
                break;
            case 7:
                D_801064C0[k][i] += D_801064C0[k][3] / 10;
                break;
            default:
                D_801064C0[k][i] += rec->unk_C[i];
                break;
            }
            switch ( i ) {
            case 8:
                if ( D_801064C0[k][i] < 0 ) {
                    D_801064C0[k][i] = 0;
                }
                if ( D_801064C0[k][i] >= 5 ) {
                    D_801064C0[k][i] = 4;
                }
                break;
            case 7:
                if ( D_801064C0[k][i] < 0 ) {
                    D_801064C0[k][i] = 0;
                }
                if ( D_801064C0[k][i] >= 100 ) {
                    D_801064C0[k][i] = 99;
                }
                break;
            default:
                if ( D_801064C0[k][i] >= 1000 ) {
                    D_801064C0[k][i] = 999;
                }
                break;
            }
        }
    }

    for ( i = 0; i < 8; i++ ) {
        D_800DD56C[slot].unk_0[i] = D_801064C0[0][i];
        if ( D_800D2B50[slot] <= 1000 ) {
            D_800DD56C[slot].unk_10[i] = D_801064C0[1][i];
        } else {
            D_800DD56C[slot].unk_10[i] = D_801064C0[0][i];
        }
    }
}

/*
================
func_800A8D44

Draws the buy menu: per party member whether entry D_8010E6C0[cursor] fits (D_800D2B50: 1000
equipped, 0x7FFF cannot use it, 0x7FFE not equipment), the stats before and after it, the list
or the count to buy, the price and the money.
================
*/
void func_800A8D44( u_long *ot, s32 buf )
{
    s32 slot;
    s32 i;      // RULE-EXCEPTION: R30, also the entry under the cursor (first loop) and the
                // portrait's u offset; retail keeps all three in $s0, the u offset too, though it
                // never lives across a call
    s32 part;
    s32 id;     // RULE-EXCEPTION: R30, also the stat row of the stat loops and the portrait
                // (func_80045F84); retail keeps them in $s2 with the entry id, the portrait too
    s32 x;      // RULE-EXCEPTION: R30, also the colour of a changed stat and the arrow's u; retail
                // computes all three in $t1, separate locals give $a2, $v1 and $a0
    s32 colour;
    unkCharacter_t *ch;

    i = D_8010E6C0[D_800DD4C8.unk_24[0]];
    for ( slot = 0; slot < 3; slot++ ) {
        if ( D_80133DD8.unk_8.unk_0[slot] != -1 ) {
            D_800D2B50[slot] = 0;
            ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[slot]];
            for ( part = 0; part < 5; part++ ) {
                if ( ( D_800139CC[i].unk_1 >> ( 4 - part ) ) & 1 ) {
                    break;
                }
            }
            if ( part == 5 ) {
                D_800D2B50[slot] = 0x7FFE;
            } else if ( ( D_800139CC[i].unk_0_0 >> D_80133DD8.unk_8.unk_0[slot] ) & 1 ) {
                if ( ch->unk_24[part] == i ) {
                    D_800D2B50[slot] = 1000;
                }
            } else {
                D_800D2B50[slot] = 0x7FFF;
            }
            // ch is read as the UnkStruct_800A8950 func_800A8950 takes (see 33EE8's func_80046274)
            func_800A8950( (UnkStruct_800A8950 *)ch, slot, D_800DD4C8.unk_24[0], part );
        }
    }

    if ( D_800D2B58 == 101 || D_800D2B58 == 103 ) {
        func_80057ADC( ot, &D_800DD53C );
        if ( D_800DD53C.unk_0 == 3 ) {
            func_80057310( 10, 10, 36, 12, 0, 244, 960, 271 );
            func_80057310( 10, 26, 36, 12, 36, 244, 960, 271 );
            func_80057424( 192, 500 );
            func_800574CC( 8, ( D_800D2B6C << 4 ) | 10, 32, 12, 2 );
        }
        func_800555A8( &D_800DD53C, ot, buf, 0 );
    }

    func_80057ADC( ot, &D_800DD50C );
    if ( D_800D2B58 > 0 && D_800D2B58 < 102 ) {
        D_800D2554.unk_0 = 5;
        for ( slot = 0; slot < 3; slot++ ) {
            if ( D_80133DD8.unk_8.unk_0[slot] != -1 ) {
                for ( id = 0; id < 7; id++ ) {
                    func_80057704( slot * 38 + 168, id * 8 + 40, D_800D2558, 1, "%3d",
                                   D_800DD56C[slot].unk_0[id] );
                    if ( D_800DD56C[slot].unk_0[id] != D_800DD56C[slot].unk_10[id] ) {
                        x = D_800DD56C[slot].unk_0[id] < D_800DD56C[slot].unk_10[id] ? 3 : 7;
                        func_80057704( slot * 38 + 189, id * 8 + 40, x, 1, "%3d",
                                       D_800DD56C[slot].unk_10[id] );
                    }
                }
                func_80057704( slot * 38 + 168, 96, D_800D2558, 1, "%2d%%",
                               D_800DD56C[slot].unk_0[7] );
                if ( D_800DD56C[slot].unk_0[7] != D_800DD56C[slot].unk_10[7] ) {
                    x = D_800DD56C[slot].unk_0[7] < D_800DD56C[slot].unk_10[7] ? 3 : 7;
                    func_80057704( slot * 38 + 189, 96, x, 1, "%2d%%",
                                   D_800DD56C[slot].unk_10[7] );
                }
            }
        }
        func_80057424( 960, 256 );
        for ( slot = 0; slot < 3; slot++ ) {
            if ( D_80133DD8.unk_8.unk_0[slot] != -1 ) {
                for ( id = 0; id < 8; id++ ) {
                    if ( D_800DD56C[slot].unk_0[id] != D_800DD56C[slot].unk_10[id] ) {
                        x = D_801322B8.unk_0 / 4 % 4 * 8 + 208;
                        colour = D_800DD56C[slot].unk_0[id] < D_800DD56C[slot].unk_10[id] ? 8 : 16;
                        func_80057310( slot * 38 + 183, id * 8 + 40, 6, 8, x, colour, 976, 265 );
                    }
                }
            }
        }
        func_80057424( 896, 256 );
    }

    for ( slot = 0; slot < 3; slot++ ) {
        if ( D_80133DD8.unk_8.unk_0[slot] != -1
             && ( D_800D2B50[slot] == 1000 || D_800D2B50[slot] == 0 ) ) {
            if ( D_800D2B58 == 0 || D_800D2B58 >= 102 ) {
                x = slot * 38 + 10;
            } else {
                x = slot * 38 + 170;
            }
            func_80057310( x, 31, 32, 8, 80, part * 8, 960, 263 );
        }
    }
    if ( part < 5 && D_800D2B58 > 0 && D_800D2B58 < 102 ) {
        func_80057310( 16, 12, 32, 8, 80, part * 8, 960, 263 );
    }
    func_80057424( 896, 256 );

    for ( slot = 0; slot < 3; slot++ ) {
        if ( D_80133DD8.unk_8.unk_0[slot] != -1 && D_800D2B50[slot] == 1000 ) {
            if ( D_800D2B58 == 0 || D_800D2B58 >= 102 ) {
                x = slot * 38 + 31;
            } else {
                x = slot * 38 + 191;
            }
            func_80057310( x, 6, 8, 12, D_800CAD08[D_801322B8.unk_0 / 6 % 6] * 8 + 176, 32, 976,
                           265 );
        }
    }
    func_80057424( 896, 256 );

    for ( slot = 0; slot < 3; slot++ ) {
        if ( D_80133DD8.unk_8.unk_0[slot] != -1 ) {
            D_800DD50C.unk_6 = 128;
            id = func_80045F84( D_80133DD8.unk_8.unk_0[slot] );
            if ( D_800D2B50[slot] == 0x7FFF ) {
                i = 48;
                D_800DD50C.unk_6 = 64;
            } else {
                i = 24;
                if ( D_800D2B50[slot] == 0x7FFE ) {
                    i = 0;
                }
            }
            if ( D_800D2B58 == 0 || D_800D2B58 >= 102 ) {
                x = slot * 38 + 14;
            } else {
                x = slot * 38 + 174;
            }
            func_80057310( x, 6, 24, 32, id % 2 * 72 + i, id / 2 * 32 + 192, id * 16, 492 );
            func_80057424( 960, 448 );
        }
    }
    D_800DD50C.unk_6 = 128;

    if ( D_800D2B58 == 0 || D_800D2B58 >= 102 ) {
        func_80057ADC( ot, &D_800DD4C8.unk_0 );
        for ( i = 0; i < 9; i++ ) {
            if ( i < D_800D2D5A && D_80104E00[i + D_800DD4C8.unk_22] != 0 ) {
                id = D_8010E6C0[i + D_800DD4C8.unk_22];
                D_800D2554.unk_0 = -7;
                func_80057704( 24, i * 13 + 13, D_800D2558, 0, "%10s", D_80011C3C[id]->unk_1 );
                D_800D2554.unk_0 = 8;
                func_80057704( 108, i * 13 + 13, D_800D2558, 0, "%5d", D_800139CC[id].unk_1A );
            }
        }
    } else {
        func_80057ADC( ot, &D_800DD50C );
        id = D_8010E6C0[D_800DD4C8.unk_24[0]];
        D_800D2554.unk_0 = -7;
        func_80057704( 33, 24, D_800D2558, 0, "%10s", D_80011C3C[id]->unk_1 );
        func_80057704( 8, 80, 4, 0, D_800195B0[21] );
        D_800D2554.unk_0 = 8;
        func_80057704( 80, 92, 4, 0, ":" );
        func_80057704( 72, 44, D_800D2558, 0, "%2d", D_800D2B5C );
        func_80057704( 32, 64, D_800D2558, 0, "%7ld", D_800D2B5C * D_800139CC[id].unk_1A );
        func_80057704( 88, 92, 4, 0, "%2d", func_800460CC( D_8010E6C0[D_800DD4C8.unk_24[0]] ) );
    }

    func_80057ADC( ot, &D_800DD4F4 );
    D_800D2554.unk_0 = 8;
    func_80057704( 28, 10, D_800D2558, 0, "%7ld", D_80133DD8.unk_404 );
    func_80057424( 960, 256 );

    if ( D_800D2B58 == 0 || D_800D2B58 >= 102 ) {
        func_80057ADC( ot, &D_800DD4C8.unk_0 );
        for ( i = 0; i < 9; i++ ) {
            if ( i < D_800D2D5A && D_80104E00[i + D_800DD4C8.unk_22] != 0 ) {
                id = D_8010E6C0[i + D_800DD4C8.unk_22];
                func_80057310( 12, i * 13 + 12, 12, 12, id % 20 * 12, id / 20 * 12,
                               D_80011C3C[id]->unk_0 * 16, 499 );
            }
        }
    } else {
        func_80057ADC( ot, &D_800DD50C );
        id = D_8010E6C0[D_800DD4C8.unk_24[0]];
        func_80057310( 20, 24, 12, 12, id % 20 * 12, id / 20 * 12, D_80011C3C[id]->unk_0 * 16, 499 );
    }
    func_80057424( 832, 256 );

    func_80057ADC( ot, &D_800DD4F4 );
    func_80057310( 88, 13, 24, 8, 144, 32, 960, 263 );
    func_80057ADC( ot, &D_800DD50C );
    if ( D_800D2B58 > 0 && D_800D2B58 < 102 ) {
        func_80057310( 88, 47, 24, 8, 208, 24, 960, 263 );
        func_80057310( 88, 67, 24, 8, 144, 32, 960, 263 );
        for ( id = 0; id < 4; id++ ) {
            func_80057310( 144, id * 8 + 40, 24, 8, 112, id * 8 + 8, 960, 263 );
        }
        for ( id = 0; id < 4; id++ ) {
            func_80057310( 144, id * 8 + 72, 24, 8, 144, id * 8, 960, 263 );
        }
    }
    func_80057424( 896, 256 );

    if ( D_800D2B58 == 0 || D_800D2B58 >= 102 ) {
        func_80057ADC( ot, &D_800DD4C8.unk_0 );
        func_800574CC( 10, ( D_800DD4C8.unk_24[0] - D_800DD4C8.unk_22 ) * 13 + 12, 140, 12, 2 );
    } else {
        func_80057ADC( ot, &D_800DD50C );
        func_800574CC( 18, 24, 107, 12, 1 );
    }
    func_800555A8( &D_800DD50C, ot, buf, 0 );
    func_800555A8( &D_800DD4F4, ot, buf, 0 );
    if ( D_800D2B58 == 0 || D_800D2B58 >= 102 ) {
        func_800555A8( &D_800DD4C8.unk_0, ot, buf, 0 );
    }

    if ( D_800D2B64 >= 0 ) {
        func_80057ADC( ot - 1, &D_800DD524 );
        func_80057310( 10, 10, 240, 12, 0, 244, 960, 271 );
        func_80057424( 256, 500 );
        func_800555A8( &D_800DD524, ot - 1, buf, 0 );
    }
}

/*
================
func_800A9D50

Shows string i of D_8010DFB8.unk_DC in the text box.
================
*/
void func_800A9D50( s16 i )
{
    func_800525DC( &D_8012CC18, D_8010DFB8.unk_DC[i], NULL, D_800D2558 | 0x300 );
}

/*
================
func_800A9D98
================
*/
void func_800A9D98( void )
{
    D_800D2954.x = 16;
    D_800D2954.y = 24;
    D_800D2954.w = 160;
    D_800D2954.h = 144;
    D_800D295C.x = 176;
    D_800D295C.y = 24;
    D_800D295C.w = 128;
    D_800D295C.h = 32;
    D_800D2964.x = 176;
    D_800D2964.y = 56;
    D_800D2964.w = 128;
    D_800D2964.h = 48;
    func_8005530C( &D_800DD4C8.unk_0, &D_800D2954, 8 );
    func_8005530C( &D_800DD4F4, &D_800D295C, 8 );
    func_8005530C( &D_800DD50C, &D_800D2964, 8 );
}

/*
================
func_800A9E4C
================
*/
void func_800A9E4C( void )
{
    D_800D295C.x = 176;
    D_800D295C.y = 24;
    D_800D295C.w = 128;
    D_800D295C.h = 32;
    D_800D2964.x = 16;
    D_800D2964.y = 56;
    D_800D2964.w = 288;
    D_800D2964.h = 112;
    func_8005530C( &D_800DD4F4, &D_800D295C, 8 );
    func_8005530C( &D_800DD50C, &D_800D2964, 8 );
}

/*
================
func_800A9ED4
================
*/
void func_800A9ED4( void )
{
    func_800A9D98();
    D_800DD4C8.unk_22 = 0;
    D_800DD4C8.unk_24[0] = 0;
    D_800D2B68 = 0;
    D_800D2B58 = 0;
    D_800D2B60 = -1;
    func_800A9D50( 0 );
    func_800540F4( D_8010DFB8.unk_DC[11], 192, 500, 5, 0, D_800D2558 | 0x300 );
    func_800540F4( D_8010DFB8.unk_DC[12], 201, 500, 5, 0, D_800D2558 | 0x300 );
}

/*
================
func_800A9F74

Closes the three panels of this menu.
================
*/
void func_800A9F74( void )
{
    func_8005537C( &D_800DD4C8.unk_0 );
    func_8005537C( &D_800DD4F4 );
    func_8005537C( &D_800DD50C );
}

// not exact (49 words): only $s1 and $s2 swapped (id against max, and the temporaries that
// follow them); frame, instructions and the 8-byte gap match. Under the EU compiler this draft
// gives EU's registers. All five exact permuter states (decl family) extend id's live range into a
// later block with a test that cross-jumping then removes (`if ( id ) X; else X;`), so retail's id
// lived longer or had fewer references than here; no source form found yet (a second item local
// for modes 2..101 or for mode 1, no reload in mode 1, a slot helper, other orders of the count
// expression: all worse). Lane 42: greg id 9180 (28 refs / 122) against max 6881 (16 / 93);
// retail needs max first. One shared flag test for modes 2..99 (max = 0 before the slot test): 54
// Lane 70 (make why): retail's $s1 also holds the id * 36 offset temp (reg 563, 8048), so it is
// enough that id drops below 8048: 24 weighted refs at 122 (now 28), or a live length of 140+
// Lane 86: prev merged into id (as 4A38C's id/y merge): 8571, 54 words. EU (cdk, 18 words) differs
// only in modes 2..99: lbu for unk_0_0 where mode 101 has lhu, and id * 9 not shifted out of the
// loop: that block was spelled differently there (EU's source or a helper), not found yet
// Lane 90: EU reads unk_0_0 with lbu in modes 2..99 and 101 alike (a u8 bitfield container; under
// 2.7.2 the container type does not change US's lhu), and the id * 9 / << 2 split is loop.c's
// threshold: every compound statement leaves a deleted block note that counts as a luid, so the
// braces of the slot loop and of `max = 1;` made the inner loop 2 luids longer (life 37 for 35)
// and the << 2 was hoisted. Without them EU is exact (with u8 unk_0_0/unk_0_4: header request);
// US still has the $s1/$s2 swap
INCLUDE_ASM("asm/main/nonmatchings/97C70", func_800A9FBC);
#ifdef NON_MATCHING
/*
================
func_800A9FBC

Shop input. Mode 0 picks an entry from the list (D_800D2B58), mode 1 picks how many to buy
(D_800D2B5C, up to what the money and the 99 limit allow) and pays; modes 2..99 wait, then offer
to equip what was bought when a party member can wear it (modes 100/101), or, for an entry the
party already has, ask first (modes 102/103). The description panel D_800DD524 is redrawn when
the cursor moves.
================
*/
void func_800A9FBC( s32 pad )
{
    unkWindow_t *win;
    s32 redraw;
    s32 prev;
    s32 id;
    s32 slot;
    s32 max;    // RULE-EXCEPTION: R30, the most that can be bought, the list slot that
                // func_80046058 returns, and the "someone can equip it" flag; retail keeps all
                // three in $s1 (a separate flag lands in $a3), as func_800AB3B0's owned
    s32 afford;
    s32 i;
    unkCharacter_t *ch;

    redraw = 0;
    D_800D2B64 = -1;
    if ( D_800D2B58 == 0 ) {
        if ( --D_800D2B60 < -1 ) {
            D_800D2B60 = -1;
        }
        if ( D_800D2B60 == 0 ) {
            if ( D_800D2B68 == 0 ) {
                func_800A9D50( 0 );
            } else {
                func_800A9D50( 5 );
            }
        }
        win = &D_800DD4C8;
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2D5A, 9, 1, 0 ) ) {
        case -1:
            D_800D2B64 = win->unk_24[0];
            if ( prev != D_800D2B64 || func_80055398( &D_800DD524 ) ) {
                redraw = 1;
            }
            break;
        case 1:
            id = D_8010E6C0[win->unk_24[0]];
            if ( D_80133DD8.unk_404 < D_800139CC[id].unk_1A ) {
                func_800A9D50( 2 );
                D_800D2B60 = 90;
            } else if ( func_800460CC( id ) + func_80046124( id ) >= 99 ) {
                func_800A9D50( 3 );
                D_800D2B60 = 90;
            } else {
                for ( slot = 0; slot < 5; slot++ ) {
                    if ( ( D_800139CC[id].unk_1 >> ( 4 - slot ) ) & 1 ) {
                        break;
                    }
                }
                if ( ( slot == 0 || slot == 2 || slot == 3 )
                     && func_800460CC( id ) + func_80046124( id ) != 0 ) {
                    D_800D2B58 = 102;
                    func_800A9D50( 13 );
                } else {
                    func_800A9E4C();
                    D_800D2B58 = 1;
                    D_800D2B5C = 1;
                    func_800A9D50( 1 );
                }
            }
            break;
        case 2:
            func_800A6DE8();
            return;
        }
    } else if ( D_800D2B58 == 1 ) {
        id = D_8010E6C0[D_800DD4C8.unk_24[0]];
        max = 99 - func_800460CC( id ) - func_80046124( id );
        afford = D_80133DD8.unk_404 / D_800139CC[id].unk_1A;
        if ( afford < max ) {
            max = afford;
        }
        if ( pad & 0x10000 ) {
            if ( --D_800D2B5C <= 0 ) {
                D_800D2B5C = 1;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++D_800D2B5C > max ) {
                D_800D2B5C = max;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x8000 ) {
            if ( ( D_800D2B5C -= 10 ) <= 0 ) {
                D_800D2B5C = 1;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x4000 ) {
            if ( ( D_800D2B5C += 10 ) > max ) {
                D_800D2B5C = max;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            func_800641E0( 1 );
            id = D_8010E6C0[D_800DD4C8.unk_24[0]];
            D_800D2B58 = 2;
            func_800A9D50( 4 );
            D_80133DD8.unk_404 -= D_800D2B5C * D_800139CC[id].unk_1A;
            max = func_80046058( id );
            D_80133DD8.unk_174[max] = id;
            D_80133DD8.unk_274[max] += D_800D2B5C;
        }
    } else if ( D_800D2B58 >= 2 && D_800D2B58 < 100 ) {
        if ( ++D_800D2B58 >= 62 ) {
            id = D_8010E6C0[D_800DD4C8.unk_24[0]];
            for ( slot = 0; slot < 5; slot++ ) {
                if ( ( D_800139CC[id].unk_1 >> ( 4 - slot ) ) & 1 ) {
                    break;
                }
            }
            if ( slot == 0 || slot == 2 || slot == 3 ) {
                max = 0;
                for ( i = 0; i < 3; i++ ) {
                    if ( D_80133DD8.unk_8.unk_0[i] != -1 ) {
                        for ( slot = 0; slot < 5; slot++ )
                            if ( ( D_800139CC[id].unk_1 >> ( 4 - slot ) ) & 1 ) {
                                if ( ( D_800139CC[id].unk_0_0 >> D_80133DD8.unk_8.unk_0[i] ) & 1 )
                                    max = 1;
                                break;
                            }
                    }
                }
                if ( max == 1 ) {
                    D_800D2B58 = 100;
                    func_800A9D50( 10 );
                } else {
                    func_800A9D98();
                    D_800D2B58 = 0;
                    func_800A9D50( 5 );
                    D_800D2B60 = -1;
                    D_800D2B68 = 1;
                }
            } else {
                func_800A9D98();
                D_800D2B58 = 0;
                func_800A9D50( 5 );
                D_800D2B60 = -1;
                D_800D2B68 = 1;
            }
        }
    } else if ( D_800D2B58 == 100 ) {
        if ( D_8012CC18.unk_9E == 1 || D_8012CC18.unk_9E == 4 ) {
            func_800641E0( 24 );
            D_800D2B58 = 101;
            D_800D2974.x = 24;
            D_800D2974.y = 96;
            D_800D2974.w = 48;
            D_800D2974.h = 48;
            func_8005530C( &D_800DD53C, &D_800D2974, 0 );
            D_800D2B6C = 0;
        }
    } else if ( D_800D2B58 == 101 ) {
        if ( D_800DD53C.unk_0 == 3 ) {
            if ( ( pad & 0x4000 ) && D_800D2B6C == 1 ) {
                func_800641E0( 0 );
                D_800D2B6C = 0;
            }
            if ( ( pad & 0x8000 ) && D_800D2B6C == 0 ) {
                func_800641E0( 0 );
                D_800D2B6C = 1;
            }
            if ( pad & 0x200000 ) {
                func_800641E0( 1 );
                func_8005537C( &D_800DD53C );
            }
            if ( pad & 0x80000 ) {
                func_800641E0( 2 );
                D_800D2B6C = 1;
                func_8005537C( &D_800DD53C );
                return;
            }
        }
        if ( func_80055398( &D_800DD53C ) ) {
            if ( D_800D2B6C == 0 ) {
                id = D_8010E6C0[D_800DD4C8.unk_24[0]];
                for ( i = 0; i < 3; i++ ) {
                    if ( D_80133DD8.unk_8.unk_0[i] != -1 ) {
                        ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[i]];
                        for ( slot = 0; slot < 5; slot++ ) {
                            if ( ( D_800139CC[id].unk_1 >> ( 4 - slot ) ) & 1 ) {
                                if ( ( D_800139CC[id].unk_0_0 >> D_80133DD8.unk_8.unk_0[i] ) & 1 ) {
                                    func_80046EE0( ch, slot, func_80046058( id ) );
                                }
                                break;
                            }
                        }
                    }
                }
            }
            func_800A9D98();
            D_800D2B58 = 0;
            func_800A9D50( 5 );
            D_800D2B60 = -1;
            D_800D2B68 = 1;
        }
    } else if ( D_800D2B58 == 102 ) {
        if ( D_8012CC18.unk_9E == 1 || D_8012CC18.unk_9E == 4 ) {
            func_800641E0( 24 );
            D_800D2B58 = 103;
            D_800D2974.x = 24;
            D_800D2974.y = 96;
            D_800D2974.w = 48;
            D_800D2974.h = 48;
            func_8005530C( &D_800DD53C, &D_800D2974, 0 );
            D_800D2B6C = 0;
        }
    } else if ( D_800D2B58 == 103 ) {
        if ( D_800DD53C.unk_0 == 3 ) {
            if ( ( pad & 0x4000 ) && D_800D2B6C == 1 ) {
                func_800641E0( 0 );
                D_800D2B6C = 0;
            }
            if ( ( pad & 0x8000 ) && D_800D2B6C == 0 ) {
                func_800641E0( 0 );
                D_800D2B6C = 1;
            }
            if ( pad & 0x200000 ) {
                func_800641E0( 1 );
                func_8005537C( &D_800DD53C );
            }
            if ( pad & 0x80000 ) {
                func_800641E0( 2 );
                D_800D2B6C = 1;
                func_8005537C( &D_800DD53C );
                return;
            }
        }
        if ( func_80055398( &D_800DD53C ) ) {
            if ( D_800D2B6C == 0 ) {
                func_800A9E4C();
                D_800D2B58 = 1;
                D_800D2B5C = 1;
                func_800A9D50( 1 );
            } else {
                func_800A9D98();
                D_800D2B58 = 0;
                D_800D2B60 = -1;
                if ( D_800D2B68 == 0 ) {
                    func_800A9D50( 0 );
                } else {
                    func_800A9D50( 5 );
                }
            }
        }
    }

    if ( ( pad & 0x80000 ) && D_800D2B58 == 1 ) {
        func_800641E0( 2 );
        func_800A9D98();
        D_800D2B58 = 0;
        D_800D2B60 = -1;
        if ( D_800D2B68 == 0 ) {
            func_800A9D50( 0 );
        } else {
            func_800A9D50( 5 );
        }
    }
    if ( D_800D2B64 >= 0 ) {
        if ( redraw ) {
            func_800540F4( D_80012B18[D_8010E6C0[D_800D2B64]], 256, 500, 30, 0,
                           D_800D2558 | 0x300 );
            D_800D296C.x = 16;
            D_800D296C.y = 168;
            D_800D296C.w = 288;
            D_800D296C.h = 48;
            func_8005530C( &D_800DD524, &D_800D296C, 10 );
        }
    } else {
        func_8005537C( &D_800DD524 );
    }
}
#endif

/*
================
func_800AAB04

Draws the sell menu: the two-column list with icons and counts (mode 0) or the entry being sold
with its count and price (other modes), the money panel and the cursor.
================
*/
void func_800AAB04( u_long *ot, s32 arg1 )
{
    s32 i;
    s32 id;     // RULE-EXCEPTION: R30, also the count in the second loop; retail loads both into
                // $s3 (one pseudo)

    if ( D_800D2B58 == 0 ) {
        func_80057ADC( ot, &D_800DD4C8.unk_0 );
        for ( i = 0; i < 14; i++ ) {
            if ( D_80104E00[i + D_800DD4C8.unk_22] != 0 ) {
                id = D_8010E6C0[i + D_800DD4C8.unk_22];
                func_80057310( ( ( i % 2 ) << 7 ) | 20, i / 2 * 13 + 12, 12, 12, id % 20 * 12,
                               id / 20 * 12, D_80011C3C[id]->unk_0 * 16, 499 );
            }
        }
    } else {
        func_80057ADC( ot, &D_800DD50C );
        id = D_8010E6C0[D_800DD4C8.unk_24[0]];
        func_80057310( 12, 24, 12, 12, id % 20 * 12, id / 20 * 12, D_80011C3C[id]->unk_0 * 16,
                       499 );
    }
    func_80057424( 832, 256 );

    if ( D_800D2B58 == 0 ) {
        func_80057ADC( ot, &D_800DD4C8.unk_0 );
        for ( i = 0; i < 14; i++ ) {
            if ( D_80104E00[i + D_800DD4C8.unk_22] != 0 ) {
                id = D_8010E6C0[i + D_800DD4C8.unk_22];
                D_800D2554.unk_0 = -7;
                func_80057704( ( ( i % 2 ) << 7 ) | 32, i / 2 * 13 + 13, D_800D2558, 0, "%10s",
                               D_80011C3C[id]->unk_1 );
                id = D_80104E00[i + D_800DD4C8.unk_22];
                D_800D2554.unk_0 = 8;
                func_80057704( ( ( i % 2 ) << 7 ) | 124, i / 2 * 13 + 13, D_800D2558, 0, "%2d",
                               id );
            }
        }
    } else {
        func_80057ADC( ot, &D_800DD50C );
        id = D_8010E6C0[D_800DD4C8.unk_24[0]];
        D_800D2554.unk_0 = -7;
        func_80057704( 25, 24, D_800D2558, 0, "%10s", D_80011C3C[id]->unk_1 );
        func_80057704( 8, 80, 4, 0, D_800195B0[21] );
        D_800D2554.unk_0 = 8;
        func_80057704( 76, 92, 4, 0, ":" );
        func_80057704( 68, 44, D_800D2558, 0, "%2d", D_800D2B5C );
        func_80057704( 28, 64, D_800D2558, 0, "%7ld",
                       D_800D2B5C * ( D_800139CC[id].unk_1A * 3 / 4 ) );
        func_80057704( 84, 92, 4, 0, "%2d", func_800460CC( D_8010E6C0[D_800DD4C8.unk_24[0]] ) );
    }

    func_80057ADC( ot, &D_800DD4F4 );
    D_800D2554.unk_0 = 8;
    func_80057704( 28, 10, D_800D2558, 0, "%7ld", D_80133DD8.unk_404 );
    func_80057424( 960, 256 );
    func_80057310( 88, 13, 24, 8, 144, 32, 960, 263 );
    if ( D_800D2B58 != 0 ) {
        func_80057ADC( ot, &D_800DD50C );
        func_80057310( 84, 47, 24, 8, 208, 24, 960, 263 );
        func_80057310( 84, 67, 24, 8, 144, 32, 960, 263 );
    }
    func_80057424( 896, 256 );

    if ( D_800D2B58 == 0 ) {
        func_80057ADC( ot, &D_800DD4C8.unk_0 );
        func_800574CC( ( ( ( D_800DD4C8.unk_24[0] - D_800DD4C8.unk_22 ) % 2 ) << 7 ) | 18,
                       ( D_800DD4C8.unk_24[0] - D_800DD4C8.unk_22 ) / 2 * 13 + 12, 124, 12, 2 );
        func_80057A7C( D_800DD4C8.unk_24[0] * 78 / ( D_800D2D5A - 1 ) + 12 );
    } else {
        func_80057ADC( ot, &D_800DD50C );
        func_800574CC( 10, 24, 107, 12, 1 );
    }
    func_800555A8( D_800D2B58 == 0 ? &D_800DD4C8.unk_0 : &D_800DD50C, ot, arg1, 0 );
    func_800555A8( &D_800DD4F4, ot, arg1, 0 );

    if ( D_800D2B64 >= 0 ) {
        func_80057ADC( ot - 1, &D_800DD524 );
        func_80057310( 10, 10, 240, 12, 0, 244, 960, 271 );
        func_80057424( 256, 500 );
        func_800555A8( &D_800DD524, ot - 1, arg1, 0 );
    }
}


/*
================
func_800AB288
================
*/
void func_800AB288( void )
{
    func_80045B58( NULL );
    D_800D2954.x = 16;
    D_800D2954.y = 56;
    D_800D2954.w = 288;
    D_800D2954.h = 112;
    D_800D295C.x = 176;
    D_800D295C.y = 24;
    D_800D295C.w = 128;
    D_800D295C.h = 32;
    D_800D2964.x = 16;
    D_800D2964.y = 56;
    D_800D2964.w = 128;
    D_800D2964.h = 112;
    func_8005530C( &D_800DD4C8.unk_0, &D_800D2954, 8 );
    func_8005530C( &D_800DD4F4, &D_800D295C, 8 );
    func_8005530C( &D_800DD50C, &D_800D2964, 8 );
    D_800DD4C8.unk_22 = 0;
    D_800DD4C8.unk_24[0] = 0;
    D_800D2B68 = 0;
    D_800D2B58 = 0;
    D_800D2B60 = -1;
    func_800A9D50( 6 );
}

/*
================
func_800AB368

Closes the three panels of this menu.
================
*/
void func_800AB368( void )
{
    func_8005537C( &D_800DD4C8.unk_0 );
    func_8005537C( &D_800DD4F4 );
    func_8005537C( &D_800DD50C );
}

/*
================
func_800AB3B0

Sell menu input. Mode 0 moves the cursor over D_8010E6C0 and picks an entry that has a price,
mode 1 sets the count to sell (D_800D2B5C, 1 to the count owned) and on confirm pays 3/4 of the
price per entry and takes the entries out of the lists. The description panel D_800DD524 is
redrawn when the cursor moves.
================
*/
void func_800AB3B0( s32 pad )
{
    unkWindow_t *win;
    s32 redraw;
    s32 prev;
    s32 id;
    s32 owned;  // RULE-EXCEPTION: R30, the count owned, then the slot func_80046058 returns;
                // retail keeps both in $s1 (one pseudo), a separate slot loses a saved register
    char *text;

    redraw = 0;
    D_800D2B64 = -1;
    if ( D_800D2B58 == 0 ) {
        if ( --D_800D2B60 < -1 ) {
            D_800D2B60 = -1;
        }
        if ( D_800D2B60 == 0 ) {
            func_800A9D50( D_800D2B68 == 0 ? 6 : 9 );
        }
        win = &D_800DD4C8;
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2D5A, 7, 2, 0 ) ) {
        case -1:
            D_800D2B64 = win->unk_24[0];
            if ( prev != D_800D2B64 || func_80055398( &D_800DD524 ) ) {
                redraw = 1;
            }
            break;
        case 1:
            if ( D_80104E00[win->unk_24[0]] != 0 ) {
                id = D_8010E6C0[win->unk_24[0]];
                if ( D_800139CC[id].unk_1A == 0 ) {
                    func_800A9D50( 7 );
                    D_800D2B60 = 90;
                } else {
                    D_800D2B58 = 1;
                    D_800D2B5C = 1;
                    func_800A9D50( 8 );
                }
            }
            break;
        case 2:
            func_800A6DE8();
            return;
        }
    } else if ( D_800D2B58 == 1 ) {
        owned = D_80104E00[D_800DD4C8.unk_24[0]];
        if ( pad & 0x10000 ) {
            if ( --D_800D2B5C <= 0 ) {
                D_800D2B5C = 1;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++D_800D2B5C > owned ) {
                D_800D2B5C = owned;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x8000 ) {
            if ( ( D_800D2B5C -= 10 ) <= 0 ) {
                D_800D2B5C = 1;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x4000 ) {
            if ( ( D_800D2B5C += 10 ) > owned ) {
                D_800D2B5C = owned;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x300000 ) {
            func_800641E0( 1 );
            id = D_8010E6C0[D_800DD4C8.unk_24[0]];
            D_800D2B58 = 2;
            func_800A9D50( 4 );
            D_80133DD8.unk_404 += D_800D2B5C * ( D_800139CC[id].unk_1A * 3 / 4 );
            if ( D_80133DD8.unk_404 > 9999999 ) {
                D_80133DD8.unk_404 = 9999999;
            }
            owned = func_80046058( id );
            D_80133DD8.unk_174[owned] = id;
            D_80133DD8.unk_274[owned] -= D_800D2B5C;
            D_80104E00[D_800DD4C8.unk_24[0]] -= D_800D2B5C;
        }
    } else if ( ++D_800D2B58 >= 62 ) {
        D_800D2B58 = 0;
        func_800A9D50( 9 );
        D_800D2B60 = -1;
        D_800D2B68 = 1;
    }

    if ( ( pad & 0x80000 ) && D_800D2B58 == 1 ) {
        func_800641E0( 2 );
        D_800D2B58 = 0;
        D_800D2B60 = -1;
        func_800A9D50( D_800D2B68 == 0 ? 6 : 9 );
    }
    if ( D_800D2B64 >= 0 ) {
        if ( redraw ) {
            if ( D_80104E00[D_800D2B64] != 0 ) {
                text = D_80012B18[D_8010E6C0[D_800D2B64]];
            } else {
                text = NULL;
            }
            func_800540F4( text, 256, 500, 30, 0, D_800D2558 | 0x300 );
            D_800D296C.x = 16;
            D_800D296C.y = 168;
            D_800D296C.w = 288;
            D_800D296C.h = 48;
            func_8005530C( &D_800DD524, &D_800D296C, 10 );
        }
    } else {
        func_8005537C( &D_800DD524 );
    }
}


/*
================
func_800AB91C
================
*/
s16 func_800AB91C( s32 i )
{
    return D_80015F2C[D_80133DD8.unk_374[i].unk_0].unk_2 + D_80019760[D_80133DD8.unk_374[i].unk_0][D_80133DD8.unk_374[i].unk_1[0]];
}

/*
================
func_800AB988
================
*/
s16 func_800AB988( s32 i )
{
    return D_80015F2C[D_80133DD8.unk_374[i].unk_0].unk_0 + D_80133DD8.unk_374[i].unk_1[1] * 2;
}

/*
================
func_800AB9D0
================
*/
s16 func_800AB9D0( s32 i )
{
    return D_80015F2C[D_80133DD8.unk_374[i].unk_0].unk_1 + D_80133DD8.unk_374[i].unk_1[2];
}

/*
================
func_800ABA18

Refreshes D_80133DD8.unk_374[i].unk_4 from func_800AB9D0; returns 1 when it changed.
================
*/
s32 func_800ABA18( s32 i )
{
    if ( D_80133DD8.unk_374[i].unk_4 != func_800AB9D0( i ) ) {
        D_80133DD8.unk_374[i].unk_4 = func_800AB9D0( i );
        return 1;
    }
    return 0;
}

/*
================
func_800ABA94

Draws the ARM upgrade list: per ARM its name, the three stat levels and the level count, the ARM
icon and the stat labels; then the cursor, or the confirm panel in mode 2.
================
*/
void func_800ABA94( u_long *ot, s32 arg1 )
{
    s32 i;
    s32 n;      // RULE-EXCEPTION: R30, the ARM in the first loop, the icon number in the second
    s32 id;     // RULE-EXCEPTION: R30, the ARM's slot in the first loop, the icon's CLUT row in the
                // second. The icon's n = 260 and id = 2 are dead after folding but stay in the loop
                // until flow, because both are used elsewhere: loop.c then moves them, then 156, and
                // no longer has the threshold for 32 and 499, as retail (one-use locals are deleted
                // by cse first, and 32 is hoisted as well)
    s16 x;
    s16 w;

    func_80057ADC( ot, &D_800DD4C8.unk_0 );
    if ( D_800D2B58 != 2 ) {
        for ( i = 0; i < D_800D2D5A; i++ ) {
            n = D_8010E6C0[i];
            id = D_80104E00[i];
            D_800D2554.unk_0 = -7;
            func_80057704( 24, i * 16 + 11, D_800D2558, 0, "%10s", D_80015DD0[n] + 1 );
            D_800D2554.unk_0 = 6;
            func_80057704( 128, i * 16 + 13, D_800D2558, 1, "%3d", func_800AB91C( id ) );
            func_80057704( 172, i * 16 + 13, D_800D2558, 1, "%2d%%", func_800AB988( id ) );
            func_80057704( 224, i * 16 + 13, D_800D2558, 1, "%2ld/%2d", D_80133DD8.unk_374[id].unk_4,
                           func_800AB9D0( id ) );
        }
        func_80057424( 960, 256 );
        for ( i = 0; i < D_800D2D5A; i++ ) {
            n = 260;
            id = 2;
            func_80057310( 11, i * 16 + 10, 12, 12, n % 20 * 12, n / 20 * 12, id * 16, 499 );
        }
        func_80057424( 832, 256 );
        for ( i = 0; i < D_800D2D5A; i++ ) {
            func_80057310( 104, i * 16 + 12, 24, 8, 144, 0, 960, 263 );
            func_80057310( 148, i * 16 + 12, 24, 8, 112, 48, 960, 263 );
            func_80057310( 192, i * 16 + 12, 32, 8, 144, 48, 960, 263 );
        }
        func_80057424( 896, 256 );
    }

    if ( D_800D2B58 == 0 ) {
        func_800574CC( 11, ( D_800DD4C8.unk_24[0] - D_800DD4C8.unk_22 ) * 16 | 9, 243, 14, 2 );
    } else if ( D_800D2B58 == 1 ) {
        // BUG: x and w stay unset when D_800D2B5C is outside 0..2
        switch ( D_800D2B5C ) {
        case 0:
        case 1:
            x = D_800D2B5C * 44 + 104;
            w = 42;
            break;
        case 2:
            x = 192;
            w = 62;
            break;
        }
        func_800574CC( x, ( D_800DD4C8.unk_24[0] - D_800DD4C8.unk_22 ) * 16 | 9, w, 14, 2 );
        func_800574CC( 11, ( D_800DD4C8.unk_24[0] - D_800DD4C8.unk_22 ) * 16 | 10, 92, 12, 1 );
    } else {
        func_80057ADC( ot, &D_800DD4F4 );
        D_800D2554.unk_0 = 8;
        func_80057704( 16, 10, D_800D2558, 0, "%7ld", D_80133DD8.unk_404 );
        func_80057424( 960, 256 );
        func_80057310( 76, 13, 24, 8, 144, 32, 960, 263 );
        func_80057424( 896, 256 );
        func_80057ADC( ot, &D_800DD50C );
        func_80057310( 10, 10, 36, 12, 0, 244, 960, 271 );
        func_80057424( 192, 500 );
        func_80057310( 10, 26, 36, 12, 0, 244, 960, 271 );
        func_80057424( 256, 500 );
        func_800574CC( 8, D_800D2B6C * 16 | 10, 32, 12, 2 );
    }

    if ( D_800D2B58 != 2 ) {
        func_800555A8( &D_800DD4C8.unk_0, ot, arg1, 0 );
    } else {
        func_800555A8( &D_800DD4F4, ot, arg1, 0 );
        func_800555A8( &D_800DD50C, ot, arg1, 0 );
    }

    func_80057ADC( ot - 1, &D_800DD524 );
    if ( D_800D2B64 >= 0 ) {
        func_80057310( 10, 10, 240, 12, 0, 244, 960, 271 );
        func_80057424( 128, 500 );
        func_800555A8( &D_800DD524, ot - 1, arg1, 0 );
    }
}

/*
================
func_800AC0B8
================
*/
void func_800AC0B8( void )
{
    s32 i;

    D_800D2D5A = 0;
    for ( i = 0; i < 8; i++ ) {
        if ( D_80133DD8.unk_374[i].unk_0 != 0xFF ) {
            D_8010E6C0[D_800D2D5A] = D_80133DD8.unk_374[i].unk_0;
            D_80104E00[D_800D2D5A] = i;
            D_800D2D5A++;
        }
    }
    D_800D2954.x = 24;
    D_800D2954.y = 24;
    D_800D2954.w = 272;
    D_800D2954.h = 144;
    D_800D295C.x = 184;
    D_800D295C.y = 24;
    D_800D295C.w = 112;
    D_800D295C.h = 32;
    D_800D2964.x = 24;
    D_800D2964.y = 112;
    D_800D2964.w = 48;
    D_800D2964.h = 48;
    func_8005530C( &D_800DD4C8.unk_0, &D_800D2954, 8 );
    func_8005530C( &D_800DD4F4, &D_800D295C, 8 );
    func_8005530C( &D_800DD50C, &D_800D2964, 8 );
    D_800DD4C8.unk_22 = 0;
    D_800DD4C8.unk_24[0] = 0;
    D_800D2B68 = 0;
    D_800D2B58 = 0;
    D_800D2B60 = -1;
    func_800A9D50( 0 );
    func_800540F4( D_8010DFB8.unk_DC[6], 192, 500, 5, 0, D_800D2558 | 0x300 );
    func_800540F4( D_8010DFB8.unk_DC[7], 256, 500, 5, 0, D_800D2558 | 0x300 );
    func_800641E0( 24 );
}

/*
================
func_800AC268

Closes the three panels of this menu.
================
*/
void func_800AC268( void )
{
    func_8005537C( &D_800DD4C8.unk_0 );
    func_8005537C( &D_800DD4F4 );
    func_8005537C( &D_800DD50C );
}

/*
================
func_800AC2B0

ARM upgrade input. Mode 0 picks an ARM from the list, mode 1 picks one of its three stats
(D_800D2B5C) and quotes the cost of the next level, mode 2 confirms (D_800D2B6C 0 = yes): it
charges the money, raises the level and fills the message arguments with the name, the stat and
the gain. The description panel D_800DD524 is redrawn when the cursor moves.
================
*/
void func_800AC2B0( s32 pad )
{
    unkWindow_t *win;
    s32 n;      // RULE-EXCEPTION: R30, the cursor before the move, then the ARM's slot;
                // retail keeps both in $s0 (one pseudo), as in func_800ADF9C
    s32 redraw;
    s32 id;

    D_800D2B64 = -1;
    redraw = 0;
    if ( D_800D2B58 == 0 ) {
        if ( --D_800D2B60 < -1 ) {
            D_800D2B60 = -1;
        }
        if ( D_800D2B60 == 0 ) {
            func_800A9D50( 0 );
        }
        win = &D_800DD4C8;
        n = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2D5A, 8, 1, 0 ) ) {
        case -1:
            D_800D2B64 = D_8010E6C0[win->unk_24[0]];
            if ( n != win->unk_24[0] || func_80055398( &D_800DD524 ) ) {
                redraw = 1;
            }
            break;
        case 1:
            D_800D2B58 = 1;
            D_800D2B5C = 0;
            func_800A9D50( 1 );
            break;
        case 2:
            D_800D2D98 = 1;
            func_800A6DE8();
            return;
        }
    } else if ( D_800D2B58 == 1 ) {
        if ( --D_800D2B60 < -1 ) {
            D_800D2B60 = -1;
        }
        if ( D_800D2B60 == 0 ) {
            func_800A9D50( 1 );
        }
        if ( pad & 0x80000 ) {
            func_800641E0( 2 );
            D_800D2B58 = 0;
            func_800A9D50( 0 );
        }
        if ( pad & 0x20000 ) {
            if ( ++D_800D2B5C >= 3 ) {
                D_800D2B5C = 2;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x10000 ) {
            if ( --D_800D2B5C < 0 ) {
                D_800D2B5C = 0;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            n = D_80104E00[D_800DD4C8.unk_24[0]];
            id = D_8010E6C0[D_800DD4C8.unk_24[0]];
            if ( D_80133DD8.unk_374[n].unk_1[D_800D2B5C] >= 7 ) {
                func_800641E0( 3 );
                D_800D2B60 = 90;
                func_800A9D50( 3 );
            } else {
                func_800641E0( 1 );
                D_800D2B58 = 2;
                D_800D2B6C = 0;
                D_8010DFB8.unk_0[3].n =
                    D_800197E4[id][D_80133DD8.unk_374[n].unk_1[D_800D2B5C]][D_800D2B5C];
                func_800A9D50( 2 );
            }
        }
    } else if ( D_800D2B58 == 2 ) {
        if ( pad & 0x80000 ) {
            func_800641E0( 2 );
            D_800D2B58 = 1;
            func_800A9D50( 1 );
        }
        if ( pad & 0x8000 ) {
            if ( ++D_800D2B6C >= 2 ) {
                D_800D2B6C = 1;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x4000 ) {
            if ( --D_800D2B6C < 0 ) {
                D_800D2B6C = 0;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            id = D_8010E6C0[D_800DD4C8.unk_24[0]];
            n = D_80104E00[D_800DD4C8.unk_24[0]];
            if ( D_800D2B6C == 1 ) {
                func_800641E0( 1 );
                D_800D2B58 = 1;
                func_800A9D50( 1 );
            } else if ( D_80133DD8.unk_404
                        - D_800197E4[id][D_80133DD8.unk_374[n].unk_1[D_800D2B5C]][D_800D2B5C]
                        < 0 ) {
                func_800641E0( 3 );
                D_800D2B58 = 1;
                D_800D2B60 = 90;
                func_800A9D50( 5 );
            } else {
                func_800641E0( 1 );
                D_80133DD8.unk_404 -=
                    D_800197E4[id][D_80133DD8.unk_374[n].unk_1[D_800D2B5C]][D_800D2B5C];
                D_80133DD8.unk_374[n].unk_1[D_800D2B5C]++;
                func_800A9D50( 4 );
                D_8010DFB8.unk_0[0].str = D_80015DD0[id] + 1;
                D_800D2D98 = 0;
                D_8010DFB8.unk_0[1].str = D_8010DFB8.unk_DC[D_800D2B5C + 8];
                switch ( D_800D2B5C ) {
                case 0:
                    D_8010DFB8.unk_0[2].n = D_80019760[id][D_80133DD8.unk_374[n].unk_1[0]]
                                            - D_80019760[id][D_80133DD8.unk_374[n].unk_1[0] - 1];
                    break;
                case 1:
                    D_8010DFB8.unk_0[2].n = 2;
                    break;
                case 2:
                    D_8010DFB8.unk_0[2].n = 1;
                    break;
                }
                func_800A6DE8();
                return;
            }
        }
    }

    if ( D_800D2B64 >= 0 ) {
        if ( redraw ) {
            func_800540F4( D_80015E4C[D_800D2B64], 128, 500, 30, 0, D_800D2558 | 0x300 );
            D_800D296C.x = 24;
            D_800D296C.y = 168;
            D_800D296C.w = 272;
            D_800D296C.h = 48;
            func_8005530C( &D_800DD524, &D_800D296C, 10 );
        }
    } else {
        func_8005537C( &D_800DD524 );
    }
}

/*
================
func_800AC994

Returns 1 when id is in the 64-entry list D_80133DD8.unk_3C4.
================
*/
s32 func_800AC994( s32 id )
{
    s32 found;
    s32 i;

    found = 0;
    for ( i = 0; i < 64; i++ ) {
        if ( D_80133DD8.unk_3C4[i] == id ) {
            found = 1;
            break;
        }
    }
    return found;
}

/*
================
func_800AC9D4
================
*/
void func_800AC9D4( u_long *ot, s32 arg1 )
{
    s32 i;
    s32 j;
    s32 n;
    s32 clut;

    func_80057ADC( ot, &D_800DD524 );
    if ( D_800D2B58 == 2 ) {
        for ( i = 0; i < 4; i++ ) {
            D_800DD524.unk_6 = ( D_800D2B74 == i ) ? 128 : 64;
            func_80057310( 8, i * 16 + 26, 20, 14, i * 20, 80, 976, 266 );
            D_800DD524.unk_6 = ( D_800D2B76 == i ) ? 128 : 64;
            func_80057310( i * 22 + 32, 10, 20, 14, i * 20, 80, 976, 266 );
            func_80057424( 896, 256 );
            D_800DD524.unk_6 = 128;
            for ( j = 0; j < 4; j++ ) {
                if ( func_800AC994( D_80019938[D_800D2B7C][D_800D2B78][j][i] ) ) {
                    if ( D_800D2B78 ) {
                        n = 263;
                        clut = 11;
                    } else {
                        n = 262;
                        clut = 1;
                    }
                    func_80057310( i * 22 + 36, j * 16 + 27, 12, 12, n % 20 * 12, n / 20 * 12,
                                   clut * 16, 499 );
                    func_80057424( 832, 256 );
                }
            }
        }
        func_800574CC( D_800D2B76 * 22 + 32, D_800D2B74 * 16 + 26, 20, 14, 2 );
        func_800555A8( &D_800DD524, ot, arg1, 0 );
    }

    func_80057ADC( ot, &D_800DD50C );
    if ( D_800D2B58 == 1 || D_800D2B58 == 2 ) {
        for ( i = 0; i < 2; i++ ) {
            func_80057310( 28, i * 16 + 10, 40, 12, i * 40, 244, 960, 271 );
        }
        func_80057424( 192, 500 );
        func_80057310( 14, 10, 12, 12, 24, 156, 16, 499 );
        func_80057310( 14, 26, 12, 12, 36, 156, 176, 499 );
        func_80057424( 832, 256 );
        func_800574CC( 8, D_800D2B78 * 16 + 10, 64, 12, D_800D2B58 == 1 ? 2 : 1 );
        func_800555A8( &D_800DD50C, ot, arg1, 0 );
    }

    func_80057ADC( ot, &D_800DD554 );
    if ( D_800D2B58 == 4 ) {
        if ( D_800DD554.unk_0 == 3 ) {
            func_80057310( 10, 10, 24, 12, 128, 244, 960, 271 );
            func_80057310( 10, 26, 24, 12, 152, 244, 960, 271 );
            func_80057424( 192, 500 );
            func_800574CC( 8, D_800D2B70 * 16 | 10, 32, 12, 2 );
        }
        func_800555A8( &D_800DD554, ot, arg1, 0 );
    }

    func_80057ADC( ot, &D_800DD53C );
    func_80057310( 8, 10, 80, 12, 0, 244, 960, 271 );
    func_80057310( 8, 42, 72, 12, 80, 244, 960, 271 );
    func_80057310( 8, 74, 72, 12, 152, 244, 960, 271 );
    func_80057424( 256, 500 );
    func_80057310( 24, 26, 40, 12, D_800D2B78 * 40, 244, 960, 271 );
    func_80057424( 192, 500 );
    if ( D_800D2B58 >= 2 ) {
        func_80057310( 32, 58, 32, 12, 176, 244, 960, 271 );
        func_80057310( 32, 90, 32, 12, 208, 244, 960, 271 );
        func_80057424( 192, 500 );
        func_80057310( 12, 56, 20, 14, D_800D2B74 * 20, 80, 976, 266 );
        func_80057310( 12, 88, 20, 14, D_800D2B76 * 20, 80, 976, 266 );
        func_80057424( 896, 256 );
    }
    // RULE-EXCEPTION: R30, the icon number reuses j; a fresh local moves it from $s0 to $t1
    if ( D_800D2B78 ) {
        j = 263;
        clut = 11;
    } else {
        j = 262;
        clut = 1;
    }
    func_80057310( 10, 26, 12, 12, j % 20 * 12, j / 20 * 12, clut * 16, 499 );
    func_80057424( 832, 256 );
    func_800555A8( &D_800DD53C, ot, arg1, 0 );
}

/*
================
func_800AD114

Draws the two-column item list (18 rows from unk_22) and its cursor.
================
*/
void func_800AD114( u_long *ot, s32 arg1 )
{
    s32 i;
    s32 row;
    s32 id;
    s32 n;      // RULE-EXCEPTION: R30, item id in the first loop, icon number in the second;
                // splitting it moves the first loop's id out of $t1
    s32 clut;

    func_80057ADC( ot, &D_800DD4C8.unk_0 );
    for ( i = 0; i < 18; i++ ) {
        row = i + D_800DD4C8.unk_22;
        if ( row < D_800D2D5A ) {
            n = D_8010E6C0[row];
            if ( n != 0xFF ) {
                D_800D2554.unk_0 = -7;
                func_80057704( i % 2 * 104 + 24, i / 2 * 12 + 11, D_800D2558, 0, "%10s",
                               D_80016524[n] + 1 );
            }
        }
    }
    func_80057424( 960, 256 );

    for ( i = 0; i < 18; i++ ) {
        row = i + D_800DD4C8.unk_22;
        if ( row < D_800D2D5A ) {
            id = D_8010E6C0[row];
            if ( id != 0xFF ) {
                if ( id / 16 & 1 ) {
                    n = 263;
                    clut = 11;
                } else {
                    n = 262;
                    clut = 1;
                }
                func_80057310( i % 2 * 104 + 12, i / 2 * 12 + 10, 12, 12, n % 20 * 12,
                               n / 20 * 12, clut * 16, 499 );
            }
        }
    }
    func_80057424( 832, 256 );

    func_800574CC( ( D_800DD4C8.unk_24[0] - D_800DD4C8.unk_22 ) % 2 * 104 + 10,
                   ( D_800DD4C8.unk_24[0] - D_800DD4C8.unk_22 ) / 2 * 12 + 10, 96, 12, 2 );
    func_80057A7C( D_800DD4C8.unk_24[0] * 96 / ( D_800D2D5A - 1 ) + 10 );
    func_800555A8( &D_800DD4C8.unk_0, ot, arg1, 0 );

    func_80057ADC( ot - 1, &D_800DD554 );
    if ( D_800D2B64 >= 0 ) {
        if ( D_8010E6C0[D_800D2B64] != 0xFF ) {
            func_80057310( 10, 10, 240, 12, 0, 244, 960, 271 );
            func_80057424( 256, 500 );
        }
        func_800555A8( &D_800DD554, ot - 1, arg1, 0 );
    }
}

/*
================
func_800AD4A4
================
*/
void func_800AD4A4( u_long *ot, s32 arg1 )
{
    s32 n;

    if ( D_800D2B58 == 0 ) {
        func_80057ADC( ot, &D_800DD4F4 );
        if ( D_800DD4F4.unk_0 == 3 ) {
            func_80057310( 10, 10, 32, 12, 0, 244, 960, 271 );
            func_80057310( 10, 26, 64, 12, 32, 244, 960, 271 );
            func_80057310( 10, 42, 80, 12, 96, 244, 960, 271 );
            func_80057424( 192, 500 );
            func_800574CC( 8, D_800D2B6C * 16 | 10, 80, 12, 2 );
        }
        func_800555A8( &D_800DD4F4, ot, arg1, 0 );

        func_80057ADC( ot, &D_800DFF40 );
        D_800D2554.unk_0 = -7;
        func_80057704( 8, 10, 4, 0, D_800195B0[20] );
        n = func_800460CC( 27 );
        D_800D2554.unk_0 = 8;
        func_80057704( 88, 10, 4, 0, ":" );
        func_80057704( 104, 10, D_800D2558, 0, "%2d", n );
        func_80057424( 960, 256 );
        func_800555A8( &D_800DFF40, ot, arg1, 0 );
    } else if ( D_800D2B58 >= 1 && D_800D2B58 <= 4 ) {
        switch ( D_800D2B6C ) {
        case 0:
            func_800AC9D4( ot, arg1 );
            break;
        case 1:
        case 2:
            func_800AD114( ot, arg1 );
            break;
        }
    }
}

/*
================
func_800AD6F8
================
*/
void func_800AD6F8( u8 n )
{
    D_800D2B7C = n - 1;
    D_800D2954.x = 48;
    D_800D2954.y = 20;
    D_800D2954.w = 224;
    D_800D2954.h = 128;
    D_800D295C.x = 24;
    D_800D295C.y = 80;
    D_800D295C.w = 96;
    D_800D295C.h = 64;
    D_800D2964.x = 24;
    D_800D2964.y = 32;
    D_800D2964.w = 80;
    D_800D2964.h = 48;
    D_800D296C.x = 48;
    D_800D296C.y = 48;
    D_800D296C.w = 128;
    D_800D296C.h = 96;
    D_800D2974.x = 184;
    D_800D2974.y = 32;
    D_800D2974.w = 112;
    D_800D2974.h = 112;
    func_8005530C( &D_800DD4C8.unk_0, &D_800D2954, 8 );
    func_8005530C( &D_800DD4F4, &D_800D295C, 0 );
    func_8005530C( &D_800DD50C, &D_800D2964, 8 );
    func_8005530C( &D_800DD524, &D_800D296C, 8 );
    func_8005530C( &D_800DD53C, &D_800D2974, 8 );
    D_800D29B4.x = 168;
    D_800D29B4.y = 24;
    D_800D29B4.w = 128;
    D_800D29B4.h = 32;
    func_8005530C( &D_800DFF40, &D_800D29B4, 8 );

    D_800DD4C8.unk_22 = 0;
    D_800DD4C8.unk_24[0] = 0;
    D_800D2B58 = 0;
    D_800D2B60 = -1;
    D_800D2B6C = 0;
    D_800D2D98 = 0;
    if ( D_8010DFB8.unk_0[3].n >= 99 && D_8010DFB8.unk_0[3].n <= 100 ) {
        D_800D2B58 = 1;
        D_800D2B6C = D_8010DFB8.unk_0[3].n - 99;
        if ( D_8010DFB8.unk_0[3].n == 99 ) {
            func_800A9D50( 9 );
        } else {
            func_800A9D50( 12 );
        }
    }
    func_800540F4( D_8010DFB8.unk_DC[0], 192, 500, 22, 0, D_800D2558 | 0x300 );
    func_800641E0( 24 );
}

/*
================
func_800AD900
================
*/
void func_800AD900( void )
{
    func_8005537C( &D_800DD4C8.unk_0 );
    func_8005537C( &D_800DD4F4 );
    func_8005537C( &D_800DD50C );
    func_8005537C( &D_800DD524 );
    func_8005537C( &D_800DD53C );
    func_8005537C( &D_800DFF40 );
}

/*
================
func_800AD978
================
*/
void func_800AD978( void )
{
    D_8010DFB8.unk_0[8].str = D_8010DFB8.unk_DC[D_800D2B74 + 3];
    D_8010DFB8.unk_0[9].str = D_8010DFB8.unk_DC[D_800D2B76 + 3];
    func_800540F4( D_8010DFB8.unk_DC[2], 224, 500, 14, 0, D_800D2558 | 0x300 );
    D_8010DFB8.unk_0[7].str = D_80016D18[D_80019938[D_800D2B7C][D_800D2B78][D_800D2B74][D_800D2B76]];
    func_800525DC( &D_8012CC18, D_8010DFB8.unk_DC[15], NULL, D_800D2558 | 0x300 );
}

/*
================
func_800ADA68
================
*/
void func_800ADA68( s32 pad )
{
    s32 moved;

    switch ( D_800D2B58 ) {
    case 1:
        if ( pad & 0x4000 ) {
            if ( --D_800D2B78 < 0 ) {
                D_800D2B78 = 0;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x8000 ) {
            if ( ++D_800D2B78 >= 2 ) {
                D_800D2B78 = 1;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            func_800641E0( 1 );
            D_800D2B74 = 0;
            D_800D2B76 = 0;
            func_800AD978();
            D_800D2B58++;
        }
        if ( pad & 0x80000 ) {
            func_800641E0( 2 );
            D_800D2B58 = 0;
            D_800D2B60 = 90;
            func_800A9D50( 10 );
        }
        break;

    case 2:
        if ( --D_800D2B60 < -1 ) {
            D_800D2B60 = -1;
        }
        if ( D_800D2B60 == 0 ) {
            func_800AD978();
        }
        moved = 0;
        if ( pad & 0x4000 ) {
            if ( --D_800D2B74 < 0 ) {
                D_800D2B74 = 0;
            } else {
                func_800641E0( 0 );
                moved = 1;
            }
        }
        if ( pad & 0x8000 ) {
            if ( ++D_800D2B74 >= 4 ) {
                D_800D2B74 = 3;
            } else {
                func_800641E0( 0 );
                moved = 1;
            }
        }
        if ( pad & 0x10000 ) {
            if ( --D_800D2B76 < 0 ) {
                D_800D2B76 = 0;
            } else {
                func_800641E0( 0 );
                moved = 1;
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++D_800D2B76 >= 4 ) {
                D_800D2B76 = 3;
            } else {
                func_800641E0( 0 );
                moved = 1;
            }
        }
        if ( moved == 1 ) {
            func_800AD978();
            D_800D2B60 = -1;
        }
        if ( pad & 0x200000 ) {
            if ( func_800AC994( D_80019938[D_800D2B7C][D_800D2B78][D_800D2B74][D_800D2B76] ) ) {
                func_800641E0( 3 );
                D_800D2B60 = 90;
                func_800A9D50( 11 );
            } else {
                func_800641E0( 1 );
                D_800D2B58 = 3;
                func_800A9D50( 16 );
            }
        }
        if ( pad & 0x80000 ) {
            func_800641E0( 2 );
            D_800D2B58--;
            func_800A9D50( 9 );
        }
        break;

    case 3:
        if ( D_8012CC18.unk_9E == 1 || D_8012CC18.unk_9E == 4 ) {
            func_800641E0( 24 );
            D_800D2B58 = 4;
            D_800D297C.x = 24;
            D_800D297C.y = 96;
            D_800D297C.w = 48;
            D_800D297C.h = 48;
            func_8005530C( &D_800DD554, &D_800D297C, 0 );
            D_800D2B70 = 0;
        }
        break;

    case 4:
        if ( D_800DD554.unk_0 == 3 ) {
            if ( ( pad & 0x4000 ) && D_800D2B70 == 1 ) {
                func_800641E0( 0 );
                D_800D2B70 = 0;
            }
            if ( ( pad & 0x8000 ) && D_800D2B70 == 0 ) {
                func_800641E0( 0 );
                D_800D2B70 = 1;
            }
            if ( pad & 0x200000 ) {
                func_800641E0( 1 );
                func_8005537C( &D_800DD554 );
            }
            if ( pad & 0x80000 ) {
                func_800641E0( 2 );
                D_800D2B70 = 1;
                func_8005537C( &D_800DD554 );
            }
        }
        if ( func_80055398( &D_800DD554 ) ) {
            if ( D_800D2B70 == 1 ) {
                D_800D2B58 = 2;
                func_800AD978();
            } else {
                D_800D2B58 = 5;
                D_8010DFB8.unk_0[1].n = D_80019938[D_800D2B7C][D_800D2B78][D_800D2B74][D_800D2B76];
            }
        }
        break;
    }
}

/*
================
func_800ADF9C

Item list input: moves the cursor over D_8010E6C0, picks the entry under it (mode 5) or backs out
(mode 0, text 7), and redraws the description panel D_800DD554 when the cursor moves.
================
*/
void func_800ADF9C( s32 pad )
{
    unkWindow_t *win;
    s32 redraw;
    s32 n;      // RULE-EXCEPTION: R30, the cursor before the move, then the picked item id;
                // retail keeps both in $s0 (one pseudo), a second local moves the id to $v1
    s32 item;

    win = &D_800DD4C8;
    redraw = 0;
    n = win->unk_24[0];
    D_800D2B64 = -1;
    switch ( func_80057FF0( win, D_800D2D5A, 9, 2, 0 ) ) {
    case -1:
        D_800D2B64 = win->unk_24[0];
        if ( n != D_800D2B64 || func_80055398( &D_800DD554 ) ) {
            redraw = 1;
        }
        break;
    case 1:
        n = D_8010E6C0[win->unk_24[0]];
        if ( n != 0xFF ) {
            D_800D2B58 = 5;
            D_8010DFB8.unk_0[0].str = D_80016524[n] + 1;
            D_8010DFB8.unk_0[1].n = n;
        }
        break;
    case 2:
        D_800D2B58 = 0;
        func_800A9D50( 7 );
        break;
    }

    if ( D_800D2B64 >= 0 ) {
        if ( redraw ) {
            item = D_8010E6C0[D_800D2B64];
            if ( item != 0xFF ) {
                func_800540F4( D_80016D18[item], 256, 500, 30, 0, D_800D2558 | 0x300 );
            }
            D_800D297C.x = 24;
            D_800D297C.y = 152;
            D_800D297C.w = 288;
            D_800D297C.h = 64;
            func_8005530C( &D_800DD554, &D_800D297C, 10 );
        }
    } else {
        func_8005537C( &D_800DD554 );
    }
}

/*
================
func_800AE180
================
*/
void func_800AE180( s32 pad )
{
    s32 found;
    s32 i;

    if ( D_800D2B58 == 0 ) {
        if ( --D_800D2B60 < -1 ) {
            D_800D2B60 = -1;
        }
        if ( D_800D2B60 == 0 ) {
            func_800A9D50( 7 );
        }
        if ( D_800DD4F4.unk_0 == 3 ) {
            if ( pad & 0x4000 ) {
                if ( --D_800D2B6C < 0 ) {
                    D_800D2B6C = 0;
                } else {
                    func_800641E0( 0 );
                }
            }
            if ( pad & 0x8000 ) {
                if ( ++D_800D2B6C >= 3 ) {
                    D_800D2B6C = 2;
                } else {
                    func_800641E0( 0 );
                }
            }
            if ( pad & 0x200000 ) {
                D_800D2B58 = 1;
                found = 0;
                switch ( D_800D2B6C ) {
                case 0:
                    D_800D2B78 = 0;
                    for ( i = 0; i < 256; i++ ) {
                        if ( D_80133DD8.unk_174[i] == 27 && func_800460CC( 27 ) > 0 ) {
                            found = 1;
                            break;
                        }
                    }
                    if ( !found ) {
                        func_800641E0( 3 );
                        D_800D2B58 = 0;
                        D_800D2B60 = 180;
                        func_800A9D50( 8 );
                    } else {
                        func_800641E0( 1 );
                        func_800A9D50( 9 );
                    }
                    break;
                case 1:
                case 2:
                    D_800D2D5A = 0;
                    for ( i = 0; i < 64; i++ ) {
                        D_8010E6C0[D_800D2D5A] = D_80133DD8.unk_3C4[i];
                        D_80104E00[D_800D2D5A] = i;
                        D_800D2D5A++;
                        if ( D_80133DD8.unk_3C4[i] != 0xFF ) {
                            found++;
                        }
                    }
                    if ( !found ) {
                        func_800641E0( 3 );
                        D_800D2B58 = 0;
                    } else {
                        func_800641E0( 1 );
                        func_800A9D50( D_800D2B6C + 11 );
                    }
                    break;
                }
                if ( D_800D2B58 == 1 ) {
                    D_800D2B58 = 0;
                    D_800D2B60 = -1;
                    func_8005537C( &D_800DD4F4 );
                }
            }
            if ( pad & 0x80000 ) {
                func_800641E0( 24 );
                func_800641E0( 2 );
                D_800D2D98 = 3;
                func_8005537C( &D_800DD4F4 );
            }
        }
        if ( func_80055398( &D_800DD4F4 ) ) {
            if ( D_800D2D98 == 0 ) {
                D_800D2B58 = 1;
                func_800540F4( D_8010DFB8.unk_DC[1], 192, 500, 63, 0, D_800D2558 | 0x300 );
            } else {
                func_800A6DE8();
            }
        }
    } else if ( D_800D2B58 >= 1 && D_800D2B58 <= 4 ) {
        switch ( D_800D2B6C ) {
        case 0:
            func_800ADA68( pad );
            break;
        case 1:
        case 2:
            func_800ADF9C( pad );
            break;
        }
        if ( D_800D2B58 == 0 ) {
            func_8005530C( &D_800DD4F4, &D_800D295C, 0 );
            func_800540F4( D_8010DFB8.unk_DC[0], 192, 500, 22, 0, D_800D2558 | 0x300 );
        }
    } else {
        D_800D2D98 = D_800D2B6C;
        func_800A6DE8();
    }
}

/*
================
func_800AE594

Draws the two side panels of this menu.
================
*/
void func_800AE594( u_long *ot, s32 arg1 )
{
    func_80057ADC( ot, &D_800DD50C );
    if ( D_800D2B58 == 1 ) {
        if ( D_800DD50C.unk_0 == 3 ) {
            func_80057310( 10, 10, 36, 12, 0, 244, 960, 271 );
            func_80057424( 192, 500 );
            func_80057310( 10, 26, 36, 12, 0, 244, 960, 271 );
            func_80057424( 256, 500 );
            func_800574CC( 8, D_800D2B6C * 16 | 10, 32, 12, 2 );
        }
        func_800555A8( &D_800DD50C, ot, arg1, 0 );
    }

    func_80057ADC( ot, &D_800DD4F4 );
    if ( D_800D2B58 > 0 ) {
        if ( D_800DD4F4.unk_0 == 3 ) {
            D_800D2554.unk_0 = 8;
            func_80057704( 16, 10, D_800D2558, 0, "%7ld", D_80133DD8.unk_404 );
            func_80057424( 960, 256 );
            func_80057310( 76, 13, 24, 8, 144, 32, 960, 263 );
            func_80057424( 896, 256 );
        }
        func_800555A8( &D_800DD4F4, ot, arg1, 0 );
    }
}

// the message panel's placement
RECT D_800D29AC = { 24, 152, 272, 64 };

/*
================
func_800AE788
================
*/
void func_800AE788( void )
{
    s32 i;

    D_8010DFB8.unk_0[0].n = 0;
    for ( i = 0; i < 8; i++ ) {
        if ( D_80133DD8.unk_374[i].unk_0 != 0xFF ) {
            D_8010DFB8.unk_0[0].n += func_800AB9D0( i ) - D_80133DD8.unk_374[i].unk_4;
        }
    }
    D_8010DFB8.unk_0[0].n *= 10;
    func_800540F4( D_8010DFB8.unk_DC[5], 192, 500, 5, 0, D_800D2558 | 0x300 );
    func_800540F4( D_8010DFB8.unk_DC[6], 256, 500, 5, 0, D_800D2558 | 0x300 );
    func_8005530C( &D_8012CC18.unk_8, &D_800D29AC, 0 );
    if ( D_8010DFB8.unk_0[0].n ) {
        D_800D2B58 = 0;
        func_800A9D50( 0 );
    } else {
        D_800D2B58 = 3;
        func_800A9D50( 4 );
        D_800D295C.x = 184;
        D_800D295C.y = 24;
        D_800D295C.w = 112;
        D_800D295C.h = 32;
        func_8005530C( &D_800DD4F4, &D_800D295C, 8 );
    }
    func_800641E0( 24 );
}

/*
================
func_800AE92C
================
*/
void func_800AE92C( void )
{
    func_8005537C( &D_8012CC18.unk_8 );
    func_80052684( &D_8012CC18 );
    func_8005537C( &D_800DD4F4 );
}

/*
================
func_800AE974
================
*/
void func_800AE974( s32 pad )
{
    s32 i;

    switch ( D_800D2B58 ) {
    case 0:
        if ( D_8012CC18.unk_9E == 1 || D_8012CC18.unk_9E == 4 ) {
            func_800641E0( 24 );
            D_800D2B58 = 1;
            D_800D295C.x = 184;
            D_800D295C.y = 24;
            D_800D295C.w = 112;
            D_800D295C.h = 32;
            D_800D2964.x = 24;
            D_800D2964.y = 96;
            D_800D2964.w = 48;
            D_800D2964.h = 48;
            func_8005530C( &D_800DD4F4, &D_800D295C, 8 );
            func_8005530C( &D_800DD50C, &D_800D2964, 0 );
            D_800D2B6C = 0;
        }
        break;

    case 1:
        if ( D_800DD50C.unk_0 == 3 ) {
            if ( ( pad & 0x4000 ) && D_800D2B6C == 1 ) {
                func_800641E0( 0 );
                D_800D2B6C = 0;
            }
            if ( ( pad & 0x8000 ) && D_800D2B6C == 0 ) {
                func_800641E0( 0 );
                D_800D2B6C = 1;
            }
            if ( pad & 0x200000 ) {
                func_800641E0( 1 );
                func_8005537C( &D_800DD50C );
            }
            if ( pad & 0x80000 ) {
                func_800641E0( 2 );
                D_800D2B6C = 1;
                func_8005537C( &D_800DD50C );
            }
        }
        if ( func_80055398( &D_800DD50C ) ) {
            D_800D2B58 = 2;
            if ( D_800D2B6C == 1 ) {
                D_800D2B58 = 3;
                func_800A9D50( 3 );
            }
        }
        break;

    case 2:
        D_800D2B58 = 3;
        if ( D_80133DD8.unk_404 - D_8010DFB8.unk_0[0].n >= 0 ) {
            for ( i = 0; i < 8; i++ ) {
                if ( D_80133DD8.unk_374[i].unk_0 != 0xFF ) {
                    func_800ABA18( i );
                }
            }
            D_80133DD8.unk_404 -= D_8010DFB8.unk_0[0].n;
            func_800A9D50( 1 );
        } else {
            func_800A9D50( 2 );
        }
        break;

    case 3:
        if ( D_8012CC18.unk_9E == 4 ) {
            func_800641E0( 25 );
            func_800A6DE8();
        }
        break;
    }
}

/*
================
func_800AEC44
================
*/
void func_800AEC44( void )
{
    func_8005529C( &D_800DFF40, 0, &D_800D29B4, 8 );
}
