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
