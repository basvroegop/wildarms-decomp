#!/bin/sh
# make.sh -- puts the built port, its SDL2 and the start script in build/port/wildarms-linux.tar.gz
# Runs on the host: port/pk make -C port -j8 && docker build -t wildarms-package port/package && port/package/make.sh
cd "$(dirname "$0")/../.." || exit 1
exec docker run --rm -u "$(id -u):$(id -g)" -v "$PWD:/work" wildarms-package sh -e -c '
    out=/tmp/wildarms-linux; mkdir -p $out/lib
    cp build/port/wildarms port/package/wildarms.sh port/package/README.txt $out/
    strip $out/wildarms; chmod +x $out/wildarms.sh
    cp /opt/sdl/* $out/lib/
    tar czf build/port/wildarms-linux.tar.gz -C /tmp wildarms-linux
    tar tvzf build/port/wildarms-linux.tar.gz'
