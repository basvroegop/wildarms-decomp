#!/bin/bash
# sdl2.sh -- SDL2 for Android, from its unchanged source, with zig: port/docker/Dockerfile.android
#     sdl2.sh SOURCE.tar.gz OUT           makes OUT/libSDL2.so, OUT/java and OUT/LICENSE.txt
# The files are those of SDL2's own Android.mk.
set -e -o pipefail
source=$(realpath "$1"); mkdir -p "$2/java"; out=$(realpath "$2"); work=$(mktemp -d)
export ZIG_LIBC=/opt/android/libc.txt ZIG_GLOBAL_CACHE_DIR=$work/cache ZIG_LOCAL_CACHE_DIR=$work/cache
target="-target aarch64-linux-android.30 -g0 -O2 -fPIC -w -fno-sanitize=all"
tar xzf "$source" -C "$work"; cd "$work"/SDL2-*
cp -r android-project/app/src/main/java/org "$out/java/"; cp LICENSE.txt "$out/"
cp /opt/android/more/cpu-features.c src/
mkdir o
ls src/*.c src/audio/*.c src/audio/{android,dummy,aaudio,openslES}/*.c src/atomic/*.c src/core/android/*.c src/render/*.c src/render/*/*.c \
    src/{cpuinfo,dynapi,events,file,haptic,haptic/android,hidapi,joystick,joystick/android,joystick/hidapi,joystick/virtual,loadso/dlopen,locale,locale/android}/*.c \
    src/{misc,misc/android,power,power/android,filesystem/android,sensor,sensor/android,stdlib,thread,thread/pthread,timer,timer/unix}/*.c \
    src/{video,video/android,video/yuv2rgb}/*.c > list
xargs -P "$(nproc)" -I{} sh -c 'zig cc '"$target"' -Iinclude -DGL_GLEXT_PROTOTYPES -c -o o/$(echo {} | tr / _).o {}' < list
# One file is C++, for a lock and "new". Android's C++ library is no part of the system that an app may count on, so these few lines stand in for it.
cat > new.cpp <<'E'
#include <stdlib.h>
void *operator new( unsigned long size ) { return malloc( size ); }
void *operator new[]( unsigned long size ) { return malloc( size ); }
void operator delete( void *p ) noexcept { free( p ); }
void operator delete[]( void *p ) noexcept { free( p ); }
void operator delete( void *p, unsigned long ) noexcept { free( p ); }
void operator delete[]( void *p, unsigned long ) noexcept { free( p ); }
E
for file in src/hidapi/android/hid.cpp new.cpp; do
    zig c++ $target -nostdinc++ -Iinclude -fno-exceptions -fno-rtti -c -o "o/$(basename $file).o" $file
done
zig cc $target -shared -s -o "$out/libSDL2.so" o/*.o -L/opt/android/lib -lGLESv1_CM -lGLESv2 -lOpenSLES -llog -landroid -lm -ldl \
    -Wl,-soname,libSDL2.so -Wl,-z,max-page-size=16384 -Wl,--no-undefined
cd / && rm -r "$work"
ls -l "$out/libSDL2.so"
