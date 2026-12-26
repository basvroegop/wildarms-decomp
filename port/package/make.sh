#!/bin/sh
# make.sh -- puts the built port, its SDL2 and the script for Steam in build/port/wildarms-linux.tar.gz
# It is the one for our tests, 32 bits: the program in it is still called "wildarms", for there are entries in Steam that start it by that name.
# Runs on the host: port/pk make -C port -j8 && docker build -t wildarms-package port/package && port/package/make.sh
cd "$(dirname "$0")/../.." || exit 1
exec docker run --rm -u "$(id -u):$(id -g)" -v "$PWD:/work" wildarms-package sh -e -c '
    out=/tmp/wildarms-linux; mkdir -p $out/lib
    cp build/port/wildarms port/package/add-to-steam.sh $out/
    sed -e "s/\"Holmcross\"/\"wildarms\"/g" -e "s,\./Holmcross,./wildarms," port/package/README.txt > $out/README.txt
    cp port/rcheevos/LICENSE $out/rcheevos-LICENSE.txt
    cp port/stb/LICENSE $out/stb_vorbis-LICENSE.txt
    cp LICENSE $out/LICENSE.txt
    strip -g $out/wildarms; chmod +x $out/wildarms $out/add-to-steam.sh   # the names stay, for the log of a fault
    cp /opt/sdl/* $out/lib/
    sh port/package/modding.sh $out/modding
    tar czf build/port/wildarms-linux.tar.gz -C /tmp wildarms-linux
    tar tvzf build/port/wildarms-linux.tar.gz'
