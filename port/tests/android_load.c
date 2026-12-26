// android_load.c -- starts the game as an app does: loads libgame.so and calls its main() in a thread with the stack that Java's have (port/STUDY-ANDROID.md)
//
//     ZIG_LIBC=/opt/android/libc.txt zig cc -target aarch64-linux-android.30 -o build/port/wasm/android/inapp port/tests/android_load.c -L/opt/android/lib -ldl
//     WILDARMS_DISC="disc/Wild Arms (USA).bin" PROGRAM="qemu-aarch64 build/port/wasm/android/inapp" python3 port/tests/wasm.py          both in the image wildarms-android
// "inapp --piece LIBRARY" loads what port/android/zigtest/ makes, and calls that.
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int  argCount;
static char **args;

static void *Load( const char *path, const char *name )
{
    void *library = dlopen( path, RTLD_NOW | RTLD_GLOBAL ), *function = library ? dlsym( library, name ) : NULL;

    if ( !function ) {
        fprintf( stderr, "%s\n", dlerror() );
        exit( 3 );
    }
    return function;
}

static void *Run( void *unused )
{
    exit( ( (int (*)( int, char ** ))Load( "build/port/wasm/android/libgame.so", "main" ) )( argCount, args ) );
}

int main( int argc, char **argv )
{
    pthread_attr_t  how;
    pthread_t       thread;

    if ( argc == 3 && !strcmp( argv[1], "--piece" ) ) {
        printf( "%d\n", ( (int (*)( void *, void *, int ))Load( argv[2], "Java_app_holmcross_zigtest_ZigTest_answer" ) )( NULL, NULL, 42 * 42 * 42 ) );
        return 0;
    }
    argCount = argc;
    args = argv;
    pthread_attr_init( &how );
    pthread_attr_setstacksize( &how, 1040 * 1024 );
    pthread_create( &thread, &how, Run, NULL );
    pthread_join( thread, NULL );
    return 0;
}
