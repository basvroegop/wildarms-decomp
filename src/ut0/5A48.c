// 5A48.c -- UT0.OVR, (strings "%2d", "%8s", "%02d", ":"); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

/*
================
func_801B5A48

Draws the load screen's panels (func_801B6BCC opens it) to ot, buf: in state 5 the three party
panels; else the message panels of states 1, 3 and 4, the mode buttons (D_800D2DF0, the one of
D_801BF3E8 lit), the two cards and their saves, the cursor, and the chosen save's party,
levels, name and play time. Nothing in state 0x63
================
*/
void func_801B5A48( u_long *ot, s32 buf )
{
    // RULE-EXCEPTION: R30, i is the loops' index, state 4's message width and the mode buttons'
    // brightness: retail keeps all three in $s5; with a width of its own the frame grows by 8
    // bytes, with a brightness of its own that goes to $s0
    s32 i;
    // RULE-EXCEPTION: R30, j is the party member (state 5) and the save column: retail's column
    // loops give j + 1 the higher register ($s0) only with one pseudo for both
    s32 j;
    // RULE-EXCEPTION: R30, face is the portrait and a save icon's u: retail has the icon's u in
    // the portrait's $t1; a u of its own goes to $t0
    s32 face;
    s32 w;
    s32 u;
    s16 *shade;     // the brightness of the panel being drawn (unk_6): retail holds this
                    // address, not the panel's, in state 3 (and derives the panel from it)

    if ( D_801BFA02 == 0x63 ) {
        return;
    }
    if ( D_801BFA02 == 5 ) {
        for ( i = 0; i < 3; i++ ) {
            j = D_801BE3E0[D_800D2CA8][i];
            func_80057ADC( ot, &D_80114DF0[j] );
            D_80114DF0[j].unk_6 = ( i == 0 ) ? 0x80 : 0x40;
            func_80057310( 0xC, 0x1C, 0xA8, 0xC, 0x40, j * 12, 0x3C0, 0x10F );
            func_80057424( 0x180, 0x100 );
            if ( i == 0 ) {
                func_800574CC( 8, 0x1B, 0xB0, 0xE, 2 );
            } else {
                func_800574CC( 8, 0x1C, 0xB0, 0xC, 0x1F40 );
            }
            face = func_80045F84( j );
            func_80057310( 0xC, 8, 0x18, 0x20, face % 2 * 0x48, face / 2 * 32 + 0xC0, face * 16,
                           0x1EC );
            func_80057424( 0x3C0, 0x1C0 );
            func_800555A8( &D_80114DF0[j], ot, buf, 0 );
            if ( j == 1 ) {
                D_80114DF0[1].unk_6 = 0x80;
                D_800D2554.unk_0 = -8;
                func_80057704( -8, 0x66, D_800D2558, 0, D_800195B0[8] );
                func_80057424( 0x3C0, 0x100 );
                func_80057424( 0x180, 0x100 );
            }
        }
        return;
    }

    func_80057ADC( ot, &D_800DFE80 );
    if ( D_801BE4B0 == 1 ) {
        func_80057310( 0x20, 0x10, 0x90, 0xC, 0, 0x7C, 0x1A0, 0x1E9 );
        func_80057310( 0x70, 0x10, 8, 0xC, D_801BF3B0 * 8, 0x8C, 0x1A0, 0x1E9 );
        D_800DFE80.unk_6 = ( D_801BE4B4 == 0 ) ? 0x80 : 0x40;
        func_80057310( 0x20, 0x24, 0x20, 0xC, 0x80, 0x60, 0x1A0, 0x1E7 );
        D_800DFE80.unk_6 = ( D_801BE4B4 == 1 ) ? 0x80 : 0x40;
        func_80057310( 0x60, 0x24, 0x20, 0xC, 0x80, 0x6C, 0x1A0, 0x1E7 );
        func_80057424( 0x180, 0x100 );
        D_800DFE80.unk_6 = 0x80;
        func_800555A8( &D_800DFE80, ot, buf, 0 );
    }
    if ( D_801BFA02 == 3 ) {
        u = ( D_800D2DF0 == 1 ) ? 0 : 0x58;
        w = 0x40;
        if ( D_800D2DF0 == 1 ) {
            w = 0x58;
        }
        func_80057310( ( D_800D2924.w - w ) / 2, 0x10, w, 0xC, u, 0xF4, 0x3C0, 0x10F );
        func_80057424( 0x100, 0x1F4 );
        shade = &D_800DFE80.unk_6;
        *shade = ( D_801BE4B4 == 0 ) ? 0x80 : 0x40;
        func_80057310( 0x20, 0x24, 0x20, 0xC, 0x80, 0x60, 0x1A0, 0x1E7 );
        *shade = ( D_801BE4B4 == 1 ) ? 0x80 : 0x40;
        func_80057310( 0x60, 0x24, 0x20, 0xC, 0x80, 0x6C, 0x1A0, 0x1E7 );
        func_80057424( 0x180, 0x100 );
        *shade = 0x80;
        func_800555A8( &D_800DFE80, ot, buf, 0 );
    }
    if ( D_801BFA02 == 4 ) {
        if ( D_801BFA1E < 101 ) {
            i = 0x60;
            if ( D_800D2DF0 == 1 ) {
                i = 0x58;
            }
            func_80057310( ( 0xA0 - i ) / 2, 0x1A, i, 0xC, 0, 0xF4, 0x3C0, 0x10F );
        } else {
            func_80057310( 0x40, 0x24, 0x20, 0xC, 0x80, 0x60, 0x1A0, 0x1E7 );
            func_80057424( 0x180, 0x100 );
            func_80057310( 0x20, 0x10, 0x60, 0xC, 0, 0xF4, 0x3C0, 0x10F );
            D_800DFE80.unk_6 = 0x80;
        }
        func_80057424( 0xC0, 0x1F4 );
        func_800555A8( &D_800DFE80, ot, buf, 0 );
    }

    func_80057ADC( ot, &D_800DFE48 );
    if ( D_801BFA02 == 1 ) {
        i = func_801B0A7C();
    } else {
        i = 0x80;
    }
    switch ( D_800D2DF0 ) {
    case 0:
        D_800DFE48.unk_6 = ( D_801BF3E8 == 0 ) ? i : 0x40;
        func_80057310( 0, -0x10, 0x60, 0x10, 0xA0, 0x28, 0x1A0, 0x1E7 );
        D_800DFE48.unk_6 = ( D_801BF3E8 == 1 ) ? i : 0x40;
        func_80057310( 0x60, -0x10, 0x60, 0x10, 0xA0, 0x48, 0x1A0, 0x1E7 );
        D_800DFE48.unk_6 = ( D_801BF3E8 == 2 ) ? i : 0x40;
        func_80057310( 0xC0, -0x10, 0x60, 0x10, 0xA0, 0x58, 0x1A0, 0x1E7 );
        break;
    case 1:
        D_800DFE48.unk_6 = ( D_801BF3E8 == 0 ) ? i : 0x40;
        func_80057310( 0, -0x10, 0x60, 0x10, 0xA0, 0x38, 0x1A0, 0x1E7 );
        D_800DFE48.unk_6 = ( D_801BF3E8 == 1 ) ? i : 0x40;
        func_80057310( 0x60, -0x10, 0x60, 0x10, 0xA0, 0x58, 0x1A0, 0x1E7 );
        break;
    case 2:
        D_800DFE48.unk_6 = ( D_801BF3E8 == 0 ) ? i : 0x40;
        func_80057310( 0, -0x10, 0x60, 0x10, 0xA0, 0x28, 0x1A0, 0x1E7 );
        D_800DFE48.unk_6 = ( D_801BF3E8 == 1 ) ? i : 0x40;
        func_80057310( 0x60, -0x10, 0x60, 0x10, 0xA0, 0x58, 0x1A0, 0x1E7 );
        break;
    }
    for ( i = 0; i < 2; i++ ) {
        D_800DFE48.unk_6 = ( D_801BFA08[i] == 100 ) ? 0x80 : 0x20;
        func_80057310( 8, i * 40 + 7, 0x20, 0xC, 0x80, i * 12 + 0x48, 0x1A0, 0x1E7 );
    }
    func_80057424( 0x180, 0x100 );
    D_800DFE48.unk_6 = 0x80;
    D_800D2554.unk_0 = 6;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 15; j++ ) {
            if ( D_801BF408[i][j].unk_0 != -2 && D_801BFA08[i] == 100 ) {
                D_800DFE48.unk_6 = 0x80;
                if ( j < 9 ) {
                    func_80057704( j * 18 + 9, i * 40 + 0x23, 3, 1, "%2d", j + 1 );
                } else {
                    func_80057704( j * 18 + 12, i * 40 + 0x23, 3, 1, "%2d", j + 1 );
                }
            }
        }
    }
    func_80057424( 0x3C0, 0x100 );
    D_800DFE48.unk_6 = 0x80;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 15; j++ ) {
            if ( D_801BF408[i][j].unk_0 != -2 ) {
                face = 0xA0;
                if ( D_801BFA08[i] == 100 ) {
                    face = D_801BF408[i][j].unk_0 * 16 + 0xB0;
                    D_800DFE48.unk_6 = 0x80;
                } else {
                    D_800DFE48.unk_6 = 0x20;
                }
                func_80057310( j * 18 + 10, i * 40 + 0x15, 0x10, 0x10, face, 0x68, 0x1A0, 0x1E9 );
            }
        }
    }
    func_80057424( 0x180, 0x100 );
    D_800DFE48.unk_6 = 0x80;
    if ( D_801BFA02 >= 2 ) {
        func_800574CC( D_800D2C40 * 18 + 8, D_800D2C4A * 40 + 0x15, 0x14, 0x17, 2 );
    }

    func_80057ADC( ot, &D_800DFE60 );
    if ( D_801BFA02 == 0 ) {
        if ( D_801BE4B0 == 1 ) {
            func_80057310( 0x1E, 0x12, 0xE4, 0xC, 0, 0xF4, 0x3C0, 0x10F );
            func_80057424( 0x40, 0x1F4 );
        } else if ( D_801BE4B0 == 2 ) {
            func_80057310( 0x2A, 0x12, 0xCC, 0xC, 0, 0xF4, 0x3C0, 0x10F );
            func_80057424( 0x40, 0x1F4 );
        } else {
            func_80057310( 0x3C, 0x12, 0xA8, 0xC, 0, 0xF4, 0x3C0, 0x10F );
            func_80057424( 0, 0x1F4 );
        }
    } else if ( D_801BFA02 >= 2 ) {
        if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_0 == -1 ) {
            func_80057310( 0x68, 0x12, 0x50, 0xC, 8, 0xF4, 0x3C0, 0x10F );
        }
        if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_0 == 0 ) {
            func_80057310( 0x70, 0x12, 0x40, 0xC, 0x58, 0xF4, 0x3C0, 0x10F );
        }
        func_80057424( 0x80, 0x1F4 );
        if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_0 == 1 ) {
            for ( i = 0; i < 3; i++ ) {
                j = D_801BF408[D_800D2C4A][D_800D2C40].unk_18[i];
                if ( j != -1 ) {
                    face = j;
                    if ( j == 2 && D_801BF408[D_800D2C4A][D_800D2C40].unk_2C == 0 ) {
                        face = 3;
                    }
                    func_80057310( i * 0x2C + 0x94, 8, 0x18, 0x20, face % 2 * 0x48, face / 2 * 32 + 0xC0,
                                   face * 16, 0x1EC );
                    func_80057424( 0x3C0, 0x1C0 );
                }
            }
            func_80057310( 0x50, 0xD, 0x18, 8, 0xE8, 0x18, 0x3C0, 0x107 );
            for ( i = 0; i < 3; i++ ) {
                if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_18[i] != -1 ) {
                    func_80057310( i * 0x2C + 0xAC, 0xF, 0x10, 8, 0x28, 0x10, 0x3C0, 0x107 );
                }
            }
            func_80057424( 0x380, 0x100 );
            D_800D2554.unk_0 = -8;
            func_80057704( 0xC, 0xA, D_800D2558, 0, "%8s",
                           D_801BF408[D_800D2C4A][D_800D2C40].unk_4 );
            D_800D2554.unk_0 = 8;
            func_80057704( 0x68, 0xA, D_800D2558, 0, "%02d",
                           D_801BF408[D_800D2C4A][D_800D2C40].unk_3 );
            func_80057704( 0x78, 0xA, D_800D2558, 0, ":" );
            func_80057704( 0x80, 0xA, D_800D2558, 0, "%02d",
                           D_801BF408[D_800D2C4A][D_800D2C40].unk_2 );
            for ( i = 0; i < 3; i++ ) {
                if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_18[i] != -1 ) {
                    func_80057704( i * 0x2C + 0xAC, 0x1A, D_800D2558, 0, "%2d",
                                   D_801BF408[D_800D2C4A][D_800D2C40].unk_24[i] + 1 );
                }
            }
            func_80057424( 0x3C0, 0x100 );
            func_80057310( 0xC, 0x1A, 0x84, 0xC, 0, 0x28, 0x3C0, 0x10F );
            func_80057424( 0x180, 0x100 );
        }
    }
    func_800555A8( &D_800DFE60, ot, buf, 0 );
    func_800555A8( &D_800DFE48, ot, buf, 0 );
}

