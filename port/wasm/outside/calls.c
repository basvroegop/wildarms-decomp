// calls.c -- calls through pointers that wasm alone would not let pass
//
// - To an address of the console. The game's tables on the disc hold those, and an overlay's functions are called by theirs. When the disc's data is read,
//   port/sys/modules.c writes a jump over the beginning of each function, for an i386: "mov eax, function; jmp eax". Inside, a function's
//   address is its number in wasm's table, so that number stands in the jump, and here it is read. So this goes for all programs and overlays of the disc,
//   and whichever is loaded there now is called, as on the console.
// - With other arguments than the function has, or for a result that it does not give: the game's old C does that. What is too much is left out, what is
//   missing is 0. For a result that a function does not give, the caller gets what its last call gave, as on the console, where it is still in the
//   register for results (port/tools/wasmtool.c, "ir").
#include <stdarg.h>
#include <stdio.h>
#include "calls.h"
#include "outside.h"

#define JUMP_SIZE       7
#define ARGUMENTS       12

/* ===== Other arguments ===== */

typedef struct {
    int     takes, gives;               // so many numbers of 32 bits; gives: 0 or 1
} shape_t;

static wasm_rt_func_type_t              types[ARGUMENTS + 1][2];        // NULL: no function of the inside is so
static _Thread_local wasm_rt_function_ptr_t     toCall;                 // for the bridge that is called next
static _Thread_local shape_t                    toCallShape;

static int ShapeOf( wasm_rt_func_type_t type, shape_t *to )
{
    int takes, gives;

    for ( takes = 0; takes <= ARGUMENTS; takes++ ) {
        for ( gives = 0; gives < 2; gives++ ) {
            if ( types[takes][gives] && !memcmp( types[takes][gives], type, TYPE_SIZE ) ) {
                to->takes = takes;
                to->gives = gives;
                return 1;
            }
        }
    }
    return 0;
}

#define T0
#define T1      , u32
#define T2      T1, u32
#define T3      T2, u32
#define T4      T3, u32
#define T5      T4, u32
#define T6      T5, u32
#define T7      T6, u32
#define T8      T7, u32
#define T9      T8, u32
#define T10     T9, u32
#define T11     T10, u32
#define T12     T11, u32
#define A0
#define A1      , a[0]
#define A2      A1, a[1]
#define A3      A2, a[2]
#define A4      A3, a[3]
#define A5      A4, a[4]
#define A6      A5, a[5]
#define A7      A6, a[6]
#define A8      A7, a[7]
#define A9      A8, a[8]
#define A10     A9, a[9]
#define A11     A10, a[10]
#define A12     A11, a[11]

#define CASE( n )                                                               \
    case n:                                                                     \
        if ( shape.gives ) {                                                    \
            return ( (u32 (*)( w2c_game * T##n ))function )( instance A##n );   \
        }                                                                       \
        *last = 0;                                                              \
        ( (void (*)( w2c_game * T##n ))function )( instance A##n );             \
        return *last;

static u32 Call( w2c_game *instance, const u32 *a )
{
    wasm_rt_function_ptr_t  function = toCall;
    shape_t                 shape = toCallShape;
    u32                     *last = At( *w2c_game_lastResult( instance ) );

    switch ( shape.takes ) {
    CASE( 0 ) CASE( 1 ) CASE( 2 ) CASE( 3 ) CASE( 4 ) CASE( 5 ) CASE( 6 ) CASE( 7 ) CASE( 8 ) CASE( 9 ) CASE( 10 ) CASE( 11 ) CASE( 12 )
    }
    return 0;
}

// The caller gives n arguments. A result it does not want does no harm.
#define P0
#define P1      , u32 a1
#define P2      P1, u32 a2
#define P3      P2, u32 a3
#define P4      P3, u32 a4
#define P5      P4, u32 a5
#define P6      P5, u32 a6
#define P7      P6, u32 a7
#define P8      P7, u32 a8
#define P9      P8, u32 a9
#define P10     P9, u32 a10
#define P11     P10, u32 a11
#define P12     P11, u32 a12
#define L0      0
#define L1      a1
#define L2      L1, a2
#define L3      L2, a3
#define L4      L3, a4
#define L5      L4, a5
#define L6      L5, a6
#define L7      L6, a7
#define L8      L7, a8
#define L9      L8, a9
#define L10     L9, a10
#define L11     L10, a11
#define L12     L11, a12

#define BRIDGE( n )                                                             \
static u32 Bridge##n( w2c_game *instance P##n )                                 \
{                                                                               \
    const u32 a[ARGUMENTS] = { L##n };                                          \
                                                                                \
    return Call( instance, a );                                                 \
}                                                                               \
                                                                                \
static void Bridge##n##Void( w2c_game *instance P##n )                          \
{                                                                               \
    const u32 a[ARGUMENTS] = { L##n };                                          \
                                                                                \
    Call( instance, a );                                                        \
}

BRIDGE( 0 ) BRIDGE( 1 ) BRIDGE( 2 ) BRIDGE( 3 ) BRIDGE( 4 ) BRIDGE( 5 ) BRIDGE( 6 ) BRIDGE( 7 ) BRIDGE( 8 ) BRIDGE( 9 ) BRIDGE( 10 ) BRIDGE( 11 ) BRIDGE( 12 )

#define BOTH( n )       { (wasm_rt_function_ptr_t)Bridge##n##Void, (wasm_rt_function_ptr_t)Bridge##n }

static const wasm_rt_function_ptr_t bridges[ARGUMENTS + 1][2] = {
    BOTH( 0 ), BOTH( 1 ), BOTH( 2 ), BOTH( 3 ), BOTH( 4 ), BOTH( 5 ), BOTH( 6 ), BOTH( 7 ), BOTH( 8 ), BOTH( 9 ), BOTH( 10 ), BOTH( 11 ), BOTH( 12 )
};

/* ===== To an address of the console ===== */

wasm_rt_function_ptr_t Calls_Follow( wasm_rt_func_type_t type, u32 pointer )
{
    const wasm_rt_funcref_t *to;
    u32                     number = pointer;
    shape_t                 from;

    if ( number >= env.table.size ) {
        const uint8_t *jump = At( pointer );            // a fault when there is no memory: crash.c

        if ( jump[0] != 0xB8 || jump[5] != 0xFF || jump[6] != 0xE0 ) {
            Crash_Stop( "a call to 0x%08X, where there is no function of ours", pointer );
        }
        memcpy( &number, &jump[1], 4 );
    }
    to = number < env.table.size ? &env.table.data[number] : NULL;
    if ( !to || !to->func ) {
        Crash_Stop( "a call through a pointer that is no function: 0x%08X", pointer );
    }
    if ( !memcmp( to->func_type, type, TYPE_SIZE ) ) {
        return to->func;
    }
    if ( !ShapeOf( type, &from ) || !ShapeOf( to->func_type, &toCallShape ) ) {
        Crash_Stop( "a call to 0x%08X with arguments that are not all numbers of 32 bits, and not those it has", pointer );
    }
    toCall = to->func;
    return bridges[from.takes][from.gives];
}

void Calls_Init( void )
{
    int n;

#define I       WASM_RT_I32
    for ( n = 0; n <= ARGUMENTS; n++ ) {        // more than n of them do no harm: it reads as many as the first two numbers say
        types[n][0] = wasm2c_game_get_func_type( n, 0, I, I, I, I, I, I, I, I, I, I, I, I, I );
        types[n][1] = wasm2c_game_get_func_type( n, 1, I, I, I, I, I, I, I, I, I, I, I, I, I );
    }
}
