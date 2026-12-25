# Build image of the native port: a 32-bit x86 Linux program (Steam Deck), tested headless.
FROM debian:bookworm-slim
RUN dpkg --add-architecture i386 && apt-get update && apt-get install -y --no-install-recommends \
    gcc g++ gcc-multilib g++-multilib binutils make gdb ca-certificates file \
    libsdl2-dev:i386 libgl1-mesa-dri:i386 libgl-dev:i386 libasan8:i386 libubsan1:i386 xvfb xauth imagemagick curl openssl \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /work
