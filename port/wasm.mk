# wasm.mk -- the 64-bit program: make -C port WASM=1, in the image wildarms-wasm (port/README.md, "64 bits")
#
# Everything of the port is compiled for wasm32, where pointers and long have 4 bytes, as on the console. wasm2c makes C of the whole, and an
# ordinary 64-bit compiler makes the program of that. What is an operating system's work is not in it: port/wasm/outside/. Nothing of this touches
# the 32-bit builds, and all of it goes to build/port/wasm.
#
# The last arrow is port/wasm/host.mk, which a Mac does with its own compiler. Another processor: make WASM=1 HOST=arm64 (for qemu-aarch64), another way to speak
# to the system: HOST=plain.
#
# Every recipe is plain commands and nothing of a shell's: no pipe, no "<", no program that only Linux has. Setup runs the same commands on machines that have no
# make and no shell, and gets them from these recipes (STEPS, at the end; port/setup/).
#
#     .c  --clang-->  .raw.s  --wasmtool-->  .s  --clang-->  .o  --wasm-ld-->  game.wasm  --wasm2c-->  game_*.c  --cc-->  wildarms
OUT       := build/port/wasm
WASI      := /opt/wasi-sdk
WASI_ROOT := $(WASI)/share/wasi-sysroot
WASI_RT   := $(wildcard $(WASI)/lib/clang/*/lib/wasm32-unknown-wasip1-threads/libclang_rt.builtins.a)
WASM_LD   := $(WASI)/bin/wasm-ld
WABT      := /opt/wabt
SDL_H     := /opt/sdl/include
TOOL_CC   := gcc -O2 -Wall
WCC       := $(WASI)/bin/clang --target=wasm32-wasip1-threads -pthread -msimd128 -matomics -mbulk-memory -fwrapv -fno-strict-aliasing -fsigned-char -Qunused-arguments
WASMTOOL  := $(OUT)/tools/wasmtool

# The game's C, as port/Makefile has it for GCC. A variable that is never set holds 0 here, in every run and on every machine: on the console it
# holds what an earlier call has left on the stack.
GAME_CFLAGS := -std=gnu89 -O2 -w -Wno-error -Wno-int-conversion -Wno-incompatible-function-pointer-types -Wno-implicit-function-declaration \
    -Wno-return-type -Wno-return-mismatch -Wno-implicit-int -Wno-incompatible-pointer-types \
    -fno-builtin -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero \
    -DNON_MATCHING -DPORT -D_LANGUAGE_C -nostdinc -Iport/include -Iinclude -I$(SDK) -Isrc \
    -include port/include/game.h
PORT_WARN   := -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers
# an old way to write C that clang refuses: a function used above its definition
$(OUT)/ut0/src/ut0/card_files.o: GAME_CFLAGS += -include port/wasm/inside/card_files.h
PSYQ_CFLAGS := -std=gnu11 -O2 $(PORT_WARN) -fno-builtin \
    -DPORT -D_LANGUAGE_C -nostdinc -Iport/include -isystem $(SDK) -Iport/sys
SYS_CFLAGS  := -std=gnu11 -O2 $(PORT_WARN) -Wno-macro-redefined -Wno-parentheses -D_GNU_SOURCE -D_WASI_EMULATED_SIGNAL -Iport/wasm/inside/include -I$(SDL_H)
RC_CFLAGS   := -std=gnu11 -O2 -w -DRC_DISABLE_LUA -DRC_HASH_NO_ROM -DRC_HASH_NO_ENCRYPTED -DRC_HASH_NO_ZIP -Iport/rcheevos/include -Iport/rcheevos/src


HEADERS   := $(wildcard include/*.h include/*/*.h port/include/*.h $(SDK)/*.h $(SDK)/*/*.h)
PORT_H    := $(wildcard port/include/*.h $(SDK)/*.h $(SDK)/*/*.h port/sys/*.h port/psyq/*.h port/wasm/inside/*.h port/wasm/inside/include/*.h port/wasm/inside/include/*/*.h)
MAKEFILES := port/Makefile port/wasm.mk
all:

