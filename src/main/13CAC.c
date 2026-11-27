// 13CAC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <libapi.h>
#include <abs.h>
#include <memory.h>
#include <inline_c.h>

// .sdata
// a named array, not a literal: func_80025130's directory name "UT0" is the
// first .sdata object; as a literal of the function it would follow the definitions below
char    D_800D25AC[] = "UT0";
void    **D_800D25B0 = (void **)0x80164000;
u8      *D_800D25B4 = (u8 *)0x8016F000;
void    **D_800D25B8 = (void **)0x8013F000;
u8      *D_800D25BC = (u8 *)0x80144E00;
u8      *D_800D25C0 = (u8 *)0x80145000;
u8      *D_800D25C4 = (u8 *)0x8014BC00;
u8      *D_800D25C8 = (u8 *)0x8014F000;
void    **D_800D25CC = (void **)0x80164000;
u8      *D_800D25D0 = (u8 *)0x801A8000;
u8      *D_800D25D4 = (u8 *)0x801A7FFC;
void    **D_800D25D8 = (void **)0x801C8000;
u8      *D_800D25DC = (u8 *)0x801A8000;
s32     D_800D25E0[2] = { 0, 0 };
s32     D_800D25E8 = 0;

// .sbss commons: defined here, so this unit reaches them through $gp
s16 D_800D2E88[4];
s16 D_800D2FC0;
void *D_800D2E60;
s32 D_800D2C98;
s32 D_800D2EF8;
s32 D_800D2F00;
s16 D_800D2D58;
s32 D_800D2E58;
s32 D_800D2EF0;
s32 D_800D2F30;
u8  D_800D2D14;
u8  D_800D2F40;
u8  D_800D2F48;
u8  D_800D2F50;
u8  D_800D2F70;
u8  D_800D2E9C;

/*
================
func_800248CC

With D_800D2C68 set: unpacks resource -7 (func_80064DA8), sets up the layers again
(func_80027654) and, when there is one, the D_800D2630 entry (func_8004CC68, func_8004CDD0);
then func_80050354( 0 )
================
*/
void func_800248CC( void )
{
    void    *src;
    s32     n;

    if ( D_800D2C68 ) {
        src = func_80025440( -7 );
        func_80064DA8( src, func_80025208( -7 ), 0 );
        func_80027654();
        n = func_8004CF6C();
        if ( n >= 0 ) {
            func_8004CC68( n );
            func_8004CDD0( n );
        }
        func_80050354( 0 );
    }
}

