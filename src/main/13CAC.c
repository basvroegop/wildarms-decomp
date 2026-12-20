// 13CAC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define D_8010E148_AS_MEMBER    /* decision R: see 62670.h */
#define D_8010DFB8_AS_EXT       /* decision R: see game_state.h */
#include "common.h"
#include "main/main.h"

#include <libapi.h>
#include <abs.h>
#include <memory.h>
#include <inline_c.h>

// BUG: this unit was compiled against a larger D_8010DFB8 that holds D_8010E148 at +0x190
// (decision R): func_80024C40 forms the word's address once in a register for the test and the
// store, which GCC 2.7 does only for a member of an object that is not small data
extern unk8010DFB8Ext_t D_8010DFB8;     // RULE-EXCEPTION: R2, decision R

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

// .sbss
static u8  D_800D29C8[2];   // per record, a D_800D3070 line is pending (func_8002C0F8, func_8002D518)
static s32 D_800D29CC[2];   // its depth

// .sbss commons: defined here, so this unit reaches them through $gp
s16 D_800D2E88[4];
s16 D_800D2FC0;
void *D_800D2E60;
s32 D_800D2C98;
s32 D_800D2EF8;
s32 D_800D2F00;
s32 D_800D2EF0;
s32 D_800D2F30;
u8  D_800D2D14;
u8  D_800D2F40;
u8  D_800D2F48;
u8  D_800D2F50;
u8  D_800D2F70;
u8  D_800D2E9C;
s16 D_800D2E68;
RECT D_800D2CA0;

/*
================
func_800248CC

With D_800D2C68 set: unpacks resource -7 (func_80064DA8), sets up the layers again
(Fld_LoadLayers) and, when there is one, the D_800D2630 entry (func_8004CC68, func_8004CDD0);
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
        Fld_LoadLayers();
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

/*
================
func_80024C40

On flag 0x40000000: sets up the field again after a menu or a battle. The mouse goes back to its
place and the VSync mode to 0; with D_800D2C50 bit 0x8000 only the layers come back. Otherwise
the map is read again (func_8002425C/func_800242AC after a battle, func_80024560/func_800245BC
else, each until both reads succeed), the field is restarted and every party member with no
unk_4 left gets 1. On flag 0x20000000: only func_800248CC
================
*/
void func_80024C40( s32 flag )
{
    // a RECT as in func_80023FA8 and func_800241F0, which this function calls to restore the field
    RECT    rect;   // R36: declared, unused; EU (cdk) keeps the same 8 bytes (make eucheck: source)
    // RULE-EXCEPTION: R30: the result of the CD polls and the party index; retail keeps both in
    // $a1, and with a local of its own the poll result goes to $v0
    s32     i;

    switch ( flag ) {
    case 0x40000000:
        D_8012D228.unk_1A |= 0x80;
        SetMouse( 1, 312, 24 );
        D_800D3024 = 0;
        if ( D_800D2C50 & 0x8000 ) {
            D_8010DFB8.unk_190 = 0;
            func_80023FA8();
            func_800241F0();
            func_80021D14();
            return;
        }
        if ( D_8010DFB8.unk_190 != 0 ) {
            D_8010DFB8.unk_190 = 0;
            do {
                func_8002425C();
                while ( ( i = func_80023314() ) > 0 ) {
                }
                if ( i != 0 ) {
                    continue;
                }
                func_800242AC();
                while ( ( i = func_8002338C() ) > 0 ) {
                }
            } while ( i != 0 );
            func_80063B00( 0x18000 );
            func_800246CC();
            func_8004BBE4();
            func_80062E5C();
            func_800247AC( 0 );
            func_8002FAA8();
        } else {
            do {
                func_80024560();
                while ( ( i = func_80023314() ) > 0 ) {
                }
                if ( i != 0 ) {
                    continue;
                }
                func_800245BC();
                while ( ( i = func_8002338C() ) > 0 ) {
                }
            } while ( i != 0 );
            func_80063B00( 0x4000 );
            func_80063B00( 0x18000 );
            func_800247AC( 1 );
        }
        func_80023FA8();
        func_800248B8();
        func_800248CC();
        func_80063B00( 0x20000 );
        func_80063058();
        func_80024024();
        func_8002423C();
        Fld_PickLeaderAnim( &D_80133DD8, 0, 0 );
        Fld_InitLayerPrims();
        if ( D_80120280[1].flags & LAYERF_WINDOWS ) {
            Fld_RedrawWindows( &D_80120280[1] );
        }
        func_80063B00( D_800D2D18 );
        for ( i = 0; i < D_800D2E68; i++ ) {
            if ( D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[i]].unk_4 <= 0 ) {
                D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[i]].unk_4 = 1;
            }
        }
        func_80043024( &D_80133DD8, 0, 1 );
        func_800468F8();
        func_80031338();
        D_800D2D98 = 1;
        break;
    case 0x20000000:
        func_800248CC();
        break;
    }
}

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
// unused stack areas (AGENTS.md, "Uitgestelde besluiten"); make eucheck: source, but no array of
// one type of the function (struct EXEC, 0x3C) fills it, so decision Q does not apply. The copy
// is memcpy's: retail tests the destination's alignment at run time, which a struct assignment
// does not.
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

/*
================
func_80025504

Starts the controllers, through libetc or the BIOS by D_800D2C4F; the BIOS fills the two
buffers of D_8012D228, which the mouse is read from too
================
*/
void func_80025504( void )
{
    if ( D_800D2C4F ) {
        PadInit( 0 );
    } else {
        InitPAD( (char *)D_8012D228.unk_1B[0], 0x22, (char *)D_8012D228.unk_1B[1], 0x22 );
        InitMouse( (char *)D_8012D228.unk_1B[0], (char *)D_8012D228.unk_1B[1] );
        StartPAD();
        ChangeClearPAD( 0 );
    }
}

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

/*
================
func_800255C0

Sets the mouse up (unless libetc reads the controllers): sensitivity 2, at 0x138, 0x18 in the
settings' screen; then clears the buttons, takes the held ones, hides the cursor and sets the
cursor's draw modes up
================
*/
void func_800255C0( void )
{
    s32 i;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); one RECT, the type of the texture
    // window D_800D2548 this function passes to SetDrawMode. R36: declared, unused
    RECT rect;

    if ( !D_800D2C4F ) {
        SenseMouse( 2, 2 );
        SetMouse( 1, 0x138, 0x18 );
        RangeMouse( 0, D_80134268.screenW, 12, D_80134268.screenH );
    }
    VSync( 0 );
    D_800D2F68 = 0;
    D_800D2F64 = 0;
    D_800D2FF4 = 0;
    D_800D2FEC = 0;
    D_800D2FC8 = D_800D3018 = PadRead( 1 );
    D_8012D228.unk_1A = 0x80;
    D_8012D228.unk_18 = 0;
    for ( i = 0; i < 2; i++ ) {
        SetDrawMode( &D_8010E7C0[i].unk_190, 0, 0, GetTPage( 0, 1, 0x380, 0x100 ), &D_800D2548 );
    }
    D_800D25E0[0] = 0;
}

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
// R36: no return; falls off the end as retail does, with D_800D2EF0 in $v0 from the last store
// (implicit int): main tests the value for -1, the reset
s32 func_800258F4( void )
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
                    if ( PAD_IN( D_8012D228.unk_0.buttons, 16 ) ) {
                        D_800D3018 |= D_800C7654[18][0];
                    }
                    if ( PAD_IN( D_8012D228.unk_0.buttons, 17 ) ) {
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
    setXY0( &cur->unk_0, (u16)D_8012D228.unk_0.x - 5 + D_80134268.screenX,
            D_8012D228.unk_0.y + D_80134268.screenY );
    setWH( &cur->unk_0, 16, 16 );
    setUV0( &cur->unk_0, 0x28, 0x18 );
    AddPrim( ot, &cur->unk_0 );
    AddPrim( ot, &cur->unk_190 );
    AddPrim( ot, &cur->unk_19C );
}

/*
================
Gfx_ResetView

Resets the view: no turn, translation (0, 0, 0x200), scale 1.0; then, unless D_800D2C50 bit 30
is set, takes D_800D2D9C/D_800D2D9E while D_800D2FB4 bit 7 is set, and flags every D_80120280
record (bits 0-1)
================
*/
void Gfx_ResetView( view_t *view )
{
    fldLayer_t   *rec;
    s32             i;

    rec = D_80120280;
    view->trans.vz = 0x200;
    view->scale.vx = 0x1000;
    view->scale.vy = 0x1000;
    view->scale.vz = 0x1000;
    view->rot.vx = view->rot.vy = view->rot.vz = 0;
    view->trans.vx = view->trans.vy = 0;
    if ( D_800D2C50 & 0x40000000 ) {
        return;
    }
    if ( D_800D2FB4 & WORLDF_FLYING ) {
        view->rot.vx = D_800D2D9C[0] / 2;
        view->trans.vz = D_800D2D9C[1] / 2 + 184;
    }
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        rec->flags |= LAYERF_DIRTY;
        rec->grid->dirty = 1;
    }
}

/*
================
Gfx_TurnView

Turns the view: adds to its rotation
================
*/
void Gfx_TurnView( view_t *view, s32 x, s32 y, s32 z )
{
    view->rot.vx += x;
    view->rot.vy += y;
    view->rot.vz += z;
}

/*
================
Gfx_ResetViewTurn

Resets the view's rotation (see Gfx_IsViewMoved)
================
*/
void Gfx_ResetViewTurn( view_t *view )
{
    view->rot.vx = view->rot.vy = view->rot.vz = 0;
}

/*
================
Gfx_MoveView

Moves the view: adds to its translation
================
*/
void Gfx_MoveView( view_t *view, s32 x, s32 y, s32 z )
{
    view->trans.vx += x;
    view->trans.vy += y;
    view->trans.vz += z;
}

/*
================
Gfx_ResetViewMove

Resets the view's translation (see Gfx_IsViewMoved)
================
*/
void Gfx_ResetViewMove( view_t *view )
{
    view->trans.vx = view->trans.vy = 0;
    view->trans.vz = 0x200;
}

/*
================
Gfx_IsViewMoved

Returns 1 when the view is turned or moved from its reset state (Gfx_ResetViewTurn, Gfx_ResetViewMove)
================
*/
s32 Gfx_IsViewMoved( view_t *view )
{
    s32 ret = 0;

    if ( ( view->rot.vx | view->rot.vy | view->rot.vz | view->trans.vx | view->trans.vy )
         || view->trans.vz != 0x200 ) {
        ret = 1;
    }
    return ret;
}

