// main.c -- the beginning of the 64-bit program: the block, the functions, and then the main() of the inside (port/sys/main.c)
#include <stdio.h>
#include <stdlib.h>
#include "calls.h"
#include "outside.h"

struct w2c_env  env;
int             argCount;
char            **args;

int main( int argc, char **argv )
{
    static w2c_game instance;
    u32             functions = wasm2c_game_min_env_0x5F_indirect_function_table;

    argCount = argc;
    args = argv;
    Crash_Init();
    Block_Make();
    env.table.size = env.table.max_size = functions;
    env.table.data = calloc( functions, sizeof( *env.table.data ) );
    Calls_Init();
    running = &instance;
    wasm2c_game_instantiate( &instance, &env, NULL, NULL );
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

// a message in a box: there is no window yet (port/README.md, "64 bits")
void w2c_env_Host_Say( struct w2c_env *unused, u32 text, u32 goesOn )
{
    fprintf( stderr, "%s\n", (const char *)At( text ) );
}
