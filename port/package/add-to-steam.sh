#!/bin/sh
# Puts Wild Arms in the application menu, and so in Steam's list of programs under "Add a Non-Steam Game". SteamOS has
# a tool that adds it to the library at once. Run it again after moving this folder. It writes only wildarms.desktop.
here="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"
entry="${XDG_DATA_HOME:-$HOME/.local/share}/applications/wildarms.desktop"
mkdir -p "$(dirname "$entry")"
cat > "$entry" <<END
[Desktop Entry]
Type=Application
Name=Wild Arms
Exec="$here/wildarms"
Path=$here
Categories=Game;
Terminal=false
END
chmod +x "$here/wildarms" "$entry"
text="Wild Arms is in the application menu. In Steam: Games, Add a Non-Steam Game, tick Wild Arms."
if command -v steamos-add-to-steam > /dev/null && steamos-add-to-steam "$entry"; then
    text="Wild Arms has been passed on to Steam: look in the library under Non-Steam."
fi
echo "$text"
if command -v kdialog > /dev/null; then kdialog --title "Wild Arms" --msgbox "$text"; fi
