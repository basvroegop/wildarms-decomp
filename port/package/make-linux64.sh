#!/bin/sh
# make-linux64.sh -- puts the 64-bit program, its SDL2 and the script for Steam in build/port/Holmcross-linux64.tar.gz
# Runs in the image wildarms-package64 (Dockerfile64), after the build:   WILDARMS_IMAGE=wildarms-package64 port/pk port/package/make-linux64.sh
set -e
cd "$(dirname "$0")/../.."
folder="$(mktemp -d)"
out="$folder/Holmcross"
sh port/package/game-files.sh linux "$out"
strip -g -o "$out/Holmcross" build/port/wasm/x86-64/wildarms         # the names stay, for the log of a fault
chmod +x "$out/Holmcross"
tar czf build/port/Holmcross-linux64.tar.gz -C "$folder" Holmcross
rm -r "$folder"
tar tvzf build/port/Holmcross-linux64.tar.gz
