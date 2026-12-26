// sdl.c -- SDL2 for the inside of the 64-bit program: the window, controllers, the sound device
//
// port/sys/window.c, inside, does all the work and calls SDL2's functions by their names. Here is each of them (port/sys/sdl.h has the list), with the pointers
// made good. A window, a texture or a controller goes in as a number.
//
// The library is loaded when a window is opened, on a Mac too, and is not linked: a run without a window needs none, a message can say that it is missing, and
// the same few lines find the one in the package, in "Holmcross.app" or on the system.
#include <dlfcn.h>
#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "calls.h"
#include "outside.h"
#include "places.h"
#include "sdl.h"

#ifdef ON_WINDOWS
#undef CreateWindow                     // one of Windows' own, which stands in the way of SDL_CreateWindow without its SDL_
#endif

#define DECLARE( name )     __typeof__( &SDL_##name ) name;

static struct {
    SDL_FUNCTIONS( DECLARE )
} sdl;

/* ===== The library ===== */

static const char *const systemPlaces[] = {
#ifdef __APPLE__
    "/opt/homebrew/lib/libSDL2-2.0.0.dylib", "/usr/local/lib/libSDL2-2.0.0.dylib", "/Library/Frameworks/SDL2.framework/SDL2"
#elif defined( ON_WINDOWS )
    WINDOWS_SDL
#elif defined( __ANDROID__ )
    ANDROID_SDL
#else
    SYSTEM_SDL
#endif
};

static void *Load( void )
{
#if defined( ON_WINDOWS )
    static const char   own[] = WINDOWS_SDL;
#elif defined( AS_ON_MAC )
    static const char   own[] = MAC_SDL;
#elif defined( __ANDROID__ )
    static const char   own[] = ANDROID_SDL;            // the system knows where the app's libraries are, and has loaded this one
#else
    static const char   own[] = PACKAGE_SDL;
#endif
    char        path[PATH_MAX + sizeof( own )];
    int         length = Files_Program( path, PATH_MAX );
    void        *library = NULL;
    unsigned    i;

    while ( length > 0 && path[length - 1] != '/' ) {
        length--;
    }
    if ( length ) {
        strcpy( path + length, own );
        library = dlopen( path, RTLD_NOW | RTLD_LOCAL );
    }
    for ( i = 0; i < sizeof( systemPlaces ) / sizeof( *systemPlaces ) && !library; i++ ) {
        library = dlopen( systemPlaces[i], RTLD_NOW | RTLD_LOCAL );
    }
    return library;
}

