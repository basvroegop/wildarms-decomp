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
# GCC 2.7.2 -O2 -G8: settled by trial matches (AGENTS.md section 2). GSIZE is set per module below.
GSIZE   := 8
CFLAGS   = -O2 -G$(GSIZE) -quiet -w
CPPFLAGS := -Iinclude -Iinclude/psyq -Isrc -D_LANGUAGE_C -DUSE_INCLUDE_ASM -undef -nostdinc -D__GNUC__=2 -Dmips -D__mips__
# aspsx 2.5x: $gp+offset for the file's own .sdata, never for commons (2.21-2.67), li as addiu (2.50+), and
# .lcomm statics aligned to 4 with their size rounded up to 4 (2.08-2.56; maspsx gives 2.60+ the 2.67 rule,
# a power of two, which puts an 8-byte static on 8 and packs s16 statics 2 apart). Retail has s32[2] on +4
# in fld_anim's .sbss and s16 statics 4 apart in btl_fastdrawcmd, btl_menu, menu_name, menu_shop,
# menu_controller (AGENTS.md).
MASPSX_FLAGS  = --aspsx-version=2.56 --expand-div --use-comm-section -G$(GSIZE)
# The EU release (SCES-00321) is the same source built with a later compiler: Cygnus GCC 2.7.2-970404
# (SN 32.3.7.0004, decompals' gcc-2.7.2-cdk), aspsx 2.6x as for US. make eucheck compiles our C with it
# and compares with the EU code; the compiler and aspsx version were measured (reports/eucheck.md),
# override EU_CC_VER / EU_CC1 / EU_ASPSX to measure again. The image has it in /opt/cc/2.7.2-cdk
# (docker/Dockerfile); an older image gets it fetched into build/cc/.
EU_CC_VER ?= 2.7.2-cdk
EU_CC1    ?= $(or $(wildcard /opt/cc/$(EU_CC_VER)/cc1),build/cc/$(EU_CC_VER)/cc1)
EU_ASPSX  ?= 2.60
EU_MASPSX_FLAGS = --aspsx-version=$(EU_ASPSX) --expand-div --use-comm-section -G$(GSIZE)
# The drafts: NON_MATCHING on, and every INCLUDE_ASM left out (a draft that sits next to its INCLUDE_ASM
# instead of in its #else would otherwise define the function twice).
NM_CPPFLAGS := -DNON_MATCHING '-DINCLUDE_ASM(FOLDER,NAME)='

# Each module is one splat target: config/<m>.yaml, config/symbols.<m>.txt, src/<m>/, asm/<m>/, build/<m>.exe
# (AGENTS.md section 1). boot = SCUS_946.08, opening = OPENING.EXE, main = WILDARMS.EXE.
# The overlays (reports/overlays.md) are modules too, built to the retail file: ut0 = SYS\UT0.OVR,
# cdef00-cdef12 = the entries of BIN\CDEF.BIN, cdgd00-cdgd20 = the overlays in the entries of BIN\CDGD.BIN,
# cdstg000-cdstg127 = the map programs in the entries of BIN\CDSTG.BIN (entry 25 has none).
OVL_CDEF := $(shell seq -f 'cdef%02g' 0 12)
OVL_CDGD := $(shell seq -f 'cdgd%02g' 0 20)
STG      := $(filter-out 25,$(shell seq 0 127))
OVL_STG  := $(shell printf 'cdstg%03d ' $(STG))
MODULES := main boot opening ut0 $(OVL_CDEF) $(OVL_CDGD) $(OVL_STG)

