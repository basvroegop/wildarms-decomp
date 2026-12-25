# The native port: port/pk make -C port -j8. Output: build/port/wildarms.
#
# Needs a finished matching build (tools/dk make split, tools/dk make -j8): the symbol tables of build/<module>.elf
# say where the game's data lives in memory (port/README.md, "How the data and the overlays work").
ROOT    := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)
ifneq ($(CURDIR),$(ROOT))
# everything runs from the root of the checkout, as in the matching build
.PHONY: all clean
all clean $(filter-out all clean,$(MAKECMDGOALS)):
	@$(MAKE) --no-print-directory -C $(ROOT) -f port/Makefile $@
else

SHELL       := /bin/bash
.SHELLFLAGS := -o pipefail -c
.DELETE_ON_ERROR:
.SUFFIXES:

# On a Mac only the last step of the 64-bit program is made, from C that came from elsewhere.
ifeq ($(HOST),mac)
include port/wasm/host.mk
else

OUT     := build/port
PROGRAM := $(OUT)/wildarms
CC      := gcc -m32
OBJCOPY := objcopy
MODFLAGS :=
LEAD    :=
HOST_C  := $(wildcard port/sys/*.c)
# functions of the game that the port has something to do before, or instead (port/sys/before.S, or __wrap_X in port/game/)
WRAPPED := Fld_AddLayers Fld_RunAnim Snd_Play Snd_PlayPanned Btl_DrawWipe Btl_UseItem Menu_EnterScreen \
           Menu_SetDrawTarget Menu_WinDrawPanels Menu_DrawHelp Btl_DrawTargetCursor Fld_AddQuadLists \
           Menu_OpenController Menu_ControllerInput Menu_DrawController \
           Menu_OptionsWinOpen Menu_OptionsWinUpdate Menu_OptionsWinDraw \
           Menu_RunMainMenu Menu_StepSprites Menu_DrawSprites
# make -C port WINDOWS=1: a program for Windows, in build/port/windows (port/README.md, "For Windows")
ifdef WINDOWS
include port/windows.mk
endif

MODULES := boot opening main ut0 $(shell seq -f 'cdef%02g' 0 12) $(shell seq -f 'cdgd%02g' 0 20) \
           $(shell printf 'cdstg%03d ' $$(seq 0 24) $$(seq 26 127))
$(foreach m,$(MODULES),$(if $(wildcard build/$(m).elf),,$(error build/$(m).elf is missing: run tools/dk make split && tools/dk make -j8)))

# make -C port WASM=1: a 64-bit program, in build/port/wasm (port/README.md, "64 bits")
ifdef WASM
include port/wasm.mk
else

# The game's C, as the PlayStation's compiler saw it: old C, pointers that alias, shifts and sums that wrap, tentative
# definitions, char signed. -O1 keeps the drafts' and the originals' evaluation order close to what is written.
# Loops may read past an array's end, as the original does: the tables lie where they lay on the console.
GAME_CFLAGS := -std=gnu89 -O1 -g1 -w -fcommon -fwrapv -fno-strict-aliasing -fno-aggressive-loop-optimizations \
    -fno-builtin -fno-pic -fno-pie -fno-stack-protector -fno-omit-frame-pointer -fno-delete-null-pointer-checks -fno-asynchronous-unwind-tables \
    -ffunction-sections -fcf-protection=none -mno-sse -mno-mmx \
    -DNON_MATCHING -DPORT -D_LANGUAGE_C -nostdinc -Iport/include -Iinclude -Iinclude/psyq -Isrc \
    -include port/include/game.h
# The port's own code. port/psyq/ sees the SDK's headers, port/sys/ the host's.
PORT_WARN   := -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers
PSYQ_CFLAGS := -std=gnu11 -O2 -g $(PORT_WARN) -fwrapv -fno-strict-aliasing -fno-builtin -fno-tree-loop-distribute-patterns -fno-pic -fno-pie \
    -fno-omit-frame-pointer \
    -DPORT -D_LANGUAGE_C -nostdinc -Iport/include -isystem include/psyq -Iport/sys
SYS_CFLAGS  := -std=gnu11 -D_FILE_OFFSET_BITS=64 -O2 -g $(PORT_WARN) -fwrapv -fno-strict-aliasing -fno-pic -fno-pie -fno-omit-frame-pointer

# The variables of the game's C and of the libraries go to two sections of their own, which port/sys/program.c brings
# back to their first state when a program starts. port/sys/ keeps its own: it is the console and the player's machine.
RENAME_DATA := --rename-section .data=program_data --rename-section .bss=program_bss

HEADERS  := $(wildcard include/*.h include/*/*.h port/include/*.h)
PORT_H   := $(wildcard port/include/*.h port/sys/*.h port/psyq/*.h)
MODTOOL  := $(OUT)/tools/modtool
NAMES    := $(OUT)/psyq.names

PSYQ_O   := $(patsubst port/%.c,$(OUT)/%.o,$(wildcard port/psyq/*.c))
PORTGAME_O := $(patsubst port/%.c,$(OUT)/%.o,$(wildcard port/game/*.c))
SYS_O    := $(patsubst port/%.c,$(OUT)/%.o,$(HOST_C)) \
            $(patsubst port/%.S,$(OUT)/%.o,$(wildcard port/sys/*.S))

# rcheevos, the library of RetroAchievements (port/rcheevos/PORT.txt), for port/sys/achieve.c. Its variables are no part of a save state: what it
# has to say about one it says itself (rc_client_serialize_progress).
RC_CFLAGS := -std=gnu11 -D_FILE_OFFSET_BITS=64 -O2 -g -w -fwrapv -fno-strict-aliasing -fno-pic -fno-pie -fno-omit-frame-pointer \
    -DRC_DISABLE_LUA -DRC_HASH_NO_ROM -DRC_HASH_NO_ENCRYPTED -DRC_HASH_NO_ZIP -Iport/rcheevos/include -Iport/rcheevos/src
RC_O      := $(patsubst port/%.c,$(OUT)/%.o,$(wildcard port/rcheevos/src/*.c port/rcheevos/src/*/*.c))

