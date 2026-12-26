#!/bin/bash
# make-apk.sh -- the app for Android, for YOUR OWN DEVICE ONLY: the game itself is compiled in it, so it is never passed on
#
#     port/android/make-apk.sh            build/android/holmcross.apk, of build/port/wasm/android/libgame.so
#     port/android/make-apk.sh zigtest    build/android/zigtest.apk, the small app that tries zig on the device; nothing of the game is in that one
#
# In the image wildarms-apk (port/docker/Dockerfile.apk), after "make -C port WASM=1" in wildarms-wasm and "make -f port/wasm/host.mk HOST=android ..." in wildarms-android.
# Everything is written below build/, which is never committed, the key too. That key is made here at the first time and is a throwaway one: Android updates an app only when the
# new one has the same key. With another one the old app has to be removed first ("adb uninstall -k" keeps its files).
set -e -o pipefail
cd "$(dirname "$0")/../.."
what=${1:-holmcross}; out=build/android; key=$out/key/throwaway.p12; work=$out/work-$what
case $what in
holmcross) app=port/android/app; java=/opt/apk/sdl2/java; libraries="build/port/wasm/android/libgame.so /opt/apk/sdl2/libSDL2.so" ;;
zigtest)   app=port/android/zigtest; java=; libraries=$work/libzig.so ;;
*)         sed -n 2,7p "$0"; exit 2 ;;
esac
[ $what = zigtest ] || [ -e build/port/wasm/android/libgame.so ] || { echo "no build/port/wasm/android/libgame.so: first the program for Android" >&2; exit 1; }
rm -rf "$work"; mkdir -p "$work"/{classes,dex,assets,res/mipmap-xxxhdpi,res/mipmap-anydpi,res/values} $out/key

if [ $what = zigtest ]; then
    # zig, and what it needs of its folder lib/ for Android; our kit takes the place of the C libraries that it has itself (port/android/kit.py)
    tar xf /opt/apk/zig.tar.xz -C "$work"; mv "$work"/zig-* "$work/zig"; mv "$work/zig/zig" "$work/libzig.so"
    ( cd "$work/zig" && rm -rf doc README.md LICENSE lib/{docs,init,build-web,lldb,libcxx,libcxxabi,libtsan,fuzzer.zig,libc} && cp -r /opt/apk/kit android && cp ../../../../$app/piece.c . )
    python3 -I - "$work/zig" "$work/assets/tools.zip" <<'PYEND'
import sys, zipfile
from pathlib import Path
with zipfile.ZipFile(sys.argv[2], 'w', zipfile.ZIP_STORED) as to:        # the package itself is what makes it smaller
    for path in sorted(p for p in Path(sys.argv[1]).rglob('*') if p.is_file()):
        to.write(path, path.relative_to(sys.argv[1]).as_posix())
PYEND
else
    mkdir -p "$work/assets/licences"; cp -r $app/res "$work/"
    cp /opt/apk/sdl2/LICENSE.txt "$work/assets/licences/SDL2.txt"
    python3 port/tools/makeicon.py "$work/icon.ico" "$work/res/mipmap-xxxhdpi/picture.png"
    # a launcher cuts the icon to its own shape, so the drawing goes to the borders
    cat > "$work/res/mipmap-anydpi/icon.xml" <<'E'
<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android"><background android:drawable="@color/ground" /><foreground android:drawable="@mipmap/picture" /></adaptive-icon>
E
    echo '<resources><color name="ground">#FF2B2233</color></resources>' > "$work/res/values/colours.xml"
fi

echo "Java"
# android.* from Android's own names, java.* from the JDK's list of Java 8, which Android has all of
javac -nowarn -Xlint:-options --release 8 -cp /opt/apk/android-35.jar -d "$work/classes" $(find $app $java -name '*.java') 2> "$work/said" || { cat "$work/said" >&2; exit 1; }
java -cp /opt/apk/r8.jar com.android.tools.r8.D8 --release --min-api 30 --lib /usr/lib/jvm/java-21-openjdk-amd64 --lib /opt/apk/android-35.jar --output "$work/dex" $(find "$work/classes" -name '*.class')

echo "package"
/opt/apk/aapt2 compile --dir "$work/res" -o "$work/res.zip"
/opt/apk/aapt2 link -o "$work/unsigned.apk" -I /opt/apk/android-35.jar --manifest $app/AndroidManifest.xml -A "$work/assets" --min-sdk-version 30 --target-sdk-version 35 \
    --version-code 2 --version-name "$(sed -n 's/^#define GAME_VERSION  *"\(.*\)"/\1/p' port/sys/places.h)" "$work/res.zip"
python3 -I - "$work/unsigned.apk" "$work/dex/classes.dex" $libraries <<'PYEND'
import sys, zipfile
from pathlib import Path
with zipfile.ZipFile(sys.argv[1], 'a', zipfile.ZIP_DEFLATED) as to:
    to.write(sys.argv[2], 'classes.dex')
    for path in sys.argv[3:]:
        to.write(path, 'lib/arm64-v8a/' + Path(path).name)
PYEND

[ -e $key ] || keytool -genkeypair -keystore $key -storetype PKCS12 -storepass throwaway -alias holmcross -keyalg RSA -keysize 3072 -validity 3650 -dname "CN=Holmcross test" 2>/dev/null
zipalign -f 4 "$work/unsigned.apk" "$work/aligned.apk"
apksigner sign --ks $key --ks-pass pass:throwaway --min-sdk-version 30 --out $out/$what.apk "$work/aligned.apk"
rm -rf "$work" $out/$what.apk.idsig
ls -l $out/$what.apk
port/android/check-apk.py $out/$what.apk
[ $what = zigtest ] || echo "For your own device only: the game is in it."
