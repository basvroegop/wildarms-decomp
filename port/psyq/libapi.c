// libapi.c -- libapi: the BIOS's events, root counters, programs, controllers and memory card files
#include <sys/types.h>
#include <kernel.h>
#include <libapi.h>
#include "port.h"
#include "interrupt.h"

/* ===== Events ===== */

#define MAX_EVENTS      16
#define EVENT_ID        0xF1000000

static struct {
    unsigned long   desc, spec;
    long            (*handler)();
    int             open, enabled, happened;
} events[MAX_EVENTS];

long OpenEvent( unsigned long desc, long spec, long mode, long (*func)() )
{
    int i;

    for ( i = 0; i < MAX_EVENTS; i++ ) {
        if ( !events[i].open ) {
            events[i].desc = desc;
            events[i].spec = spec;
            events[i].handler = mode == EvMdINTR ? func : 0;
            events[i].open = 1;
            events[i].enabled = events[i].happened = 0;
            Log_Print( LOG_SYS, "OpenEvent( 0x%lX, 0x%lX, 0x%lX ) = %d", desc, spec, mode, i );
            return EVENT_ID | i;
        }
    }
    Port_Stop( "OpenEvent: more than %d events", MAX_EVENTS );
}

static int EventIndex( long event )
{
    int i = event & 0xFFFF;

    return ( event & 0xFFFF0000 ) == EVENT_ID && i < MAX_EVENTS && events[i].open ? i : -1;
}

long CloseEvent( long event )
{
    int i = EventIndex( event );

    if ( i < 0 ) {
        return 0;
    }
    events[i].open = 0;
    return 1;
}

long EnableEvent( long event )
{
    int i = EventIndex( event );

    if ( i < 0 ) {
        return 0;
    }
    events[i].enabled = 1;
    events[i].happened = 0;
    return 1;
}

long DisableEvent( long event )
{
    int i = EventIndex( event );

    if ( i < 0 ) {
        return 0;
    }
    events[i].enabled = 0;
    return 1;
}

// whether the event happened since the last test
long TestEvent( long event )
{
    int i = EventIndex( event );

    Interrupt_Deliver();
    if ( i < 0 || !events[i].happened ) {
        return 0;
    }
    events[i].happened = 0;
    return 1;
}

void Event_Deliver( unsigned long desc, unsigned long spec )
{
    int i;

    for ( i = 0; i < MAX_EVENTS; i++ ) {
        if ( events[i].open && events[i].enabled && events[i].desc == desc && events[i].spec == spec ) {
            events[i].happened = 1;
            if ( events[i].handler ) {
                events[i].handler();
            }
        }
    }
}

void UnDeliverEvent( unsigned long desc, unsigned long spec )
{
    int i;

    for ( i = 0; i < MAX_EVENTS; i++ ) {
        if ( events[i].open && events[i].desc == desc && events[i].spec == spec ) {
            events[i].happened = 0;
        }
    }
}

/* ===== Interrupts off ===== */

int EnterCriticalSection( void )
{
    return !Interrupt_Block( 1 );
}

void ExitCriticalSection( void )
{
    Interrupt_Block( 0 );
    Interrupt_Deliver();
}

/* ===== Root counters: only counter 1, the horizontal blanks, is used ===== */

static int counterStart;

static void CheckCounter( unsigned long spec, const char *function )
{
    if ( spec != RCntCNT1 ) {
        Port_Stop( "%s( 0x%lX ): only the horizontal blanks are counted", function, spec );
    }
}

long SetRCnt( unsigned long spec, unsigned short target, long mode )
{
    CheckCounter( spec, "SetRCnt" );
    counterStart = Clock_Lines();
    return 1;
}

long StartRCnt( unsigned long spec )
{
    CheckCounter( spec, "StartRCnt" );
    return 1;
}

long StopRCnt( unsigned long spec )
{
    CheckCounter( spec, "StopRCnt" );
    return 1;
}

long GetRCnt( unsigned long spec )
{
    CheckCounter( spec, "GetRCnt" );
    return ( Clock_Lines() - counterStart ) & 0xFFFF;
}

long ResetRCnt( unsigned long spec )
{
    CheckCounter( spec, "ResetRCnt" );
    counterStart = Clock_Lines();
    return 1;
}

/* ===== Programs ===== */

// A map program: its entry is a jump to its native main (port/sys/modules.c).
long Exec( struct EXEC *exec, long argc, char **argv )
{
    static unsigned long last;

    if ( !Module_IsNative( exec->pc0 ) ) {
        Port_Stop( "Exec: no native program at 0x%08lX (0x%lX bytes at 0x%08lX)", exec->pc0, exec->t_size, exec->t_addr );
    }
    if ( argc != 0 || exec->pc0 != last ) { // argc 0 is every frame's drawing
        last = exec->pc0;
        Log_Print( LOG_SYS, "Exec( 0x%08lX, %ld, %p )", exec->pc0, argc, argv );
    }
    ( (void (*)( long, char ** ))exec->pc0 )( argc, argv );
    return 1;
}

