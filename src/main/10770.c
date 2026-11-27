// 10770.c -- boot, the frame callbacks and the main loop (main); placeholder unit name (R7)

#include "common.h"
#include <libapi.h>
#include <setjmp.h>
#include <libcd.h>
#include "main/main.h"

s16 D_800D2C38;                     /* .sbss commons: this unit reaches them through $gp */
s32 D_800D2C50;
u8  D_800D2C4E;
u8  D_800D2C4F;
s32 D_800D2EE8;
s32 D_800D2F58;
u8  D_800D2FB4;
s16 D_800D2FB6;
s16 D_800D2FC0;
volatile u32 D_800D300C;           // volatile: two loads in one argument list (func_80058A98)

/*
================
func_80021390

Installs func_800213D8 as the VSync callback
================
*/
void func_80021390( void )
{
    VSyncCallback( func_800213D8 );
}

/*
================
func_800213B8

Removes the VSync callback
================
*/
void func_800213B8( void )
{
    VSyncCallback( NULL );
}

/*
================
func_800213D8

The VSync callback: takes the horizontal-sync count and counts the VSync, runs the sound timers
(func_80063804), counts the play time and, with the settings' unk_3, D_800D2F58 up to D_800D2F5C;
unless D_8012D228's flag 0x80 is set, puts the mouse back (flag 0x2) and reads the mouse of each
port whose controller is one (type 0x12), setting flag 0x1
================
*/
void func_800213D8( void )
{
    s32 i;

    D_801322B8.unk_10 = GetRCnt( RCntCNT1 );
    D_801322B8.unk_0++;
    D_801322B8.unk_8++;
    func_80063804();
    if ( D_800D2C38 == 0 && !( D_800D2C50 & 0x80000004 ) && D_80133DD8.unk_0 <= 0x14996FE ) {
        D_80133DD8.unk_0++;
    }
    if ( D_800D2C38 == 0 && !( D_800D2C50 & 0x60000000 ) && D_80134268.unk_3
         && D_800D2F58 < D_800D2F5C ) {
        D_800D2F58++;
    }
    if ( D_8012D228.unk_1A & 0x80 ) {
        return;
    }
    if ( D_8012D228.unk_1A & 0x2 ) {
        SetMouse( 1, D_8012D228.unk_0.x, D_8012D228.unk_0.y );
    }
    D_8012D228.unk_1A &= ~0x1;
    for ( i = 0; i < 2; i++ ) {
        if ( D_8012D228.unk_1B[i][0] == 0 && D_8012D228.unk_1B[i][1] == 0x12 ) {
            D_8012D228.unk_1A |= 0x1;
            MouseRead( i, &D_8012D228.unk_0 );
        }
    }
}

/*
================
func_800215B0

Installs func_80021604 as the DrawSync callback
================
*/
void func_800215B0( void )
{
    DrawSyncCallback( func_80021604 );
}

/*
================
func_800215D8
================
*/
void func_800215D8( void )
{
    D_801322B8.unk_18 = GetRCnt( RCntCNT1 );
}

/*
================
func_80021604

The DrawSync callback: takes the horizontal-sync count at the first DrawSync of a frame
================
*/
void func_80021604( void )
{
    if ( D_801322B8.unk_24 == 0 ) {
        D_801322B8.unk_20 = GetRCnt( RCntCNT1 );
    }
}

/*
================
func_80021644

Sets the GTE rotation and translation from view; its scale is D_800C7640 while D_800D2FB4 bit 0x80
is set
================
*/
void func_80021644( unk8012CD38_t *view )
{
    VECTOR  trans;

    if ( D_800D2C50 & 0x40000000 ) {
        return;
    }
    view->unk_0 = ( view->unk_4.vz % 4096 ) / 170;
    if ( view->unk_0 < 0 ) {
        view->unk_0 += 24;
    }
    trans.vx = view->unk_C.vx;
    trans.vy = view->unk_C.vy;
    trans.vz = view->unk_C.vz - D_800D2EE8;
    RotMatrix( &view->unk_4, &view->unk_2C );
    if ( D_800D2FB4 & 0x80 ) {
        ScaleMatrix( &view->unk_2C, &D_800C7640 );
    } else {
        ScaleMatrix( &view->unk_2C, &view->unk_1C );
    }
    TransMatrix( &view->unk_2C, &trans );
    SetRotMatrix( &view->unk_2C );
    SetTransMatrix( &view->unk_2C );
}

