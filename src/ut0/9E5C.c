// 9E5C.c -- UT0.OVR, (string "%2d"); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

INCLUDE_RODATA("asm/ut0/nonmatchings/9E5C", D_801B0964);

INCLUDE_ASM("asm/ut0/nonmatchings/9E5C", func_801B9E5C);

/*
================
func_801BB41C

Draws the 4 x 4 grid of colours and the two pulsing frames (the slider and the grid's
cursor) into ot, buffer buf, then the rest of the screen (func_801B9E5C)
================
*/
void func_801BB41C( u_long *ot, s32 buf )
{
    s32 i;
    s16 r;
    s16 g;
    s16 b;

    func_80057ADC( ot, &D_8012DB78 );
    for ( i = 0; i < 16; i++ ) {
        func_80057310( i % 4 * 28 + 22, i / 4 * 28 + 16, 16, 16, i % 4 * 16, i / 4 * 16 + 40, 0x180,
                       0x1E6 + i );
    }
    r = rsin( D_801BF9AC ) * 79 / ONE + 0xB0;
    g = rsin( D_801BF9B0 ) * 79 / ONE + 0xB0;
    b = rsin( D_801BF9B4 ) * 79 / ONE + 0xB0;
    func_801B9C80( &D_801BF9A8->unk_2D0[buf][0], ot, &D_8012DB20, D_801BF9C4 * 8 + 20, 0x95, 8, 16,
                   r, g, b );
    func_801B9C80( &D_801BF9A8->unk_2D0[buf][2], ot, &D_8012DB78, D_801BF9DC % 4 * 28 + 22,
                   D_801BF9DC / 4 * 28 + 16, 16, 16, r, g, b );
    D_801BF9AC = ( D_801BF9AC + 0x30 ) & 0xFFF;
    D_801BF9B0 = ( D_801BF9B0 + 0x30 ) & 0xFFF;
    D_801BF9B4 = ( D_801BF9B4 + 0x30 ) & 0xFFF;
    func_801B9E5C( ot, buf );
}

// NON_MATCHING: exact once this unit sees no prototype of func_800A7318 and func_800A735C (header
// request: 966F8.h; retail passes their x and y unextended into the s16 parameters, as an
// undeclared call does). Then each call gets RULE-EXCEPTION: R25.
INCLUDE_ASM("asm/ut0/nonmatchings/9E5C", func_801BB6D8);
#ifdef NON_MATCHING
/*
================
func_801BB6D8

Opens the colour screen: its state, the primitives (func_801B98AC), the panels, the icons and
CLUTs copied into the screen's VRAM area through the buffers of D_801BF9A8, the message and the
mouse in the middle
================
*/
void func_801BB6D8( void )
{
    s32 i;

    D_801BF9B0 = 0x555;
    D_801BF9AC = 0;
    D_801BF9B4 = 0xAAA;
    D_801BF9B8 = 0;
    D_801BF9C0 = 0;
    D_801BF9C4 = 0;
    D_801BF9C8 = 0;
    D_801BF9DC = 0;
    D_801BF9F8 = 0;
    func_801B98AC();
    func_8005530C( &D_8012DB20, &D_800D28DC, 10 );
    func_8005530C( &D_8012DB78, &D_800D28E4, 10 );
    for ( i = 0; i < 6; i++ ) {
        func_800A735C( D_801BF9A8->unk_584, 0x380 + i * 4, 0x128, 4, 16 );
        func_800A735C( D_801BF9A8->unk_684, 0x3D0, 0x102 + i, 16, 1 );
        func_800A7318( D_801BF9A8->unk_584, 0x180 + i % 4 * 4, 0x128 + i / 4 * 16, 4, 16 );
        func_800A7318( D_801BF9A8->unk_684, 0x180, 0x1E6 + i, 16, 1 );
    }
    for ( i = 6; i < 20; i++ ) {
        func_800A735C( D_801BF9A8->unk_584, 0x380 + ( i - 6 ) * 4, 0x140, 4, 16 );
        func_800A735C( D_801BF9A8->unk_684, 0x3E0, 0x100 + ( i - 6 ), 16, 1 );
        func_800A7318( D_801BF9A8->unk_584, 0x180 + i % 4 * 4, 0x128 + i / 4 * 16, 4, 16 );
        func_800A7318( D_801BF9A8->unk_684, 0x180, 0x1E6 + i, 16, 1 );
    }
    func_800A735C( D_801BF9A8->unk_684, 0x1A0, 0x1F5, 16, 1 );
    for ( i = 16; i < 20; i++ ) {
        func_800A7318( D_801BF9A8->unk_684, 0x190, 0x1E6 + i, 16, 1 );
    }
    func_800A735C( D_801BF9A8->unk_584, 0x18B, 0x108, 4, 16 );
    func_800A735C( D_801BF9A8->unk_684, 0x1A0, 0x1E6, 16, 1 );
    D_8010DFB8.unk_0[0].str = D_8001945C[20];
    func_800540F4( (u8 *)D_8001945C[D_801BF9DC], 0x100, 500, 14, 0, D_800D2558 | 0x300 );
    D_8012D228.unk_1A = ( D_8012D228.unk_1A & 0x7F ) | 2;
    D_8012D228.unk_0.x = 0xA0;
    D_8012D228.unk_0.y = 0x78;
}
#endif

