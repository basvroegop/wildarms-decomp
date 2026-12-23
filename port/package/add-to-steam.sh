#!/bin/sh
# Puts Wild Arms in the application menu, and so in Steam's list of programs under "Add a Non-Steam Game". SteamOS has
# a tool that adds it to the library at once. Run it again after moving this folder. It writes only wildarms.desktop.
here="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"
entry="${XDG_DATA_HOME:-$HOME/.local/share}/applications/wildarms.desktop"

say() {
    echo "$1"
    if [ -n "$DISPLAY$WAYLAND_DISPLAY" ] && command -v kdialog > /dev/null; then kdialog --title "Wild Arms" --msgbox "$1"; fi
}

chmod +x "$here/wildarms"
wrong="$("$here/wildarms" --check 2>&1 > /dev/null)"
case $? in
    0) ;;
    126|127) say "Wild Arms cannot start here: the system has no 32-bit C library (glibc), or this folder may hold no programs.
$wrong"
        exit 1 ;;
    *)  say "$(echo "$wrong" | sed -n '/STOP /,/^    0x/{s/.*STOP //;/^    0x/d;p}')"
        exit 1 ;;
esac

# the desktop entry's own rules for special characters in a path
path="$(printf '%s' "$here" | sed 's/\\/\\\\/g')"
command="$(printf '%s' "$here" | sed 's/\\/\\\\\\\\/g; s/["`$]/\\\\&/g; s/%/%%/g')"
mkdir -p "$(dirname "$entry")"
cat > "$entry" <<END
[Desktop Entry]
Type=Application
Name=Wild Arms
Exec="$command/wildarms"
Path=$path
Categories=Game;
Terminal=false
END
chmod +x "$entry"
if command -v steamos-add-to-steam > /dev/null && steamos-add-to-steam "$entry"; then
    say "Wild Arms has been passed on to Steam: look in the library under Non-Steam."
else
    say "Wild Arms is in the application menu. In Steam: Games, Add a Non-Steam Game, tick Wild Arms."
fi
