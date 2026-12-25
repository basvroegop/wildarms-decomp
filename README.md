# Wild Arms (USA) decompilation

A matching decompilation of **Wild Arms** (PlayStation, USA, SCUS-94608): C source that compiles back to
the exact bytes of the retail executables and overlays, written to read like the original 1996 source.

- **Compiler:** GCC 2.7.2 (PsyQ), maspsx, splat; everything runs in a Docker image.
- **Rules and project profile:** [`AGENTS.md`](AGENTS.md) (in Dutch). It sets the code rules, the decisions
  made so far and the commands.
- **Progress:** [`reports/progress.txt`](reports/progress.txt) gives two numbers per module and unit:
  - **matched under the rules:** the bytes match *and* the source passes the code rules (no fakematches);
  - **bytes matched:** the bytes match.

## What you need to bring

This repository contains **no game data, no BIOS and no SDK files**, and never will. You need:

1. **Your own dump of Wild Arms (USA)**, as BIN/CUE (MODE2/2352). Track 1 should have MD5
   `19f6de83eb8b7525d7bf8eb27566ce30` (Redump). If you have a CHD, convert it with
   `chdman extractcd -i game.chd -o game.cue`.
2. **The PsyQ SDK headers** (Run-time Library 4.4, from a PsyQ SDK archive you own). Install them with
   `tools/psyq-headers <sdk.zip>` into `include/psyq/`, which is ignored by git.
3. **Optional: your own dump of the European release (SCES-00321)** for the EU cross-check (`make eucheck`).
   Extract it the same way into a directory, and point `WILDARMS_EU` at that directory.

No BIOS is needed to build or check the decompilation.

## Building

```sh
docker build -t wildarms-tools docker      # toolchain image (once)
tools/extract "Wild Arms (USA).bin"        # your disc -> extracted/ (checked against config/extracted.sha1)
tools/dk make split                        # generate asm/ and the linker scripts
tools/dk make -j8 check                    # build and compare every module with retail (165 checks)
```

Other commands (`make diff`, `make rules`, `make progress`, `make eucheck`, the permuter and m2c) are listed in
`AGENTS.md`, under "Commando's".

`tools/dk make maps` lists the maps of your disc (tables, scripts and texts) in `build/maps/`; the format is in
`reports/mapdata.md`.

## Not in this repository

The following are copyrighted, and `.gitignore` keeps them out:
- disc images;
- extracted files (`extracted/`);
- the generated assembly (`asm/`);
- build output;
- SDK headers;
- BIOS files.

## Licence

MIT, for `port/` and `tools/` only (`LICENSE`). `src/` and `include/` are the game's source put together again, and not ours to license.
