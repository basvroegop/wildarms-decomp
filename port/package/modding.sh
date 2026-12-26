#!/bin/sh
# modding.sh FOLDER -- the page for makers of mods and the examples it speaks of, for the packages: FOLDER/MODDING.txt and FOLDER/mods
set -e
mkdir -p "$1"
sed -e 's|\[`reports/mapdata.md`\](../reports/mapdata.md)|`reports/mapdata.md` in the source|' -e 's|\[\([^]]*\)\]([^)]*)|\1|g' port/MODDING.md > "$1/MODDING.txt"
cp -r port/mods "$1/"
chmod -R u+w,go+rX "$1"
