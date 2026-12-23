// time.h -- for Windows: clocks and sleep as exact as the port wants them (windows/threads.c)
#ifndef PORT_WINDOWS_TIME_H
#define PORT_WINDOWS_TIME_H

#include_next <time.h>

#undef CLOCK_REALTIME
#undef CLOCK_MONOTONIC
#undef TIMER_ABSTIME
#define CLOCK_REALTIME  0
#define CLOCK_MONOTONIC 1
#define TIMER_ABSTIME   1

#define clock_gettime   Windows_GetTime
#define clock_nanosleep Windows_SleepUntil
#define nanosleep       Windows_Sleep

int Windows_GetTime( int clock, struct timespec *now );
int Windows_SleepUntil( int clock, int absolute, const struct timespec *until, struct timespec *rest );
int Windows_Sleep( const struct timespec *time, struct timespec *rest );

#endif
