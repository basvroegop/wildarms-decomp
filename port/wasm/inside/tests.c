// tests.c -- for the 64-bit program: the tests that look into an i386 processor (cover.c, twins.c, soundtwins.c, filmtwins.c) are not in it
#include "port.h"

int  Cover_Start( const char *argument )        { return 0; }
void Cover_Write( void )                        { }
int  Twins_Start( const char *argument )        { return 0; }
void Twins_Report( void )                       { }
int  SoundTwins_Start( void )                   { return 0; }
void SoundTwins_Report( void )                  { }
int  FilmTwins_Choose( const char *path )       { return 0; }
int  FilmTwins_On( void )                       { return 0; }
void FilmTwins_Run( void )                      { Port_Exit( 1 ); }
