# The native port: Linux first, for the Steam Deck

The game's own C (`src/`) compiled for x86 Linux, with native versions of the 177 PsyQ library functions it calls. No
MIPS code is run or translated. The matching decompilation stays what it is: **the port never changes a byte of it**.

You bring your own disc (BIN/CUE) and the PsyQ headers, as for the decompilation. Nothing of the game, the SDK or
the console goes into this repository or into a published build: a built program holds the game's data tables, so
everybody builds their own.

## Decisions

1. **A 32-bit program (i386) first.** Pointers, `long` and every struct then have the PlayStation's size, so the files of
   the disc, which hold pointers, load unchanged. A trial compile of all 261 source files with GCC 12 `-m32` gave 240
   without an error; the others need only the GTE macros and `stdarg.h`. A 64-bit build would need every type that comes from the disc
   split in a file and a memory form; that is a later step, when the game runs and can be compared.
2. **The PlayStation's memory map is kept where the game uses it.** 2 MB at 0x80000000 and the scratchpad at 0x1F800000
   are mapped at those addresses (`MAP_FIXED_NOREPLACE`): the game loads its files at fixed places (0x8014F000,
   0x80164000, 0x8017C000, 0x801A3000, 0x801B0000).
3. **Primitive tags keep 24 bits of an address.** The program is linked below 16 MB and above 2 MB, and the game runs
   on a stack inside that range; below 2 MB a tag means 0x80000000 and up. So `addPrim` and `DrawOTag` work unchanged.
4. **The API is replaced, not the hardware.** `port/psyq/` implements the library functions (libgpu, libgte, libcd,
   libsnd, ...) natively. No register, DMA or CPU model. The GTE functions are plain integer functions with the
   chip's rounding and limits, because game logic reads their results. Video memory stays a 1024 x 512 image: the
   game copies to, from and within it.
5. **Data that is still assembly** (tables, strings: `asm/`, made from your disc) is converted to x86 assembler input
   at build time, into `build/port/`, never committed.
6. **Overlays are linked in, each with its own names.** The disc layer knows which file goes where: when an overlay's
   entry is loaded at its address, the port restores that module's data and makes its entry points current. Map data
   stays where the disc puts it (scripts count offsets from 0x80140000).
7. **Changes to the game's source** are the last resort: only under `#ifdef PORT`, with a `// PORT:` reason, for what
   the PlayStation got away with (a value never set, a wait on a variable an interrupt changes). `make check` must stay
   165 times OK.
8. **Same behaviour first.** 320x240, the original speed and the game's own logic, compared with the original. What
   the Deck adds (higher resolution, 16:10, quick saves) comes after that and can be switched off.

## Steps

| | step | done when |
|---|---|---|
| 1 | everything compiles and links; the program starts without a window | main's start-up and frame loop run, with a log of what is called |
| 2 | graphics and input: the primitives, video memory, a window, the controller; pictures of frames for tests | the first menu and the first map can be seen |
| 3 | the field: map programs, scripts, menus | a new game can be walked through |
| 4 | the battles and their overlays | battles run from start to end |
| 5 | sound: sequences, samples, streamed music | |
| 6 | saves, the start-up program, the title and the films | the whole game from the start |
| 7 | the Deck: full screen, sharp picture, controls, a package to install | |

## Layout

- `port/docker/`: the build image `wildarms-port` (GCC 12, 32-bit SDL2); `port/pk` runs a command in it.
- `port/include/`: replacements for headers that hold MIPS assembly (`inline_c.h`, `include_asm.h`, `stdarg.h`).
- `port/psyq/`: the library functions, a file per library.
- `port/sys/`: memory map, start, window, disc, clock.
- `port/tools/`: the converters used by the build.
- `port/Makefile`: `port/pk make -C port`; output in `build/port/`.
