// 3B9C.c -- the opening program: main and the movie player around it; placeholder unit name (R7)
// SCUS_946.08 starts this program. It plays the opening movies from the CD (the PsyQ movie
// sample's player, TUTO0.C) and shows the title over its images from OP0.BIN. START loads the
// program file D_800D2EA4[1] to 0x80011420 and runs it through Exec; a button combination leaves
// through LoadExec of MAINMENU, or through the BIOS reset (func_80022920).
// Main's 11BCC (the system start-up and shut-down) is linked right after it. This file's .sdata
// has the layout of 10770's. The small functions at its start stand in for main's functions;
// those that the units it shares with main call carry main's names (reports/units.md, section 9).

#include "common.h"
#include <libapi.h>
#include <stdlib.h>
#include <memory.h>
#include "opening/3B9C.h"

// .sdata, in the order and with the values of 10770's .sdata in main, then this program's own.
// The strings are named arrays: the .data (still assembly) points at them
u8              *D_800D2540 = (u8 *)0x80010000;
unk80011018_t   *D_801767BC = (unk80011018_t *)0x80011018;
RECT            D_800D2548 = { 0, 0, 0, 0 };
s32             D_801767C8 = 0;
unk800D2554_t   D_801767CC = { 8, 10 };
s32             D_801767D0 = 1;
s32             D_801767D4 = 6;
char            D_801767D8[] = "";
char            *D_801767DC = D_801767D8;
char            D_801767E0[] = ".BIN";
char            D_801767E8[] = ".ADR";
char            D_801767F0[] = ".OVR";
s32             D_801767F8[1] = { 0 };
s32             D_801767FC[1] = { 1 };
char            D_80176800[] = "OP0";
s32             D_80176804 = 0;
s32             D_80176808 = 0;

u8                  D_800D2C4E;     /* .sbss commons: this unit reaches them through $gp */
s32                 D_800D2C50;
u8                  D_800D2C7A;
u8                  D_800D2C7B;
volatile u32        D_800D300C;     // volatile: two loads in one argument list (Menu_RunMainMenu)
s32                 D_80176858;     // 3B9C's own .sbss, still asm: a tentative definition so far
u8                  *D_8017691C;
u8                  *D_80176920;
u8                  *D_80176928;
u8                  *D_80176930;
u8                  *D_80176934;
u8                  *D_80176938;
u8                  *D_8017693C;
u8                  *D_80176940;
u8                  *D_80176944;
u32                 D_80176960;
s32                 D_801769B8;
s32                 D_801769BC;
s16                 D_801769D4;
u32                 D_801769D8;
u32                 D_801769F4;
s32                 D_801769FC;
s32                 D_80176A08;
u32                 D_80176A20;
s32                 D_80176A24;
u8                  *D_80176A30;
u8                  *D_80176A3C;

/*
================
func_8004CF6C

Stands in for main's func_8004CF6C: none
================
*/
s32 func_8004CF6C( void )
{
    return -1;
}

/*
================
func_800248B8

Stands in for main's func_800248B8
================
*/
void func_800248B8( void )
{
}

/*
================
func_800248CC

Stands in for main's func_800248CC
================
*/
void func_800248CC( void )
{
}

/*
================
func_80025504

Stands in for main's func_80025504, the mouse set-up
================
*/
void func_80025504( void )
{
}

/*
================
func_80025584

Stands in for main's func_800255C0
================
*/
void func_80025584( void )
{
}

/*
================
func_80025208

Stands in for main's func_80025208: no buffer
================
*/
void *func_80025208( s32 id )
{
    return NULL;
}

/*
================
Fld_RedrawLayers

Stands in for main's Fld_RedrawLayers
================
*/
void Fld_RedrawLayers( s32 arg0 )
{
}

/*
================
Menu_LoadText

Stands in for main's Menu_LoadText: prints nothing
================
*/
s32 Menu_LoadText( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags )
{
    return 0;
}

/*
================
func_801433DC

Sets the master volume
================
*/
void func_801433DC( s16 vol )
{
    D_801769D4 = vol;
    SsSetMVol( vol, vol );
}

/*
================
func_80143408

Sets up the two display buffers (512x480, interlaced) and clears the frame buffer
================
*/
void func_80143408( void )
{
    SetDefDrawEnv( &D_801CF5E8[0].draw, 0, 0, 512, 480 );
    SetDefDrawEnv( &D_801CF5E8[1].draw, 0, 0, 512, 480 );
    SetDefDispEnv( &D_801CF5E8[0].disp, 0, 0, 512, 480 );
    SetDefDispEnv( &D_801CF5E8[1].disp, 0, 0, 512, 480 );
    D_801CF5E8[0].draw.dtd = D_801CF5E8[1].draw.dtd = 1;
    D_801CF5E8[0].draw.dfe = D_801CF5E8[1].draw.dfe = 0;
    D_801CF5E8[0].draw.isbg = D_801CF5E8[1].draw.isbg = 1;
    D_801CF5E8[0].disp.isinter = D_801CF5E8[1].disp.isinter = 1;
    func_800228D4();
}

/*
================
func_801434E8

Copies display buffer buf and centres the geometry on ofs
================
*/
void func_801434E8( DISPENV *disp, DRAWENV *draw, s32 buf, DVECTOR *ofs )
{
    memcpy( disp, &D_801CF5E8[buf].disp, sizeof( DISPENV ) );
    memcpy( draw, &D_801CF5E8[buf].draw, sizeof( DRAWENV ) );
    SetGeomOffset( ofs->vx, ofs->vy );
    SetGeomScreen( 512 );
}

