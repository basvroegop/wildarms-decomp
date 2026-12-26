// crt.c -- what stands at the front of a program or library for Android: Google's NDK has it as crtbegin_dynamic.o and crtbegin_so.o (port/android/kit.py)
#include <stddef.h>

extern int  __cxa_atexit( void (*what)( void * ), void *with, void *whose );
extern void __cxa_finalize( void *whose );
extern int  __register_atfork( void (*before)( void ), void (*parent)( void ), void (*child)( void ), void *whose );

// Whose something is, for when a library is unloaded: a place in itself. In a program: NULL.
#ifdef LIBRARY
__attribute__(( visibility( "hidden" ) )) void *__dso_handle = &__dso_handle;
#else
__attribute__(( visibility( "hidden" ) )) void *__dso_handle;
#endif

static void Call( void *what )
{
    ( (void (*)( void ))what )();
}

__attribute__(( visibility( "hidden" ) )) int atexit( void (*what)( void ) )
{
    return __cxa_atexit( Call, (void *)what, &__dso_handle );
}

__attribute__(( visibility( "hidden" ) )) int pthread_atfork( void (*before)( void ), void (*parent)( void ), void (*child)( void ) )
{
    return __register_atfork( before, parent, child, &__dso_handle );
}

#ifdef LIBRARY
__attribute__(( destructor )) static void Unload( void )
{
    __cxa_finalize( &__dso_handle );
}
#else
// The system's linker has run the constructors; the C library wants a list of the destructors, with one at either end that is none.
typedef void (*function_t)( void );

extern int          main( int argc, char **argv, char **envp );
extern void         __libc_init( void *stack, void (*unused)( void ), int (*start)( int, char **, char ** ), const void *lists ) __attribute__(( noreturn ));
extern function_t   __fini_array_start[], __fini_array_end[];

static void RunDestructors( void )
{
    size_t count = __fini_array_end - __fini_array_start;

    while ( count-- ) {
        __fini_array_start[count]();
    }
}

__attribute__(( used )) static void Start( void *stack )
{
    static function_t   destructors[] = { (function_t)-1, RunDestructors, NULL };
    struct {
        function_t  *before, *constructors, *destructors;
        size_t      counts[3];
    } lists = { .destructors = destructors };

    __libc_init( stack, NULL, main, &lists );
}

__asm__( ".text; .global _start; .type _start,%function; _start: bti j; mov x29,#0; mov x30,#0; mov x0,sp; b Start; .size _start, .-_start" );

// The first words behind the thread's pointer are the C library's own, so a program's variables of a thread have to begin 64 bytes further.
__asm__( ".section .tdata,\"awT\",@progbits; .p2align 6; .text; .reloc 0, R_AARCH64_NONE, .tdata" );
#endif
