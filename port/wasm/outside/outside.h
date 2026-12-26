// outside.h -- what the parts of the outside of the 64-bit program give each other (port/README.md, "64 bits")
//
// The game, the libraries and port/sys/ are inside: C that wasm2c has made of wasm. It sees 4 GB of memory, from address 0 on, and that is our
// block; it calls the functions w2c_env_* and w2c_wasi_* for what only an operating system can do, and those are here. An address of the
// inside is a u32, and becomes a pointer with At. Nothing out here knows a structure of the inside: all that passes are numbers, texts and bytes.
#ifndef PORT_OUTSIDE_H
#define PORT_OUTSIDE_H

#include "game.h"

// What Linux has and other systems do not is used only here and there, with another way beside it. PLAIN_POSIX (make HOST=plain) takes the other ways on Linux
// as well, to see that they work, and has its files where a Mac has them.
// Windows is not much like either: files of its own for most of it, in windows/.
#if defined( _WIN32 )
#define ON_WINDOWS
#elif defined( __linux__ ) && !defined( PLAIN_POSIX )
#define ON_LINUX
#else
#define AS_ON_MAC
#endif

/* ===== The block (block.c) ===== */

extern uint8_t  *block;

#define At( address )           ( (void *)( block + (u32)( address ) ) )
#define Word( address )         ( *(u32 *)At( address ) )
#define DoubleWord( address )   ( *(u64 *)At( address ) )

void Block_Make( void );
int  Block_Has( const void *p, u32 *address );          // whether it lies in the block, and where

/* ===== One for each thread ===== */

// What the inside gets as "env": the memory and the functions, the same for all. The rest of an instance, such as the place of the stack, each has of its own.
struct w2c_env {
    wasm_rt_memory_t        memory;
    wasm_rt_funcref_table_t table;
};

extern struct w2c_env           env;
extern _Thread_local w2c_game   *running;               // the instance of this thread

w2c_game *Threads_Borrow( void );                       // threads.c: the instance of a thread that does nothing itself; one at a time may use it

u32  Inside_Room( u32 size );                           // from the inside's own malloc
u32  Inside_Text( const char *text );                   // a copy that the inside can free; 0 for NULL

/* ===== files.c ===== */

int  Files_Program( char *to, int size );               // the program itself; the length of its path, 0: unknown

/* ===== sdl.c ===== */

const char *Sdl_Open( void );                           // loads the library; what is wrong, or NULL
int  Sdl_ShowBox( const char *text );                   // a message; whether it was shown

/* ===== say.c ===== */

int  Say_Box( const char *text );                       // the whole work of "wildarms --message TEXT"
void Say_InBox( const char *text, int goesOn );         // a new run of the program that does that

/* ===== android.c: only there ===== */

int  Android_IsApp( void );                             // and not the program without a window, for tests
void Android_Ended( const char *text );                 // for the app's page after the game. May be called when the program has faulted

/* ===== crash.c, stop.c ===== */

#define INSIDE_PREFIX   "w2c_game_"                     // of wasm2c's names for the functions of the inside

void Crash_Init( void );
void Crash_InitThread( void );
void Crash_PrintCalls( void );
void Crash_PrintName( const char *name );               // as it is in the inside's own C; without the prefix
void Crash_Stop( const char *format, ... ) __attribute__(( noreturn, format( printf, 1, 2 ) ));
void Crash_StopQuietly( const char *format, ... ) __attribute__(( noreturn, format( printf, 1, 2 ) ));

/* ===== main.c ===== */

#ifdef ON_WINDOWS
void Windows_Start( int argc, char **argv );            // windows/start.c: before anything else
#endif

extern int  argCount;
extern char **args;

#endif