# The battle overlays (CDEF, CDGD) were compiled at -G0 (cc1 and maspsx): retail keeps their small
# initialised data (a 4-byte CVECTOR initialiser, a 4-byte .data word) in .rodata/.data, addressed with
# lui/addiu, where -G8 puts it in .sdata, which the overlay has no room for. They have no $gp area of
# their own (an overlay's $gp is main's 0x800D2540).
$(foreach m,$(OVL_CDEF) $(OVL_CDGD),$(eval build/$(m)/%.o: GSIZE := 0))
# The CDSTG map programs too: no map program has a $gp-relative access, their exec headers have
# gp0 0, and their small initialised data is in .data, reached by lui/addiu (cdstg001's 8-byte
# handler table; -G8 puts it in .sdata).
$(foreach m,$(OVL_STG),$(eval build/$(m)/%.o: GSIZE := 0))
# SYS\UT0.OVR was compiled at -G0 as well: none of its 47 functions addresses anything through $gp, and
# its small initialised data (the word D_801BE490, the halfwords D_801BE494 and D_801BFA10 on) sits in
# its .data, reached with lui/addiu, where -G8 would put it in a .sdata of its own.
build/ut0/%.o: GSIZE := 0
# main's sys_init (also linked into boot and opening) was compiled at -G0 too: its one datum, the 4-byte
# word D_800C7650, sits in .data in all three programs, reached with lui/lw, where -G8 puts it in .sdata.
# None of its functions uses $gp, so one object fits all three programs.
build/%/src/main/sys_init.o: GSIZE := 0
# The EU cross-check's objects (build/eu/<m>/, build/eu-nm/<m>/, build/us-nm/<m>/) and make why's (build/why/<m>/)
# use the module's GSIZE too.
$(foreach m,$(OVL_CDEF) $(OVL_CDGD) $(OVL_STG) ut0,$(foreach d,eu eu-nm us-nm why,$(eval build/$(d)/$(m)/%.o: GSIZE := 0)))

# Overlays that live inside an archive are cut out of it into build/blobs/<ARCHIVE>_<nn>.BIN, which is the
# module's target (extracted/ is read-only): archive:entry size:overlay bytes per entry:entries, all in
# 2048-byte sectors. CDEF.BIN: 13 entries of 0x7000, each read whole to 0x8017C000 (func_80069604).
# CDGD.BIN: 21 entries of 0x2D000 read to 0x801A3000, of which func_80084A88 copies the first 0x2000
# (the overlay) to 0x8017C000; the rest stays at 0x801A5000 as data.
BLOBS := CDEF:14:14:13 CDGD:90:4:21
# CDSTG.BIN: 128 entries of 0x91000, read to 0x8014F000 + 0x15000 and moved down to 0x8014F000
# (func_800242AC, func_800246CC); an entry's map program is its first 0x40 + t_size bytes (a struct EXEC
# at +0, t_size at +0xC), cut to build/blobs/CDSTG_<nnn>.BIN. Entry 25 has no header and no code (STG above).

all: $(foreach m,$(MODULES),build/$(m).exe)

# The bss is a NOLOAD section (ld_bss_is_noload), so spimdisasm sizes every .sbss/.bss subsegment and a
# C unit's own .sbss/.bss (the dot form) lands at its address. Its start is pinned to the end of .sdata,
# rounded up to 8 as in all three retail programs (OPENING.EXE's .sdata ends 4 bytes short of it): the
# C objects' empty .bss sections are 16-aligned and would otherwise move it up (AGENTS.md). A module
# without .sdata keeps splat's placement.
# The overlays link against WILDARMS.EXE: their configs read main's symbols, restricted to main's own
# range (below 0x80140000), so that the names main gives the overlays' addresses (the battle callbacks
# at 0x8017C000) do not split an overlay's code, and without main's local symbols (a second memset and
# memcpy inside library objects), which an overlay cannot link to, and without main's crt0 and main (the
# CDSTG map programs link their own: NONE2.OBJ's __main and __SN_ENTRY_POINT, and a main):
# build/symbols.main_ext.txt.
# A stamp, so that diff and progress (which read the retail blobs) recut them after a clean.
blobs: build/blobs/.stamp

