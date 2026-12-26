<!-- The text for a page with the downloads, such as a release on GitHub. port/setup/make-setup.sh fills in the version, the sizes and the checksums and writes
     build/port/setup/PAGE.md. Nothing publishes it. -->
# Holmcross @VERSION@

Holmcross is a native port of **Wild Arms** (PlayStation, the American release, SCUS-94608) for Linux and the Steam Deck, Windows and the Mac. It is not an emulator: the game's
program has been put together again as source in C, and is compiled for your computer. It can have a higher resolution, widescreen, 60 pictures a second in battles, save states and larger maps, or be just as the
original was.

**There is no file of the game in these downloads.** No pictures, no music, no maps, no story. You need your own disc. What you load is Holmcross Setup: it has the
source and a compiler, and builds the program on your own computer, in a few minutes. It uses no network.

## What you need

- The image of your own disc of Wild Arms, the **American release**: a `.bin` file of 637,163,856 bytes, such as `Wild Arms (USA).bin`. Other releases, `.chd` and `.iso` files do not work.
- Linux (64 bits, glibc 2.34 or newer, such as SteamOS 3 or Ubuntu 22.04), Windows 10 or 11 (64 bits), or a Mac with macOS 11 or newer.
- About 1 GB of free disk while it builds, 10 MB afterwards, and 2 GB of free memory.

## Downloads

| for | file | size |
|---|---|---|
| Linux, Steam Deck | `Holmcross-setup-linux.tar.gz` | @SIZE linux@ |
| Windows | `Holmcross-setup-windows.zip` | @SIZE windows@ |
| Mac with Apple's chip (M1 and newer) | `Holmcross-setup-mac.tar.gz` | @SIZE mac@ |
| Mac with an Intel chip | `Holmcross-setup-mac-intel.tar.gz` | @SIZE mac-intel@ |

## Steam Deck

1. Press the Steam button, Power, **Switch to Desktop**. Load the file for Linux there, and have your disc image on the Deck or on a memory card.
2. Right-click the download, **Extract**, **Extract archive here**. Open the new folder and double-click `holmcross-setup`; if it asks, choose **Execute**.
3. Setup looks for the disc image by itself. Press **Build the game**.
4. When it is ready, press **Add to Steam**.
5. Go back with **Return to Gaming Mode** on the desktop. The game is in your library, under Non-Steam.

## Linux

As on the Steam Deck, without the first and the last step. Setup can also be started in a terminal: `./holmcross-setup`.

## Windows

1. Right-click the download, **Extract All**. Open the folder that comes out and double-click **Holmcross Setup**.
2. Windows says **"Windows protected your PC"**. It says that of every program that has no paid signature, and this one has none. Click **More info**, then **Run anyway**.
   If you want to be sure that you have the right file, compare its checksum first (see below).
3. Setup looks for the disc image by itself. Press **Build the game**, and then **Play**.

## Mac

1. Double-click the download, and open **Holmcross Setup** in the folder that comes out.
2. macOS says that Apple could not check the app: nobody has paid Apple for that. Click **Done**, not Move to Trash. Then, once:
   - macOS 15 and newer: System Settings, **Privacy & Security**, all the way down, **Open Anyway**.
   - macOS 11 to 14: right-click the app, **Open**, and **Open** once more.
3. Press **Find it** to have Setup look for the disc image, or choose it yourself. macOS asks whether Setup may look into that folder. Press **Build the game**, and then **Play**.

## What goes where

- **The game** goes to the folder that you choose: `Games/Holmcross` in your own folder, or on a Mac `Applications/Holmcross` there.
- **The disc image** stays where it is, and the game reads it from there. If you want, Setup puts a copy into the game's folder.
- **Saves, save states, settings and mods** are not in the game's folder:
  Linux `~/.local/share/wildarms`, Windows `Saved Games\Wild Arms` in your own folder, Mac `~/Library/Application Support/Wild Arms`.

## A newer version

Load the newer download, unpack it and start Setup. It finds your game and says **Update**. Your saves and settings stay. If you have moved the game's folder since, choose it there first. Neither Setup nor the game looks for new versions by itself.

If the game does not start any more, start the Setup that you have: with the same version it says **Repair**, and builds the game anew.

## Removing it

Start Setup and choose **Remove**. It first shows what goes and what stays. Only the files go that Setup has put there; your saves and your disc image are never deleted. If you have added the game to Steam,
take it out of the library there yourself. Setup itself is not installed: delete the folder that you have unpacked.

## Licence

The port's own code is under the MIT licence. The source of the game's program, put together again from the disc's, is not ours to license; `LICENSE` in the repository says which is which. SDL2, rcheevos, stb_vorbis, the compiler and the other parts have their own; their licences are in the download, in `licences`. Holmcross is made by fans and has nothing
to do with Sony or Media.Vision. Wild Arms belongs to its owners. Please do not pass on a game that you have built, nor a disc image.

## Checksums (SHA-256)

```
@SUMS@
```

To compare: `sha256sum FILE` on Linux, `certutil -hashfile FILE SHA256` on Windows, `shasum -a 256 FILE` on a Mac.
