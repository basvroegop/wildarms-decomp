#!/bin/sh
# setup.sh DISC [TEST...] -- port/tests/setup.py build for Linux, in a bare container: no network, no compiler, no tools of the system (setup.py takes them away),
# and two small disks that become full. After port/setup/make-setup.sh linux.
cd "$(dirname "$0")/../.." || exit 1
disc=$(realpath "$1"); shift
exec docker run --rm --init --network none --cpus="${CPUS:-6}" --memory=10g --tmpfs /small:size=300m,mode=1777 --tmpfs /larger:exec,size=1100m,mode=1777 --tmpfs /larger-files:size=1100m,mode=1777 -e SETUP_BARE=1 \
    -v "$PWD:/work:ro" -v "$disc:/disc.bin:ro" -w /work python:3.13-slim python3 port/tests/setup.py build linux /disc.bin "$@"
