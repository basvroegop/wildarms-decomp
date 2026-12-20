// 9AC.c -- UT0.OVR, the first unit (its strings: the spell names and the save-file names
// "bu%02X:BASCUS-94608WILDARM%X"); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

/*
================
func_801B09AC

Erases the file at path, up to 31 tries: 1 once it is erased, 2 when the tries are used up, 0
while it should be tried again; retry 0 only resets the count
================
*/
s32 func_801B09AC( char *path, s32 retry )
{
    if ( !retry ) {
        D_801BFA10 = 0;
    } else {
        if ( erase( path ) == 1 ) {
            return 1;
        }
        if ( ++D_801BFA10 >= 31 ) {
            return 2;
        }
    }
    return 0;
}

/*
================
func_801B0A1C

Takes back the memory card events still pending (the sample's _clear_event, with
UnDeliverEvent)
================
*/
void func_801B0A1C( void )
{
    UnDeliverEvent( SwCARD, EvSpIOE );
    UnDeliverEvent( SwCARD, EvSpERROR );
    UnDeliverEvent( SwCARD, EvSpTIMOUT );
    UnDeliverEvent( SwCARD, EvSpNEW );
    D_801BE490 = 0;
}

/*
================
func_801B0A7C

The cursor's brightness, 0x70 +- 0x30, pulsing with the frame counter
================
*/
s32 func_801B0A7C( void )
{
    return rcos( ( D_801BFA14 & 0x1F ) << 7 ) * 0x30 / ONE + 0x70;
}

/*
================
func_801B0AC4
================
*/
void func_801B0AC4( void )
{
    D_801BE494 = 0;
}

INCLUDE_RODATA("asm/ut0/nonmatchings/9AC", D_801B0000);