/*
================
func_80024950

On flag 0x20000000: loads resource -3 again, from the CD (file D_800D2EEC[5 + which], 0x7000
bytes for which 0, else 0x2000) or by copying it from resource -3, -13 or -14
================
*/
void func_80024950( s32 flag, s32 which )
{
    if ( flag == 0x20000000 ) {
        if ( D_800D2C4E & 0x80 ) {
            do {
                do {
                    func_80023448( &D_800D2EEC[which + 5] );
                } while ( func_800233B0( 0 ) < 0 );
                func_8002356C( &D_800D2EEC[which + 5], func_80025208( -3 ),
                               which ? 0x2000 : 0x7000 );
            } while ( func_800233B0( 1 ) < 0 );
            return;
        }
        switch ( which ) {
        case 0:
            memcpy( func_80025208( -3 ), func_80025440( -3 ), 0x7000 );
            break;
        case 1:
            memcpy( func_80025208( -3 ), func_80025440( -13 ), 0x2000 );
            break;
        case 2:
            memcpy( func_80025208( -3 ), func_80025440( -14 ), 0x2000 );
            break;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80024C40);

/*
================
func_80024F10
================
*/
void func_80024F10( void )
{
    if ( D_800D2C4E & 0x80 ) {
        func_80023448( D_800D2EDC );
    }
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80024F48);
#ifdef NON_MATCHING
// NON_MATCHING: everything but the frame. Retail has 0xA8 bytes of locals (0xC0 frame), this
// source 0x40 (the EXEC): 97..104 bytes of stack that nothing reads or writes, like the other
// unused stack areas (AGENTS.md, "Uitgestelde besluiten"). The copy is memcpy's: retail tests the
// destination's alignment at run time, which a struct assignment does not.
/*
================
func_80024F48

Shuts the game down and runs another executable from the file D_800D2EA4 for good: its header
(0x800 bytes) to 0x801F8000, then the body to 0x80140000, OPENING.EXE's address; each read is
retried until it succeeds. Never returns
================
*/
void func_80024F48( void )
{
    struct EXEC exec;

    func_800228D4();
    VSync( 0 );
    func_80063B00( 0x20000 );
    func_80062FE4();
    func_800213B8();
    StopRCnt( RCntCNT1 );
    ResetGraph( 3 );
    for ( ;; ) {
        func_80023448( D_800D2EA4 );
        if ( func_800233B0( 0 ) < 0 ) {
            continue;
        }
        func_8002356C( D_800D2EA4, (u_long *)0x801F8000, 0x800 );
        if ( func_800233B0( 1 ) < 0 ) {
            continue;
        }
        memcpy( &exec, &( (struct XF_HDR *)0x801F8000 )->exec, sizeof( exec ) );
        do {
            do {
                func_800234C0( D_800D2EA4, 0x800 );
            } while ( func_800233B0( 0 ) < 0 );
            func_8002356C( D_800D2EA4, (u_long *)0x80140000, 0x38800 );
        } while ( func_800233B0( 1 ) < 0 );
        func_80022878( 0, D_800D2C4F );
        EnterCriticalSection();
        Exec( &exec, 0, NULL );
        ExitCriticalSection();
        func_800227EC( 0, D_800D2C4F );
    }
}
#endif

/*
================
func_80025130

Loads 0x10800 bytes to D_8001E508 (file D_800D2EEC[4] from the CD, or the PCsim file
D_800C7614[0] in directory "UT0"), then runs func_800A67B0 on them
================
*/
void func_80025130( s32 arg0, s32 arg1, s32 arg2 )
{
    if ( D_800D2C4E & 0x80 ) {
        do {
            do {
                func_80023448( &D_800D2EEC[4] );
            } while ( func_800233B0( 0 ) < 0 );
            func_8002356C( &D_800D2EEC[4], D_8001E508, 0x10800 );
        } while ( func_800233B0( 1 ) < 0 );
    } else {
        func_800236A0( D_800D25AC, D_800C7614[0], D_8001E508, 0x10800 );
    }
    func_800A67B0( arg0, arg1, arg2 );
}

/*
================
func_80025208

Returns the buffer of resource id: the fixed buffers for -16..-1, and the entries of the
loaded tables for 0..899 (100..199 from D_800D25D8, 200..299 and 500..599 from D_800D25CC,
300..303 through the map's image slots, 400..499 past the D_800D2C98 loaded images, 600..899
from D_800D25B8); NULL for anything else
================
*/
void *func_80025208( s32 id )
{
    s32 n;

    switch ( id ) {
    case -1:
        D_800D2E60 = D_800D25B0;
        break;
    case -15:
        D_800D2E60 = D_800D25BC;
        break;
    case -2:
        D_800D2E60 = D_800D25B8;
        break;
    case -3:
        D_800D2E60 = D_800D25DC;
        break;
    case -4:
        D_800D2E60 = D_800D25C8;
        break;
    case -5:
        D_800D2E60 = D_800D25CC;
        break;
    case -6:
        D_800D2E60 = D_800D25D8;
        break;
    case -7:
        D_800D2E60 = D_800D25D4;
        break;
    case -8:
        D_800D2E60 = D_800D25C0;
        break;
    case -10:
        D_800D2E60 = D_800D25B4;
        break;
    case -9:
        D_800D2E60 = D_800D2C80;
        break;
    case -16:
        D_800D2E60 = D_800D2C74;
        break;
    case -11:
        D_800D2E60 = D_800D25D0;
        break;
    case -12:
        D_800D2E60 = D_800D25C4;
        break;
    default:
        if ( id >= 900 ) {
            D_800D2E60 = NULL;
        } else if ( id >= 600 ) {
            D_800D2E60 = D_800D25B8[id - 600];
        } else if ( id >= 500 ) {
            D_800D2E60 = D_800D25CC[id - 500];
        } else if ( id >= 400 ) {
            D_800D2F00 = D_800D2C98 + ( id - 400 );
            D_800D2E60 = D_800D25CC[D_800D2F00];
            D_800D2EF8 = id - 400;
        } else if ( id >= 300 ) {
            n = D_8012D108.unk_38->unk_0[id - 300];
            if ( n != 0 ) {
                D_800D2E60 = D_800D25CC[D_800D2C98 + n];
            } else {
                D_800D2E60 = NULL;
            }
        } else if ( id >= 200 ) {
            D_800D2E60 = D_800D25CC[id - 200];
        } else if ( id >= 100 ) {
            D_800D2E60 = D_800D25D8[id - 100];
            // R36: with D_800D2FB4 set it loads and stores the same entry again, as retail
            if ( D_800D2FB4 ) {
                D_800D2E60 = D_800D25D8[id - 100];
            }
        } else {
            D_800D2E60 = D_800D25B0[id];
        }
        break;
    }
    return D_800D2E60;
}

/*
================
func_80025440

The fixed buffer of id -15..-1 (most of them above the 2 MB of a retail console); -7 is
resource 201 of func_80025208
================
*/
void *func_80025440( s32 id )
{
    void *buf;

    // BUG: buf is returned uninitialised for -12, -9 and any other id, as retail
    switch ( id ) {
    case -1:
        buf = (void *)0x80500000;
        break;
    case -15:
        buf = (void *)0x80510E00;
        break;
    case -2:
        buf = (void *)0x8050B000;
        break;
    case -3:
        buf = (void *)0x80512000;
        break;
    case -13:
        buf = (void *)0x8051A000;
        break;
    case -14:
        buf = (void *)0x8051C000;
        break;
    case -4:
        buf = (void *)0x80520000;
        break;
    case -5:
        buf = (void *)0x80535000;
        break;
    case -6:
        buf = (void *)0x80580000;
        break;
    case -7:
        buf = func_80025208( 201 );
        break;
    case -8:
        buf = (void *)0x80680000;
        break;
    case -10:
        buf = (void *)0x80690000;
        break;
    case -11:
        buf = (void *)0x80770000;
        break;
    }
    return buf;
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80025504);

/*
================
func_80025584

Stops the controllers, through libetc or the BIOS by D_800D2C4F
================
*/
void func_80025584( void )
{
    if ( D_800D2C4F ) {
        PadStop();
    } else {
        StopPAD();
    }
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800255C0);

/*
================
func_800256DC

The bits of b that are clear in a
================
*/
s32 func_800256DC( s32 a, s32 b )
{
    return ~a & b;
}

/*
================
func_800256E8

The buttons pressed in cur and not in prev; while D_800D2C50 bit 27 is set, the D_800C76F4
entries held in both repeat: after 12 frames, then every frame (by the frame step). Entry 0 and
1 do not repeat while one of entries 4-11 shares their mask 1 or 2
================
*/
s32 func_800256E8( s32 cur, s32 prev )
{
    s32 pressed;
    s32 delay;
    s32 rate;
    s32 shared;
    s32 i;
    s32 j;
    s32 mask;

    pressed = ( prev ^ cur ) & cur;
    if ( !( D_800D2C50 & 0x8000000 ) ) {
        return pressed;
    }
    delay = 12 / D_800D300C;
    rate = 1 / D_800D300C;
    for ( i = 0; i < 6; i++ ) {
        shared = 0;
        if ( D_800C76F4[i] == 0 ) {
            for ( j = 4; j < 12; j++ ) {
                if ( D_800C7654[j][0] == 1 || D_800C7654[j][1] == 1 ) {
                    shared = 1;
                    break;
                }
            }
        }
        if ( D_800C76F4[i] == 1 ) {
            for ( j = 4; j < 12; j++ ) {
                if ( D_800C7654[j][0] == 2 || D_800C7654[j][1] == 2 ) {
                    shared = 1;
                    break;
                }
            }
        }
        if ( shared ) {
            continue;
        }
        mask = D_800C7654[D_800C76F4[i]][0];
        if ( ( ( cur & mask ) || ( cur & D_800C7654[D_800C76F4[i]][1] ) )
             && !( pressed & mask ) && !( pressed & D_800C7654[D_800C76F4[i]][1] ) ) {
            if ( D_800C7700[i] >= delay ) {
                pressed |= mask;
                D_800C7700[i] = delay - rate;
            } else {
                D_800C7700[i]++;
            }
        } else {
            D_800C7700[i] = 0;
        }
    }
    return pressed;
}

/*
================
func_800258EC
================
*/
s32 func_800258EC( u32 pressed )
{
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800258F4);
#ifdef NON_MATCHING
// NON_MATCHING: exact (all 0xC2C bytes) with a prototype for the battle overlay's
// func_801B583C, s32 ( void ) (btl_local.h request)
/*
================
func_800258F4

Reads the controllers once a frame: the battle overlay's reader (func_801B583C) in battle modes
1 and 9, else PadRead, or the two ports' buffers (a pad, or a mouse whose buttons count as the
D_800C7654 actions 18, 19); then the pressed and held buttons (func_800256E8, func_800256DC),
and the game's action bits D_800D2EF0 by the masks of D_800C7654. Holding the reset buttons
sets D_800D2EF0 to -1
================
*/
void func_800258F4( void )
{
    s32 done;
    s32 i;

    // RULE-EXCEPTION: R30, retail keeps the game mode in the port index's register (a mode local
    // of its own moves 21 words)
    i = D_801136AC[D_800D2C84];
    D_800D2EF0 = 0;
    if ( ( D_800D2C50 & 0x20000000 ) && ( i == 1 || i == 9 ) ) {
        done = func_801B583C();
    } else {
        done = 0;
    }
    if ( done == 0 ) {
        if ( D_800D2C4F != 0 ) {
            D_800D3018 = PadRead( 1 );
        } else {
            D_800D3018 = 0;
            for ( i = 0; i < 2; i++ ) {
                if ( D_8012D228.unk_1B[i][0] != 0 ) {
                    continue;
                }
                if ( D_8012D228.unk_1B[i][1] == 0x41 ) {
                    D_800D3018 |= ~( D_8012D228.unk_1B[i][2] << 8 | 0xFFFF0000 | D_8012D228.unk_1B[i][3] );
                }
                if ( D_8012D228.unk_1B[i][1] == 0x12 ) {
                    if ( PAD_IN( D_8012D228.unk_8, 16 ) ) {
                        D_800D3018 |= D_800C7654[18][0];
                    }
                    if ( PAD_IN( D_8012D228.unk_8, 17 ) ) {
                        D_800D3018 |= D_800C7654[19][0];
                    }
                }
            }
        }
    }
    D_800D2FF4 = func_800256E8( D_800D3018, D_800D2FC8 );
    D_800D2FEC = func_800256DC( D_800D3018, D_800D2FC8 );
    D_800D2FC8 = D_800D3018;
    D_800D2F64 = func_800258EC( D_800D2FF4 );
    if ( D_800D2F64 != 0 ) {
        D_800D2F68 = D_800D2F64;
    }
    D_800D2F68 &= D_800D3018;
    if ( ( D_800D2EDA & 4 ) && D_800D2FF4 != 0 ) {
        D_800D2EDA &= ~6;
    }
    if ( PAD_IN( D_800D2FF4, 12 ) ) {
        D_800D2EF0 |= 0x4000;
    }
    if ( PAD_IN( D_800D2FF4, 14 ) ) {
        D_800D2EF0 |= 0x8000;
    }
    if ( PAD_IN( D_800D2FF4, 15 ) ) {
        D_800D2EF0 |= 0x10000;
    }
    if ( PAD_IN( D_800D2FF4, 13 ) ) {
        D_800D2EF0 |= 0x20000;
    }
    if ( PAD_IN( D_800D2FF4, 4 ) ) {
        D_800D2EF0 |= 0x40000;
    }
    if ( PAD_IN( D_800D2FF4, 6 ) ) {
        D_800D2EF0 |= 0x80000;
    }
    if ( PAD_IN( D_800D2FF4, 7 ) ) {
        D_800D2EF0 |= 0x100000;
    }
    if ( PAD_IN( D_800D2FF4, 5 ) ) {
        D_800D2EF0 |= 0x200000;
    }
    if ( PAD_IN( D_800D2FF4, 3 ) ) {
        D_800D2EF0 |= 0x1000000;
    }
    if ( PAD_IN( D_800D2FF4, 1 ) ) {
        D_800D2EF0 |= 0x2000000;
    }
    if ( PAD_IN( D_800D2FF4, 2 ) ) {
        D_800D2EF0 |= 0x400000;
    }
    if ( PAD_IN( D_800D2FF4, 0 ) ) {
        D_800D2EF0 |= 0x800000;
    }
    if ( PAD_IN( D_800D2FF4, 8 ) ) {
        D_800D2EF0 |= 0x4000000;
    }
    if ( PAD_IN( D_800D2FF4, 11 ) ) {
        D_800D2EF0 |= 0x8000000;
    }
    if ( PAD_IN( D_800D3018, 12 ) ) {
        D_800D2EF0 |= 0x1;
    }
    if ( PAD_IN( D_800D3018, 14 ) ) {
        D_800D2EF0 |= 0x2;
    }
    if ( PAD_IN( D_800D3018, 15 ) ) {
        D_800D2EF0 |= 0x4;
    }
    if ( PAD_IN( D_800D3018, 13 ) ) {
        D_800D2EF0 |= 0x8;
    }
    if ( PAD_IN( D_800D3018, 4 ) ) {
        D_800D2EF0 |= 0x10;
    }
    if ( PAD_IN( D_800D3018, 6 ) ) {
        D_800D2EF0 |= 0x20;
    }
    if ( PAD_IN( D_800D3018, 7 ) ) {
        D_800D2EF0 |= 0x40;
    }
    if ( PAD_IN( D_800D3018, 5 ) ) {
        D_800D2EF0 |= 0x80;
    }
    if ( PAD_IN( D_800D3018, 3 ) ) {
        D_800D2EF0 |= 0x400;
    }
    if ( PAD_IN( D_800D3018, 1 ) ) {
        D_800D2EF0 |= 0x800;
    }
    if ( PAD_IN( D_800D3018, 2 ) ) {
        D_800D2EF0 |= 0x100;
    }
    if ( PAD_IN( D_800D3018, 0 ) ) {
        D_800D2EF0 |= 0x200;
    }
    if ( PAD_IN( D_800D3018, 8 ) ) {
        D_800D2EF0 |= 0x1000;
    }
    if ( PAD_IN( D_800D3018, 11 ) ) {
        D_800D2EF0 |= 0x2000;
    }
    if ( PAD_IN( D_800D2FF4, 9 ) ) {
        D_800D2EF0 |= 0x20000000;
    }
    if ( PAD_IN( D_800D3018, 9 ) ) {
        D_800D2EF0 |= 0x10000000;
    }
    if ( D_800D2C86 & 2 ) {
        if ( ( D_800D3018 & 0x900 ) == 0x900 ) {
            i = D_801136AC[D_800D2C84];
            if ( i != 1 && i != 9 ) {
                D_800D2EF0 = -1;
            }
        }
    } else {
        if ( !( D_800D2FF4 & 0x800 ) && ( D_800D3018 & 0x90F ) == 0x90F ) {
            D_800D25E0[0]++;
        } else {
            D_800D25E0[0] = 0;
        }
        if ( D_800D25E0[0] >= 30 ) {
            i = D_801136AC[D_800D2C84];
            if ( i == 1 || i == 9 ) {
                D_800D25E0[0] = 0;
            } else {
                D_800D2EF0 = -1;
            }
        }
    }
    D_800D2F30 = D_800D2EF0;
}
#endif

/*
================
func_80026520
================
*/
s32 func_80026520( void )
{
    return D_800D2EF0;
}

/*
================
func_8002652C
================
*/
s32 func_8002652C( void )
{
    return D_800D2F30;
}

/*
================
func_80026538

Adds the mouse cursor of frame buffer i to ot, while a mouse is read (D_8012D228.unk_1A bits
0-1) and the cursor is not hidden (bit 7), outside D_800D2C50 bit 1 unless bit 29 or 30 is set
================
*/
void func_80026538( u_long *ot, s32 i )
{
    unk8010E7C0_t   *cur;

    cur = &D_8010E7C0[i];
    if ( !( D_8012D228.unk_1A & 3 ) || ( D_8012D228.unk_1A & 0x80 ) ) {
        return;
    }
    if ( D_800D2C50 & 2 ) {
        if ( !( D_800D2C50 & 0x60000000 ) ) {
            return;
        }
    }
    SetSprt( &cur->unk_0 );
    SetSemiTrans( &cur->unk_0, 0 );
    SetShadeTex( &cur->unk_0, 1 );
    cur->unk_0.clut = GetClut( 0x3D0, 0x101 );
    // the low half of the mouse position: retail adds 0xFFFB, not -5
    setXY0( &cur->unk_0, (u16)D_8012D228.unk_0 - 5 + D_80134268.unk_8,
            D_8012D228.unk_4 + D_80134268.unk_A );
    setWH( &cur->unk_0, 16, 16 );
    setUV0( &cur->unk_0, 0x28, 0x18 );
    AddPrim( ot, &cur->unk_0 );
    AddPrim( ot, &cur->unk_190 );
    AddPrim( ot, &cur->unk_19C );
}

/*
================
func_80026674

Resets the view: no turn, translation (0, 0, 0x200), scale 1.0; then, unless D_800D2C50 bit 30
is set, takes D_800D2D9C/D_800D2D9E while D_800D2FB4 bit 7 is set, and flags every D_80120280
record (bits 0-1)
================
*/
void func_80026674( unk8012CD38_t *view )
{
    unk80120280_t   *rec;
    s32             i;

    rec = D_80120280;
    view->unk_C.vz = 0x200;
    view->unk_1C.vx = 0x1000;
    view->unk_1C.vy = 0x1000;
    view->unk_1C.vz = 0x1000;
    view->unk_4.vx = view->unk_4.vy = view->unk_4.vz = 0;
    view->unk_C.vx = view->unk_C.vy = 0;
    if ( D_800D2C50 & 0x40000000 ) {
        return;
    }
    if ( D_800D2FB4 & 0x80 ) {
        view->unk_4.vx = D_800D2D9C[0] / 2;
        view->unk_C.vz = D_800D2D9C[1] / 2 + 184;
    }
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        rec->unk_0 |= 0x3;
        rec->unk_38->unk_0 = 1;
    }
}

/*
================
func_80026770

Turns the view: adds to its rotation
================
*/
void func_80026770( unk8012CD38_t *view, s32 x, s32 y, s32 z )
{
    view->unk_4.vx += x;
    view->unk_4.vy += y;
    view->unk_4.vz += z;
}

/*
================
func_80026798

Resets the view's rotation (see func_800267E4)
================
*/
void func_80026798( unk8012CD38_t *view )
{
    view->unk_4.vx = view->unk_4.vy = view->unk_4.vz = 0;
}

/*
================
func_800267A8

Moves the view: adds to its translation
================
*/
void func_800267A8( unk8012CD38_t *view, s32 x, s32 y, s32 z )
{
    view->unk_C.vx += x;
    view->unk_C.vy += y;
    view->unk_C.vz += z;
}

/*
================
func_800267D0

Resets the view's translation (see func_800267E4)
================
*/
void func_800267D0( unk8012CD38_t *view )
{
    view->unk_C.vx = view->unk_C.vy = 0;
    view->unk_C.vz = 0x200;
}

/*
================
func_800267E4

Returns 1 when the view is turned or moved from its reset state (func_80026798, func_800267D0)
================
*/
s32 func_800267E4( unk8012CD38_t *view )
{
    s32 ret = 0;

    if ( ( view->unk_4.vx | view->unk_4.vy | view->unk_4.vz | view->unk_C.vx | view->unk_C.vy )
         || view->unk_C.vz != 0x200 ) {
        ret = 1;
    }
    return ret;
}

/*
================
func_80026838

Low nibble of flags: sets bit 30 of the D_80120280 records, else clears it; high nibble: the
same for bit 8 of D_800D2C50
================
*/
void func_80026838( s32 flags )
{
    unk80120280_t   *rec;
    s32             i;
    s32             lo;
    s32             hi;

    lo = flags & 0xF;
    hi = flags & 0xF0;
    rec = D_80120280;
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        if ( lo ) {
            rec->unk_0 |= 0x40000000;
        } else {
            rec->unk_0 &= ~0x40000000;
        }
    }
    if ( hi ) {
        D_800D2C50 |= 0x100;
    } else {
        D_800D2C50 &= ~0x100;
    }
}

