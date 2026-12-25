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
# without a window so far (port/STUDY-INSTALLER.md)
HOST_CC_windows := zig cc -target x86_64-windows-gnu -msse4.1 -g0 -DWASM_RT_NONCONFORMING_UNCHECKED_STACK_EXHAUSTION=1 -Iport/wasm/outside/windows -include port/wasm/outside/windows/before.h
HOST_LD_x86-64 := -ldl -rdynamic
HOST_LD_arm64  := -ldl -static
HOST_LD_mac    := -rdynamic
HOST_LD_plain  := -ldl -rdynamic
HOST_LD_windows := -s -Wl,--stack,8388608
HOST_CC   := $(HOST_CC_$(HOST))
HOST_OUT  := $(WASM_OUT)/$(HOST)
PROGRAM   := $(HOST_OUT)/wildarms$(if $(filter windows,$(HOST)),.exe)

PARTS     := 24
PART_C    := $(foreach i,$(shell seq 0 $$(( $(PARTS) - 1 ))),$(GENERATED)/game_$(i).c)
PART_O    := $(patsubst $(GENERATED)/%.c,$(HOST_OUT)/c/%.o,$(PART_C))
OUTSIDE_H := port/wasm/host.mk $(wildcard port/wasm/outside/*.h) port/sys/net.h port/sys/places.h port/sys/sdl.h
# of port/sys/ only these two are outside as well
OUTSIDE_O := $(patsubst port/wasm/outside/%.c,$(HOST_OUT)/%.o,$(wildcard port/wasm/outside/*.c)) $(HOST_OUT)/sys/http.o $(HOST_OUT)/sys/nettext.o
ifeq ($(HOST),windows)
OUTSIDE_O := $(patsubst %,$(HOST_OUT)/%.o,calls jumps main sdl threads windows/windows)
endif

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
	@$(HOST_CC) $(HOST_CFLAGS) -Wall -c -o $@ $<
$(HOST_OUT)/%.o: port/wasm/outside/%.c $(OUTSIDE_H) $(PART_C)
	@mkdir -p $(@D)
	@echo "CC $(HOST) $<"
	@$(HOST_CC) $(HOST_CFLAGS) -D_GNU_SOURCE -Wall -c -o $@ $<

$(PROGRAM): $(PART_O) $(OUTSIDE_O)
	$(HOST_CC) -o $@ $(PART_O) $(OUTSIDE_O) -lm -pthread $(HOST_LD_$(HOST))

clean:
	rm -rf $(HOST_OUT)

.PHONY: all clean
