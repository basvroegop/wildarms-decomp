#!/bin/bash
# zigchain.sh -- builds the 64-bit program with zig as the only compiler, from a copy with nothing but src, include and port, and says what each step takes
#
#     docker build -t wildarms-zig -f port/docker/Dockerfile.zig port/docker
#     WILDARMS_IMAGE=wildarms-zig port/pk port/tests/zigchain.sh [HOST...]            linux, windows, arm64, mac: all without one
#
# The programs come to build/port/zig/HOST. JOBS=4 sets how many files at a time. Zig's own cache is empty at the beginning, as with a player. Then, the same as
# port/tests/wasm.py does with the one of make:
#     PROGRAM=build/port/zig/linux/wildarms  port/tests/wasm.py             (it reads the places of the stack in build/port/wasm/game.map: put build/port/zig/game.map there)
# "zig clang" and "zig wasm-ld" are clang and its linker as they are; "zig cc" adds the C library of the system that is asked for. From wasi-sdk come only the C
# library for wasm and what the compiler calls by itself (3 MB), from wabt its three small programs, and gcc for our wasmtool: an installer has those ready.
cd "$(dirname "$0")/../.." || exit 1
root=$PWD; work=$(mktemp -d); jobs=${JOBS:-6}
export ZIG_GLOBAL_CACHE_DIR=$work/cache ZIG_LOCAL_CACHE_DIR=$work/cache PATH=$work/bin:$PATH
mkdir "$work/bin" "$work/tree"
cat > "$work/bin/wasm-ld" <<'X'
#!/bin/sh
exec zig wasm-ld "$@"
X
cat > "$work/bin/zig-wasm" <<'X'
#!/bin/sh
sysroot=--sysroot=/opt/wasi-sdk/share/wasi-sysroot
for word; do case $word in -c|-S) exec zig clang $sysroot -resource-dir /opt/zig/lib -isystem /opt/zig/lib/include "$@";; esac; done
exec zig clang $sysroot -resource-dir "$(echo /opt/wasi-sdk/lib/clang/*)" "$@"         # to link: with wasi-sdk's libclang_rt.builtins.a
X
chmod +x "$work"/bin/*
tar cf - --anchored --exclude=include/psyq src include port | tar xf - -C "$work/tree"
cd "$work/tree" || exit 1

# the memory of all processes in this container together, without files that are only kept: the most it was
( while sleep 0.2; do
    now=$(awk '$1 == "anon" || $1 == "shmem" { sum += $2 } END { printf "%d", sum / 1048576 }' /sys/fs/cgroup/memory.stat 2>/dev/null)
    [ "${now:-0}" -gt "$(cat "$work/most")" ] && echo "$now" > "$work/most"
done ) 2>/dev/null & watch=$!
trap 'kill $watch; cd /; rm -rf "$work"' EXIT

step() {        # NAME TARGET [VARIABLE=VALUE...]
    name=$1; target=$2; shift 2
    echo 0 > "$work/most"
    TIMEFORMAT="$name: %R s, %U + %S s of processors"
    time make -C port WASM=1 -j"$jobs" WCC="zig-wasm --target=wasm32-wasip1-threads -pthread -msimd128 -matomics -mbulk-memory -fwrapv -fno-strict-aliasing -fsigned-char -Qunused-arguments" \
        "$@" $target > "$work/log" 2>&1 || { grep -i -B2 -A5 'error' "$work/log" | head -40; exit 1; }
    echo "    at most $(cat "$work/most") MB"
}
out="$root/build/port/zig"
mkdir -p "$out"
step "C to wasm" build/port/wasm/linked.wasm
step "wasm to C" "build/port/wasm/c/game_0.c build/port/wasm/include/there"
cp build/port/wasm/game.map "$out/"
for host in ${*:-linux windows arm64 mac}; do
    case $host in
    linux)   step "C to $host" build/port/wasm/$host/wildarms HOST=x86-64 HOST_OUT=build/port/wasm/$host HOST_CC="zig cc -target x86_64-linux-gnu.2.34 -g0" HOST_LD_x86-64="-ldl -rdynamic -lunwind";;
    arm64)   step "C to $host" build/port/wasm/$host/wildarms HOST=arm64 HOST_CC="zig cc -target aarch64-linux-gnu.2.34 -g0" HOST_LD_arm64="-ldl -rdynamic -lunwind";;
    mac)     step "C to $host" build/port/wasm/$host/wildarms HOST=mac HOST_CC="zig cc -target aarch64-macos.11.0 -g0";;
    windows) step "C to $host" build/port/wasm/$host/wildarms.exe HOST=windows;;
    esac
    mkdir -p "$out/$host" && cp build/port/wasm/$host/wildarms* "$out/$host/" && ls -l "$out/$host" | tail -n +2
done
