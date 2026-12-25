// pthread.h -- for threads.c on Windows: what the 32-bit program has (port/sys/windows/threads.c), and what only the outside asks for
#ifndef PORT_WASM_PTHREAD_H
#define PORT_WASM_PTHREAD_H

#include "../../../sys/windows/include/pthread.h"

typedef int pthread_attr_t;                     // a thread's stack is as large as the program's first one (host.mk), and nobody waits for its end

#define PTHREAD_CREATE_DETACHED                 0
#define pthread_attr_init( how )                ( *( how ) = 0 )
#define pthread_attr_setstacksize( how, size )  ( (void)( size ) )
#define pthread_attr_setdetachstate( how, is )  ( (void)( is ) )
#define pthread_attr_destroy( how )             ( (void)( how ) )
#define pthread_mutex_init( mutex, how )        ( *( mutex ) = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER )

#endif