build/blobs/.stamp: $(wildcard extracted/*.BIN)
	mkdir -p build/blobs
	set -e; for b in $(BLOBS); do \
	  IFS=: read -r a stride n cnt <<< "$$b"; \
	  for ((i = 0; i < cnt; i++)); do \
	    dd if=extracted/$$a.BIN of=build/blobs/$$(printf '%s_%02d' $$a $$i).BIN bs=2048 \
	       skip=$$((i * stride)) count=$$n status=none; \
	  done; \
	done
	set -e; for i in $(STG); do \
	  t=$$(od -An -tu4 -j$$((i * 0x91000 + 12)) -N4 extracted/CDSTG.BIN); \
	  dd if=extracted/CDSTG.BIN of=build/blobs/$$(printf 'CDSTG_%03d' $$i).BIN bs=64 \
	     skip=$$((i * 0x91000 / 64)) count=$$(((t + 0x40) / 64)) status=none; \
	done
	touch $@

# The EU release (SCES-00321) for the EU cross-check (make eucheck): extracted-eu/ (tools/dk mounts it,
# never committed). Its archives have the US layout (same entry strides, overlay sizes and CDSTG EXEC
# headers), so they are cut the same way, into build/blobs-eu/.
blobs-eu: build/blobs-eu/.stamp

build/blobs-eu/.stamp: $(wildcard extracted-eu/*.BIN)
	@[ -f extracted-eu/WILDARMS.EXE ] || { echo "extracted-eu/: no EU files (WILDARMS_EU, tools/dk)"; exit 1; }
	mkdir -p build/blobs-eu
	set -e; for b in $(BLOBS); do \
	  IFS=: read -r a stride n cnt <<< "$$b"; \
	  for ((i = 0; i < cnt; i++)); do \
	    dd if=extracted-eu/$$a.BIN of=build/blobs-eu/$$(printf '%s_%02d' $$a $$i).BIN bs=2048 \
	       skip=$$((i * stride)) count=$$n status=none; \
	  done; \
	done
	set -e; for i in $(STG); do \
	  t=$$(od -An -tu4 -j$$((i * 0x91000 + 12)) -N4 extracted-eu/CDSTG.BIN); \
	  dd if=extracted-eu/CDSTG.BIN of=build/blobs-eu/$$(printf 'CDSTG_%03d' $$i).BIN bs=64 \
	     skip=$$((i * 0x91000 / 64)) count=$$(((t + 0x40) / 64)) status=none; \
	done
	touch $@

# make split M="ut0 cdef11" re-splits only those modules (their asm/<m>/ and build/<m>.ld).
split: blobs
	$(if $(M),rm -rf $(addprefix asm/,$(M)),rm -rf asm)
	awk '!/= 0x80(1[4-9A-F]|[2-9A-F])[0-9A-F]*;/ && !/visibility:local/ && !/^(main|__main|__SN_ENTRY_POINT) =/' config/symbols.main.txt > build/symbols.main_ext.txt
	set -e; for m in $(or $(M),$(MODULES)); do \
	  splat split config/$$m.yaml; \
	  if grep -q "^ *$${m}_SDATA_END = " build/$$m.ld; then \
	    sed -i "s/^    \.$${m}_bss (NOLOAD) :/    .$${m}_bss ALIGN($${m}_SDATA_END, 8) (NOLOAD) :/" build/$$m.ld; \
	  fi; \
	done

HEADERS := $(wildcard include/*.h include/*/*.h)

# Objects: exactly the ones the module's linker script names (build/<m>/<path>.o): assembly from asm/<m>/
# (INCLUDE_ASM pulls in the nonmatchings), C from src/<m>/ and the units of other modules the module links
# as well (config/<m>.yaml, dir: ../main: src/main/<unit>.c, built once per module), and the binary assets
# (each module has its own asset_path).
# Pattern rules per module: build/<m>/<path>.o from <path>.s, <path>.c or <path>.bin.
# A unit's object also depends on the asm its INCLUDE_ASMs pull in (asm/<any module>/nonmatchings/<unit>/:
# a shared unit includes main's), so a re-split rebuilds it. dmpsx then does what Sony's DMPSX did after
# ccpsx -c: the GTE placeholders of inline_c.h become real COP2 commands (tools/src/dmpsx.c). It only
# touches .text placeholders, so objects without GTE macros stay as they were.
.SECONDEXPANSION:
define MODULE_RULES
$(1)_O   := $$(sort $$(shell grep -o 'build/$(1)/[^ ()]*\.o' build/$(1).ld 2>/dev/null))

