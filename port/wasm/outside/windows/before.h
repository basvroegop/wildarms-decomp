// before.h -- comes before every file of the 64-bit program for Windows (port/wasm/host.mk): its setjmp has no other name for the one that leaves signals alone
#ifndef PORT_WASM_BEFORE_H
#define PORT_WASM_BEFORE_H

#include <setjmp.h>

#define SETJMP( jump )          setjmp( jump )
#define LONGJMP( jump, value )  longjmp( jump, value )

#endif