INCLUDE_ASM("asm/ut0/nonmatchings/9AC", func_801B0AD4);
// NON_MATCHING: 3 words off, the outline width ( blocks - 1 ) * 2 + blocks * 16: retail has
// (blocks - 1) * 2 in $v1 and blocks * 16 in $v0 (the sum in $v0); every spelling tried swaps them
// (also 2 * ( .. ) + 16 * blocks, << for either term, 16U: 3 off; blocks * 16 first: 16 off)
// Lane 42: no saved register: local-alloc ties the sum to its first operand; retail ties it to
// blocks * 16 but computes it second. Also tried 2 * ( blocks - 1 ) last, - 2 + blocks * 2: 16 off
// Lane 45: blocks * 18 - 2, ( blocks * 9 - 1 ) * 2, a gap local before the rsin calls or in a comma:
// worse; permuter temps + control (27 min): nothing. A (s16) on blocks * 16 gives retail's
// registers for the operands, but the sum then follows the other one
// Lane 93: EU under cdk computes it exactly as US (v1 = (b-1)*2, v0 = b*16, addu v0,v0,v1) and
// ours@cdk swaps them too, so it is source. Our RTL is (plus (b-1)*2 b*16), tied to its first
// operand; retail needs b*16 as the first operand yet computed second (expand_binop only swaps when
// the first is not a REG). Also tried: b*16 first in any spelling (+ << 0x10 2*): 16 off (the tie is
// right, b*16 is born first and loses $v0); blocks * 2 - 2 (fold moves the -2), + 0, ( blocks - 0 )
#ifdef NON_MATCHING
/*
================
func_801B0AD4

Draws the memory card screen: the mode's title panel, the file's frame (its colour pulsing), each
card's file icons, one per block, the mode buttons, the card labels and the colour square behind
================
*/
void func_801B0AD4( u_long *ot, s32 buf )
{
    // RULE-EXCEPTION: R30, i is the index of the block counts, the card and the buttons' index:
    // retail keeps all of them in $s3; with a card of its own the icon loops' registers move
    s32 i;
    // RULE-EXCEPTION: R30, j is the panel buttons' index, the blocks before the file and the file:
    // retail keeps all three in $s5 (the same test as i)
    s32 j;
    s32 n;          // icons drawn on the card
    s32 blocks;     // the file's blocks (or the card's), then the block being drawn
    s32 u;
    s32 v;
    s32 r;
    s32 g;
    s32 b;
    s16 red;        // the colour square's red, on one diagonal
    s16 red2;       // and on the other
    s16 blue;
    POLY_G4 *poly;

    Menu_SetDrawTarget( ot, &D_800E0560 );
    if ( D_801BE4B0 >= 1 && D_801BE4B0 <= 9 && D_801BFA16 < 10 ) {
        for ( j = 0; j < 2; j++ ) {
            if ( D_801BE4B4 == j ) {
                D_800E0560.bright = 0x80;
            } else {
                D_800E0560.bright = 0x40;
            }
            Menu_DrawSprt( j * 0x40 + 0x38, 0x34, 0x20, 0xC, 0, j * 12 + 0xD0, 0x1A0, 0x1E6 );
        }
        D_800E0560.bright = 0x80;
        switch ( D_801BE4B0 ) {
        case 1:
            Menu_DrawSprt( 0x88, 0x10, 8, 0x10, D_801BF3B0 * 8 + 0x40, 0xC0, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0x38, 0x10, D_801BE34C[5].w, D_801BE34C[5].h, 0x30, 0xB0, 0x1A0, 0x1E6 );
            break;
        case 2:
            Menu_DrawSprt( 0x28, 0x10, 0x10, 0x10,
                           D_801BE6C0[D_801BF3F4][D_801BF3F0].unk_5A * 16,
                           ( D_801BF3F4 * 3
                             + D_801BF3E4 / 12 % D_801BE6C0[D_801BF3F4][D_801BF3F0].unk_58 ) * 16,
                           D_801BF3F4 * 16 + 0x180,
                           D_801BE6C0[D_801BF3F4][D_801BF3F0].unk_5A + 0x1F0 );
            Menu_DrawSprt( 0x90, 0x10, 8, 0x10, ( ( D_801BF3F4 + 1 ) & 1 ) * 8 + 0x40, 0xC0, 0x1A0,
                           0x1E6 );
            Menu_DrawSprt( 0x38, 0x10, D_801BE34C[D_801BE4B0 / 2 - 1].w,
                           D_801BE34C[D_801BE4B0 / 2 - 1].h, 0x30,
                           ( D_801BE4B0 / 2 - 1 ) * 16 + 0x60, 0x1A0, 0x1E6 );
            break;
        case 4:
            Menu_DrawSprt( 0x20, 0x10, 0x10, 0x10,
                           D_801BE6C0[D_801BF3F4][D_801BF3F0].unk_5A * 16,
                           ( D_801BF3F4 * 3
                             + D_801BF3E4 / 12 % D_801BE6C0[D_801BF3F4][D_801BF3F0].unk_58 ) * 16,
                           D_801BF3F4 * 16 + 0x180,
                           D_801BE6C0[D_801BF3F4][D_801BF3F0].unk_5A + 0x1F0 );
            Menu_DrawSprt( 0xA0, 0x10, 8, 0x10, D_801BF3F4 * 8 + 0x40, 0xC0, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0x30, 0x10, D_801BE34C[D_801BE4B0 / 2 - 1].w,
                           D_801BE34C[D_801BE4B0 / 2 - 1].h, 0x30,
                           ( D_801BE4B0 / 2 - 1 ) * 16 + 0x60, 0x1A0, 0x1E6 );
            break;
        case 3:
            Menu_DrawSprt( 0x80, 8, 8, 0x10, D_801BF3F4 * 8 + 0x40, 0xC0, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0x10, 8, D_801BE34C[2].w, D_801BE34C[2].h, 0x30, 0x80, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0xB0, 0x18, 8, 0x10, ( ( D_801BF3F4 + 1 ) & 1 ) * 8 + 0x40, 0xC0, 0x1A0,
                           0x1E6 );
            Menu_DrawSprt( 0x10, 0x18, D_801BE34C[3].w, D_801BE34C[3].h, 0x30, 0x90, 0x1A0, 0x1E6 );
            break;
        case 5:
            Menu_DrawSprt( 0xAC, 0x10, 8, 0x10, D_801BF3F4 * 8 + 0x40, 0xC0, 0x1A0, 0x1E6 );
            Menu_DrawSprt( 0x14, 0x10, D_801BE34C[4].w, D_801BE34C[4].h, 0x30, 0xA0, 0x1A0, 0x1E6 );
            break;
        }
        Menu_SetTPage( 0x180, 0x100 );
        Menu_DrawPanel( &D_800E0560, ot, buf, 0 );
    }

    if ( D_801BE4B0 >= 2 && D_801BE4B0 <= 5 && D_801BFA16 == 101 ) {
        if ( D_801BE4B0 == 2 || D_801BE4B0 == 3 ) {
            Menu_DrawSprt( ( D_800D28F4.w - 0x60 ) / 2, 0x10, 0x60, 0xC, 0, 0xF4, 0x3C0, 0x10F );
        } else {
            Menu_DrawSprt( ( D_800D28F4.w - 0x70 ) / 2, 0x10, 0x70, 0xC, 0, 0xF4, 0x3C0, 0x10F );
        }
        Menu_SetTPage( 0x100, 0x1F4 );
        D_800E0560.bright = 0x80;
        Menu_DrawSprt( 0x58, 0x34, 0x20, 0xC, 0, 0xD0, 0x1A0, 0x1E6 );
        Menu_SetTPage( 0x180, 0x100 );
        Menu_DrawPanel( &D_800E0560, ot, buf, 0 );
    }

    if ( D_801BFA02 == 0 && D_801BFA1E == 111 ) {
        textSpacing.unk_0 = -7;
        Menu_Printf( 8, 0x10, textColour, 0, D_800195B0[18] );
        Menu_SetTPage( 0x3C0, 0x100 );
        Menu_DrawSprt( 0x43, 0x10, 0x54, 0xC, 0xC, 0xF4, 0x3C0, 0x10F );
        Menu_SetTPage( 0x100, 0x1F4 );
        D_800E0560.bright = 0x80;
        Menu_DrawSprt( 0x58, 0x34, 0x20, 0xC, 0, 0xD0, 0x1A0, 0x1E6 );
        Menu_SetTPage( 0x180, 0x100 );
        Menu_DrawPanel( &D_800E0560, ot, buf, 0 );
    }

    if ( D_801BE4B0 >= 2 ) {
        j = 0;
        switch ( D_801BE4B0 ) {
        case 2:
        case 4:
        case 10:
        case 12:
            for ( i = 0; i < D_801BF3F0; i++ ) {
                j += D_801BE6C0[D_801BF3F4][i].unk_16;
            }
            blocks = D_801BE6C0[D_801BF3F4][D_801BF3F0].unk_16;
            break;
        case 3:
        case 5:
        case 11:
        case 13:
            blocks = 0;
            for ( i = 0; i < D_801BF2E0[D_801BF3F4]; i++ ) {
                blocks += D_801BE6C0[D_801BF3F4][i].unk_16;
            }
            break;
        }
        r = rsin( D_801BE498 ) * 79 / ONE + 0xB0;
        g = rsin( D_801BE49C ) * 79 / ONE + 0xB0;
        b = rsin( D_801BE4A0 ) * 79 / ONE + 0xB0;
        func_801B9C80( D_80113630[buf], ot, &D_80104420, j * 18 + 0x12, D_801BF3F4 * 0x38 + 0x10,
                       ( blocks - 1 ) * 2 + blocks * 16, 0x10, r, g, b );
        D_801BE498 = ( D_801BE498 + 0x30 ) & 0xFFF;
        D_801BE49C = ( D_801BE49C + 0x30 ) & 0xFFF;
        D_801BE4A0 = ( D_801BE4A0 + 0x30 ) & 0xFFF;
    }

    Menu_SetDrawTarget( ot, &D_8012F2A8 );
    for ( i = 0; i < 2; i++ ) {
        n = 0;
        if ( D_801BFA08[i] == 100 ) {
            if ( D_801BF2E0[i] != 0 ) {
                for ( j = 0; j < 15; j++ ) {
                    if ( j >= D_801BF2E0[i] ) {
                        break;
                    }
                    for ( blocks = 0; blocks < D_801BE6C0[i][j].unk_16; blocks++, n++ ) {
                        u = D_801BE6C0[i][j].unk_5A * 16;
                        if ( D_801BFA02 == 0 ) {
                            v = i * 3 * 16;
                        } else {
                            v = D_801BF3E4 / 12 % D_801BE6C0[i][j].unk_58 * 16 + i * 48;
                        }
                        D_8012F2A8.bright = 0x40;
                        if ( D_801BE4B0 == 0 ) {
                            if ( D_801BF3EC == i + 1 && D_801BF3E8 == j ) {
                                D_8012F2A8.bright = func_801B0A7C();
                            }
                        } else if ( D_801BF3F4 == i ) {
                            D_8012F2A8.bright = 0x80;
                        }
                        Menu_DrawSprt( n * 18 + 0x1A, i * 0x38 + 0x50, 0x10, 0x10, u, v,
                                       i * 16 + 0x180, D_801BE6C0[i][j].unk_5A + 0x1F0 );
                    }
                }
            }
            D_8012F2A8.bright = 0x80;
            for ( ; n < 15; n++ ) {
                Menu_DrawSprt( n * 18 + 0x1A, i * 0x38 + 0x50, 0x10, 0x10, 0xF0, 0, 0x1A0, 0x1E6 );
            }
        }
    }
    D_801BF3E4++;

    for ( i = 0; i < 6; i++ ) {
        if ( D_801BF3EC == 0 && D_801BF3E8 == i ) {
            if ( D_801BE4B0 == 0 && D_801BFA02 != 0 ) {
                D_8012F2A8.bright = func_801B0A7C();
            } else {
                D_8012F2A8.bright = 0x80;
            }
        } else {
            D_8012F2A8.bright = 0x40;
        }
        Menu_DrawSprt( i * 0x30 + 0x10, 0x28, 0x30, 0x10, 0, i * 16 + 0x60, 0x1A0, 0x1E6 );
    }
    for ( i = 0; i < 2; i++ ) {
        D_8012F2A8.bright = ( D_801BFA08[i] == -1 ) ? 0x20 : 0x80;
        Menu_DrawSprt( 0x10, i * 0x38 + 0x3F, 0x20, 0xC, i * 32, 0xC0, 0x1A0, 0x1E6 );
    }
    D_8012F2A8.bright = 0x80;
    Menu_DrawSprt( 0x70, 0x14, 0x60, 0xC, 0x20, 0xD0, 0x1A0, 0x1E6 );
    Menu_SetTPage( 0x180, 0x100 );

    if ( D_801BE4B0 >= 2 && D_801BF3F4 == 0 ) {
        D_80104420.bright = 0x80;
    } else {
        D_80104420.bright = 0x40;
    }
    if ( D_801BE4B0 >= 2 && D_801BF3F4 == 1 ) {
        D_80104440.bright = 0x80;
    } else {
        D_80104440.bright = 0x40;
    }
    Menu_DrawPanel( &D_80104420, ot, buf, 0 );
    Menu_DrawPanel( &D_80104440, ot, buf, 0 );

    blue = rcos( D_801BE4A4 ) * 100 / ONE;
    red = rcos( D_801BE4A8 ) * 45 / ONE;
    red2 = rcos( D_801BE4AC ) * 45 / ONE;
    poly = &D_8011FAA8[buf];
    setRGB0( poly, red + 45, 0, blue + 100 );
    setRGB1( poly, 45 - red2, 0, 100 - blue );
    setRGB2( poly, red2 + 45, 0, 100 - blue );
    setRGB3( poly, 45 - red, 0, blue + 100 );
    D_801BE4A4 = ( D_801BE4A4 + 0x10 ) & 0xFFF;
    D_801BE4A8 = ( D_801BE4A8 + 0x18 ) & 0xFFF;
    D_801BE4AC = ( D_801BE4AC + 0x18 ) & 0xFFF;
    setXY4( poly, gameSettings.screenX, gameSettings.screenY,
            gameSettings.screenX + 320, gameSettings.screenY,
            gameSettings.screenX, gameSettings.screenY + 240,
            gameSettings.screenX + 320, gameSettings.screenY + 240 );
    AddPrim( ot + 1, poly );
    SetDrawMode( &D_800DFF28[buf], 1, 1, GetTPage( 0, 1, 0x180, 0x100 ), &D_800D2548 );
    AddPrim( ot + 1, &D_800DFF28[buf] );
    D_801BFA14++;
}
#endif

