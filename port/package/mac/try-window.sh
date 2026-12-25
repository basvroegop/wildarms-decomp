#!/bin/bash
# try-window.sh [DISC] -- opens the app as the Finder does, lets it play the logos and the film for 40 seconds, tells it to end, and shows what its log says
#
# Somebody has to be logged in at the screen, and will see and hear it. Without DISC the app looks for the disc image itself (README.txt).
cd "$(dirname "$0")" || exit 1
app="$PWD/Holmcross.app"
log="$HOME/Library/Application Support/Wild Arms/log.txt"
program="$app/Contents/MacOS/Holmcross"
[ -d "$app" ] || { echo "first: ./make-app.sh"; exit 2; }
disc=()
[ -n "$1" ] && disc=(--env "WILDARMS_DISC=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")")

rm -f "$log"
open -n "${disc[@]}" "$app" || exit 1
sleep 40
pkill -TERM -f "$program" || echo "it is not running any more"
sleep 2
[ -f "$log" ] || { echo "NO LOG: it has not come to its own beginning (Console.app, Crash Reports)"; exit 1; }
grep -E 'window:|sound|controller|rows:|STOP|^    |told to end|port end|drawing:|pictures:' "$log" | cut -c1-200

shown="$(sed -n 's/.*pictures: \([0-9]*\) shown.*/\1/p' "$log")"
echo
if grep -q STOP "$log"; then
    echo "NOT GOOD: it has stopped."
elif [ "${shown:-0}" -lt 700 ]; then
    echo "NOT GOOD: only ${shown:-0} pictures in 40 seconds; some 1100 there should be."
elif ! grep -q 'sound: coreaudio' "$log"; then
    echo "NOT GOOD: no sound."
else
    echo "Good. (On the PC some 10 pictures of the 1100 come at an uneven pace, more when it is busy with other things.)"
    exit 0
fi
echo "The whole log: $log"
exit 1
