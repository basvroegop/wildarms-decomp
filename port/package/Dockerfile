# The 32-bit SDL2 that goes into the package. It loads the libraries for the screen, sound and controllers only when it
# runs, from the system it runs on; Debian's own build would need all of them to be there.
FROM wildarms-port
RUN apt-get update && apt-get install -y --no-install-recommends curl cmake pkg-config \
    libx11-dev:i386 libxext-dev:i386 libxrandr-dev:i386 libxcursor-dev:i386 libxi-dev:i386 libxss-dev:i386 \
    libxfixes-dev:i386 libgl-dev:i386 libegl-dev:i386 libgles-dev:i386 libwayland-dev:i386 libxkbcommon-dev:i386 \
    wayland-protocols libdecor-0-dev:i386 libpulse-dev:i386 libasound2-dev:i386 libpipewire-0.3-dev:i386 \
    libudev-dev:i386 libdbus-1-dev:i386 && rm -rf /var/lib/apt/lists/*
ADD --checksum=sha256:24b574f71c87a763f50704bbb630cbe38298d544a1f890f099a4696b1d6beba4 https://github.com/libsdl-org/SDL/releases/download/release-2.30.9/SDL2-2.30.9.tar.gz /tmp/sdl.tar.gz
RUN cd /tmp && tar xf sdl.tar.gz && export CFLAGS=-m32 PKG_CONFIG_LIBDIR=/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig \
    && cmake -S SDL2-2.30.9 -B b -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_FLAGS=-m32 -DCMAKE_SYSTEM_PROCESSOR=i686 -DSDL_STATIC=OFF -DSDL_TEST=OFF \
       -DCMAKE_LIBRARY_ARCHITECTURE=i386-linux-gnu -DSDL_KMSDRM=OFF -DSDL_LIBSAMPLERATE=OFF \
       -DCMAKE_LIBRARY_PATH=/usr/lib/i386-linux-gnu -DCMAKE_IGNORE_PATH=/usr/lib/x86_64-linux-gnu > /tmp/cmake.log && cmake --build b -j8 > /dev/null \
    && mkdir -p /opt/sdl && cp -L b/libSDL2-2.0.so.0 /opt/sdl/ && strip /opt/sdl/libSDL2-2.0.so.0 && cp SDL2-2.30.9/LICENSE.txt /opt/sdl/SDL2-LICENSE.txt \
    && tail -90 /tmp/cmake.log