/*
================
func_801435DC

Loads the font and its CLUT into VRAM at 960,256 and sets up the printer's texture page there
================
*/
void func_801435DC( void )
{
    RECT    rect;

    setRECT( &rect, 960, 256, 64, 256 );
    func_80064958( &rect, D_80140004 + IMAGE_CLUT_SIZE );
    setRECT( &rect, 960, 256, 16, 16 );
    LoadImage( &rect, (u_long *)D_80140004 );
    func_800646E0( 960, 256 );
}

/*
================
func_80143668

Starts movie id
================
*/
void func_80143668( s32 id )
{
    D_800D2C50 = 0x80;
    func_80145974( &D_800D2D88[id], D_8015F4E8[id], id );
}

/*
================
func_801436AC

Tones n colours of clut by step towards a sepia of their grey, into D_80176A40
================
*/
u16 *func_801436AC( u16 *clut, s32 n, s32 step )
{
    u16     *dst;
    s32     i;
    s32     r;
    s32     g;
    s32     b;
    s32     grey;
    s32     tg;
    s32     tb;

    dst = D_80176A40;
    for ( i = 0; i < n; i++ ) {
        r = *clut & 0x1F;
        g = ( *clut >> 5 ) & 0x1F;
        b = ( *clut >> 10 ) & 0x1F;
        grey = ( r + g + b ) / 3;
        tg = grey * 3 / 4;
        tb = grey / 2;
        if ( r > grey ) {
            r -= step;
            if ( r < grey ) {
                r = grey;
            }
        }
        if ( r < grey ) {
            r += step;
            if ( r > grey ) {
                r = grey;
            }
        }
        if ( g > tg ) {
            g -= step;
            if ( g < tg ) {
                g = tg;
            }
        }
        if ( g < tg ) {
            g += step;
            if ( g > tg ) {
                g = tg;
            }
        }
        if ( b > tb ) {
            b -= step;
            if ( b < tb ) {
                b = tb;
            }
        }
        if ( b < tb ) {
            b += step;
            if ( b > tb ) {
                b = tb;
            }
        }
        *dst++ = r | ( g << 5 ) | ( b << 10 ) | ( *clut++ & 0x8000 );
    }
    return D_80176A40;
}

/*
================
func_80143820

Tones the CLUTs of the first three images by step and loads them
================
*/
void func_80143820( s32 step )
{
    RECT    rect;
    u16     *clut;

    clut = func_801436AC( (u16 *)D_80176934, 256, step );
    setRECT( &rect, 0, 483, 256, 1 );
    LoadImage( &rect, (u_long *)clut );
    DrawSync( 0 );
    clut = func_801436AC( (u16 *)D_80176938, 256, step );
    setRECT( &rect, 0, 482, 256, 1 );
    LoadImage( &rect, (u_long *)clut );
    DrawSync( 0 );
    clut = func_801436AC( (u16 *)D_8017693C, 256, step );
    setRECT( &rect, 0, 481, 256, 1 );
    LoadImage( &rect, (u_long *)clut );
    DrawSync( 0 );
}

/*
================
func_80143904

Loads the four title images of OP0 and their CLUTs into VRAM, starts the title music, and
clears D_801DCAD0; fade and arg1 are D_801769B8's and D_801769BC's start
================
*/
void func_80143904( s32 fade, s32 arg1 )
{
    RECT    rect;
    s32     i;
    s32     j;

    D_800D2C50 = 0;
    setRECT( &rect, 640, 0, 256, 480 );
    func_80064958( &rect, D_80176934 + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 483, 256, 1 );
    LoadImage( &rect, (u_long *)D_80176934 );
    setRECT( &rect, 896, 0, 64, 16 );
    func_80064958( &rect, D_80176938 + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 482, 256, 1 );
    LoadImage( &rect, (u_long *)D_80176938 );
    setRECT( &rect, 896, 16, 16, 48 );
    func_80064958( &rect, D_8017693C + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 481, 256, 1 );
    LoadImage( &rect, (u_long *)D_8017693C );
    setRECT( &rect, 960, 0, 64, 64 );
    func_80064958( &rect, D_80176940 + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 480, 256, 1 );
    LoadImage( &rect, (u_long *)D_80176940 );
    D_801769B8 = fade;
    D_801769BC = arg1;
    func_80063B00( 0x80001 );
    func_801433DC( 127 );
    D_80176A24 = 1;
    D_801769FC = 0;
    D_80176A08 = 0;
    for ( i = 0; i < 4; i++ ) {
        for ( j = 31; j >= 0; j-- ) {
            D_801DCAD0[i][j] = 0;
        }
    }
}

/*
================
func_80143AE8

Resets the view: no rotation, 512 in front of the camera, unit scale, the screen centre
================
*/
void func_80143AE8( SVECTOR *rot, VECTOR *trans, VECTOR *scale, DVECTOR *ofs )
{
    rot->vz = 0;
    rot->vy = 0;
    rot->vx = 0;
    trans->vz = 512;
    trans->vx = 0;
    trans->vy = 0;
    scale->vz = ONE * 2;
    scale->vy = ONE * 2;
    scale->vx = ONE * 2;
    ofs->vx = 416;
    ofs->vy = 368;
}

