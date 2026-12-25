#!/bin/sh
# make.sh -- puts the built port, its SDL2 and the script for Steam in build/port/wildarms-linux.tar.gz
# Runs on the host: port/pk make -C port -j8 && docker build -t wildarms-package port/package && port/package/make.sh
cd "$(dirname "$0")/../.." || exit 1
exec docker run --rm -u "$(id -u):$(id -g)" -v "$PWD:/work" wildarms-package sh -e -c '
    out=/tmp/wildarms-linux; mkdir -p $out/lib
    cp build/port/wildarms port/package/add-to-steam.sh port/package/README.txt $out/
    cp port/rcheevos/LICENSE $out/rcheevos-LICENSE.txt
    cp LICENSE $out/LICENSE.txt
    strip -g $out/wildarms; chmod +x $out/wildarms $out/add-to-steam.sh   # the names stay, for the log of a fault
    cp /opt/sdl/* $out/lib/
    tar czf build/port/wildarms-linux.tar.gz -C /tmp wildarms-linux
    tar tvzf build/port/wildarms-linux.tar.gz'
