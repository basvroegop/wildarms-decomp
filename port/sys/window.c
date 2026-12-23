// window.c -- the window, the keyboard and the game controllers, with SDL2
//
// The window lives on the program's first thread and the game runs on a second one (main.c). The game never waits for
// the screen: it hands a picture over at each change of the display, by its own 59.94 Hz clock, and goes on. The window
// shows the pictures in order at its screen's own pace, whatever that is: on a 60 Hz screen one picture in about 17
// seconds stays a frame longer, on 90 Hz every second one does. When the screen is slower the oldest is skipped.
//
// SDL2 is loaded when the window opens, so tests without one need neither SDL2 nor a display.
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <dlfcn.h>
#include <pthread.h>
#include <unistd.h>
#include <SDL2/SDL.h>
#include "port.h"

int             windowOpen;
int             windowFull, windowWhole;        // --fullscreen, --scale=whole; keys change them
int             windowKeyboard;                 // --keyboard

/* ===== SDL2 ===== */

// the functions used, reached as sdl.Init and so on
#define SDL_FUNCTIONS( F )                                                                                          \
    F( Init ) F( GetError ) F( SetHint ) F( CreateWindow ) F( SetWindowFullscreen ) F( ShowCursor )                 \
    F( CreateRenderer ) F( GetRendererInfo ) F( GetRendererOutputSize ) F( CreateTexture ) F( DestroyTexture )      \
    F( UpdateTexture ) F( SetTextureScaleMode ) F( SetRenderTarget ) F( SetRenderDrawColor ) F( RenderClear )       \
    F( RenderCopy ) F( RenderPresent ) F( WaitEvent ) F( PushEvent ) F( GameControllerOpen )                        \
    F( GameControllerClose ) F( GameControllerName ) F( GameControllerGetJoystick ) F( JoystickInstanceID )      \
    F( ShowSimpleMessageBox ) F( InitSubSystem ) F( OpenAudioDevice ) F( CloseAudioDevice ) F( PauseAudioDevice )  \
    F( GetCurrentAudioDriver )

#define DECLARE( name )     __typeof__( &SDL_##name ) name;

static struct {
    SDL_FUNCTIONS( DECLARE )
} sdl;