/*
================
func_801B6BCC

Opens the load screen: the memory card events, its panels and frame style, the state (arg0 in
D_800D2DF0; a demo build starts at state 5), all saves unknown (-2), the empty icon and the
messages
================
*/
void func_801B6BCC( u8 arg0 )
{
    s32 i;
    s32 j;

    D_800D2DF0 = arg0;
    func_801B1DB4();
    func_8005530C( &D_800DFE48, &D_800D2914, 8 );
    D_800C87BC[1].unk_0 = 0x36;
    D_800C87BC[1].unk_2 = getClut( 0x3D0, 0x100 );
    D_800C87BC[1].unk_4 = 8;
    D_800C87BC[1].unk_5 = 8;
    func_8005530C( &D_800DFE60, &D_800D291C, 0x4008 );
    func_8005530C( &D_800DFE80, &D_800D2924, 8 );
    for ( i = 0; i < 3; i++ ) {
        func_8005530C( &D_80114DF0[i], &D_800CAC6C[i], 8 );
    }
    D_800D2CA8 = 0;
    if ( D_800D2C86 & 2 ) {
        D_801BFA02 = 5;
    } else {
        D_801BFA02 = 0;
    }
    D_801BFA1E = 0;
    D_801BFA1C = 0;
    D_801BF3E8 = 0;
    D_801BE4B0 = 0;
    D_801BFA14 = 0;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 14; j >= 0; j-- ) {
            D_801BF408[i][j].unk_0 = -2;
        }
    }
    D_801BE4B8 = 3;
    D_800D3000 = D_80110630;
    // RULE-EXCEPTION: R25, no prototype in scope (966F8.h); the arguments are
    // constants, so the bytes are the same either way
    func_800A735C( D_800D3000, 0x382, 0x108, 8, 32 );
    func_800A7318( D_800D3000, 0x182, 0x108, 8, 32 );
    func_800540F4( (u8 *)D_800195B0[0], 0, 500, 26, 0, 0x304 );
    func_800540F4( (u8 *)D_800195B0[2], 0x80, 500, 29, 0, D_800D2558 | 0x300 );
    func_800540F4( (u8 *)D_800195B0[3], 0xC0, 500, 32, 0, D_800D2558 | 0x300 );
    func_800540F4( (u8 *)D_800195B0[4], 0x100, 500, 24, 0, D_800D2558 | 0x300 );
    func_800540F4( (u8 *)D_800195B0[5], 0x190, 0x100, 21, 0, 0x303 );
    func_800540F4( (u8 *)D_800195B0[6], 0x190, 0x10C, 21, 0, 0x303 );
    func_800540F4( (u8 *)D_800195B0[7], 0x190, 0x118, 21, 0, 0x303 );
}