all: $(PROGRAM) $(OUT)/tools/wavcheck

$(MODTOOL): port/tools/modtool.c port/tools/symbols.c port/tools/symbols.h
	@mkdir -p $(@D)
	gcc -O2 -Wall -o $@ $(filter %.c,$^)

$(OUT)/tools/wavcheck: port/tools/wavcheck.c
	@mkdir -p $(@D)
	gcc -O2 -Wall -o $@ $< -lm

# every function of the PsyQ libraries, in main, boot, opening and the map programs' start-up code
$(NAMES): build/main.elf
	@mkdir -p $(@D)
	cat asm/*/psyq/*.s asm/*/psyq/*/*.s | sed -n 's/^glabel \([^ ,]*\).*/\1/p' | sort -u > $@

# One module: its C files (the ones its linker script names) compiled, the globals made absolute, the functions
# renamed. The object is build/port/<module>/<path>.o.
define MODULE_RULES
$(1)_O := $$(patsubst build/$(1)/%,$(OUT)/$(1)/%,$$(sort $$(shell grep -o 'build/$(1)/src/[^ ()]*\.o' build/$(1).ld)))

$(OUT)/$(1)/names: build/$(1).elf $(MODTOOL) $(NAMES)
	@mkdir -p $$(@D)
	@$(MODTOOL) $(MODFLAGS) names $(NAMES) $(1) > $$@

$(OUT)/$(1)/%.o: %.c $(OUT)/$(1)/names $$(HEADERS) port/Makefile
	@mkdir -p $$(@D)
	@echo "CC $(1) $$<"
	@$(CC) $(GAME_CFLAGS) -S -o $$(@:.o=.gcc.s) $$<
	@$(MODTOOL) $(MODFLAGS) asm $(1) $$(@:.o=.gcc.s) $$(@:.o=.s) $$(@:.o=.sizes)
	@$(CC) -c -o $$@ $$(@:.o=.s)
	@$(OBJCOPY) $(RENAME_DATA) --redefine-syms=$(OUT)/$(1)/names $$@
endef
$(foreach m,$(MODULES),$(eval $(call MODULE_RULES,$(m))))
GAME_O := $(foreach m,$(MODULES),$($(m)_O))

