// deck_shim.c -- the rest of the machine, for deck.py: disks that fail, screens of another pace, controllers that come and go
//
// A library that is loaded before the port (LD_PRELOAD) and stands between it and the C library and SDL2. What it
// does is chosen with variables:
//
//     SHIM_CARD=kill:N       ends the program, as a flat battery would, before the Nth call that changes a card's file
//     SHIM_CARD=full, sync, name     the disk is full, does not keep what is written, does not put a file in place
//     SHIM_HZ=N              a screen of N pictures a second: SDL_RenderPresent returns when the screen has taken the picture
//     SHIM_DRAW=none         drawing costs nothing, as with a graphics card, to see what the program itself needs
//     SHIM_PICTURES=FILE     a line for each picture that the window gets: when, its size, its brightness
//     SHIM_SIZE=WxH          the window's size, without a border
//     SHIM_CONTROL=FIFO      takes lines while the program runs: plug [VENDOR PRODUCT NAME, the two numbers in hex],
//                            finger down|move|up N X Y, in dots of the window; shot FILE: the window as it is, a PPM;
//                            remote: a controller with one button and the directions;
//                            unplug, button N 0|1, axis N VALUE; away SECONDS 0|1: a phone shows something else for so long, and 1: the graphics are lost meanwhile
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <pthread.h>
#include <time.h>
#include <SDL2/SDL.h>

static void *RealDlsym( void *handle, const char *name )
{
    static void *(*real)( void *, const char * );

    if ( !real ) {
        real = dlvsym( RTLD_NEXT, "dlsym", "GLIBC_2.34" );
    }
    return real( handle, name );
}

#define REAL( name )    static __typeof__( &name ) real; if ( !real ) { real = (__typeof__( &name ))RealDlsym( RTLD_NEXT, #name ); }

/* ===== The disk ===== */

// The next call that changes a card: ends the program when its turn has come. Returns the error it is to give, or 0.
static int CardFault( const char *kind, int error )
{
    static int  calls;
    const char  *fault = getenv( "SHIM_CARD" );

    if ( !fault ) {
        return 0;
    }
    if ( !strncmp( fault, "kill:", 5 ) && ++calls == atoi( fault + 5 ) ) {
        kill( getpid(), SIGKILL );
        pause();
    }
    return strcmp( fault, kind ) ? 0 : error;
}

static int IsCard( int fd )
{
    char    link[40], path[512];
    ssize_t length;

    snprintf( link, sizeof( link ), "/proc/self/fd/%d", fd );
    length = readlink( link, path, sizeof( path ) - 1 );
    path[length < 0 ? 0 : length] = 0;
    return strstr( path, ".mcd" ) != NULL;
}

ssize_t write( int fd, const void *data, size_t size )
{
    REAL( write );
    if ( size >= 0x4000 && IsCard( fd ) ) {
        // in two halves, so that the program can also end with half a file
        if ( CardFault( "full", 1 ) ) {
            static int half;

            half = !half;
            if ( half ) {
                return real( fd, data, size / 2 );
            }
            errno = ENOSPC;
            return -1;
        }
        if ( size > 0x10000 ) {
            size = 0x10000;
        }
    }
    return real( fd, data, size );
}

int fsync( int fd )
{
    int error = IsCard( fd ) ? CardFault( "sync", EIO ) : 0;

    REAL( fsync );
    if ( error ) {
        errno = error;
        return -1;
    }
    return real( fd );
}

int rename( const char *from, const char *to )
{
    int error = strstr( to, ".mcd" ) ? CardFault( "name", EACCES ) : 0;

    REAL( rename );
    if ( error ) {
        errno = error;
        return -1;
    }
    return real( from, to );
}

// the same, as the 64-bit program does it
int renameat( int folder, const char *from, int toFolder, const char *to )
{
    int error = strstr( to, ".mcd" ) ? CardFault( "name", EACCES ) : 0;

    REAL( renameat );
    if ( error ) {
        errno = error;
        return -1;
    }
    return real( folder, from, toFolder, to );
}

/* ===== The screen ===== */

static void         *sdl;                       // the library that the port has loaded
static double       hz;
static FILE         *pictures;

#define SDL( name ) ( (__typeof__( &SDL_##name ))RealDlsym( sdl, "SDL_" #name ) )

static double Now( void )
{
    struct timespec now;

    clock_gettime( CLOCK_MONOTONIC, &now );
    return now.tv_sec + now.tv_nsec / 1e9;
}

