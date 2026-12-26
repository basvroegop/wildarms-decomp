# host.mk -- the last step to the 64-bit program: from the C that wasm2c has made to a program for this machine
#
# port/wasm.mk goes on with this one. On a Mac it is all there is:
#     make -C port WASM=1 HOST=mac
# That needs the generated C and the headers of build/port/wasm/ (from a PC: port/package/make-mac.sh puts them in an archive), clang and nothing else: no wasm, no
# Docker, no disc, not even SDL2, which the program loads when it opens a window. Apple's make is version 3.81 of 2006: nothing newer than that in here.
WASM_OUT   := build/port/wasm
HOST       := x86-64
GENERATED  := $(WASM_OUT)/c
LIB_H      := $(WASM_OUT)/include

# Every Mac from macOS 11 on has SSE4.1, and its older libraries have no roundeven(), which is what rounding becomes without.
HOST_CC_x86-64 := gcc -m64
HOST_CC_arm64  := aarch64-linux-gnu-gcc
HOST_CC_mac    := clang -arch arm64 -arch x86_64 -Xarch_x86_64 -msse4.1 -mmacosx-version-min=11.0
HOST_CC_plain  := clang -m64 -DPLAIN_POSIX
HOST_CC_windows := zig cc -target x86_64-windows-gnu -msse4.1 -g0 -DWASM_RT_NONCONFORMING_UNCHECKED_STACK_EXHAUSTION=1 -include port/wasm/outside/windows/before.h
# Android from 11 (API 30) on, in the image wildarms-android: a program without a window, for tests, and the library that an app loads (port/android/make-apk.sh)
HOST_CC_android := ZIG_LIBC=/opt/android/libc.txt zig cc -target aarch64-linux-android.30 -g0 -fPIC
HOST_LD_x86-64 := -ldl -rdynamic
HOST_LD_arm64  := -ldl -static
HOST_LD_android := -dynamic -L/opt/android/lib -ldl -rdynamic -lunwind -Wl,-z,max-page-size=16384
HOST_LD_mac    := -rdynamic
HOST_LD_plain  := -ldl -rdynamic
HOST_LD_windows := -s -Wl,--stack,8388608 -Wl,--subsystem,windows -lole32 -lshell32 -luuid -lwinhttp
HOST_CC   := $(HOST_CC_$(HOST))
HOST_OUT  := $(WASM_OUT)/$(HOST)
PROGRAM   := $(HOST_OUT)/wildarms$(if $(filter windows,$(HOST)),.exe)

PARTS     := 24
PART_C    := $(foreach i,$(shell seq 0 $$(( $(PARTS) - 1 ))),$(GENERATED)/game_$(i).c)
PART_O    := $(patsubst $(GENERATED)/%.c,$(HOST_OUT)/c/%.o,$(PART_C))
OUTSIDE_H := port/wasm/host.mk $(wildcard port/wasm/outside/*.h) port/sys/net.h port/sys/places.h port/sys/sdl.h
# of port/sys/ only these two are outside as well
OUTSIDE_O := $(patsubst port/wasm/outside/%.c,$(HOST_OUT)/%.o,$(wildcard port/wasm/outside/*.c)) $(HOST_OUT)/sys/http.o $(HOST_OUT)/sys/nettext.o
OUTSIDE_CFLAGS :=
# Android has no curl: android.c asks Java
ifeq ($(HOST),android)
OUTSIDE_O := $(filter-out %/sys/http.o,$(OUTSIDE_O))
endif

# For Windows some files have another version in outside/windows/, and below them is what the 32-bit program has there for Linux' functions (port/sys/windows/).
ifeq ($(HOST),windows)
OUTSIDE_H += $(wildcard port/wasm/outside/windows/*.h port/sys/windows/*.h port/sys/windows/include/*.h port/sys/windows/include/*/*.h)
OUTSIDE_O := $(patsubst %,$(HOST_OUT)/%.o,calls jumps main network sdl stop threads $(patsubst %,windows/%,block crash files start) \
    $(patsubst %,sys/%,nettext $(patsubst %,windows/%,faults http posix shell threads)))
OUTSIDE_CFLAGS := -Iport/wasm/outside/windows -Iport/sys/windows/include -DSDL_MAIN_HANDLED -D_FILE_OFFSET_BITS=64 -I$(HOST_OUT)
RESOURCE  := $(HOST_OUT)/resource.res
endif
# no time in a program for Windows: the same source gives the same file
export SOURCE_DATE_EPOCH := 0

# An access outside the block's memory is a fault of the processor, so nothing has to be looked at before one; and one whose result is not used may go.
HOST_CFLAGS := -std=gnu11 -O2 -fno-strict-aliasing -fwrapv -pthread -I$(LIB_H) -Iport/wasm/outside -Iport/sys -I$(GENERATED) \
    -DWASM_RT_NONCONFORMING_ALLOW_OOB_READ_ELIMINATION=1 -DWASM_RT_USE_MMAP=1 -DWASM_RT_MEMCHECK_GUARD_PAGES=1

.DEFAULT_GOAL := all
all: $(PROGRAM)

$(HOST_OUT)/c/%.o: $(GENERATED)/%.c $(OUTSIDE_H)
	@mkdir -p $(@D)
	@echo "CC $(HOST) $<"
	@$(HOST_CC) $(HOST_CFLAGS) -w -c -o $@ $<
$(HOST_OUT)/sys/%.o: port/sys/%.c $(OUTSIDE_H)
	@mkdir -p $(@D)
	@echo "CC $(HOST) $<"
	@$(HOST_CC) $(OUTSIDE_CFLAGS) $(HOST_CFLAGS) -Wall -c -o $@ $<
$(HOST_OUT)/%.o: port/wasm/outside/%.c $(OUTSIDE_H) $(PART_C)
	@mkdir -p $(@D)
	@echo "CC $(HOST) $<"
	@$(HOST_CC) $(OUTSIDE_CFLAGS) $(HOST_CFLAGS) -D_GNU_SOURCE -Wall -c -o $@ $<

# the names of the inside's functions, for what is said of a fault; and what Windows wants to know of the program before it starts
$(HOST_OUT)/windows/crash.o: $(HOST_OUT)/names.inc
$(HOST_OUT)/names.inc: $(PART_C)
	@mkdir -p $(@D)
	@$(WASMTOOL) names $(GENERATED)/game-impl.h $@
ifdef RESOURCE
$(RESOURCE): port/sys/windows/wildarms.rc port/sys/windows/wildarms.manifest port/sys/windows/wildarms.ico port/sys/places.h
	@mkdir -p $(@D)
	zig rc /i . -- $< $@
endif

$(PROGRAM): $(PART_O) $(OUTSIDE_O) $(RESOURCE)
	$(HOST_CC) -o $@ $(PART_O) $(OUTSIDE_O) $(RESOURCE) -lm -pthread $(HOST_LD_$(HOST))

ifeq ($(HOST),android)
all: $(HOST_OUT)/libgame.so
$(HOST_OUT)/libgame.so: $(PROGRAM)
	$(HOST_CC) -shared -Wl,-soname,libgame.so -o $@ $(PART_O) $(OUTSIDE_O) -lm -pthread $(HOST_LD_android) -Wl,--no-undefined
endif

clean:
	rm -rf $(HOST_OUT)

.PHONY: all clean
