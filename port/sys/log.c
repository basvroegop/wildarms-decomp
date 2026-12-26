// log.c -- messages: the log of library calls, stops, and functions that only pretend
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include "port.h"
#include "modmade.h"
#include "../psyq/between.h"
#include "../psyq/middle.h"

static const char *const kindNames[LOG_COUNT] = { "sys", "cd", "gpu", "snd", "pad", "card", "win", "mid", "prim", "dots", "press" };

static int kinds;

#define MAX_STUBS       64

static struct {
    const char  *name, *what;
    int         calls;
} stubs[MAX_STUBS];

int Log_SetKinds( const char *list )
{
    while ( *list ) {
        size_t  len = strcspn( list, "," );
        int     i;

        if ( len == 3 && !strncmp( list, "all", 3 ) ) {
            kinds |= ( 1 << LOG_COUNT ) - 1 - ( 1 << LOG_PRIM ) - ( 1 << LOG_WIN ) - ( 1 << LOG_MID ) - ( 1 << LOG_DOTS );
        } else {
            for ( i = 0; i < LOG_COUNT; i++ ) {
                if ( strlen( kindNames[i] ) == len && !strncmp( list, kindNames[i], len ) ) {
                    kinds |= 1 << i | ( i == LOG_PAD ? 1 << LOG_PRESS : 0 );
                    break;
                }
            }
            if ( i == LOG_COUNT ) {
                return 0;
            }
        }
        list += len;
        list += *list == ',';
    }
    return 1;
}

void Log_LeaveOut( logKind_t kind )
{
    kinds &= ~( 1 << kind );
}

int Log_On( logKind_t kind )
{
    return kinds >> kind & 1;
}

static void Print( const char *kind, const char *format, va_list args )
{
    fprintf( stderr, "[%5d] %-4s ", frameCount, kind );
    vfprintf( stderr, format, args );
    fputc( '\n', stderr );
}

void Log_Print( logKind_t kind, const char *format, ... )
{
    va_list args;

    if ( Log_On( kind ) && !sidesRunning ) {
        va_start( args, format );
        Print( kindNames[kind], format, args );
        va_end( args );
    }
}

void Log_Always( const char *format, ... )
{
    va_list args;

    va_start( args, format );
    Print( "port", format, args );
    va_end( args );
}

void Port_Stop( const char *format, ... )
{
    va_list args;
    char    text[512];

    va_start( args, format );
    vsnprintf( text, sizeof( text ), format, args );
    va_end( args );
    fprintf( stderr, "[%5d] STOP %s\n", frameCount, text );
    Crash_PrintCalls();
    Record_Stop();
    Sound_Finish();
    Cover_Write();
    Package_SayStop( text );
    fflush( stderr );
    _exit( 2 );                                 // not exit: the other thread may be in the graphics driver
}

void Port_MissingFunction( const char *name )
{
    Port_Stop( "the library function %s is not written yet (port/psyq/)", name );
}

void Port_Stub( const char *name, const char *what )
{
    int i;

    for ( i = 0; i < MAX_STUBS && stubs[i].name; i++ ) {
        if ( !strcmp( stubs[i].name, name ) ) {
            stubs[i].calls++;
            return;
        }
    }
    if ( i < MAX_STUBS ) {
        stubs[i].name = name;
        stubs[i].what = what;
        stubs[i].calls = 1;
    }
    Log_Always( "stub: %s: %s", name, what );
}

void Port_Exit( int code )
{
    int i;

    Log_Always( "end after %d frames, %d vertical blanks", frameCount, Clock_VBlanks() );
    for ( i = 0; i < MAX_STUBS && stubs[i].name; i++ ) {
        Log_Always( "stub %-24s %6d calls", stubs[i].name, stubs[i].calls );
    }
    Port_LogTimes();
    Middle_LogTimes();
    Window_LogPictures();
    QuickSave_Finish();
    Made_Stop();
    Leave_Finish();
    Settings_Save();
    Achievements_End();
    Sound_Finish();
    Between_Report();
    MiddleTest_Report();
    Twins_Report();
    SoundTwins_Report();
    Cover_Write();
    Package_End();
    fflush( stderr );       // and no other file: a thread that waits for the disc holds that one
    _exit( code );
}