# functions of the game written again for the port, and what the scripted player needs of the game: they are compiled as
# a part of main, so they see its headers, its globals and its functions
$(OUT)/game/%.o: port/game/%.c $(OUT)/main/names $(HEADERS) $(wildcard port/game/*.h port/psyq/*.h) port/Makefile
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(CC) $(GAME_CFLAGS) -S -o $(@:.o=.gcc.s) $<
	@$(MODTOOL) $(MODFLAGS) asm main $(@:.o=.gcc.s) $(@:.o=.s) $(@:.o=.sizes)
	@$(CC) -c -o $@ $(@:.o=.s)
	@$(OBJCOPY) $(RENAME_DATA) --redefine-syms=$(OUT)/main/names $@

# the finer picture has up to sixteen times the dots: every processor of a PC works on several at once
$(OUT)/psyq/finer.o: PSYQ_CFLAGS += -O3 -fomit-frame-pointer -msse2 -mfpmath=sse -mstackrealign
$(OUT)/sys/fine.o $(OUT)/sys/screen.o: SYS_CFLAGS += -O3 -msse2 -mstackrealign

$(OUT)/psyq/%.o: port/psyq/%.c $(PORT_H) $(NAMES) port/Makefile
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(CC) $(PSYQ_CFLAGS) -c -o $@ $<
	@sed 's/\(.*\)/$(LEAD)\1 $(LEAD)psx_\1/' $(NAMES) > $@.names
	@$(OBJCOPY) $(RENAME_DATA) --redefine-syms=$@.names $@

$(OUT)/sys/%.o: port/sys/%.c $(PORT_H) port/Makefile
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(CC) $(SYS_CFLAGS) -c -o $@ $<

$(OUT)/sys/achieve.o: SYS_CFLAGS += -DRC_DISABLE_LUA -DRC_HASH_NO_ROM -DRC_HASH_NO_ENCRYPTED -DRC_HASH_NO_ZIP -Iport/rcheevos/include

$(OUT)/rcheevos/%.o: port/rcheevos/%.c $(wildcard port/rcheevos/include/*.h port/rcheevos/src/*.h port/rcheevos/src/*/*.h) port/Makefile
	@mkdir -p $(@D)
	@echo "CC $<"
	@$(CC) $(RC_CFLAGS) -c -o $@ $<

$(OUT)/sys/%.o: port/sys/%.S port/Makefile
	@mkdir -p $(@D)
	@$(CC) -c -o $@ $<

$(OUT)/modules.s: $(MODTOOL) $(NAMES) $(foreach m,$(MODULES),build/$(m).elf)
	$(MODTOOL) $(MODFLAGS) table $(NAMES) $(MODULES) > $@

$(OUT)/modules.o: $(OUT)/modules.s
	$(CC) -c -o $@ $<

# Library functions the game calls and port/psyq/ does not have yet: each becomes a function that stops the program
# with its name. build/port/missing.txt lists them.
$(OUT)/missing.s: $(GAME_O) $(PORTGAME_O) $(PSYQ_O) $(SYS_O)
	@nm $(GAME_O) $(PORTGAME_O) $(PSYQ_O) $(SYS_O) | awk 'NF == 2 && $$1 == "U" && $$2 ~ /^psx_/ { want[$$2] = 1 } \
	    NF == 3 && $$2 ~ /[TDBRC]/ { have[$$3] = 1 } \
	    END { for ( s in want ) if ( !( s in have ) ) print substr( s, 5 ) }' | sort > $(OUT)/missing.txt
	@awk '{ printf "\t.globl psx_%s\npsx_%s:\n\tpushl $$1f\n\tcall Port_MissingFunction\n\t.pushsection .rodata\n1:\t.string \"%s\"\n\t.popsection\n", $$1, $$1, $$1 } \
	    END { print "\t.section .note.GNU-stack,\"\",@progbits" }' $(OUT)/missing.txt > $@
	@echo "$$(wc -l < $(OUT)/missing.txt) library functions missing ($(OUT)/missing.txt)"

$(OUT)/missing.o: $(OUT)/missing.s
	@$(CC) -c -o $@ $<

# Whatever can be a primitive lies between 2 MB and 16 MB, so that a tag's 24 bits can hold its address (port/README.md, 3): port/layout.ld
# puts every variable of the game, of port/game/ and of port/psyq/ first, and the stacks they run on. None may end above LOW_END,
# which leaves 4 MB to spare. No list of names: a new variable of theirs is in those sections, or linking fails (RENAME_DATA).
# What port/sys/ has is behind them and may be anywhere. addPrim looks at the address once more (port/include/libgpu.h).
LOW_END := 00c00000
NM      ?= nm
CHECK_LAYOUT = $(NM) -n $@ | awk -v lead='$(LEAD)' -v end=$(LOW_END) '\
    isIn && $$1 > end { print "a variable that may be in a primitive\x27s tag ends above " end ": " name " at " at ", to " $$1; bad = 1 } \
    { name = $$3; at = $$1 } \
    $$3 == "low_from" { isIn = 1; seen += $$1 >= "00200000" } \
    $$3 == "low_to" { isIn = 0; seen++ } \
    $$3 == lead "gameStack" { seen += isIn } \
    END { if ( seen != 3 ) { print "the variables do not lie as in port/layout.ld"; bad = 1 } exit bad }'