build/$(1).elf: $$($(1)_O) build/$(1).ld
	$$(LD) -EL -T build/$(1).ld -T build/$(1).undefined_syms_auto.txt -T build/$(1).undefined_funcs_auto.txt \
	    -Map build/$(1).map --no-check-sections -o $$@

build/$(1).exe: build/$(1).elf
	$$(OBJCOPY) -O binary $$< $$@

build/$(1)/%.o: %.s
	@mkdir -p $$(dir $$@)
	$$(AS) $$(ASFLAGS) -o $$@ $$<

build/$(1)/%.o: %.c Makefile $$(HEADERS) $$$$(wildcard asm/*/nonmatchings/$$$$(notdir $$$$*)/*.s) build/tools/dmpsx
	@mkdir -p $$(dir $$@)
	$$(CPP) $$(CPPFLAGS) $$< | $$(CC1) $$(CFLAGS) | $$(MASPSX) $$(MASPSX_FLAGS) | $$(AS) $$(ASFLAGS_C) -o $$@
	build/tools/dmpsx $$@

build/$(1)/%.o: %.bin
	@mkdir -p $$(dir $$@)
	$$(OBJCOPY) -I binary -O elf32-tradlittlemips -B mips $$< $$@

# The EU cross-check's objects (make eucheck): the module's C units compiled with the EU compiler
# (build/eu/), and the parked drafts (NON_MATCHING, INCLUDE_ASM left out) with the EU compiler
# (build/eu-nm/) and with ours (build/us-nm/).
$(1)_CO  := $$(foreach o,$$($(1)_O),$$(if $$(wildcard $$(patsubst build/$(1)/%.o,%.c,$$(o))),$$(o)))
EU_OBJS_$(1) := $$(foreach d,eu eu-nm us-nm,$$(patsubst build/$(1)/%,build/$$(d)/$(1)/%,$$($(1)_CO)))

build/eu/$(1)/%.o: %.c Makefile $$(HEADERS) $$$$(wildcard asm/*/nonmatchings/$$$$(notdir $$$$*)/*.s) build/tools/dmpsx $$(EU_CC1)
	@mkdir -p $$(dir $$@)
	$$(CPP) $$(CPPFLAGS) $$< | $$(EU_CC1) $$(CFLAGS) | $$(MASPSX) $$(EU_MASPSX_FLAGS) | $$(AS) $$(ASFLAGS_C) -o $$@
	build/tools/dmpsx $$@

build/eu-nm/$(1)/%.o: %.c Makefile $$(HEADERS) build/tools/dmpsx $$(EU_CC1)
	@mkdir -p $$(dir $$@)
	$$(CPP) $$(CPPFLAGS) $$(NM_CPPFLAGS) $$< | $$(EU_CC1) $$(CFLAGS) | $$(MASPSX) $$(EU_MASPSX_FLAGS) | $$(AS) $$(ASFLAGS_C) -o $$@
	build/tools/dmpsx $$@

build/us-nm/$(1)/%.o: %.c Makefile $$(HEADERS) build/tools/dmpsx
	@mkdir -p $$(dir $$@)
	$$(CPP) $$(CPPFLAGS) $$(NM_CPPFLAGS) $$< | $$(CC1) $$(CFLAGS) | $$(MASPSX) $$(MASPSX_FLAGS) | $$(AS) $$(ASFLAGS_C) -o $$@
	build/tools/dmpsx $$@

# make why's object: the unit with its drafts, compiled as for build/us-nm/, keeping cc1's dumps of global
# and local allocation and of the loop pass (x.i.greg, x.i.lreg, x.i.loop), plus a second compile with -g
# (x.g.s) whose sdb .def lines say where each variable lives.
build/why/$(1)/%.o: %.c Makefile $$(HEADERS) build/tools/dmpsx
	@mkdir -p $$(dir $$@)
	$$(CPP) $$(CPPFLAGS) $$(NM_CPPFLAGS) $$< > $$(@:.o=.i)
	$$(CC1) $$(CFLAGS) -dg -dl -dL $$(@:.o=.i) -o $$(@:.o=.s)
	$$(CC1) $$(CFLAGS) -g $$(@:.o=.i) -o $$(@:.o=.g.s)
	$$(MASPSX) $$(MASPSX_FLAGS) < $$(@:.o=.s) | $$(AS) $$(ASFLAGS_C) -o $$@
	build/tools/dmpsx $$@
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
#   make twins [A="-p -m cdstg*"]  functions with equal retail bytes (relocated fields masked) across all
#                                  modules, with which members are C and which asm (options: twins.c)
#   make twins A="-t [-a] [-m main]"  template mode: asm functions with the shape of a C function (opcodes
#                                  and registers; immediates, stack offsets, relocations masked) or a near
#                                  opcode match, with the immediates / callees / data that differ
#   make twinport A="SRC:FUNC [DST:FUNC]..."  port a C-matched function into its asm twins' units, keep
#                                  the exact ones (options and steps: tools/src/twinport.c; -n dry run,
#                                  -a every twin group with a C member)
#   build/tools/dmpsx [-v] x.o     GTE placeholders to COP2 commands (run by the C object rule)
#   make eucheck [M=] [F=] [V=1]   the EU cross-check: our C compiled with the EU release's compiler
#                                  against the EU code (tools/src/eucheck.c, reports/eucheck.md)
#   make why F=<function> [M=<module>] [V=1]  one-shot wall diagnosis of a draft: first divergence against
#                                  US, the EU residue and verdict, register map with global-alloc priorities,
#                                  the loop pass's giv decisions, frames (tools/src/why.c)
#   make equiv [F="f1 f2"] [M=<modules>] [V=1] [A="-c -M 5"]  does a draft behave like retail? Runs both in
#                                  an R3000 interpreter from the same made-up states and compares calls,
#                                  memory and results; without F every parked draft (tools/src/equiv.c)
#   make maps [M=cdstg005] [A="-c"]  readable listings of the map data in CDSTG.BIN (tables, scripts, texts)
#                                  into build/maps/, never committed; A="-c": only the checks, coverage and
#                                  round trip (tools/src/mapdump.c, reports/mapdata.md)
HOSTCC     := gcc
HOSTCFLAGS := -O2 -std=gnu11 -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare
TOOL_MAINS := fdiff rulecheck progress dmpsx twins twinport eucheck isoextract why equiv mapdump
TOOL_LIB   := $(filter-out $(TOOL_MAINS:%=tools/src/%.c),$(wildcard tools/src/*.c))

build/tools/%: tools/src/%.c $(TOOL_LIB) tools/src/common.h
	@mkdir -p $(dir $@)
	$(HOSTCC) $(HOSTCFLAGS) -o $@ $< $(TOOL_LIB)

tools: $(TOOL_MAINS:%=build/tools/%)

# make diff [F="f1 f2"] [M="cdef08 main"] [V=1]: per-function check; M limits it to those modules.
diff: all blobs build/tools/fdiff
	@build/tools/fdiff $(foreach m,$(or $(M),$(MODULES)),-m $(m)) $(if $(V),-v) $(F)

# make drafts: compile every C file with NON_MATCHING defined (the parked drafts), without -O so it is quick,
# and list the errors. A draft that no longer compiles has fallen behind a header change.
drafts:
	@n=0; for f in $(wildcard src/*/*.c); do \
	  out=$$($(CPP) $(CPPFLAGS) -DNON_MATCHING $$f 2>&1 | $(CC1) -quiet -w -o /dev/null 2>&1 | grep -v "^ *In function"); \
	  if [ -n "$$out" ]; then echo "$$out" | sed "s|^|$$f: |"; n=$$((n + 1)); fi; \
	done; echo "drafts: $$n file(s) with errors"; [ $$n -eq 0 ]