// Fingers that have done something, for the window's thread.
static struct { unsigned type; int id; float x, y; } touches[64];
static volatile int touchesIn, touchesOut;
static int          outW = 1, outH = 1;                 // the window

static char             shotFile[300];
static volatile int     wantsShot;

static void Shoot( SDL_Renderer *renderer )
{
    unsigned char   *dots;
    char            part[400];
    FILE            *file;

    SDL( GetRendererOutputSize )( renderer, &outW, &outH );
    if ( !wantsShot ) {
        return;
    }
    dots = malloc( outW * outH * 3 );
    if ( !SDL( RenderReadPixels )( renderer, NULL, SDL_PIXELFORMAT_RGB24, dots, outW * 3 ) ) {
        snprintf( part, sizeof( part ), "%s.part", shotFile );
        file = fopen( part, "wb" );
        fprintf( file, "P6\n%d %d\n255\n", outW, outH );
        fwrite( dots, 3, outW * outH, file );
        fclose( file );
        rename( part, shotFile );
    }
    free( dots );
    wantsShot = 0;
}

static SDL_Window *Create( const char *title, int x, int y, int w, int h, Uint32 flags )
{
    const char *size = getenv( "SHIM_SIZE" );

    if ( size && sscanf( size, "%dx%d", &w, &h ) == 2 ) {
        flags = SDL_WINDOW_BORDERLESS;
        x = y = 0;
    }
    return SDL( CreateWindow )( title, x, y, w, h, flags );
}

static void Present( SDL_Renderer *renderer )
{
    static double   last;
    double          next;
    struct timespec until;

    Shoot( renderer );
    if ( !hz ) {
        SDL( RenderPresent )( renderer );
        return;
    }
    // the first refresh from now on that has no picture yet
    next = ( (long long)( Now() * hz ) + 1 ) / hz;
    if ( next < last + 0.5 / hz ) {
        next = last + 1 / hz;
    }
    last = next;
    until.tv_sec = next;
    until.tv_nsec = ( next - until.tv_sec ) * 1e9;
    while ( clock_nanosleep( CLOCK_MONOTONIC, TIMER_ABSTIME, &until, NULL ) ) {
    }
}

// As SDL2 has it on Android: the program is told, the sound stops, and the next look for events lasts until the game is shown again.
static volatile int awayStep;
static double       awaySeconds;
static int          awayLost;

static int Poll( SDL_Event *event )
{
    if ( touchesOut != touchesIn ) {
        memset( event, 0, sizeof( *event ) );
        event->type = touches[touchesOut % 64].type;
        event->tfinger.fingerId = touches[touchesOut % 64].id;
        event->tfinger.x = touches[touchesOut % 64].x / outW;
        event->tfinger.y = touches[touchesOut % 64].y / outH;
        touchesOut++;
        return 1;
    }
    struct timespec until = { awaySeconds, ( awaySeconds - (int)awaySeconds ) * 1e9 };

    switch ( awayStep ) {
    case 1:
        event->type = SDL_APP_DIDENTERBACKGROUND;
        awayStep = 2;
        return 1;
    case 2:
        SDL( PauseAudioDevice )( 2, 1 );                    // the first one that a program opens
        nanosleep( &until, NULL );
        SDL( PauseAudioDevice )( 2, 0 );
        event->type = SDL_APP_DIDENTERFOREGROUND;
        awayStep = awayLost ? 3 : 0;
        return 1;
    case 3:
        event->type = SDL_RENDER_DEVICE_RESET;
        awayStep = 0;
        return 1;
    }
    return SDL( PollEvent )( event );
}

static int Update( SDL_Texture *texture, const SDL_Rect *rect, const void *dots, int pitch )
{
    const unsigned char *p = dots;
    int                 w = pitch / 4, h = 0, i;
    unsigned            sum = 0;

    if ( pictures ) {
        SDL( QueryTexture )( texture, NULL, NULL, NULL, &h );
        for ( i = 0; i < pitch * h; i++ ) {
            sum += p[i];
        }
        fprintf( pictures, "%.4f %d %d %.2f\n", Now(), w, h, sum / 3.0 / ( w * h ) );
        fflush( pictures );
    }
    return SDL( UpdateTexture )( texture, rect, dots, pitch );
}

static int NoCopy( SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *from, const SDL_Rect *to )
{
    return 0;
}

static int NoClear( SDL_Renderer *renderer )
{
    return 0;
}

/* ===== The controller ===== */

