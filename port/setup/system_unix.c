// system_unix.c -- system.h for Linux and for a Mac
#define _GNU_SOURCE
#define _DARWIN_C_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#ifdef __APPLE__
#include <libproc.h>
#include <mach-o/dyld.h>
#include <mach/mach.h>
#include <sys/sysctl.h>
#else
#include <sys/prctl.h>
#endif
#include "system.h"

static _Thread_local int    lastError;

static int Failed( void )
{
    lastError = errno;
    return 0;
}

const char *System_Why( void )
{
    return strerror( lastError );
}

why_t System_WhyKind( void )
{
    switch ( lastError ) {
    case ENOSPC:
    case EDQUOT:    return WHY_FULL;
    case EACCES:
    case EPERM:
    case EROFS:     return WHY_DENIED;
    case ETXTBSY:
    case EBUSY:     return WHY_BUSY;
    case ENOENT:
    case ENOTDIR:   return WHY_MISSING;
    default:        return WHY_OTHER;
    }
}

/* ===== Files ===== */

struct file {
    int fd;
};

there_t System_Look( const char *path, long long *size )
{
    struct stat st;

    if ( lstat( path, &st ) ) {
        Failed();
        return THERE_NOT;
    }
    if ( S_ISLNK( st.st_mode ) ) {
        return THERE_LINK;
    }
    if ( size ) {
        *size = st.st_size;
    }
    return S_ISDIR( st.st_mode ) ? THERE_FOLDER : THERE_FILE;
}

int System_MakeFolders( const char *path )
{
    char        whole[PATH_MOST], *p;
    struct stat st;

    snprintf( whole, sizeof( whole ), "%s", path );
    for ( p = whole + 1; ; p++ ) {
        if ( *p == '/' || !*p ) {
            char kept = *p;

            *p = 0;
            if ( mkdir( whole, 0755 ) ) {
                Failed();
                if ( stat( whole, &st ) || !S_ISDIR( st.st_mode ) ) {
                    return 0;
                }
            }
            *p = kept;
            if ( !kept ) {
                return 1;
            }
        }
    }
}

int System_RemoveTree( const char *path )
{
    DIR             *dir;
    struct dirent   *entry;
    int             good = 1;

    if ( !unlink( path ) || errno == ENOENT ) {
        return 1;
    }
    dir = opendir( path );
    if ( !dir ) {
        return Failed();
    }
    while ( ( entry = readdir( dir ) ) ) {
        char inner[PATH_MOST];

        if ( strcmp( entry->d_name, "." ) && strcmp( entry->d_name, ".." ) ) {
            good &= snprintf( inner, sizeof( inner ), "%s/%s", path, entry->d_name ) < (int)sizeof( inner ) && System_RemoveTree( inner );
        }
    }
    closedir( dir );
    return good && ( !rmdir( path ) || Failed() );
}

int System_RemoveFile( const char *path )
{
    return !unlink( path ) || errno == ENOENT || Failed();                  // never a folder: System_Look has said what it is, and a Mac's root could
}

int System_RemoveFolder( const char *path )
{
    return !rmdir( path ) || Failed();
}

int System_Move( const char *from, const char *to )
{
    struct stat st;

    if ( !lstat( to, &st ) && S_ISDIR( st.st_mode ) && !System_RemoveTree( to ) ) {
        return 0;
    }
    return !rename( from, to ) || Failed();
}

int System_MakeLink( const char *path, const char *to )
{
    return !symlink( to, path ) || Failed();
}

int System_List( const char *folder, void (*each)( const char *name, void *data ), void *data )
{
    DIR             *dir = opendir( folder );
    struct dirent   *entry;

    if ( !dir ) {
        return Failed();
    }
    while ( ( entry = readdir( dir ) ) ) {
        if ( strcmp( entry->d_name, "." ) && strcmp( entry->d_name, ".." ) ) {
            each( entry->d_name, data );
        }
    }
    closedir( dir );
    return 1;
}

file_t *System_Open( const char *path, int write, int program )
{
    file_t *file = malloc( sizeof( *file ) );

    file->fd = write ? open( path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, program ? 0755 : 0644 ) : open( path, O_RDONLY | O_CLOEXEC );
    if ( file->fd < 0 ) {
        Failed();
        free( file );
        return NULL;
    }
    return file;
}

int System_Read( file_t *file, void *to, int size )
{
    int done = 0;

    while ( done < size ) {
        ssize_t n = read( file->fd, (char *)to + done, size - done );

        if ( n < 0 && errno == EINTR ) {
            continue;
        }
        if ( n < 0 ) {
            Failed();
            return -1;
        }
        if ( !n ) {
            break;
        }
        done += n;
    }
    return done;
}

