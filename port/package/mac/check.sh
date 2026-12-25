#!/bin/bash
# check.sh DISC [KIND] -- plays the same two minutes as the PC did when it made the archive, without a window, and compares pictures and sound with what came out there
#
# KIND: arm64 or x86_64 (through Rosetta); without it, what this Mac is. It writes in the folder check/, which can go afterwards.
cd "$(dirname "$0")" || exit 1
program="$PWD/Wild Arms.app/Contents/MacOS/wildarms"
sums="$PWD/port/package/mac/sums.txt"
disc="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
kind="${2:-$(uname -m)}"
[ -f "$disc" ] || { echo "no disc image: $1"; exit 2; }
rm -rf check; mkdir check; ln -s "$PWD/port" check/; mkdir check/build; ln -s "$PWD"/build/*.elf check/build/; cd check || exit 1

. port/package/mac/runs.sh
echo; echo "== The same game as on the PC? ($kind)"
begin=$(date +%s)
WILDARMS_DISC="$disc" runs arch -"$kind" "$program" || { echo "a run ends with a fault: check/*.log"; grep -h -A30 STOP ./*.log | head -60; exit 1; }
echo "$(( $(date +%s) - begin )) seconds for $(grep -h 'port end' ./*.log | awk '{ sum += $(NF - 2) } END { print int( sum / 60 ) }') seconds of the game"
if shasum -a 256 -c "$sums"; then
    echo "All the same."
else
    echo "NOT the same: the files are in check/"; exit 1
fi
