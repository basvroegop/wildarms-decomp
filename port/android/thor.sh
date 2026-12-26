#!/bin/bash
# thor.sh -- our app on a device of your own, by adb over Wi-Fi: send it, start it, and fetch what it says and shows
#
#     port/android/thor.sh COMMAND ...            in the image wildarms-apk (port/docker/Dockerfile.apk), after make-apk.sh and make-apk.sh zigtest
#
# On the device: Settings, About, tap the build number seven times; then Developer options, "Wireless debugging" on.
#
#     pair ADDRESS:PORT CODE    once: "Pair device with pairing code" shows the three. This port is only for pairing
#     connect ADDRESS:PORT      the address and port that "Wireless debugging" itself shows; another port after each time that it is switched on. It is remembered
#     look                      what the device is: Android, processors, memory, displays, controllers, warmth
#     install                   build/android/holmcross.apk, over an older one with the same key; the saves stay
#     disc [FILE]               sends the disc image to the app's folder (637 MB); without FILE the .bin in disc/
#     disc-inside [FILE]        the same to the app's inner folder, when the app says that it cannot read the first one
#     start [OPTION...]         starts the game, with options of the program ("--resolution=2") for this time
#     pictures [NAME]           what each of the displays shows, now: build/android/device/NAME-1.png, ...
#     away [SECONDS]            to the start screen and back after that time (10): the game has to go on where it was
#     log                       the logs of the app and what Android says of how it ended: build/android/device/, and the last lines here
#     saves                     fetches the memory cards, save states and settings
#     speed [FACTORS] [SCENES]  port/tests/speed.sh without a window, such as: speed "2 3" "field battle flight"
#     zigtest                   installs the little app that tries zig, starts it, and says how it ended
#     stop                      ends the game
#     remove                    fetches the saves, then takes away both of our apps and our folder for tests, with all that is in them
#     all                       install, disc, start, and after 20 seconds pictures and log
#
# Only our two apps (app.holmcross, app.holmcross.zigtest) and /data/local/tmp/holmcross are touched. The address, adb's key, the pictures and logs stay below build/, which is
# never committed. To take back what "pair" has given: Wireless debugging, the name of this computer, "Forget".
cd "$(dirname "$0")/../.." || exit 1
APP=app.holmcross; ZIGTEST=app.holmcross.zigtest; THERE=/sdcard/Android/data/$APP/files; TESTS=/data/local/tmp/holmcross
own=build/android/device; mkdir -p $own/adb
export HOME=$PWD/$own/adb ANDROID_USER_HOME=$PWD/$own/adb
say() { echo "$*" >&2; }
fail() { say "$*"; exit 1; }
device=$(cat $own/address 2>/dev/null)
a() { timeout "${LIMIT:-60}" adb -s "$device" "$@" < /dev/null; }
sh_() { a shell "$@"; }

reach() {
    [ "$device" ] || fail "first: thor.sh connect ADDRESS:PORT"
    [ "$(a get-state 2>/dev/null)" = device ] && return
    timeout 20 adb connect "$device" < /dev/null >&2
    [ "$(a get-state 2>/dev/null)" = device ] || fail "$device does not answer. Is Wireless debugging still on? Its port changes each time: thor.sh connect ADDRESS:PORT"
}

is_there() { sh_ pm path "$1" 2>/dev/null | grep -q ^package:; }

put() {     # APK: an older one with another key is not taken away, for the saves go with it
    [ -e "$1" ] || fail "no $1: port/android/make-apk.sh"
    LIMIT=300 a install -r "$1" || fail "not installed. INSTALL_FAILED_UPDATE_INCOMPATIBLE: the app there has another key; \"thor.sh remove\" fetches the saves and takes it away"
}

started() { sh_ am start -W -n "$APP/.Holmcross" | grep -i "status\|error\|TotalTime"; }

disc_file() {
    file=${1:-$(ls disc/*.bin 2>/dev/null | head -1)}
    [ -f "$file" ] || fail "no disc image: thor.sh disc FILE"
    [ "$(stat -Lc %s "$file")" = 637163856 ] || fail "$file is not track 1 of the American release: 637163856 bytes"
}

fetch() {   # what of the app's folder, to where
    mkdir -p "$2"
    LIMIT=300 a pull "$THERE/$1" "$2/" 2>&1 | tail -1
}

what=$1; shift
case $what in
pair)
    [ $# = 2 ] || fail "thor.sh pair ADDRESS:PORT CODE"
    timeout 60 adb pair "$1" "$2" < /dev/null
    ;;
connect)
    [ $# = 1 ] || fail "thor.sh connect ADDRESS:PORT"
    echo "$1" > $own/address; device=$1
    reach; echo "connected"
    ;;
look)
    reach
    sh_ 'for i in ro.product.manufacturer ro.product.model ro.soc.model ro.build.version.release ro.build.version.sdk ro.product.cpu.abilist; do echo "$i: $(getprop $i)"; done
        echo "pages: $(getconf PAGE_SIZE)"; uname -r; cat /sys/devices/system/cpu/cpu*/cpufreq/cpuinfo_max_freq | sort -n | uniq -c; grep "MemTotal\|MemAvailable" /proc/meminfo; df -h /data | tail -1
        dumpsys SurfaceFlinger --display-id; dumpsys display | grep -o "DisplayDeviceInfo{.*" | cut -c1-400; dumpsys input | grep -A8 "Joystick\|Gamepad\|Controller" | head -40; dumpsys thermalservice | grep "mName=" | head -12' \
        | tee $own/look.txt
    ;;
install)
    reach; put build/android/holmcross.apk
    # the app itself makes its folder, so that it is its own
    started; sleep 3; sh_ am force-stop $APP
    sh_ ls -ld "$THERE/disc" || fail "the app has not made its folder: thor.sh log"
    ;;
disc)
    reach; disc_file "$1"
    is_there $APP || fail "first: thor.sh install"
    LIMIT=1800 a push "$file" "$THERE/disc/" || exit 1
    sh_ "chmod 644 $THERE/disc/*; ls -l $THERE/disc"
    ;;
disc-inside)
    reach; disc_file "$1"
    timeout 1800 adb -s "$device" shell "run-as $APP sh -c 'cat > files/disc.bin'" < "$file" || exit 1
    sh_ "run-as $APP ls -l files/disc.bin"
    ;;