int System_Write( file_t *file, const void *from, int size )
{
    int done = 0;

    while ( done < size ) {
        ssize_t n = write( file->fd, (const char *)from + done, size - done );

        if ( n < 0 && errno == EINTR ) {
            continue;
        }
        if ( n < 0 ) {
            return Failed();
        }
        done += n;
    }
    return 1;
}

int System_Seek( file_t *file, long long to )
{
    return lseek( file->fd, to, SEEK_SET ) >= 0 || Failed();
}

int System_Close( file_t *file )
{
    int good = !close( file->fd ) || Failed();

    free( file );
    return good;
}

file_t *System_Claim( const char *path )
{
    file_t *file = System_Open( path, 1, 0 );

    if ( file && flock( file->fd, LOCK_EX | LOCK_NB ) ) {
        Failed();
        System_Close( file );
        file = NULL;
    }
    return file;
}

long long System_FreeDisk( const char *folder )
{
    struct statvfs st;

    if ( statvfs( folder, &st ) ) {
        Failed();
        return -1;
    }
    return (long long)st.f_bavail * st.f_frsize;
}

void System_Whole( const char *path, char *to )
{
    char here[PATH_MOST / 2];

    if ( *path == '/' || !getcwd( here, sizeof( here ) ) ) {
        snprintf( to, PATH_MOST, "%s", path );
    } else {
        snprintf( to, PATH_MOST, "%s%s%s", here, strcmp( here, "/" ) ? "/" : "", !strncmp( path, "./", 2 ) ? path + 2 : path );
    }
}

int System_LongestPath( void )
{
    return PATH_MAX < 1024 ? PATH_MAX - 1 : 1023;           // of a Mac; Linux has more
}

int System_Letters( const char *path )
{
    return strlen( path );
}

int System_IsSystems( const char *path )
{
    // what is within one of the second kind may be the player's own all the same
#ifdef __APPLE__
    static const char *const    systems[] = { "/System", "/bin", "/sbin", "/usr", "/etc", "/dev", "/cores", "/private/etc", "/private/var", "/Library", NULL };
    static const char *const    own[] = { "/System/Volumes/Data/Users", "/usr/local", "/private/var/folders", "/private/var/tmp", NULL };
    static const char *const    tops[] = { "/", "/private", "/Users", "/Volumes", "/usr/local", "/System/Volumes/Data/Users", NULL };
#else
    static const char *const    systems[] = { "/bin", "/sbin", "/lib", "/lib32", "/lib64", "/usr", "/etc", "/boot", "/dev", "/proc", "/sys", "/run", "/var", "/efi", "/nix", "/snap", NULL };
    static const char *const    own[] = { "/usr/local/games", "/run/media", "/run/user", "/dev/shm", "/var/home", "/var/mnt", "/var/tmp", NULL };
    static const char *const    tops[] = { "/", "/home", "/run/media", "/run/user", "/media", "/mnt", "/var/home", "/var/mnt", NULL };
#endif
    char                        there[PATH_MOST], whole[PATH_MAX];
    int                         i, isSystems = 0;

    // the last folder of it that is there already: links may lead anywhere
    snprintf( there, sizeof( there ), "%s", path );
    while ( !realpath( *there ? there : "/", whole ) && strrchr( there, '/' ) ) {
        *strrchr( there, '/' ) = 0;
    }
    if ( strlen( there ) < strlen( path ) && strlen( whole ) + strlen( path ) - strlen( there ) < sizeof( whole ) ) {
        strcat( strcmp( whole, "/" ) ? whole : strcpy( whole, "" ), path + strlen( there ) );
    }
    for ( i = 0; tops[i]; i++ ) {
        isSystems |= !strcmp( whole, tops[i] );
    }
    for ( i = 0; systems[i]; i++ ) {
        int length = strlen( systems[i] );

        isSystems |= !strncmp( whole, systems[i], length ) && ( !whole[length] || whole[length] == '/' );
    }
    for ( i = 0; own[i]; i++ ) {
        int length = strlen( own[i] );

        if ( !strncmp( whole, own[i], length ) && whole[length] == '/' ) {
            isSystems = 0;
        }
    }
    return isSystems;
}

/* ===== The machine ===== */

int System_Processors( void )
{
    long count = sysconf( _SC_NPROCESSORS_ONLN );

    return count > 0 ? count : 1;
}

#ifdef __APPLE__
long long System_FreeMemory( void )
{
    vm_statistics64_data_t  now;
    mach_msg_type_number_t  size = HOST_VM_INFO64_COUNT;

    if ( host_statistics64( mach_host_self(), HOST_VM_INFO64, (host_info64_t)&now, &size ) != KERN_SUCCESS ) {
        return -1;
    }
    // what is free, and what the system only keeps because it may be wanted again
    return ( (long long)now.free_count + now.inactive_count + now.purgeable_count ) * getpagesize();
}

