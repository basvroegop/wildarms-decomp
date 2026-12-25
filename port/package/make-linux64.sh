#!/bin/sh
# make-linux64.sh -- puts the 64-bit program, its SDL2 and the script for Steam in build/port/wildarms-linux64.tar.gz
# Runs in the image wildarms-package64 (Dockerfile64), after the build:   WILDARMS_IMAGE=wildarms-package64 port/pk port/package/make-linux64.sh
set -e
cd "$(dirname "$0")/../.."
folder="$(mktemp -d)"
out="$folder/wildarms-linux64"
mkdir -p "$out/lib"
strip -g -o "$out/wildarms" build/port/wasm/x86-64/wildarms         # the names stay, for the log of a fault
sed 's/32-bit C library/64-bit C library/' port/package/add-to-steam.sh > "$out/add-to-steam.sh"
sed -e 's/^Wild Arms, native Linux port:.*/&. 64-bit program/' -e 's/ It needs the 32-bit libraries that Steam needs\.//' port/package/README.txt > "$out/README.txt"
chmod +x "$out/wildarms" "$out/add-to-steam.sh"
cp /opt/package/linux/libSDL2-2.0.so.0 "$out/lib/"
sh port/package/licences.sh "$out/licences"
tar czf build/port/wildarms-linux64.tar.gz -C "$folder" wildarms-linux64
rm -r "$folder"
tar tvzf build/port/wildarms-linux64.tar.gz
