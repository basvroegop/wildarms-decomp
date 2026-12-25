// window.c -- for the 64-bit program, which has no window yet (port/README.md, "64 bits")
#include <stdio.h>
#include <stdlib.h>
#include "port.h"

int             windowOpen;
int             windowFull, windowWhole;
int             windowKeyboard;
volatile int    screenW, screenH;
int             windowSkipped;

int Window_Possible( void )
{
    return 0;
}

int Window_Message( const char *text )
{
    fprintf( stderr, "%s\n", text );
    return 1;
}

void Window_Init( void )
{
}

void Window_Open( void )
{
    Port_Stop( "this program has no window yet: --headless" );
}

void Window_Run( void )
{
    Port_Exit( 0 );
}

void Window_OpenSound( void (*fill)( short *out, int count ) )
{
}

unsigned *Window_Buffer( void )
{
    static unsigned *dots;

    if ( !dots ) {
        dots = malloc( PICTURE_DOTS * sizeof( *dots ) );
    }
    return dots;
}

void Window_Show( int w, int h, int more, int by )
{
}

void Window_TakeText( int on )
{
}

int Window_NextLetter( void )
{
    return 0;
}

void Window_LogPictures( void )
{
}
