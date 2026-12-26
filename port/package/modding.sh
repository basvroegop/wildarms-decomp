#!/bin/sh
# modding.sh FOLDER -- the page for makers of mods and the examples it speaks of, for the packages: FOLDER/MODDING.txt and FOLDER/mods
set -e
mkdir -p "$1"
sed -e 's|\[`reports/mapdata.md`\](../reports/mapdata.md)|`reports/mapdata.md` in the source|' -e 's|\[\([^]]*\)\]([^)]*)|\1|g' port/MODDING.md | awk '
    # for reading as it is: no line of prose longer than 110 letters
    /^```/ { code = !code }
    code || /^\|/ || length( $0 ) <= 110 { print; next }
    {
        first = match( $0, /^( *)([-*]|[0-9]+\.) / ) ? sprintf( "%" RLENGTH "s", "" ) : ""
        line = ""
        count = split( $0, word, " " )
        for ( k = 1; k <= count; k++ ) {
            if ( line != "" && length( line " " word[k] ) > 110 ) { print line; line = first word[k] }
            else line = line == "" ? word[k] : line " " word[k]
        }
        print line
    }' > "$1/MODDING.txt"
cp -r port/mods "$1/"
chmod -R u+w,go+rX "$1"