/*
================
func_801B1DB4

Opens and enables the memory card events, SwCARD and HwCARD (as the sample's main does)
================
*/
void func_801B1DB4( void )
{
    EnterCriticalSection();
    D_801BF3C4 = OpenEvent( SwCARD, EvSpIOE, EvMdNOINTR, NULL );
    D_801BF3CC = OpenEvent( SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL );
    D_801BF3D0 = OpenEvent( SwCARD, EvSpNEW, EvMdNOINTR, NULL );
    D_801BF3C8 = OpenEvent( SwCARD, EvSpERROR, EvMdNOINTR, NULL );
    D_801BF3D4 = OpenEvent( HwCARD, EvSpIOE, EvMdNOINTR, NULL );
    D_801BF3DC = OpenEvent( HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL );
    D_801BF3E0 = OpenEvent( HwCARD, EvSpNEW, EvMdNOINTR, NULL );
    D_801BF3D8 = OpenEvent( HwCARD, EvSpERROR, EvMdNOINTR, NULL );
    EnableEvent( D_801BF3C4 );
    EnableEvent( D_801BF3CC );
    EnableEvent( D_801BF3D0 );
    EnableEvent( D_801BF3C8 );
    EnableEvent( D_801BF3D4 );
    EnableEvent( D_801BF3DC );
    EnableEvent( D_801BF3E0 );
    EnableEvent( D_801BF3D8 );
    ExitCriticalSection();
    D_801BE494 = 1;
}

/*
================
func_801B1F68

Disables and closes the memory card events
================
*/
void func_801B1F68( void )
{
    func_801B0A1C();
    EnterCriticalSection();
    DisableEvent( D_801BF3C4 );
    DisableEvent( D_801BF3CC );
    DisableEvent( D_801BF3D0 );
    DisableEvent( D_801BF3C8 );
    DisableEvent( D_801BF3D4 );
    DisableEvent( D_801BF3DC );
    DisableEvent( D_801BF3E0 );
    DisableEvent( D_801BF3D8 );
    CloseEvent( D_801BF3C4 );
    CloseEvent( D_801BF3CC );
    CloseEvent( D_801BF3D0 );
    CloseEvent( D_801BF3C8 );
    CloseEvent( D_801BF3D4 );
    CloseEvent( D_801BF3DC );
    CloseEvent( D_801BF3E0 );
    CloseEvent( D_801BF3D8 );
    ExitCriticalSection();
    D_801BE494 = 0;
}
