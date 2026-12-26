#!/bin/sh
# licences.sh FOLDER ZIG -- the licences of what is in Setup's download beside those of the game (port/package/licences.sh); for make-setup.sh
set -e
letters=/opt/setup/letters
cp "$letters/noto.txt" "$1/noto.txt"
{
    echo 'Copyright (C) 1998-2026 Roman Czyborra, Paul Hardy, Qianqian Fang, Andrew Miller, Johnnie Weaver, David Corbett, Ælla Chiana Moskopp,'
    echo 'Rebecca Bettencourt, Minseo Lee, Ho-Seok Ee, et al. GNU Unifont 18.0.02; its dots are here in a file of another shape (letters.xz).'
    sed 1d "$letters/noto.txt"
} > "$1/unifont.txt"
sed -n '/^This software is available under 2 licenses/,/^ALTERNATIVE B/{/^ALTERNATIVE B/!p}' "$letters/stb_truetype.h" > "$1/stb.txt"
[ -s "$1/stb.txt" ]
cp "$2/LICENSE" "$1/zig.txt"
cp /opt/zig/lib/libcxx/LICENSE.TXT "$1/llvm.txt"
[ ! -d "$2/lib/libc/glibc" ] || cp "$2/lib/libc/glibc/LICENSES" "$1/glibc.txt"
[ ! -d "$2/lib/libc/mingw" ] || cp "$2/lib/libc/mingw/COPYING" "$1/mingw-w64.txt"
grep -v '^\(mingw-w64\|zig\)\.txt ' "$1/README.txt" > "$1/README.new" && mv "$1/README.new" "$1/README.txt"
cat >> "$1/README.txt" <<'END'

And only in Setup's download, for its window and for building the game:

noto.txt            Noto Sans, the font of the window
unifont.txt         GNU Unifont, for the letters in names of files that Noto Sans has not
stb.txt             stb_truetype, in Setup's program: it draws the font
zig.txt             zig 0.17.1, the compiler (tools/zig), cut to what this system needs; it has in it:
llvm.txt            clang, lld and the libraries of LLVM 22, which also are in WASI's (tools/wasi)
END
[ ! -f "$1/glibc.txt" ] || echo "glibc.txt           headers and names of glibc" >> "$1/README.txt"
[ ! -f "$1/mingw-w64.txt" ] || echo "mingw-w64.txt       mingw-w64" >> "$1/README.txt"
[ ! -d "$2/lib/libc/darwin" ] || echo "(in the files)      headers of Apple's open source code, each with its licence at its top" >> "$1/README.txt"
[ ! -d "$2/lib/libc/glibc" ] || { cp /opt/zig/lib/libc/musl/COPYRIGHT "$1/musl-wabt.txt"; echo "musl-wabt.txt       musl, in WABT's programs (tools/wabt)" >> "$1/README.txt"; }
