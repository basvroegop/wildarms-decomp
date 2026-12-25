#!/bin/sh
# battle60.sh -- "Battles at 60" on a player's machine: a battle in the real window at the game's own pace, at 1 x, 2 x and 3 x
#
#     port/tests/battle60.sh pack                       makes build/port/wildarms-battle60.tar.gz for another machine
#     ./battle60.sh "/path/to/Wild Arms (USA).bin"      there, in the unpacked folder: two minutes
#
# Leave the window alone, and nothing over it. For each resolution it says how many pictures a second were shown in the battle, how many of those
# between came in time, late (a vertical blank later) or not at all, what the game's own and those between took, and how fast the
# processor's cores ran meanwhile. The player's saves and settings are not touched: it has a card and a home of its own, in a folder
# that goes away at the end; the logs stay in ./battle60-logs.
# FACTORS="1 3" picks some of the resolutions, OPTIONS gives the program any option more, SECONDS_EACH the length of a battle (33 at most: then it is won).
# The pack holds the program, its SDL2 when the package for Linux is there, the names of the matching build and saves: for your own machines only.
if [ "$1" = pack ]; then
    cd "$(dirname "$0")/../.." || exit 1
    work=$(mktemp -d) && to=$work/wildarms-battle60 && mkdir "$to" || exit 1
    tar cf - $(find port/tests -name '*.play') build/boot.elf build/opening.elf build/main.elf build/ut0.elf build/port/cards/wild-arms.14496.mcd \
        | tar xf - -C "$to"
    cp port/tests/battle60.sh build/port/wildarms "$to"
    # SDL2 lies in lib/ beside the program, as in the package
    [ ! -f build/port/wildarms-linux.tar.gz ] || tar xzf build/port/wildarms-linux.tar.gz -C "$to" --strip-components=1 wildarms-linux/lib
    tar czf build/port/wildarms-battle60.tar.gz -C "$work" wildarms-battle60
    rm -r "$work"
    ls -l build/port/wildarms-battle60.tar.gz
    exit
fi
cd "$(dirname "$0")" || exit 1
[ -f "$1" ] || { echo "usage: $0 \"/path/to/Wild Arms (USA).bin\"" >&2; exit 2; }
work=$(mktemp -d) || exit 1
trap 'rm -rf "$work"' EXIT
mkdir -p battle60-logs
# over ssh nothing says where the screen is
export XDG_RUNTIME_DIR="${XDG_RUNTIME_DIR:-/run/user/$(id -u)}" DISPLAY="${DISPLAY:-:0}"
[ -n "$XAUTHORITY" ] || [ ! -f "$HOME/.Xauthority" ] || export XAUTHORITY="$HOME/.Xauthority"
clocks() {      # one line each half a second: the fastest core and the average, in MHz
    while sleep 0.5; do
        cat /sys/devices/system/cpu/cpu[0-9]*/cpufreq/scaling_cur_freq 2>/dev/null \
            | awk '{ s += $1; if ($1 > m) m = $1 } END { if (NR) printf "%d %d\n", m / 1000, s / NR / 1000 }'
    done
}
echo "$(sed -n 's/^model name.*: //p' /proc/cpuinfo | head -1), governor $(cat /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor 2>/dev/null)," \
    "$(cat /sys/devices/system/cpu/cpu0/cpufreq/energy_performance_preference 2>/dev/null)"
for factor in ${FACTORS:-1 2 3}; do
    cp build/port/cards/wild-arms.14496.mcd "$work/card.mcd"
    log=battle60-logs/$factor.txt
    clocks > "$work/clocks" & watch=$!
    HOME="$work" XDG_DATA_HOME="$work" XDG_CONFIG_HOME="$work" timeout 100 ./wildarms --disc="$1" --skip-intro --window --settings=none --volume=0 --log=sys,win \
        --card1="$work/card.mcd" --card2=none --resolution="$factor" --sixty --aspect=16:10 --fill-strips --small-map=upperright --buttons=deck \
        --quick-battle --frames=$(( 320 + 30 * ${SECONDS_EACH:-33} )) $OPTIONS --play=port/tests/deck/battle.play,slot=9 > "$log" 2>&1
    end=$?
    kill $watch
    # with SDL2 beside it the program writes a log of its own, in its folder
    for own in "$work"/*/log.txt; do [ ! -f "$own" ] || { cat "$own" >> "$log"; rm "$own"; }; done
    [ $end = 0 ] || { tail -5 "$log" >&2; echo "$factor x: ended with $end" >&2; continue; }
    echo "== $factor x"
    awk '
        /rush: light again/ { battle = 1 }                              # the battle can be seen
        battle && /shown at/ {
            for (i = 1; i < NF; i++) if ($i == "blank") { b = $(i + 1); t = $(i + 4) + 0; break }
            if (n++) { d = b - last; if (d == 1) one++; else if (d == 2) two++; else more++ } else from = t
            last = b; to = t
        }
        battle && /a picture between, late/ { late++ }
        battle && /a picture between$/ { early++ }
        battle && /the game.s took/ {                                   # with a picture between, or without for want of time
            for (i = 1; i < NF; i++) { if ($i == "between:" && $(i + 2) ~ /^microseconds/) between[c++] = $(i + 1); if ($i == "took") own[o++] = $(i + 1) + 0 }
        }
        battle && /between: [0-9]* pictures/ { left = $0; sub(/.*own; /, "", left); sub(/,.*/, "", left) }
        /pictures: [0-9]* shown/ { all = $0; sub(/.*pictures: /, "", all) }
        function sorted(a, n,   i, j, t) { for (i = 1; i < n; i++) { t = a[i]; for (j = i - 1; j >= 0 && a[j] > t; j--) a[j + 1] = a[j]; a[j + 1] = t } }
        function times(what, a, c) { sorted(a, c)
            printf "  %s: %.1f ms usually, %.1f for one in ten, %.1f at most\n", what, a[int(c / 2)] / 1000, a[int(c * 0.9)] / 1000, a[c - 1] / 1000 }
        END {
            if (n < 2) { print "  no pictures of a battle"; exit }
            printf "  %.1f pictures a second in the battle; %d a vertical blank after the one before, %d two, %d more\n", (n - 1) * 1e6 / (to - from), one, two, more
            printf "  between: %d in time, %d late, %s\n", early, late, left
            if (o) times("the game'"'"'s own", own, o)
            if (c) times("those between", between, c)
            print "  the whole run: " all
        }' "$log"
    grep -c "come late from now" "$log" | sed 's/^/  changes to late pictures: /'
    # without the seconds before the battle
    tail -n +14 "$work/clocks" | awk '{ m += $1; a += $2; if ($1 > t) t = $1; if (NR == 1 || $1 < l) l = $1 }
        END { if (NR) printf "  the fastest core: %d MHz on the average (%d to %d); all of them: %d MHz\n", m / NR, l, t, a / NR }'
    grep -q . "$work/clocks" || echo "  no clock of the processor to be read"
done
echo "logs: $PWD/battle60-logs"
