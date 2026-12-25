// stat.h -- for Windows: files told apart as on Linux, by a number and a time finer than seconds (windows/posix.c)
#ifndef PORT_WINDOWS_STAT_H
#define PORT_WINDOWS_STAT_H

#include <sys/types.h>
#include <time.h>
#include <direct.h>

struct fileStatus {
    unsigned long long  st_ino;
    long long           st_size;
    int                 st_mode;
    struct timespec     st_mtim;
};

#define S_IFMT          0xF000
#define S_IFREG         0x8000
#define S_IFDIR         0x4000
#define S_ISDIR( mode ) ( ( ( mode ) & S_IFMT ) == S_IFDIR )
#define S_ISREG( mode ) ( ( ( mode ) & S_IFMT ) == S_IFREG )

#define stat            fileStatus              // the struct, and the function of that name
#define lstat           fileStatus
#define fstat           Windows_OpenStatus
#define mkdir( path, mode ) _mkdir( path )

int fileStatus( const char *path, struct fileStatus *status );
int Windows_OpenStatus( int file, struct fileStatus *status );

#endif
