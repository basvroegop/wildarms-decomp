// 10770.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include <libapi.h>
#include <setjmp.h>
#include <libcd.h>
#include "main/main.h"

s32 D_800D2C50;                     /* .sbss commons: this unit reaches them through $gp */
u8  D_800D2C4E;
u8  D_800D2C4F;
s32 D_800D2EE8;
u8  D_800D2FB4;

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

INCLUDE_ASM("asm/main/nonmatchings/10770", func_800213D8);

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

INCLUDE_RODATA("asm/main/nonmatchings/10770", D_800114AC);

INCLUDE_ASM("asm/main/nonmatchings/10770", func_80022684);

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