/*
================
func_800268DC

Sets the colour func_80022948 is given and keeps it; r < 0 sets the kept colour again
================
*/
void func_800268DC( s32 r, s32 g, s32 b )
{
    if ( r < 0 ) {
        func_80022948( D_800D2F70, D_800D2F50, D_800D2F40 );
    } else {
        func_80022948( D_800D2F70 = r, D_800D2F50 = g, D_800D2F40 = b );
    }
}

/*
================
func_80026938
================
*/
void func_80026938( void )
{
    unk8012D288_t   *rec;
    s32             i;

    for ( i = 0; i < 2; i++ ) {
        rec = &D_8012D288[i];
        if ( i != 0 ) {
            rec->unk_8 = 212;
        } else {
            rec->unk_8 = 8;
        }
        rec->unk_A = 16;
    }
}

/*
================
func_80026980

Ors flags into every D_80120280 record whose bit 31 is set and sets the word its unk_38 points
at; a record with bit 16 or 17 set also gets func_8002A488
================
*/
void func_80026980( s32 flags )
{
    unk80120280_t   *rec;
    s32             i;

    rec = D_80120280;
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        if ( rec->unk_0 & 0x80000000 ) {
            rec->unk_0 |= flags;
            rec->unk_38->unk_0 = 1;
            if ( rec->unk_0 & 0x30000 ) {
                func_8002A488( rec );
            }
        }
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: same CFG, calls and frame size class; loop wall. GCC strength-reduces the
// rectangle's fields into a second pointer rec + 0xC (two induction registers) where retail walks
// rec alone and keeps bounds in $s0; index loop, do/while and local copies of unk_A/unk_C tried.
/*
================
func_80026A40

Returns 1 + the index of the first of the 64 D_8012D108.unk_2C rectangles that holds (x, z) in
its first or (unk_8 bits 4-7) second tile rectangle, or 0; bounds, if not NULL, gets the first
rectangle of the last one tested, in 16ths of a tile
================
*/
s32 func_80026A40( s32 x, s32 z, s16 *bounds )
{
    unk8012D134_t   *rec;
    s32             found;
    s32             i;
    s32             tx0;
    s32             tz0;
    s32             tx1;
    s32             tz1;
    s32             x0;
    s32             z0;
    s32             x1;
    s32             z1;
    s32             w;
    s32             h;
    s32             ax;
    s32             az;

    found = 0;
    rec = D_8012D108.unk_2C;
    for ( i = 0; i < 64 && !found; i++, rec++ ) {
        tx0 = rec->unk_0;
        tz0 = rec->unk_2;
        tx1 = rec->unk_4;
        tz1 = rec->unk_6;
        x0 = tx0 * 16;
        z0 = tz0 * 16;
        if ( tx1 & 0xF000 ) {
            x1 = ( ( tx1 & 0xFFF ) + tx0 ) * 16;
        } else {
            x1 = tx1 * 16;
        }
        if ( tz1 & 0xF000 ) {
            z1 = ( ( tz1 & 0xFFF ) + tz0 ) * 16;
        } else {
            z1 = tz1 * 16;
        }
        if ( x >= x0 && x < x1 && z >= z0 && z < z1 ) {
            found = i + 1;
        } else if ( rec->unk_8 & 0xF0 ) {
            ax = rec->unk_A * 16;
            az = rec->unk_C * 16;
            if ( tx1 & 0xF000 ) {
                w = tx1 & 0xFFF;
            } else {
                w = tx1 - tx0;
            }
            if ( tz1 & 0xF000 ) {
                h = tz1 & 0xFFF;
            } else {
                h = tz1 - tz0;
            }
            if ( x >= ax && x < ( w + rec->unk_A ) * 16 && z >= az && z < ( h + rec->unk_C ) * 16 ) {
                found = i + 1;
            }
        }
    }
    if ( bounds != NULL ) {
        bounds[0] = x0;
        bounds[1] = z0;
        bounds[2] = x1;
        bounds[3] = z1;
    }
    return found;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80026A40);
#endif

/*
================
func_80026B9C

Finds the D_8012D108.unk_2C rectangle at (x, z) (func_80026A40) and keeps its bounds in
D_800D2E88, widened to at least D_800D3064 x D_800D3066; sets up its unk_8 nibbles
(func_8002FB14, D_800D3014) and returns its index (-1 for none, which still reads record -1)
================
*/
s32 func_80026B9C( s32 x, s32 z )
{
    s32 found;
    s32 i;

    found = func_80026A40( x, z, D_800D2E88 );
    if ( found ) {
        if ( D_800D2E88[2] < D_800D2E88[0] + D_800D3064 ) {
            D_800D2E88[2] = D_800D2E88[0] + D_800D3064;
        }
        if ( D_800D2E88[3] < D_800D2E88[1] + D_800D3066 ) {
            D_800D2E88[3] = D_800D2E88[1] + D_800D3066;
        }
    }
    i = found - 1;
    func_8002FB14( ( Fld_GetRect( i )->unk_8 >> 8 ) & 0xF );
    D_800D3014 = Fld_GetRect( i )->unk_8 >> 12;
    if ( D_800D3014 == 0 ) {
        D_800D3014 = 15;
    }
    return i;
}

/*
================
func_80026CBC

Sets up layer record rec from rectangle i of D_8012D108.unk_2C: the layer's nibble of unk_8
(none: only the 0x30000 flags stay), the offset of the second part for layer 1, the colour
(func_800268DC) and the colour fade of rectangle D_800D2FC0
================
*/
void func_80026CBC( unk80120280_t *rec, s32 layer, s32 i )
{
    unk8012D134_t   *cur;
    u16             c;

    if ( ( Fld_GetRect( i )->unk_8 >> ( layer * 4 ) ) & 0xF ) {
        rec->unk_0 = 0xC000003F;
        rec->unk_44 = ( ( Fld_GetRect( i )->unk_8 >> ( layer * 4 ) ) & 0xF ) - 1;
        rec->unk_38->unk_0 = 1;
    } else {
        rec->unk_44 = 1;
        rec->unk_0 &= 0x30000;
        rec->unk_38->unk_0 = 1;
        if ( rec->unk_0 & 0x30000 ) {
            rec->unk_0 |= 0xC0000000;
        } else {
            rec->unk_0 &= 0x3FFFFFFF;
        }
    }
    if ( layer ) {
        rec->unk_40 = ( Fld_GetRect( i )->unk_A - Fld_GetRect( i )->unk_0 ) * 16;
        rec->unk_42 = ( Fld_GetRect( i )->unk_C - Fld_GetRect( i )->unk_2 ) * 16;
    } else {
        rec->unk_40 = 0;
        rec->unk_42 = 0;
    }
    c = Fld_GetRect( i )->unk_14;
    func_800268DC( ( c >> 7 ) & 0xF8, ( c >> 2 ) & 0xF8, ( c & 0x1F ) << 3 );
    D_8011FB28.unk_0 = 0;
    D_8011FB28.unk_2 = 0;
    D_8011FB28.unk_4 = 0;
    cur = Fld_GetRect( D_800D2FC0 );
    D_8011FB28.unk_6 = D_8011FB28.unk_8 = cur->unk_16;
    D_8011FB28.unk_A = D_8011FB28.unk_C = cur->unk_17;
    D_8011FB28.unk_E = D_8011FB28.unk_10 = cur->unk_18;
    if ( !D_800D2FB4 ) {
        func_800654CC();
        func_800654E0();
    }
}

/*
================
func_80026EF0

Places layer record rec over the view's place (D_80133DD8.unk_408) from rectangle D_800D2FC0:
its scroll shift unk_4F (the other layers scroll by it against the rectangle's bounds
D_800D2E88) and the start tiles unk_52/unk_54 of its parts
================
*/
void func_80026EF0( unk80120280_t *rec )
{
    s32 shift;
    s32 dx;
    s32 dy;
    u8  n;
    s16 tx;
    s16 tz;

    rec->unk_4F = Fld_GetRect( D_800D2FC0 )->unk_E;
    rec->unk_50 = Fld_GetRect( D_800D2FC0 )->unk_F;
    rec->unk_5A = Fld_GetRect( D_800D2FC0 )->unk_10;
    rec->unk_5C = Fld_GetRect( D_800D2FC0 )->unk_11;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            rec->unk_C = ( D_80133DD8.unk_408->unk_0.unk_4 - D_800D3064 / 2 ) & 0xFFF;
            rec->unk_10 = ( D_80133DD8.unk_408->unk_0.unk_8 - D_800D3066 / 2 - 80 ) & 0xFFF;
        } else {
            rec->unk_C = ( D_80133DD8.unk_408->unk_0.unk_4 - D_800D3064 / 2 ) & 0xFFF;
            rec->unk_10 = ( D_80133DD8.unk_408->unk_0.unk_8 - D_800D3066 / 2 - 16 ) & 0xFFF;
        }
    } else {
        rec->unk_C = D_80133DD8.unk_408->unk_0.unk_4 - D_800D3064 / 2;
        rec->unk_10 = D_80133DD8.unk_408->unk_0.unk_8 - D_800D3066 / 2 - 16;
        if ( rec != D_80133DD8.unk_410->unk_24 ) {
            shift = rec->unk_4F >= 0 ? rec->unk_4F : -rec->unk_4F;
            if ( rec->unk_4F >= 0 ) {
                dx = rec->unk_C < D_800D2E88[0] ? 0 : ( rec->unk_C - D_800D2E88[0] ) << shift;
                dy = rec->unk_10 < D_800D2E88[1] ? 0 : ( rec->unk_10 - D_800D2E88[1] ) << shift;
            } else {
                dx = rec->unk_C < D_800D2E88[0] ? 0 : ( rec->unk_C - D_800D2E88[0] ) >> shift;
                dy = rec->unk_10 < D_800D2E88[1] ? 0 : ( rec->unk_10 - D_800D2E88[1] ) >> shift;
            }
            rec->unk_C = D_800D2E88[0] + dx;
            rec->unk_10 = D_800D2E88[1] + dy;
        }
    }
    n = Fld_GetRect( D_800D2FC0 )->unk_12;
    if ( n ) {
        tx = n + ( D_800D2E88[0] + rec->unk_40 ) / 16;
    } else {
        tx = 0;
    }
    rec->unk_52 = tx;
    n = Fld_GetRect( D_800D2FC0 )->unk_13;
    tz = 0;
    if ( n ) {
        tz = n + ( D_800D2E88[1] + rec->unk_42 ) / 16;
    }
    rec->unk_54 = tz;
    rec->unk_56 = 0;
    rec->unk_58 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800272C4);
