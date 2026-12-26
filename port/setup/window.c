// window.c -- Setup's window: SDL2, which lies beside Setup ready made, for the window, keys, mouse, touch and controllers. The picture is our own (draw.c).
//
// SDL2 is taken by hand when the window opens, so that Setup starts without it, and a terminal does (main.c).
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include "desktop.h"
#include "draw.h"
#include "ui.h"
#include "window.h"

#define FUNCTIONS( F )                                                                                                              \
    F( Init ) F( Quit ) F( SetMainReady ) F( GetError ) F( SetHint ) F( CreateWindow ) F( SetWindowMinimumSize ) F( SetWindowTitle ) \
    F( GetWindowSize ) F( GetWindowFlags ) F( FlashWindow ) F( GetDisplayUsableBounds ) F( DisableScreenSaver )                     \
    F( CreateRenderer ) F( GetRendererOutputSize ) F( CreateTexture ) F( DestroyTexture ) F( UpdateTexture ) F( RenderCopy )        \
    F( RenderPresent ) F( WaitEventTimeout ) F( PollEvent ) F( free ) F( GetTicks )                                                 \
    F( IsGameController ) F( GameControllerOpen ) F( GameControllerClose ) F( GameControllerGetType ) F( GameControllerFromInstanceID )

#define POINTER( name )     __typeof__( SDL_##name ) *name;
static struct {
    FUNCTIONS( POINTER )
} sdl;

#define LEAST_WIDE      960.0f                  // units (draw.h)
#define LEAST_HIGH      600.0f
#define STICK           16000                   // from here on a stick counts as pressed
#define FIRST_REPEAT    400                     // milliseconds that a direction of a controller is held until it counts again
#define NEXT_REPEAT     90

static SDL_Window       *window;
static SDL_Renderer     *renderer;
static SDL_Texture      *texture;
static unsigned         *pixels;
static int              dotsW, dotsH;           // of the picture
static float            unit = 1;               // dots for one
static int              mayMove = 1;

static struct {
    int         direction;                      // a press_t, or -1
    unsigned    next;                           // when it counts again
    device_t    device;
} held = { -1, 0, DEVICE_PAD };

/* ===== The library ===== */

static int Load( const char *library )
{
    void *handle = Desktop_Library( library );

#ifdef __linux__
    if ( !handle ) {
        handle = Desktop_Library( "libSDL2-2.0.so.0" );     // the system's
    }
#endif
    if ( !handle ) {
        return 0;
    }
#define TAKE( name )    if ( !( sdl.name = (__typeof__( sdl.name ))Desktop_Function( handle, "SDL_" #name ) ) ) { return 0; }
    FUNCTIONS( TAKE )
    return 1;
}

