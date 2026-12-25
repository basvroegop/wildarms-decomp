# wasm.mk -- the 64-bit program: make -C port WASM=1, in the image wildarms-wasm (port/README.md, "64 bits")
#
# Everything of the port is compiled for wasm32, where pointers and long have 4 bytes, as on the console. wasm2c makes C of the whole, and an
# ordinary 64-bit compiler makes the program of that. What is an operating system's work is not in it: port/wasm/outside/. Nothing of this touches
# the 32-bit builds, and all of it goes to build/port/wasm.
#
#     .c  --clang-->  .raw.s  --wasmtool-->  .s  --clang-->  .o  --wasm-ld-->  game.wasm  --wasm2c-->  game_*.c  --cc-->  wildarms
OUT       := build/port/wasm
SDK       := /opt/wasi-sdk
WABT      := /opt/wabt
WCC       := $(SDK)/bin/clang --target=wasm32-wasip1-threads -pthread -msimd128 -matomics -mbulk-memory -fwrapv -fno-strict-aliasing -fsigned-char -Qunused-arguments
WASMTOOL  := $(OUT)/tools/wasmtool
NAMES     := $(OUT)/psyq.names

# The compiler of the program itself. Another processor: make WASM=1 HOST=arm64 (static, so that qemu-aarch64 runs it without libraries of its own)
HOST      := x86-64
HOST_CC_x86-64 := gcc -m64
HOST_CC_arm64  := aarch64-linux-gnu-gcc -static
HOST_CC   := $(HOST_CC_$(HOST))
HOST_OUT  := $(OUT)/$(HOST)
PROGRAM   := $(HOST_OUT)/wildarms

# The game's C, as port/Makefile has it for GCC. A variable that is never set holds 0 here, in every run and on every machine: on the console it
# holds what an earlier call has left on the stack.
GAME_CFLAGS := -std=gnu89 -O2 -w -Wno-error -Wno-int-conversion -Wno-incompatible-function-pointer-types -Wno-implicit-function-declaration \
    -Wno-return-type -Wno-return-mismatch -Wno-implicit-int -Wno-incompatible-pointer-types \
    -fno-builtin -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero \
    -DNON_MATCHING -DPORT -D_LANGUAGE_C -nostdinc -Iport/include -Iinclude -Iinclude/psyq -Isrc \
    -include port/include/game.h
PORT_WARN   := -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers
# an old way to write C that clang refuses: a function used above its definition
$(OUT)/ut0/src/ut0/card_files.o: GAME_CFLAGS += -include port/wasm/inside/card_files.h
PSYQ_CFLAGS := -std=gnu11 -O2 $(PORT_WARN) -fno-builtin \
    -DPORT -D_LANGUAGE_C -nostdinc -Iport/include -isystem include/psyq -Iport/sys
SYS_CFLAGS  := -std=gnu11 -O2 $(PORT_WARN) -Wno-macro-redefined -Wno-parentheses -D_GNU_SOURCE -D_WASI_EMULATED_SIGNAL -Iport/wasm/inside/include
RC_CFLAGS   := -std=gnu11 -O2 -w -DRC_DISABLE_LUA -DRC_HASH_NO_ROM -DRC_HASH_NO_ENCRYPTED -DRC_HASH_NO_ZIP -Iport/rcheevos/include -Iport/rcheevos/src

HEADERS   := $(wildcard include/*.h include/*/*.h port/include/*.h)
PORT_H    := $(wildcard port/include/*.h port/sys/*.h port/psyq/*.h port/wasm/inside/*.h port/wasm/inside/include/*.h port/wasm/inside/include/*/*.h)
MAKEFILES := port/Makefile port/wasm.mk