#ifdef NON_MATCHING
// NON_MATCHING: exact (all 0x390 bytes) once it has unk80120280Ref_t at its full size, 0xB08 bytes (D_801136C0 holds one per
// layer: SVECTOR unk_4[352], then 4 more bytes; game_state.h request)
/*
================
func_800272C4

Sets up both layers of D_80120280: their grid points (D_801136C0) and screen points
(D_800E05F0), the start offsets and counts of their primitive pools, and the textured quads of
the three pools per frame buffer (the second semi-transparent)
================
*/
void func_800272C4( void )
{
    s32 i;
    unk80120280_t *rec;
    POLY_FT4 *prim;
    u8 *flag;
    s32 buf;
    s32 j;

    for ( i = 0, rec = D_80120280; i < 2; i++, rec++ ) {
        rec->unk_0 |= 0x3F;
        rec->unk_38 = &D_801136C0[i];
        rec->unk_3C = D_800E05F0[i];
        rec->unk_38->unk_0 = 1;
        D_8012D800[i][0] = D_8012D800[i][1] = 0;
        D_8012D848[i][0] = D_8012D848[i][1] = 0;
        D_8012DB00[i][0] = D_8012DB00[i][1] = 0;
        D_8012D780[i][0] = D_8012D780[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = D_800EB9D8[buf][i];
            flag = D_80104F70[buf][i];
            for ( j = 0; j < 315; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 0 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
        D_8012D790[i][0] = D_8012D790[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = D_800F7F28[buf][i];
            flag = D_8010E1B8[buf][i];
            for ( j = 0; j < 315; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 1 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
        D_8012DAA8[i][0] = D_8012DAA8[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = D_80106538[buf][i];
            flag = D_8010EB20[buf][i];
            for ( j = 0; j < 196; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 0 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
    }
}
#endif

/*
================
func_80027654

Sets up the D_80120280 records (one while D_800D2FB4 is set, else two) on the view D_8012CD38
and resources -7, 202 and 203
================
*/
void func_80027654( void )
{
    unk80120280_t   *rec;
    u16             *res7;
    u16             *res202;
    void            *res203;
    s32             i;

    res7 = func_80025208( -7 );
    res202 = func_80025208( 202 );
    res203 = func_80025208( 203 );
    D_800D2D14 = D_800D2FB4 ? 1 : 2;
    rec = D_80120280;
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        rec->unk_4 = &D_8012CD38;
        func_80026674( &D_8012CD38 );
        rec->unk_1C = res202[0];
        rec->unk_20 = res7 + 2;
        rec->unk_24 = (unkTile_t *)( res202 + 2 );
        rec->unk_28 = res203;
        rec->unk_8 = res7[0];
        rec->unk_A = res7[1];
    }
}

/*
================
func_8002775C

Resets the view's motion and shake and sets up the map's layers: each of the D_800D2D14 records
of D_80120280 is cleared and filled for the rectangle the party leader stands in, with the two
windows of D_8012D288 (their outlines and fills) and the quads of its D_80104748 record; the
records past D_800D2D14 are cleared
================
*/
void func_8002775C( void )
{
    unk80120280_t   *rec;
    unk8012D288_t   *win;
    lineF5_t        *line;
    POLY_F4         *poly;
    s32             i;
    s32             j;
    s32             k;

    rec = D_80120280;
    D_80120240.unk_1C.half.unk_0 = D_80120240.unk_1C.half.unk_2 = 0;
    D_80120240.unk_20.half.unk_0 = D_80120240.unk_20.half.unk_2 = 0;
    D_80120240.unk_0.vx = D_80120240.unk_0.vy = D_80120240.unk_0.vz = 0;
    D_80120240.unk_10.vx = D_80120240.unk_10.vy = D_80120240.unk_10.vz = 0;
    D_800D2638 = 0;
    D_800D2634 = D_800D2630 = -1;
    D_800D2FC0 = func_80026B9C( D_80133DD8.unk_408->unk_0.unk_4, D_80133DD8.unk_408->unk_0.unk_8 );
    func_800272C4();
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        rec->unk_0 = 0;
        func_80026CBC( rec, i, D_800D2FC0 );
        func_80026EF0( rec );
        for ( j = 0; j < 2; j++ ) {
            win = &D_8012D288[j];
            if ( j != 0 ) {
                win->unk_0 = 0x19;
            } else {
                win->unk_0 = 0x2E;
            }
            if ( j != 0 ) {
                win->unk_2 = 0x2B;
            } else {
                win->unk_2 = 0x17;
            }
            win->unk_4 = 6;
            win->unk_6 = 4;
            for ( k = 0; k < 2; k++ ) {
                line = &D_8012D670[j][k];
                line->tag = 0x07000000;
                line->code = 0x48;
                line->unk_1C = 0x50005000;
                setRGB0( line, 0x80, 0x80, 0x80 );
            }
            for ( k = 0; k < 2; k++ ) {
                poly = &D_8011FB40[j][k];
                SetPolyF4( poly );
                SetSemiTrans( poly, 0 );
                SetShadeTex( poly, 0 );
                setRGB0( poly, 0x40, 0x40, 0x40 );
            }
        }
        rec->unk_34 = &D_80104748[i];
        rec->unk_34->unk_2 = 5;
        rec->unk_34->unk_0 = 4;
        for ( j = 0; j < 4; j++ ) {
            for ( k = 0; k < 2; k++ ) {
                poly = &rec->unk_34->unk_4[j].unk_0[k];
                SetPolyF4( poly );
                SetSemiTrans( poly, 0 );
                SetShadeTex( poly, 0 );
            }
        }
    }
    // BUG: rec is not advanced here, so this clears one record (R36)
    for ( ; i < 2; i++ ) {
        rec->unk_0 = 0;
    }
    func_8002A6F4();
}

/*
================
func_80027A94

Lays the four bars of rec's frame (its D_80104748 record) around the rectangle -x..x, -y..y:
the top and bottom ones 32 thick, the left and right ones 4 wide
================
*/
void func_80027A94( unk80120280_t *rec, s32 x, s32 y )
{
    SVECTOR *v;

    v = rec->unk_34->unk_4[0].unk_30;
    v[0].vx = -x - 32;
    v[1].vx = x + 32;
    v[2].vx = -x - 32;
    v[3].vx = x + 32;
    v[0].vy = -y - 32;
    v[1].vy = -y - 32;
    v[2].vy = -y + 1;
    v[3].vy = -y + 1;
    v = rec->unk_34->unk_4[1].unk_30;
    v[0].vy = y - 1;
    v[1].vy = y - 1;
    v[0].vx = -x - 32;
    v[1].vx = x + 32;
    v[2].vx = -x - 32;
    v[3].vx = x + 32;
    v[2].vy = y + 32;
    v[3].vy = y + 32;
    v = rec->unk_34->unk_4[2].unk_30;
    v[0].vx = -x - 32;
    v[1].vx = -x + 1;
    v[2].vx = -x - 32;
    v[3].vx = -x + 1;
    v[0].vy = -y - 4;
    v[1].vy = -y - 4;
    v[2].vy = y + 4;
    v[3].vy = y + 4;
    v = rec->unk_34->unk_4[3].unk_30;
    v[0].vx = x - 1;
    v[1].vx = x + 32;
    v[2].vx = x - 1;
    v[3].vx = x + 32;
    v[0].vy = -y - 4;
    v[1].vy = -y - 4;
    v[2].vy = y + 4;
    v[3].vy = y + 4;
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80027B58);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_800286F4);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_80029854);

#ifdef NON_MATCHING
// NON_MATCHING: exact (all 0x39C bytes) with the game_state.h members it uses (unk_18, unk_1A,
// unk_3C and unk80120280Ref_t.unk_4). Open: retail copies pos into a vertex as one word (lw/sw);
// a DVECTOR assignment gives lwl/lwr, so this draft keeps a u_long cast pun (R4, a deferred
// decision like 7762C's CVECTOR word compare)
/*
================
func_8002A0EC

Projects the layer grid of a D_80120280 record (D_800D2C70 columns by D_800D2C78 rows, 16 apart,
centred on D_800D3064 x D_800D3066 and moved by unk_18/unk_1A) into the screen points at unk_3C,
once after its unk_38 word was set. With D_800D2FB4 bit 7 the rows follow a sine wave
================
*/
void func_8002A0EC( unk80120280_t *rec, s32 i )
{
    DVECTOR pos;
    SVECTOR *v;
    DVECTOR *sxy;
    u32     i;
    u32     j;
    s32     w;
    u32     h;
    s16     x0;

    if ( !rec->unk_38->unk_0 ) {
        return;
    }
    rec->unk_38->unk_0 = 0;
    sxy = rec->unk_3C;
    v = rec->unk_38->unk_4;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            w = D_800D2C70;
            h = D_800D2C78 + 1;
            x0 = -D_800D3064 / 2 - rec->unk_18;
            pos.vx = x0;
            for ( i = 0; i < h; i++ ) {
                pos.vy = -rsin( 0x400 - ( ( i * 16 - rec->unk_1A ) * ( 0x400 / D_800D3058 ) >> 4 ) )
                         * D_800D3066 / 4096 + D_800D3066 / 2 - 24;
                pos.vx = x0;
                for ( j = 0; j < w; j++, v++, sxy++ ) {
                    *(u_long *)v = *(u_long *)&pos;
                    gte_ldv0( v );
                    gte_rtps();
                    pos.vx += 16;
                    gte_stsxy( sxy );
                }
            }
        } else {
            w = D_800D2C70;
            h = D_800D2C78 + 1;
            pos.vy = -D_800D3066 / 2 - rec->unk_1A;
            x0 = -D_800D3064 / 2 - rec->unk_18;
            pos.vx = x0;
            for ( i = 0; i < h; i++ ) {
                pos.vx = x0;
                for ( j = 0; j < w; j++, v++, sxy++ ) {
                    *(u_long *)v = *(u_long *)&pos;
                    gte_ldv0( v );
                    gte_rtps();
                    pos.vx += 16;
                    gte_stsxy( sxy );
                }
                pos.vy += 16;
            }
        }
    } else if ( !( rec->unk_0 & 0x30000 ) ) {
        w = D_800D2C70;
        h = D_800D2C78;
        pos.vy = -D_800D3066 / 2 - rec->unk_1A;
        x0 = -D_800D3064 / 2 - rec->unk_18;
        pos.vx = x0;
        for ( i = 0; i < h; i++ ) {
            pos.vx = x0;
            for ( j = 0; j < w; j++, v++, sxy++ ) {
                *(u_long *)v = *(u_long *)&pos;
                gte_ldv0( v );
                gte_rtps();
                pos.vx += 16;
                gte_stsxy( sxy );
            }
            pos.vy += 16;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002A0EC);
#endif

/*
================
func_8002A488
================
*/
void func_8002A488( unk80120280_t *rec )
{
    rec->unk_0 |= 0xC000;
}

/*
================
func_8002A49C

Places the grid points of layer rec (frame buffer buf) under the D_8012D288 windows its flags 0x10000 and
0x20000 show, and draws them (func_80027B58); flags 0xC0000000 then say whether any was. Does
nothing while the geometry offset is held (D_800D2C50 bit 29 with D_801136AC 13)
================
*/
void func_8002A49C( unk80120280_t *rec, s32 buf )
{
    unk8012D288_t *win;
    DVECTOR *pt;
    u32 w;
    u32 h;
    u32 row;
    u32 col;
    s32 x;
    s32 y;
    s32 n;

    D_8012D750[1][buf] = 0;
    D_8012D780[1][buf] = 0;
    D_8012DAA8[1][buf] = 0;
    D_8012D790[1][buf] = 0;
    n = 0;
    if ( ( D_800D2C50 & 0x20000000 ) && D_801136AC[D_800D2C84] == 13 ) {
        return;
    }
    if ( rec->unk_0 & 0x10000 ) {
        win = &D_8012D288[0];
        w = win->unk_4 + 1;
        h = win->unk_6 + 1;
        y = D_80134268.unk_A + win->unk_A;
        for ( row = 0; row < h; y += 16, row++ ) {
            pt = &rec->unk_3C[row * 22];
            x = D_80134268.unk_8 + win->unk_8;
            for ( col = 0; col < w; col++, pt++ ) {
                pt->vx = x;
                x += 16;
                pt->vy = y;
            }
        }
        func_80027B58( rec, buf, 1 );
        n++;
        func_80022BB8();
    }
    if ( rec->unk_0 & 0x20000 ) {
        win = &D_8012D288[1];
        w = win->unk_4 + 1;
        h = win->unk_6 + 1;
        y = D_80134268.unk_A + win->unk_A;
        for ( row = 0; row < h; y += 16, row++ ) {
            pt = &rec->unk_3C[row * 22] + 11;
            x = D_80134268.unk_8 + win->unk_8;
            for ( col = 0; col < w; col++, pt++ ) {
                pt->vx = x;
                x += 16;
                pt->vy = y;
            }
        }
        func_80027B58( rec, buf, 2 );
        n++;
        func_80022BB8();
    }
    if ( n != 0 ) {
        rec->unk_0 |= 0xC0000000;
    } else {
        rec->unk_0 &= ~0xC0000000;
    }
}

/*
================
func_8002A6F4

Places the outline and the box of both D_8012D288 windows (sizes in 16-pixel units), moved by
the screen offset of the settings, in both frame buffers
================
*/
void func_8002A6F4( void )
{
    unk8012D288_t   *win;
    lineF5_t        *line;
    POLY_F4         *box;
    s32             buf;
    s32             i;

    for ( buf = 0; buf < 2; buf++ ) {
        for ( i = 0; i < 2; i++ ) {
            win = &D_8012D288[i];
            line = &D_8012D670[i][buf];
            box = &D_8011FB40[i][buf];
            line->x0 = line->x3 = line->x4 = win->unk_8 + D_80134268.unk_8;
            line->x1 = line->x2 = win->unk_8 + D_80134268.unk_8 + win->unk_4 * 16;
            line->y0 = line->y1 = line->y4 = win->unk_A + D_80134268.unk_A;
            line->y2 = line->y3 = win->unk_A + D_80134268.unk_A + win->unk_6 * 16;
            box->x0 = box->x2 = win->unk_8 + D_80134268.unk_8;
            box->x1 = box->x3 = win->unk_8 + D_80134268.unk_8 + win->unk_4 * 16;
            box->y0 = box->y1 = win->unk_A + D_80134268.unk_A;
            box->y2 = box->y3 = win->unk_A + D_80134268.unk_A + win->unk_6 * 16;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002A83C);
#ifdef NON_MATCHING
// NON_MATCHING: exact (all 0x4EC bytes) once it has unk80120280_t's s16 unk_14, unk_16 (now u8 unk_14[4]) and u8 unk_1E (now
// u8 unk_1E[2]) (game_state.h request), and func_8004CEF8's prototype (33EE8.h request)
/*
================
func_8002A83C

On the scratchpad stack: fades each layer of D_80120280 in or out (unk_1E, by flag 0x20000000),
places its scroll (unk_14..unk_1A) and, when the view has moved (func_800267E4, flags 0x40) or
a redraw is due for this frame buffer, draws it (func_80029854, func_800286F4 or func_80027B58)
and keeps its counts; then the D_8012D288 windows of layer 1 (func_8002A49C). Returns arg0
================
*/
s32 func_8002A83C( s32 arg0 )
{
    unk80120280_t *rec;
    s32 buf;
    s32 i;
    s32 x;
    s32 y;

    if ( !( D_800D2C50 & 0x40000000 ) ) {
        D_800D2F04 = SetSp( 0x1F8003C0 );
        buf = D_80104F08;
        if ( D_800D2638 != 0 ) {
            func_8004CEF8();
        }
        for ( rec = D_80120280, i = 0; i < D_800D2D14; i++, rec++ ) {
            if ( rec->unk_0 & 0x20000000 ) {
                if ( rec->unk_1E == 0 ) {
                    goto off;
                }
                rec->unk_1E -= 8;
            } else if ( rec->unk_1E < 0x80 ) {
                rec->unk_1E += 8;
            }
            if ( rec->unk_1E != 0 && ( rec->unk_0 & 0xC0000000 ) == 0xC0000000 ) {
                x = rec->unk_C;
                if ( x < 0 ) {
                    x = rec->unk_8 * 16 + x % ( rec->unk_8 * 16 );
                }
                y = rec->unk_10;
                if ( y < 0 ) {
                    y = rec->unk_A * 16 + y % ( rec->unk_A * 16 );
                }
                rec->unk_14 = ( x + rec->unk_40 ) >> 4;
                rec->unk_16 = ( y + rec->unk_42 ) >> 4;
                rec->unk_18 = ( rec->unk_40 + x ) & 0xF;
                rec->unk_1A = ( rec->unk_42 + y ) & 0xF;
                if ( func_800267E4( rec->unk_4 ) ) {
                    if ( !( rec->unk_0 & 0x40 ) ) {
                        rec->unk_0 |= 3;
                    }
                    D_800D2F48 = 15;
                    rec->unk_0 |= 0x40;
                } else {
                    if ( rec->unk_0 & 0x40 ) {
                        rec->unk_0 |= 3;
                    }
                    D_800D2F48 = 16;
                    rec->unk_0 &= ~0x40;
                }
                if ( rec->unk_0 & ( 0x15 << buf ) ) {
                    func_80021644( rec->unk_4 );
                    rec->unk_0 |= 0x10 << buf;
                    func_8002A0EC( rec, i );
                    if ( !( rec->unk_0 & 0x30000 ) ) {
                        D_8012D750[i][buf] = 0;
                        D_8012D780[i][buf] = 0;
                        D_8012DAA8[i][buf] = 0;
                        D_8012D790[i][buf] = 0;
                        if ( D_800D2FB4 ) {
                            func_80029854( rec, buf, i );
                        } else if ( D_800D2638 ) {
                            func_800286F4( rec, buf, i );
                        } else {
                            func_80027B58( rec, buf, i );
                        }
                        D_8012D800[i + 1][buf] = D_8012D780[i][buf];
                        D_8012DB00[i + 1][buf] = D_8012DAA8[i][buf];
                        D_8012D848[i + 1][buf] = D_8012D790[i][buf];
                    }
                }
                rec->unk_0 &= ~( 0x15 << buf );
            } else {
            off:
                D_8012D750[i][buf] = 0;
            }
            D_800E1140[i].unk_0 = D_8012D750[i][buf];
        }
        if ( D_80120280[1].unk_0 & 0xC000 ) {
            func_8002A49C( &D_80120280[1], buf );
            D_80120280[1].unk_0 &= ~( 0x4000 << buf );
        }
        if ( D_80120280[1].unk_0 & 0x30000 ) {
            D_800E1140[1].unk_0 = D_8012D750[1][buf];
        }
        SetSp( D_800D2F04 );
    }
    return arg0;
}
#endif

/*
================
func_8002AD28

Adds the outline of window i to ots[2] and its box, in the background colour of the first draw
environment, to ot (to ots[2] without one), for frame buffer buf
================
*/
void func_8002AD28( u_long *ot, u_long *ots, s32 buf, s32 i )
{
    lineF5_t    *line;
    POLY_F4     *box;

    line = &D_8012D670[i][buf];
    addPrim( &ots[2], line );
    box = &D_8011FB40[i][buf];
    setRGB0( box, D_80104D20[0].draw.r0, D_80104D20[0].draw.g0, D_80104D20[0].draw.b0 );
    if ( ot != NULL ) {
        addPrim( ot, box );
    } else {
        addPrim( &ots[2], box );
    }
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002AE34);

#ifdef NON_MATCHING
// NON_MATCHING: same calls and CFG. Retail forms &D_80120240.unk_1C first and derives the move
// and turn pointers from it (- 0x1C, - 0xC), reads x through it, and has an 8-byte larger frame
// (a dead pseudo); s16 and s32 x/y, direct members and pointer locals tried.
/*
================
func_8002B368

Steps the screen shake and moves and turns the view by D_80120240, unless D_800D2C50 has bit 2,
29 or 30 set; each change redraws (func_80026980)
================
*/
void func_8002B368( void )
{
    VECTOR          *move;
    SVECTOR         *turn;
    unk8012CD38_t   *view;
    s32             x;
    s32             y;

    view = &D_8012CD38;
    move = &D_80120240.unk_0;
    turn = &D_80120240.unk_10;
    x = D_80120240.unk_1C.half.unk_0;
    y = D_80120240.unk_20.half.unk_0;
    if ( D_800D2C50 & 0x60000004 ) {
        return;
    }
    D_80120240.unk_1C.half.unk_0 = x ? x - 1 : D_80120240.unk_1C.half.unk_2;
    D_80120240.unk_20.half.unk_0 = D_80120240.unk_20.half.unk_0 ? D_80120240.unk_20.half.unk_0 - 1
                                                                : D_80120240.unk_20.half.unk_2;
    if ( ( D_80120240.unk_1C.word == 0 && x != D_80120240.unk_1C.half.unk_0 )
         || ( D_80120240.unk_20.word == 0 && y != D_80120240.unk_20.half.unk_0 ) ) {
        func_80026980( 60 );
    }
    if ( move->vx || move->vy || move->vz ) {
        func_800267A8( view, move->vx, move->vy, move->vz );
        func_80026980( 60 );
    }
    if ( turn->vx || turn->vy || turn->vz ) {
        func_80026770( view, turn->vx, turn->vy, turn->vz );
        func_80026980( 60 );
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002B368);
#endif

/*
================
func_8002B510

Sets up the primitives of the two D_800E1140 records and the four lines at D_800D3070
================
*/
void func_8002B510( void )
{
    unk800E1140Entry_t  *entry;
    LINE_F2             *line;
    s32                 i;
    s32                 j;
    s32                 k;

    for ( i = 0; i < 2; i++ ) {
        D_8012D750[i][0] = D_8012D750[i][1] = 0;
        D_800E1140[i].unk_2 = 1;
        D_800E1140[i].unk_0 = 0;
        for ( j = 0; j < 256; j++ ) {
            entry = &D_800E1140[i].unk_4[j];
            for ( k = 0; k < 2; k++ ) {
                SetPolyFT4( &entry->unk_0[k] );
            }
        }
    }
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            line = &D_800D3070[i][j];
            setLineF2( line );
            SetShadeTex( line, 0 );
            SetSemiTrans( line, 0 );
            line->r0 = line->g0 = line->b0 = 128;
        }
    }
}

/*
================
func_8002B670
================
*/
void func_8002B670( void )
{
    s32 i;

    for ( i = 0; i < 2; i++ ) {
        D_8012D750[i][0] = D_8012D750[i][1] = 0;
    }
}

/*
================
func_8002B6A4
================
*/
void func_8002B6A4( unkActorAnim_t *rec )
{
    rec->unk_1A = -1;
    rec->unk_18 = 0;
}

/*
================
func_8002B6B4

Sets rec up from resource id: the four sections (none while arg2 < 0), flags with bit 0 cleared,
arg3 and 0x2000 set
================
*/
void func_8002B6B4( unkActorAnim_t *rec, s32 id, s32 arg2, s32 arg3, s32 flags, s32 arg5 )
{
    unkRes4_t *res;

    res = func_80025208( id );
    func_8002B6A4( rec );
    rec->unk_10 = id;
    rec->unk_14 = arg2;
    rec->unk_16 = ( flags & ~1 ) | arg3 | 0x2000;
    rec->unk_1C = arg5;
    if ( res != NULL && arg2 >= 0 ) {
        rec->unk_0 = (unkActorAnimEntry_t *)&res->unk_10[res->unk_0[0]];
        rec->unk_4 = &res->unk_10[res->unk_0[1]];
        rec->unk_8 = &res->unk_10[res->unk_0[2]];
        rec->unk_C = &res->unk_10[res->unk_0[3]];
    }
}

/*
================
func_8002B7AC
================
*/
void func_8002B7AC( void )
{
    s32 i;

    if ( !( D_800D2C50 & 0x40000000 ) ) {
        for ( i = 0; i < 2; i++ ) {
            D_800E1140[i].unk_0 = 0;
        }
    }
}

/*
================
func_8002B7E8

Places a POLY_FT4 whose corners are xy[0..3] around (x, y): through the GTE at depth z when z or
project is set (each corner becomes the translation, the point itself is fixed), else in screen
space around the screen centre and the shake. Returns the OT position: 0x1C0 minus the lower of
two edge heights
================
*/
s32 func_8002B7E8( POLY_FT4 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                   unk8012CD38_t *view )
{
    SVECTOR v;
    VECTOR  trans;
    DVECTOR top[2];
    MATRIX  m;
    s16     h;
    s32     y0;
    s32     y2;
    s32     cy;

    if ( project || z ) {
        v.vx = x;
        v.vy = y;
        v.vz = z >> 3;
        gte_ldv0( &v );
        trans.vz = view->unk_C.vz + z - D_800D2EE8;
        trans.vx = xy[0].vx;
        trans.vy = xy[0].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x0 );
        trans.vx = xy[1].vx;
        trans.vy = xy[1].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x1 );
        trans.vx = xy[2].vx;
        trans.vy = xy[2].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x2 );
        trans.vx = xy[3].vx;
        trans.vy = xy[3].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x3 );
        trans.vy = xy[0].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[0] );
        trans.vy = xy[2].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[1] );
        h = top[0].vy;
        if ( top[0].vy < top[1].vy ) {
            h = top[1].vy;
        }
        return 0x1C0 - h;
    }
    // the screen centre as a short: retail adds the settings' offset and 160 before x
    v.vx = D_800C7620[D_80120240.unk_1C.half.unk_0] + ( x + (s16)( D_80134268.unk_8 + 160 ) );
    v.vy = D_800C7620[D_80120240.unk_20.half.unk_0] + ( y + dy + (s16)( D_80134268.unk_A + 120 ) );
    p->x0 = xy[0].vx + v.vx;
    p->y0 = xy[0].vy + v.vy;
    p->x1 = xy[1].vx + v.vx;
    p->y1 = xy[1].vy + v.vy;
    p->x2 = xy[2].vx + v.vx;
    p->y2 = xy[2].vy + v.vy;
    p->x3 = xy[3].vx + v.vx;
    p->y3 = xy[3].vy + v.vy;
    y0 = xy[0].vy + y + ( cy = D_80134268.unk_A + 120 );
    y2 = xy[2].vy + y + cy;
    if ( y0 < y2 ) {
        y0 = y2;
    }
    return 0x1C0 - y0;
}

