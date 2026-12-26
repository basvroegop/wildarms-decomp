# Study: what an installer builds the game with

2026-12-25. The question: somebody has only a disc image (BIN/CUE) and a Steam Deck, a Windows PC or a Mac without any compiler. What do we give them, so that the game is
compiled there, and nothing of the game or of Sony is in the download? What a build needed besides, the matching build and Sony's headers, is gone already
(`port/names.txt`, `port/include/psyq/`). Left is the compiler.

**Recommendation: zig 0.17.1 as the only compiler, and the 64-bit program (C → wasm → C) for every system.** The 32-bit programs stay what they are for us: the answer key.

## The compiler: zig

One download per system with clang 22, its linkers for Linux, Windows, macOS and wasm, and the C libraries of all of them. Nothing is installed. Its licence is MIT; those of its parts (LLVM: Apache 2.0 with an
exception; musl, mingw-w64, and glibc's headers and start files: MIT, ZPL and the like, LGPL) allow passing it on with their texts beside it.

| | download | |
|---|---|---|
| zig for Linux x86-64 | 57 MB | 412 MB unpacked; cutting out other systems' headers makes it 245 MB, but the download only 50 |
| for Windows x86-64 | 100 MB | a zip; packed as the others it should come to about 60 (not tried) |
| for a Mac, arm64 / Intel | 54 / 59 MB | |
| WASI's C library, SIMDe, `wasm2c` (from wasi-sdk, wabt) | 3 MB | of wasi-sdk's 635 MB nothing else is needed |
| our source (`src`, `include`, `port`) | 1.5 MB | all that changes in an update |
| SDL2 | 1 to 2 MB | ready-made |

So about 65 MB per system was the guess; it came to **45 to 54 MB** (lane 2), for a finished program of 4 to 6 MB.

## Tried

A script did it in a container, from a copy with nothing but `src`, `include` and `port` (`zigchain.sh`, gone since Setup does the same: lane 2). `zig clang` and `zig wasm-ld` (clang and its linker as they are) do the
steps to wasm, `zig cc` the last one. From one Linux container came programs for **Linux x86-64 and arm64, Windows x86-64, and Apple's Macs**.

**The same game**, compared with the 32-bit Linux program to the last bit (`wasm.py`: video memory, screen, main memory, sound):

| | |
|---|---|
| Linux x86-64 | 1425 of 1425: start, field, every map entrance, a walk from every save, every battle |
| Windows x86-64, in Wine, without a window | 186 runs: the first five, the saves, the spells, the Guardians. 185 at once; one that Wine did not start was good when repeated |
| Linux, with a window, SDL2 and a controller | `deck.py window_buttons` good |
| the Mac's and arm64's | built, not run in this lane; the ones built before with zig 0.14.1 and gcc run (`README.md`) |

For Windows the outside of the 64-bit program did not exist when this study was made. It is finished now (lane 1): "The program for Windows" in `README.md`.

**Time and memory** on the test PC (Ryzen 7 7800X3D, other work beside it), from nothing:

| | 4 threads, 4 processors | 8 threads, 6 processors | processor time | memory at most |
|---|---|---|---|---|
| C to wasm | 15 s | 10 s | 53 s | 0.1 GB |
| wasm to C | 2 s | 2 s | 2 s | 0.15 GB |
| C to Linux | 26 s | 22 s | 71 s | 0.5 / 0.8 GB |
| or C to Windows | 39 s | 24 to 28 s | 148 s | 0.6 / 1.0 GB |
| **together** | **43 s, Windows 56 s** | **34 s, Windows 40 s** | | |

A Steam Deck has 4 slower cores: one to two minutes is an estimate, not measured. Nor was it measured with 8 whole processors (the PC had other work).

**On Windows itself** (lane 1, the same PC with Windows 11, zig from its zip in a folder, Windows' virus scanner on as it comes, the cache empty), the last step, C to Windows:

| | 6 at a time | 3 at a time |
|---|---|---|
| first file, for which zig also builds what it needs | 5 s | 5 s |
| all 41 files | 19 s | 34 s |
| icon and manifest (`zig rc`) | 27 s, or none | none |
| linking, with Windows' import libraries made from their lists | 17 to 25 s | 30 s |
| **together, without `zig rc`** | **45 s** | **64 s** |
| memory of all zig processes at most | 1.65 GB | 1.3 GB |
| processor time of the virus scanner | 55 s | 58 s |

- `zig rc` builds itself a resource compiler first, 27 s for 50 KB that have nothing of the game in them: so Setup should bring `resource.res` ready made. The time above is with one.
- The scanner looks at every file that is made. It took as much processor time as a third of the build, beside it, and stopped nothing.
- The cache was 63 MB (84 with `zig rc`), and can go afterwards.
- Two builds on Windows give the same file, but another one than on Linux: a checksum of the program that Setup compares with has to come from Windows. Better is what step 3 below does, a checksum of the pictures; both files play 6000 frames the same.
- The first two steps, to wasm and back to C, have not been run on Windows.

**Speed of the game**, milliseconds a picture at 1 x / 3 x (`speed.sh`, the better of two rounds):

| | field | menus | world from the air | battle | a Guardian |
|---|---|---|---|---|---|
| 32 bits, gcc | 0.79 / 1.13 | 0.78 / 1.13 | 0.84 / 2.98 | 0.63 / 1.85 | 0.86 / 2.73 |
| 64 bits, zig | 0.80 / 1.16 | 0.76 / 1.10 | 0.78 / 2.90 | 0.55 / 1.74 | 0.71 / 2.51 |

It is not slower: within what the same program differs from run to run. On the real Windows, 32 bits (mingw) against 64 (zig): field 0.36 / 0.45 and 0.34 / 0.46, battle 0.32 / 0.67 and 0.28 / 0.64, a Guardian
0.38 / 0.96 and 0.32 / 0.94. Both reach the 4 x of fast forward, in the field and in battle, at 1 x and at 3 x, with a fifth to three fifths of one processor.

**What comes along.** SDL2 (the port uses 2.30.9, not SDL3) is loaded when the window opens, so nothing is linked against it: the library lies ready beside the program, as in today's packages. rcheevos is in the repository and is compiled with the rest, into the wasm.

**From the 32-bit program to this one.** Folder, memory cards and settings are the same files. Save states go both ways: `states.py` is good with the
programs made by zig, for Linux and (in Wine) for Windows: field, menus, battles, in the air.

## The other way: 32 bits, as now

- It needs GCC and GNU's binutils twice, for i386 Linux (190 MB unpacked, as Debian has it) and as mingw for Windows (320 MB), each made to run on a player's machine, plus `nm`, `objcopy` and
  `objdump`, and `modtool` reads GCC's assembly.
- With zig's clang in place of GCC 529 of 533 files compile at once, but I went no further: it would be one more program to compare and to look after.
- On Linux it wants 32-bit system libraries; for a Mac it is no way at all, so the 64-bit one is needed in any case.
- For it: it has been played most.

## What the player sees

**One thing to start, "Holmcross Setup"**, a small program in C with an ordinary, plain window of its own, for controller, touch, mouse and keyboard, because of the Steam Deck:

1. It looks for the disc image beside itself, in Downloads and on cards, or asks for it, checks size and checksum, and says in words what is wrong: another region, a CUE without its BIN, a compressed image.
2. It builds, with a bar that is true (the number of files is known: some 570), in a folder of its own. A failure leaves the old game as it was and a log to send.
3. It plays 300 pictures without a window and compares them with a checksum that we ship: the game works, or it says so before the player finds out.
4. It puts the program where it belongs, asks whether the disc image is to be moved, copied or left, and makes the entry: Steam and the desktop on Linux, the start menu on Windows, an app on a Mac.
5. Started again it offers *Update* (1.5 MB of source, then step 2), *Repair* and *Remove*. Saves, states, settings and mods lie in another folder already and are never touched.

Make, a shell, `sed`, `awk` and Python are not on a player's machine: Setup runs the compiler itself, by a list that our makefile writes when the download is made.

## Lanes

1. **Done (2026-12-25). Windows, 64 bits, finished:** the window, sound, boxes, WinHTTP, file names in any language, the clock in sleep, reports of faults; `windows.py` on the real Windows. Most of it lies in `port/sys/windows/`.
2. **Done (2026-12-25), but for a run on a real Mac and a Deck. The build without make:** the list of steps, written by our makefiles, the program that runs them, the test after the build, a download per system. It is a program for a terminal: "Setup" in `README.md` has how it works, its interface for the window, and the figures: 42 to 49 s on a bare Linux, 66 to 84 s on Windows, 6 processors, about 1 to 1.7 GB of memory, 640 to 710 MB of disk while it builds.
3. **Done (2026-12-26), but for a Deck and the Mac's window. Setup's window**, on `port/setup/build.h`: "Setup" in `README.md`, "The window". The disc is read where it lies, or copied; the disc image is found by itself; Steam and the start menu; a folder of the system is refused; on a Mac Setup is an app, signed in no one's name.
4. **Update, repair, remove**, and the download page with its texts. The Deck in both modes, measured there. To know beforehand:
   - The first page knows when there is a game in the folder ("Build it again", `Build_HasGame`), and has room beside "Build" and "Quit" for more buttons. To build it again *is* the update and the repair now; saves and settings are not touched.
   - Setup does not remember where a game was put: it looks at the usual folder. A game elsewhere could say so in a small file in the player's settings, or by the entry for Steam or the start menu.
   - To remove it: what is ours in the folder is what the archives had in `game/`, the program, `disc.txt` and `setup-log.txt`. The entries are `holmcross.desktop` and `Holmcross.lnk`. The entry in Steam's library is Steam's, and only the player can take it away. The copy of the disc image is the player's: ask.
   - An update of 1.5 MB (`source.tar.xz` alone) wants the tools of the older download. They are gone after the building now.

Lanes 1 and 2 can go side by side.

## Decided (user, 2026-12-25)

1. Players get only the 64-bit program. The 32-bit ones are ours, for tests.
2. One download per system, with the compiler in it.
3. The Mac is in the first version.
4. No signature for Windows; the page says what SmartScreen will show and what to do.
5. The licence of our own code is MIT, for `port/` and the tools: `LICENSE` in the root. It says that `src/` and `include/` are not ours to license: they are the game's source put together again.
6. The name is **Holmcross**, and nothing else (it was "Wild Arms: Holmcross Edition" for a day): the window, the program, its folder, the app, the entries, "Holmcross Setup". The texts say once what it is, a native port of Wild Arms (USA, SCUS-94608). The folders of saves and settings keep their names, so that nobody loses anything.
7. No Apple developer account: the page explains how to allow Setup on a Mac.
8. The disc image: Setup lets the player choose whether it is read where it lies now or is put into the game's folder.