/*
================
func_80143B28

Steps the button sequences with the buttons pressed this frame; returns the value of the
sequence that pressed completes, 0 for none
================
*/
s32 func_80143B28( u32 pressed )
{
    s32     i;
    s32     ret;

    ret = 0;
    if ( *D_80176928 == 0 && pressed != 0 ) {
        for ( i = 0; i < 1; i++ ) {
            if ( pressed & D_8015F4F4[i][D_801767F8[i]] ) {
                D_801767F8[i]++;
                if ( D_8015F4F4[i][D_801767F8[i]] == -1 ) {
                    D_801767F8[i] = 0;
                    ret = D_801767FC[i];
                    break;
                }
            } else {
                D_801767F8[i] = 0;
            }
        }
    }
    return ret;
}

/*
================
func_80143BD8

Opens the VAB of OP0 and transfers it to the sound memory
================
*/
void func_80143BD8( void )
{
    D_80120218[0] = SsVabOpenHead( D_80176A3C, -1 );
    D_80120218[0] = SsVabTransBody( D_80176A30, D_80120218[0] );
    SsVabTransCompleted( SS_WAIT_COMPLETED );
    D_800D2728 = 1;
}

/*
================
func_80143C38

Closes the VAB of func_80143BD8
================
*/
void func_80143C38( void )
{
    SsVabClose( D_80120218[0] );
}

/*
================
func_80143C60

Fades the title down by 2; returns its brightness
================
*/
s32 func_80143C60( void )
{
    if ( D_801769B8 > 0 ) {
        D_801769B8 -= 2;
        if ( D_801769B8 < 0 ) {
            D_801769B8 = 0;
        }
    }
    return D_801769B8;
}

INCLUDE_RODATA("asm/opening/nonmatchings/3B9C", D_80140004);

INCLUDE_RODATA("asm/opening/nonmatchings/3B9C", D_80142064);

#ifdef NON_MATCHING
// NON_MATCHING: same size, calls and control flow; 58 instructions differ (registers and two
// delay slots) in three places. Open, in order:
// - Group B (AGENTS.md, "Ongebruikte stackgebieden"): retail's frame has three areas nothing
//   reads: 8 bytes below disp (as in boot's main), 0x50 bytes after title (a fifth pair of
//   quads?) and 0x38 bytes below logo. The draft holds them with three unused locals, so even
//   byte-exact it is MATCH-PENDING (R17).
// - D_800D2C50 must be unsigned: retail switches on D_800D2C50 & 0x7F with equality tests only
//   and compares D_800D2C50 < 100 with sltiu. Both come out so only from an unsigned object;
//   main's 10770.h declares it s32 (main itself only tests bits of it). With u32 in 10770.h and
//   10770.c every C function of main still matches (tried); a request for the header lane.
// - Register walls: the first block (retail keeps D_801767BC in $v1 and stores semi first, in
//   the load delay); the star search (retail has k in $s3 and &D_801DCAD0 in $s1, mine the other
//   way round, and fills the delay slot of the D_801769FC test from the fall-through).
//   Tried: statement order of the first block and of semi = 0, declaration order of the loop
//   counters, a separate row/column pair for the search.
//   Lane 66: sched1 moves semi = 0 (a pseudo that crosses calls, so free to move) down into the
//   load delay of D_800D2C4E, wherever it stands in the first block; retail's store stays first,
//   so something in retail's source ties it there. In the search retail gives the hoisted
//   invariants (&D_801DCAD0, the row) the lower registers and the counters k, l the higher:
//   global-alloc ranks the counters lower in retail. Tried also: k counting down.
//   With u32 for D_800D2C50 the permuter score drops from 1335 to 530.
// The images and sounds in OP0.BIN, which main loads to 0x80080000 (placeholder name, R7)
static u8 *const D_80142068[] = {
    (u8 *)0x80080000, (u8 *)0x800AED74, (u8 *)0x800AF36C, (u8 *)0x800AFCDC,
    (u8 *)0x800B0328, (u8 *)0x800B0740, (u8 *)0x800B1360,
};

