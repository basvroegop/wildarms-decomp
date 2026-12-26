#!/bin/bash
# make-mac.sh -- puts what a Mac needs to make "Holmcross.app" in build/port/wildarms-mac.tar.gz: the C code of the 64-bit program, SDL2 for a Mac, the script
#
# After make -C port WASM=1:   WILDARMS_IMAGE=wildarms-mac port/pk port/package/make-mac.sh compile    (what "make-app.sh --ready" takes)
#                              WILDARMS_IMAGE=wildarms-package64 port/pk port/package/make-mac.sh
# On the Mac: unpack it, then ./make-app.sh (port/README.md, "On a Mac"). The archive has the game's code in it, made from your own disc: do not pass it on.
set -e
cd "$(dirname "$0")/../.."
if [ "$1" = compile ]; then
    for kind in aarch64 x86_64; do
        more=; [ $kind = x86_64 ] && more=-msse4.1                  # see port/wasm/host.mk
        make -C port WASM=1 HOST=mac HOST_CC="zig cc -target $kind-macos.11.0 $more" HOST_OUT="build/port/wasm/mac-$kind" -j"${JOBS:-6}"
    done
    python3 port/tools/fatmac.py build/port/wasm/mac-ready build/port/wasm/mac-aarch64/wildarms build/port/wasm/mac-x86_64/wildarms
    exit
fi

folder="$(mktemp -d)"
out="$folder/wildarms-mac"
mkdir -p "$out/build/port/wasm" "$out/port/sys" "$out/port/wasm" "$out/port/tests" "$out/ready"
cp -r build/port/wasm/c build/port/wasm/include "$out/build/port/wasm/"
cp port/names.txt "$out/port/"                                      # for the scripted player of check.sh: where the game's variables are
cp -r port/wasm/outside port/wasm/host.mk "$out/port/wasm/"
cp port/sys/http.c port/sys/nettext.c port/sys/net.h port/sys/sdl.h port/sys/places.h "$out/port/sys/"
cp port/tests/newgame.play port/tests/names.play "$out/port/tests/"
mkdir -p "$out/port/package" && cp -r port/package/mac "$out/port/package/"
sed -i "s/@VERSION@/$(sh port/package/version.sh)/" "$out/port/package/mac/Info.plist"
mv "$out"/port/package/mac/make-app.sh "$out"/port/package/mac/check.sh "$out"/port/package/mac/try-window.sh "$out/"
cp port/package/README-mac.txt "$out/README.txt"
sh port/package/modding.sh "$out/modding"
cp -a /opt/package/mac/SDL2.framework "$out/"
sh port/package/licences.sh "$out/licences"
cp build/port/wasm/mac-ready "$out/ready/wildarms"
chmod +x "$out/make-app.sh" "$out/check.sh" "$out/try-window.sh" "$out/ready/wildarms"

# what the program says and plays here, for the Mac to compare
program="$PWD/build/port/wasm/x86-64/wildarms"
"$program" --state-parts > "$out/port/package/mac/parts.txt"
export WILDARMS_DISC="$PWD/disc/Wild Arms (USA).bin"
. port/package/mac/runs.sh
played="$folder/played"
mkdir "$played" && ln -s "$out/port" "$played/port"
( cd "$played" && runs "$program" && find . \( -name '*.png' -o -name '*.wav' \) | sort | xargs sha256sum > "$out/port/package/mac/sums.txt" )
wc -l "$out/port/package/mac/sums.txt"

tar czf build/port/wildarms-mac.tar.gz -C "$folder" wildarms-mac
rm -r "$folder"
ls -l build/port/wildarms-mac.tar.gz