/*
================
func_8002BBAC

func_8002B7E8 for a LINE_F2 from xy[0] to xy[2]
================
*/
s32 func_8002BBAC( LINE_F2 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                   unk8012CD38_t *view )
{
    SVECTOR v;
    VECTOR  trans;
    DVECTOR top[2];
    MATRIX  m;
    s16     h;
    s32     y0;
    s32     y2;
    s32     cy;

    if ( project || z ) {
        v.vx = x;
        v.vy = y;
        v.vz = z >> 3;
        gte_ldv0( &v );
        trans.vz = view->unk_C.vz + z - D_800D2EE8;
        trans.vx = xy[0].vx;
        trans.vy = xy[0].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x0 );
        trans.vx = xy[2].vx;
        trans.vy = xy[2].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x1 );
        trans.vy = xy[0].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[0] );
        trans.vy = xy[2].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[1] );
        h = top[0].vy;
        if ( top[0].vy < top[1].vy ) {
            h = top[1].vy;
        }
        return 0x1C0 - h;
    }
    // the screen centre as a short, as in func_8002B7E8
    v.vx = D_800C7620[D_80120240.unk_1C.half.unk_0] + ( x + (s16)( D_80134268.unk_8 + 160 ) );
    v.vy = D_800C7620[D_80120240.unk_20.half.unk_0] + ( y + dy + (s16)( D_80134268.unk_A + 120 ) );
    p->x0 = xy[0].vx + v.vx;
    p->y0 = xy[0].vy + v.vy;
    p->x1 = xy[2].vx + v.vx;
    p->y1 = xy[2].vy + v.vy;
    y0 = xy[0].vy + y + ( cy = D_80134268.unk_A + 120 );
    y2 = xy[2].vy + y + cy;
    if ( y0 < y2 ) {
        y0 = y2;
    }
    return 0x1C0 - y0;
}