/*
================
main

Plays the opening movies, then shows the title (four images of OP0, the button prompt that
sparkles in, the logo and the frame) until START. START loads the program file D_800D2EA4[1]
to 0x80011420 and runs it through Exec. START with L1+L2+R1+R2+SELECT (START+SELECT while
setting byte 7 has bit 0x2) leaves through LoadExec of MAINMENU, or through the BIOS reset. The
button sequence D_8015F4F4 toggles a debug mode, in which the pad moves the logo's view
================
*/
void main( void )
{
    RECT            rect;           // R17: never used; retail has 8 unused bytes here
    DISPENV         disp;
    DRAWENV         draw;
    struct EXEC     exec;
    POLY_FT4        title[2 * 2][2];
    POLY_FT4        unused[2];      // R17: never used; retail has 0x50 unused bytes here
    POLY_FT4        prompt[4 * 32 + 1][2];
    POLY_FT4        frame[2];
    u8              unused2[0x38];  // R17: never used; retail has 0x38 unused bytes here
    POLY_FT4        logo[1][2];
    SVECTOR         v0;
    SVECTOR         v1;
    SVECTOR         v2;
    SVECTOR         v3;
    DVECTOR         ofs;
    SVECTOR         rot;
    VECTOR          trans;
    VECTOR          scale;
    MATRIX          m;
    long            p;
    long            flag;
    s32             buf;
    s32             count;
    s32             mask;
    u_long          *ot;
    s32             semi;
    void            *prim;
    POLY_FT4        *pp;
    s32             code;
    s32             ret;
    s32             j;
    s32             i;
    s32             k;
    s32             l;
    s32             n;
    s32             r;

    semi = 0;
    D_800D2C4E = D_801767BC->unk_0;
    D_800D2C7A = D_801767BC->unk_2;
    D_800D2C7B = D_801767BC->unk_4;
    D_8017691C = &D_801767BC->unk_3;
    D_80176920 = &D_801767BC->unk_5;
    D_80176930 = &D_801767BC->unk_6;
    D_80176928 = &D_801767BC->unk_7;
    func_800227EC( 1, 0 );
    ResetGraph( 0 );
    func_80023220();
    if ( D_800D2C4E & 0x80 ) {
        do {
            do {
                func_80023448( &D_800D2EEC[8] );
            } while ( func_800233B0( 0 ) < 0 );
            func_8002356C( &D_800D2EEC[8], (u_long *)0x80080000, 0x40000 );
        } while ( func_800233B0( 1 ) < 0 );
    } else {
        func_800236A0( D_80176800, D_8015F4C4, (void *)0x80080000, 0x40000 );
    }
    D_80176934 = D_80142068[0];
    D_80176938 = D_80142068[1];
    D_8017693C = D_80142068[2];
    D_80176940 = D_80142068[3];
    D_80176944 = D_80142068[4];
    D_80176A3C = D_80142068[5];
    D_80176A30 = D_80142068[6];
    func_80143BD8();
    func_80062B40( 1, 1 );
    func_80143408();
    func_801435DC();
    D_801769F4 = 0;
    D_801769D8 = 0;
    D_80176A20 = 0;
    func_80143AE8( &rot, &trans, &scale, &ofs );
    buf = 0;
    count = 0;
    if ( *D_80176930 ) {
        *D_80176930 = 0;
        if ( *D_80176928 ) {
            func_80143668( 1 );
        } else {
            func_80143668( 2 );
        }
    } else if ( *D_8017691C == 0 && !( *D_80176928 & 0x2 ) && *(u_long *)D_800D2D88 != 0 ) {
        func_80143668( 0 );
    } else {
        func_80143904( 0, 255 );
    }
    func_8002F8F4();
    func_8002F6E8( D_80176944, 0, 480, 16, 1 );
    for ( ;; ) {
        D_80176A20 = PadRead( 1 );
        D_801769F4 = ( D_801769D8 ^ D_80176A20 ) & D_80176A20;
        D_801769D8 = D_80176A20;
        if ( *D_80176928 & 0x2 ) {
            if ( ( D_80176A20 & ( PADstart | PADselect ) ) == ( PADstart | PADselect ) ) {
                break;
            }
        } else if ( ( D_801769F4 & PADstart )
                    && ( D_80176A20 & ( PADselect | PADL1 | PADL2 | PADR1 | PADR2 ) )
                       == ( PADselect | PADL1 | PADL2 | PADR1 | PADR2 ) ) {
            break;
        }
        buf ^= 1;
        code = func_80143B28( D_801769F4 );
        if ( code ) {
            D_801769F4 = 0;
            if ( code & 0x1 ) {
                *D_80176920 ^= 1;
            } else if ( code & 0x2 ) {
                *D_80176928 ^= 1;
                func_800228D4();
                func_80145AAC();
                func_80143904( 0, 255 );
            }
        }
        if ( *D_80176920 & 0x1 ) {
            if ( D_80176A20 & PADLleft ) {
                ofs.vx -= 2;
            }
            if ( D_80176A20 & PADLright ) {
                ofs.vx += 2;
            }
            if ( D_80176A20 & PADLup ) {
                ofs.vy -= 2;
            }
            if ( D_80176A20 & PADLdown ) {
                ofs.vy += 2;
            }
            if ( D_80176A20 & PADRleft ) {
                rot.vy -= 32;
            }
            if ( D_80176A20 & PADRright ) {
                rot.vy += 32;
            }
            if ( D_80176A20 & PADRup ) {
                rot.vx -= 32;
            }
            if ( D_80176A20 & PADRdown ) {
                rot.vx += 32;
            }
            if ( D_80176A20 & PADL1 ) {
                rot.vz -= 32;
            }
            if ( D_80176A20 & PADR1 ) {
                rot.vz += 32;
            }
            if ( D_80176A20 & PADL2 ) {
                scale.vx -= 256;
                scale.vy -= 256;
            }
            if ( D_80176A20 & PADR2 ) {
                scale.vx += 256;
                scale.vy += 256;
            }
            if ( D_801769F4 & PADselect ) {
                semi ^= 1;
            }
            if ( ( D_801769F4 & PADstart ) && ( D_80176A20 & PADselect ) ) {
                func_80143AE8( &rot, &trans, &scale, &ofs );
            }
        }
        RotMatrix( &rot, &m );
        ScaleMatrix( &m, &scale );
        TransMatrix( &m, &trans );
        SetRotMatrix( &m );
        SetTransMatrix( &m );
        func_8002EF2C();

        if ( D_800D2C50 & 0x80 ) {
            mask = 1;
            switch ( D_800D2C50 & 0x7F ) {
            case 0:
                func_80145A84();
                D_800D2C50++;
            case 1:
                if ( func_80145B04() || ( D_801769F4 & PADstart ) ) {
                    func_801433DC( D_801769D4 );
                    func_800228D4();
                    D_800D2C50++;
                }
                break;
            case 2:
                D_801769D4 -= 20;
                if ( D_801769D4 <= 0 ) {
                    D_801769D4 = 0;
                    D_800D2C50++;
                }
                func_801433DC( D_801769D4 );
                break;
            case 3:
                if ( *D_80176928 & 0x2 ) {
                    goto quit;
                }
                D_801769F4 = 0;
                func_80145AAC();
                func_80143904( 0, 255 );
                break;
            }
        }
        if ( !( D_800D2C50 & 0x80 ) ) {
            mask = 1;
            ot = D_801D2A50[buf];
            ClearOTagR( ot, 512 );
            prim = D_801D0BC8[buf];
            if ( func_80063A84() >= 7 ) {
                if ( *D_80176928 & 0x2 ) {
                    func_80063B00( 0x80001 );
                } else {
                    if ( *(u_long *)D_800D2D88 == 0 ) {
                        *D_8017691C = 0;
                    }
                    D_800D2C50 = 1;
                }
            } else if ( ( D_801769F4 & PADstart ) && !( D_80176A20 & PADselect ) ) {
                if ( D_800D2C50 == 0 ) {
                    if ( D_801769FC < 128 ) {
                        count = 0;
                        D_801769FC = 128;
                        D_80176A08 = 96;
                        for ( j = 0; j < 4; j++ ) {
                            for ( i = 31; i >= 0; i-- ) {
                                D_801DCAD0[j][i] = 128;
                            }
                        }
                    } else {
                        D_801769F4 = 0;
                        D_800D2C50 = 2;
                        *D_8017691C = 0;
                        func_80063B00( 0x20000 );
                        func_800641E0( 0 );
                    }
                }
            } else if ( ( D_801769F4 & PADselect ) && *D_80176920 && !*D_80176928 ) {
                if ( *D_80176928 & 0x2 ) {
                    func_80143904( 0, 255 );
                } else {
                    if ( *(u_long *)D_800D2D88 == 0 ) {
                        *D_8017691C = 0;
                    } else {
                        *D_8017691C = 1;
                    }
                    D_800D2C50 = 101;
                    func_80063B00( 0x20000 );
                }
            }
            switch ( D_800D2C50 ) {
            case 0:
                if ( D_801769B8 < 128 ) {
                    D_801769B8 += 4;
                    if ( D_801769B8 > 128 ) {
                        D_801769B8 = 128;
                    }
                }
                if ( D_801769BC > 0 ) {
                    D_801769BC -= 4;
                    if ( D_801769BC < 0 ) {
                        D_801769BC = 0;
                    }
                }
                break;
            case 1:
                if ( func_80143C60() == 0 ) {
                    D_800D2C50 += 100;
                }
                break;
            case 101:
                func_80063B00( 0x20000 );
                if ( *D_8017691C == 0 && *D_80176928 == 0 ) {
                    D_800D2C50 = 2;
                    *D_8017691C = 1;
                } else {
                    ResetGraph( 0 );
                    func_800228D4();
                    mask = 0;
                    if ( ( *D_80176920 & 0x1 ) && ( D_80176A20 & ( PADL1 | PADR1 ) ) == ( PADL1 | PADR1 ) ) {
                        func_80143668( 2 );
                    } else {
                        func_80143668( 0 );
                    }
                    *D_8017691C = 0;
                }
                break;
            case 2:
                D_800D2C50++;
                break;
            case 3:
                if ( func_80023448( &D_800D2EA4[1] ) ) {
                    D_800D2C50++;
                }
                break;
            case 4:
                ret = func_80023314();
                if ( ret < 0 ) {
                    D_800D2C50 = 3;
                } else if ( ret == 0 ) {
                    func_8002356C( &D_800D2EA4[1], (u_long *)0x80011420, 0x800 );
                    D_800D2C50++;
                }
                func_80143C60();
                break;
            case 5:
                ret = func_8002338C();
                if ( ret < 0 ) {
                    D_800D2C50 = 3;
                } else if ( ret == 0 ) {
                    memcpy( &exec, (void *)0x80011430, sizeof( struct EXEC ) );
                    exec.s_addr = 0x801FFFF0;
                    exec.s_size = 0;
                    D_800D2C50++;
                }
                func_80143C60();
                break;
            case 6:
                if ( func_800234C0( &D_800D2EA4[1], 0x800 ) ) {
                    D_800D2C50++;
                }
                break;
            case 7:
                ret = func_80023314();
                if ( ret < 0 ) {
                    D_800D2C50 = 6;
                } else if ( ret == 0 ) {
                    func_8002356C( &D_800D2EA4[1], (u_long *)0x80011420, 0xCB000 );
                    D_800D2C50++;
                }
                func_80143C60();
                break;
            case 8:
                ret = func_8002338C();
                if ( ret < 0 ) {
                    D_800D2C50 = 6;
                } else if ( ret == 0 ) {
                    D_800D2C50++;
                }
                func_80143C60();
                break;
            case 9:
                if ( func_80143C60() == 0 ) {
                    func_80143C38();
                    ResetGraph( 3 );
                    func_80022878( 1, 0 );
                    EnterCriticalSection();
                    Exec( &exec, 0, 0 );
                    ExitCriticalSection();
                    func_800227EC( 1, 0 );
                    D_800D2C50 = 3;
                }
                break;
            }
            if ( !( D_800D2C50 & 0x80 ) && D_800D2C50 < 100 ) {
                if ( *D_80176920 & 0x1 ) {
                    func_800647A0( 216, 336, ot, prim, "DEBUG MODE %d", 0 );
                }
                if ( D_800D2C50 == 0 ) {
                    if ( D_801769B8 >= 128 && D_801769FC < 128 ) {
                        for ( k = 0; k < 2; k++ ) {
                            r = rand();
                            j = r % 4;
                            i = ( r >> 4 ) % 32;
                            if ( D_801DCAD0[j][i] ) {
                                for ( l = 0; l < 4; l++ ) {
                                    for ( n = 0; n < 32; n++ ) {
                                        if ( !D_801DCAD0[j][i] ) {
                                            break;
                                        }
                                        i = ( i + 1 ) % 32;
                                    }
                                    if ( !D_801DCAD0[j][i] ) {
                                        break;
                                    }
                                    j = ( j + 1 ) % 4;
                                }
                            }
                            D_801DCAD0[j][i] = 8;
                            D_801769FC++;
                            if ( D_801769FC >= 128 ) {
                                D_80176A08 = 0;
                            }
                        }
                        count = 0;
                    }
                    for ( j = 0; j < 4; j++ ) {
                        for ( i = 0; i < 32; i++ ) {
                            if ( count & 0x20 ) {
                                break;
                            }
                            if ( D_801DCAD0[j][i] ) {
                                if ( D_801DCAD0[j][i] < 128 ) {
                                    D_801DCAD0[j][i] += 2;
                                }
                                pp = &prompt[j * 32 + i][buf];
                                SetPolyFT4( pp );
                                SetSemiTrans( pp, 1 );
                                SetShadeTex( pp, 0 );
                                setRGB0( pp, D_801DCAD0[j][i], D_801DCAD0[j][i], D_801DCAD0[j][i] );
                                pp->tpage = GetTPage( 0, 1, 896, 0 );
                                pp->clut = GetClut( 0, 482 );
                                setUV4( pp, i * 7, j * 4, ( i + 1 ) * 7, j * 4,
                                        i * 7, ( j + 1 ) * 4, ( i + 1 ) * 7, ( j + 1 ) * 4 );
                                setXY4( pp, 144 + i * 7, 392 + j * 4, 144 + ( i + 1 ) * 7, 392 + j * 4,
                                        144 + i * 7, 392 + ( j + 1 ) * 4, 144 + ( i + 1 ) * 7, 392 + ( j + 1 ) * 4 );
                                addPrim( ot, pp );
                            }
                        }
                    }
                    if ( D_801769FC >= 128 && !( count & 0x20 ) ) {
                        if ( D_80176A08 < 96 ) {
                            D_80176A08++;
                            count = 0;
                        }
                        pp = &prompt[4 * 32][buf];
                        SetPolyFT4( pp );
                        SetSemiTrans( pp, 1 );
                        SetShadeTex( pp, 0 );
                        setRGB0( pp, D_80176A08, D_80176A08, D_80176A08 );
                        pp->tpage = GetTPage( 0, 2, 896, 0 );
                        pp->clut = GetClut( 0, 482 );
                        setUV4( pp, 0, 0, 224, 0, 0, 16, 224, 16 );
                        setXY4( pp, 146, 394, 370, 394, 146, 410, 370, 410 );
                        addPrim( ot, pp );
                    }
                }
                if ( *D_80176928 & 0x1 ) {
                    for ( i = 0; i < 1; i++ ) {
                        for ( j = 0; j < 1; j++ ) {
                            pp = &logo[i + j][buf];
                            SetPolyFT4( pp );
                            SetSemiTrans( pp, semi );
                            SetShadeTex( pp, 0 );
                            setRGB0( pp, D_801769B8, D_801769B8, D_801769B8 );
                            pp->tpage = GetTPage( 0, 1, 896, 16 );
                            pp->clut = GetClut( 0, 481 );
                            setUV4( pp, j * 63, 16 + i * 47, ( j + 1 ) * 63, 16 + i * 47,
                                    j * 63, 16 + ( i + 1 ) * 47, ( j + 1 ) * 63, 16 + ( i + 1 ) * 47 );
                            v0.vx = j * 63 - 31;
                            v0.vy = i * 47 - 23;
                            v1.vx = j * 63 + 32;
                            v1.vy = i * 47 - 23;
                            v2.vx = j * 63 - 31;
                            v2.vy = i * 47 + 24;
                            v3.vx = j * 63 + 32;
                            v3.vy = i * 47 + 24;
                            v0.vz = v1.vz = v2.vz = v3.vz = 0;
                            RotTransPers4( &v0, &v1, &v2, &v3, (long *)&pp->x0, (long *)&pp->x1,
                                           (long *)&pp->x2, (long *)&pp->x3, &p, &flag );
                            addPrim( ot, pp );
                        }
                    }
                }
                for ( i = 0; i < 2; i++ ) {
                    for ( j = 0; j < 2; j++ ) {
                        pp = &title[i * 2 + j][buf];
                        SetPolyFT4( pp );
                        SetSemiTrans( pp, 0 );
                        SetShadeTex( pp, 0 );
                        setRGB0( pp, D_801769B8, D_801769B8, D_801769B8 );
                        pp->tpage = GetTPage( 1, 1, 640 + j * 128, i * 256 );
                        pp->clut = GetClut( 0, 483 );
                        if ( i == 0 ) {
                            setUV4( pp, 0, 0, 255, 0, 0, 255, 255, 255 );
                            setXY4( pp, j * 256, 0, j * 256 + 256, 0, j * 256, 256, j * 256 + 256, 256 );
                        } else {
                            setUV4( pp, 0, 0, 255, 0, 0, 224, 255, 224 );
                            setXY4( pp, j * 256, 256, j * 256 + 256, 256, j * 256, 480, j * 256 + 256, 480 );
                        }
                        addPrim( ot, pp );
                    }
                }
                pp = &frame[buf];
                SetPolyFT4( pp );
                SetSemiTrans( pp, 0 );
                SetShadeTex( pp, 0 );
                setRGB0( pp, D_801769B8, D_801769B8, D_801769B8 );
                pp->tpage = GetTPage( 0, 1, 960, 0 );
                pp->clut = GetClut( 0, 480 );
                setUV4( pp, 0, 0, 224, 0, 0, 56, 224, 56 );
                setXY4( pp, 144, 216, 368, 216, 144, 272, 368, 272 );
                addPrim( ot, pp );
                func_8002F934();
                func_8002EFC0();
                D_800D300C = 1;
                DrawSync( 0 );
            }
        }
        VSync( 0 );
        count++;
        if ( D_800D2C50 & 0x80 ) {
            func_80145BC4( &disp, &draw );
            PutDispEnv( &disp );
        } else {
            func_801434E8( &disp, &draw, buf, &ofs );
            PutDispEnv( &disp );
            PutDrawEnv( &draw );
        }
        SetDispMask( mask );
        if ( !( D_800D2C50 & 0x80 ) ) {
            DrawOTag( ot + 511 );
        }
    }
quit:
    if ( *D_80176928 & 0x2 ) {
        ResetGraph( 3 );
        func_80022878( 1, 0 );
        _96_init();
        LoadExec( "cdrom:\\MAINMENU.;1", 0x801FFFF0, 0 );
    } else {
        ResetGraph( 0 );
        func_80022878( 1, 0 );
        func_80022920();
    }
}

