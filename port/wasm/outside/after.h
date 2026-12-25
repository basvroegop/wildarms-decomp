// after.h -- comes after wasm2c's own macros in every file it has made (port/wasm.mk), and puts ours in place of some of them
#ifndef PORT_AFTER_H
#define PORT_AFTER_H

#include <setjmp.h>
#include "calls.h"

// A call through a pointer: calls.c. unused: the instance that wasm2c would give it, which is that of the first thread.
#undef CALL_INDIRECT
#define CALL_INDIRECT( table, t, type, x, unused, ... )     ( (t)Calls_Function( &table, type, x ) )( instance, ##__VA_ARGS__ )

// setjmp has to be called by the function itself that it comes back to: jumps.c only has the place for it. It returns what longjmp is given, 0 too, as
// the console's does.
#define w2c_env_Host_SetJump( env, address )                ( _setjmp( *Jumps_At( instance, address ) ), Jumps_Value() )

// What has to be done in one piece, seen from other threads: all of pthread.h rests on these. wasm2c writes them as ordinary reads and writes, because the memory
// has been said not to be shared (port/wasm.mk). Those that our C comes to need beside these make the build fail there.
#define i32_atomic_load_default32( base, size, mem, address )                           __atomic_load_n( (u32 *)( base + ( address ) ), __ATOMIC_SEQ_CST )
#define i32_atomic_load8_u_default32( base, size, mem, address )                        __atomic_load_n( (u8 *)( base + ( address ) ), __ATOMIC_SEQ_CST )
#define i32_atomic_store_default32( base, size, mem, address, value )                   __atomic_store_n( (u32 *)( base + ( address ) ), value, __ATOMIC_SEQ_CST )
#define i32_atomic_store8_default32( base, size, mem, address, value )                  __atomic_store_n( (u8 *)( base + ( address ) ), value, __ATOMIC_SEQ_CST )
#define i32_atomic_rmw_add_default32( base, size, mem, address, value )                 __atomic_fetch_add( (u32 *)( base + ( address ) ), value, __ATOMIC_SEQ_CST )
#define i32_atomic_rmw_or_default32( base, size, mem, address, value )                  __atomic_fetch_or( (u32 *)( base + ( address ) ), value, __ATOMIC_SEQ_CST )
#define i32_atomic_rmw_xchg_default32( base, size, mem, address, value )                __atomic_exchange_n( (u32 *)( base + ( address ) ), value, __ATOMIC_SEQ_CST )
#define i32_atomic_rmw_cmpxchg_default32( base, size, mem, address, old, value )        SwapIf( (u32 *)( base + ( address ) ), old, value )

static inline u32 SwapIf( u32 *at, u32 old, u32 value )
{
    __atomic_compare_exchange_n( at, &old, value, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST );
    return old;                                             // what was there
}

#endif
