#!/bin/bash
# mac.sh -- "Wild Arms.app" as far as Linux can play it: the program that does everything as on a Mac (make -C port WASM=1 HOST=plain), in an app's folders
#
#     WILDARMS_IMAGE=wildarms-test64 port/pk port/tests/mac.sh
# No window is shown: SDL2's own "dummy" screen. It writes to a folder in /tmp.
program="$PWD/build/port/wasm/plain/wildarms"
disc="$PWD/disc/Wild Arms (USA).bin"
place="$(mktemp -d)"
app="$place/my games/Wild Arms.app/Contents"
export HOME="$place/home"
data="$HOME/Library/Application Support/Wild Arms"
unset XDG_DATA_HOME WILDARMS_DISC DISPLAY WAYLAND_DISPLAY
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy SDL_RENDER_DRIVER=software
mkdir -p "$app/MacOS" "$app/Frameworks/SDL2.framework/Versions/A" "$HOME"
cp "$program" "$app/MacOS/"
cp /usr/lib/x86_64-linux-gnu/libSDL2-2.0.so.0 "$app/Frameworks/SDL2.framework/Versions/A/SDL2"
failed=0
check() { if grep -q -- "$2" "$data/log.txt"; then echo "$1: ok"; else echo "$1: WRONG"; tail -n 20 "$data/log.txt"; failed=1; fi; }
play() { ( cd / && timeout 20 "$app/MacOS/wildarms" --no-fullscreen --skip-intro 2> /dev/null & sleep 5; kill -TERM $! 2> /dev/null; wait ) 2> /dev/null; }

play
check "no disc, and its folder is there" "No disc image found"
[ -d "$data/disc" ] || { echo "it has not made $data/disc"; failed=1; }
ln -s "$disc" "$data/disc/any name.bin"
play
check "the disc in its own folder" "program 1: main"
check "the sound" "sound: dummy"
check "told to end" "told to end: Terminated"
rm "$data/disc/any name.bin"
ln -s "$disc" "$place/my games/game.bin"
play
check "the disc beside the app" "program 1: main"
ls "$data" | grep -q card1.mcd || { echo "no memory card in $data"; failed=1; }
rm -r "$place"
exit $failed
