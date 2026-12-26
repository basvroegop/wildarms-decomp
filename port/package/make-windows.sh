#!/bin/sh
# make-windows.sh -- puts the program for Windows, SDL2 and the text for the player in build/port/wildarms-windows.zip
# Runs in the image wildarms-windows, after the build:   WILDARMS_IMAGE=wildarms-windows port/pk port/package/make-windows.sh
set -e
cd "$(dirname "$0")/../.."
folder="$(mktemp -d)"
out="$folder/Holmcross"
mkdir "$out"
i686-w64-mingw32-strip -g -o "$out/Holmcross.exe" build/port/windows/wildarms.exe    # the names stay, for the log of a fault
cp /opt/sdl2-windows/bin/SDL2.dll "$out/"
cp /opt/sdl2-windows/share/licenses/SDL2/LICENSE.txt "$out/SDL2-LICENSE.txt"
cp port/rcheevos/LICENSE "$out/rcheevos-LICENSE.txt"
cp port/stb/LICENSE "$out/stb_vorbis-LICENSE.txt"
cp LICENSE "$out/LICENSE.txt"
sed 's/$/\r/' port/package/README-windows.txt > "$out/README.txt"
sh port/package/modding.sh "$out/modding"
sed -i 's/$/\r/' "$out/modding/MODDING.txt"
rm -f build/port/wildarms-windows.zip
(cd "$folder" && zip -q -X -r - Holmcross) > build/port/wildarms-windows.zip
rm -r "$folder"
unzip -l build/port/wildarms-windows.zip 2> /dev/null || ls -l build/port/wildarms-windows.zip
