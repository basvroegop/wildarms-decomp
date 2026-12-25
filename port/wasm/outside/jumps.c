// jumps.c -- setjmp and longjmp for the inside of the 64-bit program
//
// They are the machine's own: the functions of the inside run on the machine's stack like any other. For each place the inside keeps a jmp_buf at, there is
// one of the machine's here. What the inside has of its own beside that is its stack for variables with an address.
#include "calls.h"
#include "outside.h"

#define PLACES          8

static struct {
    u32         address, stack;
    jmp_buf     jump;
} places[PLACES];

static _Thread_local int    value;

jmp_buf *Jumps_At( w2c_game *instance, u32 address )
{
    int i;

    for ( i = 0; places[i].address && places[i].address != address; i++ ) {
        if ( i == PLACES - 1 ) {
            Crash_Stop( "more places for setjmp than %d", PLACES );
        }
    }
    places[i].address = address;
    places[i].stack = *w2c_game_0x5F_stack_pointer( instance );
    value = 0;
    return &places[i].jump;
}

int Jumps_Value( void )
{
    return value;
}

void w2c_env_Host_LongJump( struct w2c_env *unused, u32 address, u32 gives )
{
    int i;

    for ( i = 0; i < PLACES && places[i].address != address; i++ ) {
    }
    if ( i == PLACES ) {
        Crash_Stop( "a longjmp without a setjmp" );
    }
    *w2c_game_0x5F_stack_pointer( running ) = places[i].stack;
    value = gives;
    _longjmp( places[i].jump, 1 );
}
