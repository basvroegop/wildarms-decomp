#!/bin/sh
# tour.sh -- visits every entrance of every map: the places the maps' own scripts go to, from the listings that
# `tools/dk make maps` writes to build/maps/. Every visit is a run of its own, eight at a time, from the same save.
#
#     port/pk [env FRAMES=600 LIMIT=60] port/tests/tour.sh IMAGE SLOT
#
# At every entrance the exploring player walks for FRAMES frames. Two pictures in build/port/shots/tour: mMAP-X-Z-a.png
# after a second and -b.png at the end.
card=$1
slot=$2
out=build/port/shots/tour
mkdir -p "$out"
export card slot out
# a direction can be negative; -2 and 65534 stand for the leader's own direction and place
grep -ohE 'GoTo [0-9]+, [0-9]+, [0-9]+, -?[0-9]+' build/maps/map*.txt | tr -d ',' | sort -u -k2,2n -k3,3n -k4,4n |
    awk '$2 < 128 && $3 < 65534 && $4 < 65534 { print $2, $3, $4, $5 < 0 ? 0 : $5 }' | xargs -P 8 -n 4 sh -c '
    name=$out/m$0-$1-$2
    cp "$card" "$name.mcd"
    timeout ${LIMIT:-60} build/port/wildarms --skip-intro --headless --fast --card1="$name.mcd" --card2=none \
        --play="port/tests/tour.play,slot=$slot,toMap=$0,toX=$1,toZ=$2,toDir=$3,frames=${FRAMES:-600}" \
        $OPTIONS > "$name.log" 2>&1
    end=$?
    rm "$name.mcd"
    echo "map $0 at $1, $2: exit $end $(grep "STOP\|play: .*:" "$name.log" | tail -1)"
    ' | sort -k2n -k4n