#else
INCLUDE_ASM("asm/opening/nonmatchings/3B9C", main);
#endif

/*
================
func_80145498

Sets up dec to decode into the frames at x0,y0 and x1,y1 (the sample's strSetDefDecEnv)
================
*/
void func_80145498( decEnv_t *dec, s32 x0, s32 y0, s32 x1, s32 y1 )
{
    dec->vlcbuf[0] = D_80176C40;
    dec->vlcbuf[1] = D_8019EC40;
    dec->vlcid = 0;

    dec->imgbuf[0] = D_801C6C40;
    dec->imgbuf[1] = D_801C9940;
    dec->imgid = 0;

    dec->rect[0].x = x0;
    dec->rect[0].y = y0;
    dec->rect[1].x = x1;
    dec->rect[1].y = y1;
    dec->rectid = 0;

    dec->slice.x = x0;
    dec->slice.y = y0;
    dec->slice.w = 16 * PPW;

    dec->isdone = 0;
}

/*
================
func_80145500

Seeks to loc and starts the stream (the sample's strKickCD)
================
*/
void func_80145500( CdlLOC *loc )
{
loop:
    while ( CdControl( CdlSetloc, (u_char *)loc, 0 ) == 0 ) {
    }
    if ( CdRead2( CdlModeStream | CdlModeSpeed | CdlModeRT ) == 0 ) {
        goto loop;
    }
}

