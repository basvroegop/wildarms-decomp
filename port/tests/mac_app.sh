#!/bin/bash
# mac_app.sh -- port/package/mac/make-app.sh and check.sh, from the archive to the app, on Linux: with small stand-ins for the commands that only a Mac has
#
# After port/package/make-mac.sh, in the image with clang, and with room in /dev/shm (port/README.md, "On a Mac"):
#     port/tests/mac_app.sh
# It shows mistakes in the scripts and in the makefile, not whether a Mac is content with the app. The stand-in for clang leaves out Apple's options and compiles for Linux.
work="$PWD"
place="$(mktemp -d)"
mkdir "$place/bin" "$place/my place"
stand_in() { printf '#!/bin/bash\n%s\n' "$2" > "$place/bin/$1"; chmod +x "$place/bin/$1"; }
stand_in uname '[ "$1" = -m ] && echo arm64 || echo Darwin'
stand_in sw_vers 'echo 0'
stand_in sysctl 'case "$2" in hw.ncpu) echo 6 ;; hw.pagesize) echo 16384 ;; *) echo "a stand-in" ;; esac'
stand_in xcode-select 'echo /'
stand_in xattr ''
stand_in lipo 'echo arm64 x86_64'
stand_in codesign 'echo "codesign $*"'
stand_in plutil '[ "$1" = -create ] && : > "$3"; echo "plutil $*"'
stand_in arch 'shift; [ "$1" = /usr/bin/true ] || exec "$@"'
stand_in shasum 'shift 2; exec sha256sum "$@"'
stand_in clang "words=()
while [ \$# -gt 0 ]; do
    case \"\$1\" in -arch) shift ;; -Xarch_x86_64 | -mmacosx*) ;; *) words+=(\"\$1\") ;; esac
    shift
done
exec $(command -v clang) -DPLAIN_POSIX \"\${words[@]}\" -ldl -Wno-unused-command-line-argument"
export PATH="$place/bin:$PATH" HOME="$place/home"

tar xzf build/port/wildarms-mac.tar.gz -C "$place/my place"
cd "$place/my place/wildarms-mac" || exit 1
failed=0
./make-app.sh --check "$work/disc/Wild Arms (USA).bin" || failed=1
mkdir -p other/lib && cp SDL2.framework/Versions/A/SDL2 other/lib/libSDL2-2.0.0.dylib       # as Homebrew has it
( cd other && ../make-app.sh --sdl . ) | grep -E 'SDL2 from|: yes|^Ready' || failed=1
[ -f "Wild Arms.app/Contents/Frameworks/SDL2.framework/SDL2" ] || { echo "--sdl: no SDL2 in the app"; failed=1; }
rm -r "$place"
[ $failed = 0 ] && echo "mac_app: ok" || echo "mac_app: WRONG"
exit $failed
