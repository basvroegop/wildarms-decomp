// host.h -- what the inside of the 64-bit program asks of its outside, beside what WASI has (files, clocks, threads) and SDL2 (sdl.h)
//
// Inside is everything that is compiled for wasm32: the whole port. Outside (port/wasm/outside/) is what an operating system does. A pointer is a number
// of 32 bits here; there it gets the place of the block added.
#ifndef PORT_WASM_HOST_H
#define PORT_WASM_HOST_H

#define HOST( name )    __attribute__(( import_module( "env" ), import_name( #name ) )) name

// The same wasm, and the C that is made of it, is for every system: what depends on that is asked for while the program runs.
int  HOST( Host_System )( void );                                       // system_t of port.h
int  HOST( Host_Processors )( void );
int  HOST( Host_ZoneOffset )( long long time );                         // seconds that the clock on the wall is ahead of UTC then

int  HOST( Host_Folder )( char *to, int size );                         // the folder the program was started in; its length, 0: none
int  HOST( Host_ProgramFile )( char *to, int size );                    // the program itself; the length of the path without a 0 behind it, 0: unknown
int  HOST( Host_SameFile )( int from, int to );                           // dup2; 0: errno's number is not 0
int  HOST( Host_RealPath )( const char *path, char *to, int size );     // where links lead; 0: errno's number is not 0

int  HOST( Host_Wait )( volatile int *word, int value, long long nanoseconds );     // as wasm's memory.atomic.wait32 and .notify
int  HOST( Host_Wake )( volatile int *word, int count );
void HOST( Host_LendThread )( void );                                   // never returns: SDL's thread for the sound takes the place of this one (sdl.c)

void HOST( Host_PrintCalls )( void );                                   // to stderr: the functions that are running, the last first
void HOST( Host_HoldSignals )( void );                                  // SIGTERM and its like, in this thread and all that it starts from now on
void HOST( Host_WaitForSignal )( char *name, int size );                // for one of those
void HOST( Host_Say )( const char *text, int goesOn );                  // in a box; goesOn: a warning, no end
void HOST( Host_ShowFiles )( void );                                    // the app's page for them, on Android
void HOST( Host_SecondSize )( int wanted, int *w, int *h );             // of the display below the game, on Android; 0: there is none. wanted: show there what comes with:
void HOST( Host_ShowSecond )( const unsigned *dots, int w, int h, const int part[4] );      // a picture of 0xRRGGBB for it, and x, y, w, h of what is new on it
int  HOST( Host_SecondTouch )( int *what, int *id, int *x, int *y );   // the next finger on it: lowerFinger_t of port.h, in the dots of its picture; 0: no more
// On Android: the screen's dots per inch, and how many of them the camera takes at the left, above, at the right and below. Between top and bottom a thumb
// lies at the sides, and the system's gestures are to stay away there; 0, 0: nowhere.
void HOST( Host_TouchScreen )( int top, int bottom, int *dpi, int edges[4] );

// One question to a server (port/sys/net.h). body is from malloc.
void HOST( Host_Ask )( const char *agent, const char *url, const char *post, const char *type, int *status, char **body, unsigned *size );

#endif