/*
================
func_8014554C

Sets up the MDEC and the stream and starts the CD at loc (the sample's strInit)
================
*/
void func_8014554C( CdlLOC *loc, u_long endframe, void (*callback)() )
{
    DecDCTReset( 0 );
    DecDCToutCallback( callback );
    StSetRing( D_801DDA38, RING_SIZE );
    StSetStream( 1, 1, endframe, 0, 0 );
    func_80145500( loc );
}

/*
================
func_801455C8

The MDEC callback: takes the next slice, and moves the decoded one to VRAM (the sample's
strCallback)
================
*/
void func_801455C8( void )
{
    RECT    snap_rect;
    int     id;

    if ( StCdIntrFlag ) {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }

    id = D_801DD6A0.imgid;
    snap_rect = D_801DD6A0.slice;

    D_801DD6A0.imgid = D_801DD6A0.imgid ? 0 : 1;

    D_801DD6A0.slice.x += D_801DD6A0.slice.w;

    if ( D_801DD6A0.slice.x < D_801DD6A0.rect[D_801DD6A0.rectid].x
                              + D_801DD6A0.rect[D_801DD6A0.rectid].w ) {
        DecDCTout( (u_long *)D_801DD6A0.imgbuf[D_801DD6A0.imgid],
                   D_801DD6A0.slice.w * D_801DD6A0.slice.h / 2 );
    } else {
        D_801DD6A0.isdone = 1;

        D_801DD6A0.rectid = D_801DD6A0.rectid ? 0 : 1;
        D_801DD6A0.slice.x = D_801DD6A0.rect[D_801DD6A0.rectid].x;
        D_801DD6A0.slice.y = D_801DD6A0.rect[D_801DD6A0.rectid].y;
    }

    LoadImage( &snap_rect, (u_long *)D_801DD6A0.imgbuf[id] );
}