rules: build/tools/rulecheck
	@build/tools/rulecheck

progress: all blobs build/tools/progress
	@build/tools/progress $(foreach m,$(MODULES),-m $(m))

twins: all blobs build/tools/twins
	@build/tools/twins $(A) $(MODULES)

twinport: all blobs build/tools/twinport build/tools/rulecheck
	@build/tools/twinport $(A)

# make eucheck [M="main cdef08"] [F="f1 f2"] [V=1] [A="-a"]: the EU cross-check (tools/src/eucheck.c,
# reports/eucheck.md). Compiles every C unit of the modules with the EU compiler (and the drafts with
# both compilers), finds every US function's EU counterpart and compares. -k: a draft that does not
# compile only loses that unit's drafts (the tool says which objects are missing).
eucheck: all blobs blobs-eu build/tools/eucheck build/tools/dmpsx $(EU_CC1)
	@m=$$(build/tools/eucheck -l $(foreach m,$(or $(M),$(MODULES)),-m $(m))); \
	  $(MAKE) --no-print-directory -k eu-objs EUM="$$m" >/dev/null 2>build/eucheck-compile.log \
	  || echo "eucheck: some objects did not compile (build/eucheck-compile.log)"
	@build/tools/eucheck $(foreach m,$(or $(M),$(MODULES)),-m $(m)) $(if $(V),-v) $(A) $(F)

