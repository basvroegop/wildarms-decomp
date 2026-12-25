// pthread.h -- for Windows: the threads, locks and signals that the port uses (windows/threads.c)
#ifndef PORT_WINDOWS_PTHREAD_H
#define PORT_WINDOWS_PTHREAD_H

#include <time.h>

typedef void                    *pthread_t;
typedef struct { void *lock; }  pthread_mutex_t;        // Windows' SRWLOCK and CONDITION_VARIABLE: a pointer, 0 at first
typedef struct { void *waiting; } pthread_cond_t;
typedef int                     pthread_condattr_t;

#define PTHREAD_MUTEX_INITIALIZER   { 0 }
#define PTHREAD_COND_INITIALIZER    { 0 }

int pthread_create( pthread_t *thread, const void *none, void *(*function)( void * ), void *argument );
int pthread_mutex_lock( pthread_mutex_t *mutex );
int pthread_mutex_unlock( pthread_mutex_t *mutex );
int pthread_mutex_timedlock( pthread_mutex_t *mutex, const struct timespec *until );                        // CLOCK_REALTIME
int pthread_condattr_init( pthread_condattr_t *kind );
int pthread_condattr_setclock( pthread_condattr_t *kind, int clock );
int pthread_cond_init( pthread_cond_t *cond, const pthread_condattr_t *kind );
int pthread_cond_signal( pthread_cond_t *cond );
int pthread_cond_broadcast( pthread_cond_t *cond );
int pthread_cond_wait( pthread_cond_t *cond, pthread_mutex_t *mutex );
int pthread_cond_timedwait( pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *until );  // CLOCK_MONOTONIC
int pthread_num_processors_np( void );

#endif
