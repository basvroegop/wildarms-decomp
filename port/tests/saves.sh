#!/bin/sh
# saves.sh -- plays a script from every save of a folder of card images, eight at a time, and lists how each run ended.
#
#     port/pk port/tests/saves.sh SCRIPT [FOLDER [OUTPUT [NAME=VALUE,...]]]
#
# The script gets slot=N and save=IMAGE_NUMBER * 100 + N. Every run has its own copy of the image. Messages and pictures
# $OPTIONS adds options, $LIMIT is the seconds a run may take. Messages and pictures
# go to OUTPUT (build/port/shots/saves): save data and pictures are the user's and never go into git.
script=$1
cards=${2:-build/port/cards}
out=${3:-build/port/shots/saves}
extra=${4:+,$4}
mkdir -p "$out"
number=0
for card in "$cards"/*.mcd; do
    number=$((number + 1))
    python3 port/tools/cards.py list "$card" | sed -n 's/.*WILDARM\([0-9A-F]\) .*/\1/p' | while read -r slot; do
        echo "$card" "$((0x$slot))" "$number"
    done
done | xargs -P 8 -n 3 sh -c '
    out=$0; script=$1; extra=$2; card=$3; slot=$4; save=$(($5 * 100 + $4))
    cp "$card" "$out/$save.mcd"
    timeout ${LIMIT:-50} build/port/wildarms --skip-intro --headless --fast --card1="$out/$save.mcd" --card2=none \
        --play="$script,slot=$slot,save=$save$extra" $OPTIONS > "$out/$save.log" 2>&1
    end=$?
    grep -v "stub\|drawing:\|picture\|end after" "$out/$save.log" > "$out/$save.short"
    echo "$save $(basename "$card") slot $slot: exit $end, $(sed -n "s/.*end after \([0-9]* frames\).*/\1/p" "$out/$save.log")" \
        "$(grep "STOP\|play: .*:" "$out/$save.log" | tail -1)"
' "$out" "$script" "$extra" | sort -n
