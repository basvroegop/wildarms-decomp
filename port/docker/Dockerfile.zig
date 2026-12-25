# The image of the 64-bit program with zig, for port/tests/zigchain.sh: whether a player's machine could build it with that alone (port/STUDY-INSTALLER.md).
#     docker build -t wildarms-zig -f port/docker/Dockerfile.zig port/docker          (after wildarms-wasm)
FROM wildarms-wasm
ADD --checksum=sha256:3581863e3cbcfd0fce0efc682ce7e9e93da96668a977791d356a26d2a7e9b17a https://ziglang.org/download/0.17.1/zig-x86_64-linux-0.17.1.tar.xz /tmp/zig.tar.xz
RUN apt-get update && apt-get install -y --no-install-recommends xz-utils && rm -rf /var/lib/apt/lists/*
RUN cd /opt && tar xf /tmp/zig.tar.xz && mv zig-* zig && ln -s /opt/zig/zig /usr/local/bin/zig && rm /tmp/zig.tar.xz
