# Toolchain for the Wild Arms (SCUS-94608) matching decomp.
FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential binutils-mips-linux-gnu ca-certificates curl git \
        python3 python3-venv ninja-build make && rm -rf /var/lib/apt/lists/*
RUN python3 -m venv /opt/venv && /opt/venv/bin/pip install --no-cache-dir "splat64[mips]==0.50.1"
ENV PATH=/opt/venv/bin:$PATH
# PsyQ-compatible GCC builds; the trial matches pick one (AGENTS.md section 2).
ARG OLDGCC=0.17
RUN for v in 2.6.3 2.7.2 2.8.1; do \
        mkdir -p /opt/cc/$v && \
        curl -sSL https://github.com/decompals/old-gcc/releases/download/$OLDGCC/gcc-$v-psx.tar.gz \
        | tar xz -C /opt/cc/$v; done
ARG MASPSX=4ffa8b5106
RUN git clone -q https://github.com/mkst/maspsx /opt/maspsx && git -C /opt/maspsx checkout -q $MASPSX
WORKDIR /work