static int Open( void )
{
    SDL_Rect    screen = { 0, 0, 1280, 800 };
    int         high, wide;

    sdl.SetMainReady();
    sdl.SetHint( SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2" );
    sdl.SetHint( SDL_HINT_RENDER_SCALE_QUALITY, "1" );
    sdl.SetHint( SDL_HINT_APP_NAME, "Holmcross Setup" );
    sdl.SetHint( SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "0" );
    if ( sdl.Init( SDL_INIT_VIDEO ) ) {
        return 0;
    }
    sdl.Init( SDL_INIT_GAMECONTROLLER );                    // without one it goes on as well
    // two thirds of the screen, whatever its size: the picture grows with it. In the Deck's game mode it gets all of the screen by itself.
    sdl.GetDisplayUsableBounds( 0, &screen );
    high = screen.h * 2 / 3 > 600 ? screen.h * 2 / 3 : screen.h - 40 < 600 ? screen.h - 40 : 600;
    wide = high * 8 / 5 < screen.w ? high * 8 / 5 : screen.w;
    window = sdl.CreateWindow( "Holmcross Setup", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, wide, high, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI );
    if ( !window ) {
        return 0;
    }
    sdl.SetWindowMinimumSize( window, 640, 400 );
#ifndef __APPLE__
    renderer = sdl.CreateRenderer( window, -1, SDL_RENDERER_SOFTWARE );     // it is one still picture: nothing that needs a driver of a graphics card
#endif
    if ( !renderer ) {
        renderer = sdl.CreateRenderer( window, -1, 0 );
    }
    return renderer != NULL;
}

/* ===== The picture ===== */

static void Draw( void )
{
    int w, h, again = 0;

    if ( sdl.GetRendererOutputSize( renderer, &w, &h ) || w < 1 || h < 1 ) {
        return;
    }
    if ( w != dotsW || h != dotsH || !texture ) {
        if ( texture ) {
            sdl.DestroyTexture( texture );
        }
        texture = sdl.CreateTexture( renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, w, h );
        free( pixels );
        pixels = malloc( (size_t)w * h * 4 );
        dotsW = w;
        dotsH = h;
    }
    unit = fminf( w / LEAST_WIDE, h / LEAST_HIGH );
    do {                                                    // what was pressed may lead to another page, and that to one more
        Draw_Begin( pixels, w, h, unit );
        mayMove = Pages_Draw( w / unit, h / unit );
    } while ( mayMove && ++again < 2 );
    sdl.UpdateTexture( texture, NULL, pixels, w * 4 );
    sdl.RenderCopy( renderer, texture, NULL, NULL );
    sdl.RenderPresent( renderer );
}

/* ===== What the player does ===== */

static device_t PadKind( SDL_JoystickID id )
{
    switch ( sdl.GameControllerGetType( sdl.GameControllerFromInstanceID( id ) ) ) {
    case SDL_CONTROLLER_TYPE_PS3:
    case SDL_CONTROLLER_TYPE_PS4:
    case SDL_CONTROLLER_TYPE_PS5:
        return DEVICE_PAD_SONY;
    default:
        return DEVICE_PAD;
    }
}

static void Hold( int direction, device_t device )
{
    if ( direction != held.direction ) {
        held.direction = direction;
        held.device = device;
        held.next = sdl.GetTicks() + FIRST_REPEAT;
        if ( direction >= 0 ) {
            Ui_Press( direction, device );
        }
    }
}

static void Key( SDL_Keysym key )
{
    static const struct {
        SDL_Keycode key;
        press_t     press;
    } keys[] = {
        { SDLK_UP, PRESS_UP }, { SDLK_DOWN, PRESS_DOWN }, { SDLK_LEFT, PRESS_LEFT }, { SDLK_RIGHT, PRESS_RIGHT }, { SDLK_PAGEUP, PRESS_PAGE_UP },
        { SDLK_PAGEDOWN, PRESS_PAGE_DOWN }, { SDLK_HOME, PRESS_FIRST }, { SDLK_END, PRESS_LAST }, { SDLK_RETURN, PRESS_ACCEPT }, { SDLK_KP_ENTER, PRESS_ACCEPT },
        { SDLK_SPACE, PRESS_ACCEPT }, { SDLK_ESCAPE, PRESS_BACK }, { SDLK_BACKSPACE, PRESS_BACK }, { SDLK_F2, PRESS_EXTRA }
    };
    unsigned i;

    if ( key.sym == SDLK_TAB ) {
        Ui_Press( key.mod & KMOD_SHIFT ? PRESS_BEFORE : PRESS_NEXT, DEVICE_KEYS );
    }
    for ( i = 0; i < sizeof( keys ) / sizeof( keys[0] ); i++ ) {
        if ( key.sym == keys[i].key ) {
            Ui_Press( keys[i].press, DEVICE_KEYS );
        }
    }
}

static void PadButton( int button, device_t device )
{
    static const signed char presses[SDL_CONTROLLER_BUTTON_MAX] = {
        [SDL_CONTROLLER_BUTTON_A] = PRESS_ACCEPT + 1, [SDL_CONTROLLER_BUTTON_B] = PRESS_BACK + 1, [SDL_CONTROLLER_BUTTON_X] = PRESS_EXTRA + 1,
        [SDL_CONTROLLER_BUTTON_START] = PRESS_ACCEPT + 1, [SDL_CONTROLLER_BUTTON_LEFTSHOULDER] = PRESS_PAGE_UP + 1, [SDL_CONTROLLER_BUTTON_RIGHTSHOULDER] = PRESS_PAGE_DOWN + 1
    };

    switch ( button ) {
    case SDL_CONTROLLER_BUTTON_DPAD_UP:     Hold( PRESS_UP, device ); break;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN:   Hold( PRESS_DOWN, device ); break;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT:   Hold( PRESS_LEFT, device ); break;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:  Hold( PRESS_RIGHT, device ); break;
    default:
        if ( button >= 0 && button < SDL_CONTROLLER_BUTTON_MAX && presses[button] ) {
            Ui_Press( presses[button] - 1, device );
        }
    }
}

static void Stick( const SDL_ControllerAxisEvent *axis )
{
    static int  x, y;                                       // of the left one
    int         wasOut = abs( x ) > STICK || abs( y ) > STICK, isOut;

    if ( axis->axis == SDL_CONTROLLER_AXIS_LEFTX ) {
        x = axis->value;
    } else if ( axis->axis == SDL_CONTROLLER_AXIS_LEFTY ) {
        y = axis->value;
    } else {
        return;
    }
    isOut = abs( x ) > STICK || abs( y ) > STICK;
    if ( isOut ) {
        Hold( abs( y ) >= abs( x ) ? ( y < 0 ? PRESS_UP : PRESS_DOWN ) : x < 0 ? PRESS_LEFT : PRESS_RIGHT, PadKind( axis->which ) );
    } else if ( wasOut ) {
        Hold( -1, held.device );
    }
}

// 1: the picture may be another one now.
static int Take( const SDL_Event *event )
{
    int     w = 1, h = 1;
    float   by;

    sdl.GetWindowSize( window, &w, &h );
    by = w > 0 ? dotsW / ( w * unit ) : 1;                  // a mouse counts in points, of which a picture may have fewer than dots
    switch ( event->type ) {
    case SDL_QUIT:
        Pages_Close();
        return 1;
    case SDL_WINDOWEVENT:
        if ( event->window.event == SDL_WINDOWEVENT_LEAVE ) {
            Ui_Point( POINT_LEAVES, 0, 0 );
        }
        return 1;
    case SDL_KEYDOWN:
        Key( event->key.keysym );
        return 1;
    case SDL_MOUSEMOTION:                                   // of a finger too: SDL makes a mouse of it
        if ( event->motion.xrel || event->motion.yrel ) {
            Ui_Point( POINT_MOVES, event->motion.x * by, event->motion.y * by );
        }
        return 1;
    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP:
        if ( event->button.button == SDL_BUTTON_LEFT ) {
            Ui_Point( event->type == SDL_MOUSEBUTTONDOWN ? POINT_DOWN : POINT_UP, event->button.x * by, event->button.y * by );
        }
        return 1;
    case SDL_MOUSEWHEEL:
        Ui_Wheel( event->wheel.preciseY * 2 );
        return 1;
    case SDL_CONTROLLERDEVICEADDED:
        sdl.GameControllerOpen( event->cdevice.which );
        return 0;
    case SDL_CONTROLLERDEVICEREMOVED:
        sdl.GameControllerClose( sdl.GameControllerFromInstanceID( event->cdevice.which ) );
        Hold( -1, held.device );
        return 0;
    case SDL_CONTROLLERBUTTONDOWN:
        PadButton( event->cbutton.button, PadKind( event->cbutton.which ) );
        return 1;
    case SDL_CONTROLLERBUTTONUP:
        if ( event->cbutton.button >= SDL_CONTROLLER_BUTTON_DPAD_UP && event->cbutton.button <= SDL_CONTROLLER_BUTTON_DPAD_RIGHT ) {
            Hold( -1, held.device );
        }
        return 0;
    case SDL_CONTROLLERAXISMOTION:
        Stick( &event->caxis );
        return 1;
    case SDL_DROPFILE:
        Pages_Drop( event->drop.file );
        sdl.free( event->drop.file );
        return 1;
    case SDL_RENDER_DEVICE_RESET:
    case SDL_RENDER_TARGETS_RESET:
        texture = NULL;                                     // it is gone with the graphics card's memory
        return 1;
    default:
        return 0;
    }
}

int Window_Run( const wishes_t *wishes, const char *files, const char *library, const char **why )
{
    static char message[1000], title[100];
    SDL_Event   event;
    int         isDue = 1;

    *why = message;
    if ( !Draw_Load( files ) ) {
        snprintf( message, sizeof( message ), "Files of the download are missing. Please unpack all of it into one folder, and start Setup there." );
        return -1;
    }
    if ( !Load( library ) ) {
        snprintf( message, sizeof( message ), "Setup's window needs SDL2, which cannot be used here. Please unpack all of the download into one folder, and start Setup there." );
        return -1;
    }
    if ( !Open() ) {
        snprintf( message, sizeof( message ), "No window can be opened (%s).", sdl.GetError() );
        sdl.Quit();
        return -1;
    }
    Pages_Start( wishes );
    while ( !Pages_IsOver() ) {
        if ( isDue ) {
            Draw();
            if ( strcmp( title, Pages_Title() ) ) {
                if ( !strcmp( Pages_Title(), "Holmcross is ready" ) ) {
                    sdl.FlashWindow( window, SDL_FLASH_UNTIL_FOCUSED );
                }
                snprintf( title, sizeof( title ), "%s", Pages_Title() );
                sdl.SetWindowTitle( window, title );
            }
        }
        isDue = 0;
        if ( sdl.WaitEventTimeout( &event, held.direction >= 0 ? 15 : mayMove ? 100 : 1000 ) ) {
            isDue |= Take( &event );
            // one picture for all that has come; but not for two that press something, for the second is about what the first has changed
            while ( ( event.type == SDL_MOUSEMOTION || event.type == SDL_CONTROLLERAXISMOTION || event.type == SDL_MOUSEWHEEL || event.type == SDL_WINDOWEVENT )
                    && sdl.PollEvent( &event ) ) {
                isDue |= Take( &event );
            }
        }
        isDue |= mayMove && Pages_IsNew();
        if ( held.direction >= 0 && (int)( sdl.GetTicks() - held.next ) >= 0 ) {
            held.next = sdl.GetTicks() + NEXT_REPEAT;
            Ui_Press( held.direction, held.device );
            isDue = 1;
        }
    }
    Pages_End();
    sdl.Quit();
    return 0;
}
