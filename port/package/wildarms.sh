#!/bin/sh
# Starts Wild Arms full screen (Steam: add this file as a non-Steam game). It finds your disc image, "Wild Arms (USA).bin", next to this
# file, in disc/ beside it, or through $WILDARMS_DISC. Extra options go to the program (--help lists them).
# Memory cards and the log are in ~/.local/share/wildarms/.
here="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"
data="${XDG_DATA_HOME:-$HOME/.local/share}/wildarms"
mkdir -p "$data"

say() {
    echo "$1" >&2
    if command -v kdialog > /dev/null; then kdialog --title "Wild Arms" --error "$1"
    elif command -v zenity > /dev/null; then zenity --error --title "Wild Arms" --text "$1"
    fi
}

disc=""
for file in "$WILDARMS_DISC" "$here"/*.bin "$here"/disc/*.bin; do
    # the size of track 1 of the American release
    if [ -f "$file" ] && [ "$(stat -L -c %s "$file")" = 637163856 ]; then disc="$file"; break; fi
done
if [ -z "$disc" ]; then
    say "No disc image found. Put \"Wild Arms (USA).bin\" (637163856 bytes) in $here"
    exit 1
fi

LD_LIBRARY_PATH="$here/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" WILDARMS_DISC="$disc" \
    "$here/wildarms" --window --fullscreen "$@" > "$data/log.txt" 2>&1
end=$?
if [ $end -ne 0 ]; then
    say "Wild Arms stopped (code $end). The log is $data/log.txt: $(tail -n 3 "$data/log.txt")"
fi
exit $end