/*
================
func_801B6EAC

Closes the memory card events and the panels
================
*/
void func_801B6EAC( void )
{
    s32 i;

    func_801B1F68();
    func_8005537C( &D_800DFE48 );
    func_8005537C( &D_800DFE60 );
    func_8005537C( &D_800DFE80 );
    for ( i = 0; i < 3; i++ ) {
        func_8005537C( &D_80114DF0[i] );
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: same size and calls, 16 of 1346 words differ: j (case 0's card, case 14's file) is in
// $a0 where retail has $a1 (case 0's row offset and inner counter move with it). Case 11 (first file +
// while nextfile), case 21's copy (`*( row + file )`), x as i and the moved flag as file match; tried
// without effect or worse: j merged with i, file or y, case 0's inner counter as j or y
// Lane 42: greg order j 15555 (14/27), i 14545, file 13600, row 10769; retail wants file in $v1
// (beside event), row $a0, j $a1. Case 14's loop on file, i or y instead of j: 2 words shorter.
// Lane near-55 (make why): EU's source changed here (56 calls, ours 55), so no EU key; not retried
// Lane 93: 13 words. Case 0's card loop on file (save index j) and both clearing loops ascending
// (GCC reverses them and puts the counter after the hoisted -1, as retail; AGENTS.md lane 56; EU's
// cdk code keeps both ascending: masked EU residue 415 -> 269) close case 14. Left: file in $a2 where retail has $a1, swapped with case 0's &D_801BF2E0[file] giv
// (file prio 6500, #24 of 46). Brute force over i/j/file/y for the three loops: best is this one;
// case 14 on file, or the moved flag / the card in any other variable (y, a new local): 600-1200
// words, the constant 1 of the state tests becomes a global pseudo in $a1
/*
================
func_801B6F28

The load screen's update for pad: state 0 reads both cards (formats an unformatted one on
request) and lists their saves, 1 picks the mode, 2 the save, 3 asks yes/no, 4 loads or saves,
5 picks the party order; 0x63 leaves
================
*/
void func_801B6F28( s32 pad )
{
    // RULE-EXCEPTION: R30, i is case 32's and case 14's file and case 21's x: as two locals the x
    // lands in $v0 and is moved to $a1 (one word more); retail computes it in $a1
    s32 i;
    s32 j;
    // RULE-EXCEPTION: R30, file is case 0's card and state 2's moved flag: as two locals the
    // constant 1 of the state tests moves to $a1 and 600+ words differ
    s32 file;
    s32 y;
    u32 event;

    if ( D_801BFA02 >= 1 && D_801BFA02 <= 3 ) {
        func_801B2830( 1 );
    }
    if ( D_801BFA02 == 0 ) {
        if ( D_801BE4B0 == 1 ) {
            if ( pad & 0x10000 ) {
                if ( --D_801BE4B4 < 0 ) {
                    D_801BE4B4 = 0;
                } else {
                    func_800641E0( 0 );
                }
            }
            if ( pad & 0x20000 ) {
                if ( ++D_801BE4B4 >= 2 ) {
                    D_801BE4B4 = 1;
                } else {
                    func_800641E0( 0 );
                }
            }
            if ( pad & 0x200000 ) {
                func_800641E0( 1 );
                D_801BE4B0 = 0;
            }
            if ( pad & 0x80000 ) {
                func_800641E0( 2 );
                D_801BE4B0 = 0;
                D_801BE4B4 = 1;
            }
        }
        switch ( D_801BFA1E ) {
        case 0:
            for ( file = 0; file < 2; file++ ) {
                for ( j = 0; j < 15; j++ ) {
                    D_801BF408[file][j].unk_0 = -2;
                }
                D_801BF2E0[file] = 0;
            }
            if ( D_801BE4B8 & 1 ) {
                D_801BFA08[0] = 0;
            }
            if ( D_801BE4B8 & 2 ) {
                D_801BFA08[1] = 0;
            }
            D_801BFA08[2] = 0;
            D_801BFA08[3] = 0;
            D_801BF3B0 = 0;
            D_801BFA1C = 0;
            D_801BFA1E++;
            break;
        case 1:
            if ( D_801BE4B8 & ( D_801BF3B0 + 1 ) ) {
                if ( func_801B55E0( D_801BF3B0 ) == 1 ) {
                    D_801BFA1E = 3;
                    D_801BE4B8 -= D_801BF3B0 + 1;
                }
            } else {
                D_801BFA1E = 3;
            }
            break;
        case 3:
            if ( D_801BFA08[D_801BF3B0] == 50 ) {
                D_8010DFB8.unk_0[0].n = D_801BF3B0 + 1;
                func_800540F4( (u8 *)D_800195B0[1], 0x40, 500, 29, 0, 0x304 );
                D_801BE4B0 = 1;
                D_801BE4B4 = 1;
                D_801BFA1E++;
            } else {
                D_801BFA1E = 9;
            }
            break;
        case 4:
            if ( D_801BE4B0 == 0 ) {
                D_801BE4B0 = 2;
                D_801BFA1E++;
                D_8010DFB8.unk_0[0].n = D_801BF3B0 + 1;
                func_800540F4( (u8 *)D_800195B0[11], 0x40, 500, 26, 0, 0x304 );
                if ( D_801BE4B4 != 0 ) {
                    D_801BFA1E = 9;
                    D_801BE4B0 = 0;
                    D_801BFA08[D_801BF3B0] = -1;
                }
            }
            break;
        case 5:
            D_801BFA08[D_801BF3B0] = 0;
            D_801BE4B8 += D_801BF3B0 + 1;
            D_801BFA1E++;
            break;
        case 6:
            while ( _card_info( D_801BF3B0 * 16 ) != 1 ) {
            }
            D_801BFA1E++;
            break;
        case 7:
            event = func_801B5818();
            if ( event != 0 ) {
                if ( event & 1 ) {
                    D_801BFA1E++;
                } else {
                    D_801BFA1E = 9;
                }
            }
            break;
        case 8:
            sprintf( D_801BF34C, D_801B0354, D_801BF3B0 * 16 );
            format( D_801BF34C );
            D_801BFA1E++;
            break;
        case 9:
            D_801BE4B0 = 0;
            D_801BFA1E = 1;
            if ( ++D_801BF3B0 >= 2 ) {
                if ( D_801BE4B8 != 0 ) {
                    D_801BFA1E = 1;
                } else {
                    D_801BFA1E = 10;
                }
                D_801BF3B0 = 0;
            }
            break;
        case 10:
            D_801BFA1E++;
            if ( D_801BFA08[D_801BF3B0] != 100 ) {
                D_801BFA1E = 12;
            }
            break;
        case 11:
            sprintf( D_801BF34C, D_801BE384, D_801BF3B0 * 16 );
            erase( D_801BF34C );
            D_801BF3AC = 0;
            sprintf( D_801BF34C, D_801B035C, D_801BF3B0 * 16 );
            if ( firstfile( D_801BF34C, &D_801BF324 ) != NULL ) {
                D_801BF3AC += D_801BF324.size / 0x2000;
                while ( nextfile( &D_801BF324 ) != NULL ) {
                    D_801BF3AC += D_801BF324.size / 0x2000;
                }
            }
            D_801BF2E0[D_801BF3B0] = D_801BF3AC;
            D_801BFA1E++;
            break;
        case 12:
            D_801BFA1E = 10;
            if ( ++D_801BF3B0 >= 2 ) {
                D_801BFA1E = 14;
                D_801BF3B0 = 0;
            }
            break;
        case 14:
            D_801BF3AC = 0;
            D_801BF3E4 = 0;
            D_801BFA1E++;
            if ( D_801BFA08[D_801BF3B0] != 100 ) {
                for ( i = 0; i < 15; i++ ) {
                    D_801BF408[D_801BF3B0][i].unk_0 = -1;
                }
                D_801BFA1E = 33;
            }
            break;
        case 15:
            if ( D_800D2C86 == 0 ) {
                sprintf( D_801BF35C, D_801BE380, D_801BF3B0 * 16, D_801BF3AC );
            } else {
                sprintf( D_801BF35C, D_801BE37C, D_801BF3B0 * 16, D_801BF3AC );
            }
            D_801BF3B4 = open( D_801BF35C, O_RDONLY | O_NOWAIT );
            if ( D_801BF3B4 != -1 ) {
                D_801BFA1E = 19;
                D_801BFA10 = 0;
                D_801BF3E4++;
            } else {
                D_801BFA1E = 31;
            }
            break;
        case 19:
            lseek( D_801BF3B4, 0x200, SEEK_SET );
            while ( read( D_801BF3B4, D_800D3000, 0x280 ) != 0 ) {
            }
            D_801BFA1E++;
            break;
        case 20:
            event = func_801B5818();
            if ( event != 0 ) {
                if ( event & 1 ) {
                    D_801BFA1E++;
                } else if ( ( event & 8 ) && ++D_801BFA10 < 30 ) {
                    D_801BFA1E = 19;
                } else {
                    D_801BFA1E = 0;
                    D_801BE4B8 = 3;
                }
            }
            break;
        case 21:
            *( D_801BF408[D_801BF3B0] + D_801BF3AC ) = SAVE_DATA->unk_220;
            D_801BF408[D_801BF3B0][D_801BF3AC].unk_0 = 1;
            i = 0x140 + D_801BF3AC % 8 * 8;
            y = 0x180 + D_801BF3B0 * 64 + D_801BF3AC / 8 * 32;
            func_800A7318( D_800D3000, i, y, 8, 32 );
            func_800A7318( SAVE_DATA->unk_200, 0x180 + D_801BF3B0 * 16, 0x1E6 + D_801BF3AC, 16, 1 );
            D_801BFA1E = 30;
            break;
        case 30:
            close( D_801BF3B4 );
            D_801BFA1E++;
            break;
        case 31:
            D_801BFA1E = 15;
            if ( ++D_801BF3AC >= 15 ) {
                D_801BFA1E = 32;
            }
            break;
        case 32:
            D_801BF3E4 = 15 - D_801BF2E0[D_801BF3B0];
            for ( i = 0; i < 15; i++ ) {
                if ( D_801BF408[D_801BF3B0][i].unk_0 == -2 ) {
                    D_801BF408[D_801BF3B0][i].unk_0 = -1;
                }
            }
            if ( D_801BF3E4 != 0 ) {
                for ( i = 0; D_801BF3E4 > 0 && i < 15; i++ ) {
                    if ( D_801BF408[D_801BF3B0][i].unk_0 == -1 ) {
                        D_801BF408[D_801BF3B0][i].unk_0 = 0;
                        D_801BF3E4--;
                    }
                }
            }
            D_801BFA1E++;
            break;
        case 33:
            D_801BFA1E = 14;
            if ( ++D_801BF3B0 >= 2 ) {
                D_801BFA1E = 0x63;
            }
            break;
        case 0x63:
            D_801BFA02 = 1;
            D_801BFA1E = 0;
            break;
        }
    } else if ( D_801BFA02 == 1 ) {
        if ( pad & 0x10000 ) {
            if ( --D_801BF3E8 < 0 ) {
                D_801BF3E8 = 0;
            } else {
                D_801BFA14 = 0;
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x20000 ) {
            switch ( D_800D2DF0 ) {
            case 0:
                if ( ++D_801BF3E8 >= 3 ) {
                    D_801BF3E8 = 2;
                } else {
                    D_801BFA14 = 0;
                    func_800641E0( 0 );
                }
                break;
            case 1:
            case 2:
                if ( ++D_801BF3E8 >= 2 ) {
                    D_801BF3E8 = 1;
                } else {
                    D_801BFA14 = 0;
                    func_800641E0( 0 );
                }
                break;
            }
        }
        if ( pad & 0x200000 ) {
            if ( ( D_800D2DF0 == 0 && D_801BF3E8 == 2 ) || ( D_800D2DF0 == 1 && D_801BF3E8 == 1 )
                 || ( D_800D2DF0 == 2 && D_801BF3E8 == 1 ) ) {
                func_800641E0( 1 );
                func_801B6EAC();
                func_800A67B0( 1, 0, 0 );
                return;
            }
            if ( D_800D2DF0 == 0 && D_801BF3E8 == 1 ) {
                func_800641E0( 1 );
                D_801BFA02 = 5;
                D_800D2C5E = 1;
                func_801B599C();
                return;
            }
            if ( func_801B85A4() == 1 ) {
                func_800641E0( 1 );
                D_801BFA02 = 2;
                return;
            }
            func_800641E0( 3 );
        }
        if ( ( pad & 0x80000 ) && D_800D2DF0 != 0 ) {
            func_800641E0( 2 );
            if ( D_800D2DF0 == 2 ) {
                D_800D2C5E = 3;
            }
            func_800A6DE8();
            return;
        }
    } else if ( D_801BFA02 == 2 ) {
        file = 0;
        if ( ( pad & 0x4000 ) && D_800D2C4A == 1 && D_801BFA08[0] == 100 ) {
            D_800D2C4A = 0;
            file = 1;
        }
        if ( ( pad & 0x8000 ) && D_800D2C4A == 0 && D_801BFA08[1] == 100 ) {
            D_800D2C4A = 1;
            file = 1;
        }
        if ( pad & 0x10000 ) {
            if ( --D_800D2C40 < 0 ) {
                D_800D2C40 = 0;
            } else {
                file = 1;
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++D_800D2C40 >= 15 ) {
                D_800D2C40 = 14;
            } else {
                file = 1;
            }
        }
        if ( file == 1 ) {
            func_800641E0( 0 );
            func_801B8430();
        }
        if ( pad & 0x200000 ) {
            if ( ( ( D_800D2DF0 != 0 && D_800D2DF0 != 2 ) || D_801BF3E8 != 0
                   || D_801BF408[D_800D2C4A][D_800D2C40].unk_0 != 0 )
                 && D_801BF408[D_800D2C4A][D_800D2C40].unk_0 >= 0 ) {
                func_800641E0( 1 );
                D_801BFA02 = 3;
                D_801BE4B4 = D_800D2DF0 == 1;
            } else {
                func_800641E0( 3 );
            }
            return;
        }
        if ( pad & 0x80000 ) {
            func_800641E0( 2 );
            D_801BFA02 = 1;
            func_800A735C( D_800D3000, 0x382, 0x108, 8, 32 );
            func_800A7318( D_800D3000, 0x182, 0x108, 8, 32 );
            D_800C87BC[1].unk_2 = getClut( 0x3D0, 0x100 );
        }
    } else if ( D_801BFA02 == 3 ) {
        if ( pad & 0x10000 ) {
            if ( --D_801BE4B4 < 0 ) {
                D_801BE4B4 = 0;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++D_801BE4B4 >= 2 ) {
                D_801BE4B4 = 1;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            func_800641E0( 1 );
            D_801BFA02 = ( D_801BE4B4 == 0 ) ? 4 : 2;
            D_801BFA1E = 0;
            if ( D_800D2DF0 != 1 && D_801BFA02 == 4
                 && D_801BF408[D_800D2C4A][D_800D2C40].unk_0 == 0 ) {
                D_801BFA02 = 5;
                D_800D2C5E = 3;
            }
            if ( D_801BFA02 == 4 ) {
                if ( D_800D2DF0 == 1 ) {
                    func_800540F4( (u8 *)D_800195B0[12], 0xC0, 500, 15, 0, D_800D2558 | 0x300 );
                } else {
                    func_800540F4( (u8 *)D_800195B0[13], 0xC0, 500, 17, 0, D_800D2558 | 0x300 );
                }
            }
            return;
        }
        if ( pad & 0x80000 ) {
            func_800641E0( 2 );
            D_801BFA02 = 2;
        }
    } else if ( D_801BFA02 == 4 ) {
        if ( D_801BFA1E < 101 ) {
            switch ( D_800D2DF0 ) {
            case 1:
                func_801B8794();
                return;
            case 0:
            case 2:
                func_801B9660();
                return;
            }
        } else if ( pad & 0x200000 ) {
            D_801BFA02 = 0;
            D_801BFA1E = 0;
            D_801BE4B8 = 3;
            return;
        }
    } else if ( D_801BFA02 == 5 ) {
        if ( pad & 0x4000 ) {
            if ( --D_800D2CA8 < 0 ) {
                D_800D2CA8 = 0;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x8000 ) {
            if ( ++D_800D2CA8 >= 3 ) {
                D_800D2CA8 = 2;
            } else {
                func_800641E0( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            func_800641E0( 1 );
            D_800D2C5E = 2;
            func_800A6DE8();
            return;
        }
        if ( ( pad & 0x80000 ) && !( D_800D2C86 & 2 ) ) {
            func_800641E0( 2 );
            D_801BFA02 = D_800D2C5E;
        }
    } else if ( D_801BFA02 == 0x63 ) {
        if ( D_800D2DF0 != 1 ) {
            D_800D2C5E = 1;
        }
        func_800A6DE8();
        return;
    }
    D_801BFA14++;
}
#else
INCLUDE_ASM("asm/ut0/nonmatchings/5A48", func_801B6F28);
#endif

/*
================
func_801B8430

Shows the name and the icon of the save D_800D2C40 of card D_800D2C4A, or the empty icon
================
*/
void func_801B8430( void )
{
    s32 x;
    s32 y;

    if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_0 == 1 ) {
        func_800540F4( (u8 *)D_80018198[D_801BF408[D_800D2C4A][D_800D2C40].unk_16], 0x180, 0x128,
                       17, 0, D_800D2558 | 0x300 );
        x = 0x140 + D_800D2C40 % 8 * 8;
        y = 0x180 + D_800D2C4A * 64 + D_800D2C40 / 8 * 32;
        // RULE-EXCEPTION: R25, no prototype in scope (966F8.h): retail passes the computed
        // x and y unextended into the s16 parameters
        func_800A735C( D_800D3000, x, y, 8, 32 );
        // RULE-EXCEPTION: R16, the CLUT of column 0x180 + card * 16: retail has no '& 0x3f', so
        // getClut (and setClut) adds an andi (40 of 97 words differ)
        D_800C87BC[1].unk_2 = ( ( 0x180 + D_800D2C4A * 16 ) >> 4 )
                            | ( ( 0x1E6 + D_800D2C40 ) << 6 );
    } else {
        func_800A735C( D_800D3000, 0x382, 0x108, 8, 32 );
        D_800C87BC[1].unk_2 = getClut( 0x3D0, 0x100 );
    }
    func_800A7318( D_800D3000, 0x182, 0x108, 8, 32 );
}

/*
================
func_801B85A4

Picks the card and save of the menu: the first save of the first ready card, or the other card
when this one is not ready; 0 when no card is ready
================
*/
s32 func_801B85A4( void )
{
    s32 i;

    if ( D_801BFA08[0] != 100 && D_801BFA08[1] != 100 ) {
        return 0;
    }
    if ( D_800D2DF0 == 0 ) {
        D_800D2C40 = 0;
        D_800D2C4A = 0;
        if ( D_801BFA08[0] != 100 ) {
            D_800D2C4A = 1;
        }
        for ( i = 0; i < 15; i++ ) {
            if ( D_801BF408[D_800D2C4A][i].unk_0 == 1 ) {
                D_800D2C40 = i;
                break;
            }
        }
    } else if ( D_801BFA08[D_800D2C4A] != 100 ) {
        D_800D2C4A = ( D_800D2C4A + 1 ) & 1;
        D_800D2C40 = 0;
    }
    func_801B8430();
    return 1;
}

/*
================
func_801B86CC

Writes n as two full-width digits (Shift-JIS) at p; with oneBased, n + 1 and a full-width space
for a leading zero
================
*/
void func_801B86CC( u_char *p, s16 n, s16 oneBased )
{
    s16 tens;

    if ( oneBased == 1 ) {
        n++;
    }
    tens = n / 10;
    if ( tens == 0 && oneBased == 1 ) {
        *p++ = 0x81;
        *p++ = 0x40;
    } else {
        *p++ = 0x82;
        *p++ = tens + 0x4F;
    }
    *p++ = 0x82;
    *p = n % 10 + 0x4F;
}