long long System_Memory( void )
{
    long long   bytes = 0;
    size_t      size = sizeof( bytes );

    return sysctlbyname( "hw.memsize", &bytes, &size, NULL, 0 ) ? -1 : bytes;
}
#else
static long long MemoryLine( const char *name )
{
    FILE        *file = fopen( "/proc/meminfo", "r" );
    char        line[256];
    long long   kb = -1;

    while ( file && fgets( line, sizeof( line ), file ) ) {
        if ( !strncmp( line, name, strlen( name ) ) ) {
            sscanf( line + strlen( name ), " %lld", &kb );
        }
    }
    if ( file ) {
        fclose( file );
    }
    return kb < 0 ? -1 : kb * 1024;
}

long long System_FreeMemory( void )
{
    return MemoryLine( "MemAvailable:" );
}

long long System_Memory( void )
{
    return MemoryLine( "MemTotal:" );
}
#endif

void System_OwnFolder( char *to )
{
    char path[PATH_MOST] = "", whole[PATH_MAX];
#ifdef __APPLE__
    uint32_t size = sizeof( path );

    _NSGetExecutablePath( path, &size );
#else
    if ( readlink( "/proc/self/exe", path, sizeof( path ) - 1 ) < 0 ) {
        *path = 0;
    }
#endif
    snprintf( to, PATH_MOST, "%s", *path && realpath( path, whole ) ? whole : "./" );
    *strrchr( to, '/' ) = 0;
}

char **System_Words( int *count, char **words )
{
    return words;
}

static void (*onStop)( void );

static void Stopped( int number )
{
    onStop();
}

void System_OnStop( void (*stop)( void ) )
{
    onStop = stop;
    signal( SIGINT, Stopped );
    signal( SIGTERM, Stopped );
    signal( SIGHUP, Stopped );
    signal( SIGPIPE, SIG_IGN );
}

const char *System_Name( void )
{
    static char     text[256];
    struct utsname  name;

    if ( uname( &name ) ) {
        return "unknown";
    }
    snprintf( text, sizeof( text ), "%.60s %.60s %.60s", name.sysname, name.release, name.machine );
    return text;
}

/* ===== Programs ===== */

struct process {
    pid_t   id;
};

process_t *System_Start( const char *const *words, const char *folder, const char *const *variables, const char *output )
{
    static const char *const kept[] = { "PATH", "HOME", "LANG", "USER" };
    const char  *environment[64];
    char        *made[4] = {};
    process_t   *process = malloc( sizeof( *process ) );
    int         i, count = 0, wrong[2], code = 0, null, out;

    for ( i = 0; i < 4; i++ ) {
        const char *value = getenv( kept[i] );

        if ( value ) {
            made[i] = malloc( strlen( kept[i] ) + strlen( value ) + 2 );
            sprintf( made[i], "%s=%s", kept[i], value );
            environment[count++] = made[i];
        }
    }
    // the last of a name counts for our programs, but not for everybody's: so the caller's come alone
    for ( ; *variables && count < 63; variables++ ) {
        int length = strcspn( *variables, "=" ) + 1;

        for ( i = 0; i < count && strncmp( environment[i], *variables, length ); i++ ) {
        }
        count += i == count;
        environment[i] = *variables;
    }
    environment[count] = NULL;

    null = open( "/dev/null", O_RDONLY | O_CLOEXEC );
    out = open( output, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0644 );
    if ( null < 0 || out < 0 || pipe( wrong ) ) {
        Failed();
        close( null );
        close( out );
        process = NULL;
        goto end;
    }
    fcntl( wrong[0], F_SETFD, FD_CLOEXEC );
    fcntl( wrong[1], F_SETFD, FD_CLOEXEC );
    process->id = fork();
    if ( !process->id ) {
        // a group of its own: System_End ends all of it, and Ctrl+C in a terminal is for Setup alone
        setpgid( 0, 0 );
#ifndef __APPLE__
        prctl( PR_SET_PDEATHSIG, SIGKILL );                 // when Setup itself is killed
#endif
        signal( SIGINT, SIG_DFL );
        signal( SIGPIPE, SIG_DFL );
        if ( setpriority( PRIO_PROCESS, 0, 10 ) ) {
            errno = 0;                                      // then not
        }
        if ( dup2( null, 0 ) >= 0 && dup2( out, 1 ) >= 0 && dup2( out, 2 ) >= 0 && !chdir( folder ) ) {
            execve( words[0], (char *const *)words, (char *const *)environment );
        }
        code = errno;
        if ( write( wrong[1], &code, sizeof( code ) ) < 0 ) {
        }
        _exit( 127 );
    }
    if ( process->id < 0 ) {
        Failed();
        free( process );
        process = NULL;
    } else {
        setpgid( process->id, process->id );                // whoever is first
    }
    close( wrong[1] );
    if ( process && read( wrong[0], &code, sizeof( code ) ) == sizeof( code ) ) {
        waitpid( process->id, NULL, 0 );
        lastError = code;
        free( process );
        process = NULL;
    }
    close( wrong[0] );
    close( null );
    close( out );
end:
    for ( i = 0; i < 4; i++ ) {
        free( made[i] );
    }
    return process;
}

