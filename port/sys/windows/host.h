// host.h -- what the files of port/sys/windows/ give each other, and package.c
#ifndef PORT_WINDOWS_HOST_H
#define PORT_WINDOWS_HOST_H

int  Windows_Failed( void );                        // errno from Windows' last error; returns -1
void Windows_Say( const char *text, int wait );     // a box, by a new run of this program: wait for the player, or leave it there

#endif
