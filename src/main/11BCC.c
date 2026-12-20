// 11BCC.c -- the system start-up and shut-down, and the BIOS reset; placeholder unit name (R7;
// boundary evidence in reports/units.md)
// Also linked into SCUS_946.08 and OPENING.EXE, each after its own first file (reports/units.md,
// section 9).

#include "common.h"
#include <libapi.h>
#include <libcd.h>
#include "main/main.h"

// the BIOS reset vector
void (*biosReset)( void ) = (void (*)( void ))0xBFC00000;

/*
================
Sys_Init

Starts the system libraries: the callbacks, the CD, the sound (Snd_Init) and the GTE; with
padOnly only libetc's pad (boot and opening), else the game's controllers (func_80025504) and,
unless noCard, the memory cards
================
*/
void Sys_Init( s32 padOnly, s32 noCard )
{
    ResetCallback();
    CdInit();
    Snd_Init();
    if ( padOnly ) {
        PadInit( 0 );
    } else {
        func_80025504();
        if ( !noCard ) {
            InitCARD( 1 );
            StartCARD();
            _bu_init();
        }
    }
    InitGeom();
}

/*
================
Sys_Quit

Undoes Sys_Init (the same arguments)
================
*/
void Sys_Quit( s32 padOnly, s32 noCard )
{
    if ( padOnly ) {
        PadStop();
    } else {
        if ( !noCard ) {
            StopCARD();
        }
        func_80025584();
    }
    Snd_Quit();
    CdFlush();
    StopCallback();
}

/*
================
Sys_ClearVram

Clears the whole frame buffer
================
*/
void Sys_ClearVram( void )
{
    RECT    rect;

    setRECT( &rect, 0, 0, 640, 512 );
    ClearImage( &rect, 0, 0, 0 );
    DrawSync( 0 );
}

/*
================
Sys_Reset

Resets the console through the BIOS
================
*/
void Sys_Reset( void )
{
    biosReset();
}
