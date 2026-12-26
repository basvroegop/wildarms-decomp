# windows.mk -- what port/Makefile does differently for Windows: make -C port WINDOWS=1, in the image wildarms-windows
#
# The compiler makes COFF objects: C names begin with an underscore (modtool -w), and there are no .size and no
# .note.GNU-stack. port/sys/ is compiled as it is: port/sys/windows/include/ has the headers of Linux that it needs and
# Windows lacks. Only what works in another way altogether has a file of its own in port/sys/windows/ (HOST_REPLACED).
OUT      := build/port/windows
PROGRAM  := $(OUT)/wildarms.exe
TARGET   := i686-w64-mingw32
OBJCOPY  := $(TARGET)-objcopy
NM       := $(TARGET)-nm
MODFLAGS := -w
LEAD     := _
SDL      := /opt/sdl2-windows

# Structs as the console and Linux have them, not as Microsoft lays them out and returns them.
CC       := $(TARGET)-gcc -mno-ms-bitfields -mno-align-double -fpcc-struct-return

HOST_REPLACED := crash files http
HOST_C   := $(filter-out $(HOST_REPLACED:%=port/sys/%.c),$(HOST_C)) $(wildcard port/sys/windows/*.c)

$(OUT)/sys/%.o: SYS_CFLAGS += -Iport/sys/windows/include -I$(SDL)/include -D_WIN32_WINNT=0x0A00 -D__USE_MINGW_ANSI_STDIO=1 \
    -DSDL_MAIN_HANDLED
$(OUT)/rcheevos/%.o: RC_CFLAGS += -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 -Dclock_gettime=Windows_GetTime
# windows/start.c is what Windows starts
$(OUT)/sys/main.o: SYS_CFLAGS += -Dmain=Port_Main
$(patsubst port/%.c,$(OUT)/%.o,$(HOST_C)): $(wildcard port/sys/windows/include/*.h port/sys/windows/include/*/*.h) port/windows.mk

$(OUT)/resource.o: port/sys/windows/wildarms.rc port/sys/windows/wildarms.manifest port/sys/windows/wildarms.ico port/sys/places.h port/windows.mk
	@mkdir -p $(@D)
	$(TARGET)-windres -I . -o $@ $<

# At a fixed place, as on Linux: the 24 bits of a primitive's tag have to reach the program (port/README.md, 3), so no
# address space layout randomization. It is 0x200000 and not the usual 0x400000, for this program's code is larger than the one's for Linux and its
# variables have to end below the stacks at 8 MB (port/layout.ld). "Large address aware" gives a 32-bit program the addresses from 0x80000000.
WINDOWS_LDFLAGS := -T port/layout.ld -static -mwindows -Wl,--image-base,0x200000 -Wl,--large-address-aware -Wl,--disable-dynamicbase -Wl,--disable-reloc-section \
    -Wl,--no-insert-timestamp -Wl,-Map=$(OUT)/wildarms.map \
    $(WRAPPED:%=-Wl,--wrap=%)

.DEFAULT_GOAL := all
.SECONDEXPANSION:
$(PROGRAM): $$(GAME_O) $$(PORTGAME_O) $$(PSYQ_O) $$(SYS_O) $$(RC_O) $$(STB_O) $(OUT)/modules.o $(OUT)/resource.o port/layout.ld port/Makefile port/windows.mk
	@$(TARGET)-objdump -ht $(GAME_O) $(PORTGAME_O) $(PSYQ_O) | awk '/file format/ { file = $$1 } \
	    ( $$2 ~ /^\.(data|bss)($$|\.)/ && $$3 !~ /^0*$$/ ) || ( /\(sec  0\)/ && !/ 0x0+ / ) { print file, $$0; bad = 1 } \
	    END { if ( bad ) print "variables that no program start makes new (RENAME_DATA)"; exit bad }'
	@printf '%s\n' $(filter %.o,$^) > $(OUT)/objects.txt
	$(CC) -o $@ @$(OUT)/objects.txt $(WINDOWS_LDFLAGS) -lm -lole32 -luuid -lwinmm -lwinhttp
	@$(CHECK_LAYOUT)
