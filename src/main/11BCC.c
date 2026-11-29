// 11BCC.c -- the system start-up and shut-down, and the BIOS reset; placeholder unit name (R7;
// boundary evidence in reports/units.md)
// Also linked into SCUS_946.08 and OPENING.EXE, each after its own first file (reports/units.md,
// section 9).

#include "common.h"
#include <libapi.h>
#include <libcd.h>
#include "main/main.h"

// the BIOS reset vector
void (*D_800C7650)( void ) = (void (*)( void ))0xBFC00000;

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

Resets the console through the BIOS
================
*/
void func_80022920( void )
{
    D_800C7650();
}
