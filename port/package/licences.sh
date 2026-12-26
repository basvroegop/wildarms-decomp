#!/bin/sh
# licences.sh FOLDER -- the licences of what is in the 64-bit program, for its packages; in the image wildarms-package64
set -e
mkdir -p "$1"
cp /opt/package/licences/*.txt "$1/"
cp port/rcheevos/LICENSE "$1/rcheevos.txt"
cp port/stb/LICENSE "$1/stb_vorbis.txt"
cp LICENSE "$1/LICENSE.txt"
cat > "$1/README.txt" <<'END'
LICENSE.txt         the port's own code: MIT; and what it is not about, the game itself

What others have made and what of it is here:

SDL2.txt            SDL 2.30.9: the library for the window, sound and controllers, beside the program
rcheevos.txt        rcheevos: the library of RetroAchievements, in the program
stb_vorbis.txt      stb_vorbis 1.25: it reads the sound files of mods, in the program
wasi-libc.txt       the C library of WASI (wasi-sdk 34), in the program, with parts of:
wasi-libc-MIT.txt       its own licence, one of three to choose from
musl.txt                musl
cloudlibc.txt           cloudlibc
wabt.txt            WABT 1.0.42: its wasm2c has made the C code of the program, and wrote some pages of its own into it
simde.txt           SIMDe: how to calculate with several numbers at once on every processor, in the program
END