/*
================
func_801BBA3C
================
*/
void func_801BBA3C( void )
{
    func_8005537C( &D_8012DB20 );
    func_8005537C( &D_8012DB78 );
    D_8012D228.unk_1A = ( D_8012D228.unk_1A | 0x80 ) & 0x81;
}

INCLUDE_ASM("asm/ut0/nonmatchings/9E5C", func_801BBA8C);

// NON_MATCHING: exact once this unit sees no prototype of func_800A7318 and func_800A735C (header
// request: 966F8.h; retail passes their x and y unextended into the s16 parameters, as an
// undeclared call does). Then each call gets RULE-EXCEPTION: R25.
INCLUDE_ASM("asm/ut0/nonmatchings/9E5C", func_801BCEAC);
#ifdef NON_MATCHING
/*
================
func_801BCEAC

The colour screen's frame: the mouse and buttons (func_801BBA8C), then on a click the colour
under the mouse is picked, and the buttons act: 0 takes the picked colour, 1 puts it back, 2
copies it, 3 puts all colours back and leaves (func_800A6DE8)
================
*/
void func_801BCEAC( void )
{
    s32 i;
    s32 j;

    func_801BBA8C();
    if ( !( D_800D2FF4 & 0x40000000 ) ) {
        return;
    }
    for ( i = 0; i < 16; i++ ) {
        if ( D_801BF9EC >= i % 4 * 28 + 0xBE && D_801BF9EC < i % 4 * 28 + 0xCE
          && D_801BF9F0 >= i / 4 * 28 + 0x20 && D_801BF9F0 < i / 4 * 28 + 0x30 ) {
            func_800641E0( 1 );
            D_8010DFB8.unk_0[0].str = D_8001945C[20];
            D_801BF9DC = i;
            func_800540F4( (u8 *)D_8001945C[D_801BF9DC], 0x100, 500, 14, 0, D_800D2558 | 0x300 );
            break;
        }
    }
    for ( i = 0; i < 2; i++ ) {
        if ( D_801BF9E0[i] == 1 ) {
            func_800641E0( 1 );
            switch ( i ) {
            case 0:
                func_800A735C( D_801BF9A8->unk_584, 0x180 + D_801BF9DC % 4 * 4,
                               0x128 + D_801BF9DC / 4 * 16, 4, 16 );
                func_800A735C( D_801BF9A8->unk_684, 0x180, 0x1E6 + D_801BF9DC, 16, 1 );
                func_800A7318( D_801BF9A8->unk_584, 0x18B, 0x108, 4, 16 );
                func_800A7318( D_801BF9A8->unk_684, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 1:
                func_800A7318( D_801BF9A8->unk_584, 0x180 + D_801BF9DC % 4 * 4,
                               0x128 + D_801BF9DC / 4 * 16, 4, 16 );
                func_800A7318( D_801BF9A8->unk_684, 0x180, 0x1E6 + D_801BF9DC, 16, 1 );
                break;
            }
        }
    }
    for ( i = 2; i < 4; i++ ) {
        if ( D_801BF9E0[i + 2] == 1 ) {
            func_800641E0( 1 );
            switch ( i ) {
            case 2:
                func_800A735C( D_801BF9A8->unk_604, 0x190 + D_801BF9DC % 4 * 4,
                               0x128 + D_801BF9DC / 4 * 16, 4, 16 );
                func_800A735C( D_801BF9A8->unk_6A4, 0x190, 0x1E6 + D_801BF9DC, 16, 1 );
                func_800A7318( D_801BF9A8->unk_604, 0x180 + D_801BF9DC % 4 * 4,
                               0x128 + D_801BF9DC / 4 * 16, 4, 16 );
                func_800A7318( D_801BF9A8->unk_6A4, 0x180, 0x1E6 + D_801BF9DC, 16, 1 );
                break;
            case 3:
                for ( j = 0; j < 6; j++ ) {
                    func_800A735C( D_801BF9A8->unk_604, 0x180 + j % 4 * 4, 0x128 + j / 4 * 16, 4,
                                   16 );
                    func_800A735C( D_801BF9A8->unk_6A4, 0x180, 0x1E6 + j, 16, 1 );
                    func_800A7318( D_801BF9A8->unk_604, 0x380 + j * 4, 0x128, 4, 16 );
                    func_800A7318( D_801BF9A8->unk_6A4, 0x3D0, 0x102 + j, 16, 1 );
                }
                for ( j = 6; j < 20; j++ ) {
                    func_800A735C( D_801BF9A8->unk_604, 0x180 + j % 4 * 4, 0x128 + j / 4 * 16, 4,
                                   16 );
                    func_800A735C( D_801BF9A8->unk_6A4, 0x180, 0x1E6 + j, 16, 1 );
                    func_800A7318( D_801BF9A8->unk_604, 0x380 + ( j - 6 ) * 4, 0x140, 4, 16 );
                    func_800A7318( D_801BF9A8->unk_6A4, 0x3E0, 0x100 + ( j - 6 ), 16, 1 );
                }
                func_800A6DE8();
                return;
            }
        }
    }
}
#endif

/*
================
func_801BD438

Draws the button screen into ot, buffer buf: the pulsing frames of the slider, of the button
D_801BF9DC and of its preview, the nine buttons, the switch D_801BF9F4 (dimmed unless
D_801BF9E4) and the preview tile, then the rest of the screen (func_801B9E5C)
================
*/
void func_801BD438( u_long *ot, s32 buf )
{
    s32 i;
    s16 r;
    s16 g;
    s16 b;

    func_800555A8( &D_8012DB90, ot, buf, 0 );
    r = rsin( D_801BF9AC ) * 79 / ONE + 0xB0;
    g = rsin( D_801BF9B0 ) * 79 / ONE + 0xB0;
    b = rsin( D_801BF9B4 ) * 79 / ONE + 0xB0;
    func_801B9C80( &D_801BF9A8->unk_2D0[buf][0], ot, &D_8012DB20, D_801BF9C4 * 8 + 20, 0x95, 8, 16,
                   r, g, b );
    // RULE-EXCEPTION: R30, i is the button first and the loop's count after: retail keeps both
    // in one register ($fp), and a local of its own for the button moves the loop's start ahead
    // of the frames (229 words differ)
    i = D_801BF9DC;
    func_801B9C80( &D_801BF9A8->unk_2D0[buf][2], ot, &D_8012DB78, D_801BE424[i].x,
                   D_801BE424[i].y, D_801BE424[i].w, D_801BE424[i].h,
                   r, g, b );
    func_801B9C80( &D_801BF9A8->unk_2D0[buf][4], ot, &D_8012DB20,
                   80 - D_801BE424[i].w * 4, 80 - D_801BE424[i].h * 4,
                   D_801BE424[i].w * 8, D_801BE424[i].h * 8, r, g, b );
    D_801BF9AC = ( D_801BF9AC + 0x30 ) & 0xFFF;
    D_801BF9B0 = ( D_801BF9B0 + 0x30 ) & 0xFFF;
    D_801BF9B4 = ( D_801BF9B4 + 0x30 ) & 0xFFF;
    func_80057ADC( ot, &D_8012DB78 );
    for ( i = 0; i < 9; i++ ) {
        func_80057310( D_801BE424[i].x, D_801BE424[i].y, D_801BE424[i].w, D_801BE424[i].h,
                       D_801BE424[i].u, D_801BE424[i].v, 0x1A0, 0x1E6 );
    }
    D_8012DB78.unk_6 = 0x40;
    if ( D_801BF9E0[2] ) {
        D_8012DB78.unk_6 = 0x80;
    }
    func_80057310( 16, 0xB4, 32, 12, D_801BF9F4 * 32, 0xB0, 0x1A0, 0x1E7 );
    D_8012DB78.unk_6 = 0x80;
    setXY0( &D_801BF9A8->unk_450[buf], D_80134268.unk_8 + 0xCC, D_80134268.unk_A + 0x5C );
    AddPrim( ot, &D_801BF9A8->unk_450[buf] );
    func_801B9E5C( ot, buf );
}

// NON_MATCHING: exact once this unit sees no prototype of func_800A7318 and func_800A735C (header
// request: 966F8.h; retail passes their x and y unextended into the s16 parameters, as an
// undeclared call does). Then each call gets RULE-EXCEPTION: R25.
INCLUDE_ASM("asm/ut0/nonmatchings/9E5C", func_801BD84C);
#ifdef NON_MATCHING
/*
================
func_801BD84C

Opens the button screen: its state, the primitives (func_801B98AC), the panels and frame style,
the icons and CLUTs copied into the screen's VRAM area, the message and the mouse in the middle
================
*/
void func_801BD84C( void )
{
    s32 i;

    D_801BF9B0 = 0x555;
    D_801BF9AC = 0;
    D_801BF9B4 = 0xAAA;
    D_801BF9B8 = 0;
    D_801BF9C0 = 0;
    D_801BF9C4 = 0;
    D_801BF9C8 = 0;
    D_801BF9DC = 0;
    D_801BF9F8 = 0;
    D_801BF9F4 = 0;
    func_801B98AC();
    func_8005530C( &D_8012DB20, &D_800D28DC, 10 );
    func_8005530C( &D_8012DB78, &D_800D28E4, 10 );
    D_800C87BC[1].unk_0 = 0x36;
    D_800C87BC[1].unk_2 = getClut( 0x1A0, 0x1E6 );
    D_800C87BC[1].unk_4 = 8;
    D_800C87BC[1].unk_5 = 8;
    func_8005530C( &D_8012DB90, &D_800D28EC, 0x400A );
    for ( i = 0; i < 4; i++ ) {
        func_800A735C( D_801BF9A8->unk_584, 0x382 + i % 2 * 4, 0x108 + i / 2 * 16, 4, 16 );
        func_800A7318( D_801BF9A8->unk_584, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4, 16 );
        func_800A7318( D_801BF9A8->unk_584, 0x1A0 + i % 2 * 4, 0x128 + i / 2 * 16, 4, 16 );
    }
    func_800A735C( D_801BF9A8->unk_684, 0x3D0, 0x100, 16, 1 );
    func_800A7318( D_801BF9A8->unk_684, 0x1A0, 0x1E6, 16, 1 );
    func_800A7318( D_801BF9A8->unk_684, 0x190, 0x1E6, 16, 1 );
    func_800A735C( D_801BF9A8->unk_584, 0x18B, 0x108, 4, 16 );
    func_800A735C( D_801BF9A8->unk_684, 0x1A0, 0x1E6, 16, 1 );
    D_8010DFB8.unk_0[0].str = D_80019528[9];
    func_800540F4( (u8 *)D_80019528[D_801BF9DC], 0x100, 500, 14, 0, D_800D2558 | 0x300 );
    D_8012D228.unk_1A = ( D_8012D228.unk_1A & 0x7F ) | 2;
    D_8012D228.unk_0.x = 0xA0;
    D_8012D228.unk_0.y = 0x78;
}
#endif

/*
================
func_801BDB18
================
*/
void func_801BDB18( void )
{
    func_8005537C( &D_8012DB20 );
    func_8005537C( &D_8012DB78 );
    func_8005537C( &D_8012DB90 );
    D_8012D228.unk_1A = ( D_8012D228.unk_1A | 0x80 ) & 0x81;
}

// NON_MATCHING: 32 of 433 words differ, measured without the func_800A7318/func_800A735C prototypes
// (header request: 966F8.h). Two spots: the hit test computes x + (w + 0xA8) in retail and (x + w)
// + 0xA8 here (with its register choice), and case 0 computes D_801BF9F4 AGENTS.md Makefile asm
// assets build config docker extracted include reports src tools 8 + (i % 2 AGENTS.md Makefile asm
// assets build config docker extracted include reports src tools 4 + 0x180) in retail. Tried: both
// groupings written out (GCC then shares x + 0xA8 with the first test), the terms in other orders.
INCLUDE_ASM("asm/ut0/nonmatchings/9E5C", func_801BDB78);
#ifdef NON_MATCHING
/*
================
func_801BDB78

The button screen's frame: the mouse and buttons (func_801BBA8C), then on a click the button
under the mouse is picked, and the buttons act: 0 takes the picked button's image, 1 puts it
back; then 2 steps the switch D_801BF9F4, 3 copies the image, 4 puts all back and leaves
(func_800A6DE8)
================
*/
void func_801BDB78( void )
{
    s32 i;

    func_801BBA8C();
    if ( !( D_800D2FF4 & 0x40000000 ) ) {
        return;
    }
    for ( i = 0; i < 9; i++ ) {
        if ( D_801BF9EC >= D_801BE424[i].x + 0xA8
          && D_801BF9EC < D_801BE424[i].x + D_801BE424[i].w + 0xA8
          && D_801BF9F0 >= D_801BE424[i].y + 0x10
          && D_801BF9F0 < D_801BE424[i].y + D_801BE424[i].h + 0x10 ) {
            func_800641E0( 1 );
            D_8010DFB8.unk_0[0].str = D_80019528[9];
            D_801BF9DC = i;
            func_800540F4( (u8 *)D_80019528[D_801BF9DC], 0x100, 500, 14, 0, D_800D2558 | 0x300 );
            break;
        }
    }
    for ( i = 0; i < 2; i++ ) {
        if ( D_801BF9E0[i] == 1 ) {
            func_800641E0( 1 );
            switch ( i ) {
            case 0:
                func_800A735C( D_801BF9A8->unk_604, 0x180 + D_801BE424[D_801BF9DC].u / 4,
                               0x100 + D_801BE424[D_801BF9DC].v, D_801BE424[D_801BF9DC].w / 4,
                               D_801BE424[D_801BF9DC].h );
                func_800A7318( D_801BF9A8->unk_604,
                               0x180 + ( 0x34 - D_801BE424[D_801BF9DC].w / 2 ) / 4,
                               0x110 - D_801BE424[D_801BF9DC].h / 2, D_801BE424[D_801BF9DC].w / 4,
                               D_801BE424[D_801BF9DC].h );
                func_800A735C( D_801BF9A8->unk_584, 0x18B, 0x108, 4, 16 );
                break;
            case 1:
                func_800A735C( D_801BF9A8->unk_604,
                               0x180 + ( 0x34 - D_801BE424[D_801BF9DC].w / 2 ) / 4,
                               0x110 - D_801BE424[D_801BF9DC].h / 2, D_801BE424[D_801BF9DC].w / 4,
                               D_801BE424[D_801BF9DC].h );
                func_800A7318( D_801BF9A8->unk_604, 0x180 + D_801BE424[D_801BF9DC].u / 4,
                               0x100 + D_801BE424[D_801BF9DC].v, D_801BE424[D_801BF9DC].w / 4,
                               D_801BE424[D_801BF9DC].h );
                break;
            }
        }
    }
    // BUG: cases 0 and 2 count the image loop with i, the button loop's own counter: it ends
    // at 4, so the buttons after them are not looked at in this frame
    for ( i = 0; i < 4; i++ ) {
        if ( D_801BF9E0[i + 2] == 1 ) {
            func_800641E0( 1 );
            switch ( i ) {
            case 0:
                D_801BF9F4 = ( D_801BF9F4 + 1 ) % 4;
                for ( ; i < 4; i++ ) {
                    func_800A735C( D_801BF9A8->unk_604, 0x180 + i % 2 * 4 + D_801BF9F4 * 8,
                                   0x1C0 + i / 2 * 16, 4, 16 );
                    func_800A7318( D_801BF9A8->unk_604, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                func_800A735C( D_801BF9A8->unk_684, 0x1A0, 0x1EA + D_801BF9F4, 16, 1 );
                func_800A7318( D_801BF9A8->unk_684, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 2:
                for ( i = 0; i < 4; i++ ) {
                    func_800A735C( D_801BF9A8->unk_604, 0x1A0 + i % 2 * 4, 0x128 + i / 2 * 16, 4,
                                   16 );
                    func_800A7318( D_801BF9A8->unk_604, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                func_800A735C( D_801BF9A8->unk_684, 0x190, 0x1E6, 16, 1 );
                func_800A7318( D_801BF9A8->unk_684, 0x1A0, 0x1E6, 16, 1 );
                break;
            case 3:
                for ( i = 0; i < 4; i++ ) {
                    func_800A735C( D_801BF9A8->unk_584, 0x182 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                    func_800A7318( D_801BF9A8->unk_584, 0x382 + i % 2 * 4, 0x108 + i / 2 * 16, 4,
                                   16 );
                }
                func_800A7318( D_801BF9A8->unk_684, 0x3D0, 0x100, 16, 1 );
                func_800A6DE8();
                return;
            }
        }
    }
}
#endif
