// 5A48.c -- UT0.OVR, (strings "%2d", "%8s", "%02d", ":"); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

INCLUDE_ASM("asm/ut0/nonmatchings/5A48", func_801B5A48);

// NON_MATCHING: exact once this unit sees no prototype of func_800A7318 and func_800A735C (header
// request: 966F8.h; retail passes their x and y unextended into the s16 parameters, as an
// undeclared call does). Then each call gets RULE-EXCEPTION: R25.
INCLUDE_ASM("asm/ut0/nonmatchings/5A48", func_801B6BCC);
#ifdef NON_MATCHING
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
#endif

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

// NON_MATCHING: exact (all 0x174 bytes) once this unit sees no prototype of func_800A7318 and
// func_800A735C (header request: 966F8.h; retail passes x and y unextended to their s16
// parameters, as an undeclared call does). Then: RULE-EXCEPTION: R25 at both calls, and
// RULE-EXCEPTION: R16 at the CLUT, which retail computes without getClut's "& 0x3f".
INCLUDE_ASM("asm/ut0/nonmatchings/5A48", func_801B8430);
#ifdef NON_MATCHING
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
        func_800A735C( D_800D3000, x, y, 8, 32 );
        D_800C87BC[1].unk_2 = ( ( 0x180 + D_800D2C4A * 16 ) >> 4 ) | ( ( 0x1E6 + D_800D2C40 ) << 6 );
    } else {
        func_800A735C( D_800D3000, 0x382, 0x108, 8, 32 );
        D_800C87BC[1].unk_2 = getClut( 0x3D0, 0x100 );
    }
    func_800A7318( D_800D3000, 0x182, 0x108, 8, 32 );
}
#endif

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
