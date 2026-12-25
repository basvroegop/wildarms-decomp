// stop.c -- the 64-bit program stops because something is wrong: what is said of it, on every system
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "outside.h"

// wasm2c's names: "w2c_game_Btl_Frame". What C does not allow in one is a number: 0x5F for a _ in front, 0x24 for the $ of a bridge (port/tools/wasmtool.c),
// and what comes behind that one says nothing.
void Crash_PrintName( const char *name )
{
    unsigned    letter;
    int         length;

    while ( *name ) {
        if ( name[0] == '0' && name[1] == 'x' && sscanf( name, "0x%2X%n", &letter, &length ) == 1 && length == 4 ) {
            if ( letter == '$' ) {
                return;
            }
            name += length;
        } else {
            letter = *name++;
        }
        fputc( letter, stderr );
    }
}

static void Report( const char *format, va_list list )
{
    static _Atomic int is;

    if ( is++ ) {                                       // a fault in this very report, or another thread with the next one
        _exit( 3 );
    }
    fprintf( stderr, "[%5d] STOP ", running ? *(int *)At( *w2c_game_frameCount( running ) ) : 0 );
    vfprintf( stderr, format, list );
    fprintf( stderr, ", in\n" );
    Crash_PrintCalls();
}

void Crash_Stop( const char *format, ... )
{
    static char text[600];
    va_list     list;

    va_start( list, format );
    Report( format, list );
    va_end( list );
    if ( running ) {
        w2c_game_Inside_Stopped( running );             // to the player: in a box, with a window
    } else {
        va_start( list, format );
        vsnprintf( text, sizeof( text ), format, list );
        va_end( list );
        Say_InBox( text, 0 );                           // before there is an inside
    }
    _exit( 3 );
}

// without a word to the player
void Crash_StopQuietly( const char *format, ... )
{
    va_list list;

    va_start( list, format );
    Report( format, list );
    va_end( list );
    _exit( 3 );
}

// what wasm2c calls itself
void wasm_rt_trap( wasm_rt_trap_t trap )
{
    static const char *const names[] = {
        "nothing", "an access outside the memory", "a number that is too large", "a division by 0", "a number that is none", "a place that is never reached"
    };

    Crash_Stop( "%s", trap < sizeof( names ) / sizeof( *names ) ? names[trap] : "a fault" );
}

bool wasm_rt_is_initialized( void )
{
    return true;
}
