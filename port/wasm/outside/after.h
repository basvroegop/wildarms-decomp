// after.h -- comes after wasm2c's own macros in every file it has made (port/wasm.mk), and puts ours in place of two of them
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

#endif
