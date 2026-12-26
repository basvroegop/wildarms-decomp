#!/bin/bash
# make-app.sh -- makes "Holmcross.app" on a Mac, from the archive wildarms-mac.tar.gz (port/package/make-mac.sh)
#
#     ./make-app.sh              compiles the program here, for both kinds of Mac; needs Apple's command line tools (clang, make)
#     ./make-app.sh --ready      takes the program that a PC has compiled and is in the archive; needs nothing
#     ./make-app.sh --check DISC goes on with check.sh, which wants the disc image and shows whether this Mac plays the same game as the PC, to the dot
#     ./make-app.sh --sdl PATH   another SDL2 than the one in the archive: an SDL2.framework, or a folder with lib/libSDL2-2.0.0.dylib in it
#
# Nothing has to be installed, SDL2 neither: the app carries it with it. It writes in this folder only.
from="$PWD"
here="$(cd "$(dirname "$0")" && pwd)"
cd "$here" || exit 1
app="Holmcross.app"
ready= disc= sdl=SDL2.framework

whole() { case "$1" in /*) echo "$1" ;; *) echo "$from/$1" ;; esac; }
while [ $# -gt 0 ]; do
    case "$1" in
        --ready) ready=1 ;;
        --check) disc="$(whole "$2")"; shift ;;
        --sdl) sdl="$(whole "$2")"; shift ;;
        *) sed -n '2,10s/^#//p' "$0"; exit 2 ;;
    esac
    shift
done
say() { printf '\n== %s\n' "$1"; }
stop() { printf '\nSTOPPED: %s\n' "$1" >&2; exit 1; }

[ "$(uname)" = Darwin ] || stop "this is no Mac"
xattr -dr com.apple.quarantine . 2> /dev/null       # what came through a browser has it, and then nothing of it may run

say "This Mac: macOS $(sw_vers -productVersion), $(uname -m), $(sysctl -n machdep.cpu.brand_string), pages of $(sysctl -n hw.pagesize) bytes"
if [ -z "$ready" ] && ! xcode-select -p > /dev/null 2>&1; then
    ready=1
    echo "Apple's command line tools are not here (xcode-select --install gets them), so the program from the archive is taken."
fi
if [ -n "$ready" ]; then
    program=ready/wildarms
else
    say "Compiling, some minutes ($(clang --version | head -1))"
    begin=$(date +%s)
    make -f port/wasm/host.mk HOST=mac -j"$(sysctl -n hw.ncpu)" > make.log 2>&1 || { grep -v '^CC' make.log | tail -40; stop "it does not compile: all of it is in make.log. The program from the archive is another way: ./make-app.sh --ready"; }
    grep -i 'warning' make.log | sort -u | head
    program=build/port/wasm/mac/wildarms
    echo "done in $(( $(date +%s) - begin )) seconds"
fi

say "$app"
rm -rf "$app"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Frameworks" "$app/Contents/Resources"
cp "$program" "$app/Contents/MacOS/Holmcross"
framework="$app/Contents/Frameworks/SDL2.framework"
if [ -f "$sdl/Versions/A/SDL2" ]; then
    cp -R "$sdl" "$framework"
elif [ -f "$sdl/lib/libSDL2-2.0.0.dylib" ]; then                     # as Homebrew or "make install" has it: the same library in a framework's folders
    mkdir -p "$framework/Versions/A/Resources"
    cp -L "$sdl/lib/libSDL2-2.0.0.dylib" "$framework/Versions/A/SDL2"
    chmod u+w "$framework/Versions/A/SDL2"
    ln -s A "$framework/Versions/Current"
    ln -s Versions/Current/SDL2 "$framework/SDL2"
    ln -s Versions/Current/Resources "$framework/Resources"
    plutil -create xml1 "$framework/Versions/A/Resources/Info.plist"
    for entry in CFBundleIdentifier=org.libsdl.SDL2 CFBundleExecutable=SDL2 CFBundleName=SDL2 CFBundlePackageType=FMWK CFBundleVersion=2; do
        plutil -insert "${entry%%=*}" -string "${entry#*=}" "$framework/Versions/A/Resources/Info.plist"
    done
else
    stop "no SDL2 in $sdl: neither Versions/A/SDL2 nor lib/libSDL2-2.0.0.dylib"
fi
echo "SDL2 from $sdl, for: $(lipo -archs "$framework/Versions/A/SDL2" 2> /dev/null)"
cp -R licences "$app/Contents/Resources/"
cp README.txt "$app/Contents/Resources/"
cp -R modding "$app/Contents/Resources/"
cp port/package/mac/Info.plist "$app/Contents/"
printf 'APPL????' > "$app/Contents/PkgInfo"
plutil -lint "$app/Contents/Info.plist" || stop "a wrong Info.plist"
# A signature without a name: a Mac with Apple's processor runs nothing that has none. The framework keeps that of its makers, if it is still good.
codesign --verify "$framework" 2> /dev/null || codesign --force --sign - "$framework" || stop "SDL2 cannot be signed"
codesign --force --sign - "$app" || stop "the app cannot be signed"
codesign --verify --deep --strict --verbose=1 "$app" || stop "the signature is not good"
echo "for: $(lipo -archs "$app/Contents/MacOS/Holmcross" 2> /dev/null || file -b "$app/Contents/MacOS/Holmcross" | head -1)"

say "Does it start?"
kinds="$(uname -m)"
[ "$kinds" = arm64 ] && arch -x86_64 /usr/bin/true 2> /dev/null && kinds="arm64 x86_64"
for kind in $kinds; do
    # no window and no disc: the block of memory, the functions of the inside, its main()
    if arch -"$kind" "$app/Contents/MacOS/Holmcross" --state-parts > "parts-$kind.txt" 2> "start-$kind.log" && cmp -s "parts-$kind.txt" port/package/mac/parts.txt; then
        echo "$kind: yes"
    else
        head -40 "start-$kind.log"
        stop "$kind: no, or it says something else than on the PC (parts-$kind.txt)"
    fi
done

if [ -n "$disc" ]; then
    ./check.sh "$disc" || exit 1
fi
cat <<END

Ready. The app is in this folder: "$here/$app".
It wants the disc image, "Wild Arms (USA).bin" (637163856 bytes), beside it, or in
    $HOME/Library/Application Support/Wild Arms/disc/
Then: open "$app"
README.txt says what there should be to see, and where the log is.
END
