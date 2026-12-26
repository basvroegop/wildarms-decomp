#!/bin/bash
# thor.sh -- our app on a device of your own, by adb over Wi-Fi: send it, start it, and fetch what it says and shows
#
#     port/android/thor.sh COMMAND ...            in the image wildarms-apk (port/docker/Dockerfile.apk), after make-apk.sh and make-apk.sh zigtest
#
# On the device: Settings, About, tap the build number seven times; then Developer options, "Wireless debugging" on.
#
#     pair ADDRESS:PORT CODE    once. Tap "Pair device with pairing code": a small window opens with a code of six figures and an address with a port. These two are meant, and only
#                               while that window is open. The page "Wireless debugging" behind it shows the same address with ANOTHER port, which does not work here
#     connect [ADDRESS:PORT]    now that other one: the address and port on the page "Wireless debugging" itself. Another port after each time that it is switched on; remembered.
#                               Without them: looks itself for the port at the last address (up to some minutes; it stops at the first that answers). No new "pair" is needed for it
#     busy                      whether somebody is using the device, or has a game open that would be lost
#     look                      what the device is: Android, processors, memory, displays, controllers, warmth
#     install                   build/android/holmcross.apk, over an older one with the same key; the saves stay
#     disc [FILE]               sends the disc image to the app's folder (637 MB); without FILE the .bin in disc/
#     disc-inside [FILE]        the same to the app's inner folder, when the app says that it cannot read the first one
#     start [OPTION...]         starts the game, with options of the program ("--resolution=2") for this time; with options it begins anew, but for RESUME=1
#     pictures [NAME]           what each of the displays shows, now: build/android/device/NAME-1.png, ...
#     away [SECONDS]            to the start screen and back after that time (10): the game has to go on where it was
#     log                       the logs of the app and what Android says of how it ended: build/android/device/, and the last lines here
#     saves                     fetches the memory cards, save states and settings
#     speed [FACTORS] [SCENES]  port/tests/speed.sh without a window, such as: speed "2 3" "field battle flight"
#     zigtest                   installs the little app that tries zig, starts it, and says how it ended
#     end                       ends the game's process the way Android does it with an app that nobody sees: first "away", or press the start button
#     stop                      ends the app
#     adb ARGUMENT...           adb itself, for what is missing here
#     remove                    fetches the saves, then takes away both of our apps and our folder for tests, with all that is in them
#     all                       install, disc, start, and after 20 seconds pictures and log
#
# What would disturb somebody who is using the device asks first whether that is so ("busy"), and then does nothing: MINE=1 in front of the command when the device is yours now.
#
# Only our two apps (app.holmcross, app.holmcross.zigtest) and /data/local/tmp/holmcross are touched. The address, adb's key, the pictures and logs stay below build/, which is
# never committed. To take back what "pair" has given: Wireless debugging, the name of this computer, "Forget".
cd "$(dirname "$0")/../.." || exit 1
APP=app.holmcross; ZIGTEST=app.holmcross.zigtest; THERE=/sdcard/Android/data/$APP/files; TESTS=/data/local/tmp/holmcross
own=build/android/device; mkdir -p $own/adb
export HOME=$PWD/$own/adb ANDROID_USER_HOME=$PWD/$own/adb
# adb tells the device its key with the name of the computer behind it, and that is another one for each container: every "pair" was one more computer in the device's list
export LOGNAME=holmcross HOSTNAME=builder
say() { echo "$*" >&2; }
fail() { say "$*"; exit 1; }
device=$(cat $own/address 2>/dev/null)
a() { timeout "${LIMIT:-60}" adb -s "$device" "$@" < /dev/null; }
sh_() { a shell "$@"; }

# the ports that somebody listens at, of those that Android gives out by itself: one on each line
open_ports() {
    timeout 240 python3 - "$1" << 'END'
import asyncio, sys
async def look(port, few):
    async with few:
        try:
            _, writer = await asyncio.wait_for(asyncio.open_connection(sys.argv[1], port), 2)
            writer.close()
            print(port, flush=True)
        except (OSError, asyncio.TimeoutError):
            pass
async def main():
    few = asyncio.Semaphore(250)
    await asyncio.gather(*(look(port, few) for port in range(32768, 61000)))
asyncio.run(main())
END
}

reach() {
    [ "$device" ] || fail "first: thor.sh connect ADDRESS:PORT"
    [ "$(a get-state 2>/dev/null)" = device ] && return
    for _ in 1 2 3 4; do                # (now and then the first call is not heard)
        timeout 20 adb connect "$device" < /dev/null >&2
        [ "$(a get-state 2>/dev/null)" = device ] && return
        sleep 2
    done
    fail "$device does not answer. Is Wireless debugging still on? Its port changes each time: thor.sh connect ADDRESS:PORT"
}

is_there() { sh_ pm path "$1" 2>/dev/null | grep -q ^package:; }

put() {     # APK: an older one with another key is not taken away, for the saves go with it
    [ -e "$1" ] || fail "no $1: port/android/make-apk.sh"
    LIMIT=300 a install -r "$1" || fail "not installed. INSTALL_FAILED_UPDATE_INCOMPATIBLE: the app there has another key; \"thor.sh remove\" fetches the saves and takes it away"
}