int System_Ended( process_t *process, int *code )
{
    int     status;
    pid_t   which = waitpid( process->id, &status, WNOHANG );

    if ( !which || ( which < 0 && errno == EINTR ) ) {
        return 0;
    }
    *code = which < 0 ? -1 : WIFEXITED( status ) ? WEXITSTATUS( status ) : -WTERMSIG( status );
    kill( -process->id, SIGKILL );                          // what it may have left behind
    free( process );
    return 1;
}

void System_End( process_t *process )
{
    kill( -process->id, SIGKILL );
    waitpid( process->id, NULL, 0 );
    free( process );
}

int System_IsRunning( const char *program )
{
    struct stat wanted, there;
    int         runs = 0;

    if ( stat( program, &wanted ) ) {
        return 0;
    }
#ifdef __APPLE__
    int     room = proc_listallpids( NULL, 0 ) + 100, count, i;
    pid_t   *all = malloc( room * sizeof( *all ) );
    char    path[PROC_PIDPATHINFO_MAXSIZE];

    count = proc_listallpids( all, room * sizeof( *all ) );
    for ( i = 0; i < count && !runs; i++ ) {
        runs = proc_pidpath( all[i], path, sizeof( path ) ) > 0 && !stat( path, &there ) && there.st_ino == wanted.st_ino && there.st_dev == wanted.st_dev;
    }
    free( all );
#else
    DIR             *dir = opendir( "/proc" );
    struct dirent   *entry;

    while ( dir && !runs && ( entry = readdir( dir ) ) ) {
        char path[300];

        snprintf( path, sizeof( path ), "/proc/%s/exe", entry->d_name );        // it leads to the file itself, wherever that is seen from
        runs = *entry->d_name >= '1' && *entry->d_name <= '9' && !stat( path, &there ) && there.st_ino == wanted.st_ino && there.st_dev == wanted.st_dev;
    }
    if ( dir ) {
        closedir( dir );
    }
#endif
    return runs;
}

void System_Wait( process_t *const *processes, int count, int most )
{
    siginfo_t   info;
    double      end = System_Now() + most / 1000.0;
    int         i;

    do {
        for ( i = 0; i < count; i++ ) {
            info.si_pid = 0;
            if ( waitid( P_PID, processes[i]->id, &info, WEXITED | WNOHANG | WNOWAIT ) || info.si_pid ) {
                return;
            }
        }
        System_Sleep( 3 );
    } while ( System_Now() < end );
}

/* ===== Threads and time ===== */

struct thread {
    pthread_t   id;
    void        (*run)( void *data );
    void        *data;
};

struct lock {
    pthread_mutex_t mutex;
};

static void *RunThread( void *data )
{
    runner_t *thread = data;

    thread->run( thread->data );
    return NULL;
}

runner_t *System_StartThread( void (*run)( void *data ), void *data )
{
    runner_t *thread = malloc( sizeof( *thread ) );

    thread->run = run;
    thread->data = data;
    errno = pthread_create( &thread->id, NULL, RunThread, thread );
    if ( errno ) {
        Failed();
        free( thread );
        return NULL;
    }
    return thread;
}

void System_JoinThread( runner_t *thread )
{
    pthread_join( thread->id, NULL );
    free( thread );
}

lock_t *System_MakeLock( void )
{
    lock_t *lock = malloc( sizeof( *lock ) );

    pthread_mutex_init( &lock->mutex, NULL );
    return lock;
}

void System_Lock( lock_t *lock )
{
    pthread_mutex_lock( &lock->mutex );
}

void System_Unlock( lock_t *lock )
{
    pthread_mutex_unlock( &lock->mutex );
}

void System_FreeLock( lock_t *lock )
{
    pthread_mutex_destroy( &lock->mutex );
    free( lock );
}

double System_Now( void )
{
    struct timespec now;

    clock_gettime( CLOCK_MONOTONIC, &now );
    return now.tv_sec + now.tv_nsec / 1e9;
}

void System_Sleep( int milliseconds )
{
    struct timespec time = { milliseconds / 1000, milliseconds % 1000 * 1000000L };

    nanosleep( &time, NULL );
}
