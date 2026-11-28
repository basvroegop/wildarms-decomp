// 8F70.c -- the boot program: main, its display and its file list; placeholder unit name (R7)
// SYSTEM.CNF starts this program. It shows the logo and the title while it looks up the CD
// position of every file of the game for WILDARMS.EXE (the table at 0x80011020), writes the
// setting bytes at 0x80011018, and then starts OPENING.EXE, or WILDARMS.EXE with START held,
// through LoadExec.
// Its last four functions are main's func_800227EC-func_80022920 (unit 10770): the same
// instructions, relocated addresses aside, and its .sdata has the layout of 10770's (a deferred
// decision, AGENTS.md). The small functions at its start stand in for main's functions; those
// that the units it shares with main call carry main's names (reports/units.md, section 9).

#include "common.h"
#include <libapi.h>
#include <strings.h>
#include <memory.h>
#include "boot/8F70.h"

// .sdata, in the order and with the values of 10770's .sdata in main. The strings are named
// arrays: the .data (still assembly) points at them. Only D_800D2540, D_80034788, D_800D2548 and
// D_800347C4 have users in this program
u8              *D_800D2540 = (u8 *)0x80010000;
unk80011018_t   *D_80034788 = (unk80011018_t *)0x80011018;
RECT            D_800D2548 = { 0, 0, 0, 0 };
s32             D_80034794 = 0;
unk800D2554_t   D_80034798 = { 8, 10 };
s32             D_8003479C = 1;
s32             D_800347A0 = 6;
char            D_800347A4[] = "";
char            *D_800347A8 = D_800347A4;
char            D_800347AC[] = ".BIN";
char            D_800347B4[] = ".ADR";
char            D_800347BC[] = ".OVR";
char            D_800347C4[] = "cdrom:";

u8                  D_800D2C4E;     /* .sbss commons: this unit reaches them through $gp */
u8                  D_800D2C86;
s32                 D_80034860;
unkBootFile_t       *D_800348D4;
s32                 D_800348D8;
s32                 *D_800348E0;
s32                 D_80034940;
s32                 D_80034944;
s32                 D_80034948;
s32                 D_80034950;
s32                 D_80034954;
u32                 D_80034968;
s32                 D_8003496C;
s32                 D_80034974;
u32                 D_8003498C;
u32                 D_800349B0;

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
func_80019BA8
================
*/
void func_80019BA8( void )
{
}

/*
================
func_80019BB0
================
*/
void func_80019BB0( void )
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
func_80019BC0

Sets up the two display buffers (640x480, interlaced) and clears the frame buffer
================
*/
void func_80019BC0( void )
{
    SetDefDrawEnv( &D_80037728[0].draw, 0, 0, 640, 480 );
    SetDefDrawEnv( &D_80037728[1].draw, 0, 0, 640, 480 );
    SetDefDispEnv( &D_80037728[0].disp, 0, 0, 640, 480 );
    SetDefDispEnv( &D_80037728[1].disp, 0, 0, 640, 480 );
    D_80037728[0].draw.dtd = D_80037728[1].draw.dtd = 1;
    D_80037728[0].draw.dfe = D_80037728[1].draw.dfe = 0;
    D_80037728[0].draw.isbg = D_80037728[1].draw.isbg = 1;
    D_80037728[0].disp.isinter = D_80037728[1].disp.isinter = 1;
    func_8001AC64();
}

#ifdef NON_MATCHING
// NON_MATCHING: same instructions, register wall, open: retail loads the address of
// D_80037728[0].disp before it multiplies buf (base in $a3, offset in $v0); this multiplies first.
/*
================
func_80019CA0

Copies display buffer buf
================
*/
void func_80019CA0( DISPENV *disp, DRAWENV *draw, s32 buf )
{
    DISPENV *src;

    src = &D_80037728[buf].disp;
    *disp = *src;
    *draw = D_80037728[buf].draw;
}
#else
INCLUDE_ASM("asm/boot/nonmatchings/8F70", func_80019CA0);
#endif

