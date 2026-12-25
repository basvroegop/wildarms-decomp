// string.h -- texts and blocks of memory: port/psyq/libc.c
#ifndef PORT_STRING_H
#define PORT_STRING_H

#ifndef NULL
#define NULL    ( (void *)0 )
#endif

void    *memcpy( void *to, const void *from, int n );
void    *memset( void *to, int value, int n );
int     memcmp( const void *a, const void *b, int n );
void    *bzero( void *to, int n );

int     strlen( const char *s );
char    *strcpy( char *to, const char *from );
char    *strncpy( char *to, const char *from, int n );
char    *strcat( char *to, const char *from );

#endif
