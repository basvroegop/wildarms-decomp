#!/bin/bash
# make-setup.sh -- makes Setup's downloads: a folder per system, from which a machine with nothing installed builds the game (port/README.md, "Setup")
#
#     docker build -t wildarms-setup -f port/package/Dockerfile.setup port/package
#     WILDARMS_IMAGE=wildarms-setup port/pk port/setup/make-setup.sh [SYSTEM...]          linux, windows, mac, mac-intel: all without one
#
# They come to build/port/setup/: SYSTEM/ is the folder as the player has it unpacked, Holmcross-setup-SYSTEM.zip or .tar.gz the archive to give out. Nothing of the
# game is in them, nor of Sony: port/tests/setup.py contents looks through them for that. port/setup/pictures.txt has to be there (port/tests/setup.py pictures).
#
# When all four are there it also writes the text of a page for them: PAGE.md, with their sizes and checksums.
#
# What a download has beside Setup's program, in the folder files/, or on a Mac within the app:
#   parts.txt       what Setup has to know of the download: build.c
#   source.tar.xz   src/, include/ and port/, and the list of steps that our makefiles have written for this system. It changes with every version of the game
#   tools.tar.xz    the compiler and what does not change: zig, cut to what this system needs; WASI's C library; SIMDe; WABT's programs and our wasmtool, compiled for
#                   the system by zig. They are brought ready made, for Setup itself has to be, and so a player's machine has only the game to compile
#   SDL2, font.ttf, letters.xz      for the window: there before anything is unpacked
# What is called game/ in the archives goes to the game's folder as it is.
set -e
cd "$(dirname "$0")/../.."
root="$PWD"; to="$root/build/port/setup"; tmp="$(mktemp -d)"
trap 'chmod -R u+w "$tmp"; rm -rf "$tmp"' EXIT
# FOLDER ARCHIVE; packing takes most of the time, so what has the same in it as before is taken from build/port/setup/kept
pack() {
    tar --format=ustar --sort=name --owner=0 --group=0 --numeric-owner --mtime=@0 --mode=go=rX,u+rw -cf "$2.tar" -C "$1" .
    kept="$to/kept/$(md5sum < "$2.tar" | cut -d' ' -f1).xz"
    [ -f "$kept" ] || { xz -T1 -9e < "$2.tar" > "$kept.new" && mv "$kept.new" "$kept"; }
    rm "$2.tar"; cp "$kept" "$2"
}
mkdir -p "$to/kept"
version="$(sh port/package/version.sh)"
letters=/opt/setup/letters
python3 port/setup/letters.py "$letters/unifont.hex.gz" "$tmp/letters.xz"
say() { printf '\n== %s\n' "$*"; }

# the source: what a build reads, and the scripts that made it all. Sony's headers are not in it: the port has its own (port/include/psyq/).
source="$tmp/source"
mkdir -p "$source/port/tests"
cp -r src include LICENSE "$source/"
rm -rf "$source/include/psyq"
tar cf - --exclude=port/tests --exclude=port/pk --exclude=__pycache__ port | tar xf - -C "$source"
cp port/tests/names.play "$source/port/tests/"
cp port/setup/pictures.txt "$source/"

