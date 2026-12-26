// sdl.h -- the functions of SDL2 that the port uses
//
// window.c has a pointer to each, sdl.Init and so on. In the 64-bit program each is one of the outside's (port/wasm/outside/sdl.c); that needs a function
// for every name here, or it does not link.
#ifndef SYS_SDL_H
#define SYS_SDL_H

#include <SDL2/SDL.h>

#define SDL_MOST_FUNCTIONS( F )                                                                                     \
    F( Init ) F( GetError ) F( SetHint ) F( CreateWindow ) F( SetWindowFullscreen ) F( ShowCursor )                 \
    F( CreateRenderer ) F( DestroyRenderer ) F( GetRendererInfo ) F( GetRendererOutputSize ) F( CreateTexture ) F( DestroyTexture )      \
    F( UpdateTexture ) F( SetTextureScaleMode ) F( SetRenderTarget ) F( SetRenderDrawColor ) F( RenderClear )       \
    F( RenderCopy ) F( RenderPresent ) F( PollEvent ) F( GameControllerOpen ) F( QuitSubSystem )                    \
    F( GameControllerClose ) F( GameControllerName ) F( GameControllerGetJoystick ) F( JoystickInstanceID )      \
    F( ShowSimpleMessageBox ) F( InitSubSystem ) F( CloseAudioDevice ) F( PauseAudioDevice )  \
    F( GetCurrentAudioDriver ) F( GetCurrentVideoDriver ) F( GetWindowFlags ) F( GetWindowSize ) F( SetWindowSize )     \
    F( GetWindowDisplayIndex ) F( GetDisplayUsableBounds ) F( SetHintWithPriority ) F( GameControllerGetType )          \
    F( GameControllerGetVendor ) F( GameControllerGetProduct ) F( GameControllerMapping ) F( free ) F( GetKeyFromScancode ) \
    F( StartTextInput ) F( StopTextInput ) F( GetClipboardText ) F( SetTextureBlendMode ) F( GameControllerHasButton ) F( GetWindowID )    \
    F( GetPowerInfo )

// This one has a function of ours to call, which the 64-bit program does in its own way (port/wasm/inside/sdl.c).
#define SDL_FUNCTIONS( F )      SDL_MOST_FUNCTIONS( F ) F( OpenAudioDevice )

#endif
