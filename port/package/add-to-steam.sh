#!/bin/sh
# Puts Holmcross in the application menu, and so in Steam's list of programs under "Add a Non-Steam Game". SteamOS has
# a tool that adds it to the library at once. Run it again after moving this folder. It writes only one .desktop file.
#
# Before it was called Holmcross its entry was "Wild Arms", in wildarms.desktop. There is never a second entry beside such a one, and one that starts another
# copy of the game stays as it is, in the menu and in Steam. With --quiet it opens no box: Setup shows what it says.
here="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"
data="${XDG_DATA_HOME:-$HOME/.local/share}"
program="$here/Holmcross"
[ -f "$program" ] || program="$here/wildarms"              # in the package for tests
entry="$data/applications/holmcross.desktop"
old="$data/applications/wildarms.desktop"
[ -f "$old" ] && entry="$old"

quiet="$1"

say() {
    echo "$1"
    if [ "$quiet" != --quiet ] && [ -n "$DISPLAY$WAYLAND_DISPLAY" ] && command -v kdialog > /dev/null; then kdialog --title "Holmcross" --msgbox "$1"; fi
}

chmod +x "$program"
wrong="$("$program" --check 2>&1 > /dev/null)"
case $? in
    0) ;;
    126|127) say "Holmcross cannot start here: the system has no 32-bit C library (glibc), or this folder may hold no programs.
$wrong"
        exit 1 ;;
    *)  say "$(echo "$wrong" | sed -n '/STOP /,/^    /{s/.*STOP //;/^    /d;p}')"
        exit 1 ;;
esac

# the desktop entry's own rules for special characters in a path
path="$(printf '%s' "$here" | sed 's/\\/\\\\/g')"
command="$(printf '%s' "$program" | sed 's/\\/\\\\\\\\/g; s/["`$]/\\\\&/g; s/%/%%/g')"

# another copy of the game that is still there has the entry
if [ -f "$entry" ] && ! grep -qxF "Exec=\"$command\"" "$entry"; then
    other="$(sed -n 's/^Path=//p' "$entry" | sed 's/\\\\/\\/g')"
    if [ "$other" != "$here" ] && { [ -f "$other/wildarms" ] || [ -f "$other/Holmcross" ]; }; then
        say "The application menu has an entry for the game already, which starts the copy in
$other
It stays as it is. To have this copy instead, delete that entry and run this again:
$entry"
        exit 0
    fi
fi
mkdir -p "$(dirname "$entry")"
cat > "$entry" <<END
[Desktop Entry]
Type=Application
Name=Holmcross
Comment=Wild Arms (USA), a native port
Exec="$command"
Path=$path
Categories=Game;
Terminal=false
END
chmod +x "$entry"

# Steam's own list of programs that are not from Steam: names and paths lie in it as they are
inSteam() { for list in "$data"/Steam/userdata/*/config/shortcuts.vdf "$HOME"/.steam/steam/userdata/*/config/shortcuts.vdf; do [ -f "$list" ] && grep -qaF "$1" "$list" && return 0; done; return 1; }
if inSteam "$program"; then
    say "Steam has this game in its library already: look under Non-Steam."
elif inSteam "Wild Arms" || inSteam "Holmcross"; then
    say "Steam has an entry for the game already, which starts another copy; it stays as it is. To start this one with it: its Properties in Steam, Target:
\"$program\""
elif command -v steamos-add-to-steam > /dev/null && steamos-add-to-steam "$entry" > /dev/null 2>&1; then
    say "Holmcross has been passed on to Steam: look in the library under Non-Steam."
else
    say "Holmcross is in the application menu. In Steam: Games, Add a Non-Steam Game, tick Holmcross."
fi
