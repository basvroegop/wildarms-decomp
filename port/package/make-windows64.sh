#!/bin/sh
# make-windows64.sh -- puts the 64-bit program for Windows, its SDL2, the licences and the text for the player in build/port/Holmcross-windows64.zip
# Runs in the image wildarms-package64 (Dockerfile64), after make -C port WASM=1 HOST=windows in the image wildarms-zig:
#     WILDARMS_IMAGE=wildarms-package64 port/pk port/package/make-windows64.sh
set -e
cd "$(dirname "$0")/../.."
name=Holmcross
folder="$(mktemp -d)"
sh port/package/game-files.sh windows "$folder/$name"
cp build/port/wasm/windows/wildarms.exe "$folder/$name/$name.exe"
rm -f build/port/Holmcross-windows64.zip
(cd "$folder" && 7zz a -bso0 -mtm=on "$OLDPWD/build/port/Holmcross-windows64.zip" "$name")
rm -r "$folder"
7zz l build/port/Holmcross-windows64.zip
