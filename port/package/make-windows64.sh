#!/bin/sh
# make-windows64.sh -- puts the 64-bit program for Windows, its SDL2, the licences and the text for the player in build/port/Holmcross-windows64.zip
# Runs in the image wildarms-package64 (Dockerfile64), after make -C port WASM=1 HOST=windows in the image wildarms-zig:
#     WILDARMS_IMAGE=wildarms-package64 port/pk port/package/make-windows64.sh
set -e
cd "$(dirname "$0")/../.."
name=Holmcross
folder="$(mktemp -d)"
out="$folder/$name"
mkdir "$out"
cp build/port/wasm/windows/wildarms.exe "$out/$name.exe"
cp /opt/package/windows/SDL2.dll "$out/"
sh port/package/licences.sh "$out/licences"
cp /opt/package/windows/zig.txt /opt/package/windows/mingw-w64.txt "$out/licences/"
cat >> "$out/licences/README.txt" <<'END'
mingw-w64.txt       mingw-w64: the program's start and its way to Windows' own libraries, in the program
zig.txt             zig 0.17.1, the compiler of the program: some functions of its own are in it
END
for text in "$out"/licences/*.txt; do sed -i 's/\r*$/\r/' "$text"; done
sed 's/$/\r/' port/package/README-windows.txt > "$out/README.txt"
rm -f build/port/Holmcross-windows64.zip
(cd "$folder" && 7zz a -bso0 -mtm=on "$OLDPWD/build/port/Holmcross-windows64.zip" "$name")
rm -r "$folder"
7zz l build/port/Holmcross-windows64.zip