/*
================
func_8014573C

VLC-decodes the next frame of the stream (the sample's strNextVlc)
================
*/
void func_8014573C( decEnv_t *dec )
{
    int     cnt;
    u_long  *next;

    cnt = WAIT_TIME;
    while ( ( next = func_801457C4( dec ) ) == 0 ) {
        if ( --cnt == 0 ) {
            return;
        }
    }

    dec->vlcid = dec->vlcid ? 0 : 1;

    DecDCTvlc( next, dec->vlcbuf[dec->vlcid] );

    StFreeRing( next );
}

/*
================
func_801457C4

Takes the next frame of the stream from the ring buffer; NULL after the time-out (the sample's
strNext)
================
*/
u_long *func_801457C4( decEnv_t *dec )
{
    u_long      *addr;
    StHEADER    *sector;
    int         cnt;

    cnt = WAIT_TIME;
    while ( StGetNext( (u_long **)&addr, (u_long **)&sector ) ) {
        if ( --cnt == 0 ) {
            return 0;
        }
    }

    if ( sector->frameCount >= D_80176960 ) {
        D_80176858 = 1;
    }

    if ( D_80176804 != sector->width || D_80176808 != sector->height ) {
        RECT    rect;

        setRECT( &rect, 0, 0, 320 * PPW, 240 * 2 );
        ClearImage( &rect, 0, 0, 0 );

        D_80176804 = sector->width;
        D_80176808 = sector->height;
    }

    dec->rect[0].w = dec->rect[1].w = D_80176804 * PPW;
    dec->rect[0].h = dec->rect[1].h = D_80176808;
    dec->slice.h = D_80176808;

    return addr;
}

