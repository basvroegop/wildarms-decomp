#!/bin/sh
# licences.sh FOLDER ZIG -- the licences of what is in Setup's download beside those of the game (port/package/licences.sh); for make-setup.sh
set -e
cp "$2/LICENSE" "$1/zig.txt"
cp /opt/zig/lib/libcxx/LICENSE.TXT "$1/llvm.txt"
cp /opt/zig/lib/libc/musl/COPYRIGHT "$1/musl-zig.txt"
[ ! -d "$2/lib/libc/glibc" ] || cp "$2/lib/libc/glibc/LICENSES" "$1/glibc.txt"
[ ! -d "$2/lib/libc/mingw" ] || cp "$2/lib/libc/mingw/COPYING" "$1/mingw-w64.txt"
grep -v '^\(mingw-w64\|zig\)\.txt ' "$1/README.txt" > "$1/README.new" && mv "$1/README.new" "$1/README.txt"
cat >> "$1/README.txt" <<'END'

And only in Setup's download, for building the game:

zig.txt             zig 0.17.1, the compiler (tools/zig), cut to what this system needs; it has in it:
llvm.txt                clang, lld and the libraries of LLVM 21, which also are in WASI's (tools/wasi)
END
[ ! -f "$1/glibc.txt" ] || echo "glibc.txt               headers and names of glibc" >> "$1/README.txt"
[ ! -f "$1/mingw-w64.txt" ] || echo "mingw-w64.txt           mingw-w64" >> "$1/README.txt"
[ ! -d "$2/lib/libc/darwin" ] || echo "(in the files)          headers of Apple's open source code, each with its licence at its top" >> "$1/README.txt"
cat >> "$1/README.txt" <<'END'
musl-zig.txt        musl, in Setup itself and in WABT's programs for Linux
END