/*
================
func_8002175C

func_80021644 without the D_800D2FB4 scale
================
*/
void func_8002175C( unk8012CD38_t *view )
{
    VECTOR  trans;

    if ( D_800D2C50 & 0x40000000 ) {
        return;
    }
    view->unk_0 = ( view->unk_4.vz % 4096 ) / 170;
    if ( view->unk_0 < 0 ) {
        view->unk_0 += 24;
    }
    trans.vx = view->unk_C.vx;
    trans.vy = view->unk_C.vy;
    trans.vz = view->unk_C.vz - D_800D2EE8;
    RotMatrix( &view->unk_4, &view->unk_2C );
    ScaleMatrix( &view->unk_2C, &view->unk_1C );
    TransMatrix( &view->unk_2C, &trans );
    SetRotMatrix( &view->unk_2C );
    SetTransMatrix( &view->unk_2C );
}

/*
================
func_8002184C
================
*/
void func_8002184C( void )
{
    func_800227EC( 0, D_800D2C4F );
    ResetGraph( 0 );
    func_8002298C();
    func_800255C0();
    func_80021390();
    func_800215B0();
    func_800646E0( 960, 256 );
}

/*
================
func_800218A4
================
*/
void func_800218A4( void )
{
    func_80023220();
    func_80023754();
    func_80023A28();
    func_80023C3C();
    func_80023FA8();
    func_80062924();
    func_8002423C();
    func_80062EF8();
    func_80066330();
}

/*
================
func_80021904
================
*/
void func_80021904( void )
{
    func_8002B510();
    func_80054AA8();
    func_80056C38();
    func_80052174();
    func_80056500();
    func_80055944();
    func_80058610();
    func_80090A9C();
    func_800A6548();
    func_80067698();
    func_80026938();
    func_80030058();
    func_8004BF6C();
    func_8002DAC4();
}

INCLUDE_ASM("asm/main/nonmatchings/10770", func_8002198C);

/*
================
func_80021D14

Sets D_800D2C4E bit 0x10 and returns to the setjmp in main
================
*/
void func_80021D14( void )
{
    D_800D2C4E |= 0x10;
    longjmp( D_8012CBE8, 0 );
}

INCLUDE_RODATA("asm/main/nonmatchings/10770", D_80011498);

INCLUDE_ASM("asm/main/nonmatchings/10770", main);

/*
================
func_80022684

While D_800D2C4E has 0x22: prints the debug line (the position at D_80133DD8.unk_408, the
actor's id) over the whole screen, then the overlays of func_8006BE7C and func_800A72C0
================
*/
void func_80022684( u_long *ot, void *prim )
{
    unk80133EBC_t       *pos;
    unkGame_t           *game;
    u8                  id;
    RECT                rect;

    game = &D_80133DD8;
    pos = game->unk_408;
    if ( D_800D2C4E & 0x22 ) {
        if ( !( D_800D2C50 & 0x60000000 ) ) {
            id = 0;
            if ( pos->unk_28 != 0 ) {
                id = func_8003ADE8( pos->unk_28 - 1 )->unk_4->unk_A;
            }
            prim = func_800647A0( 0, 12, ot, prim, "%2d (%04X,%04X)%2d %3d(%3d)\n",
                                  D_800D2FB4 ? D_800D2FB6 : D_800D2FC0, pos->unk_0.unk_4, pos->unk_0.unk_8,
                                  game->unk_410->unk_0, pos->unk_28, id );
            setRECT( &rect, 0, D_80104F08 * D_80134268.unk_E, D_80134268.unk_C, D_80134268.unk_E );
            SetDrawArea( prim, &rect );
            AddPrim( ot, prim );
        }
        prim = func_8006BE7C( ot, prim );
        func_800A72C0( ot, prim );
    }
}

/*
================
func_800227EC
================
*/
void func_800227EC( s32 arg0, s32 arg1 )
{
    ResetCallback();
    CdInit();
    func_80062804();
    if ( arg0 ) {
        PadInit( 0 );
    } else {
        func_80025504();
        if ( !arg1 ) {
            InitCARD( 1 );
            StartCARD();
            _bu_init();
        }
    }
    InitGeom();
}

/*
================
func_80022878

Undoes func_800227EC
================
*/
void func_80022878( s32 arg0, s32 arg1 )
{
    if ( arg0 ) {
        PadStop();
    } else {
        if ( !arg1 ) {
            StopCARD();
        }
        func_80025584();
    }
    func_800628C8();
    CdFlush();
    StopCallback();
}

/*
================
func_800228D4

Clears the whole frame buffer
================
*/
void func_800228D4( void )
{
    RECT    rect;

    setRECT( &rect, 0, 0, 640, 512 );
    ClearImage( &rect, 0, 0, 0 );
    DrawSync( 0 );
}

/*
================
func_80022920
================
*/
void func_80022920( void )
{
    D_800C7650();
}
