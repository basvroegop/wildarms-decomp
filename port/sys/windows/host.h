// host.h -- what the files of port/sys/windows/ give each other, package.c, and the outside of the 64-bit program (port/wasm/outside/windows/)
#ifndef PORT_WINDOWS_HOST_H
#define PORT_WINDOWS_HOST_H

int  Windows_Failed( void );                        // posix.c: errno from Windows' last error; returns -1

/* ===== shell.c ===== */

int  Windows_DataFolder( char *folder, int size );  // the player's, with /; 0: Windows does not say
void Windows_TurnSlashes( char *path );             // \ to /
void Windows_TakeOptions( int argc, char **argv );  // the paths in them, and what SDL2 is told before all else
void Windows_Say( const char *text, int wait );     // a box, by a new run of this program: wait for the player, or leave it there
int  Windows_ShowBox( const char *text );           // what that run does; returns its exit code
void Windows_NeedSdl( void );                       // says so and ends when SDL2 is not beside the program

/* ===== faults.c ===== */

int  Windows_FaultNumber( unsigned code );          // the signal Linux would send for it, 0 for what is no fault
const char *Windows_FaultName( int number );
int  Windows_ModuleOf( const void *address, char *name, int size, unsigned long long *from );    // the library an address is in; 0: none

#endif