const char *Sdl_Open( void )
{
    void *library;

    if ( sdl.Init ) {
        return NULL;
    }
    library = Load();
    if ( !library ) {
        return dlerror();
    }
#define LOAD( name )                                                    \
    *(void **)&sdl.name = dlsym( library, "SDL_" #name );               \
    if ( !sdl.name ) {                                                  \
        return "it has no SDL_" #name;                                  \
    }
    SDL_FUNCTIONS( LOAD )
    return NULL;
}

u32 w2c_env_Host_LoadSdl( struct w2c_env *unused, u32 wrong, u32 size )
{
    const char *why = Sdl_Open();

    if ( why ) {
        snprintf( At( wrong ), size, "%s", why );
    }
    return !why;
}

int Sdl_ShowBox( const char *text )
{
    return !Sdl_Open() && !sdl.ShowSimpleMessageBox( SDL_MESSAGEBOX_ERROR, GAME_TITLE, text, NULL );
}

/* ===== What goes over the border ===== */

#define THINGS          32

// What SDL2 has made, and how many times it has given each: a controller that is opened twice is the same one. All of it is used on the window's thread only.
static struct {
    void    *thing;
    int     uses;
} things[THINGS];

static u32 Give( void *thing )
{
    int i, at = -1;

    if ( !thing ) {
        return 0;
    }
    for ( i = 0; i < THINGS && things[i].thing != thing; i++ ) {
        if ( at < 0 && !things[i].uses ) {
            at = i;
        }
    }
    if ( i == THINGS ) {
        if ( at < 0 ) {
            Crash_Stop( "more than %d things of SDL2 at a time", THINGS );
        }
        i = at;
        things[i].thing = thing;
    }
    things[i].uses++;
    return i + 1;
}

static void *Thing( u32 number )
{
    return number && number <= THINGS ? things[number - 1].thing : NULL;
}

static void *TakeBack( u32 number )
{
    void *thing = Thing( number );

    if ( thing && !--things[number - 1].uses ) {
        things[number - 1].thing = NULL;
    }
    return thing;
}

#define TEXTS           8
#define TEXT_ROOM       512

// A text that stays SDL2's own: the inside gets a copy that is good until eight more have been asked for.
static u32 GiveText( const char *text )
{
    static u32  room;
    static int  next;
    u32         to;

    if ( !text ) {
        return 0;
    }
    if ( !room ) {
        room = Inside_Room( TEXTS * TEXT_ROOM );
    }
    to = room + next * TEXT_ROOM;
    next = ( next + 1 ) % TEXTS;
    snprintf( At( to ), TEXT_ROOM, "%s", text );
    return to;
}

// A text that the inside frees.
static u32 GiveOwnText( char *text )
{
    u32 copy = Inside_Text( text );

    if ( text ) {
        memset( text, 0, strlen( text ) );              // it may be a password from the clipboard
        sdl.free( text );
    }
    return copy;
}

static void *AtOrNull( u32 address )
{
    return address ? At( address ) : NULL;
}

/* ===== The functions ===== */

#define SDL( name )     w2c_sdl_##name
#define UNUSED          struct w2c_sdl *unused

u32  SDL( Init )( UNUSED, u32 what )                                    { return sdl.Init( what ); }
u32  SDL( InitSubSystem )( UNUSED, u32 what )                           { return sdl.InitSubSystem( what ); }
void SDL( QuitSubSystem )( UNUSED, u32 what )                           { sdl.QuitSubSystem( what ); }
u32  SDL( GetError )( UNUSED )                                          { return GiveText( sdl.GetError() ); }
u32  SDL( SetHint )( UNUSED, u32 name, u32 value )                      { return sdl.SetHint( At( name ), At( value ) ); }
u32  SDL( SetHintWithPriority )( UNUSED, u32 name, u32 value, u32 how ) { return sdl.SetHintWithPriority( At( name ), At( value ), how ); }
u32  SDL( GetCurrentVideoDriver )( UNUSED )                             { return GiveText( sdl.GetCurrentVideoDriver() ); }
void SDL( free )( UNUSED, u32 text )                                    { w2c_game_free( running, text ); }     // GiveOwnText's

u32 SDL( ShowSimpleMessageBox )( UNUSED, u32 flags, u32 title, u32 text, u32 window )
{
    return sdl.ShowSimpleMessageBox( flags, At( title ), At( text ), Thing( window ) );
}

// events

u32 SDL( PollEvent )( UNUSED, u32 to )
{
    SDL_Event   event;
    int         is = sdl.PollEvent( &event );

    if ( is ) {
        memcpy( At( to ), &event, sizeof( event ) );        // those that the port reads have no pointers in them
    }
    return is;
}

void SDL( StartTextInput )( UNUSED )                                    { sdl.StartTextInput(); }
void SDL( StopTextInput )( UNUSED )                                     { sdl.StopTextInput(); }
u32  SDL( GetClipboardText )( UNUSED )                                  { return GiveOwnText( sdl.GetClipboardText() ); }
u32  SDL( GetKeyFromScancode )( UNUSED, u32 key )                       { return sdl.GetKeyFromScancode( key ); }

// the window

u32 SDL( CreateWindow )( UNUSED, u32 title, u32 x, u32 y, u32 w, u32 h, u32 flags )
{
    return Give( sdl.CreateWindow( At( title ), x, y, w, h, flags ) );
}

void SDL( GetWindowSize )( UNUSED, u32 window, u32 w, u32 h )           { sdl.GetWindowSize( Thing( window ), At( w ), At( h ) ); }
void SDL( SetWindowSize )( UNUSED, u32 window, u32 w, u32 h )           { sdl.SetWindowSize( Thing( window ), w, h ); }
u32  SDL( GetPowerInfo )( UNUSED, u32 seconds, u32 percent )            { return sdl.GetPowerInfo( AtOrNull( seconds ), At( percent ) ); }
u32  SDL( GetWindowID )( UNUSED, u32 window )                           { return sdl.GetWindowID( Thing( window ) ); }
u32  SDL( GetWindowFlags )( UNUSED, u32 window )                        { return sdl.GetWindowFlags( Thing( window ) ); }
u32  SDL( SetWindowFullscreen )( UNUSED, u32 window, u32 how )          { return sdl.SetWindowFullscreen( Thing( window ), how ); }
u32  SDL( GetWindowDisplayIndex )( UNUSED, u32 window )                 { return sdl.GetWindowDisplayIndex( Thing( window ) ); }
u32  SDL( GetDisplayUsableBounds )( UNUSED, u32 display, u32 to )       { return sdl.GetDisplayUsableBounds( display, At( to ) ); }
u32  SDL( ShowCursor )( UNUSED, u32 how )                               { return sdl.ShowCursor( how ); }

// drawing

u32 SDL( CreateRenderer )( UNUSED, u32 window, u32 index, u32 flags )
{
    return Give( sdl.CreateRenderer( Thing( window ), index, flags ) );
}

void SDL( DestroyRenderer )( UNUSED, u32 renderer )                     { sdl.DestroyRenderer( TakeBack( renderer ) ); }

// Only the first two of its members are for the inside: the name, and what it can do.
u32 SDL( GetRendererInfo )( UNUSED, u32 renderer, u32 to )
{
    SDL_RendererInfo    info = { 0 };
    int                 wrong = sdl.GetRendererInfo( Thing( renderer ), &info );

    Word( to ) = GiveText( info.name ? info.name : "" );
    Word( to + 4 ) = info.flags;
    return wrong;
}

u32 SDL( GetRendererOutputSize )( UNUSED, u32 renderer, u32 w, u32 h )
{
    return sdl.GetRendererOutputSize( Thing( renderer ), At( w ), At( h ) );
}

u32 SDL( CreateTexture )( UNUSED, u32 renderer, u32 format, u32 access, u32 w, u32 h )
{
    return Give( sdl.CreateTexture( Thing( renderer ), format, access, w, h ) );
}

u32 SDL( UpdateTexture )( UNUSED, u32 texture, u32 part, u32 dots, u32 pitch )
{
    return sdl.UpdateTexture( Thing( texture ), AtOrNull( part ), At( dots ), pitch );
}

u32 SDL( RenderCopy )( UNUSED, u32 renderer, u32 texture, u32 from, u32 to )
{
    return sdl.RenderCopy( Thing( renderer ), Thing( texture ), AtOrNull( from ), AtOrNull( to ) );
}

u32 SDL( SetRenderDrawColor )( UNUSED, u32 renderer, u32 r, u32 g, u32 b, u32 a )
{
    return sdl.SetRenderDrawColor( Thing( renderer ), r, g, b, a );
}

void SDL( DestroyTexture )( UNUSED, u32 texture )                       { sdl.DestroyTexture( TakeBack( texture ) ); }
u32  SDL( SetTextureScaleMode )( UNUSED, u32 texture, u32 how )         { return sdl.SetTextureScaleMode( Thing( texture ), how ); }
u32  SDL( SetTextureBlendMode )( UNUSED, u32 texture, u32 how )         { return sdl.SetTextureBlendMode( Thing( texture ), how ); }
u32  SDL( SetRenderTarget )( UNUSED, u32 renderer, u32 texture )        { return sdl.SetRenderTarget( Thing( renderer ), Thing( texture ) ); }
u32  SDL( RenderClear )( UNUSED, u32 renderer )                         { return sdl.RenderClear( Thing( renderer ) ); }
void SDL( RenderPresent )( UNUSED, u32 renderer )                       { sdl.RenderPresent( Thing( renderer ) ); }

// controllers

u32  SDL( GameControllerOpen )( UNUSED, u32 device )                    { return Give( sdl.GameControllerOpen( device ) ); }
void SDL( GameControllerClose )( UNUSED, u32 pad )                      { sdl.GameControllerClose( TakeBack( pad ) ); }
u32  SDL( GameControllerName )( UNUSED, u32 pad )                       { return GiveText( sdl.GameControllerName( Thing( pad ) ) ); }
u32  SDL( GameControllerHasButton )( UNUSED, u32 pad, u32 button )      { return sdl.GameControllerHasButton( Thing( pad ), button ); }
u32  SDL( GameControllerGetType )( UNUSED, u32 pad )                    { return sdl.GameControllerGetType( Thing( pad ) ); }
u32  SDL( GameControllerGetVendor )( UNUSED, u32 pad )                  { return sdl.GameControllerGetVendor( Thing( pad ) ); }
u32  SDL( GameControllerGetProduct )( UNUSED, u32 pad )                 { return sdl.GameControllerGetProduct( Thing( pad ) ); }
u32  SDL( GameControllerMapping )( UNUSED, u32 pad )                    { return GiveOwnText( sdl.GameControllerMapping( Thing( pad ) ) ); }

// The joystick of a controller is wanted for its number only, so the controller stands for it.
u32  SDL( GameControllerGetJoystick )( UNUSED, u32 pad )                { return pad; }
u32  SDL( JoystickInstanceID )( UNUSED, u32 pad )                       { return sdl.JoystickInstanceID( sdl.GameControllerGetJoystick( Thing( pad ) ) ); }

/* ===== The sound device ===== */

// On SDL2's own thread, which stands in for one of the inside (port/wasm/inside/sdl.c). The samples are made in the block and copied out.
static void OnSound( void *callback, Uint8 *out, int bytes )
{
    static u32  room;
    static int  size;

    running = Threads_Borrow();
    if ( bytes > size ) {
        w2c_game_free( running, room );
        room = Inside_Room( bytes );
        size = bytes;
    }
    ( (void (*)( w2c_game *, u32, u32, u32 ))Calls_Function( &env.table, wasm2c_game_get_func_type( 3, 0, WASM_RT_I32, WASM_RT_I32, WASM_RT_I32 ),
                                                              (u32)(uintptr_t)callback ) )( running, 0, room, bytes );
    memcpy( out, At( room ), bytes );
}

u32 w2c_env_Host_OpenAudio( struct w2c_env *unused, u32 hertz, u32 samples, u32 callback )
{
    SDL_AudioSpec want = { .freq = hertz, .format = AUDIO_S16SYS, .channels = 2, .samples = samples,
                           .callback = OnSound, .userdata = (void *)(uintptr_t)callback };

    return sdl.OpenAudioDevice( NULL, 0, &want, NULL, 0 );
}

void SDL( CloseAudioDevice )( UNUSED, u32 device )                      { sdl.CloseAudioDevice( device ); }
void SDL( PauseAudioDevice )( UNUSED, u32 device, u32 on )              { sdl.PauseAudioDevice( device, on ); }
u32  SDL( GetCurrentAudioDriver )( UNUSED )                             { return GiveText( sdl.GetCurrentAudioDriver() ); }