static void LoadSdl( void )
{
    char    path[PATH_MAX];
    void    *library = NULL;

    if ( Package_Path( PACKAGE_SDL, path ) ) {
        library = dlopen( path, RTLD_NOW | RTLD_LOCAL );
    }
    if ( !library ) {
        library = dlopen( "libSDL2-2.0.so.0", RTLD_NOW | RTLD_LOCAL );
    }
    if ( !library ) {
        Port_Stop( "the window needs the 32-bit SDL2 library: %s", dlerror() );
    }
#define LOAD( name )                                                    \
    *(void **)&sdl.name = dlsym( library, "SDL_" #name );               \
    if ( !sdl.name ) {                                                  \
        Port_Stop( "this SDL2 has no SDL_" #name );                     \
    }
    SDL_FUNCTIONS( LOAD )
}

/* ===== The pictures on their way from the game to the window ===== */

#define WAITING         2

typedef struct {
    int         w, h;
    unsigned    dots[PICTURE_MAX_W * PICTURE_MAX_H];
} picture_t;

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static picture_t        waiting[WAITING];       // the oldest first
static int              waitingFirst, waitingCount;

// On the game's thread.
void Window_Show( const unsigned *dots, int w, int h )
{
    SDL_Event   event = { .type = SDL_USEREVENT };
    picture_t   *p;

    pthread_mutex_lock( &lock );
    if ( waitingCount == WAITING ) {
        waitingFirst = ( waitingFirst + 1 ) % WAITING;
        waitingCount--;
    }
    p = &waiting[( waitingFirst + waitingCount++ ) % WAITING];
    p->w = w;
    p->h = h;
    memcpy( p->dots, dots, w * h * sizeof( *dots ) );
    pthread_mutex_unlock( &lock );
    sdl.PushEvent( &event );
}

static int TakePicture( picture_t *to )
{
    int taken;

    pthread_mutex_lock( &lock );
    taken = waitingCount > 0;
    if ( taken ) {
        const picture_t *p = &waiting[waitingFirst];

        to->w = p->w;
        to->h = p->h;
        memcpy( to->dots, p->dots, p->w * p->h * sizeof( *p->dots ) );
        waitingFirst = ( waitingFirst + 1 ) % WAITING;
        waitingCount--;
    }
    pthread_mutex_unlock( &lock );
    return taken;
}

/* ===== Drawing the window ===== */

static SDL_Window       *window;
static SDL_Renderer     *renderer;
static SDL_Texture      *source, *enlarged;     // the picture, and the picture a whole number of times as large
static int              sourceW, sourceH, enlargedBy;

static void MakeTextures( int w, int h, int by )
{
    if ( w == sourceW && h == sourceH && by == enlargedBy ) {
        return;
    }
    if ( source ) {
        sdl.DestroyTexture( source );
        sdl.DestroyTexture( enlarged );
    }
    source = sdl.CreateTexture( renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, w, h );
    enlarged = sdl.CreateTexture( renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_TARGET, w * by, h * by );
    if ( !source || !enlarged ) {
        Port_Stop( "no texture for the window: %s", sdl.GetError() );
    }
    sdl.SetTextureScaleMode( source, SDL_ScaleModeNearest );
    sdl.SetTextureScaleMode( enlarged, SDL_ScaleModeLinear );
    sourceW = w;
    sourceH = h;
    enlargedBy = by;
}

// The television's picture is 4:3 and 240 lines high, or 480; fewer lines leave a black bar above and below. The dots
// are first enlarged a whole number of times and then smoothly brought to size: sharp, and all equally large.
static void DrawPicture( const picture_t *p )
{
    int         outW, outH, w, h, lines = p->h > 256 ? 480 : 240;
    SDL_Rect    to;

    sdl.GetRendererOutputSize( renderer, &outW, &outH );
    if ( p->w == 0 || p->h == 0 || outW == 0 || outH == 0 ) {
        return;
    }
    h = outW * 3 / 4 < outH ? outW * 3 / 4 : outH;
    if ( windowWhole && h >= lines ) {
        h -= h % lines;
    }
    w = h * 4 / 3;
    to.w = w;
    to.h = h * p->h / lines;
    to.x = ( outW - to.w ) / 2;
    to.y = ( outH - to.h ) / 2;

    MakeTextures( p->w, p->h, ( h + lines - 1 ) / lines );
    sdl.UpdateTexture( source, NULL, p->dots, p->w * sizeof( *p->dots ) );
    sdl.SetRenderTarget( renderer, enlarged );
    sdl.RenderCopy( renderer, source, NULL, NULL );
    sdl.SetRenderTarget( renderer, NULL );
    sdl.SetRenderDrawColor( renderer, 0, 0, 0, 255 );
    sdl.RenderClear( renderer );
    sdl.RenderCopy( renderer, enlarged, NULL, &to );
    sdl.RenderPresent( renderer );              // waits for the screen, against tearing
}

/* ===== The keyboard and the controllers ===== */

#define STICK_REST      12000           // of 32767: how far the stick has to go to count
#define TRIGGER_REST    8000
#define MAX_PADS        4

static const struct { SDL_Scancode key; unsigned button; } keys[] = {
    { SDL_SCANCODE_UP, BUTTON_UP }, { SDL_SCANCODE_DOWN, BUTTON_DOWN },
    { SDL_SCANCODE_LEFT, BUTTON_LEFT }, { SDL_SCANCODE_RIGHT, BUTTON_RIGHT },
    { SDL_SCANCODE_Z, BUTTON_CROSS }, { SDL_SCANCODE_X, BUTTON_CIRCLE },
    { SDL_SCANCODE_A, BUTTON_SQUARE }, { SDL_SCANCODE_S, BUTTON_TRIANGLE },
    { SDL_SCANCODE_Q, BUTTON_L1 }, { SDL_SCANCODE_W, BUTTON_R1 },
    { SDL_SCANCODE_1, BUTTON_L2 }, { SDL_SCANCODE_2, BUTTON_R2 },
    { SDL_SCANCODE_RETURN, BUTTON_CROSS }, { SDL_SCANCODE_ESCAPE, BUTTON_CIRCLE },
    { SDL_SCANCODE_SPACE, BUTTON_START }, { SDL_SCANCODE_BACKSPACE, BUTTON_SELECT },
};

// by place, as on the console: the lowest of the four buttons is the cross
static const unsigned padButtons[SDL_CONTROLLER_BUTTON_MAX] = {
    [SDL_CONTROLLER_BUTTON_A] = BUTTON_CROSS,
    [SDL_CONTROLLER_BUTTON_B] = BUTTON_CIRCLE,
    [SDL_CONTROLLER_BUTTON_X] = BUTTON_SQUARE,
    [SDL_CONTROLLER_BUTTON_Y] = BUTTON_TRIANGLE,
    [SDL_CONTROLLER_BUTTON_BACK] = BUTTON_SELECT,
    [SDL_CONTROLLER_BUTTON_START] = BUTTON_START,
    [SDL_CONTROLLER_BUTTON_LEFTSHOULDER] = BUTTON_L1,
    [SDL_CONTROLLER_BUTTON_RIGHTSHOULDER] = BUTTON_R1,
    [SDL_CONTROLLER_BUTTON_DPAD_UP] = BUTTON_UP,
    [SDL_CONTROLLER_BUTTON_DPAD_DOWN] = BUTTON_DOWN,
    [SDL_CONTROLLER_BUTTON_DPAD_LEFT] = BUTTON_LEFT,
    [SDL_CONTROLLER_BUTTON_DPAD_RIGHT] = BUTTON_RIGHT,
};

static unsigned     keysHeld;
static struct {
    SDL_GameController  *handle;
    SDL_JoystickID      id;
    unsigned            buttons, triggers;
    int                 stickX, stickY;
} pads[MAX_PADS];

// eight directions of 45 degrees each: a direction counts from 22.5 degrees off the other one
static unsigned StickDirections( int x, int y )
{
    double      length = sqrt( (double)x * x + (double)y * y );
    double      least = length * 0.3827;
    unsigned    held = 0;

    if ( length > STICK_REST ) {
        held |= x > least ? BUTTON_RIGHT : x < -least ? BUTTON_LEFT : 0;
        held |= y > least ? BUTTON_DOWN : y < -least ? BUTTON_UP : 0;
    }
    return held;
}

// Every controller plays as the first one. The keyboard plays only without a controller: on its desktop a Steam Deck
// sends keys along with its buttons (Enter with A, Escape with B), and one press would be two buttons. --keyboard
// lets both play.
static void SendButtons( void )
{
    static unsigned last;
    unsigned        held = 0;
    int             i, any = 0;

    for ( i = 0; i < MAX_PADS; i++ ) {
        if ( pads[i].handle ) {
            any = 1;
            held |= pads[i].buttons | pads[i].triggers | StickDirections( pads[i].stickX, pads[i].stickY );
        }
    }
    if ( !any || windowKeyboard ) {
        held |= keysHeld;
    }
    if ( held != last ) {
        Log_Print( LOG_PAD, "%s: buttons %04X", any ? "controller" : "keyboard", held );
        last = held;
    }
    Input_SetHeld( held );
}

static int FindPad( SDL_JoystickID id )
{
    int i;

    for ( i = 0; i < MAX_PADS; i++ ) {
        if ( pads[i].handle && pads[i].id == id ) {
            return i;
        }
    }
    return -1;
}

static void AddPad( int device )
{
    SDL_GameController  *handle = sdl.GameControllerOpen( device );
    int                 i;

    if ( !handle ) {
        return;
    }
    for ( i = 0; i < MAX_PADS && pads[i].handle; i++ ) {
    }
    if ( i == MAX_PADS || FindPad( sdl.JoystickInstanceID( sdl.GameControllerGetJoystick( handle ) ) ) >= 0 ) {
        sdl.GameControllerClose( handle );
        return;
    }
    memset( &pads[i], 0, sizeof( pads[i] ) );
    pads[i].handle = handle;
    pads[i].id = sdl.JoystickInstanceID( sdl.GameControllerGetJoystick( handle ) );
    Log_Print( LOG_PAD, "controller: %s", sdl.GameControllerName( handle ) );
}

static void RemovePad( SDL_JoystickID id )
{
    int i = FindPad( id );

    if ( i >= 0 ) {
        sdl.GameControllerClose( pads[i].handle );
        pads[i].handle = NULL;
        Log_Print( LOG_PAD, "a controller is gone" );
    }
}

static void OnPadButton( const SDL_ControllerButtonEvent *event )
{
    int i = FindPad( event->which );

    if ( i >= 0 && event->button < SDL_CONTROLLER_BUTTON_MAX ) {
        if ( event->state == SDL_PRESSED ) {
            pads[i].buttons |= padButtons[event->button];
        } else {
            pads[i].buttons &= ~padButtons[event->button];
        }
    }
}

static void OnPadAxis( const SDL_ControllerAxisEvent *event )
{
    int i = FindPad( event->which );

    if ( i < 0 ) {
        return;
    }
    switch ( event->axis ) {
    case SDL_CONTROLLER_AXIS_LEFTX:
        pads[i].stickX = event->value;
        break;
    case SDL_CONTROLLER_AXIS_LEFTY:
        pads[i].stickY = event->value;
        break;
    case SDL_CONTROLLER_AXIS_TRIGGERLEFT:
        pads[i].triggers = ( pads[i].triggers & ~BUTTON_L2 ) | ( event->value > TRIGGER_REST ? BUTTON_L2 : 0 );
        break;
    case SDL_CONTROLLER_AXIS_TRIGGERRIGHT:
        pads[i].triggers = ( pads[i].triggers & ~BUTTON_R2 ) | ( event->value > TRIGGER_REST ? BUTTON_R2 : 0 );
        break;
    }
}

static void SetFull( int full )
{
    windowFull = full;
    sdl.SetWindowFullscreen( window, full ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0 );
    sdl.ShowCursor( full ? SDL_DISABLE : SDL_ENABLE );
}

static void OnKey( const SDL_KeyboardEvent *event )
{
    int         down = event->state == SDL_PRESSED;
    unsigned    i;

    if ( event->repeat ) {
        return;
    }
    if ( down && ( event->keysym.scancode == SDL_SCANCODE_F11
                   || ( event->keysym.scancode == SDL_SCANCODE_RETURN && ( event->keysym.mod & KMOD_ALT ) ) ) ) {
        SetFull( !windowFull );
        return;
    }
    if ( down && event->keysym.scancode == SDL_SCANCODE_F10 ) {
        windowWhole = !windowWhole;
        return;
    }
    for ( i = 0; i < sizeof( keys ) / sizeof( keys[0] ); i++ ) {
        if ( keys[i].key == event->keysym.scancode ) {
            keysHeld = down ? keysHeld | keys[i].button : keysHeld & ~keys[i].button;
        }
    }
}

/* ===== The sound device ===== */

#define SOUND_BUFFER        512             // samples the device takes at a time: 12 ms

static void                 (*fillSound)( short *out, int count );
static SDL_AudioDeviceID    soundDevice;

static void OnSound( void *unused, Uint8 *out, int bytes )
{
    fillSound( (short *)out, bytes / 4 );
}

// The system's own choice of device; the sound server moves the sound along when that changes.
static void OpenSoundDevice( void )
{
    SDL_AudioSpec want = { .freq = SOUND_RATE, .format = AUDIO_S16SYS, .channels = 2, .samples = SOUND_BUFFER,
                           .callback = OnSound };

    soundDevice = sdl.OpenAudioDevice( NULL, 0, &want, NULL, 0 );
    if ( !soundDevice ) {
        Log_Always( "no sound device: %s", sdl.GetError() );
        return;
    }
    Log_Print( LOG_SND, "sound: %s", sdl.GetCurrentAudioDriver() );
    sdl.PauseAudioDevice( soundDevice, 0 );
}

void Window_OpenSound( void (*fill)( short *out, int count ) )
{
    fillSound = fill;
    sdl.SetHint( SDL_HINT_AUDIO_DEVICE_APP_NAME, "Wild Arms" );
    if ( sdl.InitSubSystem( SDL_INIT_AUDIO ) < 0 ) {
        Log_Always( "no sound: %s", sdl.GetError() );
        fillSound = NULL;
        return;
    }
    OpenSoundDevice();
}

// A device came or went.
static void OnSoundDevice( const SDL_AudioDeviceEvent *event )
{
    if ( !fillSound || event->iscapture ) {
        return;
    }
    if ( event->type == SDL_AUDIODEVICEREMOVED && soundDevice && event->which == soundDevice ) {
        sdl.CloseAudioDevice( soundDevice );
        soundDevice = 0;
    }
    if ( !soundDevice ) {
        OpenSoundDevice();
    }
}

/* ===== The window ===== */

int Window_Possible( void )
{
    const char *x = getenv( "DISPLAY" ), *wayland = getenv( "WAYLAND_DISPLAY" );

    return ( x && *x ) || ( wayland && *wayland );
}

int Window_Message( const char *text )
{
    LoadSdl();
    if ( sdl.ShowSimpleMessageBox( SDL_MESSAGEBOX_ERROR, "Wild Arms", text, NULL ) ) {
        Log_Always( "no message box: %s", sdl.GetError() );         // for one, a system without X11's own fonts
        execlp( "kdialog", "kdialog", "--title", "Wild Arms", "--error", text, NULL );
        execlp( "zenity", "zenity", "--error", "--title", "Wild Arms", "--text", text, NULL );
    }
    return 1;
}

void Window_Open( void )
{
    SDL_RendererInfo info;

    LoadSdl();
    sdl.SetHint( SDL_HINT_NO_SIGNAL_HANDLERS, "1" );            // crash.c has them
    sdl.SetHint( SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "0" );
    if ( sdl.Init( SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER ) < 0 ) {
        Port_Stop( "SDL2 does not start: %s", sdl.GetError() );
    }
    window = sdl.CreateWindow( "Wild Arms", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 960, 720,
                               SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
                               | ( windowFull ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0 ) );
    if ( window ) {
        renderer = sdl.CreateRenderer( window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE );
    }
    if ( window && !renderer ) {
        renderer = sdl.CreateRenderer( window, -1, SDL_RENDERER_TARGETTEXTURE );
    }
    if ( !renderer ) {
        Port_Stop( "no window: %s", sdl.GetError() );
    }
    sdl.GetRendererInfo( renderer, &info );
    Log_Print( LOG_SYS, "window: %s, %s", info.name,
               info.flags & SDL_RENDERER_PRESENTVSYNC ? "waits for the screen" : "does not wait for the screen" );
    sdl.ShowCursor( windowFull ? SDL_DISABLE : SDL_ENABLE );
    windowOpen = 1;
}

// On the first thread, until the window is closed.
void Window_Run( void )
{
    static picture_t    picture;
    SDL_Event           event;

    while ( sdl.WaitEvent( &event ) ) {
        switch ( event.type ) {
        case SDL_QUIT:
            Port_Exit( 0 );
        case SDL_USEREVENT:
            if ( TakePicture( &picture ) ) {
                DrawPicture( &picture );
            }
            break;
        case SDL_WINDOWEVENT:
            if ( event.window.event == SDL_WINDOWEVENT_EXPOSED ) {
                DrawPicture( &picture );
            }
            break;
        case SDL_KEYDOWN:
        case SDL_KEYUP:
            OnKey( &event.key );
            break;
        case SDL_AUDIODEVICEADDED:
        case SDL_AUDIODEVICEREMOVED:
            OnSoundDevice( &event.adevice );
            break;
        case SDL_CONTROLLERDEVICEADDED:
            AddPad( event.cdevice.which );
            break;
        case SDL_CONTROLLERDEVICEREMOVED:
            RemovePad( event.cdevice.which );
            break;
        case SDL_CONTROLLERBUTTONDOWN:
        case SDL_CONTROLLERBUTTONUP:
            OnPadButton( &event.cbutton );
            break;
        case SDL_CONTROLLERAXISMOTION:
            OnPadAxis( &event.caxis );
            break;
        }
        SendButtons();
    }
    Port_Stop( "the window stopped: %s", sdl.GetError() );
}
