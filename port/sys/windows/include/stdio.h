// stdio.h -- for Windows: what its C library does in another way (windows/posix.c)
#ifndef PORT_WINDOWS_STDIO_H
#define PORT_WINDOWS_STDIO_H

#include_next <stdio.h>
#include <stdarg.h>

// a whole message at a time: Windows has no buffer for lines, and without any each letter goes out by itself
#define fprintf         Windows_Print
#define vfprintf        Windows_PrintList
#define setvbuf         Windows_SetBuffer
#define rename          Windows_Rename          // over a file that is there
#define fclose          Windows_CloseFile       // for open_memstream

int  Windows_Print( FILE *to, const char *format, ... ) __attribute__(( format( gnu_printf, 2, 3 ) ));
int  Windows_PrintList( FILE *to, const char *format, va_list args );
int  Windows_SetBuffer( FILE *file, char *buffer, int kind, size_t size );
int  Windows_Rename( const char *from, const char *to );
int  Windows_CloseFile( FILE *file );
FILE *open_memstream( char **text, size_t *size );      // one at a time

#endif
