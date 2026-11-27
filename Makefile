# Wild Arms (SCUS-94608) matching decomp. Run inside the toolchain: tools/dk make
# Targets: split (regenerate asm/ and build/*.ld), all (build), check (byte gate of every module).

# A failing stage of the cpp | cc1 | maspsx | as pipe must fail the build (cc1 errors were silently lost).
SHELL       := /bin/bash
.SHELLFLAGS := -o pipefail -c
# ...and must not leave its half-written object behind to look up to date on the next make.
.DELETE_ON_ERROR:

CROSS   := mips-linux-gnu-
AS      := $(CROSS)as
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy
CPP     := cpp -P
CC_VER  ?= 2.7.2
CC1     := /opt/cc/$(CC_VER)/cc1
MASPSX  := python3 /opt/maspsx/maspsx.py

ASFLAGS := -EL -march=r3000 -mtune=r3000 -no-pad-sections -G0 -Iinclude
# maspsx alone decides $gp (like aspsx: only for this file's .sdata/.sbss and small commons), so GNU as gets -G0.
ASFLAGS_C := -EL -march=r3000 -mtune=r3000 -no-pad-sections -G0 -Iinclude
# GCC 2.7.2 -O2 -G8: settled by trial matches (AGENTS.md section 2).
CFLAGS  := -O2 -G8 -quiet -w
CPPFLAGS := -Iinclude -Iinclude/psyq -Isrc -D_LANGUAGE_C -DUSE_INCLUDE_ASM -undef -nostdinc -D__GNUC__=2 -Dmips -D__mips__
# aspsx 2.6x (2.60-2.69 behave the same in maspsx): $gp+offset for the file's own .sdata, never for commons (AGENTS.md).
MASPSX_FLAGS := --aspsx-version=2.60 --expand-div --use-comm-section -G8

# Each module is one splat target: config/<m>.yaml, config/symbols.<m>.txt, src/<m>/, asm/<m>/, build/<m>.exe
# (AGENTS.md section 1). boot = SCUS_946.08, opening = OPENING.EXE, main = WILDARMS.EXE.
MODULES := main boot opening

all: $(foreach m,$(MODULES),build/$(m).exe)

# The bss is a NOLOAD section (ld_bss_is_noload), so spimdisasm sizes every .sbss/.bss subsegment and a
# C unit's own .sbss/.bss (the dot form) lands at its address. Its start is pinned to the end of .sdata:
# the C objects' empty .bss sections are 16-aligned and would otherwise move it up (AGENTS.md). A module
# without .sdata keeps splat's placement.
split:
	rm -rf asm
	set -e; for m in $(MODULES); do \
	  splat split config/$$m.yaml; \
	  if grep -q "^ *$${m}_SDATA_END = " build/$$m.ld; then \
	    sed -i "s/^    \.$${m}_bss (NOLOAD) :/    .$${m}_bss $${m}_SDATA_END (NOLOAD) :/" build/$$m.ld; \
	  fi; \
	done

HEADERS := $(wildcard include/*.h include/*/*.h)

# Objects: assembly from asm/<m>/ (INCLUDE_ASM pulls in the nonmatchings), C from src/<m>/, and the binary
# assets the module's linker script names (each module has its own asset_path).
# Pattern rules per module: build/<m>/<path>.o from <path>.s, <path>.c or <path>.bin.
# A unit's object also depends on the asm its INCLUDE_ASMs pull in (asm/<m>/nonmatchings/<unit>/), so a
# re-split rebuilds it. dmpsx then does what Sony's DMPSX did after ccpsx -c: the GTE placeholders of
# inline_c.h become real COP2 commands (tools/src/dmpsx.c). It only touches .text placeholders, so objects
# without GTE macros stay as they were.
.SECONDEXPANSION:
define MODULE_RULES
$(1)_S   := $$(shell find asm/$(1) -name '*.s' -not -path '*/nonmatchings/*' -not -path '*/matchings/*' 2>/dev/null)
$(1)_C   := $$(shell find src/$(1) -name '*.c' 2>/dev/null)
$(1)_B   := $$(patsubst build/$(1)/%.o,%.bin,$$(sort $$(shell grep -o 'build/$(1)/[^ ()]*\.o' build/$(1).ld 2>/dev/null | \
            grep -v -e '^build/$(1)/asm/' -e '^build/$(1)/src/')))
$(1)_O   := $$(patsubst %.s,build/$(1)/%.o,$$($(1)_S)) $$(patsubst %.c,build/$(1)/%.o,$$($(1)_C)) \
            $$(patsubst %.bin,build/$(1)/%.o,$$($(1)_B))

build/$(1).elf: $$($(1)_O) build/$(1).ld
	$$(LD) -EL -T build/$(1).ld -T build/$(1).undefined_syms_auto.txt -T build/$(1).undefined_funcs_auto.txt \
	    -Map build/$(1).map --no-check-sections -o $$@

build/$(1).exe: build/$(1).elf
	$$(OBJCOPY) -O binary $$< $$@

build/$(1)/%.o: %.s
	@mkdir -p $$(dir $$@)
	$$(AS) $$(ASFLAGS) -o $$@ $$<

build/$(1)/%.o: %.c Makefile $$(HEADERS) $$$$(wildcard asm/$(1)/nonmatchings/$$$$(notdir $$$$*)/*.s) build/tools/dmpsx
	@mkdir -p $$(dir $$@)
	$$(CPP) $$(CPPFLAGS) $$< | $$(CC1) $$(CFLAGS) | $$(MASPSX) $$(MASPSX_FLAGS) | $$(AS) $$(ASFLAGS_C) -o $$@
	build/tools/dmpsx $$@

build/$(1)/%.o: %.bin
	@mkdir -p $$(dir $$@)
	$$(OBJCOPY) -I binary -O elf32-tradlittlemips -B mips $$< $$@
endef
$(foreach m,$(MODULES),$(eval $(call MODULE_RULES,$(m))))

# The byte gate: every rebuilt module must equal the retail file.
check: all
	sha1sum -c config/checksums.sha1

# Campaign tools, in C, built with the container's gcc (sources in tools/src/).
#   make diff F=<function> [V=1]   per-function byte check against the retail EXE (V=1: listing), in every
#                                  module that defines the function
#   make diff                      the same for every function defined in C under src/<m>/, per module
#   make rules                     code-rules checker over src/**/*.c and include/**/*.h
#   make progress                  matched under the rules / bytes matched, per module and unit
#   build/tools/dmpsx [-v] x.o     GTE placeholders to COP2 commands (run by the C object rule)
HOSTCC     := gcc
HOSTCFLAGS := -O2 -std=gnu11 -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare
TOOL_MAINS := fdiff rulecheck progress dmpsx
TOOL_LIB   := $(filter-out $(TOOL_MAINS:%=tools/src/%.c),$(wildcard tools/src/*.c))

build/tools/%: tools/src/%.c $(TOOL_LIB) tools/src/common.h
	@mkdir -p $(dir $@)
	$(HOSTCC) $(HOSTCFLAGS) -o $@ $< $(TOOL_LIB)

tools: $(TOOL_MAINS:%=build/tools/%)

diff: all build/tools/fdiff
	@build/tools/fdiff $(foreach m,$(MODULES),-m $(m)) $(if $(V),-v) $(F)

rules: build/tools/rulecheck
	@build/tools/rulecheck

progress: all build/tools/progress
	@build/tools/progress $(foreach m,$(MODULES),-m $(m))

clean:
	rm -rf build/*/ build/*.elf build/*.exe build/*.map

.PHONY: all split check clean tools diff rules progress