/*
================
func_8002BE88

Queues the 12 by 12 icon of anim's entry unk_14 (a D_80011C3C entry) as the next quad of
D_800E1140[n / 2], placed by func_8002B7E8 at the anim's offsets; its depth goes 0x200 further
for odd n
================
*/
void func_8002BE88( unkActorAnim_t *anim, s32 n, s32 dy, s32 project, unk8012CD38_t *view )
{
    unk800E1140_t *list;
    POLY_FT4 *p;
    u32 *z;
    u16 i;
    s32 odd;
    s16 x;
    s16 y;
    s16 u;
    s16 v;

    if ( anim->unk_16 & 0x2000 ) {
        list = &D_800E1140[n / 2];
        odd = n % 2;
        i = list->unk_0;
        x = anim->unk_26;
        y = anim->unk_28;
        p = &list->unk_4[i].unk_0[D_80104F08];
        z = &list->unk_5004[i];
        setcode( p, 0x2C );
        setRGB0( p, D_8011FB28.unk_6, D_8011FB28.unk_A, D_8011FB28.unk_E );
        p->tpage = GetTPage( 0, 0, 0x340, 0x100 );
        p->clut = GetClut( D_80011C3C[anim->unk_14]->unk_0 * 16, 0x1F3 );
        u = anim->unk_14 % 20 * 12;
        p->u0 = p->u2 = u;
        p->u1 = p->u3 = u + 12;
        v = anim->unk_14 / 20 * 12;
        p->v0 = p->v1 = v;
        p->v2 = p->v3 = v + 12;
        *z = func_8002B7E8( p, D_800C7714, x, y, 0, dy, project, view );
        if ( odd ) {
            *z += 0x200;
        }
        list->unk_0++;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002C0F8);

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002D518);

/*
================
func_8002DAC4

Sets up the fade's two tiles over the screen rect of the settings
================
*/
void func_8002DAC4( void )
{
    TILE    *tile;
    s32     i;

    D_8012D0B0.unk_0 = 0;
    for ( i = 0; i < 2; i++ ) {
        tile = &D_8012D0B0.unk_14[i];
        SetTile( tile );
        setSemiTrans( tile, 1 );
        tile->x0 = D_80134268.unk_8;
        tile->y0 = D_80134268.unk_A;
        tile->w = D_80134268.unk_C;
        tile->h = D_80134268.unk_E;
    }
}

/*
================
func_8002DB64

Starts one of the two preset fades: 0 takes the colour from 0 to 255, 1 from 255 to 0
================
*/
void func_8002DB64( s32 mode )
{
    switch ( mode ) {
    case 0:
        D_8012D0B0.unk_0 = 1;
        D_8012D0B0.unk_2 = 2;
        D_8012D0B0.unk_6 = D_8012D0B0.unk_A = D_8012D0B0.unk_E = 0;
        D_8012D0B0.unk_8 = D_8012D0B0.unk_C = D_8012D0B0.unk_10 = 255;
        break;
    case 1:
        D_8012D0B0.unk_0 = 2;
        D_8012D0B0.unk_2 = 2;
        D_8012D0B0.unk_4 = 4;
        D_8012D0B0.unk_6 = D_8012D0B0.unk_A = D_8012D0B0.unk_E = 255;
        D_8012D0B0.unk_8 = D_8012D0B0.unk_C = D_8012D0B0.unk_10 = 0;
        break;
    }
    D_8012D0B0.unk_4 = 4;
}

/*
================
func_8002DC34

Starts a fade from the colour (arg0, arg1, arg2) to (arg3, arg4, arg5); the sign of arg7 picks
the kind (see func_8002DB64), its size goes to unk_4
================
*/
void func_8002DC34( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 )
{
    if ( arg7 != 0 ) {
        D_8012D0B0.unk_0 = ( arg7 > 0 ) ? 0x101 : 0x201;
    } else {
        D_8012D0B0.unk_0 = 0;
    }
    D_8012D0B0.unk_2 = arg6;
    D_8012D0B0.unk_4 = abs( arg7 );
    D_8012D0B0.unk_6 = arg0;
    D_8012D0B0.unk_A = arg1;
    D_8012D0B0.unk_E = arg2;
    D_8012D0B0.unk_8 = arg3;
    D_8012D0B0.unk_C = arg4;
    D_8012D0B0.unk_10 = arg5;
}

/*
================
func_8002DCCC
================
*/
s32 func_8002DCCC( void )
{
    s32 ret = 0;

    if ( D_8012D0B0.unk_0 != 0 ) {
        ret = ( D_8012D0B0.unk_0 & 0xFF ) < 0x80;
    }
    return ret;
}

