// sdl.c -- for the 64-bit program: loading SDL2, and the sound device's thread
//
// The device asks for samples from a thread that SDL2 has made. The inside knows nothing of that one: it has no stack here and no variables of its own, and the
// locks of pthread.h want both. So a thread of ours is made that does nothing but lend its place: SDL2's thread does its work in here as if it were that one.
#include <pthread.h>
#include "host.h"
#include "sdl.h"

int  HOST( Host_LoadSdl )( char *wrong, int size );
SDL_AudioDeviceID HOST( Host_OpenAudio )( int hertz, int samples, SDL_AudioCallback callback );     // two sides, 16 bits; 0: SDL_GetError says why not

const char *Sdl_Load( void )
{
    static char wrong[600];

    return Host_LoadSdl( wrong, sizeof( wrong ) ) ? NULL : wrong;
}

static void *Lend( void *unused )
{
    Host_LendThread();
    return NULL;
}

SDL_AudioDeviceID SDL_OpenAudioDevice( const char *device, int isCapture, const SDL_AudioSpec *want, SDL_AudioSpec *have, int mayChange )
{
    static int  isLent;
    pthread_t   thread;

    if ( !isLent && pthread_create( &thread, NULL, Lend, NULL ) ) {
        return 0;
    }
    isLent = 1;
    return Host_OpenAudio( want->freq, want->samples, want->callback );
}
