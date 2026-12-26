#!/bin/bash
# fetch.sh -- the headers and lists of names of the parts of Android that SDL2 uses, from Android's open source (Apache 2.0 and BSD): port/docker/Dockerfile.android
#     fetch.sh OUT            makes OUT/include, OUT/maps and OUT/cpu-features.c
set -e -o pipefail
from=https://android.googlesource.com/platform tag=refs/tags/android-17.0.0_r2
mkdir -p "$1/maps" && cd "$1"
folder() {      # PROJECT PATH TO
    mkdir -p "$3"
    curl -sSfL --retry 3 -m 120 "$from/$1/+archive/$tag/$2.tar.gz" | tar xzf - -C "$3"
}
file() {        # PROJECT PATH TO [TAG]
    mkdir -p "$(dirname "$3")"
    curl -sSfL --retry 3 -m 60 "$from/$1/+/${4:-$tag}/$2?format=TEXT" | base64 -d > "$3"
}
folder frameworks/native include/android include/android
folder frameworks/native libs/nativewindow/include/android include/android
folder frameworks/native libs/arect/include/android include/android
folder frameworks/native opengl/include include
folder frameworks/wilhelm include/SLES include/SLES
folder frameworks/av media/libaaudio/include/aaudio include/aaudio
file libnativehelper include_jni/jni.h include/jni.h
file system/logging liblog/include/android/log.h include/android/log.h
file ndk sources/android/cpufeatures/cpu-features.h include/cpu-features.h refs/tags/ndk-r27       # two files of BSD's licence from the project's
file ndk sources/android/cpufeatures/cpu-features.c cpu-features.c refs/tags/ndk-r27                   # source, not Google's package of that name
file frameworks/base native/android/libandroid.map.txt maps/libandroid.map.txt
file frameworks/native opengl/libs/libGLESv2.map.txt maps/libGLESv2.map.txt
file frameworks/native opengl/libs/libGLESv1_CM.map.txt maps/libGLESv1_CM.map.txt
file frameworks/native opengl/libs/libEGL.map.txt maps/libEGL.map.txt
file system/logging liblog/liblog.map.txt maps/liblog.map.txt
file frameworks/wilhelm src/libOpenSLES.map.txt maps/libOpenSLES.map.txt
