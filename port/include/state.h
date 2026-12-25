// state.h -- which variables belong to a save state (port/sys/state.c), said beside the variables themselves
//
// A state goes by names, not by places, so that another build can take it up. Each file of port/sys/, port/psyq/ and port/game/ says of
// every variable of its own what becomes of it:
//
//     STATE_PART( 1, a, b );               kept, as version 1. No address of ours is in it
//     STATE_CONSOLE( 1, a );               kept. It has addresses in it, all of them in the console's memory
//     STATE_MEMORY( 1, a, size );          a points to so many bytes: those are kept
//     STATE_OUT( "why", a, b );            not kept: the running program's own stays
//
// or port/stateless.txt says it of the whole file. The variables of the game's own C (src/) are found by modtool. Linking fails when a variable
// is in none of these (modtool states), and port/tests/states.py when an address of ours is in a state.
//
// States have to outlive the build they come from. So port/stateparts.txt has every part there has ever been with its version and its size, and
// linking also fails when one is not in there (port/tools/stateparts.py): a part that has changed needs the next version, and
// something that turns the old one into it (olderParts in state.c). A new part begins anew when a state lacks it.
//
// What a part holds must mean the same in every build and on every system: no pointers of ours, no `long` in port/sys/. A part that is
// laid out in another way gets the next version. For a table that is made when it is first needed and then left out there is a trap:
// the state may come from a program that had it into one that has not. So make it at the start, or keep it.
//
// The names have at most 16 variables. They go in a file after the variables, or in a function after a variable of its own.
#ifndef PORT_STATE_H
#define PORT_STATE_H

enum { STATE_IS_OUT, STATE_IS_PART, STATE_IS_CONSOLE, STATE_IS_MEMORY };

typedef struct {
    const char  *name;                      // "port/psyq/libcd.c:sector"
    void        *at;                        // STATE_IS_MEMORY: of the pointer
    unsigned    size;
    int         kind, version;
} statePart_t;

#define STATE_RECORD( variable, size, kind, version ) \
    static const statePart_t statePart_##variable __attribute__(( section( "state_parts" ), used, aligned( 4 ) )) = \
        { __FILE__ ":" #variable, (void *)&variable, size, kind, version }

#define STATE_1( kind, version, a )         STATE_RECORD( a, sizeof( a ), kind, version )
#define STATE_2( kind, version, a, ... )    STATE_1( kind, version, a ); STATE_1( kind, version, __VA_ARGS__ )
#define STATE_3( kind, version, a, ... )    STATE_1( kind, version, a ); STATE_2( kind, version, __VA_ARGS__ )
#define STATE_4( kind, version, a, ... )    STATE_1( kind, version, a ); STATE_3( kind, version, __VA_ARGS__ )
#define STATE_5( kind, version, a, ... )    STATE_1( kind, version, a ); STATE_4( kind, version, __VA_ARGS__ )
#define STATE_6( kind, version, a, ... )    STATE_1( kind, version, a ); STATE_5( kind, version, __VA_ARGS__ )
#define STATE_7( kind, version, a, ... )    STATE_1( kind, version, a ); STATE_6( kind, version, __VA_ARGS__ )
#define STATE_8( kind, version, a, ... )    STATE_1( kind, version, a ); STATE_7( kind, version, __VA_ARGS__ )
#define STATE_9( kind, version, a, ... )    STATE_1( kind, version, a ); STATE_8( kind, version, __VA_ARGS__ )
#define STATE_10( kind, version, a, ... )   STATE_1( kind, version, a ); STATE_9( kind, version, __VA_ARGS__ )
#define STATE_11( kind, version, a, ... )   STATE_1( kind, version, a ); STATE_10( kind, version, __VA_ARGS__ )
#define STATE_12( kind, version, a, ... )   STATE_1( kind, version, a ); STATE_11( kind, version, __VA_ARGS__ )
#define STATE_13( kind, version, a, ... )   STATE_1( kind, version, a ); STATE_12( kind, version, __VA_ARGS__ )
#define STATE_14( kind, version, a, ... )   STATE_1( kind, version, a ); STATE_13( kind, version, __VA_ARGS__ )
#define STATE_15( kind, version, a, ... )   STATE_1( kind, version, a ); STATE_14( kind, version, __VA_ARGS__ )
#define STATE_16( kind, version, a, ... )   STATE_1( kind, version, a ); STATE_15( kind, version, __VA_ARGS__ )
#define STATE_NTH( a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, which, ... )     which
#define STATE_EACH( kind, version, ... ) \
    STATE_NTH( __VA_ARGS__, STATE_16, STATE_15, STATE_14, STATE_13, STATE_12, STATE_11, STATE_10, STATE_9, STATE_8, STATE_7, STATE_6, \
               STATE_5, STATE_4, STATE_3, STATE_2, STATE_1, 0 )( kind, version, __VA_ARGS__ )

#define STATE_PART( version, ... )          STATE_EACH( STATE_IS_PART, version, __VA_ARGS__ )
#define STATE_CONSOLE( version, ... )       STATE_EACH( STATE_IS_CONSOLE, version, __VA_ARGS__ )
#define STATE_MEMORY( version, pointer, size )  STATE_RECORD( pointer, size, STATE_IS_MEMORY, version )
#define STATE_OUT( why, ... )               STATE_EACH( STATE_IS_OUT, 0, __VA_ARGS__ )

#endif