/*
================
func_80019D64

Loads the font and its CLUT into VRAM at 960,256 and sets up the printer's texture page there
================
*/
void func_80019D64( void )
{
    RECT    rect;

    setRECT( &rect, 960, 256, 64, 256 );
    func_80064958( &rect, D_80011740 + IMAGE_CLUT_SIZE );
    setRECT( &rect, 960, 256, 16, 16 );
    LoadImage( &rect, (u_long *)D_80011740 );
    func_800646E0( 960, 256 );
}

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011420);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_8001142C);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011430);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011448);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011474);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011478);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011490);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011498);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800114AC);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800114B0);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800114B8);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_8001168C);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116B4);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116B8);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116BC);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116C0);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116C4);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116C8);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116CC);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116D0);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116D4);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116D8);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116DC);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116E0);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116E4);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116E8);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116EC);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116F0);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116F4);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116F8);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800116FC);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011700);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011704);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011708);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_8001170C);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011710);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011714);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011718);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_8001172C);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_8001173C);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011740);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80011940);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800137A0);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800137A4);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800139A4);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80014EDC);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80014EE0);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_800150E0);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80017808);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_8001780C);

INCLUDE_RODATA("asm/boot/nonmatchings/8F70", D_80017A0C);

/*
================
func_80019DF0

Loads the three logo images and their CLUTs into VRAM; fade and height are the logo's
brightness and the title's half height to start from
================
*/
void func_80019DF0( s32 fade, s32 height )
{
    RECT    rect;

    D_80034860 = 0;
    setRECT( &rect, 640, 0, 128, 96 );
    func_80064958( &rect, D_800137A4 + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 480, 256, 1 );
    LoadImage( &rect, (u_long *)D_800137A4 );
    setRECT( &rect, 768, 0, 64, 256 );
    func_80064958( &rect, D_80014EE0 + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 481, 256, 1 );
    LoadImage( &rect, (u_long *)D_80014EE0 );
    setRECT( &rect, 832, 0, 64, 256 );
    func_80064958( &rect, D_8001780C + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 482, 256, 1 );
    LoadImage( &rect, (u_long *)D_8001780C );
    D_80034940 = fade;
    D_80034948 = height;
}

/*
================
func_80019F38

Sets up the logo's timers and the title's draw area, and starts the file list at OPENING.EXE
and the position table at its start
================
*/
void func_80019F38( void )
{
    D_80034950 = 210;
    D_80034974 = 180;
    D_800326B0.y = 284;
    D_80034954 = 0;
    D_80034940 = 0;
    D_80034944 = 0;
    D_80034948 = 0;
    D_8003496C = 0;
    D_800326B0.h = 0;
    D_800348D4 = D_800114B0;
    D_800348D8 = 0;
    D_80046F60[0] = '\0';
    D_800348E0 = (s32 *)D_800D2580;
}

/*
================
func_80019F9C

Counts a frame
================
*/
void func_80019F9C( void )
{
    D_80034954++;
}

