// 5A48.c -- UT0.OVR, (strings "%2d", "%8s", "%02d", ":"); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

#ifdef NON_MATCHING
// NON_MATCHING: draft, same calls and control flow (about 0x10 bytes short). Open, in order:
// - retail holds the brightness address (D_800DFE80.unk_6, D_800DFE48.unk_6) in a saved
//   register in state 3 and in each D_800D2DF0 case, and derives &D_800DFE80 from it (s0 - 6),
//   as from a panel pointer whose first use is ->unk_6; a plain local pointer folds back to
//   %lo stores (tried);
// - retail spills ot (0x20) and keeps $fp for the save list's row; the save number loop has
//   separate induction variables for j + 1, j * 18 + 9 and j * 18 + 12, where this has one.
// The card save record's fields (unkCardSave_t) are typed from this function.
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
    s32 i;
    s32 j;
    s32 chr;
    s32 face;
    s32 w;
    s32 x;
    s32 u;
    s32 bright;
    unkPanel_t *panel;
    s16 *shade;

    if ( D_801BFA02 == 0x63 ) {
        return;
    }
    if ( D_801BFA02 == 5 ) {
        for ( i = 0; i < 3; i++ ) {
            chr = D_801BE3E0[D_800D2CA8][i];
            func_80057ADC( ot, &D_80114DF0[chr] );
            D_80114DF0[chr].unk_6 = ( i == 0 ) ? 0x80 : 0x40;
            func_80057310( 0xC, 0x1C, 0xA8, 0xC, 0x40, chr * 12, 0x3C0, 0x10F );
            func_80057424( 0x180, 0x100 );
            if ( i == 0 ) {
                func_800574CC( 8, 0x1B, 0xB0, 0xE, 2 );
            } else {
                func_800574CC( 8, 0x1C, 0xB0, 0xC, 0x1F40 );
            }
            face = func_80045F84( chr );
            func_80057310( 0xC, 8, 0x18, 0x20, face % 2 * 0x48, face / 2 * 32 + 0xC0, face * 16,
                           0x1EC );
            func_80057424( 0x3C0, 0x1C0 );
            func_800555A8( &D_80114DF0[chr], ot, buf, 0 );
            if ( chr == 1 ) {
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
            w = 0x60;
            if ( D_800D2DF0 == 1 ) {
                w = 0x58;
            }
            func_80057310( ( 0xA0 - w ) / 2, 0x1A, w, 0xC, 0, 0xF4, 0x3C0, 0x10F );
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
    bright = 0x80;
    if ( D_801BFA02 == 1 ) {
        bright = func_801B0A7C();
    }
    panel = &D_800DFE48;
    switch ( D_800D2DF0 ) {
    case 0:
        panel->unk_6 = ( D_801BF3E8 == 0 ) ? bright : 0x40;
        func_80057310( 0, -0x10, 0x60, 0x10, 0xA0, 0x28, 0x1A0, 0x1E7 );
        panel->unk_6 = ( D_801BF3E8 == 1 ) ? bright : 0x40;
        func_80057310( 0x60, -0x10, 0x60, 0x10, 0xA0, 0x48, 0x1A0, 0x1E7 );
        panel->unk_6 = ( D_801BF3E8 == 2 ) ? bright : 0x40;
        func_80057310( 0xC0, -0x10, 0x60, 0x10, 0xA0, 0x58, 0x1A0, 0x1E7 );
        break;
    case 1:
        panel->unk_6 = ( D_801BF3E8 == 0 ) ? bright : 0x40;
        func_80057310( 0, -0x10, 0x60, 0x10, 0xA0, 0x38, 0x1A0, 0x1E7 );
        panel->unk_6 = ( D_801BF3E8 == 1 ) ? bright : 0x40;
        func_80057310( 0x60, -0x10, 0x60, 0x10, 0xA0, 0x58, 0x1A0, 0x1E7 );
        break;
    case 2:
        panel->unk_6 = ( D_801BF3E8 == 0 ) ? bright : 0x40;
        func_80057310( 0, -0x10, 0x60, 0x10, 0xA0, 0x28, 0x1A0, 0x1E7 );
        panel->unk_6 = ( D_801BF3E8 == 1 ) ? bright : 0x40;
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
                u = 0xA0;
                if ( D_801BFA08[i] == 100 ) {
                    u = D_801BF408[i][j].unk_0 * 16 + 0xB0;
                    D_800DFE48.unk_6 = 0x80;
                } else {
                    D_800DFE48.unk_6 = 0x20;
                }
                func_80057310( j * 18 + 10, i * 40 + 0x15, 0x10, 0x10, u, 0x68, 0x1A0, 0x1E9 );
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
            for ( i = 0, x = 0x94; i < 3; i++, x += 0x2C ) {
                chr = D_801BF408[D_800D2C4A][D_800D2C40].unk_18[i];
                if ( chr != -1 ) {
                    face = chr;
                    if ( chr == 2 && D_801BF408[D_800D2C4A][D_800D2C40].unk_2C == 0 ) {
                        face = 3;
                    }
                    func_80057310( x, 8, 0x18, 0x20, face % 2 * 0x48, face / 2 * 32 + 0xC0,
                                   face * 16, 0x1EC );
                    func_80057424( 0x3C0, 0x1C0 );
                }
            }
            func_80057310( 0x50, 0xD, 0x18, 8, 0xE8, 0x18, 0x3C0, 0x107 );
            for ( i = 0, x = 0xAC; i < 3; i++, x += 0x2C ) {
                if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_18[i] != -1 ) {
                    func_80057310( x, 0xF, 0x10, 8, 0x28, 0x10, 0x3C0, 0x107 );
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
            for ( i = 0, x = 0xAC; i < 3; i++, x += 0x2C ) {
                if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_18[i] != -1 ) {
                    func_80057704( x, 0x1A, D_800D2558, 0, "%2d",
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
#else
INCLUDE_ASM("asm/ut0/nonmatchings/5A48", func_801B5A48);
#endif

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

INCLUDE_RODATA("asm/ut0/nonmatchings/5A48", D_801B0620);

INCLUDE_RODATA("asm/ut0/nonmatchings/5A48", D_801B0624);

INCLUDE_RODATA("asm/ut0/nonmatchings/5A48", D_801B0628);

INCLUDE_RODATA("asm/ut0/nonmatchings/5A48", D_801B0630);

INCLUDE_ASM("asm/ut0/nonmatchings/5A48", func_801B6F28);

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
