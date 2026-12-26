// places.h -- what the program is called, and where SDL2 is, seen from the program's folder: also for the outside of the 64-bit program
// (port/wasm/outside/), which sees nothing of port.h
#ifndef SYS_PLACES_H
#define SYS_PLACES_H

// The name of the port, over the window and the boxes, and what Windows says of the file. The folders of saves and settings are called "Wild Arms" and "wildarms",
// as they were before it had this name (2026-12-25): nobody loses anything.
#define GAME_TITLE      "Holmcross"

// The version, for a player: Setup tells an older game from a newer one by it (port/setup/installed.h). This is its one place; the second line is the first as
// Windows wants it.
#define GAME_VERSION    "0.1.0"
#define GAME_VERSION_4  0,1,0,0

#define PACKAGE_SDL     "lib/libSDL2-2.0.so.0"
#define SYSTEM_SDL      "libSDL2-2.0.so.0"
#define MAC_SDL         "../Frameworks/SDL2.framework/Versions/A/SDL2"      // in "Holmcross.app" the program is in Contents/MacOS
#define WINDOWS_SDL     "SDL2.dll"
#define ANDROID_SDL     "libSDL2.so"

// Where the disc image is that the player does not want beside the game: a text of one path, which Setup writes (port/setup/build.c)
#define DISC_FILE       "disc.txt"
#define MAC_DISC_FILE   "../Resources/disc.txt"

#endif
