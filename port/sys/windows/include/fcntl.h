// fcntl.h -- for Windows: the flags it lacks (windows/posix.c)
#ifndef PORT_WINDOWS_FCNTL_H
#define PORT_WINDOWS_FCNTL_H

#include_next <fcntl.h>
#include <sys/types.h>

#define O_CLOEXEC       _O_NOINHERIT
#define O_NONBLOCK      0
#define POSIX_FADV_WILLNEED 0

int posix_fadvise( int file, off_t at, off_t size, int advice );

#endif