/*
================
func_801458D4

Waits for the frame to be decoded; after the time-out it moves on to the other frame (the
sample's strSync)
================
*/
void func_801458D4( decEnv_t *dec, s32 mode )
{
    // volatile: the sample's delay loop, word for word (psyq/addons/cd/MOVIE/TUTO0.C:439)
    volatile u_long cnt;

    cnt = WAIT_TIME;
    while ( dec->isdone == 0 ) {
        if ( --cnt == 0 ) {
            dec->isdone = 1;
            dec->rectid = dec->rectid ? 0 : 1;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y;
        }
    }
    dec->isdone = 0;
}

/*
================
func_8014596C
================
*/
void func_8014596C( void )
{
}

/*
================
func_80145974

Starts the movie at loc, which ends at endframe; kind picks its volume and position
================
*/
void func_80145974( CdlLOC *loc, u32 endframe, s32 kind )
{
    switch ( kind ) {
    case 1:
        SsSetSerialVol( SS_SERIAL_A, 100, 100 );
        func_80145498( &D_801DD6A0, 36, 32, 36, 272 );
        break;
    case 0:
        SsSetSerialVol( SS_SERIAL_A, 110, 110 );
        func_80145498( &D_801DD6A0, 0, 24, 0, 264 );
        break;
    case 2:
        SsSetSerialVol( SS_SERIAL_A, 100, 100 );
        func_80145498( &D_801DD6A0, 0, 0, 0, 240 );
        break;
    }
    func_8014554C( loc, 0x0FFFFFFF, func_801455C8 );
    D_80176858 = 0;
    D_80176960 = endframe;
}

/*
================
func_80145A84

VLC-decodes the next frame of the movie
================
*/
void func_80145A84( void )
{
    func_8014573C( &D_801DD6A0 );
}

/*
================
func_80145AAC

Stops the movie: normal speed, no callbacks, the CD paused
================
*/
void func_80145AAC( void )
{
    u_char  param;

    param = CdlModeSpeed;
    CdControlB( CdlSetmode, &param, 0 );
    DecDCToutCallback( 0 );
    CdDataCallback( 0 );
    CdReadyCallback( 0 );
    CdControlB( CdlPause, 0, 0 );
}

/*
================
func_80145B04

Decodes one frame of the movie; returns 1 once its last frame is reached
================
*/
s32 func_80145B04( void )
{
    s32     done;

    done = 0;
    if ( D_80176858 == 1 ) {
        done = 1;
    } else {
        DecDCTin( D_801DD6A0.vlcbuf[D_801DD6A0.vlcid], DCT_MODE );
        DecDCTout( (u_long *)D_801DD6A0.imgbuf[D_801DD6A0.imgid],
                   D_801DD6A0.slice.w * D_801DD6A0.slice.h / 2 );
        func_80145A84();
        func_801458D4( &D_801DD6A0, 0 );
    }
    return done;
}

/*
================
func_80145BC4

Sets up disp to show the frame the movie does not decode into, in 24-bit colour; the movie
needs no draw environment (main passes its own)
================
*/
void func_80145BC4( DISPENV *disp, DRAWENV *draw )
{
    int     id;

    id = D_801DD6A0.rectid ? 0 : 1;
    SetDefDispEnv( disp, 0, id * 240, 320 * PPW, 240 );
    disp->isrgb24 = 1;
    disp->disp.w = disp->disp.w * 2 / 3;
}
