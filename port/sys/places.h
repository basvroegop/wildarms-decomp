// places.h -- what the program is called, and where SDL2 is, seen from the program's folder: also for the outside of the 64-bit program
// (port/wasm/outside/), which sees nothing of port.h
#ifndef SYS_PLACES_H
#define SYS_PLACES_H

#define GAME_TITLE      "Wild Arms: Holmcross Edition"      // over the window and the boxes, and what Windows says of the file
// The folders of saves and settings are called as they always were.

#define PACKAGE_SDL     "lib/libSDL2-2.0.so.0"
#define SYSTEM_SDL      "libSDL2-2.0.so.0"
#define MAC_SDL         "../Frameworks/SDL2.framework/Versions/A/SDL2"      // in "Wild Arms.app" the program is in Contents/MacOS
#define WINDOWS_SDL     "SDL2.dll"

#endif
