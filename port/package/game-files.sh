#!/bin/sh
# game-files.sh SYSTEM FOLDER -- all that a player gets beside the 64-bit program itself: SDL2, the text for the player, the licences, and what the system wants
#
# SYSTEM is linux, windows or mac; the program goes to FOLDER/Holmcross, Holmcross.exe or Holmcross.app/Contents/MacOS/Holmcross, which others do: the packages
# (make-linux64.sh, make-windows64.sh) and Setup's downloads (port/setup/make-setup.sh). In an image with /opt/package (Dockerfile64).
set -e
system="$1"; out="$2"
mkdir -p "$out"
licences="$out/licences"
[ "$system" != mac ] || licences="$out/Holmcross.app/Contents/Resources/licences"
sh port/package/licences.sh "$licences"
case "$system" in
linux)
    mkdir -p "$out/lib"
    cp /opt/package/linux/libSDL2-2.0.so.0 "$out/lib/"
    sh port/package/modding.sh "$out/modding"
    sed 's/32-bit C library/64-bit C library/' port/package/add-to-steam.sh > "$out/add-to-steam.sh"
    chmod +x "$out/add-to-steam.sh"
    sed -e '1s/$/. 64-bit program/' -e 's/ It needs the 32-bit libraries that Steam needs\.//' port/package/README.txt > "$out/README.txt"
    ;;
windows)
    cp /opt/package/windows/SDL2.dll "$out/"
    sh port/package/modding.sh "$out/modding"
    sed -i 's/$/\r/' "$out/modding/MODDING.txt"
    cp /opt/package/windows/zig.txt /opt/package/windows/mingw-w64.txt "$licences/"
    cat >> "$licences/README.txt" <<'END'
mingw-w64.txt       mingw-w64: the program's start and its way to Windows' own libraries, in the program
zig.txt             zig 0.17.1, the compiler of the program: some functions of its own are in it
END
    for text in "$licences"/*.txt; do sed -i 's/\r*$/\r/' "$text"; done
    sed 's/$/\r/' port/package/README-windows.txt > "$out/README.txt"
    ;;
mac)
    app="$out/Holmcross.app/Contents"
    mkdir -p "$app/MacOS" "$app/Frameworks"
    cp -a /opt/package/mac/SDL2.framework "$app/Frameworks/"
    sed "s/@VERSION@/$(sh port/package/version.sh)/" port/package/mac/Info.plist > "$app/Info.plist"
    printf 'APPL????' > "$app/PkgInfo"
    sed '/^Making the app/,/^$/d' port/package/README-mac.txt > "$out/README.txt"
    cp "$out/README.txt" "$app/Resources/"
    sh port/package/modding.sh "$app/Resources/modding"
    ;;
*)  echo "which system?" >&2; exit 2 ;;
esac
