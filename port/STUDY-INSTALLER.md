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

So about **65 MB per system** for a finished program of 4 to 6 MB.

## Tried

`port/tests/zigchain.sh` does it in a container, from a copy with nothing but `src`, `include` and `port`. `zig clang` and `zig wasm-ld` (clang and its linker as they are) do the
steps to wasm, `zig cc` the last one. From one Linux container came programs for **Linux x86-64 and arm64, Windows x86-64, and Apple's Macs**.

**The same game**, compared with the 32-bit Linux program to the last bit (`wasm.py`: video memory, screen, main memory, sound):

| | |
|---|---|
| Linux x86-64 | 1425 of 1425: start, field, every map entrance, a walk from every save, every battle |
| Windows x86-64, in Wine, without a window | 186 runs: the first five, the saves, the spells, the Guardians. 185 at once; one that Wine did not start was good when repeated |
| Linux, with a window, SDL2 and a controller | `deck.py window_buttons` good |
| the Mac's and arm64's | built, not run in this lane; the ones built before with zig 0.14.1 and gcc run (`README.md`) |

For Windows the outside of the 64-bit program did not exist. A first version is there now, `port/wasm/outside/windows/` (`HOST=windows`): enough to play without a window, and no more. It has not run on a real Windows yet.

**Time and memory** on the test PC (Ryzen 7 7800X3D, other work beside it), from nothing:

| | 4 threads, 4 processors | 8 threads, 6 processors | processor time | memory at most |
|---|---|---|---|---|
| C to wasm | 15 s | 10 s | 53 s | 0.1 GB |
| wasm to C | 2 s | 2 s | 2 s | 0.15 GB |
| C to Linux | 26 s | 22 s | 71 s | 0.5 / 0.8 GB |
| or C to Windows | 39 s | 24 to 28 s | 148 s | 0.6 / 1.0 GB |
| **together** | **43 s, Windows 56 s** | **34 s, Windows 40 s** | | |

A Steam Deck has 4 slower cores: one to two minutes is an estimate, not measured. Nor was it measured with 8 whole processors (the PC had other work), or with zig running on Windows itself.

**Speed of the game**, milliseconds a picture at 1 x / 3 x (`speed.sh`, the better of two rounds):

| | field | menus | world from the air | battle | a Guardian |
|---|---|---|---|---|---|
| 32 bits, gcc | 0.79 / 1.13 | 0.78 / 1.13 | 0.84 / 2.98 | 0.63 / 1.85 | 0.86 / 2.73 |
| 64 bits, zig | 0.80 / 1.16 | 0.76 / 1.10 | 0.78 / 2.90 | 0.55 / 1.74 | 0.71 / 2.51 |

It is not slower: within what the same program differs from run to run.

**What comes along.** SDL2 (the port uses 2.30.9, not SDL3) is loaded when the window opens, so nothing is linked against it: the library lies ready beside the program, as in today's packages. rcheevos is in the repository and is compiled with the rest, into the wasm.

**From the 32-bit program to this one.** Folder, memory cards and settings are the same files. Save states go both ways: `states.py` is good with the
programs made by zig, for Linux and (in Wine) for Windows: field, menus, battles, in the air.

## The other way: 32 bits, as now

- It needs GCC and GNU's binutils twice, for i386 Linux (190 MB unpacked, as Debian has it) and as mingw for Windows (320 MB), each made to run on a player's machine, plus `nm`, `objcopy` and
  `objdump`, and `modtool` reads GCC's assembly.
- With zig's clang in place of GCC 529 of 533 files compile at once, but I went no further: it would be one more program to compare and to look after.
- On Linux it wants 32-bit system libraries; for a Mac it is no way at all, so the 64-bit one is needed in any case.
- For it: it has been played most, and for Windows it is finished, which the 64-bit one is not (lane 1 below).

## What the player sees

**One thing to start, "Wild Arms Setup"**, a small program in C with its own window, drawn as the port's settings menu is, for mouse, touch and controller:

1. It looks for the disc image beside itself, in Downloads and on cards, or asks for it, checks size and checksum, and says in words what is wrong: another region, a CUE without its BIN, a compressed image.
2. It builds, with a bar that is true (the number of files is known: some 570), in a folder of its own. A failure leaves the old game as it was and a log to send.
3. It plays 300 pictures without a window and compares them with a checksum that we ship: the game works, or it says so before the player finds out.
4. It puts the program where it belongs, asks whether the disc image is to be moved, copied or left, and makes the entry: Steam and the desktop on Linux, the start menu on Windows, an app on a Mac.
5. Started again it offers *Update* (1.5 MB of source, then step 2), *Repair* and *Remove*. Saves, states, settings and mods lie in another folder already and are never touched.

Make, a shell, `sed`, `awk` and Python are not on a player's machine: Setup runs the compiler itself, by a list that our makefile writes when the download is made.

## Lanes

1. **Windows, 64 bits, finished:** the window, sound, boxes, WinHTTP, file names in any language, the clock in sleep, reports of faults; `windows.py` on the real Windows. Most of it lies in `port/sys/windows/`.
2. **The build without make:** the list of steps, the program that runs them (several at a time, progress, stop, a log), the `sed` step on the wasm done by `wasmtool`, one archive per system with its licences. On a clean Linux, Windows and Mac without anything.
3. **Setup's window:** finding and checking the disc, progress, messages, putting in place, entries, the test after the build.
4. **Update, repair, remove**, and the download page with its texts. The Deck in both modes, measured there.
5. **The Mac**, if it is to be in the first version: Setup as an app, signing.

Lanes 1 and 2 can go side by side.

## For the user to decide

1. **Only the 64-bit program for players?** I say yes. The 32-bit one is then ours alone, for tests.
2. **Everything in one download (65 MB), or 5 MB that fetch zig from its own site?** I say one download: it works without that site and always with the version that was tested.
3. **The Mac in the first version?** Without an Apple developer account (99 dollars a year) macOS refuses a downloaded Setup until the player allows it in the system settings.
4. **A signature for Windows** costs money every year too. Without one SmartScreen warns about Setup; the game that is compiled there carries no such mark. Begin without?
5. **A licence for our own code.** The repository has none, so strictly nobody may pass on or change what we publish. And the download has `src/`, the reconstructed source of the game, as the public repository has today: that risk is
   the same as now, but more people will see it.
6. **The disc image:** the game reads it all the time (637 MB). Copy it into the game's folder, or leave it where it is and remember the place? I say ask, and offer to leave it.
7. **The name** of Setup and of the page: "Wild Arms" is somebody else's trademark.