# files of port/sys/ that are about an i386 processor or an operating system: port/wasm/inside/ has something for each
REPLACED  := crash http lowmem cover twins soundtwins filmtwins memory
SYS_C     := $(filter-out $(REPLACED:%=port/sys/%.c),$(wildcard port/sys/*.c))
INSIDE_C  := $(filter-out %/before.c %/first.c %/last.c,$(wildcard port/wasm/inside/*.c))
RC_C      := $(wildcard port/rcheevos/src/*.c port/rcheevos/src/*/*.c)
PSYQ_O    := $(patsubst port/%.c,$(OUT)/%.o,$(wildcard port/psyq/*.c))
PORTGAME_O := $(patsubst port/%.c,$(OUT)/%.o,$(wildcard port/game/*.c)) $(OUT)/wasm/inside/before.o
SYS_O     := $(patsubst port/%.c,$(OUT)/%.o,$(SYS_C) $(INSIDE_C) $(RC_C) port/stb/stb_vorbis.c)

.PRECIOUS: %.raw.s %.s
.SECONDARY:

$(WASMTOOL): port/tools/wasmtool.c port/tools/symbols.c port/tools/symbols.h
	@mkdir -p $(@D)
	$(TOOL_CC) -o $@ $(filter %.c,$^)

# $(1): what wasmtool is to do with it
FINISH = $(WASMTOOL) asm $(1) $(@:.o=.raw.s) $(@:.o=.s) $(@:.o=.calls) && $(WCC) -c -o $@ $(@:.o=.s)

define WASM_MODULE_RULES
$(1)_O := $$(patsubst %.c,$(OUT)/$(1)/%.o,$$(call SOURCES,$(1)))

$(OUT)/$(1)/%.o: %.c $(LIST) port/stateparts.txt $(WASMTOOL) $$(HEADERS) $(MAKEFILES)
	@mkdir -p $$(@D)
	@echo "CC $(1) $$<"
	@$(WCC) $$(GAME_CFLAGS) -Xclang -disable-llvm-passes -S -emit-llvm -o $$(@:.o=.raw.ll) $$<
	@$(WASMTOOL) ir $(1) $$(@:.o=.raw.ll) $$(@:.o=.ll)
	@$(WCC) -w -O2 -S -o $$(@:.o=.raw.s) -x ir $$(@:.o=.ll)
	@$$(call FINISH,game "$(WRAPPED)" $(1))
endef
$(foreach m,$(MODULES),$(eval $(call WASM_MODULE_RULES,$(m))))
GAME_O := $(foreach m,$(MODULES),$($(m)_O))

# as a part of main: port/game/, and what comes before some functions of the game
$(OUT)/game/%.o: port/game/%.c $(LIST) $(WASMTOOL) $(HEADERS) $(PORT_H) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(GAME_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,game "$(WRAPPED)" main)
$(OUT)/wasm/inside/before.o: port/wasm/inside/before.c $(LIST) $(WASMTOOL) $(HEADERS) $(PORT_H) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(GAME_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,game "$(WRAPPED)" main)

$(OUT)/psyq/%.o: port/psyq/%.c $(PORT_H) $(LIST) $(WASMTOOL) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(PSYQ_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,psyq - -)

$(OUT)/psyq/finer.o: PSYQ_CFLAGS += -O3

$(OUT)/sys/%.o: port/sys/%.c $(PORT_H) $(WASMTOOL) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(SYS_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,own - -)

$(OUT)/sys/achieve.o: SYS_CFLAGS += -DRC_DISABLE_LUA -DRC_HASH_NO_ROM -DRC_HASH_NO_ENCRYPTED -DRC_HASH_NO_ZIP -Iport/rcheevos/include
$(OUT)/sys/fine.o $(OUT)/sys/screen.o: SYS_CFLAGS += -O3

$(OUT)/wasm/inside/%.o: port/wasm/inside/%.c $(PORT_H) $(WASMTOOL) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(SYS_CFLAGS) -Iport/sys -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,own - -)

$(OUT)/rcheevos/%.o: port/rcheevos/%.c $(WASMTOOL) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) $(RC_CFLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,own - -)

$(OUT)/sys/soundfile.o: SYS_CFLAGS += $(STB_FLAGS)
$(OUT)/sys/soundfile.o: port/stb/stb_vorbis.c

$(OUT)/stb/%.o: port/stb/%.c $(WASMTOOL) $(MAKEFILES)
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(WCC) -std=gnu11 -O2 -w $(STB_FLAGS) -S -o $(@:.o=.raw.s) $<
	@$(call FINISH,own - -)

ALL_O := $(GAME_O) $(PORTGAME_O) $(PSYQ_O) $(SYS_O)

# bridges between a call and a function that differ, functions that are missing, and the table of the modules
$(OUT)/link.s: $(ALL_O) $(WASMTOOL) $(LIST)
	@printf '%s\n' $(ALL_O:.o=.calls) > $(OUT)/calls.txt
	@$(WASMTOOL) link $(OUT)/calls.txt $@ $(OUT)/bridges.txt $(MODULES)
$(OUT)/link.o: $(OUT)/link.s
	@$(WCC) -c -o $@ $<

# The block begins with the console's memory, as on the console (port/wasm/outside/block.c). Behind it, from 2 MB on, come our variables: first.o to last.o have
# between them those of the game's C, of the libraries and of port/game/, and the stacks they run on, which have to lie below 16 MB
# (port/README.md, 3). The table of functions grows no more: port/wasm/outside/calls.c reads it once.
WASM_LDFLAGS := --global-base=2097152 --no-stack-first -z stack-size=1048576 --shared-memory --import-memory --import-table --max-memory=536870912 \
    --fatal-warnings --error-limit=0 --gc-sections --strip-debug -Map=$(OUT)/game.map \
    --export=__stack_pointer --export=lastResult --export=frameCount --export=malloc --export=free
WASI_LIB     := $(WASI_ROOT)/lib/wasm32-wasip1-threads

$(OUT)/linked.wasm: $(ALL_O) $(OUT)/link.o $(OUT)/wasm/inside/first.o $(OUT)/wasm/inside/last.o
	@printf '%s\n' $(OUT)/wasm/inside/first.o $(GAME_O) $(PORTGAME_O) $(PSYQ_O) $(OUT)/wasm/inside/last.o $(SYS_O) $(OUT)/link.o > $(OUT)/objects.txt
	$(WASM_LD) -m wasm32 -o $@ $(WASI_LIB)/crt1-command.o @$(OUT)/objects.txt $(WASM_LDFLAGS) -L$(WASI_LIB) -lwasi-emulated-signal -lpthread -lc $(WASI_RT)
	@$(WASMTOOL) layout $(OUT)/game.map

# Two things of the threads wasm2c cannot do yet: wasmtool changes them in the text of the whole (RewriteWat).
$(OUT)/game.wasm: $(OUT)/linked.wasm $(MAKEFILES)
	$(WABT)/bin/wasm2wat --enable-threads -o $(OUT)/linked.wat $<
	$(WASMTOOL) wat $(OUT)/linked.wat $(OUT)/game.wat
	$(WABT)/bin/wat2wasm --enable-threads --debug-names -o $@ $(OUT)/game.wat

# From here on it is work for any machine's own compiler.
include port/wasm/host.mk

$(PART_C) &: $(OUT)/game.wasm $(MAKEFILES)
	@rm -rf $(GENERATED); mkdir -p $(GENERATED)
	$(WABT)/bin/wasm2c --enable-threads --disable-tail-call --num-outputs=$(PARTS) -n game -o $(GENERATED)/game.c $<
	@$(WASMTOOL) parts port/wasm/outside/after.h $(GENERATED) $(PARTS)

# what the generated C and the outside include of others: the types of wasm2c, the 128-bit numbers for every processor, and SDL2
$(PART_O) $(OUTSIDE_O): $(LIB_H)/there
$(LIB_H)/there: $(MAKEFILES)
	@rm -rf $(LIB_H); mkdir -p $(LIB_H)
	cp -r $(WABT)/include/wasm-rt*.h /usr/include/simde $(SDL_H)/SDL2 $(LIB_H)/
	@touch $@

ifeq ($(HOST),x86-64)
all: parts
parts: $(PROGRAM)
	@$< --state-parts | port/tools/stateparts.py port/stateparts.txt
endif

.PHONY: parts

# make ... STEPS=FILE builds nothing: what would be run goes into that file, with what it reads and writes (port/setup/note.sh). Setup's list is made of it.
ifdef STEPS
SHELL := port/setup/note.sh
export STEPS
export STEP_WRITES = $(if $(filter $@,$(PART_C)),$(PART_C) $(GENERATED)/game-impl.h,$@)
export STEP_READS  = $^
endif