eu-objs: $(foreach m,$(EUM),$(EU_OBJS_$(m)))

# make why F=<function> [M=<module>] [V=1]: one-shot wall diagnosis of a draft (tools/src/why.c). The tool
# names the objects it needs (-t: the module, its unit's build/why/ and build/eu-nm/ objects); a draft that
# cdk cannot compile only loses the EU half.
why: build/tools/why build/tools/dmpsx blobs blobs-eu $(EU_CC1)
	@t=$$(build/tools/why -t $(if $(M),-m $(M)) $(F)) || { echo "$$t"; exit 1; }; mkdir -p build/why; \
	  $(MAKE) --no-print-directory -k $$t >build/why/make.log 2>&1 \
	  || echo "why: some objects did not compile (build/why/make.log)"; \
	  build/tools/why $(if $(M),-m $(M)) $(if $(V),-v) $(F)

# make equiv [F="f1 f2"] [M="main cdef08"] [V=1] [A="-c"]: do the drafts behave like retail? The tool
# (tools/src/equiv.c) names the objects it needs (-t: the modules' elfs, the units with their drafts).
equiv: build/tools/equiv build/tools/dmpsx blobs
	@t=$$(build/tools/equiv -t $(foreach m,$(M),-m $(m)) $(A) $(F)) || { echo "$$t"; exit 1; }; \
	  $(MAKE) --no-print-directory -k $$t >build/equiv-compile.log 2>&1 \
	  || echo "equiv: some objects did not compile (build/equiv-compile.log)"; \
	  build/tools/equiv $(foreach m,$(M),-m $(m)) $(if $(V),-v) $(A) $(F)

# The EU compiler for an image that predates it (decompals/old-gcc, as in docker/Dockerfile).
build/cc/%/cc1:
	mkdir -p $(dir $@)
	curl -sSL https://github.com/decompals/old-gcc/releases/download/0.17/gcc-$*.tar.gz | tar xz -C $(dir $@)

clean:
	rm -rf build/*/ build/*.elf build/*.exe build/*.map

# make maps [M="cdstg005 cdstg006"] [A="-c"]: the map data of the 127 maps as text (tools/src/mapdump.c).
maps: build/tools/mapdump blobs
	build/tools/mapdump $(A) $(M)

.PHONY: all blobs blobs-eu split check clean tools diff rules progress drafts twins twinport eucheck eu-objs why equiv maps