static SDL_Joystick *Rest( int device )
{
    SDL_Joystick *pad = SDL( JoystickOpen )( device );

    SDL( JoystickSetVirtualAxis )( pad, 4, -32768 );                    // the triggers
    SDL( JoystickSetVirtualAxis )( pad, 5, -32768 );
    return pad;
}

static void *Control( void *path )
{
    FILE            *fifo = fopen( path, "r" );
    char            line[400], name[100], word[10];
    float           x, y;
    SDL_Joystick    *pad = NULL;
    int             device = -1, n, value;
    unsigned        vendor, product;

    while ( fifo && fgets( line, sizeof( line ), fifo ) ) {
        if ( sscanf( line, "away %lf %d", &awaySeconds, &awayLost ) == 2 ) {
            awayStep = 1;
            continue;
        }
        if ( sscanf( line, "finger %9s %d %f %f", word, &n, &x, &y ) == 4 ) {
            touches[touchesIn % 64].type = *word == 'd' ? SDL_FINGERDOWN : *word == 'm' ? SDL_FINGERMOTION : SDL_FINGERUP;
            touches[touchesIn % 64].id = n;
            touches[touchesIn % 64].x = x;
            touches[touchesIn % 64].y = y;
            __sync_synchronize();
            touchesIn++;
            continue;
        }
        if ( sscanf( line, "shot %280s", shotFile ) == 1 ) {
            wantsShot = 1;
            continue;
        }
        SDL( LockJoysticks )();
        if ( !strcmp( line, "plug\n" ) ) {
            device = SDL( JoystickAttachVirtual )( SDL_JOYSTICK_TYPE_GAMECONTROLLER, 6, 20, 0 );
            pad = Rest( device );
        } else if ( sscanf( line, "plug %x %x %99[^\n]", &vendor, &product, name ) == 3 ) {
            SDL_VirtualJoystickDesc kind = { .version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION, .type = SDL_JOYSTICK_TYPE_GAMECONTROLLER,
                                             .naxes = 6, .nbuttons = 20, .vendor_id = vendor, .product_id = product, .name = name };

            device = SDL( JoystickAttachVirtualEx )( &kind );
            pad = Rest( device );
        } else if ( !strcmp( line, "remote\n" ) ) {                         // a remote control: four directions and one button
            SDL_VirtualJoystickDesc kind = { .version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION, .type = SDL_JOYSTICK_TYPE_GAMECONTROLLER,
                                             .nbuttons = 5, .name = "Remote",
                                             .button_mask = 1 << SDL_CONTROLLER_BUTTON_A | 15 << SDL_CONTROLLER_BUTTON_DPAD_UP };

            device = SDL( JoystickAttachVirtualEx )( &kind );
            pad = SDL( JoystickOpen )( device );
        } else if ( !strcmp( line, "unplug\n" ) ) {
            SDL( JoystickDetachVirtual )( device );
            SDL( JoystickClose )( pad );
        } else if ( sscanf( line, "button %d %d", &n, &value ) == 2 ) {
            SDL( JoystickSetVirtualButton )( pad, n, value );
        } else if ( sscanf( line, "axis %d %d", &n, &value ) == 2 ) {
            SDL( JoystickSetVirtualAxis )( pad, n, value );
        }
        SDL( UnlockJoysticks )();
    }
    return NULL;
}

/* ===== In between ===== */

static void Start( void )
{
    const char  *fifo = getenv( "SHIM_CONTROL" ), *file = getenv( "SHIM_PICTURES" );
    pthread_t   thread;

    hz = atof( getenv( "SHIM_HZ" ) ? getenv( "SHIM_HZ" ) : "0" );
    pictures = file ? fopen( file, "w" ) : NULL;
    if ( fifo ) {
        pthread_create( &thread, NULL, Control, (void *)fifo );
    }
}

void *dlsym( void *handle, const char *name )
{
    const char *draw = getenv( "SHIM_DRAW" );

    if ( !strcmp( name, "SDL_Init" ) ) {
        sdl = handle;
        Start();
    }
    if ( !strcmp( name, "SDL_RenderPresent" ) ) {
        return Present;
    }
    if ( !strcmp( name, "SDL_CreateWindow" ) ) {
        return Create;
    }
    if ( !strcmp( name, "SDL_PollEvent" ) ) {
        return Poll;
    }
    if ( !strcmp( name, "SDL_UpdateTexture" ) ) {
        return Update;
    }
    if ( draw && !strcmp( name, "SDL_RenderCopy" ) ) {
        return NoCopy;
    }
    if ( draw && !strcmp( name, "SDL_RenderClear" ) ) {
        return NoClear;
    }
    return RealDlsym( handle, name );
}
