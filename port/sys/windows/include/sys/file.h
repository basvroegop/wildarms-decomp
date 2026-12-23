// file.h -- for Windows (windows/posix.c)
#ifndef PORT_WINDOWS_FILE_H
#define PORT_WINDOWS_FILE_H

#define LOCK_EX         2

int flock( int file, int kind );

#endif