/*
================
Fld_ShowLayers

Low nibble of flags: sets bit 30 of the D_80120280 records, else clears it; high nibble: the
same for bit 8 of D_800D2C50
================
*/
void Fld_ShowLayers( s32 flags )
{
    fldLayer_t   *rec;
    s32             i;
    s32             lo;
    s32             hi;

    lo = flags & 0xF;
    hi = flags & 0xF0;
    rec = D_80120280;
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        if ( lo ) {
            rec->flags |= LAYERF_SHOWN;
        } else {
            rec->flags &= ~LAYERF_SHOWN;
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
Fld_RedrawLayers

Ors flags into every D_80120280 record whose bit 31 is set and sets the word its unk_38 points
at; a record with bit 16 or 17 set also gets Fld_RedrawWindows
================
*/
void Fld_RedrawLayers( s32 flags )
{
    fldLayer_t   *rec;
    s32             i;

    rec = D_80120280;
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        if ( rec->flags & LAYERF_ACTIVE ) {
            rec->flags |= flags;
            rec->grid->dirty = 1;
            if ( rec->flags & LAYERF_WINDOWS ) {
                Fld_RedrawWindows( rec );
            }
        }
    }
}

/*
================
Fld_FindRect

Returns 1 + the index of the first of the 64 D_8012D108.unk_2C rectangles that holds (x, z) in
its first or (unk_8 bits 4-7) second tile rectangle, or 0; bounds, if not NULL, gets the first
rectangle of the last one tested, in 16ths of a tile. The second rectangle has the first's size
at tile (unk_A, unk_C)
================
*/
s32 Fld_FindRect( s32 x, s32 z, s16 *bounds )
{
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
    s32             tx2;
    s32             tz2;
    s32             x2;
    s32             z2;
    s32             x3;
    s32             z3;

    found = 0;
    for ( i = 0; i < 64 && !found; i++ ) {
        tx0 = Fld_GetRect( i )->unk_0;
        tz0 = Fld_GetRect( i )->unk_2;
        tx1 = Fld_GetRect( i )->unk_4;
        tz1 = Fld_GetRect( i )->unk_6;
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
        } else if ( Fld_GetRect( i )->unk_8 & 0xF0 ) {
            tx2 = Fld_GetRect( i )->unk_A;
            tz2 = Fld_GetRect( i )->unk_C;
            x2 = tx2 * 16;
            z2 = tz2 * 16;
            if ( tx1 & 0xF000 ) {
                x3 = ( ( tx1 & 0xFFF ) + tx2 ) * 16;
            } else {
                x3 = ( tx1 - tx0 + tx2 ) * 16;
            }
            if ( tz1 & 0xF000 ) {
                z3 = ( ( tz1 & 0xFFF ) + tz2 ) * 16;
            } else {
                z3 = ( tz1 - tz0 + tz2 ) * 16;
            }
            if ( x >= x2 && x < x3 && z >= z2 && z < z3 ) {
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

/*
================
Fld_EnterRect

Finds the D_8012D108.unk_2C rectangle at (x, z) (Fld_FindRect) and keeps its bounds in
D_800D2E88, widened to at least D_800D3064 x D_800D3066; sets up its unk_8 nibbles
(func_8002FB14, D_800D3014) and returns its index (-1 for none, which still reads record -1)
================
*/
s32 Fld_EnterRect( s32 x, s32 z )
{
    s32 found;
    s32 i;

    found = Fld_FindRect( x, z, D_800D2E88 );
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
Fld_SetupLayer

Sets up layer record rec from rectangle i of D_8012D108.unk_2C: the layer's nibble of unk_8
(none: only the 0x30000 flags stay), the offset of the second part for layer 1, the colour
(func_800268DC) and the colour fade of rectangle D_800D2FC0
================
*/
void Fld_SetupLayer( fldLayer_t *rec, s32 layer, s32 i )
{
    unk8012D134_t   *cur;
    u16             c;

    if ( ( Fld_GetRect( i )->unk_8 >> ( layer * 4 ) ) & 0xF ) {
        rec->flags = LAYERF_DRAWN | LAYERF_DIRTY_ALL;
        rec->otPair = ( ( Fld_GetRect( i )->unk_8 >> ( layer * 4 ) ) & 0xF ) - 1;
        rec->grid->dirty = 1;
    } else {
        rec->otPair = 1;
        rec->flags &= LAYERF_WINDOWS;
        rec->grid->dirty = 1;
        if ( rec->flags & LAYERF_WINDOWS ) {
            rec->flags |= LAYERF_DRAWN;
        } else {
            rec->flags &= ~LAYERF_DRAWN;
        }
    }
    if ( layer ) {
        rec->srcX = ( Fld_GetRect( i )->unk_A - Fld_GetRect( i )->unk_0 ) * 16;
        rec->srcY = ( Fld_GetRect( i )->unk_C - Fld_GetRect( i )->unk_2 ) * 16;
    } else {
        rec->srcX = 0;
        rec->srcY = 0;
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
Fld_PlaceLayer

Places layer record rec over the view's place (D_80133DD8.unk_408) from rectangle D_800D2FC0:
its scroll shift unk_4F (the other layers scroll by it against the rectangle's bounds
D_800D2E88) and the start tiles unk_52/unk_54 of its parts
================
*/
void Fld_PlaceLayer( fldLayer_t *rec )
{
    s32 shift;
    s32 dx;
    s32 dy;
    u8  n;
    s16 tx;
    s16 tz;

    rec->parallax = Fld_GetRect( D_800D2FC0 )->unk_E;
    rec->unk_50 = Fld_GetRect( D_800D2FC0 )->unk_F;
    rec->driftX = Fld_GetRect( D_800D2FC0 )->unk_10;
    rec->driftY = Fld_GetRect( D_800D2FC0 )->unk_11;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & WORLDF_FLYING ) {
            rec->scrollX = ( D_80133DD8.unk_408->unk_0.unk_4 - D_800D3064 / 2 ) & FLD_WORLD_MASK;
            rec->scrollY = ( D_80133DD8.unk_408->unk_0.unk_8 - D_800D3066 / 2 - 80 ) & FLD_WORLD_MASK;
        } else {
            rec->scrollX = ( D_80133DD8.unk_408->unk_0.unk_4 - D_800D3064 / 2 ) & FLD_WORLD_MASK;
            rec->scrollY = ( D_80133DD8.unk_408->unk_0.unk_8 - D_800D3066 / 2 - 16 ) & FLD_WORLD_MASK;
        }
    } else {
        rec->scrollX = D_80133DD8.unk_408->unk_0.unk_4 - D_800D3064 / 2;
        rec->scrollY = D_80133DD8.unk_408->unk_0.unk_8 - D_800D3066 / 2 - 16;
        if ( rec != D_80133DD8.unk_410->unk_24 ) {
            shift = rec->parallax >= 0 ? rec->parallax : -rec->parallax;
            if ( rec->parallax >= 0 ) {
                dx = rec->scrollX < D_800D2E88[0] ? 0 : ( rec->scrollX - D_800D2E88[0] ) << shift;
                dy = rec->scrollY < D_800D2E88[1] ? 0 : ( rec->scrollY - D_800D2E88[1] ) << shift;
            } else {
                dx = rec->scrollX < D_800D2E88[0] ? 0 : ( rec->scrollX - D_800D2E88[0] ) >> shift;
                dy = rec->scrollY < D_800D2E88[1] ? 0 : ( rec->scrollY - D_800D2E88[1] ) >> shift;
            }
            rec->scrollX = D_800D2E88[0] + dx;
            rec->scrollY = D_800D2E88[1] + dy;
        }
    }
    n = Fld_GetRect( D_800D2FC0 )->unk_12;
    if ( n ) {
        tx = n + ( D_800D2E88[0] + rec->srcX ) / 16;
    } else {
        tx = 0;
    }
    rec->wrapX = tx;
    n = Fld_GetRect( D_800D2FC0 )->unk_13;
    tz = 0;
    if ( n ) {
        tz = n + ( D_800D2E88[1] + rec->srcY ) / 16;
    }
    rec->wrapY = tz;
    rec->accX = 0;
    rec->accY = 0;
}

/*
================
Fld_InitLayerPrims

Sets up both layers of D_80120280: their grid points (D_801136C0) and screen points
(D_800E05F0), the start offsets and counts of their primitive pools, and the textured quads of
the three pools per frame buffer (the second semi-transparent)
================
*/
void Fld_InitLayerPrims( void )
{
    s32 i;
    fldLayer_t *rec;
    POLY_FT4 *prim;
    u8 *flag;
    s32 buf;
    s32 j;

    for ( i = 0, rec = D_80120280; i < 2; i++, rec++ ) {
        rec->flags |= LAYERF_DIRTY_ALL;
        rec->grid = &D_801136C0[i];
        rec->gridXY = D_800E05F0[i];
        rec->grid->dirty = 1;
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

/*
================
Fld_LoadLayers

Sets up the D_80120280 records (one while D_800D2FB4 is set, else two) on the view D_8012CD38
and resources -7, 202 and 203
================
*/
void Fld_LoadLayers( void )
{
    fldLayer_t   *rec;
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
        rec->view = &D_8012CD38;
        Gfx_ResetView( &D_8012CD38 );
        rec->tileCount = res202[0];
        rec->cells = res7 + 2;
        rec->tiles = (fldTile_t *)( res202 + 2 );
        rec->attrs = res203;
        rec->cols = res7[0];
        rec->rows = res7[1];
    }
}

/*
================
Fld_InitLayers

Resets the view's motion and shake and sets up the map's layers: each of the D_800D2D14 records
of D_80120280 is cleared and filled for the rectangle the party leader stands in, with the two
windows of D_8012D288 (their outlines and fills) and the quads of its D_80104748 record; the
records past D_800D2D14 are cleared
================
*/
void Fld_InitLayers( void )
{
    fldLayer_t   *rec;
    unk8012D288_t   *win;
    lineF5_t        *line;
    POLY_F4         *poly;
    s32             i;
    s32             j;
    s32             k;

    rec = D_80120280;
    D_80120240.shakeX.half.step = D_80120240.shakeX.half.start = 0;
    D_80120240.shakeY.half.step = D_80120240.shakeY.half.start = 0;
    D_80120240.move.vx = D_80120240.move.vy = D_80120240.move.vz = 0;
    D_80120240.turn.vx = D_80120240.turn.vy = D_80120240.turn.vz = 0;
    D_800D2638 = 0;
    D_800D2634 = D_800D2630 = -1;
    D_800D2FC0 = Fld_EnterRect( D_80133DD8.unk_408->unk_0.unk_4, D_80133DD8.unk_408->unk_0.unk_8 );
    Fld_InitLayerPrims();
    for ( i = 0; i < D_800D2D14; i++, rec++ ) {
        rec->flags = 0;
        Fld_SetupLayer( rec, i, D_800D2FC0 );
        Fld_PlaceLayer( rec );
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
                setLineF5( line );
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
        rec->border = &D_80104748[i];
        rec->border->unk_2 = 5;
        rec->border->count = 4;
        for ( j = 0; j < 4; j++ ) {
            for ( k = 0; k < 2; k++ ) {
                poly = &rec->border->bars[j].poly[k];
                SetPolyF4( poly );
                SetSemiTrans( poly, 0 );
                SetShadeTex( poly, 0 );
            }
        }
    }
    // BUG: rec is not advanced here, so this clears one record (R36)
    for ( ; i < 2; i++ ) {
        rec->flags = 0;
    }
    Fld_PlaceWindows();
}

/*
================
Fld_SetLayerBorder

Lays the four bars of rec's frame (its D_80104748 record) around the rectangle -x..x, -y..y:
the top and bottom ones 32 thick, the left and right ones 4 wide
================
*/
void Fld_SetLayerBorder( fldLayer_t *rec, s32 x, s32 y )
{
    SVECTOR *v;

    v = rec->border->bars[0].corners;
    v[0].vx = -x - 32;
    v[1].vx = x + 32;
    v[2].vx = -x - 32;
    v[3].vx = x + 32;
    v[0].vy = -y - 32;
    v[1].vy = -y - 32;
    v[2].vy = -y + 1;
    v[3].vy = -y + 1;
    v = rec->border->bars[1].corners;
    v[0].vy = y - 1;
    v[1].vy = y - 1;
    v[0].vx = -x - 32;
    v[1].vx = x + 32;
    v[2].vx = -x - 32;
    v[3].vx = x + 32;
    v[2].vy = y + 32;
    v[3].vy = y + 32;
    v = rec->border->bars[2].corners;
    v[0].vx = -x - 32;
    v[1].vx = -x + 1;
    v[2].vx = -x - 32;
    v[3].vx = -x + 1;
    v[0].vy = -y - 4;
    v[1].vy = -y - 4;
    v[2].vy = y + 4;
    v[3].vy = y + 4;
    v = rec->border->bars[3].corners;
    v[0].vx = x - 1;
    v[1].vx = x + 32;
    v[2].vx = x - 1;
    v[3].vx = x + 32;
    v[0].vy = -y - 4;
    v[1].vy = -y - 4;
    v[2].vy = y + 4;
    v[3].vy = y + 4;
}

/* ===== Layer tiles ===== */

/* Sets the far texture edge a and b of a tile: the near one plus the tile size, or 255 where
   that wraps to 0 (invented name, R7) */
#define setTileEdge( a, b, near )                                                               \
    {                                                                                           \
        s32 u;                                                                                  \
        u8  end;                                                                                \
                                                                                                \
        u = ( near );                                                                           \
        end = ( u & 0xFF ) ? u : 0xFF;                                                          \
        ( a ) = ( b ) = end;                                                                    \
    }

/* Copies four screen points of a layer grid into quad p (invented name, R7). Retail moves each
   point as one word (lw/sw). */
// RULE-EXCEPTION: R4, decision K: a word copy of each DVECTOR point. Measured in Fld_DrawWorldLayer:
// halfword assignments (x0 = a->vx, y0 = a->vy, ...) give 0xA04 bytes and a DVECTOR assignment
// 0x96C (lwl/lwr), retail 0x898; a union cannot stand in, as the destination is libgpu's
// POLY_FT4 (R6)
#define setTileXY4( p, a, b, c, d )                                                             \
    ( *(u_long *)&( p )->x0 = *(u_long *)( a ), *(u_long *)&( p )->x1 = *(u_long *)( b ),      \
      *(u_long *)&( p )->x2 = *(u_long *)( c ), *(u_long *)&( p )->x3 = *(u_long *)( d ) )

#ifdef NON_MATCHING
/*
================
Fld_DrawLayer

Draws layer n's tile rows (n 0, 1: the scroll view of that layer, cols 20 or 21 by rows 14 or
15; with rec flags 0x30000 window n >= 2 of D_8012D288) from the grid points rec->unk_3C into
the pools after what they hold: the base tiles into D_800EB9D8, the upper tiles by kind into
D_800E1140's depth-sorted quads (0x2000) or D_80106538 (0x4000 and 0x6000 flagged 0x80). The
other layers wrap their tiles at unk_52 x unk_54 back to the rectangle's start. Ends with the
new counts (D_8012D780, D_8012DAA8)

NON_MATCHING (header lane 16): same instructions, stack layout and arms as retail; 16 words
left, all register choice (below). Forms the bytes force, each worth a second look:
- the declaration order: reload gives the spilled locals their stack homes in declaration order
  (half 0x18 ... pts 0x98, as retail)
- half = n; n = n != 0: retail computes the layer into n's own stack slot and keeps n in the
  next one (both spilled), as only a reused parameter gives (R30)
- col and row also count the wraps before the loops (they share the loop counters' homes, R30)
- "wrapY && y >= wrapY" in the wrap loop: the only test found that gives retail's unrotated
  loop with the wrapY test at the bottom
- the wrap of y inside the row product (an embedded assignment): retail loads rec->unk_8
  before the y test and multiplies in both arms, fold distributing over a ?: operand; EU has
  the same. The wrap of x is a statement before the map read: EU's code has no copy of the
  index per arm (make eucheck: 166 words off with x embedded as well, 17 with the statement)
- setTileEdge with its own u and end per edge (a helper: one pseudo per use is what puts the
  0x2000 quad in $v1 and that arm's u and end in $a0, $a1, as retail)
- setTileXY4's word copies (the deferred DVECTOR-as-word row)
- the stores through ft4 and top themselves, the spelling Fld_DrawLayerGlow needs (same bytes here)

Left (lane main-49): 16 words, the same residue in US (2.7.2) and EU (cdk), so a spelling.
cell = &map[ofs + x]; id = *cell; (as Fld_DrawLayerGlow reads its cell) is what adds the map base
first, as retail (a plain map[ofs + x] adds the index first: 17 words in both)
- the column registers rotate: x, col, flip in $t8, $t7, $t6 (retail $t6, $t8, $t7); global
  allocation order (lane main-13 found x one weighted use short with the embedded wrap)
- lane near-55 (make why): retail wants x > flip (2891) > col and x < p1 (3056); x has 17 weighted
  refs over 289 (2352). Counting x0's wraps with x gives 3097 (above p1-p3) and spills col (670
  words); refs inside the column loop weigh 3, in the row loop 2, so x needs +4 or +5
- lane 70: the cell read written in both arms of the wrap test (a tail per branch) gives x 20
  refs over 293 (2730) and col retail's $t8, but EU goes to 166 words off; x = x0 in the for-init
  changes nothing. x would need 22 refs at that length (or flip 16)
- lane 88: cdk counts the same refs and lengths as 2.7.2 (x 17/289, flip 18/249, col 19/296), and
  JP's build (0x80028C38) has the same $t6/$t7/$t8, so the allocation order x > flip > col is
  in the source. Every x instruction of retail is already here, so the missing weight must be
  RTL that flow counts and a later pass removes (col's 2 extra refs are the col < cols guard that
  combine folds). Proof that the weight is the lever: x = x0 duplicated into both arms of y's ?:
  (comma, a probe only) gives x 22/299 = 2943 and retail's three registers in US. Ruled out
  (no hidden refs, or code changes): the wrap as ?: (x = c ? startX : x; x = c ? (x = startX) :
  x), a static inline wrap helper (a copy each, +3 words), x = x0 before the row loop or in the
  col for-init, x = x0 before ofs, "else x = x" (deleted before flow). The wrap embedded in the
  index (x 20/293) duplicates ofs and map as well; cdk then gives ofs $fp and does not cross-jump
  (EU 166). Permuter decl and temps, 25 min each: no state below the base. Open: a duplicated
  x tail that both compilers cross-jump, or an x use in a loop guard
================
*/
void Fld_DrawLayer( fldLayer_t *rec, s32 buf, u32 n )
{
    u32                 half;
    s32                 z;
    s32                 wrapX;
    s32                 wrapY;
    s32                 ofs;
    s32                 startX;
    s32                 startY;
    u32                 cols;
    u32                 rows;
    u16                 *map;
    u16                 *cell;
    fldTile_t           *tiles;
    POLY_FT4            *ft4;
    unk800E1140Entry_t  *entry;
    s32                 *depth;
    s32                 *count;
    u8                  *ft4Flag;
    DVECTOR             *pts;
    unk8012D288_t       *win;
    fldTile_t           *tile;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *topFlag;
    u32                 row;
    u32                 col;
    u32                 x0;
    u32                 x;
    u32                 y;
    u32                 id;
    u32                 flip;
    u16                 upper;
    s32                 size;
    u8                  r;
    u8                  g;
    u8                  b;

    half = n;
    n = n != 0;
    count = &D_8012D750[n][buf];
    entry = &D_800E1140[n].unk_4[*count];
    depth = &D_800E1140[n].unk_5004[*count];
    r = D_8011FB28.unk_6;
    g = D_8011FB28.unk_A;
    b = D_8011FB28.unk_E;
    ft4 = &D_800EB9D8[buf][0][D_8012D800[n][buf] + D_8012D780[n][buf]];
    ft4Flag = &D_80104F70[buf][0][D_8012D800[n][buf] + D_8012D780[n][buf]];
    top = &D_80106538[buf][0][D_8012DB00[n][buf] + D_8012DAA8[n][buf]];
    topFlag = &D_8010EB20[buf][0][D_8012DB00[n][buf] + D_8012DAA8[n][buf]];
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    wrapX = rec != D_80133DD8.unk_410->unk_24 ? rec->wrapX : 0;
    wrapY = rec != D_80133DD8.unk_410->unk_24 ? rec->wrapY : 0;
    startX = ( D_800D2E88[0] + rec->srcX ) / 16;
    startY = ( D_800D2E88[1] + rec->srcY ) / 16;
    if ( rec->flags & LAYERF_WINDOWS ) {
        z = half << 11;
        half = half >= 2;
        win = &D_8012D288[half];
        x0 = win->unk_0;
        y = win->unk_2;
        cols = win->unk_4;
        rows = win->unk_6;
        size = 16;
    } else {
        z = 0;
        half = 0;
        x0 = rec->tileX;
        y = rec->tileY;
        cols = rec->fineX ? FLD_VIEW_COLS + 1 : FLD_VIEW_COLS;
        rows = rec->fineY ? FLD_VIEW_ROWS + 1 : FLD_VIEW_ROWS;
        size = Gfx_IsViewMoved( rec->view ) ? 15 : 16;
    }
    if ( wrapX ) {
        for ( col = 0; x0 >= wrapX; col++ ) {
            x0 -= wrapX;
        }
        if ( col ) {
            x0 += startX;
        }
    }
    if ( wrapY ) {
        for ( row = 0; wrapY && y >= wrapY; row++ ) {
            y -= wrapY;
        }
        if ( row ) {
            y += startY;
        }
    }
    for ( row = 0; row < rows; row++, y++ ) {
        p0 = &pts[row * FLD_GRID_COLS] + half * 11;
        p1 = p0 + 1;
        p2 = p0 + FLD_GRID_COLS;
        p3 = p0 + FLD_GRID_COLS + 1;
        ofs = ( wrapY && y >= wrapY ? ( y = startY ) : y ) * rec->cols;
        x = x0;
        for ( col = 0; col < cols; col++, x++, p0++, p1++, p2++, p3++ ) {
            if ( wrapX && x >= wrapX ) {
                x = startX;
            }
            cell = &map[ofs + x];
            id = *cell;
            tile = &tiles[id & 0xFFF];
            flip = ( id & 0x1000 ) >> 12;
            upper = tile->upper;
            if ( ( id & 0xFFF ) && !( upper & 0x1000 ) ) {
                ft4->tpage = tile->tpage;
                ft4->clut = tile->clut;
                ft4->u0 = ft4->u2 = tile->u;
                setTileEdge( ft4->u1, ft4->u3, tile->u + size );
                ft4->v0 = ft4->v1 = tile->v;
                setTileEdge( ft4->v2, ft4->v3, tile->v + size );
                ft4->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                ft4->r0 = r;
                ft4->g0 = g;
                ft4->b0 = b;
                setTileXY4( ft4, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->unk_0[buf];
                    setcode( prim, 0x2C );
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    setTileEdge( prim->u1, prim->u3, tile->u + size );
                    prim->v0 = prim->v1 = tile->v;
                    setTileEdge( prim->v2, prim->v3, tile->v + size );
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2 + z;
                    if ( flip ) {
                        *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
        }
    }
    D_8012D780[n][buf] = ft4 - &D_800EB9D8[buf][0][D_8012D800[n][buf]];
    D_8012DAA8[n][buf] = top - &D_80106538[buf][0][D_8012DB00[n][buf]];
}
#else
INCLUDE_ASM("asm/main/nonmatchings/13CAC", Fld_DrawLayer);
#endif

/*
================
Fld_DrawLayerGlow

The layer drawing of Fld_DrawLayer with the glow of an area (D_800D2638): draws layer n's tile
rows (n 0: the scroll view, cols 20 or 21 by rows 14 or 15; n 1, 2: D_8012D288 window n - 1)
from the grid points rec->unk_3C into the pools after what they hold: the base tiles into
D_800EB9D8, the upper tiles into D_800E1140's quads (kind 0x2000, with their depth) or
D_80106538, and where the area D_800D2CC0.. (D_800D3054 x D_800D3040) differs from its source
(the map at D_800D2C8C.., or the halfwords in D_800D2540) a glowing copy of the source tile into
D_800F7F28. Ends with the new counts (D_8012D780, D_8012DAA8, D_8012D790)

Forms the bytes force (lane main-49):
- the stores go through the pool pointers themselves (ft4->, top->, semi->), not a prim copy:
  after the hit test's join a copy is no induction variable, and retail reduces every field
  store to one register per pool, 0x20 past it (as Fld_DrawLayer does without a join)
- the source cell as ( srcY + ( y - areaY ) ) * rec->unk_8 + ( srcX + ( x - areaX ) )
- dim before lit (local register choice for the D_800F7F28 index)
- half = n; n = n != 0, the reused parameter of Fld_DrawLayer (R30), and its setTileXY4 and
  setTileEdge; D_800D2540 is the shared buffer pointer, read as halfwords as 33EE8 does
================
*/
void Fld_DrawLayerGlow( fldLayer_t *rec, s32 buf, u32 n )
{
    u32                 half;
    u32                 col;
    u32                 row;
    s32                 z;
    u16                 *cell;
    u16                 *map;
    fldTile_t           *tiles;
    POLY_FT4            *ft4;
    POLY_FT4            *semi;
    unk800E1140Entry_t  *entry;
    s32                 *depth;
    s32                 *count;
    u8                  *ft4Flag;
    u32                 cols;
    u32                 rows;
    u8                  r;
    u8                  g;
    u8                  b;
    unk8012D288_t       *win;
    s32                 from0;
    s32                 from1;
    s32                 glow;
    s32                 areaX;
    s32                 areaY;
    s32                 srcX;
    s32                 srcY;
    s32                 areaW;
    s32                 areaH;
    fldTile_t           *tile;
    DVECTOR             *pts;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *semiFlag;
    u8                  *topFlag;
    u32                 x;
    u32                 y;
    u32                 id;
    u32                 alt;
    u32                 probe;
    u32                 flip;
    u32                 upper;
    s32                 size;
    u8                  hit;
    u8                  dim;
    u8                  lit;

    half = n;
    n = n != 0;
    count = &D_8012D750[n][buf];
    entry = &D_800E1140[n].unk_4[*count];
    depth = &D_800E1140[n].unk_5004[*count];
    glow = D_800D2638;
    ft4 = &D_800EB9D8[buf][0][D_8012D800[n][buf] + D_8012D780[n][buf]];
    ft4Flag = &D_80104F70[buf][0][D_8012D800[n][buf] + D_8012D780[n][buf]];
    top = &D_80106538[buf][0][D_8012DB00[n][buf] + D_8012DAA8[n][buf]];
    topFlag = &D_8010EB20[buf][0][D_8012DB00[n][buf] + D_8012DAA8[n][buf]];
    semi = &D_800F7F28[buf][0][D_8012D848[n][buf] + D_8012D790[n][buf]];
    semiFlag = &D_8010E1B8[buf][0][D_8012D848[n][buf] + D_8012D790[n][buf]];
    dim = 0x80 - glow;
    lit = glow;
    r = D_8011FB28.unk_6;
    g = D_8011FB28.unk_A;
    b = D_8011FB28.unk_E;
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    from0 = D_800D2630;
    from1 = D_800D2634;
    areaX = D_800D2CC0;
    areaY = D_800D2CC8;
    srcX = D_800D2C8C;
    srcY = D_800D2C90;
    areaW = D_800D3054;
    areaH = D_800D3040;
    if ( rec->flags & LAYERF_WINDOW0 ) {
        z = half << 10;
        half = half >= 2;
        win = &D_8012D288[half];
        cols = win->unk_4;
        rows = win->unk_6;
        size = 16;
    } else {
        z = 0;
        half = 0;
        cols = rec->fineX ? FLD_VIEW_COLS + 1 : FLD_VIEW_COLS;
        rows = rec->fineY ? FLD_VIEW_ROWS + 1 : FLD_VIEW_ROWS;
        size = Gfx_IsViewMoved( rec->view ) ? 15 : 16;
    }
    if ( rec->flags & LAYERF_WINDOW0 ) {
        y = win->unk_2;
    } else {
        y = rec->tileY;
    }
    for ( row = 0; row < rows; row++, y++ ) {
        p0 = &pts[row * FLD_GRID_COLS] + half * 11;
        p1 = p0 + 1;
        p2 = p0 + FLD_GRID_COLS;
        p3 = p0 + FLD_GRID_COLS + 1;
        if ( rec->flags & LAYERF_WINDOW0 ) {
            x = win->unk_0;
        } else {
            x = rec->tileX;
        }
        cell = &map[y * rec->cols + x];
        for ( col = 0; col < cols; col++, x++, p0++, p1++, p2++, p3++, cell++ ) {
            hit = 0;
            id = *cell;
            tile = &tiles[id & 0xFFF];
            flip = ( id & 0x1000 ) >> 12;
            upper = tile->upper;
            if ( glow != 0 && y >= areaY && y < areaY + areaH && x >= areaX && x < areaX + areaW ) {
                if ( from1 >= 0 && from0 >= 0 ) {
                    alt = map[( srcY + ( y - areaY ) ) * rec->cols + ( srcX + ( x - areaX ) )];
                    probe = alt;
                } else {
                    alt = ( (u16 *)D_800D2540 )[( y - areaY ) * areaW + ( x - areaX )];
                    probe = id;
                    if ( from1 < 0 ) {
            probe = alt;
            dim = glow;
            lit = 0x80 - glow;
                    }
                }
                if ( id != alt && ( ( probe & 0x8000 ) || ( id & 0x8000 ) ) ) {
                    hit = 1;
                }
            }
            if ( ( id & 0xFFF ) && !( upper & 0x1000 ) ) {
                if ( hit ) {
                    ft4->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                } else {
                    ft4->tpage = tile->tpage;
                }
                ft4->clut = tile->clut;
                ft4->u0 = ft4->u2 = tile->u;
                setTileEdge( ft4->u1, ft4->u3, tile->u + size );
                ft4->v0 = ft4->v1 = tile->v;
                setTileEdge( ft4->v2, ft4->v3, tile->v + size );
                ft4->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                ft4->r0 = hit ? dim : r;
                ft4->g0 = hit ? dim : g;
                ft4->b0 = hit ? dim : b;
                setTileXY4( ft4, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->unk_0[buf];
                    setcode( prim, 0x2C );
                    if ( hit ) {
            prim->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            prim->tpage = tile->tpage;
                    }
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    setTileEdge( prim->u1, prim->u3, tile->u + size );
                    prim->v0 = prim->v1 = tile->v;
                    setTileEdge( prim->v2, prim->v3, tile->v + size );
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = hit ? dim : r;
                    prim->g0 = hit ? dim : g;
                    prim->b0 = hit ? dim : b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2 + z;
                    if ( flip ) {
            *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
            if ( hit ) {
                tile = &tiles[alt & 0xFFF];
                semi->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                semi->clut = tile->clut;
                flip = ( alt & 0x1000 ) >> 12;
                semi->u0 = semi->u2 = tile->u;
                setTileEdge( semi->u1, semi->u3, tile->u + size );
                semi->v0 = semi->v1 = tile->v;
                setTileEdge( semi->v2, semi->v3, tile->v + size );
                semi->r0 = semi->g0 = semi->b0 = lit;
                setTileXY4( semi, p0, p1, p2, p3 );
                semi++;
                *semiFlag++ = flip;
                if ( tile->upper & 0xFFF ) {
                    tile = &tiles[tile->upper & 0xFFF];
                    semi->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    semi->clut = tile->clut;
                    semi->u0 = semi->u2 = tile->u;
                    setTileEdge( semi->u1, semi->u3, tile->u + size );
                    semi->v0 = semi->v1 = tile->v;
                    setTileEdge( semi->v2, semi->v3, tile->v + size );
                    semi->r0 = semi->g0 = semi->b0 = lit;
                    setTileXY4( semi, p0, p1, p2, p3 );
                    semi++;
                    *semiFlag++ = flip;
                }
            }
        }
    }
    D_8012D780[n][buf] = ft4 - &D_800EB9D8[buf][0][D_8012D800[n][buf]];
    D_8012DAA8[n][buf] = top - &D_80106538[buf][0][D_8012DB00[n][buf]];
    D_8012D790[n][buf] = semi - &D_800F7F28[buf][0][D_8012D848[n][buf]];
}

/*
================
Fld_DrawWorldLayer

The layer drawing of Fld_DrawLayer for the world map (D_800D2FB4): D_800D2C6A columns by
D_800D2C78 rows of the grid, with 15-texel tiles, the map wrapping every 256 tiles, and with
D_800D2FB4 bit 7 only the cells the mask D_8012D108.unk_70 lets through. No tile is flipped:
flip stays 0, kept in a variable as in its sibling

flip must be a u32 set once per cell: as u8 or s32 GCC folds the 0 into some of its uses. The
locals are declared in the order of retail's stack homes for the spilled ones (y, ofs, masked,
map, tiles, count, pts at sp+0x10..0x40)
================
*/
void Fld_DrawWorldLayer( fldLayer_t *rec, s32 buf, s32 layer )
{
    u32                 y;
    s32                 ofs;
    s32                 masked;
    u16                 *map;
    fldTile_t           *tiles;
    fldTile_t           *tile;
    s32                 *count;
    DVECTOR             *pts;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *ft4;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *ft4Flag;
    u8                  *topFlag;
    unk800E1140Entry_t  *entry;
    s32                 *depth;
    u8                  *mask;
    u32                 row;
    u32                 col;
    u32                 x;
    u32                 id;
    u16                 upper;
    u32                 flip;
    u8                  r;
    u8                  g;
    u8                  b;

    count = &D_8012D750[layer][buf];
    entry = &D_800E1140[layer].unk_4[*count];
    depth = &D_800E1140[layer].unk_5004[*count];
    ft4 = &D_800EB9D8[buf][0][D_8012D800[layer][buf]];
    ft4Flag = &D_80104F70[buf][0][D_8012D800[layer][buf]];
    top = &D_80106538[buf][0][D_8012DB00[layer][buf]];
    topFlag = &D_8010EB20[buf][0][D_8012DB00[layer][buf]];
    mask = D_8012D108.unk_70;
    r = D_8011FB28.unk_6;
    g = D_8011FB28.unk_A;
    b = D_8011FB28.unk_E;
    y = rec->tileY;
    masked = D_800D2FB4 & WORLDF_FLYING;
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    for ( row = 0; row < D_800D2C78; row++, y++ ) {
        x = rec->tileX;
        p0 = &pts[row * D_800D2C70];
        p1 = p0 + 1;
        p2 = p0 + D_800D2C70;
        p3 = p2 + 1;
        ofs = ( y & 0xFF ) * rec->cols;
        for ( col = 0; col < D_800D2C6A; col++, x++, p0++, p1++, p2++, p3++ ) {
            if ( masked && !*mask++ ) {
                continue;
            }
            id = map[ofs + ( x & 0xFF )] & 0xFFF;
            tile = &tiles[id];
            upper = tile->upper;
            flip = 0;
            if ( id && !( upper & 0x1000 ) ) {
                prim = ft4;
                prim->tpage = tile->tpage;
                prim->clut = tile->clut;
                prim->u0 = prim->u2 = tile->u;
                prim->u1 = prim->u3 = tile->u + 15;
                prim->v0 = prim->v1 = tile->v;
                prim->v2 = prim->v3 = tile->v + 15;
                prim->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                prim->r0 = r;
                prim->g0 = g;
                prim->b0 = b;
                setTileXY4( prim, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[tile->upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->unk_0[buf];
                    setcode( prim, 0x2C );
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2;
                    if ( flip ) {
                        *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
        }
    }
    D_8012D780[layer][buf] = ft4 - &D_800EB9D8[buf][0][D_8012D800[layer][buf]];
    D_8012DAA8[layer][buf] = top - &D_80106538[buf][0][D_8012DB00[layer][buf]];
}

/* Copies the screen point d into the x and y of grid vertex v (invented name, R7). Retail moves
   it as one word (lw/sw), reading d from its stack slot */
// RULE-EXCEPTION: R4, decision K: a DVECTOR copied as one word into an SVECTOR's vx, vy.
// Measured in Fld_ProjectLayer (retail 0x39C bytes): halfword assignments (v->vx = d.vx, v->vy =
// d.vy) give 0x3C0 bytes, a DVECTOR assignment 0x3B4 (lwl/lwr); with d a union of DVECTOR and
// u_long (and the vertices a union of SVECTOR and u_long) GCC keeps d in a register and builds
// it with and/or (0x3E8 bytes, sweep of 2026-11-27)
#define setVertexXY( v, d )     ( *(u_long *)&( v )->vx = *(u_long *)&( d ) )

/*
================
Fld_ProjectLayer

Projects the layer grid of a D_80120280 record (D_800D2C70 columns by D_800D2C78 rows, 16 apart,
centred on D_800D3064 x D_800D3066 and moved by unk_18/unk_1A) into the screen points at unk_3C,
once after its unk_38 word was set. With D_800D2FB4 bit 7 the rows follow a sine wave
================
*/
void Fld_ProjectLayer( fldLayer_t *rec, s32 index )
{
    DVECTOR pos;
    SVECTOR *v;
    DVECTOR *sxy;
    u32     i;
    u32     j;
    s32     w;
    u32     h;
    s16     x0;

    if ( !rec->grid->dirty ) {
        return;
    }
    rec->grid->dirty = 0;
    sxy = rec->gridXY;
    v = rec->grid->pts;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & WORLDF_FLYING ) {
            w = D_800D2C70;
            h = D_800D2C78 + 1;
            x0 = -D_800D3064 / 2 - rec->fineX;
            pos.vx = x0;
            for ( i = 0; i < h; i++ ) {
                pos.vy = -rsin( 0x400 - ( ( i * 16 - rec->fineY ) * ( 0x400 / D_800D3058 ) >> 4 ) )
                         * D_800D3066 / 4096 + D_800D3066 / 2 - 24;
                pos.vx = x0;
                for ( j = 0; j < w; j++, v++, sxy++ ) {
                    setVertexXY( v, pos );
                    gte_ldv0( v );
                    gte_rtps();
                    pos.vx += 16;
                    gte_stsxy( sxy );
                }
            }
        } else {
            w = D_800D2C70;
            h = D_800D2C78 + 1;
            pos.vy = -D_800D3066 / 2 - rec->fineY;
            x0 = -D_800D3064 / 2 - rec->fineX;
            pos.vx = x0;
            for ( i = 0; i < h; i++ ) {
                pos.vx = x0;
                for ( j = 0; j < w; j++, v++, sxy++ ) {
                    setVertexXY( v, pos );
                    gte_ldv0( v );
                    gte_rtps();
                    pos.vx += 16;
                    gte_stsxy( sxy );
                }
                pos.vy += 16;
            }
        }
    } else if ( !( rec->flags & LAYERF_WINDOWS ) ) {
        w = D_800D2C70;
        h = D_800D2C78;
        pos.vy = -D_800D3066 / 2 - rec->fineY;
        x0 = -D_800D3064 / 2 - rec->fineX;
        pos.vx = x0;
        for ( i = 0; i < h; i++ ) {
            pos.vx = x0;
            for ( j = 0; j < w; j++, v++, sxy++ ) {
                setVertexXY( v, pos );
                gte_ldv0( v );
                gte_rtps();
                pos.vx += 16;
                gte_stsxy( sxy );
            }
            pos.vy += 16;
        }
    }
}

/*
================
Fld_RedrawWindows
================
*/
void Fld_RedrawWindows( fldLayer_t *rec )
{
    rec->flags |= LAYERF_WINDOW_DIRTY;
}

/*
================
Fld_PlaceWindowGrid

Places the grid points of layer rec (frame buffer buf) under the D_8012D288 windows its flags 0x10000 and
0x20000 show, and draws them (Fld_DrawLayer); flags 0xC0000000 then say whether any was. Does
nothing while the geometry offset is held (D_800D2C50 bit 29 with D_801136AC 13)
================
*/
void Fld_PlaceWindowGrid( fldLayer_t *rec, s32 buf )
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
    if ( rec->flags & LAYERF_WINDOW0 ) {
        win = &D_8012D288[0];
        w = win->unk_4 + 1;
        h = win->unk_6 + 1;
        y = D_80134268.screenY + win->unk_A;
        for ( row = 0; row < h; y += 16, row++ ) {
            pt = &rec->gridXY[row * 22];
            x = D_80134268.screenX + win->unk_8;
            for ( col = 0; col < w; col++, pt++ ) {
                pt->vx = x;
                x += 16;
                pt->vy = y;
            }
        }
        Fld_DrawLayer( rec, buf, 1 );
        n++;
        Fld_SetCullBounds();
    }
    if ( rec->flags & LAYERF_WINDOW1 ) {
        win = &D_8012D288[1];
        w = win->unk_4 + 1;
        h = win->unk_6 + 1;
        y = D_80134268.screenY + win->unk_A;
        for ( row = 0; row < h; y += 16, row++ ) {
            pt = &rec->gridXY[row * 22] + 11;
            x = D_80134268.screenX + win->unk_8;
            for ( col = 0; col < w; col++, pt++ ) {
                pt->vx = x;
                x += 16;
                pt->vy = y;
            }
        }
        Fld_DrawLayer( rec, buf, 2 );
        n++;
        Fld_SetCullBounds();
    }
    if ( n != 0 ) {
        rec->flags |= LAYERF_DRAWN;
    } else {
        rec->flags &= ~LAYERF_DRAWN;
    }
}

/*
================
Fld_PlaceWindows

Places the outline and the box of both D_8012D288 windows (sizes in 16-pixel units), moved by
the screen offset of the settings, in both frame buffers
================
*/
void Fld_PlaceWindows( void )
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
            line->x0 = line->x3 = line->x4 = win->unk_8 + D_80134268.screenX;
            line->x1 = line->x2 = win->unk_8 + D_80134268.screenX + win->unk_4 * 16;
            line->y0 = line->y1 = line->y4 = win->unk_A + D_80134268.screenY;
            line->y2 = line->y3 = win->unk_A + D_80134268.screenY + win->unk_6 * 16;
            box->x0 = box->x2 = win->unk_8 + D_80134268.screenX;
            box->x1 = box->x3 = win->unk_8 + D_80134268.screenX + win->unk_4 * 16;
            box->y0 = box->y1 = win->unk_A + D_80134268.screenY;
            box->y2 = box->y3 = win->unk_A + D_80134268.screenY + win->unk_6 * 16;
        }
    }
}

/*
================
Fld_UpdateLayers

On the scratchpad stack: fades each layer of D_80120280 in or out (unk_1E, by flag 0x20000000),
places its scroll (unk_14..unk_1A) and, when the view has moved (Gfx_IsViewMoved, flags 0x40) or
a redraw is due for this frame buffer, draws it (Fld_DrawWorldLayer, Fld_DrawLayerGlow or Fld_DrawLayer)
and keeps its counts; then the D_8012D288 windows of layer 1 (Fld_PlaceWindowGrid). Returns arg0
================
*/
s32 Fld_UpdateLayers( s32 arg0 )
{
    fldLayer_t *rec;
    s32 buf;
    s32 i;
    s32 x;
    s32 y;

    if ( !( D_800D2C50 & 0x40000000 ) ) {
        D_800D2F04 = SetSp( 0x1F8003C0 );
        buf = D_80104F00.unk_8;
        if ( D_800D2638 != 0 ) {
            func_8004CEF8();
        }
        for ( rec = D_80120280, i = 0; i < D_800D2D14; i++, rec++ ) {
            if ( rec->flags & LAYERF_FADE_OUT ) {
                if ( rec->bright == 0 ) {
                    goto off;
                }
                rec->bright -= 8;
            } else if ( rec->bright < 0x80 ) {
                rec->bright += 8;
            }
            if ( rec->bright != 0 && ( rec->flags & LAYERF_DRAWN ) == LAYERF_DRAWN ) {
                x = rec->scrollX;
                if ( x < 0 ) {
                    x = rec->cols * 16 + x % ( rec->cols * 16 );
                }
                y = rec->scrollY;
                if ( y < 0 ) {
                    y = rec->rows * 16 + y % ( rec->rows * 16 );
                }
                rec->tileX = ( x + rec->srcX ) >> 4;
                rec->tileY = ( y + rec->srcY ) >> 4;
                rec->fineX = ( rec->srcX + x ) & 0xF;
                rec->fineY = ( rec->srcY + y ) & 0xF;
                if ( Gfx_IsViewMoved( rec->view ) ) {
                    if ( !( rec->flags & LAYERF_MOVED ) ) {
                        rec->flags |= LAYERF_DIRTY;
                    }
                    D_800D2F48 = 15;
                    rec->flags |= LAYERF_MOVED;
                } else {
                    if ( rec->flags & LAYERF_MOVED ) {
                        rec->flags |= LAYERF_DIRTY;
                    }
                    D_800D2F48 = 16;
                    rec->flags &= ~LAYERF_MOVED;
                }
                if ( rec->flags & ( LAYERF_DIRTY_BUF << buf ) ) {
                    Gfx_SetView( rec->view );
                    rec->flags |= 0x10 << buf;
                    Fld_ProjectLayer( rec, i );
                    if ( !( rec->flags & LAYERF_WINDOWS ) ) {
                        D_8012D750[i][buf] = 0;
                        D_8012D780[i][buf] = 0;
                        D_8012DAA8[i][buf] = 0;
                        D_8012D790[i][buf] = 0;
                        if ( D_800D2FB4 ) {
                            Fld_DrawWorldLayer( rec, buf, i );
                        } else if ( D_800D2638 ) {
                            Fld_DrawLayerGlow( rec, buf, i );
                        } else {
                            Fld_DrawLayer( rec, buf, i );
                        }
                        D_8012D800[i + 1][buf] = D_8012D780[i][buf];
                        D_8012DB00[i + 1][buf] = D_8012DAA8[i][buf];
                        D_8012D848[i + 1][buf] = D_8012D790[i][buf];
                    }
                }
                rec->flags &= ~( LAYERF_DIRTY_BUF << buf );
            } else {
            off:
                D_8012D750[i][buf] = 0;
            }
            D_800E1140[i].unk_0 = D_8012D750[i][buf];
        }
        if ( D_80120280[1].flags & LAYERF_WINDOW_DIRTY ) {
            Fld_PlaceWindowGrid( &D_80120280[1], buf );
            D_80120280[1].flags &= ~( LAYERF_WINDOW_DIRTY_BUF << buf );
        }
        if ( D_80120280[1].flags & LAYERF_WINDOWS ) {
            D_800E1140[1].unk_0 = D_8012D750[1][buf];
        }
        SetSp( D_800D2F04 );
    }
    return arg0;
}

/*
================
Fld_AddWindow

Adds the outline of window i to ots[2] and its box, in the background colour of the first draw
environment, to ot (to ots[2] without one), for frame buffer buf
================
*/
void Fld_AddWindow( u_long *ot, u_long *ots, s32 buf, s32 i )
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

/*
================
Fld_AddLayers

Adds the layers of D_80120280 that are lit and drawn (flags 0xC0000000) to the OT pair of their
rectangle, ot[unk_44 * 2] and the one after it (a primitive whose flag byte, less bit 0x80, is
set goes to the second): the textured quads of D_800EB9D8 last to first at entry 0x1F9, the
semi-transparent ones of D_800F7F28 at entry 1, and those of D_80106538 at 0x1F8 (flag 0x80) or
2. The window outlines (Fld_AddWindow) go first: the one D_800D26F4 names, and a windowed
layer's own while D_800D2D8C is set; without D_800D2D8C, or with D_800D26F4, a windowed layer
is not drawn
================
*/
void Fld_AddLayers( u_long **ot, s32 buf )
{
    s32             i;
    fldLayer_t   *rec;
    u_long          *ots;
    u_long          *ot0;
    u_long          *ot1;
    POLY_FT4        *prim;
    u8              *flag;
    s32             j;
    s32             n;

    ots = ot[4];
    if ( D_800D26F4 != 0 ) {
        Fld_AddWindow( NULL, ots, buf, D_800D26F4 - 1 );
    }
    for ( rec = D_80120280, i = 0; i < D_800D2D14; i++, rec++ ) {
        if ( rec->bright == 0 || ( rec->flags & LAYERF_DRAWN ) != LAYERF_DRAWN ) {
            continue;
        }
        ot0 = ot[rec->otPair * 2];
        ot1 = ot[rec->otPair * 2 + 1];
        if ( rec->flags & LAYERF_WINDOWS ) {
            if ( D_800D2D8C == 0 || D_800D26F4 != 0 ) {
                continue;
            }
            if ( rec->flags & LAYERF_WINDOW0 ) {
                Fld_AddWindow( &ot0[0x1FA], ots, buf, 0 );
            }
            if ( rec->flags & LAYERF_WINDOW1 ) {
                Fld_AddWindow( &ot0[0x1FA], ots, buf, 1 );
            }
        }
        prim = &D_800EB9D8[buf][0][D_8012D800[i][buf]] + D_8012D780[i][buf] - 1;
        flag = &D_80104F70[buf][0][D_8012D800[i][buf]] + D_8012D780[i][buf] - 1;
        n = D_8012D780[i][buf];
        for ( j = 0; j < n; j++, prim--, flag-- ) {
            if ( *flag ) {
                addPrim( &ot1[0x1F9], prim );
            } else {
                addPrim( &ot0[0x1F9], prim );
            }
        }
        n = D_8012D790[i][buf];
        prim = &D_800F7F28[buf][0][D_8012D848[i][buf]];
        flag = &D_8010E1B8[buf][0][D_8012D848[i][buf]];
        for ( j = 0; j < n; j++, prim++, flag++ ) {
            if ( *flag ) {
                addPrim( &ot1[1], prim );
            } else {
                addPrim( &ot0[1], prim );
            }
        }
        n = D_8012DAA8[i][buf];
        prim = &D_80106538[buf][0][D_8012DB00[i][buf]];
        flag = &D_8010EB20[buf][0][D_8012DB00[i][buf]];
        for ( j = 0; j < n; j++, prim++, flag++ ) {
            if ( *flag & 0x80 ) {
                if ( *flag & 0x7F ) {
                    addPrim( &ot1[0x1F8], prim );
                } else {
                    addPrim( &ot0[0x1F8], prim );
                }
            } else {
                if ( *flag & 0x7F ) {
                    addPrim( &ot1[2], prim );
                } else {
                    addPrim( &ot0[2], prim );
                }
            }
        }
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: same calls and CFG. Retail forms &D_80120240.unk_1C first and derives the move
// and turn pointers from it (- 0x1C, - 0xC), reads x through it, and has an 8-byte larger frame
// (a dead pseudo); s16 and s32 x/y, direct members and pointer locals tried.
// Lane 100: an fldShake_t *shake = &D_80120240.unk_1C set first, with x = shake->half.step and
// shake->half.step = shake->half.step == 0 ? shake->half.start : shake->half.step - 1, gives
// retail's prologue and frame (48) and leaves 34 words: the countdown results land in v1, not v0,
// and shake gets a1 (global-alloc gives the x copy a0 first). EU has no such pointer (it bases
// everything on &D_80120240), so the pointer is US-only and not taken. The permuter (1200 s,
// best 345 of 1115) only got closer with a do { } while ( 0 ) around the second countdown.
/*
================
Fld_StepViewMotion

Steps the screen shake and moves and turns the view by D_80120240, unless D_800D2C50 has bit 2,
29 or 30 set; each change redraws (Fld_RedrawLayers)
================
*/
void Fld_StepViewMotion( void )
{
    VECTOR          *move;
    SVECTOR         *turn;
    view_t   *view;
    s32             x;
    s32             y;

    view = &D_8012CD38;
    move = &D_80120240.move;
    turn = &D_80120240.turn;
    x = D_80120240.shakeX.half.step;
    y = D_80120240.shakeY.half.step;
    if ( D_800D2C50 & 0x60000004 ) {
        return;
    }
    D_80120240.shakeX.half.step = x ? x - 1 : D_80120240.shakeX.half.start;
    D_80120240.shakeY.half.step = D_80120240.shakeY.half.step ? D_80120240.shakeY.half.step - 1
                                                                : D_80120240.shakeY.half.start;
    if ( ( D_80120240.shakeX.word == 0 && x != D_80120240.shakeX.half.step )
         || ( D_80120240.shakeY.word == 0 && y != D_80120240.shakeY.half.step ) ) {
        Fld_RedrawLayers( 60 );
    }
    if ( move->vx || move->vy || move->vz ) {
        Gfx_MoveView( view, move->vx, move->vy, move->vz );
        Fld_RedrawLayers( 60 );
    }
    if ( turn->vx || turn->vy || turn->vz ) {
        Gfx_TurnView( view, turn->vx, turn->vy, turn->vz );
        Fld_RedrawLayers( 60 );
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/13CAC", Fld_StepViewMotion);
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
Fld_InitAnim

Sets rec up from resource id: the four sections (none while arg2 < 0), flags with bit 0 cleared,
arg3 and 0x2000 set
================
*/
void Fld_InitAnim( unkActorAnim_t *rec, s32 id, s32 arg2, s32 arg3, s32 flags, s32 arg5 )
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
        rec->unk_4 = (unkActorAnimRec_t *)&res->unk_10[res->unk_0[1]];
        rec->unk_8 = (unkActorAnimPart_t *)&res->unk_10[res->unk_0[2]];
        rec->unk_C = (unkActorAnimCell_t *)&res->unk_10[res->unk_0[3]];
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
                   view_t *view )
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
        trans.vz = view->trans.vz + z - D_800D2EE8;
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
    v.vx = D_800C7620[D_80120240.shakeX.half.step] + ( x + (s16)( D_80134268.screenX + SCREEN_CENTRE_X ) );
    v.vy = D_800C7620[D_80120240.shakeY.half.step] + ( y + dy + (s16)( D_80134268.screenY + SCREEN_CENTRE_Y ) );
    p->x0 = xy[0].vx + v.vx;
    p->y0 = xy[0].vy + v.vy;
    p->x1 = xy[1].vx + v.vx;
    p->y1 = xy[1].vy + v.vy;
    p->x2 = xy[2].vx + v.vx;
    p->y2 = xy[2].vy + v.vy;
    p->x3 = xy[3].vx + v.vx;
    p->y3 = xy[3].vy + v.vy;
    y0 = xy[0].vy + y + ( cy = D_80134268.screenY + SCREEN_CENTRE_Y );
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
                   view_t *view )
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
        trans.vz = view->trans.vz + z - D_800D2EE8;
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
    v.vx = D_800C7620[D_80120240.shakeX.half.step] + ( x + (s16)( D_80134268.screenX + SCREEN_CENTRE_X ) );
    v.vy = D_800C7620[D_80120240.shakeY.half.step] + ( y + dy + (s16)( D_80134268.screenY + SCREEN_CENTRE_Y ) );
    p->x0 = xy[0].vx + v.vx;
    p->y0 = xy[0].vy + v.vy;
    p->x1 = xy[2].vx + v.vx;
    p->y1 = xy[2].vy + v.vy;
    y0 = xy[0].vy + y + ( cy = D_80134268.screenY + SCREEN_CENTRE_Y );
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
void func_8002BE88( unkActorAnim_t *anim, s32 n, s32 dy, s32 project, view_t *view )
{
    unk800E1140_t *list;
    POLY_FT4 *p;
    s32 *z;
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
        x = anim->unk_26.vx;
        y = anim->unk_26.vy;
        p = &list->unk_4[i].unk_0[D_80104F00.unk_8];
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

/*
================
func_8002C0F8

Steps anim (the frame unk_1A of entry unk_14 while the hold unk_18 runs out; unk_1C loops) and
queues its cell's quads in D_800E1140[unk_1D / 2] (odd unk_1D: 0x200 deeper). Up to three passes:
the anim, then copies at the D_8012D288 windows 1 and 2 (flags 0x4000, 0x8000). Flag 2 with a
moving view goes through the GTE; flag 4 cuts the cell into 1-pixel strips (rows or columns by
|unk_21|) that wave with rsin (or D_80106460); flag 0x20 places the D_800D3070 line from
D_800D2CA0 instead. Returns 1 when unk_1C runs out (with unk_18 0x8000)
================
*/
s32 func_8002C0F8( unkActorAnim_t *anim, s32 y, s32 id, view_t *view )
{
    s32                 amp;
    s32                 count;
    s32                 n;
    s32                 pass;
    s32                 half;
    s32                 orig;
    unkActorAnimRec_t   *rec;
    unkActorAnimPart_t  *part;
    unkActorAnimCell_t  *cell;
    unkActorAnimCell_t  *cell0;
    unk800E1140_t       *list;
    unk800E1140Entry_t  *entry;
    s16                 project;
    s16                 f2;
    s16                 f1;
    s16                 f8;
    s16                 f20;
    s16                 dir;
    s16                 f100;
    s16                 f200;
    s16                 f400;
    s16                 f800;
    view_t       *cur;
    unk8012D288_t       *w;
    s16                 x;
    s16                 yy;
    s16                 z;
    u16                 flags;
    unkActorAnimEntry_t *e;
    s32                 *depth;
    s32                 i;
    s32                 j;
    s32                 sx;
    s32                 sy;
    s32                 a;
    POLY_FT4            *poly;
    DVECTOR             *c0;
    DVECTOR             *c1;
    DVECTOR             *c2;
    DVECTOR             *c3;
    DVECTOR             xy[4];
    // R36: declared, unused; EU (cdk) keeps the same 0x10 (make eucheck: source)
    VECTOR              vec;
    SVECTOR             sv[4];

    if ( view != NULL ) {
        cur = view;
    } else {
        cur = &D_8012CD38;
    }
    project = 0;
    if ( Gfx_IsViewMoved( cur )
         || ( D_80120240.shakeX.half.start | D_80120240.shakeY.half.start ) != 0
         || id != -1 || D_800D2EE8 != 0 ) {
        project = 1;
    }
    n = anim->unk_1D;
    orig = n;
    if ( anim->unk_10 == 900 ) {
        func_8002BE88( anim, n, y, project, cur );
        return 0;
    }
    e = &anim->unk_0[anim->unk_14];
    if ( anim->unk_18 == 0 ) {
        if ( ++anim->unk_1A >= e->unk_0 ) {
            anim->unk_1A = 0;
            if ( anim->unk_1C != 0 && --anim->unk_1C == 0 ) {
                return 1;
            }
        }
        rec = &anim->unk_4[e->unk_2 + anim->unk_1A];
        if ( rec->unk_2 != 0xFFFF ) {
            part = &anim->unk_8[rec->unk_2];
            cell = &anim->unk_C[part->unk_2];
        }
        anim->unk_18 = rec->unk_0;
    } else {
        rec = &anim->unk_4[e->unk_2 + anim->unk_1A];
        if ( rec->unk_2 != 0xFFFF ) {
            part = &anim->unk_8[rec->unk_2];
            cell = &anim->unk_C[part->unk_2];
        }
    }
    x = anim->unk_26.vx;
    yy = anim->unk_26.vy;
    z = anim->unk_26.vz;
    flags = anim->unk_16;
    f2 = flags & 2;
    f1 = flags & 1;
    f8 = flags & 8;
    f20 = flags & 0x20;
    f100 = flags & 0x100;
    f200 = flags & 0x200;
    f400 = flags & 0x400;
    f800 = flags & 0x800;
    for ( pass = 0; pass < 3; pass++ ) {
        if ( pass == 1 ) {
            if ( !( anim->unk_16 & 0x4000 ) ) {
                continue;
            }
        } else if ( pass == 2 ) {
            if ( !( anim->unk_16 & 0x8000 ) ) {
                continue;
            }
        }
        if ( pass != 0 ) {
            cell = cell0;
            n = 2;
            w = &D_8012D288[pass - 1];
            x = w->unk_C;
            yy = w->unk_E;
            z = anim->unk_26.vz;
            if ( orig & 1 ) {
                n = 3;
            }
            project = 0;
        } else {
            cell0 = cell;
            if ( !( anim->unk_16 & 0x2000 ) ) {
                continue;
            }
        }
        half = n / 2;
        n %= 2;
        list = &D_800E1140[half];
        entry = &list->unk_4[list->unk_0];
        depth = &list->unk_5004[list->unk_0];
        if ( view != NULL ) {
            sx = cur->scale.vx;
            if ( f1 ) {
                sx = -sx;
            }
            sy = cur->scale.vy;
        } else {
            sx = 0x1000;
            if ( f1 ) {
                sx = -0x1000;
            }
            sy = 0x1000;
        }
        if ( rec->unk_2 == 0xFFFF ) {
            count = 0;
        } else if ( ( flags & 4 ) ) {
            dir = abs( anim->unk_21 );
            if ( anim->unk_21 >= 0 ) {
                count = cell->unk_5;
            } else {
                count = cell->unk_4;
            }
            amp = anim->unk_24 <= anim->unk_22 / 3 ? anim->unk_24 : anim->unk_22 / 3;
            if ( anim == &D_80133DD8.unk_410->unk_28 && D_80133DD8.unk_410->unk_F4 == 2 ) {
                count = 0;
            }
        } else {
            count = part->unk_0;
        }
        for ( i = 0; i < count; i++, entry++, depth++ ) {
            poly = &entry->unk_0[D_80104F00.unk_8];
            if ( ( cell->unk_18 & 2 ) || ( flags & 0x10 ) ) {
                setcode( poly, 0x2E );
            } else {
                setcode( poly, 0x2C );
            }
            if ( f800 ) {
                poly->r0 = poly->g0 = poly->b0 = 0x50;
            } else if ( f8 ) {
                setRGB0( poly, anim->unk_1E, anim->unk_1F, anim->unk_20 );
            } else {
                setRGB0( poly, D_8011FB28.unk_6, D_8011FB28.unk_A, D_8011FB28.unk_E );
            }
            if ( anim->unk_10 >= 104 && anim->unk_10 <= 106 ) {
                if ( ( flags & 0x10 ) ) {
                    poly->tpage = GetTPage( 1, 1, 0x140, 0x100 );
                } else {
                    poly->tpage = GetTPage( 1, 0, 0x140, 0x100 );
                }
                poly->clut = GetClut( 0, 0x1EB );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = cell->unk_4;
                poly->v0 = poly->v1 = 0;
                poly->v2 = poly->v3 = cell->unk_5;
            } else {
                if ( ( flags & 0x10 ) ) {
                    poly->tpage = ( cell->unk_6 & ~0x60 ) | 0x20;
                } else {
                    poly->tpage = cell->unk_6;
                }
                poly->clut = cell->unk_2;
                poly->u0 = poly->u2 = cell->unk_0;
                poly->u1 = poly->u3 = cell->unk_0 + cell->unk_4;
                poly->v0 = poly->v1 = cell->unk_1;
                poly->v2 = poly->v3 = cell->unk_1 + cell->unk_5;
            }
            c0 = &cell->unk_8[0];
            c1 = &cell->unk_8[1];
            c2 = &cell->unk_8[2];
            c3 = &cell->unk_8[3];
            if ( f2 && project ) {
                Gfx_SetViewOwnScale( cur );
                sv[0].vx = x + ( ( cell->unk_8[0].vx * sx ) >> 12 );
                sv[1].vx = x + ( ( cell->unk_8[1].vx * sx ) >> 12 );
                sv[2].vx = x + ( ( cell->unk_8[2].vx * sx ) >> 12 );
                sv[0].vy = yy + ( ( cell->unk_8[0].vy * sy ) >> 12 );
                sv[1].vy = yy + ( ( cell->unk_8[1].vy * sy ) >> 12 );
                sv[2].vy = yy + ( ( cell->unk_8[2].vy * sy ) >> 12 );
                sv[0].vz = sv[1].vz = sv[2].vz = y;
                gte_ldv3( &sv[0], &sv[1], &sv[2] );
                gte_rtpt();
                sv[3].vx = x + ( ( cell->unk_8[3].vx * sx ) >> 12 );
                sv[3].vy = yy + ( ( cell->unk_8[3].vy * sy ) >> 12 );
                sv[3].vz = y;
                gte_stsxy3_ft4( poly );
                gte_ldv0( &sv[3] );
                gte_rtps();
                *depth = n ? 0x3F7 : 0x1F7;
                if ( pass ) {
                    *depth += pass << 11;
                }
                gte_stsxy( &poly->x3 );
            } else {
                if ( ( flags & 4 ) ) {
                    switch ( dir ) {
                    case 0:
                        poly->v2 = poly->v3 = poly->v0 + i;
                        poly->v0 = poly->v1 = poly->v0 + i;
                        xy[0].vy = xy[1].vy = ( ( c0->vy + i ) * sy ) >> 12;
                        xy[2].vy = xy[3].vy = ( ( c0->vy + ( i + 1 ) ) * sy ) >> 12;
                        a = rsin( ( ( D_801322B8.unk_0 * 4 + i * 4 ) & 0xFFF ) << 5 ) * ( amp & 0xFF )
                            / 4096;
                        xy[0].vx = ( ( c0->vx + a + anim->unk_22 / 4 ) * sx ) >> 12;
                        xy[1].vx = ( ( c1->vx + a - anim->unk_22 / 4 ) * sx ) >> 12;
                        xy[2].vx = ( ( c2->vx + a + anim->unk_22 / 4 ) * sx ) >> 12;
                        xy[3].vx = ( ( c3->vx + a - anim->unk_22 / 4 ) * sx ) >> 12;
                        break;
                    case 1:
                        poly->v2 = poly->v3 = poly->v0 + i;
                        poly->v0 = poly->v1 = poly->v0 + i;
                        xy[0].vy = xy[1].vy = ( ( c0->vy + i ) * sy ) >> 12;
                        xy[2].vy = xy[3].vy = ( ( c0->vy + ( i + 1 ) ) * sy ) >> 12;
                        if ( i & 1 ) {
                            a = rsin( ( ( D_801322B8.unk_0 * 4 + i * 4 ) & 0xFFF ) << 5 )
                                * ( amp & 0xFF ) / 4096;
                        } else {
                            a = -rsin( ( ( D_801322B8.unk_0 * 4 + i * 4 ) & 0xFFF ) << 5 )
                                * ( amp & 0xFF ) / 4096;
                        }
                        xy[0].vx = ( ( c0->vx + a + anim->unk_22 / 4 ) * sx ) >> 12;
                        xy[1].vx = ( ( c1->vx + a - anim->unk_22 / 4 ) * sx ) >> 12;
                        xy[2].vx = ( ( c2->vx + a + anim->unk_22 / 4 ) * sx ) >> 12;
                        xy[3].vx = ( ( c3->vx + a - anim->unk_22 / 4 ) * sx ) >> 12;
                        break;
                    case 2:
                        amp = anim->unk_22 / 3;
                        poly->u1 = poly->u3 = poly->u0 + i;
                        poly->u0 = poly->u2 = poly->u0 + i;
                        xy[0].vx = xy[2].vx = ( ( c0->vx + i ) * sx ) >> 12;
                        xy[1].vx = xy[3].vx = ( ( c0->vx + ( i + 1 ) ) * sx ) >> 12;
                        a = rsin( ( ( D_801322B8.unk_0 * 4 + i * 4 ) & 0xFFF ) << 5 ) * ( amp & 0xFF )
                            / 4096;
                        xy[0].vy = ( ( c0->vy + a + anim->unk_22 / 4 ) * sy ) >> 12;
                        xy[1].vy = ( ( c1->vy + a + anim->unk_22 / 4 ) * sy ) >> 12;
                        xy[2].vy = ( ( c2->vy + a - anim->unk_22 / 4 ) * sy ) >> 12;
                        xy[3].vy = ( ( c3->vy + a - anim->unk_22 / 4 ) * sy ) >> 12;
                        break;
                    case 3:
                        poly->u1 = poly->u3 = poly->u0 + i;
                        poly->u0 = poly->u2 = poly->u0 + i;
                        xy[0].vx = xy[2].vx = ( ( c0->vx + i ) * sx ) >> 12;
                        xy[1].vx = xy[3].vx = ( ( c0->vx + ( i + 1 ) ) * sx ) >> 12;
                        a = D_80106460[i] * 2;
                        if ( a < -0x400 ) {
                            a = -0x400;
                        }
                        amp = D_80106460[i] / 3;
                        if ( amp < -0x400 ) {
                            amp = -0x400;
                        }
                        xy[0].vy = ( ( c0->vy + a ) * sy ) >> 12;
                        xy[1].vy = ( ( c1->vy + a ) * sy ) >> 12;
                        xy[2].vy = ( ( c2->vy + amp ) * sy ) >> 12;
                        xy[3].vy = ( ( c3->vy + amp ) * sy ) >> 12;
                        break;
                    }
                    *depth = func_8002B7E8( poly, xy, x, yy, z, y, project, cur );
                    if ( n ) {
                        *depth += 0x200;
                    }
                    if ( pass ) {
                        *depth += pass << 11;
                    }
                } else if ( f20 ) {
                    setLineF2( &D_800D3070[half][D_80104F00.unk_8] );
                    xy[0].vx = ( D_800D2CA0.x * sx ) >> 12;
                    xy[2].vx = ( D_800D2CA0.w * sx ) >> 12;
                    xy[0].vy = ( D_800D2CA0.y * sy ) >> 12;
                    xy[2].vy = ( D_800D2CA0.h * sy ) >> 12;
                    D_800D29CC[half] = func_8002BBAC( &D_800D3070[half][D_80104F00.unk_8], xy, x,
                                                      yy, z, y, project, cur );
                    if ( n ) {
                        D_800D29CC[half] += 0x200;
                    }
                    D_800D29C8[half]++;
                    break;
                } else {
                    xy[0].vx = ( c0->vx * sx ) >> 12;
                    xy[1].vx = ( c1->vx * sx ) >> 12;
                    xy[2].vx = ( c2->vx * sx ) >> 12;
                    xy[3].vx = ( c3->vx * sx ) >> 12;
                    xy[0].vy = ( c0->vy * sy ) >> 12;
                    xy[1].vy = ( c1->vy * sy ) >> 12;
                    xy[2].vy = ( c2->vy * sy ) >> 12;
                    xy[3].vy = ( c3->vy * sy ) >> 12;
                    *depth = func_8002B7E8( poly, xy, x, yy, z, y, project, cur );
                    if ( f2 || f100 ) {
                        *depth = n ? 0x3F7 : 0x1F7;
                    } else if ( n ) {
                        *depth += 0x200;
                    }
                    if ( pass ) {
                        *depth += pass << 11;
                    }
                }
                if ( i > 0 ) {
                    if ( *depth < depth[-1] ) {
                        for ( j = 1; j <= i; j++ ) {
                            depth[-j] = *depth;
                        }
                    } else {
                        *depth = depth[-1];
                    }
                }
            }
            if ( id >= 0 ) {
                *depth = id;
            }
            if ( f200 ) {
                *depth = -2;
            }
            if ( f400 ) {
                *depth = -3 - n;
            }
            if ( f100 ) {
                *depth -= 1;
            }
            list->unk_0++;
            if ( !( flags & 4 ) ) {
                cell++;
            }
        }
    }
    if ( anim->unk_18 == 0x8000 && anim->unk_1C != 0 && --anim->unk_1C == 0 ) {
        return 1;
    }
    if ( anim->unk_18 != 0 && anim->unk_18 != 0x8000 ) {
        anim->unk_18--;
    }
    return 0;
}

/*
================
func_8002D518

Links the frame's quads of both D_800E1140 records into main()'s OTs (ot[2 * i], ot[2 * i + 1]
by the depth's 0x200 bit; -2 to ot[4][3], -4 and -3 to ot[4][8..9]); depths with 0x800 or 0x1000
clip to D_8012D288 window 1 or 2 through a DR_AREA, and the record's draw area comes first. A
pending D_800D3070 line goes in at D_800D29CC's depth
================
*/
void func_8002D518( u_long **ot, s32 buf )
{
    s32                 i;
    unk800E1140Entry_t  *entry;
    s32                 *depth;
    u_long              *top;
    unk800E1140_t       *rec;
    DR_AREA             *area;
    POLY_FT4            *poly;
    u_long              *ot0;
    u_long              *ot1;
    unk8012D288_t       *w;
    RECT                rect;
    s32                 j;
    s32                 z;
    s32                 win;

    if ( D_800D2C50 & 0x40000000 ) {
        return;
    }
    area = D_8010EE30[buf];
    for ( i = 0, rec = D_800E1140; i < 2; i++, rec++ ) {
        entry = rec->unk_4;
        depth = rec->unk_5004;
        top = ot[4];
        ot0 = ot[i * 2];
        ot1 = ot[i * 2 + 1];
        if ( ( D_80120280[i].flags & LAYERF_WINDOWS ) && D_800D2D8C == 0 ) {
            continue;
        }
        if ( D_80120340.unk_0 == 0 ) {
            rect.x = D_80134268.screenX;
            rect.y = D_80134268.screenY + D_80104F00.unk_8 * D_80134268.screenH;
            rect.w = D_80134268.screenW;
            rect.h = D_80134268.screenH;
            func_8002E8C0( &rect );
            SetDrawArea( area, &rect );
            addPrim( &ot0[2], area );
            area++;
            SetDrawArea( area, &rect );
            addPrim( &ot1[2], area );
            area++;
        }
        if ( D_800D29C8[i] != 0 ) {
            if ( D_800D29CC[i] >= 0x200 ) {
                D_800D29CC[i] -= 0x200;
                if ( D_800D29CC[i] >= 0 && D_800D29CC[i] < 0x200 ) {
                    addPrim( &ot1[D_800D29CC[i]], &D_800D3070[i][buf] );
                }
            } else if ( D_800D29CC[i] >= 0 ) {
                addPrim( &ot0[D_800D29CC[i]], &D_800D3070[i][buf] );
            }
            D_800D29C8[i] = 0;
        }
        for ( j = 0; j < rec->unk_0; j++, entry++, depth++ ) {
            if ( *depth == -1 ) {
                continue;
            }
            z = *depth;
            poly = &entry->unk_0[buf];
            if ( z >= 0x1000 ) {
                z -= 0x1000;
                win = 2;
            } else {
                win = 0;
                if ( z >= 0x800 ) {
                    z -= 0x800;
                    win = 1;
                }
            }
            if ( win != 0 ) {
                w = &D_8012D288[win - 1];
                rect.x = w->unk_8 + D_80134268.screenX + 1;
                rect.y = D_80134268.screenY + ( w->unk_A + buf * D_80134268.screenH ) + 1;
                rect.w = w->unk_4 * 16 - 1;
                rect.h = w->unk_6 * 16 - 1;
                func_8002E8C0( &rect );
                SetDrawArea( area, &rect );
            }
            if ( z >= 0x200 ) {
                z -= 0x200;
                if ( z >= 0 && z < 0x200 ) {
                    addPrim( &ot1[z], poly );
                    if ( win != 0 ) {
                        addPrim( &ot1[z], area );
                        area++;
                    }
                }
            } else if ( z >= 0 ) {
                addPrim( &ot0[z], poly );
                if ( win != 0 ) {
                    addPrim( &ot0[z], area );
                    area++;
                }
            } else if ( z == -2 ) {
                addPrim( &top[3], poly );
            } else if ( z == -4 || z == -3 ) {
                addPrim( &top[12 + z], poly );
            }
        }
    }
}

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
        tile->x0 = D_80134268.screenX;
        tile->y0 = D_80134268.screenY;
        tile->w = D_80134268.screenW;
        tile->h = D_80134268.screenH;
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
        Fld_RedrawLayers( 3 );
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

    screen = D_80120230;
    sh = D_80134268.screenH - 8;
    sw = D_80134268.screenW;
    x = D_80134268.screenX;
    y = D_80134268.screenY + 8 + D_80134268.screenH * i;
    win = &screen[1];
    w = D_80120340.unk_4;
    h = D_80120340.unk_8;
    if ( D_80120340.unk_0 != 0 && !( D_800D2C50 & 0x40000000 ) ) {
        setRECT( win, x + ( D_80133DD8.unk_410->unk_28.unk_26.vx + sw / 2 ) - w / 2,
                 y + ( D_80133DD8.unk_410->unk_28.unk_26.vy - 16 + sh / 2 ) - h / 2, w, h );
        func_8002E8C0( win );
        SetDrawArea( &D_80120268[i], win );
    } else {
        SetDrawArea( &D_80120268[i], screen );
    }
    addPrim( ot, &D_80120268[i] );
}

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
Menu_DrawText, then a sprite rising with D_800D2E9C) into ot; off while D_800D2D9C[2] is set or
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
            D_800D2EBC = Menu_DrawText( (u8 *)D_80018198[Fld_GetActor( D_800D2EBE - 1 )->unk_4->unk_6], 320,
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
        sprt->x0 = D_80134268.screenX + ( pl->unk_28.unk_26.vx + D_800D3064 / 2 - D_800D2EBC / 2 );
        sprt->y0 = D_80134268.screenY + ( pl->unk_28.unk_26.vy + D_800D3066 / 2 + 12 )
                   - D_800D2E9C / 2;
        sprt->clut = GetClut( 0x3C0, 0x10F );
        addPrim( ot, sprt );
        mode = &D_8012CED0[buf];
        SetDrawMode( mode, 0, 0, GetTPage( 0, 1, 0x140, 0x100 ), &D_800D2548 );
        addPrim( ot, mode );
    }
}
