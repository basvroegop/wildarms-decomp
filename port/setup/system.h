// system.h -- what Setup wants of the system it runs on: files, programs, memory, threads (system_unix.c, system_windows.c)
//
// Every text is UTF-8, and every path has strokes as on Linux. A function that can fail gives 0 then, and System_Why says in the system's own words why.
#ifndef SETUP_SYSTEM_H
#define SETUP_SYSTEM_H

#include <stddef.h>

#define PATH_MOST           4096

/* ===== Files ===== */

typedef enum { THERE_NOT, THERE_FILE, THERE_FOLDER, THERE_LINK } there_t;
typedef enum { WHY_OTHER, WHY_FULL, WHY_DENIED, WHY_BUSY, WHY_MISSING } why_t;      // kinds of failure that a player can do something about

typedef struct file file_t;

there_t     System_Look( const char *path, long long *size );               // size may be NULL
int         System_MakeFolders( const char *path );                         // it and those above it
int         System_RemoveTree( const char *path );                          // a file, or a folder with all there is in it; good as well when there is none
int         System_RemoveFile( const char *path );                          // a file or a link, never a folder or what a link leads to; good as well when there is none
int         System_RemoveFolder( const char *path );                        // only when it is empty
int         System_Move( const char *from, const char *to );                // on the same disk; what is at "to" goes
int         System_MakeLink( const char *path, const char *to );            // on a Mac and Linux
int         System_List( const char *folder, void (*each)( const char *name, void *data ), void *data );
file_t      *System_Open( const char *path, int write, int program );       // program: it may be run
int         System_Read( file_t *file, void *to, int size );                // the bytes; less only at the end, -1: failed
int         System_Write( file_t *file, const void *from, int size );
int         System_Seek( file_t *file, long long to );
int         System_Close( file_t *file );                                   // 0: something of what was written is lost
file_t      *System_Claim( const char *path );                              // a file that only one Setup can have open; NULL: another one has it, or it cannot be made
long long   System_FreeDisk( const char *folder );                          // bytes; -1: it does not say
void        System_Whole( const char *path, char *to );                     // the whole path of one that may go from where Setup was started; to: PATH_MOST
int         System_LongestPath( void );                                     // that every program can work with, in the letters that System_Letters counts
int         System_Letters( const char *path );
int         System_IsSystems( const char *path );                           // a whole path: whether it is in, or is, a folder that belongs to the system

const char  *System_Why( void );
why_t       System_WhyKind( void );

/* ===== The machine ===== */

int         System_Processors( void );
long long   System_FreeMemory( void );                                      // what programs can still have without others being driven out
long long   System_Memory( void );                                          // all of it
void        System_OwnFolder( char *to );                                   // where this program lies; to: PATH_MOST
char        **System_Words( int *count, char **words );                     // of the command line, in UTF-8: those of main() may be something else
void        System_OnStop( void (*stop)( void ) );                          // Ctrl+C, the terminal is closed, the system wants it to end
const char  *System_Name( void );                                           // "Linux 6.1 x86_64", for the log

/* ===== Programs ===== */

typedef struct process process_t;

// words: the program's path first, a NULL last. folder: where it runs. variables: "NAME=VALUE", a NULL last: these and the few that a system needs are all it
// finds in its environment. output: a file for what it says. It gives way to other programs. NULL: it does not start.
process_t   *System_Start( const char *const *words, const char *folder, const char *const *variables, const char *output );
int         System_Ended( process_t *process, int *code );                  // whether it has; only once, for then "process" is gone
void        System_End( process_t *process );                               // it and all that it has started
int         System_IsRunning( const char *program );                        // whether a program of this user runs that was started from this file
void        System_Wait( process_t *const *processes, int count, int most );    // until one of them ends, or for so many milliseconds; it may be earlier

/* ===== Threads and time ===== */

typedef struct thread runner_t;
typedef struct lock lock_t;

runner_t    *System_StartThread( void (*run)( void *data ), void *data );
void        System_JoinThread( runner_t *thread );
lock_t      *System_MakeLock( void );
void        System_Lock( lock_t *lock );
void        System_Unlock( lock_t *lock );
void        System_FreeLock( lock_t *lock );
double      System_Now( void );                                             // seconds, from anywhere
void        System_Sleep( int milliseconds );

#endif