# files of port/sys/ that are about an i386 processor or an operating system: port/wasm/inside/ has something for each
REPLACED  := crash http lowmem cover twins soundtwins filmtwins window memory
SYS_C     := $(filter-out $(REPLACED:%=port/sys/%.c),$(wildcard port/sys/*.c))
INSIDE_C  := $(filter-out %/before.c %/first.c %/last.c,$(wildcard port/wasm/inside/*.c))
RC_C      := $(wildcard port/rcheevos/src/*.c port/rcheevos/src/*/*.c)
PSYQ_O    := $(patsubst port/%.c,$(OUT)/%.o,$(wildcard port/psyq/*.c))
PORTGAME_O := $(patsubst port/%.c,$(OUT)/%.o,$(wildcard port/game/*.c)) $(OUT)/wasm/inside/before.o
SYS_O     := $(patsubst port/%.c,$(OUT)/%.o,$(SYS_C) $(INSIDE_C) $(RC_C))

.DEFAULT_GOAL := all
all: $(PROGRAM)
.PRECIOUS: %.raw.s %.s
.SECONDARY:

$(WASMTOOL): port/tools/wasmtool.c port/tools/symbols.c port/tools/symbols.h
	@mkdir -p $(@D)
	gcc -O2 -Wall -o $@ $(filter %.c,$^)

$(NAMES): build/main.elf
	@mkdir -p $(@D)
	cat asm/*/psyq/*.s asm/*/psyq/*/*.s | sed -n 's/^glabel \([^ ,]*\).*/\1/p' | sort -u > $@

# $(1): what wasmtool is to do with it
FINISH = $(WASMTOOL) asm $(1) $(@:.o=.raw.s) $(@:.o=.s) $(@:.o=.calls) && $(WCC) -c -o $@ $(@:.o=.s)

define WASM_MODULE_RULES
$(1)_O := $$(patsubst build/$(1)/%,$(OUT)/$(1)/%,$$(sort $$(shell grep -o 'build/$(1)/src/[^ ()]*\.o' build/$(1).ld)))

$(OUT)/$(1)/%.o: %.c build/$(1).elf port/stateparts.txt $(WASMTOOL) $(NAMES) $$(HEADERS) $(MAKEFILES)
	@mkdir -p $$(@D)
	@echo "CC $(1) $$<"
	@$(WCC) $$(GAME_CFLAGS) -Xclang -disable-llvm-passes -S -emit-llvm -o - $$< | $(WASMTOOL) ir $(NAMES) $(1) | $(WCC) -w -O2 -S -o $$(@:.o=.raw.s) -x ir -
	@$$(call FINISH,game $(NAMES) "$(WRAPPED)" $(1))
endef
$(foreach m,$(MODULES),$(eval $(call WASM_MODULE_RULES,$(m))))
GAME_O := $(foreach m,$(MODULES),$($(m)_O))

# as a part of main: port/game/, and what comes before some functions of the game
$(OUT)/game/%.o: port/game/%.c build/main.elf $(WASMTOOL) $(NAMES) $(HEADERS) $(PORT_H) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(GAME_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,game $(NAMES) "$(WRAPPED)" main)
$(OUT)/wasm/inside/before.o: port/wasm/inside/before.c build/main.elf $(WASMTOOL) $(NAMES) $(HEADERS) $(PORT_H) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(GAME_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,game $(NAMES) "$(WRAPPED)" main)

$(OUT)/psyq/%.o: port/psyq/%.c $(PORT_H) $(WASMTOOL) $(NAMES) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(PSYQ_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,psyq $(NAMES) - -)

$(OUT)/psyq/finer.o: PSYQ_CFLAGS += -O3

$(OUT)/sys/%.o: port/sys/%.c $(PORT_H) $(WASMTOOL) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(SYS_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,own - - -)

$(OUT)/sys/achieve.o: SYS_CFLAGS += -DRC_DISABLE_LUA -DRC_HASH_NO_ROM -DRC_HASH_NO_ENCRYPTED -DRC_HASH_NO_ZIP -Iport/rcheevos/include
$(OUT)/sys/fine.o $(OUT)/sys/screen.o: SYS_CFLAGS += -O3

$(OUT)/wasm/inside/%.o: port/wasm/inside/%.c $(PORT_H) $(WASMTOOL) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(SYS_CFLAGS) -Iport/sys -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,own - - -)

$(OUT)/rcheevos/%.o: port/rcheevos/%.c $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(RC_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,own - - -)

ALL_O := $(GAME_O) $(PORTGAME_O) $(PSYQ_O) $(SYS_O)

# bridges between a call and a function that differ, functions that are missing, and the table of the modules
$(OUT)/link.s: $(ALL_O) $(WASMTOOL) $(foreach m,$(MODULES),build/$(m).elf)
	@printf '%s\n' $(ALL_O:.o=.calls) | $(WASMTOOL) link $(NAMES) $(MODULES) > $@ 2> $(OUT)/bridges.txt || { cat $(OUT)/bridges.txt; false; }
	@echo "$$(grep -c 'called as' $(OUT)/bridges.txt) bridges ($(OUT)/bridges.txt)"; grep missing $(OUT)/bridges.txt; true
$(OUT)/link.o: $(OUT)/link.s
	@$(WCC) -c -o $@ $<

# The block begins with the console's memory, as on the console (port/wasm/outside/block.c). Behind it, from 2 MB on, come our variables: first.o to last.o have
# between them those of the game's C, of the libraries and of port/game/, and the stacks they run on, which have to lie below 16 MB
# (port/README.md, 3). The table of functions grows no more: port/wasm/outside/calls.c reads it once.
WASM_LDFLAGS := -Wl,--global-base=2097152,--no-stack-first,-z,stack-size=1048576,--import-memory,--import-table,--max-memory=536870912 \
    -Wl,--fatal-warnings,--error-limit=0,--gc-sections,--strip-debug,-Map=$(OUT)/game.map \
    -Wl,--export=__stack_pointer,--export=lastResult -lwasi-emulated-signal

$(OUT)/linked.wasm: $(ALL_O) $(OUT)/link.o $(OUT)/wasm/inside/first.o $(OUT)/wasm/inside/last.o
	@printf '%s\n' $(OUT)/wasm/inside/first.o $(GAME_O) $(PORTGAME_O) $(PSYQ_O) $(OUT)/wasm/inside/last.o $(SYS_O) $(OUT)/link.o > $(OUT)/objects.txt
	$(WCC) -o $@ @$(OUT)/objects.txt $(WASM_LDFLAGS)
	@$(WASMTOOL) layout < $(OUT)/game.map

# Two things of the threads wasm2c cannot do yet: waiting for a word to change becomes a call of ours (port/wasm/outside/threads.c), and the memory
# is said not to be shared, which it is all the same: then each access is an ordinary one, and only those that are atomic in our C are so.
$(OUT)/game.wasm: $(OUT)/linked.wasm $(MAKEFILES)
	$(WABT)/bin/wasm2wat --enable-threads $< | sed -e 's/memory\.atomic\.wait32\( offset=0\)\?$$/call $$Host_Wait/' -e 's/memory\.atomic\.notify\( offset=0\)\?$$/call $$Host_Wake/' \
	    -e '/(import "env" "memory"/s/ shared//' > $(OUT)/game.wat
	! grep -n 'memory.atomic.\(wait\|notify\)\|atomic.*offset=.*wait' $(OUT)/game.wat
	$(WABT)/bin/wat2wasm --enable-threads --debug-names -o $@ $(OUT)/game.wat

PARTS     := 24
PART_C    := $(foreach i,$(shell seq 0 $$(( $(PARTS) - 1 ))),$(OUT)/c/game_$(i).c)
OUTSIDE_H := $(wildcard port/wasm/outside/*.h)
OUTSIDE_O := $(patsubst port/wasm/outside/%.c,$(HOST_OUT)/%.o,$(wildcard port/wasm/outside/*.c))
PART_O    := $(patsubst $(OUT)/c/%.c,$(HOST_OUT)/%.o,$(PART_C))

$(PART_C) &: $(OUT)/game.wasm $(MAKEFILES)
	@rm -rf $(OUT)/c; mkdir -p $(OUT)/c
	$(WABT)/bin/wasm2c --enable-threads --disable-tail-call --num-outputs=$(PARTS) -n game -o $(OUT)/c/game.c $<
	@sed -i 's/^#include "game-impl.h"$$/&\n#include "after.h"/' $(PART_C)

# An access outside the block's memory is a fault of the processor, so nothing has to be looked at before one; and one whose result is not used may go.
HOST_CFLAGS := -std=gnu11 -O2 -fno-strict-aliasing -fwrapv -pthread -I$(WABT)/include -Iport/wasm/outside -I$(OUT)/c \
    -DWASM_RT_NONCONFORMING_ALLOW_OOB_READ_ELIMINATION=1 -DWASM_RT_USE_MMAP=1 -DWASM_RT_MEMCHECK_GUARD_PAGES=1

$(HOST_OUT)/game_%.o: $(OUT)/c/game_%.c $(OUTSIDE_H)
	@mkdir -p $(@D)
	@echo "CC $(HOST) $<"
	@$(HOST_CC) $(HOST_CFLAGS) -w -c -o $@ $<
$(HOST_OUT)/%.o: port/wasm/outside/%.c $(OUTSIDE_H) $(PART_C)
	@mkdir -p $(@D)
	@echo "CC $(HOST) $<"
	@$(HOST_CC) $(HOST_CFLAGS) -D_GNU_SOURCE -Wall -c -o $@ $<

$(PROGRAM): $(PART_O) $(OUTSIDE_O)
	$(HOST_CC) -o $@ $^ -lm -pthread -rdynamic
ifeq ($(HOST),x86-64)
	@$@ --state-parts | port/tools/stateparts.py port/stateparts.txt
endif

clean:
	rm -rf $(OUT)

.PHONY: all clean