/*
================
func_8002DCFC

Steps the fades one frame and draws the screen fade into ot: D_8012D0B0 moves its colour to its
target (1 up, 2 down, 0x101, 0x201 either way; then 1 and 0x101 hold, the others end), the
colour fade D_8011FB28 (holding unk_2 frames, then the colours of the current rectangle) and
D_80120340
================
*/
void func_8002DCFC( u_long *ot, s32 buf )
{
    TILE *tile;

    if ( D_8012D0B0.unk_0 != 0 && !( D_800D2C50 & 0x100 ) ) {
        switch ( D_8012D0B0.unk_0 ) {
        case 1:
            STEP_UP( D_8012D0B0.unk_6, D_8012D0B0.unk_8, D_8012D0B0.unk_4 * D_800D300C );
            STEP_UP( D_8012D0B0.unk_A, D_8012D0B0.unk_C, D_8012D0B0.unk_4 * D_800D300C );
            STEP_UP( D_8012D0B0.unk_E, D_8012D0B0.unk_10, D_8012D0B0.unk_4 * D_800D300C );
            if ( D_8012D0B0.unk_6 == D_8012D0B0.unk_8 && D_8012D0B0.unk_A == D_8012D0B0.unk_C
                 && D_8012D0B0.unk_E == D_8012D0B0.unk_10 ) {
                D_8012D0B0.unk_0 += 0x80;
            }
            break;
        case 2:
            STEP_DOWN( D_8012D0B0.unk_6, D_8012D0B0.unk_8, D_8012D0B0.unk_4 * D_800D300C );
            STEP_DOWN( D_8012D0B0.unk_A, D_8012D0B0.unk_C, D_8012D0B0.unk_4 * D_800D300C );
            STEP_DOWN( D_8012D0B0.unk_E, D_8012D0B0.unk_10, D_8012D0B0.unk_4 * D_800D300C );
            if ( D_8012D0B0.unk_6 == D_8012D0B0.unk_8 && D_8012D0B0.unk_A == D_8012D0B0.unk_C
                 && D_8012D0B0.unk_E == D_8012D0B0.unk_10 ) {
                D_8012D0B0.unk_0 = 0;
            }
            break;
        case 0x101:
        case 0x201:
            STEP_DOWN( D_8012D0B0.unk_6, D_8012D0B0.unk_8, D_8012D0B0.unk_4 * D_800D300C );
            STEP_UP( D_8012D0B0.unk_6, D_8012D0B0.unk_8, D_8012D0B0.unk_4 * D_800D300C );
            STEP_DOWN( D_8012D0B0.unk_A, D_8012D0B0.unk_C, D_8012D0B0.unk_4 * D_800D300C );
            STEP_UP( D_8012D0B0.unk_A, D_8012D0B0.unk_C, D_8012D0B0.unk_4 * D_800D300C );
            STEP_DOWN( D_8012D0B0.unk_E, D_8012D0B0.unk_10, D_8012D0B0.unk_4 * D_800D300C );
            STEP_UP( D_8012D0B0.unk_E, D_8012D0B0.unk_10, D_8012D0B0.unk_4 * D_800D300C );
            if ( D_8012D0B0.unk_6 == D_8012D0B0.unk_8 && D_8012D0B0.unk_A == D_8012D0B0.unk_C
                 && D_8012D0B0.unk_E == D_8012D0B0.unk_10 ) {
                if ( D_8012D0B0.unk_0 == 0x201 ) {
                    D_8012D0B0.unk_0 = 0;
                } else {
                    D_8012D0B0.unk_0 += 0x80;
                }
            }
            break;
        }
        tile = &D_8012D0B0.unk_14[buf];
        setRGB0( tile, D_8012D0B0.unk_6, D_8012D0B0.unk_A, D_8012D0B0.unk_E );
        AddPrim( ot, tile );
        SetDrawMode( &D_8012D0B0.unk_34[buf], 0, 0, GetTPage( 0, D_8012D0B0.unk_2, 0, 0 ), &D_800D2548 );
        AddPrim( ot, &D_8012D0B0.unk_34[buf] );
    }
    if ( D_800D2C50 & 0x40000004 ) {
        return;
    }
    if ( D_8011FB28.unk_0 == 1 ) {
        STEP_DOWN( D_8011FB28.unk_6, D_8011FB28.unk_8, D_8011FB28.unk_4 );
        STEP_UP( D_8011FB28.unk_6, D_8011FB28.unk_8, D_8011FB28.unk_4 );
        STEP_DOWN( D_8011FB28.unk_A, D_8011FB28.unk_C, D_8011FB28.unk_4 );
        STEP_UP( D_8011FB28.unk_A, D_8011FB28.unk_C, D_8011FB28.unk_4 );
        STEP_DOWN( D_8011FB28.unk_E, D_8011FB28.unk_10, D_8011FB28.unk_4 );
        STEP_UP( D_8011FB28.unk_E, D_8011FB28.unk_10, D_8011FB28.unk_4 );
        if ( D_8011FB28.unk_2 > 0 ) {
            if ( --D_8011FB28.unk_2 == 0 ) {
                D_8011FB28.unk_8 = Fld_GetRect( D_800D2FC0 )->unk_16;
                D_8011FB28.unk_C = Fld_GetRect( D_800D2FC0 )->unk_17;
                D_8011FB28.unk_10 = Fld_GetRect( D_800D2FC0 )->unk_18;
            }
        } else if ( D_8011FB28.unk_6 == D_8011FB28.unk_8 && D_8011FB28.unk_A == D_8011FB28.unk_C
                    && D_8011FB28.unk_E == D_8011FB28.unk_10 ) {
            D_8011FB28.unk_0 = 0;
        }
        func_80026980( 3 );
    }
    switch ( D_80120340.unk_0 ) {
    case 1:
    case 3:
        STEP_DOWN( D_80120340.unk_4, D_80120340.unk_6, D_80120340.unk_2 );
        STEP_UP( D_80120340.unk_4, D_80120340.unk_6, D_80120340.unk_2 );
        STEP_DOWN( D_80120340.unk_8, D_80120340.unk_A, D_80120340.unk_2 );
        STEP_UP( D_80120340.unk_8, D_80120340.unk_A, D_80120340.unk_2 );
        if ( D_80120340.unk_4 == D_80120340.unk_6 && D_80120340.unk_8 == D_80120340.unk_A ) {
            D_80120340.unk_0 = ( D_80120340.unk_0 == 1 ) ? 2 : 0;
        }
        break;
    case 2:
        break;
    }
}

