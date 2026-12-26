#!/bin/sh
# version.sh -- prints the version of the game, "0.1.0": from port/sys/places.h, its one place
set -e
places="$(dirname "$0")/../sys/places.h"
version="$(sed -n 's/^#define GAME_VERSION  *"\([0-9.]*\)".*/\1/p' "$places")"
[ "$(echo "$version" | tr . ,),0" = "$(sed -n 's/^#define GAME_VERSION_4  *//p' "$places")" ] || { echo "places.h: the version is not the same in both lines" >&2; exit 1; }
echo "$version"