#ifdef NON_MATCHING
// NON_MATCHING: same size, calls and CFG; 17 words differ, all in one spot. Register wall, open:
// in the title's opening step, retail keeps the address of D_800326B0.y in $a1 for its load
// and store (lui/addiu, then 0($a1)); here CSE folds it into both (%lo). Tried: the updates in
// either order, y = y - step, ++ inside, a step local, nested ifs, a pointer to y.
// The frame needs two locals nothing reads (rect, tile): retail's frame has 8 unused bytes
// below disp and 0x20 between poly and mode (AGENTS.md, "Ongebruikte stackgebieden"); without
// them the frame is 0x20 short. With the register wall closed this is MATCH-PENDING (R17).
/*
================
main

Shows the logo, then the title, while it looks up the CD position of each file of the list
(one per frame). Once the list is done and the screen has faded out, it starts the first program
of the list through LoadExec: OPENING.EXE, or WILDARMS.EXE with START held. START with
L1+L2+R1+R2+SELECT resets the console instead
================
*/
void main( void )
{
    RECT            rect;           // R17: never used; retail has 8 unused bytes here
    DISPENV         disp;
    DRAWENV         draw;
    SPRT            sprt[6][2];
    POLY_FT4        poly[2][2];
    TILE            tile[2];        // R17: never used; retail has 0x20 unused bytes here
    DR_MODE         mode[2][2];
    DR_AREA         area[2][2];
    u_long          *ot;
    s32             buf;
    s32             exec;
    s32             i;
    SPRT            *s;
    POLY_FT4        *p;
    DR_AREA         *da;
    DR_MODE         *dm;

    exec = 0;
    buf = 0;
    D_80034788->unk_0 = 0xD8;
    D_80034788->unk_1 = 2;
    D_80034788->unk_2 = 3;
    D_80034788->unk_3 = 0;
    D_80034788->unk_4 = 1;
    D_80034788->unk_5 = 0;
    D_80034788->unk_6 = 0;
    D_80034788->unk_7 = 0;
    D_800D2C4E = D_80034788->unk_0;
    D_800D2C86 = D_80034788->unk_7;
    func_8001AB7C( 1, 0 );
    ResetGraph( 0 );
    func_80019BC0();
    func_80019D64();
    func_80019DF0( 0, 0 );
    func_80019F38();
    for ( ;; ) {
        D_800349B0 = PadRead( 1 );
        D_8003498C = ( D_80034968 ^ D_800349B0 ) & D_800349B0;
        D_80034968 = D_800349B0;
        if ( ( D_8003498C & PADstart ) && ( D_800349B0 & 0x10F ) == 0x10F ) {
            break;
        }
        buf ^= 1;
        ot = D_8003AB90[buf];
        ClearOTagR( ot, 512 );

        if ( D_80034950 != 0 ) {
            D_80034950--;
            STEP_UP( D_80034940, 128, 1 );
        } else if ( D_80034940 > 0 ) {
            STEP_DOWN( D_80034940, 0, 1 );
        } else if ( D_800326B0.y < 125 ) {
            if ( D_80034974 != 0 ) {
                D_80034974--;
            } else if ( D_800348D4->unk_0 < 0 ) {
                STEP_UP( D_80034944, 128, 1 );
            }
        }

        if ( D_80034940 != 0 ) {
            for ( i = 0; i < 4; i++ ) {
                s = &sprt[i][buf];
                SetSprt( s );
                SetSemiTrans( s, 1 );
                SetShadeTex( s, 0 );
                setRGB0( s, D_80034940, D_80034940, D_80034940 );
                s->clut = GetClut( 0, 480 );
            }
            s = &sprt[0][buf];
            setUV0( s, 0, 0 );
            setWH( s, 256, 32 );
            setXY0( s, 44, 190 );
            addPrim( ot, s );
            s = &sprt[1][buf];
            setUV0( s, 0, 32 );
            setWH( s, 168, 32 );
            setXY0( s, 300, 190 );
            addPrim( ot, s );
            s = &sprt[2][buf];
            setUV0( s, 0, 64 );
            setWH( s, 128, 32 );
            setXY0( s, 468, 190 );
            addPrim( ot, s );
            s = &sprt[3][buf];
            setUV0( s, 128, 64 );
            setWH( s, 128, 32 );
            setXY0( s, 256, 238 );
            addPrim( ot, s );
            da = &area[0][buf];
            SetDrawArea( da, &D_800326A8 );
            addPrim( ot, da );
            dm = &mode[0][buf];
            SetDrawMode( dm, 0, 0, GetTPage( 1, 1, 640, 0 ), &D_800D2548 );
            addPrim( ot, dm );
        }

        if ( D_80034950 == 0 && D_80034940 < 64 ) {
            if ( D_80034948 < 64 ) {
                D_80034948++;
            }
            if ( D_80034940 == 0 && D_800326B0.y >= 125 ) {
                D_8003496C++;
                D_800326B0.y -= D_8003496C >> 3;
                D_800326B0.h += D_8003496C >> 3;
            }
            for ( i = 0; i < 2; i++ ) {
                s = &sprt[4 + i][buf];
                SetSprt( s );
                SetSemiTrans( s, 0 );
                SetShadeTex( s, 0 );
                setRGB0( s, 128 - D_80034940 - D_80034944, 128 - D_80034940 - D_80034944,
                         128 - D_80034940 - D_80034944 );
                s->clut = GetClut( 0, 482 );
                setUV0( s, 0, i * 128 );
                setWH( s, 256, 128 );
                setXY0( s, 64 + i * 256, 156 - i * 32 );
                addPrim( ot, s );
            }
            da = &area[1][buf];
            SetDrawArea( da, &D_800326B0 );
            addPrim( ot, da );
            dm = &mode[1][buf];
            SetDrawMode( dm, 0, 0, GetTPage( 0, 1, 832, 0 ), &D_800D2548 );
            addPrim( ot, dm );
            for ( i = 0; i < 2; i++ ) {
                p = &poly[i][buf];
                SetPolyFT4( p );
                SetSemiTrans( p, 0 );
                SetShadeTex( p, 0 );
                setRGB0( p, 128 - D_80034940 - D_80034944, 128 - D_80034940 - D_80034944,
                         128 - D_80034940 - D_80034944 );
                p->tpage = GetTPage( 0, 1, 768, 0 );
                p->clut = GetClut( 0, 481 );
                setUV4( p, 0, i * 128, 255, i * 128, 0, 127 + i * 128, 255, 127 + i * 128 );
                setXY4( p, 64 + i * 256, 220 - D_80034948, 320 + i * 256, 220 - D_80034948,
                        64 + i * 256, 220 + D_80034948, 320 + i * 256, 220 + D_80034948 );
                addPrim( ot, p );
            }
        }

        if ( ( D_80034950 != 0 && D_80034940 == 128 ) || D_800326B0.y < 125 ) {
            for ( ;; ) {
                if ( D_800348D4->unk_0 != 0
                     && ( D_800348D4->unk_0 < 0 || !D_800D2C86 || D_800348D4->unk_2 != 0 ) ) {
                    break;
                }
                *D_800348E0 = 0;
                D_800348D4++;
                D_800348E0++;
            }
            if ( D_800348D4->unk_0 > 0 ) {
                func_80023030( D_80046F60, D_80011430[D_800348D4->unk_0], D_800348D4->unk_4,
                               D_80011478[D_800348D4->unk_1] );
                if ( !func_80023134( D_80046F60, (CdlLOC *)D_800348E0 ) ) {
                    *D_800348E0 = 0;
                }
                D_800348D8++;
                D_800348D4++;
                D_800348E0++;
            } else {
                *D_800348E0 = -1;
                D_80046F60[0] = '\0';
            }
        }

        if ( D_80034944 == 128 ) {
            exec = 1;
            break;
        }
        DrawSync( 0 );
        VSync( 0 );
        func_80019CA0( &disp, &draw, buf );
        PutDispEnv( &disp );
        PutDrawEnv( &draw );
        SetDispMask( 1 );
        DrawOTag( ot + 511 );
    }
    ResetGraph( 3 );
    func_8001AC08( 1, 0 );
    if ( exec ) {
        if ( D_800349B0 & PADstart ) {
            D_800348D4 = D_800114B8;
        } else {
            D_800348D4 = D_800114B0;
        }
        memcpy( D_80046F60, D_800347C4, sizeof( D_800347C4 ) );
        func_80023030( D_80046F60 + 6, D_80011430[D_800348D4->unk_0], D_800348D4->unk_4,
                       D_80011478[D_800348D4->unk_1] );
        _96_init();
        EnterCriticalSection();
        LoadExec( D_80046F60, 0x801FFFF0, 0 );
    } else {
        func_8001ACB0();
    }
}
#else
INCLUDE_ASM("asm/boot/nonmatchings/8F70", main);
#endif

INCLUDE_ASM("asm/boot/nonmatchings/8F70", func_8001AB7C);

INCLUDE_ASM("asm/boot/nonmatchings/8F70", func_8001AC08);

INCLUDE_ASM("asm/boot/nonmatchings/8F70", func_8001AC64);

INCLUDE_ASM("asm/boot/nonmatchings/8F70", func_8001ACB0);
