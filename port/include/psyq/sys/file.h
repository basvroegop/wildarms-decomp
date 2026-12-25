// file.h -- how a file on a memory card is opened: port/psyq/libcard.c
#ifndef PORT_SYS_FILE_H
#define PORT_SYS_FILE_H

#define O_RDONLY    0x0001
#define O_WRONLY    0x0002
#define O_CREAT     0x0200          // with the number of blocks in the upper half
#define O_NOWAIT    0x8000          // reading and writing go on while the game does; an event says when they are ready

// where lseek counts from
#define SEEK_SET    0
#define SEEK_CUR    1
#define SEEK_END    2

#endif