# As the start screen does it: the same task comes to the front again when there is one.
started() { sh_ am start -W -a android.intent.action.MAIN -c android.intent.category.LAUNCHER -n "$APP/.Holmcross" | grep -i "status\|error\|TotalTime"; sleep 2; ours; }

# When we pressed or started something last: that counts as use for Android, too. The game that we have started is ours to stop.
ours() { date +%s > $own/ours; games > $own/ours-game; }

games() { sh_ "for p in \$(pidof $APP $APP:game); do ps -T -p \$p -o CMD | grep -q SDLThread && echo \$p; done"; }     # (of every version of the app: where SDL runs a game)

busy() {    # says why, when the device is in use
    game=$(games)
    now=$(sh_ 'dumpsys power | grep -E "mWakefulness=|lastUserActivityTime="; dumpsys activity activities | grep -E "ResumedActivity|topDisplayFocused" | grep -o "u0 [^ }]*"') || return 1
    if [ "$game" ] && [ "$game" != "$(cat $own/ours-game 2>/dev/null)" ]; then echo "a game is open that is not ours"; return 0; fi
    case $now in *Wakefulness=Awake*) ;; *) return 1;; esac
    idle=$(echo "$now" | sed -n 's/.*lastUserActivityTime=[0-9]* (\([0-9]*\) ms ago).*/\1/p' | sort -n | head -1)
    since=$(($(date +%s) - $(cat $own/ours 2>/dev/null || echo 0)))
    [ "${idle:-0}" -lt 600000 ] && [ $((${idle:-0} / 1000 + 3)) -lt $since ] || return 1
    echo "it was used $((${idle:-0} / 1000)) seconds ago: $(echo "$now" | sed -n 's/^u0 //p' | sort -u | tr '\n' ' ')"
}

free() {    # before all that starts, stops, installs or presses
    reach
    [ "$MINE" ] && return
    why=$(busy) && fail "left alone: $why (MINE=1 when it is yours now)"
}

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
    if [ $# = 0 ]; then
        [ "$device" ] || fail "first: thor.sh connect ADDRESS:PORT"
        host=${device%:*}; found=
        # the window of "Pair device" has a port too, and other apps have theirs: only the right one answers adb
        while read -r port; do
            timeout 10 adb connect "$host:$port" < /dev/null > /dev/null 2>&1
            [ "$(timeout 5 adb -s "$host:$port" get-state < /dev/null 2>/dev/null)" = device ] && { found=$host:$port; break; }
            timeout 5 adb disconnect "$host:$port" < /dev/null > /dev/null 2>&1
        done < <(open_ports "$host")
        [ "$found" ] || fail "nothing at $host answers adb. Is Wireless debugging on, and the device awake?"
        set -- "$found"
    fi
    echo "$1" > $own/address; device=$1
    reach; echo "connected: $device"
    ;;
look)
    reach
    sh_ 'for i in ro.product.manufacturer ro.product.model ro.soc.model ro.build.version.release ro.build.version.sdk ro.product.cpu.abilist; do echo "$i: $(getprop $i)"; done
        echo "pages: $(getconf PAGE_SIZE)"; uname -r; cat /sys/devices/system/cpu/cpu*/cpufreq/cpuinfo_max_freq | sort -n | uniq -c; grep "MemTotal\|MemAvailable" /proc/meminfo; df -h /data | tail -1
        dumpsys SurfaceFlinger --display-id; dumpsys display | grep -o "DisplayDeviceInfo{.*" | cut -c1-400; dumpsys input | grep -A8 "Joystick\|Gamepad\|Controller" | head -40; dumpsys thermalservice | grep "mName=" | head -12' \
        | tee $own/look.txt
    ;;
install)
    free; put build/android/holmcross.apk
    # the app itself makes its folder, so that it is its own
    started > /dev/null; sleep 3; sh_ am force-stop $APP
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
    free; is_there $APP || fail "first: thor.sh install"
    sh_ am force-stop $APP
    inside=$(sh_ "run-as $APP ls files/disc.bin" 2>/dev/null)
    [ "$inside" ] && set -- "$@" "--disc=/data/user/0/$APP/files/disc.bin"
    # a start for tests, not one that goes on where the player was
    [ $# != 0 ] && [ -z "$RESUME" ] && set -- "$@" --no-resume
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
    free; before=$(sh_ pidof $APP:game)
    [ "$before" ] || fail "the game does not run"
    sh_ input keyevent KEYCODE_HOME; ours; sleep "${1:-10}"; started; sleep 3
    [ "$(sh_ pidof $APP:game)" = "$before" ] && echo "the same process goes on" || echo "WRONG: it is another process, or none"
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
    free; work=$own/speed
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
    free; put build/android/zigtest.apk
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
busy)
    reach; busy || { echo "free"; exit 1; }
    ;;
end)
    free; sh_ am kill $APP; sleep 1        # (kills nothing that is in front)
    [ "$(sh_ pidof $APP:game)" ] && fail "the game is still there: is it in front?"
    echo "ended"
    ;;
adb)
    reach; a "$@"
    ;;
stop)
    free; sh_ am force-stop $APP
    ;;
remove)
    free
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
