#!/bin/sh
# make-wabt.sh -- wasm2wat, wat2wasm and wasm2c for every system, from WABT's source with zig: programs that need no library of the system. For Dockerfile.setup.
set -e
mkdir /tmp/wabt && tar xf /opt/setup/wabt.tar.xz -C /tmp/wabt --strip-components=1 && cd /tmp/wabt
# what cmake would find out: the same everywhere, for the compiler is (and no colours on Windows, which nobody sees)
sed -e 's/@WABT_VERSION_STRING@/1.0.42/; s/^#cmakedefine WABT_DEBUG.*//; s/^#cmakedefine /#define /; s/@SIZEOF_SIZE_T@/8/' \
    -e 's/^#cmakedefine01 \(HAVE_ALLOCA_H\|WABT_BIG_ENDIAN\|HAVE_OPENSSL_SHA_H\|HAVE_WIN32_VT100\|COMPILER_IS_GNU\|COMPILER_IS_MSVC\|WITH_EXCEPTIONS\)/#define \1 0/' \
    -e 's/^#cmakedefine01 \(.*\)/#define \1 1/' src/config.h.in > include/wabt/config.h
for system in linux=x86_64-linux-musl windows=x86_64-windows-gnu mac=aarch64-macos.11.0 mac-intel=x86_64-macos.11.0; do
    target=${system#*=}; to=/opt/setup/wabt/${system%=*}; objects=/tmp/objects/${system%=*}
    mkdir -p "$to" "$objects"
    ls src/*.cc src/prebuilt/*.cc src/tools/wasm2wat.cc src/tools/wat2wasm.cc src/tools/wasm2c.cc | grep -v 'src/test-\|lexer-keywords' |
        xargs -P "$(nproc)" -I{} sh -c 'zig c++ -target '"$target"' -std=c++20 -O2 -g0 -fno-exceptions -Iinclude -Ithird_party/picosha2 -D__STDC_LIMIT_MACROS=1 -D__STDC_FORMAT_MACROS=1 \
            -c -o "'"$objects"'/$(basename {} .cc).o" {}'
    zig cc -target "$target" -O2 -g0 -Iinclude -c -o "$objects/table.o" src/opcode-code-table.c
    for tool in wasm2wat wat2wasm wasm2c; do
        others=$(ls "$objects"/*.o | grep -v '/wasm2wat\.o\|/wat2wasm\.o\|/wasm2c\.o')
        zig c++ -target "$target" -s -o "$to/$tool$([ "$target" != x86_64-windows-gnu ] || echo .exe)" "$objects/$tool.o" $others
    done
done
rm -rf /tmp/wabt /tmp/objects
ls -l /opt/setup/wabt/*
