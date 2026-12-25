#!/bin/sh
# speed.sh -- what drawing costs at each resolution: milliseconds a frame, usual and at most, without a window
#
#     port/pk port/tests/speed.sh                       here
#     port/tests/speed.sh pack                          makes build/port/wildarms-speed.tar.gz for another machine
#     ./speed.sh "/path/to/Wild Arms (USA).bin"         there, in the unpacked folder: about two minutes
#
# Every scene runs as fast as it can, one after another, twice; the better one counts. REAL=1 runs them once at the game's own
# pace, each for 2400 frames at most, about eleven minutes: a processor that saves power is slower then, and that is what a player has.
# ASPECT=16:9 (or 16:10, or 3440x1440 for a screen's) measures a wider picture.
# OPTIONS="--fill-strips" gives the program any option more. With --sixty among them there is a line for the pictures between of a battle.
# PROGRAM=build/port/wasm/x86-64/wildarms measures the 64-bit program. SCENES="field guardian" picks some of field, menus, flight, battle, guardian, FACTORS="3" some of the resolutions. Nothing else should run beside it.
# The pack holds the program, the names of the matching build, and saves: for your own machines only.
if [ "$1" = pack ]; then
    cd "$(dirname "$0")/../.." || exit 1
    tar czf build/port/wildarms-speed.tar.gz --transform='s,^port/tests/speed.sh$,speed.sh,;s,^,wildarms-speed/,' \
        port/tests/speed.sh $(find port/tests -name '*.play') build/port/wildarms build/boot.elf build/opening.elf \
        build/main.elf build/ut0.elf build/port/cards/SCEVMC0-SCUS94608.mcd build/port/cards/wild-arms.14496.mcd \
        build/port/cards/wild-arms.14504.mcd && ls -l build/port/wildarms-speed.tar.gz
    exit
fi
[ -e build/port/wildarms ] || cd "$(dirname "$0")" || exit 1
work=$(mktemp -d) || exit 1
trap 'rm -rf "$work"' EXIT
cards=build/port/cards
case $ASPECT in
*x*) shape="--aspect=screen --screen=$ASPECT";;
*)   shape="--aspect=${ASPECT:-4:3}";;
esac
same="port/tests/settings/same.play,slot=12,seed=1,every=0,name=$work/a"
one() {     # SCENE FACTOR DISC: "usual most"
    case $1 in
    field)    card=wild-arms.14496.mcd; play="$same,scene=1";;
    menus)    card=wild-arms.14496.mcd; play="$same,scene=3";;
    battle)   card=wild-arms.14496.mcd; play="$same,scene=2";;
    flight)   card=wild-arms.14504.mcd; play="port/tests/vehicle.play,slot=6,kind=1,save=a,folder=$work";;
    guardian) card=SCEVMC0-SCUS94608.mcd
              play="port/tests/battle/action.play,slot=0,encounter=1,backdrop=1,who=0,kind=5,action=2,group=-2,target=-2"
              play="$play,force=2,picture=";;             # none: writing one takes time
    *)        echo "no scene $1" >&2; exit 2;;
    esac
    cp "$cards/$card" "$work/card.mcd"
    timeout 200 "${PROGRAM:-build/port/wildarms}" --headless --skip-intro $([ "$REAL" ] && echo --frames=2400 || echo --fast) --card1="$work/card.mcd" --card2=none \
        ${3:+--disc="$3"} --resolution="$2" $shape $OPTIONS --play="$play" > "$work/log" 2>&1
    end=$?
    [ $end = 0 ] || { tail -5 "$work/log" >&2; [ $end = 124 ] && echo "$1 at $2 x: not ready after 200 seconds" >&2; exit 1; }
    sed -n "s/.*between: /    between at $2 x: /p" "$work/log" >> "$work/between"
    sed -n 's/.*drawing: \([0-9.]*\) ms a frame, \([0-9.]*\) ms at most.*/\1 \2/p' "$work/log"
}
echo "$(sed -n 's/^model name.*: //p' /proc/cpuinfo | head -1)${REAL:+, at the pace of the game}${ASPECT:+, $ASPECT}"
line="scene    "
for factor in ${FACTORS:-1 2 3 4}; do
    line="$line$(printf '%9s x  ' "$factor")"
done
echo "$line   (ms a frame, usual / most)"
for scene in ${SCENES:-field menus flight battle guardian}; do
    line=$(printf '%-9s' "$scene")
    for factor in ${FACTORS:-1 2 3 4}; do
        best=$({ one "$scene" $factor "$1" && { [ "$REAL" ] || one "$scene" $factor "$1"; }; } | sort -n | head -1)
        [ "$best" ] || { echo "$scene at $factor x failed" >&2; exit 1; }
        line="$line$(printf '%6s /%5s' $best)"
    done
    echo "$line"
    cat "$work/between"
    rm "$work/between"
done