long LoadExec( char *name, unsigned long stack, unsigned long size )
{
    char    path[128];
    int     i;

    Log_Print( LOG_SYS, "LoadExec( \"%s\" )", name );
    for ( i = 0; i < 6 && name[i] == "cdrom:"[i]; i++ ) {
    }
    name += i == 6 ? 6 : 0;
    for ( i = 0; i < 127 && name[i]; i++ ) {
        path[i] = name[i];
    }
    path[i] = 0;
    Port_StartProgram( path );
}

// The game lends the scratchpad to its stack for speed. Its locals stay where they are here.
unsigned long SetSp( unsigned long sp )
{
    static unsigned long current = 0x801FFFF0;
    unsigned long before = current;

    current = sp;
    return before;
}

/* ===== The controllers ===== */

static unsigned char    *padBuffers[2];
static int              padRunning;

long InitPAD( char *buffer0, long size0, char *buffer1, long size1 )
{
    Log_Print( LOG_PAD, "InitPAD( %p, %ld, %p, %ld )", buffer0, size0, buffer1, size1 );
    padBuffers[0] = (unsigned char *)buffer0;
    padBuffers[1] = (unsigned char *)buffer1;
    buffer0[0] = buffer1[0] = 0xFF;
    return 1;
}

long StartPAD( void )
{
    Log_Print( LOG_PAD, "StartPAD()" );
    padRunning = 1;
    return 1;
}

void StopPAD( void )
{
    Log_Print( LOG_PAD, "StopPAD()" );
    padRunning = 0;
}

void ChangeClearPAD( long value )
{
}

// the first port has a digital controller, the second is empty
void Pad_Refresh( void )
{
    static unsigned last;
    unsigned        buttons = Input_Buttons( 0 );

    if ( !padRunning || !padBuffers[0] ) {
        return;
    }
    if ( buttons != last ) {
        Log_Print( LOG_PAD, "buttons 0x%04X", buttons );
        last = buttons;
    }
    padBuffers[0][0] = 0;                   // the read went well
    padBuffers[0][1] = 0x41;                // a digital controller, two bytes
    padBuffers[0][2] = ~buttons;            // a held button is a 0 bit
    padBuffers[0][3] = ~buttons >> 8;
    padBuffers[1][0] = 0xFF;                // nothing there
}

/* ===== Memory cards: for now there is none in either slot (step 6) ===== */

#define NO_CARD     "no memory card in the slots until step 6"

void InitCARD( long val )
{
    Port_Stub( "InitCARD", NO_CARD );
}

long StartCARD( void )
{
    return 1;
}

long StopCARD( void )
{
    return 1;
}

void _bu_init( void )
{
}

void _96_init( void )
{
}

void _new_card( void )
{
}

// Asking an empty slot ends in a time-out: _card_info and _card_load report it to the software events, a write of a
// block to the hardware ones.
long _card_info( long chan )
{
    Log_Print( LOG_CARD, "_card_info( 0x%lX ): time-out", chan );
    Event_Deliver( SwCARD, EvSpTIMOUT );
    return 1;
}

long _card_load( long chan )
{
    Log_Print( LOG_CARD, "_card_load( 0x%lX ): time-out", chan );
    Event_Deliver( SwCARD, EvSpTIMOUT );
    return 1;
}

long _card_write( long chan, long block, unsigned char *buf )
{
    Log_Print( LOG_CARD, "_card_write( 0x%lX, %ld ): time-out", chan, block );
    Event_Deliver( HwCARD, EvSpTIMOUT );
    return 1;
}

long format( char *device )
{
    Log_Print( LOG_CARD, "format( \"%s\" ) fails", device );
    return 0;
}

long open( char *name, unsigned long mode )
{
    Log_Print( LOG_CARD, "open( \"%s\", 0x%lX ) fails", name, mode );
    return -1;
}

long close( long fd )
{
    return -1;
}

long read( long fd, void *buf, long n )
{
    return -1;
}

long write( long fd, void *buf, long n )
{
    return -1;
}

long lseek( long fd, long offset, long mode )
{
    return -1;
}

long erase( char *name )
{
    Log_Print( LOG_CARD, "erase( \"%s\" ) fails", name );
    return 0;
}

long undelete( char *name )
{
    Log_Print( LOG_CARD, "undelete( \"%s\" ) fails", name );
    return 0;
}

long rename( char *from, char *to )
{
    Log_Print( LOG_CARD, "rename( \"%s\", \"%s\" ) fails", from, to );
    return 0;
}

struct DIRENTRY *firstfile( char *name, struct DIRENTRY *entry )
{
    Log_Print( LOG_CARD, "firstfile( \"%s\" ): none", name );
    return 0;
}

struct DIRENTRY *nextfile( struct DIRENTRY *entry )
{
    return 0;
}

/* ===== The kanji font in the BIOS ===== */

long Krom2RawAdd( unsigned long code )
{
    static const unsigned char blank[30];   // 16 x 15 dots

    Port_Stub( "Krom2RawAdd", "no kanji font: an empty character" );
    return (long)blank;
}