# now: every function of the system's libraries is looked up at the start. Later it would be done at its first call, on the game's stack, and leave
# addresses of the system there, for effects of the game that read what is left (port/README.md, "A higher resolution").
LDFLAGS := -no-pie -Wl,-z,now -T port/layout.ld -Wl,-Ttext-segment=0x400000 -Wl,--gc-sections -Wl,-Map=$(OUT)/wildarms.map -Wl,-z,noexecstack \
    $(WRAPPED:%=-Wl,--wrap=%)

$(OUT)/wildarms: $(GAME_O) $(PORTGAME_O) $(PSYQ_O) $(SYS_O) $(RC_O) $(OUT)/modules.o $(OUT)/missing.o port/layout.ld port/stateless.txt port/stateparts.txt port/Makefile
	@objdump -ht $(GAME_O) $(PORTGAME_O) $(PSYQ_O) | awk '/file format/ { file = $$1 } \
	    ( $$2 ~ /^\.(data|bss)($$|\.)/ && $$2 !~ /rel\.ro/ && $$3 !~ /^0*$$/ ) || / \*COM\*/ { print file, $$0; bad = 1 } \
	    END { if ( bad ) print "variables that no program start makes new (RENAME_DATA)"; exit bad }'
	@printf '%s\n' $(filter %.o,$^) > $(OUT)/objects.txt
	$(CC) $(LDFLAGS) -o $@ @$(OUT)/objects.txt -lm -ldl -pthread
	@$(CHECK_LAYOUT)
	@$(if $(ZEROES),:,$(MODTOOL) states) port/stateless.txt $(filter-out $(RC_O) $(OUT)/modules.o $(OUT)/missing.o,$(filter %.o,$^))
	@$@ --state-parts | port/tools/stateparts.py port/stateparts.txt $(ADD_PARTS)
	@cat $(OUT)/*/src/*/*.sizes 2>/dev/null | sort -u > $(OUT)/sizes.txt; if [ -s $(OUT)/sizes.txt ]; then echo "types laid out differently:"; cat $(OUT)/sizes.txt; fi

# writes new parts of a save state into the list
state-parts:
	@touch port/stateparts.txt
	@$(MAKE) --no-print-directory -C port ADD_PARTS=--add

# For port/tests/states.py: another build of the same port. Every address of ours is another one, and a save state has a part that the ordinary build
# does not know, in its second version.
OTHER    := $(OUT)/other
OTHER_O  := $(OTHER)/first.o $(OTHER)/state.o $(OTHER)/statetest.o
$(OTHER)/first.o: port/tests/states/first.c port/Makefile
	@mkdir -p $(@D)
	$(CC) $(SYS_CFLAGS) -c -o $@ $<
$(OTHER)/%.o: port/sys/%.c $(PORT_H) port/Makefile
	@mkdir -p $(@D)
	$(CC) $(SYS_CFLAGS) -DOTHER_BUILD -c -o $@ $<
$(OUT)/wildarms-other: $(PROGRAM) $(OTHER_O)
	$(CC) $(LDFLAGS) -Wl,-u,firstCode,-u,firstData,-u,firstZeroes,-u,firstText,-Map=$(OTHER)/map -o $@ $(OTHER)/first.o \
	    $$(grep -v '/sys/state\.o\|/sys/statetest\.o' $(OUT)/objects.txt) $(OTHER)/state.o $(OTHER)/statetest.o -lm -ldl -pthread
	@$(CHECK_LAYOUT)
other: $(OUT)/wildarms-other

# For port/tests/wasm.py: the same port once more, with 0 in every variable that a function reads before it has put something in it. The console's
# functions find there what the last function left on the stack, and copy it into their tables now and then. The 64-bit program (WASM=1) has 0 there.
zeroes:
	@$(MAKE) --no-print-directory -C port ZEROES=1 OUT=build/port/zeroes CC="$(CC) -ftrivial-auto-var-init=zero"

clean:
	rm -rf $(OUT)

.PHONY: all clean state-parts other zeroes
endif
endif
endif
