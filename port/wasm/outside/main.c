// main.c -- the beginning of the 64-bit program: the block, the functions, and then the main() of the inside (port/sys/main.c)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __ANDROID__
#include <fcntl.h>
#include <unistd.h>
#endif
#include "calls.h"
#include "outside.h"

struct w2c_env  env;
int             argCount;
char            **args;

#ifdef __ANDROID__
// What an app says on stderr goes nowhere. Its Java (port/android/app/) names a file for what comes before the program has its log.
static void SayInFile( void )
{
    const char  *path = getenv( "HOLMCROSS_SAYS" );
    int         file = path ? open( path, O_WRONLY | O_CREAT | O_TRUNC, 0644 ) : -1;

    if ( file >= 0 ) {
        dup2( file, STDERR_FILENO );
        close( file );
    }
}
#endif

int main( int argc, char **argv )
{
    static w2c_game instance;
    u32             functions = wasm2c_game_min_env_0x5F_indirect_function_table;

    if ( argc == 3 && !strcmp( argv[1], "--message" ) ) {
        return Say_Box( argv[2] );                      // from w2c_env_Host_Say: the inside is not needed for that
    }
#ifdef ON_WINDOWS
    Windows_Start( argc, argv );
#endif
#ifdef __ANDROID__
    SayInFile();
#endif
    argCount = argc;
    args = argv;
    Crash_Init();
    Block_Make();
    env.table.size = env.table.max_size = functions;
    env.table.data = calloc( functions, sizeof( *env.table.data ) );
    Calls_Init();
    running = &instance;
    wasm2c_game_instantiate( &instance, &env, NULL, NULL, NULL );
    w2c_game_0x5Fstart( &instance );
    return 0;
}

// what the inside has as its memory and its table of functions
wasm_rt_memory_t *w2c_env_memory( struct w2c_env *from )
{
    return &from->memory;
}

wasm_rt_funcref_table_t *w2c_env_0x5F_indirect_function_table( struct w2c_env *from )
{
    return &from->table;
}

u32 Inside_Room( u32 size )
{
    return w2c_game_malloc( running, size );
}

u32 Inside_Text( const char *text )
{
    u32 copy = text ? Inside_Room( strlen( text ) + 1 ) : 0;

    if ( copy ) {
        strcpy( At( copy ), text );
    }
    return copy;
}

#ifndef __ANDROID__                                     // android.c
void w2c_env_Host_ShowFiles( struct w2c_env *unused )
{
}

void w2c_env_Host_SecondSize( struct w2c_env *unused, u32 wanted, u32 w, u32 h )
{
    Word( w ) = Word( h ) = 0;
}

void w2c_env_Host_ShowSecond( struct w2c_env *unused, u32 dots, u32 w, u32 h, u32 part )
{
}

u32 w2c_env_Host_SecondTouch( struct w2c_env *unused, u32 what, u32 id, u32 x, u32 y )
{
    return 0;
}

void w2c_env_Host_TouchScreen( struct w2c_env *unused, u32 top, u32 bottom, u32 dpi, u32 edges )
{
}
#endif

u32 w2c_env_Host_System( struct w2c_env *unused )       // system_t of port/sys/port.h
{
#if defined( ON_WINDOWS )
    return 2;
#elif defined( AS_ON_MAC )
    return 1;
#elif defined( __ANDROID__ )
    return 3;
#else
    return 0;
#endif
}