/*
================
func_8002E8C0

Clips rect r to the screen D_80120230[0]
================
*/
void func_8002E8C0( RECT *r )
{
    if ( r->x < D_80120230[0].x ) {
        r->w -= D_80120230[0].x - r->x;
        r->x = D_80120230[0].x;
    }
    if ( r->x + r->w > D_80120230[0].x + D_80120230[0].w ) {
        r->w -= ( r->x + r->w ) - ( D_80120230[0].x + D_80120230[0].w );
    }
    if ( r->y < D_80120230[0].y ) {
        r->h -= D_80120230[0].y - r->y;
        r->y = D_80120230[0].y;
    }
    if ( r->y + r->h > D_80120230[0].y + D_80120230[0].h ) {
        r->h -= ( r->y + r->h ) - ( D_80120230[0].y + D_80120230[0].h );
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: same calls and CFG; the set-up differs. Retail loads unk_E with lhu and widens it
// for the multiply, computes unk_E - 8 before the test and needs no frame slot for a dead pseudo
// (this source has an 8-byte larger frame). Separate locals for unk_E - 8 and an s32 y tried.
/*
================
func_8002E9D8

Adds the draw area of frame buffer i to the ordering table entry ot: while D_80120340 is set
(and D_800D2C50 bit 30 clear), the window D_80120230[1] of its size, centred on the view's
offset in the settings' screen place and clipped to the screen; else the screen
================
*/
void func_8002E9D8( u_long *ot, s32 i )
{
    RECT    *screen;
    RECT    *win;
    s16     sh;
    s16     sw;
    s16     x;
    s16     w;
    s16     h;
    s16     y;

    sh = D_80134268.unk_E;
    sw = D_80134268.unk_C;
    x = D_80134268.unk_8;
    w = D_80120340.unk_4;
    h = D_80120340.unk_8;
    screen = D_80120230;
    y = D_80134268.unk_A + ( sh * i + 8 );
    sh -= 8;
    win = &screen[1];
    if ( D_80120340.unk_0 != 0 && !( D_800D2C50 & 0x40000000 ) ) {
        win->x = x + ( D_80133DD8.unk_410->unk_28.unk_26 + sw / 2 ) - w / 2;
        D_80120230[1].w = w;
        D_80120230[1].h = h;
        D_80120230[1].y = y + ( D_80133DD8.unk_410->unk_28.unk_28 + ( sh / 2 - 16 ) ) - h / 2;
        func_8002E8C0( win );
        SetDrawArea( &D_80120268[i], win );
    } else {
        SetDrawArea( &D_80120268[i], screen );
    }
    addPrim( ot, &D_80120268[i] );
}
#else
INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002E9D8);
#endif

/*
================
func_8002EBBC

Adds draw area i (the screen, D_80120230[0]) to the ordering table entry ot
================
*/
void func_8002EBBC( u_long *ot, s32 i )
{
    DR_AREA *area;

    area = &D_8011FE20[i];
    SetDrawArea( area, &D_80120230[0] );
    addPrim( ot, area );
}

/*
================
func_8002EC48

Shows the name of the actor D_800D2EBE - 1 under the player (drawn once into VRAM by
func_800540F4, then a sprite rising with D_800D2E9C) into ot; off while D_800D2D9C[2] is set or
D_800D2C50 has bit 29 or 30
================
*/
void func_8002EC48( u_long *ot, s32 buf )
{
    unk801341E8_t *pl;
    SPRT *sprt;
    DR_MODE *mode;

    if ( D_800D2D9C[2] != 0 || ( D_800D2C50 & 0x60000000 ) ) {
        D_800D2EBE = 0;
        return;
    }
    if ( D_80133DD8.unk_410->unk_F2 == 0 && D_800D2EBE != 0 ) {
        if ( D_800D2EBE > 0 ) {
            D_800D2EBC = func_800540F4( (u8 *)D_80018198[func_8003ADE8( D_800D2EBE - 1 )->unk_4->unk_6], 320,
                                        500, 15, 0, D_800D2558 | 0x300 );
            D_800D2EBE = -D_800D2EBE;
        }
        if ( D_800D2E9C != 0 && D_800D2E9C < 56 ) {
            D_800D2E9C++;
        }
        sprt = &D_8012D088[buf];
        pl = D_80133DD8.unk_410;
        SetSprt( sprt );
        SetShadeTex( sprt, 1 );
        SetSemiTrans( sprt, 0 );
        sprt->u0 = 0;
        sprt->v0 = 0xF4;
        sprt->h = 12;
        sprt->w = D_800D2EBC;
        sprt->x0 = D_80134268.unk_8 + ( pl->unk_28.unk_26 + D_800D3064 / 2 - D_800D2EBC / 2 );
        sprt->y0 = D_80134268.unk_A + ( pl->unk_28.unk_28 + D_800D3066 / 2 + 12 ) - D_800D2E9C / 2;
        sprt->clut = GetClut( 0x3C0, 0x10F );
        addPrim( ot, sprt );
        mode = &D_8012CED0[buf];
        SetDrawMode( mode, 0, 0, GetTPage( 0, 1, 0x140, 0x100 ), &D_800D2548 );
        addPrim( ot, mode );
    }
}

/*
================
func_8002EF2C

Empties the queue func_8002EFC0 runs
================
*/
void func_8002EF2C( void )
{
    s32 i;

    for ( i = 31; i >= 0; i-- ) {
        D_8011FE38[i] = NULL;
    }
    D_800D2E58 = 0;
}

#ifdef NON_MATCHING
/*
================
func_8002EF54

Queues one entry for func_8002EFC0: its kind and flags, its rect and its data. Register wall:
retail keeps the count in $v0 and the offsets in $v1, this keeps them the other way round
================
*/
void func_8002EF54( s32 flags, s32 x, s32 y, s32 w, s32 h, char *data )
{
    D_8012CDD0[D_800D2E58].x = x;
    D_8012CDD0[D_800D2E58].y = y;
    D_8012CDD0[D_800D2E58].w = w;
    D_8012CDD0[D_800D2E58].h = h;
    D_8011FDA0[D_800D2E58] = flags;
    D_8011FE38[D_800D2E58] = data;
    D_800D2E58++;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002EF54);
#endif

/*
================
func_8002EFC0

Runs the queued entries (func_8002EF54) by kind: 0 LoadImage, 1 func_80064C44, 2 MoveImage from
the packed position in data, 3 func_800542C0 with the text in data; each entry run is emptied
================
*/
void func_8002EFC0( void )
{
    s32 i;

    for ( i = 0; i < D_800D2E58; i++ ) {
        if ( D_8011FE38[i] == NULL ) {
            continue;
        }
        switch ( D_8011FDA0[i] & 0xF ) {
        case 0:
            LoadImage( &D_8012CDD0[i], D_8011FE38[i] );
            D_8011FE38[i] = NULL;
            break;
        case 1:
            func_80064C44( &D_8012CDD0[i], D_8011FE38[i] );
            D_8011FE38[i] = NULL;
            break;
        case 2:
            MoveImage( &D_8012CDD0[i], (s32)D_8011FE38[i] & 0xFFFF, (s32)D_8011FE38[i] >> 16 );
            D_8011FE38[i] = NULL;
            break;
        case 3:
            func_800542C0( D_8011FE38[i], D_8012CDD0[i].x, D_8012CDD0[i].y, D_8012CDD0[i].w,
                           D_8012CDD0[i].h, D_8011FDA0[i] >> 4 );
            D_8011FE38[i] = NULL;
            break;
        }
    }
}

/*
================
func_8002F130

Copies tile src of layer rec over tile dst: the tile record, and its word in each of the
D_8012D108.unk_28->unk_1 rows of unk_28
================
*/
void func_8002F130( unk80120280_t *rec, s16 dst, s16 src )
{
    unkTile_t   *tiles;
    u32         *words;
    unkTile_t   *from;
    unkTile_t   *to;
    u32         *row;
    u32         *srcRow;
    s32         j;

    tiles = rec->unk_24;
    words = rec->unk_28;
    to = &tiles[dst];
    from = &tiles[src];
    to->unk_0 = from->unk_0;
    to->unk_1 = from->unk_1;
    to->unk_2 = from->unk_2;
    to->unk_4 = from->unk_4;
    to->unk_6 = from->unk_6;
    row = &words[dst];
    srcRow = &words[src];
    for ( j = 0; j < D_8012D108.unk_28->unk_1; j++ ) {
        row[rec->unk_1C * j] = srcRow[rec->unk_1C * j];
    }
}

/*
================
func_8002F200

Shows the current frame of animated tile i on layer rec
================
*/
void func_8002F200( unk80120280_t *rec, s32 i )
{
    s32 frame;

    frame = D_80104B08[i];
    func_8002F130( rec, D_80104648[i]->unk_2, ( D_80104648[i]->unk_6 + frame )->unk_0 );
}

/*
================
func_8002F250

Finds the map's animated tiles (D_8012D108.unk_34, up to 64, ended by 0xFFFF) and resets them
================
*/
void func_8002F250( void )
{
    s32 i;

    D_800D2D58 = 0;
    for ( i = 0; i < 64; i++ ) {
        if ( D_8012D108.unk_34[i] == 0xFFFF ) {
            break;
        }
        // the offsets are bytes from the start of the map data
        D_80104648[i] = (unkTileAnim_t *)( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_34[i] );
        D_800F7EE8[i] = D_80104648[i]->unk_0;
        D_80104B08[i] = -1;
        D_80104A88[i] = 0;
        D_800D2D58++;
    }
}

/*
================
func_8002F2F4
================
*/
void func_8002F2F4( s32 i, s32 state )
{
    D_800F7EE8[i] = state;
    D_80104B08[i] = -1;
    D_80104A88[i] = 0;
}

/*
================
func_8002F328

Returns 1 if any of the first D_800D2D58 entries of D_800F7EE8 equals 2
================
*/
s32 func_8002F328( void )
{
    s32 i;
    s32 found = 0;

    for ( i = 0; i < D_800D2D58; i++ ) {
        if ( D_800F7EE8[i] == 2 ) {
            found = 1;
            break;
        }
    }
    return found;
}

/*
================
func_8002F388

While D_800D2C50 has bit 1, 2 or 29 set: queues a MoveImage of the 8x16 cell D_800D25E8 / 2
(eight to a row from VRAM (0x340, 0x1E0)) to (0x340, 0x1D0), then steps D_800D25E8 by the frame
step, modulo 32
================
*/
void func_8002F388( void )
{
    s32 cell;

    if ( D_800D2C50 & 0x20000006 ) {
        cell = ( D_800D25E8 & 0x1F ) >> 1;
        func_8002EF54( 2, ( cell % 8 ) * 8 + 0x340, ( cell / 8 ) * 16 + 0x1E0, 8, 16,
                       (char *)( ( 0x1D0 << 16 ) | 0x340 ) );
        D_800D25E8 = ( D_800D25E8 + D_800D300C ) & 0x1F;
    }
}

#ifdef NON_MATCHING
/*
================
func_8002F42C

Steps the animated tiles of the view's layer, unless D_800D2C50 has bit 2 or 30 set: a tile
whose frame time runs out shows its next frame (state 2 plays once); redraws if any changed
================
*/
void func_8002F42C( void )
{
    unk80120280_t   *layer;
    s32             i;
    s32             shown;

    if ( D_800D2C50 & 0x40000004 ) {
        return;
    }
    shown = 0;
    layer = D_80133DD8.unk_410->unk_24;
    for ( i = 0; i < D_800D2D58; i++ ) {
        if ( D_800F7EE8[i] == 0 ) {
            continue;
        }
        if ( D_80104A88[i] == 0 ) {
            D_80104B08[i]++;
            if ( D_80104B08[i] == D_80104648[i]->unk_4 ) {
                D_80104B08[i] = 0;
                if ( D_800F7EE8[i] == 2 ) {
                    D_800F7EE8[i] = 0;
                }
            }
            if ( D_800F7EE8[i] != 0 ) {
                shown++;
                D_80104A88[i] = ( D_80104648[i]->unk_6 + D_80104B08[i] )->unk_2;
                func_8002F200( layer, i );
            }
        }
        if ( D_80104A88[i] != 0 ) {
            D_80104A88[i]--;
        }
    }
    if ( shown ) {
        func_80026980( 3 );
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002F42C);
#endif

/*
================
func_8002F5D0

Clears bit 0x80 of record i's flags when set is nonzero, sets it otherwise
================
*/
void func_8002F5D0( s32 i, s32 set )
{
    if ( set ) {
        D_8012FA58[i].unk_0 &= 0x7F;
    } else {
        D_8012FA58[i].unk_0 |= 0x80;
    }
}

/*
================
func_8002F644

Counts the entry's timer down by the frame step; at its end steps to the next frame. Returns 1
when the frames wrapped
================
*/
s32 func_8002F644( unk8012FA58Entry_t *e )
{
    s32 wrapped;

    e->unk_6 -= D_800D300C;
    wrapped = 0;
    if ( e->unk_6 <= 0 || e->unk_8 < 0 ) {
        e->unk_8++;
        if ( e->unk_8 == e->unk_5 ) {
            e->unk_8 = 0;
            wrapped = 1;
        }
        e->unk_4 = e->unk_0[0];
        e->unk_5 = e->unk_0[1];
        e->unk_6 = e->unk_0[2 + e->unk_8 * 3];
    }
    return wrapped;
}

/*
================
func_8002F6E8

Takes the first free D_8012FA58 record for the colours at (x, y, w, h) in VRAM and the frame
lists in data (a count, then each list); reads the colours in and returns the record, or -1
================
*/
s32 func_8002F6E8( u8 *data, s16 x, s16 y, s16 w, s16 h )
{
    unk8012FA58_t       *rec;
    unk8012FA58Entry_t  *e;
    s32                 i;
    s32                 j;
    s32                 n;
    s32                 ret;
    RECT                *rect;

    ret = -1;
    rec = D_8012FA58;
    for ( i = 0; i < 8; i++, rec++ ) {
        if ( rec->unk_0 & 0x1 ) {
            continue;
        }
        rec->unk_0 = ( D_800D2C50 & 0x40000000 ) ? 5 : 3;
        e = rec->unk_20C;
        rect = &rec->unk_4;
        setRECT( rect, x, y, w, h );
        n = *data++;
        for ( j = 0; j < n; j++, e++ ) {
            if ( j >= 64 ) {
                break;
            }
            e->unk_0 = data;
            e->unk_6 = 1;
            e->unk_8 = -1;
            func_8002F644( e );
            data += e->unk_5 * 3 + 2;
        }
        StoreImage( rect, (u_long *)rec->unk_C );
        DrawSync( 0 );
        ret = i;
        break;
    }
    return ret;
}

/*
================
func_8002F844
================
*/
void func_8002F844( s32 i )
{
    if ( i >= 0 ) {
        D_8012FA58[i].unk_0 = 0;
    }
}

/*
================
func_8002F878

Loads the map's four extra images (resources 300..303, when present) to their VRAM rects
D_8012D108.unk_38->unk_124
================
*/
void func_8002F878( void )
{
    RECT    *rect;
    s32     i;
    u8      *data;

    for ( i = 0; i < 4; i++ ) {
        data = func_80025208( i + 300 );
        if ( data != NULL ) {
            rect = &D_8012D108.unk_38->unk_124[i];
            func_8002F6E8( data, rect->x, rect->y, rect->w, rect->h );
        }
    }
}

/*
================
func_8002F8F4
================
*/
void func_8002F8F4( void )
{
    unk8012FA58_t       *rec;
    unk8012FA58Entry_t  *e;
    s32                 i;
    s32                 j;

    rec = D_8012FA58;
    for ( i = 0; i < 8; i++, rec++ ) {
        rec->unk_0 = 0;
        e = rec->unk_20C;
        for ( j = 0; j < 64; j++, e++ ) {
            e->unk_0 = NULL;
        }
    }
}

/*
================
func_8002F934

Steps the frame lists of every running D_8012FA58 record that is not held, writes each list's
colour of the frame into the record's colours and queues them for VRAM (func_8002EF54)
================
*/
void func_8002F934( void )
{
    unk8012FA58_t       *rec;
    unk8012FA58Entry_t  *e;
    RECT                *rect;
    u8                  *frame;
    u8                  *col;
    s32                 run;
    s32                 i;
    s32                 j;

    run = 2;
    if ( D_800D2C50 & 0x40000000 ) {
        run = 4;
    }
    rec = D_8012FA58;
    for ( i = 0; i < 8; i++, rec++ ) {
        if ( rec->unk_0 == 0 || !( rec->unk_0 & run ) || ( rec->unk_0 & 0x80 ) ) {
            continue;
        }
        rect = &rec->unk_4;
        e = rec->unk_20C;
        for ( j = 0; j < 64; j++, e++ ) {
            if ( e->unk_0 == NULL ) {
                break;
            }
            frame = &e->unk_0[3 + e->unk_8 * 3];
            col = rec->unk_C[e->unk_4 % rect->w];
            col[0] = frame[0];
            col[1] = frame[1];
            func_8002F644( e );
        }
        if ( j != 0 ) {
            func_8002EF54( 0, rect->x, rect->y, rect->w, rect->h, (char *)rec->unk_C );
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/13CAC", func_8002FAA8);
