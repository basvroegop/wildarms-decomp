// piece.c -- what the test app compiles on the device: a function that Java calls, with something of the C library, of the mathematical one, and of zig's own runtime
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void *Work( void *number )
{
    *(double *)number = cbrt( *(double *)number );
    return NULL;
}

// 42, when all of it works
__attribute__(( visibility( "default" ) )) int Java_app_holmcross_zigtest_ZigTest_answer( void *env, void *class, int number )
{
    double              root = number;
    unsigned __int128   large = (unsigned __int128)number << 70;
    pthread_t           thread;
    char                text[32];

    if ( pthread_create( &thread, NULL, Work, &root ) || pthread_join( thread, NULL ) ) {
        return -1;
    }
    snprintf( text, sizeof( text ), "%.3f", root );
    if ( strcmp( text, "42.000" ) || (int)( large / ( (unsigned __int128)number << 65 ) ) != 32 ) {
        return -2;
    }
    return atoi( text );
}
