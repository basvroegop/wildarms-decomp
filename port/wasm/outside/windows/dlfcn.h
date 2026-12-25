// dlfcn.h -- for sdl.c on Windows: loading SDL2.dll
#ifndef PORT_WASM_DLFCN_H
#define PORT_WASM_DLFCN_H

#include <windows.h>
#undef CreateWindow                             // SDL_CreateWindow is named without its SDL_ there

#define RTLD_NOW                0
#define RTLD_LOCAL              0
#define dlopen( path, how )     ( (void *)LoadLibraryA( *(path) == '/' ? (path) + 1 : (path) ) )
#define dlsym( library, name )  ( (void *)GetProcAddress( (HMODULE)( library ), name ) )
#define dlerror()               "there is no SDL2.dll"

#endif