start)
    reach; is_there $APP || fail "first: thor.sh install"
    sh_ am force-stop $APP
    inside=$(sh_ "run-as $APP ls files/disc.bin" 2>/dev/null)
    [ "$inside" ] && set -- "$@" "--disc=/data/user/0/$APP/files/disc.bin"
    if [ $# != 0 ]; then
        printf '%s\n' "$@" > $own/arguments.txt
        a push $own/arguments.txt "$THERE/arguments.txt" > /dev/null || exit 1
    fi
    started
    ;;
pictures)
    reach; n=0
    for id in $(sh_ dumpsys SurfaceFlinger --display-id | sed -n 's/^Display \([0-9]*\) .*/\1/p'); do
        n=$((n + 1)); file=$own/${1:-now}-$n.png
        a exec-out screencap -d "$id" -p > "$file"
        echo "$file: $(stat -c %s "$file") bytes, display $id"
    done
    [ $n != 0 ] || fail "no display found"
    ;;
away)
    reach; before=$(sh_ pidof $APP)
    [ "$before" ] || fail "the game does not run"
    sh_ input keyevent KEYCODE_HOME; sleep "${1:-10}"; started; sleep 3
    [ "$(sh_ pidof $APP)" = "$before" ] && echo "the same process goes on" || echo "WRONG: it is another process, or none"
    a exec-out cat "$THERE/wildarms/log.txt" | grep "seen\|stood still\|made anew" | tail -8
    ;;
log)
    reach
    for file in start.txt wildarms/log.txt wildarms/log-previous.txt; do a pull "$THERE/$file" $own/ > /dev/null 2>&1; done
    uid=$(sh_ pm list packages -U $APP | sed -n "s/^package:$APP uid:\([0-9]*\).*/\1/p" | head -1)
    a logcat -d -v time --uid="$uid" > $own/logcat.txt 2>/dev/null || a logcat -d -v time Holmcross:V SDL:V SDLThread:V ZigTest:V '*:S' > $own/logcat.txt
    sh_ dumpsys activity exit-info $APP > $own/ended.txt
    for file in start.txt log.txt logcat.txt ended.txt; do echo "== $own/$file"; tail -n 25 "$own/$file"; done
    ;;
saves)
    reach; fetch wildarms "$own/saves-$(date +%Y%m%d-%H%M%S)"
    ;;
speed)
    reach; work=$own/speed
    rm -rf $work; mkdir -p $work/build/port/cards $work/port
    cp build/port/wasm/android/wildarms $work/build/port/ || exit 1
    cp build/port/cards/SCEVMC0-SCUS94608.mcd build/port/cards/wild-arms.14496.mcd build/port/cards/wild-arms.14504.mcd $work/build/port/cards/
    cp port/names.txt $work/port/; cp port/tests/speed.sh $work/
    find port/tests -name '*.play' | cpio -pdm --quiet $work
    sh_ rm -rf $TESTS
    LIMIT=300 a push $work $TESTS > /dev/null || exit 1
    disc=$(sh_ "ls $THERE/disc/*.bin" | head -1)
    LIMIT=3000 a shell "cd $TESTS && chmod 755 build/port/wildarms && mkdir -p tmp && TMPDIR=$TESTS/tmp FACTORS='${1:-1 2 3}' SCENES='$2' sh speed.sh '$disc'" 2>&1 | tee $own/speed.txt
    sh_ "rm -rf $TESTS; dumpsys thermalservice | grep mName= | head -4"
    rm -rf $work
    ;;
zigtest)
    reach; put build/android/zigtest.apk
    sh_ "am force-stop $ZIGTEST; rm -f /sdcard/Android/data/$ZIGTEST/files/result.txt; am start -W -n $ZIGTEST/.ZigTest" | grep -i "status\|error"
    for i in $(seq 60); do
        sleep 5
        said=$(sh_ cat /sdcard/Android/data/$ZIGTEST/files/result.txt 2>/dev/null)
        case $said in *PASS*|*FAIL*) break;; esac
        sh_ pidof $ZIGTEST > /dev/null || { said="$said"$'\n'"FAIL: the app has ended"; break; }
    done
    echo "$said" | tee $own/zigtest.txt
    # what Android has refused, if anything
    a logcat -d -v time | grep "avc: *denied.*$ZIGTEST\|avc: *denied.*libzig" | tail -20 | tee -a $own/zigtest.txt
    case $said in *PASS*) ;; *) exit 1;; esac
    ;;
stop)
    reach; sh_ am force-stop $APP
    ;;
remove)
    reach
    if is_there $APP; then
        fetch wildarms "$own/saves-$(date +%Y%m%d-%H%M%S)"
        a uninstall $APP
    fi
    is_there $ZIGTEST && a uninstall $ZIGTEST
    sh_ rm -rf $TESTS
    ;;
all)
    me=port/android/thor.sh
    $me install && $me disc && $me start && sleep 20 && $me pictures start; $me log
    ;;
*)
    sed -n '2,/^# never/p' "$0" | sed 's/^# \{0,1\}//'
    exit 2
    ;;
esac
