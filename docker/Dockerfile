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
COPY maspsx-indexed-gp.patch /tmp/
# Local fix: an indexed access sym($reg) is never $gp-relative (AGENTS.md, maspsx patch).
RUN git clone -q https://github.com/mkst/maspsx /opt/maspsx && git -C /opt/maspsx checkout -q $MASPSX && \
    git -C /opt/maspsx apply /tmp/maspsx-indexed-gp.patch
# m2c: first-draft decompiler for matching lanes (its output is a draft, never source: AGENTS.md).
ARG M2C=c632946b8cfbe8fce442b522dba92dfa72f1f317
RUN git clone -q https://github.com/matt-kempster/m2c /opt/m2c && git -C /opt/m2c checkout -q $M2C && \
    /opt/venv/bin/pip install --no-cache-dir pycparser graphviz
# decomp-permuter: for diagnosed register/schedule walls only (permute skill); results are clues, not source.
ARG PERMUTER=860b6d95b5350c2677c89b0c195c7bf3bb6bad0b
RUN git clone -q https://github.com/simonlindholm/decomp-permuter /opt/permuter && git -C /opt/permuter checkout -q $PERMUTER && \
    /opt/venv/bin/pip install --no-cache-dir toml Levenshtein
# The EU release's compiler (Cygnus 2.7.2-970404, SN 32.3.7.0004) for make eucheck (reports/eucheck.md).
RUN mkdir -p /opt/cc/2.7.2-cdk && \
    curl -sSL https://github.com/decompals/old-gcc/releases/download/$OLDGCC/gcc-2.7.2-cdk.tar.gz \
    | tar xz -C /opt/cc/2.7.2-cdk
WORKDIR /work
