// sdl.h -- for the 64-bit program: SDL2 is outside (port/wasm/outside/sdl.c), and its functions are called as if they were here
//
// What SDL2 gives of its own, a window for example, is a number here that only the outside can do something with. An event has the same 56 bytes on both sides.
#ifndef PORT_WASM_SDL_H
#define PORT_WASM_SDL_H

#include "../../sys/sdl.h"

#define FROM_OUTSIDE( name )    extern __typeof__( SDL_##name ) SDL_##name __attribute__(( import_module( "sdl" ), import_name( #name ) ));
SDL_MOST_FUNCTIONS( FROM_OUTSIDE )

const char *Sdl_Load( void );           // what is wrong, or NULL

#endif