[ $# -gt 0 ] || set -- linux windows mac mac-intel
for system; do
    exe=; host="$system"; more=
    case "$system" in
    linux)      target=x86_64-linux-gnu.2.17; host=x86-64
                cc="tools/zig/zig cc -target x86_64-linux-gnu.2.34 -g0"
                more="HOST_LD_x86-64=-ldl -rdynamic -lunwind"
                libc="glibc include/generic-glibc include/x86-linux-gnu include/x86-linux-any include/any-linux-any" ;;
    windows)    target=x86_64-windows-gnu; exe=.exe
                cc="tools/zig/zig cc -target x86_64-windows-gnu -msse4.1 -g0 -DWASM_RT_NONCONFORMING_UNCHECKED_STACK_EXHAUSTION=1 -include port/wasm/outside/windows/before.h"
                more="RESOURCE=tools/resource.res"
                libc="mingw include/any-windows-any" ;;
    mac)        target=aarch64-macos.11.0; host=mac
                cc="tools/zig/zig cc -target $target -g0"
                libc="darwin include/any-darwin-any" ;;
    mac-intel)  target=x86_64-macos.11.0; host=mac
                cc="tools/zig/zig cc -target $target -msse4.1 -g0"
                libc="darwin include/any-darwin-any" ;;
    *)          echo "which system is $system?" >&2; exit 2 ;;
    esac
    out="$to/$system"; rm -rf "$out"; mkdir -p "$out"
    case "$system" in
    mac*)       app="$out/Holmcross Setup.app/Contents"; files="$app/Resources"; mkdir -p "$app/MacOS" "$app/Frameworks" ;;
    *)          files="$out/files" ;;
    esac
    mkdir -p "$files"

    say "$system: the list of steps"
    tree="$tmp/$system/source"; tools="$tmp/$system/tools"
    mkdir -p "$tools/tools"
    cp -r "$source" "$tree"
    notes="$tmp/$system/notes"
    ( cd "$tree" && make -s -f port/Makefile WASM=1 HOST="$host" STEPS="$notes" HOST_CC="$cc" ${more:+"$more"} \
        WCC="tools/zig/zig clang --sysroot=tools/wasi -resource-dir tools/zig/lib -isystem tools/zig/lib/include --target=wasm32-wasip1-threads -pthread -msimd128 -matomics -mbulk-memory -fwrapv -fno-strict-aliasing -fsigned-char -Qunused-arguments" \
        WASM_LD="tools/zig/zig wasm-ld" WASI_ROOT=tools/wasi WASI_RT=tools/wasi/lib/libclang_rt.builtins.a WABT=tools/wabt WASMTOOL=tools/wasmtool \
        LIB_H=tools/include SDL_H=tools/include "build/port/wasm/$host/wildarms$exe" )
    port/setup/steps.py "$notes" "$tree" > "$tree/steps.txt"

    say "$system: the tools"
    TOOLS="$tools/tools"
    mkdir "$tmp/$system/zig"
    case "$system" in
    windows)    7zz x -bso0 -o"$tmp/$system/zig" /opt/setup/zig-windows.zip ;;
    *)          tar xf "/opt/setup/zig-$system.tar.xz" -C "$tmp/$system/zig" ;;
    esac
    mv "$tmp/$system/zig"/* "$TOOLS/zig"
    ( cd "$TOOLS/zig" && rm -rf doc README.md lib/docs lib/init lib/build-web lib/lldb lib/libcxx lib/libcxxabi lib/libtsan lib/fuzzer.zig
      [ "$system" = linux ] || rm -rf lib/libunwind
      mv lib/libc lib/all; mkdir -p lib/libc/include
      for part in $libc; do mv "lib/all/$part" "lib/libc/$part"; done
      rm -rf lib/all )
    mkdir -p "$TOOLS/wasi/include" "$TOOLS/wasi/lib" "$TOOLS/wabt/bin"
    cp -r /opt/wasi-sdk/share/wasi-sysroot/include/wasm32-wasip1-threads "$TOOLS/wasi/include/"
    mkdir "$TOOLS/wasi/lib/wasm32-wasip1-threads"
    for file in crt1-command.o libc.a libwasi-emulated-signal.a libpthread.a; do cp "/opt/wasi-sdk/share/wasi-sysroot/lib/wasm32-wasip1-threads/$file" "$TOOLS/wasi/lib/wasm32-wasip1-threads/"; done
    rm -rf "$TOOLS/wasi/include/wasm32-wasip1-threads/c++"
    cp /opt/wasi-sdk/lib/clang/*/lib/wasm32-unknown-wasip1-threads/libclang_rt.builtins.a "$TOOLS/wasi/lib/"
    cp "/opt/setup/wabt/$system"/* "$TOOLS/wabt/bin/"
    mkdir "$TOOLS/include"
    cp -r /opt/wabt/include/wasm-rt*.h /usr/include/simde /opt/sdl/include/SDL2 "$TOOLS/include/"
    zig cc -target $target -O2 -s -o "$TOOLS/wasmtool$exe" port/tools/wasmtool.c port/tools/symbols.c
    if [ "$system" = windows ]; then
        ( cd "$tree" && SOURCE_DATE_EPOCH=0 zig rc /i . -- port/sys/windows/wildarms.rc "$TOOLS/resource.res" )
    fi
    case "$system" in mac*) kind=mac ;; *) kind="$system" ;; esac
    sh port/package/game-files.sh "$kind" "$tools/game"
    # the texts of the game's folder change with the source; SDL2 does not
    mkdir "$tree/game"
    ( cd "$tools/game" && for file in README.txt add-to-steam.sh licences modding; do [ ! -e $file ] || mv $file "$tree/game/"; done )
    find "$tools" -name '*.pdb' -delete

    say "$system: Setup"
    compile() {
        zig cc -target $target -std=gnu11 -O2 -s -Wall -Wextra -Wno-unused-parameter -o "$@" port/setup/{main,build,installed,unpack,steps,trial,find,draw,ui,pages,window,rehearse}.c \
            port/setup/{system,desktop}_"$([ $system = windows ] && echo windows || echo unix)".c port/sys/unxz.c port/rcheevos/src/rhash/md5.c \
            -Iport/setup -Iport/sys -Iport/rcheevos/include -I"$letters" -I/opt/sdl/include
    }
    case "$system" in
    windows)
        SOURCE_DATE_EPOCH=0 zig rc /i . -- port/setup/windows/setup.rc "$tmp/setup.res"
        libs="-lole32 -lshell32 -luuid -luser32"
        compile "$files/holmcross-setup.exe" "$tmp/setup.res" $libs
        compile "$out/Holmcross Setup.exe" "$tmp/setup.res" $libs -Wl,--subsystem,windows
        cp /opt/package/windows/SDL2.dll "$files/" ;;
    linux)
        compile "$out/holmcross-setup" -ldl -lm -lpthread
        cp /opt/package/linux/libSDL2-2.0.so.0 "$files/" ;;
    mac*)
        compile "$app/MacOS/holmcross-setup"
        cp -a /opt/package/mac/SDL2.framework "$app/Frameworks/"
        sed "s/@VERSION@/$version/" port/setup/mac/Info.plist > "$app/Info.plist"
        printf 'APPL????' > "$app/PkgInfo" ;;
    esac
    cp "$letters/font.ttf" "$tmp/letters.xz" "$files/"
    pack "$tools" "$files/tools.tar.xz" &
    pack "$tree" "$files/source.tar.xz"
    wait

    longest=$( { sed -n 's/^longest\t//p' "$tree/steps.txt"; ( cd "$tree" && find . -printf '%P\n'; cd "$tools" && find . -printf '%P\n' ) | awk '{ print length }'; } | sort -n | tail -1)
    {
        printf 'system\t%s\nversion\t%s\nlongest\t%d\ndisk\t%s\n' "$system" "$version" "$longest" "$(cat port/setup/room.txt | sed -n "s/^$system	//p")"
        for file in tools source; do printf 'archive\t%s\t%s\t%s\n' $file.tar.xz "$(stat -c %s "$files/$file.tar.xz")" "$(md5sum < "$files/$file.tar.xz" | cut -d' ' -f1)"; done
        case "$system" in
        mac*)   printf 'program\tbuild/port/wasm/mac/wildarms\tHolmcross.app/Contents/MacOS/Holmcross\n'
                printf 'finish\t/usr/bin/codesign\t--force\t--sign\t-\tHolmcross.app\n' ;;
        *)      printf 'program\tbuild/port/wasm/%s/wildarms%s\tHolmcross%s\n' $host "$exe" "$exe" ;;
        esac
    } > "$files/parts.txt"
    # README.txt has paragraphs that are for one system only, under a line that names it
    awk -v name="${system%%-*}" '/^\[.*\]$/ { skip = $0 != "[all]" && index( $0, name ) == 0; next } !skip' port/setup/README.txt > "$out/README.txt"
    cp -r "$tree/game/licences" "$files/licences" 2> /dev/null || cp -r "$tools/game/Holmcross.app/Contents/Resources/licences" "$files/licences"
    sh port/setup/licences.sh "$files/licences" "$TOOLS/zig"
    [ "$system" != windows ] || sed -i 's/\r*$/\r/' "$out/README.txt" "$files"/licences/*.txt
    case "$system" in mac*) rcodesign sign "$out/Holmcross Setup.app" ;; esac

    say "$system: the archive"
    name="Holmcross-setup-$system"
    if [ "$system" = windows ]; then
        rm -f "$to/$name.zip"; ln -s "$out" "$tmp/$name"; ( cd "$tmp" && zip -q -r -X "$to/$name.zip" "$name" )
    else
        tar czf "$to/$name.tar.gz" --owner=0 --group=0 --transform "flags=r;s|^$system|$name|" -C "$to" "$system"
    fi
    cat "$files/parts.txt"; ls -l "$out" "$files" "$to"; du -sm "$tools" "$tree" | sed "s|$tmp||"
    chmod -R u+w "$tmp/$system"; rm -rf "${tmp:?}/$system"
done

# the page for the downloads (PAGE.md), when all of them are there
cd "$to"
if [ "$(ls Holmcross-setup-{linux,mac,mac-intel}.tar.gz Holmcross-setup-windows.zip 2> /dev/null | wc -l)" = 4 ]; then
    say "the page"
    sha256sum Holmcross-setup-linux.tar.gz Holmcross-setup-windows.zip Holmcross-setup-mac.tar.gz Holmcross-setup-mac-intel.tar.gz > SHA256SUMS.txt
    sed -e '1,/-->/d' -e "s/@VERSION@/$version/g" -e '/^@SUMS@$/{r SHA256SUMS.txt
        d}' "$root/port/setup/PAGE.md" > PAGE.md
    for system in linux windows mac mac-intel; do
        sed -i "s/@SIZE $system@/$(stat -c %s Holmcross-setup-$system.??* | awk '{ printf "%.0f MB", $1 / 1000000 }')/" PAGE.md
    done
    ! grep -n '@[A-Z]' PAGE.md
    sed -n '/^| for/,/^$/p; /^## Checksums/,$p' PAGE.md
fi
