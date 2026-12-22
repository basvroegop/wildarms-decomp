// sys_init.c -- the system start-up and shut-down, and the BIOS reset
// Also linked into SCUS_946.08 and OPENING.EXE, each after its own first file (reports/units.md,
// section 9).
// Starts at file offset 0x11BCC of WILDARMS.EXE (its place in the other programs: their
// config/*.yaml), formerly 11BCC.c; the file name is invented (R7).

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
padOnly only libetc's pad (boot and opening), else the game's controllers (Sys_InitPads) and,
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
        Sys_InitPads();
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
        Sys_StopPads();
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
