# The native port: Linux first, for the Steam Deck

The game's own C (`src/`) compiled for x86 Linux, with native versions of the 177 PsyQ library functions it calls. No
MIPS code is run or translated. The matching decompilation stays what it is: **the port never changes a byte of it**.

You bring your own disc (BIN/CUE); the port builds without the matching build and without Sony's headers. Nothing of the
game, the SDK or the console goes into this repository or into a published build: a built program holds the game's code
and its texts, so everybody builds their own.

## Decisions

1. **A 32-bit program (i386) first.** Pointers, `long` and every struct then have the PlayStation's size, so the files of
   the disc, which hold pointers, load unchanged. A trial compile of all 261 source files with GCC 12 `-m32` gave 240
   without an error; the others need only the GTE macros and `stdarg.h`. A 64-bit build would need every type that comes from the disc
   split in a file and a memory form; that is a later step, when the game runs and can be compared.
2. **The PlayStation's memory map is kept where the game uses it.** 2 MB at 0x80000000 and the scratchpad at 0x1F800000
   are mapped at those addresses (`MAP_FIXED_NOREPLACE`): the game loads its files at fixed places (0x8014F000,
   0x80164000, 0x8017C000, 0x801A3000, 0x801B0000).
3. **Primitive tags keep 24 bits of an address.** Whatever can be in a list lies above 2 MB and below 16 MB; below 2 MB a tag means
   0x80000000 and up. So `addPrim` and `DrawOTag` work unchanged. `port/layout.ld` puts all variables of the game's C, of `port/game/`
   and of `port/psyq/` first, right behind the code, and then the stacks that they run on; what `port/sys/` has, which is never in a list,
   follows and may go on past 16 MB. Three things keep it so:
   - linking fails, on Linux and for Windows, when one of those variables or a stack ends above 12 MB, and names it. There is no list of
     names to keep up: a new variable of theirs is in those sections, or linking fails for that. The variables now end at 5.7 MB
     (Windows: 5.9); the stacks lie at 8 MB and end at 8.6 in both;
   - a large buffer of theirs is not a variable: `Program_Memory` (`program.c`) gives it, from a block behind everything else, until the next program starts. No primitive may lie in it;
   - `setaddr`, with which the SDK's macros write a tag, looks at the address (`port/include/libgpu.h`), and stops the program right there.
4. **The API is replaced, not the hardware.** `port/psyq/` implements the library functions (libgpu, libgte, libcd,
   libsnd, ...) natively. No register, DMA or CPU model. The GTE functions are plain integer functions with the
   chip's rounding and limits, because game logic reads their results. Video memory stays a 1024 x 512 image: the
   game copies to, from and within it.
5. **The game's data stays at its PlayStation addresses and comes from the disc** (changed in step 1; the plan was to
   convert the assembly data and link it in). Every global of the game is an absolute address, taken from the matching
   build. Only the functions are native.
6. **Overlays are linked in under their own names** (`cdef05_...`), and the disc layer writes a jump to the native
   function over the entry of each MIPS function it reads. See "How the data and the overlays work".
7. **Changes to the game's source** are the last resort: only under `#ifdef PORT`, with a `// PORT:` reason, for what
   the PlayStation got away with (a value never set, a wait on a variable an interrupt changes). `make check` must stay
   165 times OK.
8. **Same behaviour first.** 320x240, the original speed and the game's own logic, compared with the original. What
   the Deck adds (higher resolution, 16:10, quick saves) comes after that and can be switched off.
9. **A higher resolution is a second picture beside the console's, drawn by the processor** ("A higher resolution"). The game
   and the tests go on with the first one, so nothing the game does can depend on it. A wider picture is a third, in the same
   way ("A wider picture").
10. **The network is for RetroAchievements alone, and only when the player has switched that on** ("RetroAchievements"). Never on the game's thread, by the system's own means (`curl`,
   WinHTTP) and not with a library for safe connections in the package. Code of others is in two places, unchanged: `port/rcheevos/` and `port/stb/`.
11. **The player's disc image is only ever read.** Mods are put over it while reading, and a mod that needs machine code is refused as a whole ("Mods").

## Build and run

    port/pk make -C port -j8
    port/pk timeout 60 build/port/wildarms --headless --fast --log=all --frames=300

**No matching build is needed.** Where the game's data lives in memory says `port/names.txt`: the names, addresses and sizes of every program and overlay, the C files of each, and which parts of a program
are no data. It holds nothing of what the game has at those addresses. The list is made from the matching build, so after a change of names, types or files in `src/`, `include/` or `config/`:

    tools/dk make split && tools/dk make -j8       # the matching build
    port/pk make -C port check-names               # is the list what the matching build gives?
    port/pk make -C port names                     # writes it anew; then commit it

The disc is `disc/Wild Arms (USA).bin`, or `--disc=PATH` or `$WILDARMS_DISC`. The game starts as on the console: the logos,
the opening film, the title. Options, most of them for tests:

| option | what it does |
|---|---|
| `--log=all` or `sys,cd,gpu,snd,pad,card,prim,win,mid` | shows library calls; `prim` (every primitive), `win` (the pace of every picture) and `mid` (how many shapes of a battle are found again in its next picture, `between.c`) are not in `all` |
| `--check` | looks for the disc and the libraries, says what is missing, and ends |
| `--skip-intro` | straight to the choice of a save, without the logos, the films and the title |
| `--fast` | time passes only in `VSync`: every run is the same, as fast as it can be |
| `--frames=N` | stops after N frames and lists the stubs that were called |
| `--press=60:right,80:cross` | presses buttons at a frame. A new game, with `--skip-intro`: `60:right,80:cross,120:cross` |
| `--watch=ADDR[:SIZE],...` | shows values in memory when they change |
| `--poke=FRAME:ADDR:SIZE=VALUE,...` | writes memory: another map, a battle |
| `--headless`, `--window` | without or with a window; a window is the default when there is a display |
| `--fullscreen`, `--scale=whole` | starts on the full screen (a package does by itself; `--no-fullscreen`); enlarges by whole numbers only (`--scale=fit`) |
| `--keyboard` | the keyboard plays as well while a controller is connected (`--no-keyboard`) |
| `--states=FOLDER` | where the save states are; `--state-test=`, `--state-record=`, `--state-replay=`, `--state-parts` are for the tests and the build, see "Save states" |
| `--volume=N` | the loudness of everything, 0 to 10 |
| `--settings=FILE` | where the settings menu keeps what the player has set; `none`: nowhere. Without a window there is no file unless this names one |
| `--shot=FRAME:FILE.png,...` | writes what the screen shows; `--shot-vram=` writes the whole video memory |
| `--card1=FILE`, `--card2=FILE` | the memory cards; `none` is an empty slot |
| `--play=FILE[,NAME=VALUE...]` | a scripted player, see "Tests" |
| `--dump=FRAME:FILE,...` | writes the 2 MB of memory, for `port/tools/compare.py` |
| `--no-sound` | does not use the sound device; the music still runs and ends |
| `--wav=FILE` | writes what sounds to a file, also without a device or a window; with `--fast` the same file every time |
| `--sound-twins` | with `--fast` and `--skip-intro`: runs the original's sound library beside the port's, see "Sound" |
| `--film-twins=FILE` | unpacks a film of the disc also with the original's code, compares, and ends; see "Films" |
| `--resolution=N` | 1 (the console's, the default) to 4: so many times the dots across and down, see "A higher resolution" |
| `--aspect=SHAPE` | `4:3` (the default), `16:10`, `16:9` or `screen`: a wider picture, see "A wider picture" |
| `--fill-strips`, `--no-fill-strips` | the 8 rows above and below that the original leaves black are drawn too, see "The black strips above and below" |
| `--field-zoom=N`, `--world-zoom=N` | `1/2`, `2/3`, `original` (the default), `4/3`, `3/2` or `2`: the places, and the world map, from farther off or nearer, see "How near the view is" |
| `--screen=WxH` | without a window: the screen that `--aspect=screen` follows |
| `--no-smooth` | with a higher one: corners of models on whole dots, as on the console (`--smooth`) |
| `--slow=N` | drawing takes N times as long, to see what happens on a slow machine |
| `--buttons=SET` | `playstation` (the default), `ps5`, `xbox`, `deck`, `nintendo`, `keyboard` or `auto`: the button symbols the game shows, see "Button symbols" |
| `--quick-battle` | the field fades over into the battle, where everybody stands ready (`--no-quick-battle`), see "Into a battle" |
| `--enemy-hp=KIND` | `off` (the default), `analyzed` or `always`: a bar over each enemy in a battle with the HP it has left, see "Bars for the enemies' HP" |
| `--party-hp` | the same bar over each of the party (`--no-party-hp`, the default), see "Bars for the party's HP" |
| `--enemy-weakness=KIND` | the same three: a mark at each enemy of the element that hits it double, see "The enemies' weaknesses" |
| `--idle-in-menus` | in a battle those who wait go on breathing while a menu is open (`--no-idle-in-menus`), see "Idle in menus" |
| `--battle-speed=N` | 1 (the default), 2, 3 or 4: battles go so many times as fast, their menus and messages do not, see "The speed of battles" |
| `--item-fix` | the "255 item trick" does not work (`--no-item-fix`), see there |
| `--fast-forward=N` | `off` (the default), 2, 3 or 4: so many times as fast outside battles while it is switched on, see "Fast forward" |
| `--speed-button=B`, `--speed-button2=B` | the two buttons that switch it on and off, and in a battle go to the next speed of battles: `none`, one of the PlayStation's (`r2`, `triangle`, `start`, ..), `l3`, `r3` (a stick pressed; `r3` is the first one's default), `rstick` (the right stick pushed), `back1` to `back4`, `misc`, `touchpad`, or a key, `tab` (the second one's default), `f`, `rctrl`, `f5` or `f9` |
| `--quick-save-button=B`, `--quick-save-button2=B`, `--quick-load-button=B`, `--quick-load-button2=B` | the buttons of quick save (`l3` and `f5`) and quick load (`l3` and `f9`), by the same names; one that is in both saves when it is pressed and loads when it is held, see "Save states" |
| `--own-buttons` | the game's own six actions have the buttons given here, whatever a save has (`--no-own-buttons`, the default: those of the save): `--menu-button=B`, `--tools-button=B`, `--accept-button=B`, `--cancel-button=B`, `--role-button=B`, `--dash-button=B`, each once more with a `2` before the `=`; only the PlayStation's buttons. See "The buttons, and Controller Config." |
| `--small-map=CORNER` | `off` (the default), `upperright`, `upperleft`, `lowerright` or `lowerleft`: a small map in that corner, see "Maps for the player" |
| `--large-map=on` | a button opens a map of the room (`--large-map=off`, the default). `select`, the word before 2026-12-24, still means on |
| `--map-button=B`, `--map-button2=B` | the two buttons for it, with the words of fast forward's: `select` (the first one's default), `none`. With the large map off they hide the small one and bring it back |
| `--early-world-map` | the large map shows the world also before the party has the Magic Map (`--no-early-world-map`, the default) |
| `--world-on-map=explored` | on the map of the world only the land and sea that the party has been near (`--world-on-map=whole`, the default) |
| `--map-look=LOOK` | of both maps: `tiles` (the default) or `flat` |
| `--map-rooms=whole` | both maps show all of a room from the start, what has not been seen see-through (`--map-rooms=seen`, the default: only what has been seen) |
| `--map-chests`, `--map-people`, `--map-trail` | marks for chests and for people, and the party's last steps on both maps; each is off by default (`--no-map-...`) |
| `--map-shops=visited`, `--map-shops=all` | symbols for inns, shops, guilds, whoever reloads the ARMs and places to save: those the party has seen, or every one (`--no-map-shops`, the default) |
| `--map-dark` | both maps also in dark rooms, where a light shows only what is around the party (`--no-map-dark`, the default). What counts as seen there is what the light has shown |
| `--map-chests=hidden` | chests, and also the items in pots, crates and on shelves and the places with a Fast Draw |
| `--map-count` | on both maps how many of the place's chests are open, "13/18" (`--no-map-count`, the default) |
| `--no-map-places` | not how many each place has, on the map of the world; with marks for chests that is there while the legend is open (`--map-places`, the default) |
| `--map-contents` | on the large map what is in each chest that is marked (`--no-map-contents`, the default) |
| `--no-dither` | leaves out the dot pattern in smooth colours, for comparing with pictures that have none (`--dither`) |
| `--achievements` | RetroAchievements, for who is logged in there (`--no-achievements`, the default), see there |
| `--achievements-server=URL` | for tests: another server than theirs, on this machine only (`http://127.0.0.1:PORT`) |
| `--mods=FOLDER` | another folder with mods than `mods` beside the memory cards; without a window there is none unless this names it, see "Mods" |
| `--mod=NAME`, `--no-mods` | this one is on in this run, or none; what the player has chosen is left alone |
| `--check-mods` | says of every mod in the folder what it is and whether it can be used, and ends |
| `--list-music`, `--list-music=FOLDER` | names every piece of music on the disc, with its length, where it repeats and where it is heard, and ends; with a folder it writes each there as a WAV file, see "Music of your own" |
| `--new-mod=NAME` | makes a mod to begin with in the folder, and ends: `MODDING.md` |
| `--disc-files=FOLDER` | writes the files of the disc there, but for films and speech, with `places.txt`: where the numbers of items, monsters and chests are, for who makes a patch; and ends |
| `--mod-music=MOD:FOLDER` | writes all music that a mod takes from the disc of another game as WAV files to the folder, with `list.txt`, and ends: see "Music of Wild Arms 2" |
| `--sixty` | battles show 60 pictures a second, one between every two of the game's (`--no-sixty`, the default), see "Battles at 60 pictures a second" |
| `--touch=alone`, `--touch=always`, `--touch=never` | on Android: buttons on the screen while there is no controller (the default), always, or never, see "Buttons on the screen" |
| `--touch-size=SIZE`, `--touch-transparency=MUCH` | `small`, `normal` or `large`; `low`, `normal` or `high` |
| `--touch-screen=DPI[,LEFT,TOP,RIGHT,BOTTOM]` | the same on a computer, for tests: a window that takes fingers, with so many dots per inch and so many taken at its edges |
| `--second-screen` | there is a picture on a second screen too (`--no-second-screen`, the default), see "A second screen" |
| `--battle-menus=WHERE`, `--main-menu=WHERE` | with a second screen: these menus `ingame`, the game's own above, or `second`, the port's own below (the default) |
| `--no-second-buttons` | with a second screen: no buttons there for the speed, the save states, quick save, quick load and the menus (`--second-buttons`, the default) |
| `--battery=PERCENT[,charging]` | what the bar of the second screen says of the battery, for tests; without it only Android is asked |
| `--second=1240x1080` | there is a second screen, of that size: on a desktop in a window of its own, in a test for `shot-lower` |
| `--shot-middle=A-B:FILE` | a battle's picture before, the one between and the one after, side by side, for each of these frames: `FILE_000400.png` |

Pictures, dumps and sound files are game data: write them below `build/port/` (ignored by git). A test without a window:

    port/pk timeout 60 build/port/wildarms --skip-intro --headless --fast --press=60:right,80:cross,120:cross \
        --frames=700 --shot=690:build/port/shots/map.png

`--skip-intro` never comes by itself, also not with `--play` or `--press`: what a script presses should do what the same
buttons do for a player, and the tests of the logos, the films and the title are scripts too. The older tests give the option.

A battle: the scripted player's command `battle N BACKDROP` (see "Tests"). Another first map: poke `charStarts` (80011A94: map, x, z, direction, 2 bytes each) at frame 5.

| console | keyboard | controller |
|---|---|---|
| direction pad | arrows | direction pad, left stick |
| cross, circle, square, triangle | Z, X, A, S; Enter and Escape are always "Accept" and "Cancel", whatever buttons these have | the lower, right, left and upper one (Xbox: A, B, X, Y); on Nintendo's own controllers and an AYN Thor A, B, Y, X, by the letters |
| L1, R1, L2, R2 | Q, W, 1, 2 | shoulders, triggers |
| start, select | Space, Backspace | Start, Back |
| the port's settings | F1 | both sticks pressed (L3 + R3) |
| fast forward on and off, when it has a speed in the settings; in a battle: the next speed of battles | Tab | the right stick pressed (R3); others: Options, Controller, "Controller Config.", "Speed" |
| quick save and quick load ("Save states") | F5, F9 | the left stick (L3): pressed it saves, held for a second it loads; others: "Controller Config." |
| the large map, or with that off the small one away and back, when they are on in the settings | Backspace (Select) | Back (Select); others: "Controller Config." |
| the settings, on the title and where a save is chosen at the start | S (triangle, "Menu") | Y (triangle, "Menu"): a line at the bottom says so |
| the save states, there and in the main menu | A (square, "Tools") | X (square, "Tools"): the same line; in the main menu it is below the icons |

On the port's own pages cross is whatever the player has for "Accept", circle "Cancel", square "Tools" and triangle "Menu"; the texts here say cross, circle, square and triangle for short.

F11 or Alt+Enter switches the full screen, F10 the enlarging by whole numbers; the settings file keeps both. Every controller plays as the first one.
While a controller is connected the keyboard does not play (`--keyboard`: both do): on its desktop a Steam Deck sends Enter along
with A and Escape along with B, and a player got the menu of Start with every A.

**Memory cards** are raw images of 128 KB (`.mcd`), the format of most emulators and card readers. The defaults are
`card1.mcd` and `card2.mcd` in `$XDG_DATA_HOME/wildarms` or `~/.local/share/wildarms`; a card that is not there is made,
formatted. An image that another program has changed counts as a card that was swapped. The console does not
look at the checksum of sector 0 and some converters write a wrong one: such a card is accepted, and mended at the next write.

What keeps the saves safe (`port/sys/card.c`):
- The game deletes the old save before it writes the new one. So it writes to a card in memory, and the file follows when the
  save is complete: first `<image>.tmp`, brought to the disk, which then takes the image's name. Whatever ends the program, the
  file is the card before the save or the one after it. If the disk refuses, the game says "Save failed!" and the file stays.
- A card that another copy of the program changed in the meantime is never written over: the save fails, and the
  game then sees the new card.
- A file that is no card (another size, unreadable, a link to nowhere) is left alone: the slot is empty and a box says why. A
  damaged card that the player lets the game format is kept as `<image>.old`.

**`card1.mcd.maps`** beside a card is no card: the port keeps there what the player has seen of each map, for its own maps (see "Maps for the
player"), and which kinds of enemy Analyze has told the HP of (see "Bars for the enemies' HP"). The card is the same with and without it, and may be copied, swapped or deleted without it: then the maps begin empty.

A crash names the function and its callers. A function that has no native version stops the program with its name.

## A package to try it on another machine

    port/pk make -C port -j8 && docker build -t wildarms-package port/package && port/package/make.sh

gives `build/port/wildarms-linux.tar.gz`: the program and its own 32-bit SDL2 (it looks for the system's screen, sound and
controller libraries when it runs). Steam takes a program but no script, so the program does it all itself when `lib/` with that
SDL2 is beside it (`port/sys/package.c`): it finds the disc image by its size, starts on the full screen, writes
`~/.local/share/wildarms/log.txt` (with every change of the buttons and where it came from) and says in a box why it stopped.
`add-to-steam.sh` makes the menu entry that Steam lists, "Holmcross"; an entry "Wild Arms" of before is taken over when it starts the same program, and left alone when it starts another copy. It needs glibc 2.34 or later and the system's
32-bit X11 and OpenGL libraries, which Steam needs as well; without them, or with the wrong disc image, a box says so (with the
system's own `kdialog` or `zenity` when SDL cannot show one). For your own use only.

Tried on virtual screens and a virtual desktop (`port/tests/deck.py`). The packages of steps 3 to 5 were also played on a Steam Deck
through Steam; those of step 6 and 7 not yet.

### What to try on a real Deck

1. **The start:** unpack the package over the old one, start it from Steam in gaming mode. The old saves must be there.
2. **The pace:** walk through a town for a minute at 60 Hz. Close the game with the Steam button and read the last line of the log that
   begins with `pictures:`; at 60 Hz it should name only a few at an uneven pace. On an OLED Deck, at 90 Hz as well.
3. **Sleep:** press the power button in the field, in a film and in a battle; wait a minute, wake it. Picture, music and buttons should go
   on within a second or two.
4. **Sound:** connect and take away headphones, with and without Bluetooth, while music plays.
5. **The Steam button and the "..." menu** while walking: the hero must stop, and walk again after it.
6. **A second controller,** and the Deck in a dock with a television of 1080p or 4K.
7. **Closing from Steam's menu** right after a save, then starting again: the save is there.
8. **The battery and the heat** in half an hour of play, beside another small game.
9. **The settings menu:** press both sticks in a town, in a battle, on the title; and the pages behind Menu, Options. The hero must not move or
   act when it closes. Change the volume and "Boot", close the game, start it again. "Window" does nothing useful in
   gaming mode.

## For Windows

**Players get the 64-bit program** (2026-12-25; "The program for Windows" under "64 bits"). The one of this section is the answer key for it, and most of what Windows needs is
the same files in both.

The same program for 32-bit Windows (10 or later, on any 64-bit one), built on Linux with mingw. It takes the same files:

    docker build -t wildarms-windows -f port/docker/Dockerfile.windows port/docker
    WILDARMS_IMAGE=wildarms-windows port/pk make -C port WINDOWS=1 -j8            # build/port/windows/wildarms.exe
    WILDARMS_IMAGE=wildarms-windows port/pk port/package/make-windows.sh          # build/port/wildarms-windows.zip

The zip holds the program, SDL2 and a text for the player: unpack it, put the disc image beside `Holmcross.exe`, start that. The
options are the same. For your own use only, like the other package.

**Saves, `settings.txt` and the log** are in `Saved Games\Wild Arms` in the player's own folder (`%USERPROFILE%`). That is the place
Windows has for them. The player can find it, unlike `AppData`; OneDrive does not copy it in the middle of a save, as it may do with
`Documents`; and the program's own folder may be one that cannot be written. `$WILDARMS_DATA` names another folder. The cards are the same files as
on Linux.

**What is different** is in `port/windows.mk` and `port/sys/windows/`. The files of `port/sys/` are compiled as they are, against small headers
(`port/sys/windows/include/`) for what Windows lacks; only `crash.c`, `files.c` and `http.c` have another version there.

| Linux | Windows |
|---|---|
| `mmap` at 0x80000000, 0x1F800000 and 0xBFC00000 | `VirtualAlloc` there, in a program marked "large address aware": a test program got all three in 2000 starts out of 2000 on Windows 11 |
| linked at 0x400000, `-no-pie` | linked at 0x200000, for its code and tables are larger and the variables have to end below 8 MB; without address randomization or a table to move it; `port/layout.ld` and its check are the same too (decision 3) |
| the game's own stack (`context.S`) | the same, and the thread block (`fs:`) is told where it is, or Windows ends the program at the first fault |
| `SIGSEGV`, `SIGTRAP`: accesses through NULL, breakpoints of tests, the report of a crash | a vectored exception handler, which gives the same functions the same registers |
| pthreads, `clock_nanosleep`, a clock that stops in sleep | Windows' own locks, a high resolution timer, the unbiased interrupt time |
| a file put in place by `rename`, `fsync` of the folder, a lock on the folder | `MoveFileEx` with write-through, tried again while a virus scanner holds the file; a file `lock` beside the cards |
| names that begin with a letter, ELF sections | names with an underscore, COFF sections (`modtool -w`); a call of an overlay at its fixed address goes through a register, for the linker cannot reach it |
| structs | the console's layout, not Microsoft's (`-mno-ms-bitfields`), and small ones returned in memory |
| `libSDL2-2.0.so.0` in `lib/` | `SDL2.dll` beside the program, drawing with Direct3D 11 (`SDL_RENDER_DRIVER` for another) |
| the box that says why it stopped: a new run of the program | the same, with Windows' own box |

**One limit.** Windows gives no memory below 64 KB, so a use of a NULL pointer is caught as on Linux. Between that and the program other
things of Windows may lie; a pointer of the game that is wrong in just that way would hit those. None is known.

**Tested** on Windows 11, without a window (`port/tests/windows.py`, which says how): fourteen scripts of now nineteen, from the logos and the film
through maps, menus and a save to battles, give the same video memory, main memory, sound, card and log as on Linux, to the last
bit. On its screen of 60 Hz (2026-12-25): the full screen, a window, made larger and minimized, keys, sound (WASAPI), 1167 pictures of the logos and the film of which 11 came
unevenly and 3 not; the boxes; a log for who starts it in the Explorer (until then there was none). Nobody has held a controller at it for a test.

## 64 bits

Macs with Apple's processors and phones run 64-bit programs only, and give a program no memory at 0x80000000. The game's data and the overlays on the disc are full of
pointers of 4 bytes to just there. So for those systems the port goes a way round: **C → WebAssembly → C → any 64-bit compiler.** In wasm a pointer has 4 bytes, and
all memory is one block that begins at 0; `wasm2c` makes C of it again, in which each access is "the place of the block + the address". The console's addresses stay as they are in the block.

    docker build -t wildarms-wasm -f port/docker/Dockerfile.wasm port/docker       # clang for wasm32, wabt, a compiler for arm64, qemu
    WILDARMS_IMAGE=wildarms-wasm port/pk make -C port WASM=1 -j8                   # build/port/wasm/x86-64/wildarms
    WILDARMS_IMAGE=wildarms-wasm port/pk make -C port WASM=1 HOST=arm64 -j8        # build/port/wasm/arm64/wildarms, for Linux

**The 32-bit programs for Linux and Windows stay**, built as before: they are the answer key for this one. **What there is now** (2026-12-25) is the whole port: the game with all 165 programs and overlays, window, sound,
controllers, settings, save states, mods, maps, achievements. A package for Linux, as that of the 32-bit program:

    docker build -t wildarms-package64 -f port/package/Dockerfile64 port/package
    WILDARMS_IMAGE=wildarms-package64 port/pk port/package/make-linux64.sh         # build/port/Holmcross-linux64.tar.gz

**With zig alone**, on a player's machine: "Setup" below. **For Android**: below.

### The app for Android

For a device of one's own: the game is compiled in it, so **it is never passed on**. The plan, with what others would get in its place, and what the user's Thor has shown: `STUDY-ANDROID.md`.

    IMAGE=wildarms-wasm    make -C port WASM=1
    IMAGE=wildarms-android make -f port/wasm/host.mk HOST=android WASMTOOL=build/port/wasm/tools/wasmtool -j6
    IMAGE=wildarms-apk     port/android/make-apk.sh           # build/android/holmcross.apk, looked through by check-apk.py; with "zigtest" the small app that tries zig on the device
    IMAGE=wildarms-apk     port/android/thor.sh               # says its commands: pair, connect, busy, install, disc, start, pictures, log, speed, zigtest ...
    IMAGE=wildarms-apk     port/tests/android_app.py disc     # the app's files and network, with Java on a computer
    IMAGE=wildarms-apk     port/tests/android_device.py       # the app on the device: away and back, ended meanwhile, the page, the picker, the network. The player's saves are not touched

| `port/android/app/` | |
|---|---|
| `Holmcross.java` | what the app begins with, and its one page: choose the disc image, saves out and in, share the log, and what the game said when it stopped. With a disc image it goes straight to the game. Plain buttons for a finger or a controller |
| `Game.java` | the game: SDL2's own activity, unchanged, in a process of its own (`:game`), above the page. It takes the whole display |
| `Disc.java`, `Saves.java`, `Web.java` | the copy of the disc image, cards and ZIP files, https. Nothing of Android's in them, so they are tried on a computer |
| `Second.java` | the display below the game, if there is one: a window there that never takes the focus, see "A second screen" |
| `Folders.java` | the app's folder, `Android/data/app.holmcross/files`: `disc/`, and `wildarms/` for saves, settings and log |

- **The end.** When the game's process has gone Android shows the page again. The game leaves a file about how it ended (`wasm/outside/android.c`): empty, and the app closes too; a text, and the page has it; none, and Android's own reason is there.
- **The player goes away** (`port/sys/leave.c`): the game and its sound stand still, and `states/resume.wastate` is written. If Android has ended the game meanwhile, the next start takes that up by itself and says "Back where you were". It is on no page and none of the player's. `--no-resume` leaves it
  alone. On Linux SDL's messages are played to the program (`deck.py window_away`, `window_leave`).
- **"Files and saves"** in the settings menu opens the page over the game. After a new disc image or other settings the game's process is ended there and comes back with the state.
- **The ZIP** holds the cards, the maps walked on (`card*.mcd.maps`) and the save states, never the login for the achievements.
- **Tests on a device** (`android_device.py`) play in a folder of their own, `files/test/`, for half an hour after they have touched `files/test-now`; the player's saves are not opened. `thor.sh busy` says whether somebody is using the device, and nothing is started or installed then; `MINE=1` for whoever holds it.
- The picture is made anew if Android has thrown it away (`window.c`). The Back button opens the settings, as F1. "Screen" is not among them: there is no window.

### The program for Windows

    docker build -t wildarms-zig -f port/docker/Dockerfile.zig port/docker                 # after wildarms-wasm
    WILDARMS_IMAGE=wildarms-zig port/pk make -C port WASM=1 HOST=windows -j8               # build/port/wasm/windows/wildarms.exe
    WILDARMS_IMAGE=wildarms-package64 port/pk port/package/make-windows64.sh               # build/port/Holmcross-windows64.zip

It does all that the 32-bit one does, with the same cards, settings and states in the same folder, and much of it is the same code: `port/sys/windows/` has the threads and clocks, folders, boxes, options,
WinHTTP and the names of faults for both. In `port/wasm/outside/windows/` is only what is otherwise here:

| | |
|---|---|
| `block.c` | the 8 GB of addresses and the console's memory, seen at both of its places: one section, mapped twice into a placeholder. Windows wants to be told which pages are used, so it is told as the inside's heap grows |
| `files.c` | the inside's files with Windows' own calls: names in any language (the program's code page is UTF-8, by the manifest), a file put in place while a virus scanner holds it, the lock on a folder that the 32-bit program knows too |
| `crash.c` | a fault: the calls with the inside's names, from a list that the build takes out of the generated C, for Windows has no `dladdr` |
| `start.c` | where the messages go: a terminal, a file, or the log |

The port is called **Holmcross** (the user, 2026-12-25): its windows, boxes and the file's properties (`GAME_TITLE` in `port/sys/places.h`, for every system), and the program and folder of the packages for players. The folders of saves
and settings are called "Wild Arms" and `wildarms` as ever, and so are our own builds and tests (`build/port/.../wildarms`) and the 32-bit package for tests. The same source gives the same `wildarms.exe`, byte for byte (no time is written into it);
on Windows itself another one, which plays the same.

**Tested** on Windows 11 (2026-12-25): `windows.py 64`, 19 of 19 the same as on Linux, in every byte of memory; save states of twelve scenes from Linux there and back; achievements against a server of our own, and none asked
whose certificate is no good; the window, sound, keys and boxes as above (1192 pictures, 12 unevenly, 2 not); from a folder `Spiel für 日本`; four times as fast in fast forward, in the field and in battle, at 1 x and 3 x.
In Wine: `wasm.py`, `states.py windows`, `achieve.py windows`, `mods.py windows` (`WINDOWS=build/port/wasm/windows/wildarms.exe`). A controller has not been tried by hand.

### Where the line is

**The whole port is inside the block, `port/sys` too.** Outside is only what an operating system does: memory, threads, files, faults, the clock (`port/wasm/outside/`, 1700 lines). The plan was to
leave `port/sys` outside, as 64-bit code. Against that:

- It has 20,000 lines, and they and the library look at each other's variables in both directions. Every pointer over that border would need the place of the block added or taken away by hand, and one
  that is forgotten shows only when it is used.
- Inside, a pointer and a `long` have 4 bytes, on Linux, a Mac and Windows alike. So save states, the settings, the maps, mods and achievements are the same code with the same sizes; a state goes from the
  32-bit program to this one and back.
- It costs no speed (below), so drawing need not be outside for that.

Of `port/sys`, eight files are about an i386 processor or an operating system. Five have another version in `port/wasm/inside/`; the three that compare the port with the original's own code (`twins.c` ..) are left out.

**The window, sound and controllers** are `port/sys/window.c` and `sound.c`, inside, the same as in the 32-bit program. They call SDL2's functions by their names; those are imports of the wasm program, and
`port/wasm/outside/sdl.c` has one line for most of the 45: pointers get the block's place, and what SDL2 gives (a window, a texture, a controller) goes inside as a number. Three things need more:
- *An event* is copied as it is: it has 56 bytes and the same layout on both sides, for those that the port reads.
- *The sound* is asked for on a thread that SDL2 has made, of which the inside knows nothing. So a thread of the inside lends it its place (`Host_LendThread`): the callback runs in here as if it were that one.
- *Loading.* SDL2 is loaded with `dlopen` when a window is opened, not linked, on a Mac too. A run without a window needs none, one that finds none can say so, and the same lines find the one in the package, in the app or on the system.

A question to a server goes out whole: `port/sys/http.c` is compiled for the outside as it is and starts the system's `curl` (`outside/network.c`), which a Mac has too, with the system's certificates. A message box comes from a new run of
the program, as in the 32-bit one, but that run stays outside (`outside/say.c`).

### How it goes

    .c --clang--> .raw.s --wasmtool--> .s --clang--> .o --wasm-ld--> game.wasm --wasm2c--> 24 files of C --gcc--> wildarms

`port/wasm.mk` has the steps, and `port/tools/wasmtool.c` is to them what `modtool.c` is to the 32-bit program. All programs and overlays go the same way; none has a special case.

| what | how |
|---|---|
| variables of the game | a number, their address on the console. Before clang optimises they are told to be somewhere else: else it takes the place that it would choose itself for granted, a multiple of 16, and leaves out bits of the address |
| calls through pointers | the tables of the disc hold MIPS addresses, and over each function on the disc `modules.c` writes a jump, as for the 32-bit program. The number in it is the function's number in wasm. `port/wasm/outside/calls.c` stands in place of `wasm2c`'s own call: a small number is a function, anything else is an address of the console, where it reads the jump. So whichever overlay is loaded is called |
| calls with other arguments than the function has | wasm stops at those. A direct call names how it calls (`Btl_ShowMessage$iiii_i`), and where that is not how the function is, `wasmtool link` writes a bridge; there are 13. For pointers `calls.c` has bridges for up to 12 arguments. What is too much is left out, what is missing is 0 |
| a result that a function does not give | the game's windows are run by a function that returns nothing, and the caller takes what is in the register, which is what the last call gave. So a function without a result that ends with a call keeps it for such a bridge (`lastResult`) |
| variables that are read before they are set | 0, always. On the console, and in the 32-bit program, they hold what earlier calls have left on the stack |
| a table on the stack that is read in a later call (`Btl_PartyAttack`) | tables with values are filled in at every call, whether anything reads them there or not |
| own stacks | wasm keeps on its stack only the variables that have an address, and the place of that stack is a variable. `Port_CallOnStack` sets it. The calls themselves stay on the machine's stack |
| `setjmp` | the machine's, called by the function itself (`after.h`), with the place of wasm's stack beside it (`jumps.c`). Only `main` uses it |
| functions of the game that the port gets in before (`before.S`) | `port/wasm/inside/before.c`, in C |
| threads (the sound, work shared out over the cores) | wasm's own: WASI's C library with pthreads. A new thread gets a copy of the instance, for its own stack and variables; the memory is the same. Waiting is `threads.c`. What is atomic in our C has to be made so again in `after.h`: `wasm2c` writes it as ordinary reads and writes, for a memory that is said not to be shared |
| files | WASI's calls, answered by `files.c` with the same numbers for open files on both sides |
| memory | `block.c`: 8 GB of addresses, of which some megabytes are used. The console's RAM is at 0, at 0x80000000 and three times more behind that, as on the console, so there is nothing to do for reads through NULL or past its end. All else is closed, and an access there is a fault with a report as ever; so no access has to be checked before |

**What must be so for a function of the port:** nothing but C. A file with assembly, or for one processor, needs an `#ifdef __wasm__` (seven files have one). Vectors: clang's own types go through wasm to SSE and to NEON.

**What is in the program that is not ours.** Of wabt (Apache 2.0) one header, `wasm-rt.h`, and what `wasm2c` writes around our code; its own C files are not used, `port/wasm/outside/` has those functions. SIMDe's headers (MIT) for the vectors. WASI's C library (mostly musl, MIT; its malloc is public domain;
parts by the WASI project under Apache 2.0 with LLVM's exception). No file of theirs is in the repository; a package has to have the licences beside it.

### Whether it is the same game

`port/tests/wasm.py` plays the same scripts in both programs and compares, at a row of moments, the video memory, the screen, the console's 2 MB, and all the sound, to the last bit. What may differ is listed at its top: the jumps, `setjmp`, pointers to
the game's stack, half of one angle, one variable of the scripts.

| | the same |
|---|---|
| x86-64: the start, both other programs of the disc, the field, 3 times as fine, 16:9 | 5 of 5 |
| x86-64: every battle of `battles.py` (at most 3000 frames of each), every entrance of every map, a walk from every save | 1419 of 1419 |
| arm64, under `qemu`: those five, the battle scenes, the Guardians, and 11 maps with their entrances | 66 of 66 |

**One battle goes another way than in the ordinary 32-bit program**, for the variables that the game reads before it sets them: in `scene_menu` the monsters run away before the second round, and the script waits for a menu that
does not come. The 32-bit program with zeroes there does the same. So it is 1107 of 1108 of `battles.py`, and the same script fails in `sixty.py`, `sound.py`, `widescreen.py` and `battlespeed.py`.

The other suites run with `PROGRAM=build/port/wasm/x86-64/wildarms`; those with a window or a desktop in an image that has a 64-bit SDL2 as well:

    docker build -t wildarms-test64 -f port/docker/Dockerfile.test64 port/docker
    WILDARMS_IMAGE=wildarms-test64 PROGRAM=build/port/wasm/x86-64/wildarms port/pk port/tests/deck.py

| suite, 2026-12-25 | the 64-bit program |
|---|---|
| `achieve.py`, `buttons.py`, `forward.py`, `mods.py`, `quickbattle.py`, `settings.py`, `start.py` | all good; `unpack_` of `start.py` left out, for it wants the original's own code |
| `deck.py`: cards, window, sleep, controllers and sound devices that come and go, focus, endings, the package | all good but `window_pace`, see below |
| `sound.py device_`, `widescreen.py desk_shape` | all good |
| `wasm.py` and the parts of `deck.py` about buttons, sleep, endings, focus, sound and cards, with the program that does all as on a Mac (`HOST=plain`) | all good |

The tests that look at the pace (`window_pace`, `slow`, `letgo`, `sleep`) want a machine that has nothing else to do: beside other builds they fail now and then for both programs. `window_pace`, which has seven
programs at once, did so in every try that day, for the battle at 60 Hz. That battle by itself: 4 to 13 pictures of 1203 at an uneven pace, 4 to 9 with the 32-bit program (the test wants less than 25). And in
eight times 22 seconds of logos and film both have 1 to 4 of 860.

**Two Guardians have another light.** Gurdijeff (rune 0) and Zephyr (rune 20) tell the light where to stand with a pointer to the place instead of the place. The console takes the pointer itself for a coordinate, and whatever comes behind it for the others. In
this program a struct is always handed over as a pointer, so the light stands where it was meant to. The colours of some models differ for that; nothing else does.

**What it costs.** Milliseconds a picture of `speed.sh` on an 8-core PC (Ryzen 7 7800X3D), usual / most; the same program differs by a tenth from run to run:

| | 32 bits, 1 x | 64 bits, 1 x | 32 bits, 3 x | 64 bits, 3 x |
|---|---|---|---|---|
| field | 0.83 / 2.0 | 0.79 / 1.8 | 1.14 / 2.8 | 1.22 / 3.2 |
| menus | 0.79 / 1.6 | 0.77 / 1.7 | 1.22 / 4.1 | 1.14 / 2.7 |
| the world from the air | 0.88 / 2.3 | 0.91 / 2.8 | 3.12 / 7.6 | 3.29 / 8.1 |
| battle | 0.64 / 1.6 | 0.59 / 1.6 | 1.96 / 5.9 | 1.92 / 5.7 |
| a Guardian | 0.79 / 2.3 | 0.74 / 1.9 | 2.80 / 9.0 | 2.78 / 8.6 |

The program has 5.5 MB (32 bits: 5.3), and is made from nothing in 40 seconds with 6 cores; the C for another processor in 16 seconds more.

### On a Mac

What differs per system is small and all of it is outside, in plain POSIX. The other ways stand beside Linux's own (`ON_LINUX` in `outside.h`), and `HOST=plain` takes them on Linux, compiled by clang, to see that they work:

| | Linux | a Mac |
|---|---|---|
| memory at two places | `memfd_create` | `shm_open`, or a file without a name |
| waiting until a time | a condition with the monotonic clock | the same by how long; on `plain` by the clock of the day |
| the clock that does not count sleep | `CLOCK_MONOTONIC` | `CLOCK_UPTIME_RAW` |
| the program itself, its files | `/proc/self/exe`, `~/.local/share/wildarms` | `_NSGetExecutablePath`, `~/Library/Application Support/Wild Arms` |
| the calls at a fault | the unwinder | the frames, from the registers of the fault: x29 on Apple's processors, rbp on Intel's |
| saving for good | `fsync` | `F_FULLFSYNC` |

Without a Mac this much of it can be tested, with room for memory with a name (Docker gives 64 MB, too little for more than two programs at once):

    WILDARMS_IMAGE=wildarms-wasm port/pk make -C port WASM=1 HOST=plain -j8
    docker run --shm-size=4g ... wildarms-test64 port/tests/mac.sh                 # as an app: its folders, its disc image, its SDL2
    docker run --shm-size=4g ... wildarms-wasm port/tests/mac_app.sh               # the scripts below, from the archive to the app, with stand-ins for Apple's commands

No memory is ever made executable, all pieces of the block are multiples of 64 KB (a Mac's pages have 16), and SDL2 runs on the first thread.

**The last step is a makefile of its own**, `port/wasm/host.mk`, that Apple's `make` of 2006 understands. It needs the generated C, `clang` and nothing else; `HOST=mac` makes one program for both kinds of Mac:

    WILDARMS_IMAGE=wildarms-mac port/pk port/package/make-mac.sh compile           # (port/docker/Dockerfile.mac) compiles it here as well, with zig
    WILDARMS_IMAGE=wildarms-package64 port/pk port/package/make-mac.sh             # build/port/wildarms-mac.tar.gz

and on the Mac, in the folder that comes out of the archive, `./make-app.sh`, or `./make-app.sh --check DISC`: it compiles, makes and signs `Holmcross.app` (without a name: `codesign --sign -`), starts the program for each processor
the Mac has, and plays two minutes without a window that have to give the same pictures and sound as here. Without Apple's command line tools it takes the program that zig has made on the PC. `port/package/README-mac.txt` is for whoever uses it.

**The app is not notarised**: on another Mac than where it was made, the player has to allow it by hand. macOS may then start it from a copy elsewhere, from where nothing beside it can be seen; so it also looks for the
disc image in `disc` in its own folder, and makes that.

## Setup

A player has a disc image and no compiler. A **download** for their system has one, our source and nothing of the game; **Setup** builds the 64-bit program out of it on their own machine, tries it out, and puts it
in a folder. No make, no shell, no Python, no network, nothing installed. Why it is done this way is in `STUDY-INSTALLER.md`. Setup has a window, for a controller, touch, a mouse and the keyboard, and does the same in a terminal.

    docker build -t wildarms-setup -f port/package/Dockerfile.setup port/package          # after wildarms-zig and wildarms-package64
    WILDARMS_IMAGE=wildarms-setup port/pk port/setup/make-setup.sh [SYSTEM...]            # linux, windows, mac, mac-intel -> build/port/setup/Holmcross-setup-SYSTEM.*

    ./holmcross-setup                                                                     # the window; on Windows "Holmcross Setup.exe", on a Mac "Holmcross Setup.app"
    ./holmcross-setup --disc="Wild Arms (USA).bin" --to=~/Games/Holmcross [--copy-disc]   # in a terminal; on Windows files\holmcross-setup.exe
    ./holmcross-setup --remove=~/Games/Holmcross [--with-disc-copy]

**What is in a download** (`make-setup.sh`): Setup itself, and beside it in `files/`, or within the app on a Mac: SDL2, a font and `letters.xz` for the window; `source.tar.xz` (1.6 MB: `src/`, `include/`, `port/`, the list of steps, the checksums of pictures, texts and licences), which is all that a new version of the
port changes, though an update is the whole download; `tools.tar.xz`: zig cut to one system, WASI's C library, SIMDe and SDL2's headers, SDL2, WABT's three programs, `wasmtool`; and `parts.txt` with the version, their sizes and checksums. `wasmtool` and
WABT's come ready made, compiled by the same zig: Setup itself has to be, so compiling them on the player's machine would save nobody any trust and be one more thing that can fail. Their source is in
`port/tools/` and at WABT's makers. `resource.res` (icon and manifest of the Windows program) too: zig would need 27 seconds to be able to make it. SDL2 is in a download twice, for the window has to be there before anything is unpacked: that
costs 1 to 1.5 MB, and the letters 1 MB. The Mac's app is signed when the download is made, by `rcodesign` and in no one's name: it has to be whole for macOS to say "not checked" and not "damaged".

**The list of steps** is written by the makefiles, never by hand. With `STEPS=FILE` `make` runs `note.sh` in place of a shell, which only notes what each recipe would run, reads and writes; `steps.py` makes the list of
that, and refuses what a machine without a shell could not do. So recipes of `port/wasm.mk` and `port/wasm/host.mk` have plain commands only, and what `sed` and `grep` did there is done by `wasmtool`. Every step (some 580)
has what it reads and writes, and waits for the steps that make what it reads, and for nothing else.

### The parts

| in `port/setup/` | |
|---|---|
| `build.h`, `build.c` | **the interface**, and the stages: check, disc, unpack, build, try out, put in place |
| `steps.c` | runs the list, several at a time |
| `unpack.c` | tar and xz, with `port/sys/unxz.c`, which the game has for mods |
| `trial.c`, `trial.play`, `pictures.txt` | the new game plays without a window; 300 checksums of pictures |
| `system.h`, `system_unix.c`, `system_windows.c` | files, programs, memory, threads: all that differs between systems |
| `main.c` | the options, and the terminal: nothing else prints |
| `window.c` | SDL2: the window, keys, mouse, touch, controllers |
| `pages.h`, `pages.c` | the pages: what is on them, and what follows from it |
| `ui.h`, `ui.c` | buttons, a list, and which of them has the focus |
| `draw.h`, `draw.c`, `letters.py` | letters and boxes into plain memory: Noto Sans by stb_truetype, and GNU Unifont for file names in other scripts |
| `find.h`, `find.c` | looks for the disc image |
| `installed.h`, `installed.c` | the game that is there already: its version, the list of its files, removing it, and where the last one went |
| `desktop.h`, `desktop_unix.c`, `desktop_windows.c` | the player's folders and drives, starting the game, Steam, the start menu |
| `rehearse.c` | the pages without a window, by a script, for the tests |
| `windows/`, `mac/` | the program's manifest and icon, the app's `Info.plist` |
| `make-setup.sh`, `note.sh`, `steps.py`, `room.txt`, `licences.sh`, `README.txt` | for us: they make the downloads |
| `PAGE.md` | the text for a page with the downloads; `make-setup.sh` fills in version, sizes and checksums |

**The interface** is `build.h`, for whoever shows it, a terminal or a window. Setup asks nothing and prints nothing by itself:

    order_t order = { .download = ..., .game = ..., .disc = ..., .copyDisc = 1 };      // the rest may be 0
    build_t *build = Build_Start( &order );         // goes on in a thread of its own
    progress_t now;
    Build_Look( build, &now );                      // whenever a picture is drawn: result, stage, done of total, what it is doing, seconds
    Build_Stop( build );                            // the button "Cancel"; the result is BUILD_STOPPED a moment later
    Build_Close( build );                           // when the result is no longer BUILD_RUNS

- `done` and `total` belong to the stage: steps of the build, pictures of the test, MB otherwise. They only go up. Of the time, building takes about four fifths.
- `message`, when it has failed, is for the player as it is: what is wrong and what to do, in several lines. `log` is the file to send: it has every step with its time and all that the programs said, and `{game}`, `{work}`, `{disc}`
  and `{download}` where the player's own folders stood.
- `Build_DiscLooksRight` says at once whether a file that was chosen can be the disc (name and size), in the same kind of words. The checksum comes with the building.
- Everything is UTF-8, with strokes as on Linux, also on Windows; `System_Words` gives the command line so.

### The window

It is an ordinary, light window with nothing of the game's, for there is nothing of the game before the disc is there. All of it is on one page: the disc image, the folder for the game, where the game reads the disc image from
afterwards, and "Build the game", or "Update", "Repair" and "Remove..." when a game is there already. Setup has filled in what it can, so with the image in a usual place that button is all there is to press. Then come the stages with a bar, and at the end "Play", "Add to Steam" (Linux) or "Add to
the start menu" (Windows), and "Show the folder".

- **The disc image** is looked for by itself (`find.c`): where an older game reads it, beside Setup, in the player's folders, on cards and drives; seven folders deep, 8 seconds, 20,000 folders at most. Only names and sizes are looked
  at. macOS asks the player before a program may look into Downloads, Desktop, Documents or a drive. So on a Mac Setup leaves those alone at first and has a button "Find it", which says that the question comes; it then
  looks in Downloads and on drives. What it does not find is chosen in the window's own list, or dropped on the window. A `.cue` leads to its `.bin`.
- **The folder for the game** is `Games/Holmcross` in the player's own folder, on a Mac `Applications/Holmcross` there. In the list the game gets a folder `Holmcross` of its own in the one that is chosen. A folder of the system is
  refused, in a terminal too, whoever runs Setup: Windows' own, `/usr`, `/etc`, a Mac's `/System` and so on, also by way of a link (`System_IsSystems`).
- **The disc image read where it lies**: Setup writes its place into `disc.txt` beside the program, on a Mac into the app. The game looks beside itself and in `disc/` first, then there (`Package_FindDisc`). When it is gone, the game says where
  it was and what to do: connect the drive, run Setup once more, or copy it to the game's folder. With `--copy-disc`, or when it lies in the game's folder already, there is no such file.
- **Controls:** the d-pad or left stick, A, B, X for "Put it here", L1 and R1; the arrows, Tab, Enter, Esc, F2, Page Up and Page Down; a finger or a mouse. The lower edge shows the buttons of what was used last. B on the first and the
  last page only goes to "Quit" or "Close", for one press too many is not to end it.
  A Steam Deck's desktop sends keys along with its buttons: what comes from both within a fifth of a second is one press.
- **It draws only when something changes**: while it looks for the image not at all, while it builds twice a second.
- **Everything is as large as the window lets it be**: a page is 960 x 600 units at least, 1.33 dots each on a Deck's screen.
- **Closing it while it builds** asks first. A building that is stopped or fails leaves an older game as it was, and the page says what to do and shows the file with the log.
- **Add to Steam** runs the `add-to-steam.sh` of the game's folder. On SteamOS that tells Steam, running or not; elsewhere it makes an entry in the application menu, which Steam lists under "Add a Non-Steam Game".
- **No window possible** (a terminal over ssh, no screen): it says how it is used. When SDL2 cannot be loaded, a box of the system's says so.

### A game that is there already

**The version** of the game stands in one place, `GAME_VERSION` in `port/sys/places.h`: the log, the Windows program's properties, the Mac's app and the downloads have it from there (`port/package/version.sh`).

Setup looks at the folder that it was told, or where the last game went, or else at the usual one. It says which version is there, and the button is **Update** for an older one and **Repair** for the same. For a newer one
it asks first (`--over-newer` in a terminal), for that one's save states and settings may be more than the older one can read. All three are the same building of the whole game. Setup never goes online, nor does it say whether there is
a newer version. While the game runs, nothing of it is replaced or removed.

**The list.** A building ends with `setup-files.txt` in the game's folder:

    version  0.1.0                  what the game is
    folder   licences               made by Setup
    file     SIZE MD5 README.txt    put there by Setup
    link     PATH                   (a Mac's app has some)
    own      disc.txt               written there by Setup or by the player's choice; one of four names, whatever is in it
    disc     Wild Arms (USA).bin    only when Setup has copied it
    end      MD5                    of all lines before this one

**Update** takes away what only the older list has, and gives files that the player had put into the older game's folders back.

**Remove** goes by this list and by nothing else:

- a file goes when it is in the list *and* still has that size and checksum. What the player has changed or added stays, and so does the folder then. The page says all of that before anything goes, with the first names;
- nothing is reached through a link: a folder of the game that has become one is not entered;
- one line that is not as Setup writes it (a path with `..`, an absolute one, a second name for a file, another disc image, a checksum at the end that does not fit) makes the whole list a damaged one, and nothing is removed. "Update" writes a
  good one. A folder without a list is no game to remove, whatever it is called, nor is one that belongs to the system;
- the program goes first and the list last, so a removal that was stopped half way can be done again;
- the entry in the application menu or the start menu goes when it starts this game. Steam's own entry is Steam's; the page says how to take it away;
- saves, save states, settings and mods stay, and the page says where they are. There is no way to delete them here. The disc image stays, too; a copy that Setup has made goes only when the player ticks that.

A game that Setup has built before it wrote lists cannot be removed so, but "Update" gives it one.

**The note** of where the last game went is `setup-game.txt` in the folder with the saves. Without a game in that place it is not used.

### What it does

- **How many at a time:** three quarters of the processors, at most 16, and not more than there is free memory for (1 GB stays free, 350 MB for each); while less than 600 MB are free no new one begins. All of them have a low
  priority, so the machine can be used meanwhile.
- **Folders:** in the game's folder come to be `setup-work` (built there; `--work` puts it elsewhere), `setup-new` and `setup-old`. All are gone at the end, except the log. A folder that has other things in it is refused before anything
  is written there. The paths of all programs are relative to `setup-work`, so only that one can have spaces and letters of any language in it.
- **An older game** is touched in the last moment only: each of its files that the new one has too goes to `setup-old`, the new one comes, and when something of that fails everything goes back. What else is in the folder stays, a
  disc image for one ("A game that is there already"). Saves and settings are elsewhere and never looked at.
- **A step that fails** is tried once more, alone, when the others have ended. Then it is over, and the message says whether the disk or the memory is full, or which step it was.
- **Stop:** Ctrl+C, or `Build_Stop`. Every program is in a group (Linux, a Mac) or a job (Windows) with all that it starts, and that is ended. When Setup itself is killed, Linux and Windows end them too; on a Mac they
  finish the file they are at. What is left then is taken away by the next Setup.
- **The test** wants the player's disc: the logos, the film and the title, then a new game and a battle, 12,800 pictures, of which 300 are compared with `pictures.txt`. That has checksums of pictures, not of the program, which is another one
  on every system. After a change of what the game shows: `port/pk port/tests/setup.py pictures`.
- **The disc** is needed for that test alone; the build reads nothing of it. Its size and MD5 are checked first. `--disc=none` leaves the test out.

### What it takes

| 2026-12-25 | the download | in all | of that the build | memory of all programs at most | disk at most |
|---|---|---|---|---|---|
| Linux, bare container, 6 processors of a Ryzen 7 7800X3D | 51 MB | 42 to 49 s | 33 s | 1.06 GB | 640 MB |
| Windows 11 on the same PC, 6 at a time, its virus scanner on | 55 MB | 66 to 84 s | 46 to 65 s | 1.65 GB | 710 MB |
| Mac, Apple's processor (M2) / Intel | 47 / 52 MB | 54 s / not run | | | |

The game itself takes 5 to 6 MB with SDL2 beside it, and the disc image if it is copied. `room.txt` asks for 900 MB while it builds. A Steam Deck has not been measured.

**The same game?** Setup's program for Linux against the 32-bit one, `wasm.py`: 5 of 5 the same. The one that Setup built on the real Windows, played there with `windows.py 64`: 19 of 19 the same as Setup's one for Linux. Against
the 64-bit one that `make` builds 16 of 19, and in the other three one or two words of memory: addresses in the program itself (`attackFrames`, which points at a local variable, and the tags of two primitives),
for zig's clang lays out the wasm in another way than wasi-sdk's.

### Tests

    port/tests/setup.sh "disc/Wild Arms (USA).bin"                                        # Linux: a bare container, no network, no program of the system's
    WILDARMS_IMAGE=wildarms-setup port/pk port/tests/setup.py contents                    # what is in the downloads

    WILDARMS_IMAGE=wildarms-test64 port/pk port/tests/setup_window.py "disc/Wild Arms (USA).bin"      # the real window, on a virtual screen
    powershell -NoProfile -ExecutionPolicy Bypass -File setup.ps1 -Download FOLDER -Disc FILE -In NEWFOLDER                   # Windows
    env -u SSH_CONNECTION -u SSH_CLIENT -u SSH_TTY open "Holmcross Setup.app"             # a Mac, over ssh

`setup.sh` builds the game where there is nothing but Setup, in a folder with a space and Chinese letters, and then everything that can go wrong: no such disc, a CUE, another size, another checksum, a folder that is closed, too long, on a disk with too little
room or that lets no program start, a damaged download, Ctrl+C, a second Setup, Setup killed, an older game, a disk that becomes full while it builds, a picture that differs, a file that does not compile; the disc image that is not where it was; and the pages by a script (`--script`, `rehearse.c`), drawn into memory. `SHOTS=FOLDER` keeps pictures of them. `setup_window.py` has a player with only a
controller, from the first page to the game that runs, one with only the keyboard and one with only a mouse. `setup_remove.py`, which `setup.sh` runs too, makes game folders of its own and some 150 lists that are damaged or
reach for somebody else's file, and compares every file before and after; it needs no disc and some seconds. `setup.ps1` does the same as `setup.sh` on
a real Windows, with a removal of its own, without what would need a disk of its own (too little room and a disk that becomes full were tried by hand with the Windows Setup in Wine).
`contents` opens every archive and looks at all 32,000 files: none has a piece of the disc (one of 32 bytes out of every sector) or lines of Sony's headers in it, and none is called like a disc image, a card, or the matching build's `asm/`.

**On a Mac** by hand: `open` hands the variables of an ssh session on to the app, and with those Setup takes itself for a program in a terminal; hence the line above. Tried on a real one (M2): the signature, the building in a
terminal, the window. **Not tried**: Apple's warning and the ways past it ("Open Anyway"), which the texts for players have from Apple's own help, because Gatekeeper is switched off on that Mac. A question of macOS for permission stays on
the screen after Setup has ended; it has to be answered there.

## The settings menu

All settings are in one menu, in five parts; before them are the list of achievements and the save states, a page each. F1 or both sticks pressed (L3 + R3) open all of it, at any moment, also over the logos, the title and the choice
of a save. On the last two a line at the bottom, "Settings" and "Save states" with a button's picture each, says that triangle does so too, and that square opens the page of the states. The game's own main menu has two icons more, above "Options": "Achievements" and "Save states", each with its page. In the game's Options window each part is a page behind the entry it belongs to; "Map" and, at the end, "Settings" are entries more.

| part, and entry | line | in `settings.txt` | default |
|---|---|---|---|
| Save states | | a page of its own, see "Save states" | |
| Screen | Screen | `screen = window` or `full` | window; full in a package |
| | Picture size | `size = fill` or `whole` | fill |
| | Aspect ratio | `aspect = 4:3`, `16:10`, `16:9` or `screen` | 4:3 |
| | Black strips | `strips = original` or `filled` | original: black above and below the picture |
| | Location zoom | `fieldzoom = 1/2`, `2/3`, `original`, `4/3`, `3/2` or `2` | original |
| | World map zoom | `worldzoom =` the same | original |
| | Resolution | `resolution = 1` to `4` | 1: as the original |
| | Smooth movement | `smooth = on` or `off` | on; does something from resolution 2 x on |
| | Dithering | `dithering = on` or `off` | on |
| | 60 fps | `sixty = off` or `on` | off: 30 pictures a second, as the original |
| | *Position* | | the original's page |
| | *Second screen* | | a page of its own, there only when there is one: on some devices with Android |
| Second screen | Second screen | `secondscreen = off` or `on` | off |
| | Battle menus | `battlemenus = ingame` or `second` | second: the port's own, for a finger, below |
| | Main menu | `mainmenu = ingame` or `second` | second: the same |
| | Extra buttons | `secondbuttons = off` or `on` | on: speed, save states, quick save, quick load and menus as buttons below |
| Sound | Volume | `volume = 0` to `10` | 10: the sound as the mixer makes it |
| | *Stereo or mono* | | the original's page |
| Controller | *Controller Config.* | | which button does what: "The buttons, and Controller Config." |
| | Button symbols | `buttons = playstation`, `ps5`, `xbox`, `deck`, `nintendo`, `keyboard` or `auto` | playstation |
| | Keyboard | `keyboard = alone` or `beside` (a controller) | alone |
| | Touch buttons, on Android only | `touch = alone` (no controller), `always` or `never` | alone |
| | Touch button size, on Android only | `touchsize = small`, `normal` or `large` | normal |
| | Touch transparency, on Android only | `touchtransparency = low`, `normal` or `high` | normal |
| Map, under "Location Map" | Minimap | `smallmap = off`, `upperright`, `upperleft`, `lowerright` or `lowerleft` | off |
| | Map style | `maplook = tiles` or `flat` | tiles: the game's own picture |
| | Minimap locations | `maprooms = seen` or `whole` | seen: only what has been seen |
| | Chests on maps | `mapchests = off`, `on` (chests) or `hidden` (and hidden items) | off |
| | Chest counter | `mapcount = off` or `on` | off |
| | Chest contents | `mapcontents = off` or `on` | off: it tells what the player does not know |
| | People on maps | `mappeople = off` or `on` | off |
| | Shops and inns | `mapshops = off`, `visited` (whom the party has seen) or `all` | off |
| | Trail on maps | `maptrail = off` or `on` | off |
| | Maps in the dark | `mapdark = off` or `on` | off: no maps in a room where a candle or a lamp lights only what is near |
| Map, under "World Map" | Better World Map | `largemap = off` or `on` | off: its button is the game's, and Select does nothing in the field, as in the original |
| | Early World Map | `earlyworldmap = off` or `on` | off: only for a party that has the Magic Map |
| | Locations on map | `worldonmap = whole` or `explored` | whole |
| | Items on world map | `mapplaces = off` or `on` | on, but there only with "Chests on maps", and while the legend is open |
| Settings | Battle transition | `battle = original` or `quick` | original |
| | Battle Speed | `battlespeed = 1`, `2`, `3` or `4`; its button in a battle changes it too | 1 |
| | Enemy HP bars | `enemyhp = off`, `analyzed` or `always` | off |
| | Party HP bars | `partyhp = off` or `on` | off |
| | Enemy weakness | `enemyweakness = off`, `analyzed` or `always` | off |
| | Idle in menus | `idleinmenus = off` or `on` | off: they stand frozen, as in the original |
| | 255 item fix | `itemfix = off` or `on` | off: the trick works |
| | Fast forward | `forward = off`, `2`, `3` or `4` | off: its button works in battles only |
| | Boot | `start = intro` or `saves` | intro |
| | *RetroAchievements* | `achievements = off` or `on`, on a page of its own with who is logged in, see "RetroAchievements" | off |
| | *Mods* | in `mods.txt`, on a page of its own, see "Mods" | a new one on |
| | All defaults | | of all parts, the achievements off too, and every mod off; press it twice |
| | Quit game | | ends the program; press it twice |

Up and down choose a line, left and right change it, cross goes to the next choice; circle, F1 or both sticks close. L1 and R1 go from part to part when all are
shown, and in the lists of achievements, save states and mods a page up or down; so do left and right in the first two. An option works at once, except the start of the game.

The other lines in italics are on the pages only, not in the whole menu: they lead to what the original has behind that entry. Closed, a page goes back to the Options window, or to its icon.

Without a line here: the buttons of the speed, of the maps and of quick save and load, which are in "Controller Config.": `speedbutton`,
`mapbutton`, `quicksavebutton` and `quickloadbutton`, and each once more with a `2` behind it, with the words of the options above. And, once the player has changed one of
the game's own there, `ownbuttons = on` with `menubutton`, `toolsbutton`, `acceptbutton`, `cancelbutton`, `rolebutton` and `dashbutton`, and each with a `2`. "All defaults" gives the first buttons back.

**Quit game** ends the program as the window's close box does (`Port_Exit`): the settings are written, the sound ends, exit code 0. No save can be on its way to
a card then, for the menu does not open while one is. In the full screen, and on a Steam Deck, it is the way out.

**"Settings" and "Save states" on the title and where a save is chosen** (`port/sys/startline.c`; `port/game/startscreens.c` says when). Triangle opens the menu, there without its line "Save states"; square opens that page at once
(user, 2026-12-26), and leaving it leads back to the screen. They are the player's buttons for "Menu" and "Tools". Should one of them be START or L2 there, with which the title does something, another one that is free takes its place, and the line shows that. Both buttons are free on both screens. The choice of a save
knows yes, no and the directions only. The title knows Start, and the way to the console's start with all six; every other button but Start is in its
secret sequence of 24, but neither is the first of them: once a sequence has been begun the buttons are the game's, and it works as ever. In the main menu (user, 2026-12-26) square
opens the save states from any icon, beside the icon that does it too, and its line stands below the icons; not while a window or the line of help is open. The line is put over the picture on its way
to the screen, as fast forward's sign is. It is gone while cards are read or a save loads, and is not on the game's own screens for saving, for loading from Options, and for the memory card.

**The file** is `settings.txt` beside the memory cards (`port/sys/settings.c`). The command line wins over it, and it wins over the
defaults. Only lines of options that changed are written; comments and what this version does not know stay. A wrong
value or an unknown line gives a line in the log and nothing else. It is written as the cards are: beside it, to the disk, then
the name. A file that is damaged (no text, or too long) counts for nothing and is kept as `settings.txt.old` when a new one is written.

**A new option** takes two things: a variable with its default, wherever the option does its work, and an entry in the table
`settings[]` of `port/sys/settings.c`:

    { .page = PAGE_SCREEN, .name = "size", .label = "Picture size", .value = &windowWhole, .choices = sizes,
      .help = { "Fully stretched or integer scale. F10", "toggles as well." } },

- `.page` is the part it is in; the table is in the menu's order, part by part. Without one it has no line and is only in the file.
- `.choices` is a list in the order of the variable's values 0, 1, ...: the word in the file, the text on the screen (17 letters
  at most), the command line's option. Or a number: `.most = 10, .option = "--volume="`.
- `.label` has room for 18 letters, each line of `.help` for 38; the game's letters have no semicolon.
- `.heading` is a line over it, for it and those after it on the same page ("Location Map"). Among all options such headings stand in the place of the page's.
- `.apply` is called after a change, for what does not look at its variable all the time. It runs on the game's thread, in the menu.
- When it only works from the next start, the help line has to say so ("Boot").

The screen, the file, the command line and "All defaults" follow. With more than eight lines the menu scrolls. Then add the option to the
text of `--help` (`port/sys/main.c`) and to `DEFAULTS` and `OTHER` in `port/tests/settings.py`, which then tests its line in the file.

**How it stops the game** (`port/sys/setmenu.c`). The menu runs inside `VSync`, where the game waits anyway: it shows
pictures of its own and leaves the 2 MB of memory and the video memory alone. The clock, the disc's sound and the frame count stand
still; the sequences and effects play on. The buttons held when it closes count for the game only after they were let go. It does not
open over a film, while a card is read or written, or when the game does not reach `VSync` within half a second. So a run with the menu opening
at any moment ends with the same memory as one without; only the three lists of which voice sounds for which effect can differ, because the music went on.

**What it is drawn with.** Letters, frame and cursor come from the game's own pictures on the disc, and the frame from the
video memory once the game has it there: a window that the player has drawn in the game's editor is the menu's as well.

**The Options window** (`port/game/option.c`). Nothing in the game's source is changed for it: the linker leads the calls of the window's opening, update and drawing there (`WRAPPED` in
`port/Makefile`), which are written again for eleven lines instead of nine; a line of help there has room for 30 letters. Everything else knows the entries by the original's numbers, so what the window hands on is
translated. Page and window are not open at the same time: the menu holds the game, closes, and says which of the original's pages was chosen (`SetMenu_TakeOriginal`).

**The icons of the main menu** (`port/game/mainmenu.c`). The same way: the game's function goes on doing all it did for its six, and does not know of ours. While the cursor is on one of those, the
game's own number stands on "Options", and the light, the growing, the sounds and the line of help are done as the game does them. So everything that counts icons (the windows, the battle's rings) is as it was, and a state
goes from a port without these icons to one with them and back. Eight just fit above the line of help, at the original's distance; "Options" moves down for them while it is drawn. The pictures
are the game's: the pocket watch from the tools as it is, and the goblet from its lists on the ground of a tool's icon. In a wider picture they go to its right edge with the others.

## How the data and the overlays work

**Data.** 2 MB at 0x80000000 is the console's RAM. The program loader reads `WILDARMS.EXE` into it, as the BIOS did, so
all tables, texts and variables are where retail has them. `port/tools/modtool.c` takes the names of each
module from `port/names.txt` and makes every global in the compiled C an absolute address. So nothing is converted,
commons shared with the libraries need no care, pointers inside the data are right, and loading an overlay again
resets its data. String literals and the few `static`s that have no symbol are native.

**Functions.** The same tool lists for each function its file on the disc, its offset, its size and its native version
(`main_...`, `cdef05_...`, `cdstg016_...`). When `port/sys/disc.c` hands over a sector, `port/sys/modules.c` writes 7 bytes
over the entry of each MIPS function in it: `mov eax, native; jmp eax`. The jump holds no relative address, so it still
works after the game copies the code to another place. That one trick covers every call through a PlayStation address:
`func_8017xxxx` in a battle overlay, `Exec` of a map program, the tables of functions in the data, the interface
between main and a map program, and the scripts' opcode 24. The entry of a program's start-up code jumps to its `main`.
A function without a native version gets an illegal instruction; the crash handler names it.

**Library functions** are called `psx_<name>` in the program, so that `open`, `read` or `rename` of the BIOS cannot be
mistaken for the host's.

What follows from this:
- A data table changed in `src/` under `#ifdef PORT` does nothing: the disc's bytes count. Change it at run time.
- A native `&function` and the same function's address in the data are different numbers. Nothing in the source compares
  them today (searched with a pattern, not proven).
- A native `static` does not come back by itself when a program starts again: see "How one program follows another".

**Callbacks and time.** The console's interrupts come from inside library calls, on the game's thread. A CD read hands
over all its sectors at once, inside `CdControlF`. That settles the loops that wait on a variable without calling the
library: `Cd_Wait( 1 )` in `cd_file.c`, and the ones on `Cd_SectorsLeft` in `sys_res.c` (`Fld_Resume`) and `sys_main.c`
(`Fld_StepMapChange`). No loop on the frame counter without `VSync` was found, but not every loop was read.

**What the console tolerates and a PC does not:**
- Reads and writes through NULL. `port/sys/lowmem.c` gives them the console's memory, which also begins at address 0,
  and names each place once in the log. It covers the first 2 MB; any other wild address still stops the program. Those
  found in step 1 are guarded under `#ifdef PORT`.
- Reads just past the 2 MB. On the console the same memory stands there again, up to 0x80800000, and so it does here (`lowmem.c`,
  `port/wasm/outside/block.c`). The game does read there: a battle's animation can go on after the file with its numbers has been
  replaced, as after a Guardian (`Btl_StepQuadAnim`); what it then draws is what the console draws. Test: `port/tests/mirror.py`.
- Functions that end without `return` while the caller uses the result. `Sys_ReadPads`, `Btl_Frame` and
  `Fld_ReadTileAhead` return retail's value under `PORT`. In the battles no caller uses such a result: that of
  `Btl_PickAutoCmd` goes through `Btl_AutoCmd` to `Btl_StatePartyAct`, which drops it.
- Values that were never set. Every warning of GCC about them in main and the battle overlays was read (step 4). Three
  places are guarded under `#ifdef PORT`: `Btl_RunStateSpell` (`group`), `Btl_SkillDontForgetMe` (a wild pointer; no monster
  has the skill) and `Btl_EffectLuckyShot` (`rot.vz`). `Btl_EffectRevive`, `Btl_EffectEmLaser` and `Btl_RunValkyrieSpell`
  never count further than their arrays with the numbers they are started with. Those of `Fld_MoveLeader` do no
  harm: `hit` only decides something for the four straight directions, which set it, and `moveTarget` gets a target only from script commands, which never run between the two places that use
  `dx` and `dz`.
- Places outside an array. A build whose arrays check themselves (`-fsanitize=bounds,shift,integer-divide-by-zero` on main and
  the battle overlays) ran nearly all battle tests: every hit is an index -1 or one too far whose address is worked out but not
  used, or that reads the same bytes of the disc's tables as the console does.
- Calls into an overlay that is not there. `Btl_ItemCmdSheriffWhop` calls a function of cdef06, which the item does not load;
  the console is lost there unless another item was used just before. Under `PORT` it calls nothing (that function is empty).
- Division by zero stops the program.
- GCC for x86 evaluates arguments from right to left. All calls in the source with two arguments that call or change
  something were listed (50, step 3): the only two where both change something are `Btl_SwapShorts( &ids[rand() % n],
  &ids[rand() % n] )` in `btl_ai.c`, and a swap is the same both ways. `-Wsequence-point` finds nothing.

## How one program follows another

    SCUS_946.08 --> OPENING.EXE --> WILDARMS.EXE
      the logos      film, title       the game

| from | to | when |
|---|---|---|
| the logos | the opening | they are over; with Start held: straight into the game |
| the film | the title (the same program) | it is over, or Start |
| the title | the game | Start: the first press completes PUSH START BUTTON, the second goes on |
| the title | the demonstration, in the game's program | its music is over, after a minute and a half |
| the demonstration | the title, and after its music the film again | the scene is over, or Start |
| the game | the title | Start, Select, L1, L2, R1 and R2 for half a second, not in the menus of the memory card |
| the game | the ending film, then the title | the last script (`Fld_ScrEnding`) |
| the logos, the title | the logos | the same six buttons: there they start the console again |

`port/sys/program.c` loads and starts them. A program never returns: the BIOS call that starts the next one jumps off its stack.
On the console it finds new variables, because its file is loaded over the old ones and its start-up code clears the rest. Here
there are three kinds:

| variables | what makes them new |
|---|---|
| the console's memory (every global with a symbol) | the file is loaded again; `ClearVariables` does what the start-up code did |
| native variables of the game's C: the `static`s without a symbol, in `btl_camera`, `btl_uppereffect`, `fld_anim`, `fld_encounter`, `menu_screen`, and all of `port/game/` | `RenewVariables` |
| native variables of the libraries, all of `port/psyq/`: callbacks, events, pads, banks, voices, sequences, the drawing state, the film | `RenewVariables` |
| what stands for the hardware and the player's machine, `port/sys/`: video memory, the sound chip, the drive, the clocks, the cards, buttons, the window, the log, the scripted player | nothing: they go on, as on the console. The new program's `ResetCallback`, `CdInit`, `SsInit` and `ResetGraph` bring the chips to a known state; the sound's tick is taken away before |

The second and third kind need no list to keep up: the Makefile puts every variable of those folders in two sections,
`program_data` and `program_bss`, `RenewVariables` puts back what they held before the first program and clears what `Program_Memory` gave, and linking fails when a
variable lies elsewhere. Files that several programs share (`cd_file.c`, `snd_driver.c`, ...) are compiled once for each,
so they share no variables.

The console needs seconds to read a program. Here the next one would find the buttons that asked for it still held, and the six
that lead to the title start the console again there: so the screen stays black until they are free, at most as long as the
console would take.

## How the picture gets on the screen

**Drawing.** `DrawOTag` walks the game's list and draws every primitive into the 1024 x 512 video memory
(`port/psyq/raster.c`, the rules are at its top). A command it does not know is named in a message.

**Over the cores** (`port/sys/laid.c`, `rows.c`). While the list is walked, what goes into one of the game's two pictures is only worked out (corners, colours, texture, what of it
is seen) and laid down. At the end of the list all of it is drawn in bands of 16 rows, each band by whatever thread is free, in every band all shapes in their order. So every dot is
what it is when they are drawn one after another, and all are there before `DrawOTag` returns. This goes for the console's picture, the wider one, the finer one and the one between two of a
battle's, at every resolution. Earlier than that, everything that waits is drawn:

- before a shape takes its texture from a picture, if something still waits there (the wipes, the backgrounds of menus);
- before something is loaded, moved or filled, and before a shape is drawn into the textures: what waits may still need them as they are;
- before anybody else reads video memory: the window, the game, a test, a save state.

A shape whose colours lie within the pictures, or that reads what it draws over itself, is drawn at once. So are textures and screens of 640 x 480. What is together less than some 40000 dots
one core draws by itself, for waking the others takes time too. They sleep when there is nothing to do. As many as there are cores are used, but one for the window and the sound, and at most four.

**The window** (`port/sys/window.c`) has the first thread and the game a second one. At each `PutDispEnv` the game hands
over a picture and goes on, by its own clock of 59.94 frames a second; the window shows the pictures in order at the pace
of its screen and skips the oldest when it falls behind. So the game's speed does not depend on the screen's. SDL2 is
loaded when a window opens; without one it is not needed. Before each picture the window takes all buttons that wait: at a
screen slower than the game they would queue up otherwise. When it loses the keyboard it lets go of all buttons.

The picture is 4:3 (or wider, see "A wider picture"), enlarged by whole numbers with sharp edges and then made to fit smoothly, so all dots look equally wide.
It fills the height of 800, 1080 and 2160 lines. The game has 59.94 pictures a second, in a battle half as many (but see "Battles at 60 pictures a second").
Measured with a simulated screen, 35 seconds in the field:

| screen | pictures at an uneven pace | left out |
|---|---|---|
| 59.9, 60, 60.1 Hz | 2 to 10 of 2100 | 0 or 1 |
| 40 Hz | | a third |
| 90 Hz | all: they stay one and two turns of the screen by turns | 0 |

A battle at 60 Hz: 9 to 14 of 1200, none left out, and none at 40 Hz either.

At normal speed the program needs 5 to 8 hundredths of a processor core, not counting the enlarging by the graphics card.

**Comparing with the original.** `port/tools/compare.py lists` compares the primitives in two memory dumps of the same
scene. That tests the game and the geometry functions without any drawing. `compare.py pictures` counts dots. The
recomp, which was the reference, rounds texture places down and does not dither, so its pictures of slanted or shaded
faces differ in the last step.

## A higher resolution

The option "Resolution" draws polygons with 2, 3 or 4 times as many dots across and down. Without it nothing changes, to the dot.

**The way.** `raster.c` goes on drawing everything into the console's video memory. With the option on it draws the same primitive a
second time, into a finer picture beside it, and the window shows that one. The reasons, against drawing with the graphics card:

- The game reads its video memory back (the wipe into a battle, the backgrounds of menus) and the port's tests compare it. That memory
  is now the same at every resolution, because it is made the same way. A graphics card would have to be asked for it, or draw as well.
- The console's rules (the four ways to blend, mask bits, dithering, colour tables that change between two primitives, copies within
  the picture it is drawing) are a few lines here, and a list of special cases on a card.
- Every test runs without a graphics card, and the picture does not depend on which one a machine has.
- It turned out to be quick enough, also for a Steam Deck ("What it costs", below).

**What gets sharper:** in battles the models, the ground, shadows, rings, rays, and sprites that turn or are enlarged; the view of the
world from the air; and slanted lines. Textures that lie slanted or far away show more of their dots. **What does not:** pictures made
of dots. Maps, the world map on foot, people, letters, windows, icons and the title are drawn dot for dot and stay blocks of 2 x 2 to
4 x 4 on exactly the same places; no filter goes over them. Films and the screens of 640 x 480 are shown as they are: they already
have the dots.

**How it works**

- `port/sys/fine.c` holds the finer picture, in tiles of 16 x 16 dots. A tile that was only loaded (a texture, a film) is not kept twice: it stands
  for the console's dots. It becomes fine when something is drawn there that has more to show than those.
- Tiles, sprites, letters and one-coloured rectangles are drawn once, by the console's rules, and each of their dots becomes a block. So they fit
  together as on the console: no seams, no doubled lines, at any factor. Where nothing finer has been drawn yet these blocks are what the tile
  stands for already, and nothing has to be done. The field is drawn first and people and things over it, so most of a picture of the field costs no
  more than at 1 x.
- All of it is shared out over the cores ("How the picture gets on the screen"), and so is bringing the finer picture into the window's colours (`port/sys/rows.c`).
- `port/psyq/finer.c` draws the rest. A dot belongs to a polygon when its middle lies inside, and takes the texel its middle lies on. (The
  console looks at a corner of the dot and rounds; with more dots that would show a line of texels from beside the texture around
  everything.) Polygons that share corners share the edge without a gap and without a dot drawn twice.
- Copies within the picture stay sharp: `MoveImage`, and polygons whose texture is a picture that was drawn (the wipe into a battle) take the
  finer dots. What the game itself calculates or loads comes in the console's dots.
- **Smooth movement.** The console puts corners on whole dots, so models tremble when they move slowly. The geometry unit knows the fraction;
  `port/psyq/corners.c` keeps it beside the game's memory, by the address where the corner was stored, and it is used if exactly that corner
  still stands there when it is drawn. The game never sees it. Flat pictures ignore it, or their dots would no longer lie on whole
  blocks. It is an option of its own because it changes how things move, not only how sharp they are.

**Changing it** takes effect with the next picture, at any moment, also over a battle. The finer picture takes 4, 9 or 16 MB of
memory, the fractions of the corners 8 MB.

**A machine that is too slow.** The game never slows down for it: when five of sixteen pictures are late and drawing is the larger part of the
time, the resolution goes one step down until there is room again for at least ten seconds (twice as long each time that fails). The log says
`drawing takes too long` and `resolution: 3 x`; the setting stays as it was.

**What it costs.** Milliseconds a frame, the game and the drawing together: usual / the slowest one. A frame of the field has 16.7, one of
a battle 33.3, because battles run at 30 frames a second.

| | | 1 x | 2 x | 3 x | 4 x |
|---|---|---|---|---|---|
| Steam Deck (OLED) | field | 2.1 / 3.7 | 3.7 / 7.7 | 4.9 / 9.2 | 6.2 / 11.4 |
| | menus | 2.0 / 3.4 | 3.6 / 6.5 | 4.7 / 8.2 | 5.8 / 10.6 |
| | over the world | 1.6 / 3.6 | 3.9 / 8.5 | 6.0 / 12.8 | 8.5 / 18.5 |
| | battle | 1.3 / 2.4 | 3.0 / 5.9 | 4.6 / 10.5 | 6.5 / 15.8 |
| | a Guardian | 1.5 / 3.4 | 3.9 / 8.8 | 6.2 / 17.4 | 8.9 / 26.4 |
| Ryzen 7 7800X3D | field | 1.1 / 2.3 | 1.7 / 3.2 | 2.0 / 3.9 | 2.3 / 4.7 |
| | menus | 1.1 / 2.0 | 1.6 / 3.6 | 2.0 / 4.1 | 2.3 / 6.4 |
| | over the world | 0.8 / 2.5 | 2.0 / 5.8 | 2.9 / 5.6 | 4.0 / 7.1 |
| | battle | 0.6 / 1.2 | 1.4 / 2.7 | 2.0 / 4.6 | 2.8 / 7.6 |
| | a Guardian | 0.8 / 1.8 | 1.8 / 4.3 | 2.7 / 6.8 | 3.9 / 9.6 |

That is as fast as it goes. At the game's own pace a processor saves power and takes longer. On the same Deck, full screen (3440 x 1440)
with the sound on: a battle at 3 x 7.8 / 17.0, a Guardian at 4 x 9.8 / 28.5, over the world at 4 x 8.3 / 18.1. No picture was left out in
any of these, at most 12 in a thousand came at an uneven pace (5 at 1 x), and the resolution never went down by
itself. **So a Deck can play at 4 x, and at 3 x it has room to spare.** On its own screen (800 lines) 4 x hardly shows more than 3 x and
costs 1.2 to 1.4 times as much, so 3 x is the one to begin with there. How long the battery lasts has not been measured. In processor time a
second, on the Ryzen: the field 65, 105, 153 and 219 ms, a battle 68, 123, 170 and 237 ms at 1 x to 4 x.

These numbers are from before 2026-12-24 and leave out bringing the picture into the window's colours, which is done only with a window. With a
wider picture, filled strips and the small map that was too much for a Deck: when the party dashed at 3 x and 4 x pictures came late. Since then the
field's tiles are left as they are (above), rows of plain texels have a short way of their own (`Copy` in `raster.c`) and the colours are done on several
cores. A dash through a town, all of that on, 16:10, the whole of the game's thread on the Ryzen, usual / one in a hundred is slower: 3.9 / 4.6 ms before and
1.9 / 2.6 after at 3 x, 2.3 / 3.5 at 4 x and 1.5 / 1.9 at 1 x. The pictures are the same to the dot.

**Since then the game's own list is shared out over the cores as well** ("How the picture gets on the screen"), at every resolution. The same scenes on the Ryzen, held to so many of its cores, at 16:10
with the strips filled, usual milliseconds a frame, before / now:

| | cores | field | battle | a Guardian | over the world |
|---|---|---|---|---|---|
| 1 x | 1 | 1.9 / 2.0 | 1.5 / 1.6 | 1.9 / 2.1 | 2.0 / 2.2 |
| | 2 | 2.0 / 2.3 | 1.6 / 1.8 | 1.9 / 2.2 | 2.0 / 2.4 |
| | 4 | 2.7 / 1.1 | 1.8 / 0.9 | 2.1 / 1.1 | 2.3 / 1.3 |
| | 6 | 2.4 / 1.0 | 2.2 / 0.8 | 2.7 / 1.0 | 2.3 / 1.0 |
| 3 x | 1 | 2.4 / 2.3 | 3.0 / 3.5 | 4.2 / 4.3 | 4.7 / 5.3 |
| | 2 | 2.7 / 3.5 | 3.5 / 3.5 | 5.1 / 5.4 | 5.7 / 6.4 |
| | 4 | 2.8 / 1.6 | 3.6 / 1.6 | 4.8 / 2.3 | 5.7 / 2.1 |
| | 6 | 2.6 / 1.1 | 3.5 / 1.3 | 4.8 / 1.7 | 5.3 / 1.8 |

One or two cores have nobody to share with, and laying the shapes down first costs them about a tenth. Before, four cores and more shared only the finer picture of the one between two, and the window's colours.

`port/tests/speed.sh` measures this, on any machine; its top says how to take it along.

**On the screen** the finer picture goes the same way as the console's: enlarged by a whole number, then smoothly to size.
At 1280 x 800 the picture is 1067 x 800: letters and maps look the same at every factor, 3 x is enlarged a little and 4 x made a little
smaller. With whole numbers only the picture is 960 x 720, and 3 x fits it dot for dot.

**What to know**

- Slanted edges lie up to half a dot of the console's further left and up than at 1 x. The console asks for the corner of a dot, so there they lie half a
  dot too far right and down on the average; upright edges and corners are in the same places.
- A very thin part of a model can leave a few loose dots: the game itself leaves out polygons that look flat when their corners are put
  on whole dots, at every resolution.
- Shadows that are seen from low above the ground keep their corners on whole dots, or slits would show between their parts. Their
  edges therefore go by whole dots of the console, also with smooth movement.
- **The game reads variables it has never set.** Some effects of battles say "play so often" without saying how often
  (`src/main/`'s `btlSpawn_t`, the flag 4 without its `arg`), and take what earlier calls left on the stack. On the console that is always the same; here it
  also depended on what the port's own functions left there, so a finer picture, or a picture written by a test, could change how long
  sparks fly. What the port does by itself (drawing, the vertical blank with its times and files, writing pictures) now has a stack of its own
  (`Port_Apart` in `port/sys/program.c`), and all 1108 battles of `battles.py` go the same at 1 x and at 4 x, frame for frame. Against the port
  before this, 11 of 1195 pictures of battles differ at 1 x, by a few sprites of an effect. That is this fault and not the drawing:
  the old program differs from itself there when it is only put at another address, and with the unused stack filled with zeros
  in both, one of them is left. The new program gives the same 1195 pictures each time.
  So none of our addresses may be another one in each run: large buffers lie at a fixed place too (`Program_Memory`), and the game's stack
  lies at 8 MB in every version of the program, for Linux and for Windows (`port/layout.ld`). What the two compilers leave on it still differs: of 23
  spells tried, 18 and 26 have some sprites more or fewer on Windows (2026-12-24). With every unset variable of the game's C set to nothing
  (`-ftrivial-auto-var-init=zero`, tried in both and not kept) those two are the same as well, so that is this fault and nothing of Windows. One of the pictures came in two
  versions from run to run, `high_16`. The system looked up a function of the C library when it was first called, on the game's stack, and left addresses there that are others in
  each run; now that is done at the start (`-z now` in the Makefile, 2026-12-25), and 48 runs of it were the same.

## A wider picture

`--aspect=16:10`, `16:9` or `screen`, the line "Aspect ratio" of the settings menu; 4:3 without it. A wider picture shows more at the
sides: 384 dots across for 16:10, 426 for 16:9, at most 576 (21:9) with "as the screen". Nothing is stretched, and the height
stays what it is. It works at every resolution.

**What the game draws beyond its 320 dots**, from pictures and from `src/main`:

| part | what the game does | what lies there | what the port does |
|---|---|---|---|
| battles | gives every polygon near the picture to the drawing chip, which cuts at the edge; ground, sky and models reach much further | nearly always enough for 21:9 | cuts later; nothing else |
| rooms and towns | 21 columns of tiles and one to spare, the figures whose place is in view (`BODYF_IN_VIEW`), effects of the map near them | the rest of the room, if it is wider than the picture; see below | the game's own functions draw two strips more, from a camera further to the side |
| the world map | the same, on a map that goes round at 4096 dots | always more land | the same; the figures from the camera itself |
| flight | a list of the tiles its view holds, bands of light and sky as wide as the picture | more land and sky | an own list of the tiles, bands moved on |
| windows, texts, menus | on the screen, 320 dots wide | nothing | in the middle, but the windows that stand at a side go to that side (see below); behind them the field stays wide |
| fades, flashes, bars | one rectangle over the whole width | nothing | the rectangle becomes as wide as the picture |
| the wipe into a battle | copies the finished picture and breaks it into tiles | the sides of the field | the wide picture broken into tiles, three times beside each other |
| logos, films, title, saving | pictures of 320 or 640 dots | nothing | in the middle, black beside them |

**How wide the rooms are.** A map holds many rooms beside each other, and the camera stops at the edge of one. Of about 1100 rooms
in the 127 maps 579 are exactly as wide as the original picture (20 tiles): there is nothing beside them but another room or
nothing, and they get black sides in any shape. 54 have 24 tiles, enough for 16:10; about 470 have 28 or more and fill 16:9; about
290 have 36 or more and fill 21:9. So the outdoors, the towns, the halls and all battles become wide, and small rooms do not.
A room between two widths stands in the middle with narrow black sides. A room of 20 tiles keeps its black sides also when the view comes
nearer on the way out.

**At the edge of a room** the wide camera stops where its own edge meets the room's, so there the game's own picture lies further to one side:
the leader walks to the edge of the picture as in the original, only further from the middle.

### How it works

- **The console's picture stays.** Everything is drawn into video memory as without the option. The wide picture is a second one,
  in rows below the console's that only the port knows (`port/sys/stage.c`), and every primitive is drawn there once more
  (`port/psyq/wide.c`). The game reads only the first, so it cannot notice. The window shows the second.
- **The strips beside the field** come from the game's functions (`port/game/sides.c`). Between a frame's work and its drawing
  the port keeps the game's variables, the scratch pad, the geometry unit and the random numbers, moves the camera 256 dots to the side,
  calls the drawing functions, copies the list, and puts everything back; the same to the other side. Sounds are silent meanwhile, and so is the
  log. `src/` is unchanged: the linker leads a few calls (`WRAPPED` in `port/Makefile`) through `port/sys/before.S`, which
  gives this work a stack of its own, for some functions of the game read what earlier calls left on theirs.
- **Figures the game has never drawn** (`Sides_FirstPicture`): their animation stands before its first picture, and with a menu open the
  game holds animations there. The strips would draw picture number -1, garbage that overwrote memory: a crash in 9 of the 245 entrances
  when the menu opened (2026-12-24, the first one in Memory Temple). They get their first picture now; the check is `widescreen.py menu`.
- **256 dots**, because most mists that hang before the screen repeat after 256: they go on without a seam.
- **The effects of the maps' own programs** (`src/cdstg*`: clouds, water, light, frames) are as wide as the console's picture, and only the
  program knows whether one lies on the ground or on the screen. The program runs for each strip with everything moved, and what does not
  repeat after 256 dots is moved, stretched or turned over by a table in `port/game/backdrops.c`, by the addresses of their primitives.
  Single things that a program moves about (clouds and birds over the world, snowflakes, leaves, bats, sparks) are the same ones at the sides:
  the strip draws those whose place is there, so one that crosses the old edge does it whole. The others were looked at too, each in the widest room of its map, and need nothing. A few do not run outside
  their scene and have not been seen wide: `TiledScroll` of map 89, `RushBand` and `RushPoints` of 76, some of 19.
  One is no backdrop but a cover: in the funeral of map 77 black comes in from the left, up to half of the picture, for the names on it. It begins at the wide picture's edge
  and ends where the original's does (`Cover` in `wide.c`; `widescreen.py cover`).
- Views that are turned, nearer or in the air keep the camera, and only the tiles are fetched from further on. How far depends on how near the view is:
  the strip begins at or within the old edge (else there is a black bar while a place on the world is entered).
  When the view moves away instead, as at an inn when the night falls, the game's tiles end within its picture, and the strips begin there.
- **A window of the field** (`viewClip`). In a dark room the game shows a small square round the leader, and here it is the same square. After a night at
  an inn it grows until all is seen: up to 160 dots it is the game's, then it grows faster, so that it reaches the edges of the wide picture when the
  game's reaches 320 (`WindowOf` in `sides.c`; `widescreen.py inn`).
- Figures are drawn wherever their place is in the wide picture, but **what moves and what waits is decided by the game's own 320 dots**. A person
  whom the original leaves standing because nobody can see them stands still at the side until they come near the
  middle. Anything else would change random numbers, meetings and scripts.

**The game's windows** (`port/game/windows.c`). A window that stands at a side of the original picture stands as far from the edge of the wider one:

| | to the left | to the right | in the middle, as before |
|---|---|---|---|
| in a battle | the monsters, the status of whose turn it is, the equipment | the party | the ring, messages, items, skills, Force, formation, Auto Battle, the list of equipment |
| the main menu | the party, and Equip and Auto Battle, which open against its right side | the eight icons | items, skills, status, options, Tools, the lists |

Text boxes, shops, the results and all whole screens stay in the middle. There is no setting: it goes with the shape of the picture, and at 4:3 nothing moves.
The game's own places do not change, so all that goes by them (the cursor, the numbers, which window lies over which) is as it was. Only on the wide picture
what a window consists of is drawn some columns further on. To know that, `before.S` notes in the game's drawing list where one window ends and the next begins.
The mark over a figure that is being chosen belongs to that figure, and is now drawn too when it stands beside the old picture. The edge is that of what is
shown: in a room with black sides the windows stay within the room. `--windows-in-middle` leaves them all where they were, for the tests.

### What to know

- At 21:9 a cloud over the world appears or goes within the picture, in the outermost 30 to 60 dots: the game lets them go round at 256 dots
  from the middle. Birds over the world it takes away at 176 dots, up to 16 within the edge at 16:10.
- On foot on the world the game shows figures only within 192 dots of the leader. When a script moves the view away from the leader (the pan after
  Berry Cave) the sides keep to that, so a figure is there wholly or not at all. One very large figure of the first world is still cut
  at the old edge for about 20 dots of its way.
- The space scene of map 76 is a picture of 320 x 144 dots with black all round, and stays that.
- In a battle seen from high above, at 21:9, the edge of the ground can show for a moment; at the start a unit that waits for its
  entrance can stand at the side already, and in a hall a wall can end within the picture.
- **What it costs**, in milliseconds a frame on the Ryzen, usual (as in the table of "A higher resolution"; the most is two to three times that):

  | | 4:3, 1 x | 16:10, 1 x | 16:9, 1 x | 21:9, 1 x | 4:3, 3 x | 16:10, 3 x | 16:9, 3 x | 21:9, 3 x | 16:9, 4 x | 21:9, 4 x |
  |---|---|---|---|---|---|---|---|---|---|---|
  | field | 1.1 | 2.5 | 2.6 | 2.9 | 2.0 | 3.5 | 3.7 | 4.2 | 4.0 | 4.6 |
  | over the world | 0.8 | 1.9 | 1.9 | 2.2 | 2.9 | 4.6 | 4.7 | 5.7 | 6.2 | 7.6 |
  | battle | 0.6 | 1.5 | 1.5 | 1.7 | 2.0 | 3.2 | 3.2 | 3.8 | 4.2 | 5.1 |
  | a Guardian | 0.8 | 1.6 | 1.7 | 1.9 | 2.7 | 3.9 | 4.1 | 4.9 | 5.6 | 6.7 |

  A Deck takes two to three times as long at 4:3; there it has not been measured with a wider picture.
- The empty space around some rooms is not quite black but has a colour (nearly always 8 of 255); the sides are black.
- **What is drawn from a copy keeps the fractions of its corners** (`Corner_Keep`, `corners.c`): the strips at the sides, and a primitive that is made longer for the rows above and below.
  Without them the horizon had another tint beside the old edge from 2 x on, and with the strips above and below a thin line stood in the sky of a flight at 3 x and 4 x, where one band of light had
  lost its fraction and the next one had not (`widescreen.py flight`).
- In the plane the clouds go round at 352 dots from the middle and not at 256, for it sees farther (`endInPlane` in `backdrops.c`).

## The black strips above and below

The game draws the rows 8 to 231 of its 240 and leaves the others black (`Gfx_UpdateDrawArea`); televisions hid them. With "Black strips: Filled" (`--fill-strips`) the
picture is drawn from the first row to the last, at every shape and resolution. Nothing becomes larger and nothing moves on the screen, so there is no jump
between the field, the way into a battle, the battle, its results and a menu.

| part | what lies there | what the port does |
|---|---|---|
| battles | ground, sky and models go on: seen in all 66 backdrops, during actions, Guardians and the results | cuts later |
| ground right before a low camera | nothing: the console leaves such a face out, as a corner of it lies beside or behind the camera. A black edge, there also above row 232 | what is left of the face within the picture is drawn, up to its neighbours (`port/game/ground.c`) |
| rooms, towns, the world | the room goes on: none is less than 240 dots high | rows of tiles more (`port/game/strips.c`), from the game's own layers |
| figures | on in the list, only cut | cuts later |
| effects of the maps' programs | most cover rows 0 to 240 already | what ends at row 8 or 232 is drawn on to the edge |
| fades, flashes, the bar behind a message | end at row 8 or 232 | go on to the edge |
| the ways into a battle | tiles of the finished picture | one row of tiles more; the quick one fades the whole picture |
| windows, texts | stand further in | nothing: they keep their places |
| shops, the Guild, reloading | windows over the field | as the field |
| logos, films, title, saving, a name being entered | nothing: pictures of a fixed size | as they were |

**At the upper or lower end of a room** the console's picture ends with the room at row 8 or 232, and beyond it lies another room, or nothing. There the field, not the
windows, is drawn up to 8 rows further up or down (`RiseFor` in `sides.c`), as it is shifted to a side at a room's left or right end. The leader then
stands up to 8 rows off his place in the original.

- **The console's picture stays**, as with a wider one: the strips exist only on the picture that the window shows. That one is a second drawing also at 4:3, which
  is what the setting costs. The rows of tiles are taken out of the game's list again as soon as it is drawn.
- The ground before a low camera is worked out on a stack of its own (`Ground_Run` in `before.S`): some effects of the battle take a colour from what
  earlier calls have left on the game's, and a spell had other colours before that.
- What covers the whole screen and does not move with the ground (the dark of a cave, the sky of map 38) stays in place while the field lies a few rows off.
- Whoever has moved the picture with the game's own "Screen" (Options) has it moved here too, with black where it has left: that is what was asked for.

What it costs (`OPTIONS=--fill-strips port/tests/speed.sh`), milliseconds a frame on the Ryzen, usual / most:

| scene | 4:3, 3 x | filled | 16:10, 3 x | filled |
|---|---|---|---|---|
| field | 2.1 / 3.3 | 3.8 / 7.2 | 4.2 / 8.1 | 4.4 / 8.6 |
| flight | 2.9 / 5.5 | 4.7 / 12.2 | 5.2 / 11.1 | 5.4 / 15.1 |
| battle | 2.3 / 5.9 | 3.3 / 8.2 | 3.5 / 8.7 | 3.7 / 8.9 |
| Guardian | 3.2 / 12.4 | 4.4 / 15.5 | 4.7 / 14.9 | 4.8 / 15.6 |

At 4:3 that is the second drawing, which a wider picture has anyway: there it is 0.1 to 0.2 ms.

## How near the view is

"Location zoom" is for towns and dungeons, "World map zoom" for the world on foot, in vehicles and in the air. The choice is a factor over the game's own zoom (`viewZoom`, which it uses in some
scenes and at places on the world map), and for the picture alone: the game goes on with its own camera, its own 320 x 224 dots of the ground and the figures that it can see there. Memory, video
memory, log and save states are the same as without it (`port/tests/zoom.py`).

| step | what one sees | the dots are even at |
|---|---|---|
| 1/2 x | twice as far across and down | 2 x, 4 x |
| 2/3 x | half as much again | 3 x |
| Original | 320 x 224 dots of the ground at 4:3 | all |
| 4/3 x | three quarters | 3 x |
| 3/2 x | two thirds | 2 x, 4 x |
| 2 x | half | all |

**Why these.** Tiles and figures are made of dots, and those have to stay as large as each other. A dot of the ground is zoom times resolution dots of the picture, so only steps come into question that make this a whole number at one of the
resolutions up to 4 x. While such a step is in use the picture has the next resolution that suits it, whatever is set (`zoomFiner`): with 1/2 x at resolution 1 x or 2 x it is 2 x, with 2/3 x 3 x. Set to 4 x, 2/3 x and
4/3 x have 3 x. On the world map the game itself draws the ground through its camera, a little larger than its tiles are, and in flight as a sheet that bends: there dots are not even in the original either.

**What the port draws** (`port/game/zoom.c`, `port/psyq/zoomed.c`). After a frame's work and before its drawing the game's own functions draw all that is seen from there, as with a wider picture: the tiles block by block, the figures
twelve at a time (the lists have room for no more), the leader, the effects. The game's memory is put back after each. What they have made is copied into a list of the port's own, ordered as the game orders it, and drawn dot for dot
into a part of the memory behind the console's; then each dot of it becomes a block of the picture. The game's own list goes into the console's video memory as ever and is not shown.

| what | from farther or nearer |
|---|---|
| tiles, figures, shadows, the vehicles, footsteps and dust | with the ground |
| the effects of a map's program | the port asks the program: it lets it draw for two places of the camera. What moves with the ground is on the ground, and drawn for one camera after the other, each for a part of the picture. What stays is on the screen: rain, evening light, stars, skies, the dark of a cave. That keeps its size |
| its animations (birds, fire, sparks) | by a list, `Backdrops_IsOnGround`, for some follow the ground only later |
| figures the game leaves standing because it does not see them | move on with a clock of the port's own. Where somebody stands and looks stays the game's: who walks about stands still until the original's picture would have them, as with a wider picture |
| the sky and the horizon in flight | the sky keeps its size. From farther off the horizon stays where it is and more ground comes in on this side, from nearer it goes up |
| windows, letters, menus, fades, the small map, symbols, a place's name under the leader | keep their size; the name goes where the leader is |
| a text box | the game puts it at the head of the picture when the leader stands in the lower half. From farther off the leader can stand lower than in the original, where the box would be; then it goes to the head too |
| battles, films, the title, saving | nothing changes |

**Edges.** The view stops at the ends of a room, as the original's does. Most rooms are little larger than the original's picture, though, and what lies beside them in the map is another room or something the player is not to see. So nothing
of that is shown: **a room is seen from as far as it fills the picture**, and if it is too small for that, from where the original has it. Of the 1099 rooms:

| the room fills the picture at | 4:3 | 16:10 | 16:9 |
|---|---|---|---|
| 2/3 x | 350 | 219 | 146 |
| 1/2 x | 167 | 126 | 63 |

Those are the towns, the large halls and caves. In a small room "farther" changes nothing; "nearer" works everywhere. At a very wide shape 1/2 x becomes 2/3 x: more ground than 1000 dots across is not drawn.

**Scenes.** Where a script moves the view, turns or nears it, takes the leader out of it or shows a part of the map in a window, it has a picture in mind: that of the original. The view goes there within 24 vertical blanks
and comes back as softly when the leader has it again (`IsScene`). In a talk without that it stays as it is.

What to know:
- Changing it shows as soon as the menu closes, as with the picture's shape.
- What waits just outside the original's picture for its moment can be seen earlier from farther off: somebody who stands ready for a scene, or a chest that one was to come upon.
- From nearer, somebody who talks to the leader from far off can be outside the picture.
- The light round the leader in a dark cave (maps 16, 45, 50) lies on the screen, in its middle. At the end of a room, where the leader is not in the middle, he stands beside it: in the original too, from farther off more often.
- Clouds and birds over the world exist only near the original's picture, so from farther off they come and go within it.
- After a save state is taken up, figures that only the port's picture sees may be at another step of their walk.

What it costs, milliseconds a frame on the Ryzen at 16:10 with the strips filled, usual / most (`OPTIONS="--fill-strips --field-zoom=1/2 --world-zoom=1/2" ASPECT=16:10 port/tests/speed.sh`):

| scene | original, 3 x | 4 x | 1/2 x, 3 x (becomes 4 x) | 4 x | 2 x, 3 x | 4 x |
|---|---|---|---|---|---|---|
| field | 1.0 / 2.3 | 1.2 / 4.6 | 2.3 / 9.0 | 2.0 / 6.0 | 1.0 / 1.8 | 1.1 / 2.6 |
| flight | 1.8 / 7.4 | 2.3 / 7.0 | 2.6 / 5.3 | 2.6 / 4.6 | 2.0 / 7.8 | 3.1 / 16.6 |

Of 331 places and effects of the maps the slowest from the farthest takes 2.7 ms usually and 5.0 at most (map 45 in its dark: 1.3 / 2.5 from the original's place).

## A second screen

For a device with a smaller screen below, such as the AYN Thor. "Second screen" in the settings menu, off at first, and there only when there is one. On a desktop `--second=1240x1080 --second-screen` shows it in a window of its own.

Its page in the settings has four lines (user, 2026-12-26), and is there only with a second screen; elsewhere nothing is shown of them, nothing gets into the file, and a file that has them does no harm. "Second screen" is the main switch. "Battle menus" and "Main menu" say each whether that menu is the game's own above
("In-game", and then above everything is as without a second screen) or the port's own below ("Second screen"); what follows is about the latter. "Extra buttons" are those for the speed, the save states, quick save and quick load, and the menus. Each can be changed at any time, also while such a menu is open: it goes on in the other place.

| the game shows | below |
|---|---|
| a town, a dungeon, the world | the map, as large as it fits, its name above it and the party's HP below. A room that is larger goes along when the party is too far from the middle |
| a battle | the monsters, the ring of commands, enlarged, or a large list of what a window of it has to choose from, and the party: HP, MP, states, Force. Who chooses has a light frame. The cards stand as the figures do above while the player chooses, so left and right move the mark to the same side on both. |
| the main menu, the tools | pages of the port's own for a finger, see below; above is the field |
| one of the port's pages, or a page of the main menu that has to be looked at above | a pad: the directions, "OK", "Back" and two that turn pages |
| a shop, an inn, saving | the last map, darker; in a talk as it is |
| the logos, a film, the title | the name |

- **It tells no more than the settings do for the picture above**: the explored part only, chests, hidden items, people and shops when they are switched on, a dark room not at all, of a monster the name, and HP and weakness always, never or after Analyze. Two things are its own:
  of the world without the Magic Map it shows what the party has been near, and the party's HP is always there, for the game's own window has it too.
- **In a battle the menu and what it tells of the party and the monsters are below only** (user, 2026-12-26): the ring, its windows and their help lines, the names of the monsters, the party's names and HP. Above are the figures and what belongs to them: their HP bars and marks if they are switched on, the arrow at a target,
  the numbers of the hits; and the messages, where the player looks then: the name of a skill, what it does, what a victory brings. When there is no second screen any more, all of it is above again with the next picture. That is one place in the code, `port/psyq/wide.c`, by `lowerTakes`; `Lower_IsBattles` (`port/game/lower.c`) says what goes.
- **The game does not wait for it** (`port/sys/lower.c`). A picture is made only when something on it is new, a map at most 10 times a second and a battle 30 times, and in small steps, one while the game waits for the screen: 0.3 ms each on the Ryzen, 2 ms the longest. The picture above came as evenly with it as without (35 seconds
  each in the field and in battles: none skipped). Another thread shows it.
- **Whoever walks glides** (user, 2026-12-26). The leader's arrow and the people are not part of that map: they are put on it in every frame of the game, at the place they have then, with smooth edges and between two dots if need be, for the game counts parts of a step (`Place` and `Put` in `lowermap.c`). Only the spots where they
  were and are get drawn and go to the screen, 0.1 ms. A map that does not fit goes along under the arrow, dot by dot, as soon as that is more than an eighth of the screen from its middle; then all of the picture is copied. There is more of such a map ready than is shown, and another part is made in time. In a scene the leader goes on
  gliding and the people wait. So do they in a talk and a menu.
- **The ring of a battle** is the game's own: its primitives are drawn once more, without the field behind them, into memory of their own (`List_DrawInto`), and that is enlarged a whole number of times, into the free middle of the screen: an icon is 7 to 9 mm on the Thor.
- **A window that opens from it is a page of the port's own**, made for a finger (user, 2026-12-26): items, ARMs, Fast Draws, spells, Forces, Equip and the list for a slot, Auto Battle, Unit. At the top whose turn it is, with HP, MP and states (for the Forces their bar); then every option as a button with its picture, its name and what the game
  shows beside it; at the bottom "Back" and the game's help for the option with the cursor. Beside the equipment for a slot are the values as they are and as they would be, beside "Unit" the new order so far. The monsters and the rest of the party are away meanwhile, and are there when a target is asked for.
  - **It says what the game says** (`port/game/lowerlist.c`): which window has the focus, its list, its cursor, the names and help texts, also a mod's; and what is grey is asked of the functions that the game's window asks. "Nothing" (the empty line that takes equipment off), "Who comes first?", "All enemies" and "The whole party" are the port's words.
  - **Its size** (`port/sys/lowerlist.c`): a button is 30 to 46 of the console's dots high, 7.5 to 11 mm on the Thor, by whether all of them fit; the same dots on every other screen, from 320 x 320 on. As many columns as in the game, with the empty places, so that the directions on the controller do what one sees.
  - **A long list** goes along with the game's cursor, also page by page. A finger moves it dot by dot, it runs on a little when it is let go, and a touch stops it; the cursor stays where it is, and while it is out of sight its name stands before the help. How far the list has been moved is nothing that the game or a save state knows.
  - A button is drawn once and kept, so a list that moves costs 0.3 ms for each picture on the Ryzen at 1240 x 1080.
- **The main menu** (user, 2026-12-26) goes the same way, with "Main menu" on "Second screen". `port/game/lowermain.c` reads from the game's windows what there is and which of them asks, `port/sys/lowermain.c` draws it, and all lists are the page above.
  - **The icons** stand in three columns below the party, 24 x 8 mm each on the Thor, with the port's "Achievements" and "Save states" and a ninth, "Settings", that is only here (above it is a line of Options). The directions do what one sees. The party has HP, MP, level, states, the plan of Auto Battle and the leader's tool; at the top are the
    place, the time played and the Gella.
  - **Whose skills, equipment, plan or status**: the icons become dark and a member is tapped. Once in there, an arrow at each end of the head goes to the next member, as L1 and R1 do.
  - **For whom**: what is given, what it does and how many are left or what it costs, below the party; for an apple the values that it can raise. For the whole party there is one button.
  - **Trade**: a button of the items and the skills, also in a battle. The next two that are tapped change places. "Back" lets the first one go. "Arrange" is where the game has it: behind "Back" from the items.
  - **The tools** are a page of rows, one for each member: their tools, and "Leader" for who goes first; for somebody who is elsewhere, "Go to".
  - **What stays above**, with the pad below: of Options the screen saver, the controller, the map, the place of the picture, the icon and window editors, and "Load"; the Magic Map; and the port's own pages. The first ones change the picture above, or are a drawing board there; the port's have their own way for every line, and one pad
    works all of them (`port/sys/lowerpad.c`). A button of it is that button of the controller as long as a finger is on it, and one can slide from one direction to the next.
- **It takes a finger** (user, 2026-12-26), beside the controller, which goes on working. A touch goes through the game's own cursor and buttons (`port/game/lowermenu.c` around `Btl_RunMenu` and `Menu_MoveCursor`), so nothing can be chosen that the controller could not, and it does not matter which buttons the player has given the actions:

  | touch | does |
  |---|---|
  | an icon of the ring | chooses it and confirms. Held for half a second it shows the game's help for it, and lifting does nothing |
  | an option of a list | chooses it. Held, the cursor goes there and its help is shown, and lifting does nothing |
  | the same, when the game would ask nothing more after it | the first tap puts the cursor there and "OK" appears; a second tap on it or on "OK" chooses it. That is an item or a spell without a target, "Summon Guardian", "Protector" and "High Guardian", the ARM that gets the bullets, and "Auto Equip" |
  | a drag over a list | moves it |
  | the card of a monster or a member, when the game asks for a target | that one; if the game asks for a group or for all, any of them. For all there is also a button in the middle, "All enemies" or "The whole party" |
  | an icon, a member or a tool of the main menu | the same as with a list: that one, or its help when it is held |
  | the arrows beside a name | the same window for the member before, or the next |
  | "Trade" | the next two that are tapped change places; once more, and they do not |
  | "Back" | what the game's button for back does |

  A finger that was down before the menu came, one that begins within a millimetre of the edge, a second finger, and one under which the list has become another one do nothing. Two items also change places as in the game, with the controller, and then the second may be a tap.
- **A bar at the top, the same on every page** (user, 2026-12-26; `port/sys/lowerbar.c`): the speed, "States", "Quick save", "Quick load" and the battery, always on the same dots, also in the menus, beside the pad and while the settings are open. It is no part of a page: a page gets the rows below it. A button is 9 mm high and 15 wide on the Thor.
  It is at the top because "Back", "OK", "Menu" and "Tools" are at the foot of the pages: a thumb that wants one of those is far from "Quick load".
  - *Speed* does what the button for it does (`Forward_Toggle`, `BattleSpeed_Next`; where fast forward is "Off" a tap begins with 2x). *States* opens the page of the save states, above, where the controller or the pad works it.
  - *Quick save* and *Quick load* want a second tap on the same button within three seconds. After the first one the button has a broad orange edge and says "Again to save" or "Again to load". Anything else takes that back: another button, a tap elsewhere, a button of the controller that opens another page, the time. How a controller saves and loads is as it was.
  - *Dark* is what would do nothing now, and it stays where it is: all four on the title, in a film and while a page of the port is open, "Quick save" where the game cannot be kept, "Quick load" as long as there is no quick save.
  - *The battery* has its picture, the per cent as a number, a bolt while it is charged, and is red from 15 % down. It is asked for every five seconds, and only while that screen shows something (`SDL_GetPowerInfo`, in `window.c`). A change neither wakes the screen nor keeps it awake. Where nothing is known its place is empty; `--battery=76,charging` says it for a test.
  - Without "Extra buttons" the bar is a thin one with the battery alone.
- At both ends of the party's strip below a map are "Menu" and "Tools", which open these two when the main menu is below. They belong to "Extra buttons" too.
- **It rests.** After a minute without a button and without anything new it has half the light, after ten it is black, until there is one: the Thor's is an AMOLED. Tiles that move and people that walk about do not count. Not black while a battle's menu waits there, for that is nowhere else.
- **On Android** (`Second.java`) it is a `Presentation` on the first display marked for one, without the focus: else a touch below would take the controller away from the game. Fingers come from there by `Game.touchedSecond` into a queue (`port/sys/lowertouch.c`), which the game's thread reads once a frame; on a desktop the mouse in that window is one. It goes when the setting is switched off, the game is not seen or the display goes, and then everything is above as before.

`port/tests/lower.py` tries it, `port/tests/touchlists.py` the lists and `port/tests/mainmenu.py` the main menu, without a device.

## Buttons on the screen

On Android, for who has no controller (user, 2026-12-26). `port/sys/touch.c`: where they are, what the fingers do and their picture; `window.c` tells it of the screen and the fingers and lays the picture over the game's. The game, the port's menus and the maps get buttons as from a controller and know nothing of it.

- **What there is**: the four directions, the four faces, L1, L2, R1, R2, SELECT and START; and three small ones at the top for the port's own things: the settings (L3 and R3 together on a controller), the speed (fast forward on and off, in a battle the next speed; where fast forward is "Off" it begins with 2x) and the quick
  save (a tap saves, held it loads, as with its button; the player can take that button away, and then this one is gone too). What is drawn on one is the button that it is, not what it does: who has given "Accept" to circle in "Controller Config." presses circle here too, and the pages say so with the same symbol.
- **When**: "Touch buttons" on the page "Controller": "No controller" (the default), "Always", "Never". By itself they are there as long as no controller is connected, go as soon as one is, and come back with the last one. Controls that are part of a handheld count as a controller, so on a Thor they are never seen by themselves.
  A remote control with a cross and one button does not count, for nobody can play with it, nor do volume keys; a keyboard counts from the first key that means something in the game until the next finger. Two more lines: how large, and how much of the game shows through.
- **Where**: counted in half millimetres by the screen's own dots per inch, so they are as large on every screen: a face 11 mm, the directions 28, a shoulder 14 x 8; "Small" and "Large" are 0.85 and 1.2 times that, and on a screen too low for them they shrink. In the black sides of a 4:3 picture where these are wide enough (a phone
  of 20:9), clear of the camera and of round corners as far as Android tells of them; on a tablet a little higher, where the thumbs are. At the height of the directions the sides are asked for from Android, so that a thumb there does not mean "back".
- **What fingers do**: the thumb slides from direction to direction, eight of them, the straight ones a little wider than the slanting ones, and one that trembles on a border does not press again and again; over the faces and from L1 to L2 in the same way. A finger belongs to the group it came down on: a thumb that slips off keeps what
  it holds, and one that came down on the picture presses nothing, wherever it goes. Ten at once. The shortest tap is held for 50 ms, or a battle would miss it.
- **The port's own menus** take taps too while no controller plays: the first on a row goes there and shows its help, the second presses it; on a value's left or right side it changes that; on an arrow at the end of a list it turns the page. The keys for typing a name or a password take the first tap.
- **Off, or with a controller, nothing is different**: the same dots in the window and the same memory of the console (`touch.py same`).
- On a computer `--touch-screen=DPI[,LEFT,TOP,RIGHT,BOTTOM]` makes the window such a screen, for tests: so many dots per inch, and so many taken at its edges.

`port/tests/touch.py` tries it, without a device; its pictures of 20:9, 16:9 and 4:3 are in `build/port/touch/`. Not tried with real fingers.

**To put the buttons elsewhere by hand** (not made): the places are one table of corners in half millimetres that `PlaceAll` fills, so a player's own would be a second one, a line in the settings file for each shape of screen, and a page on which a finger drags a group (directions, faces, shoulders and the rest each as one) and pinches
it larger. The table and the file are little; the page with its limits (nothing outside, nothing over another) is most of it.

## The buttons, and "Controller Config."

The game's own screen (Options, Controller, its first line) says which button does what. The port writes it again in `port/game/controller.c`: it looks as it did, with four rows more, but a button is given in another way. The original's
way had some faults, which the port's rows made worse (a player's report, 2026-12-26); each is told below.

**The rows.** Menu, Tools, Accept, Cancel, Role and Dash are the game's; "Speed" (see "Fast forward"), "Map" ("Maps for the player"), "Quick save" and "Quick load" ("Save states") are the port's. Each has two places. A line at the bottom shows what the buttons do.

- **Giving one.** "Accept" chooses the place under the cursor, which then says "Press..", and the next button is given to it. A direction, the button that is there already, or five seconds without one leave it as it was. (In
  the original every press on a row was given to it at once, so also the one that should only have chosen it.)
- **Taking one away.** The button of "Tools" makes the place empty.
- **It counts from that moment,** on this screen too, and however one leaves it: by "Cancel" anywhere, or by "Accept" on "Exit". (In the original "Cancel" threw it all away, "Accept" had to be pressed on "Exit" by its old button, and nothing said so.)
- **One meaning.** The original's rule: who gives a button to another row takes it from the first, which gets the old one of that row, or none if it could not have it.
  "Dash" shares with the game's other five, not with the port's four; "Quick save" shares with "Quick load", and with nobody else.
- **"Dash" goes along.** At first it is cross, as "Accept" is. When an action gets another button, the "Dash" that shared the old one with it gets the new one too. (In the original it stayed behind: with Accept and Cancel moved to two others, neither of those
  dashed.) It can be given one of its own afterwards.
- **None without a button.** What would leave one of the game's actions with none is not done, and the line says which: "Cancel has no other button". (In the original "Exit" then only made a sound.)
- **Which.** All twelve the game knows. The port's rows also take both sticks pressed, the right stick pushed to any side, the four on the back, one more in the middle (SHARE of an Xbox controller, the microphone of a
  DualSense), the touchpad pressed, and the keys Tab, F, the right Ctrl, F5 and F9. The ones on the back only if SDL tells them apart from the others: an Elite controller's, not a Steam
  Deck's, which Steam gives the meaning of another button. Like all keys these do not count while a controller plays (why: "Build and run").
- **Both sticks together** open the settings menu at any moment, also over this screen and whatever has been given, and so does F1. So a stick pressed counts when it is let go, for a row and for what it does in the game, and never when it was the press of both.
- **"Reset"** gives all ten rows their first buttons.

**Where they are kept.** The original keeps the game's in the save. So an older save, and every save state, brought back older buttons. Now, once the player has changed one of them, they are in `settings.txt`, all six, and are
in force in every save and state from then on (`__wrap_Sys_ReadPads` puts them into the game's table before each look at the controller). As long as nothing has been changed there, by "Reset" either, the save's own count, as in the original: with a card from another
emulator one plays as there. The save gets them too, so they are there as well when it goes back to that emulator. The port's rows have always been in `settings.txt`.
A save from before can have one button for an action and for one of the port's rows. Then the port has it, unless it is the only one of that action: nobody could say yes any more (`Controller_Needs`).
A file whose six have a button twice, or an action without one, does not count: the save's are taken, and the log says so.

**The port's own pages** go by the player's buttons too (`port/sys/actions.c`): the settings menu, the save states, achievements, mods, the maps, the lines on the title, at the saves and in the main menu. They ask for cross, circle, square and triangle, and
get "Accept", "Cancel", "Tools" and "Menu"; the pictures are of the buttons that do it. L1 and R1 turn pages there. When one of them has been given to an action, L2 or R2 does that, or else a free one of the four on the right. Enter and Escape are always "Accept" and "Cancel".

**What is as in the original.** L1, R1, L2, R2 and Select have fixed uses in the game's own menus beside the actions: a page up and down, the member before and the next. They keep them when they are given to an action as well, and then do both
in some lists. The title takes START, not "Accept"; so does the way back to it with six buttons. Only what is an action can be changed.

`buttons.py` tests it: `rebind`, `rules`, `pages` and `game`.

## Button symbols

Where the game shows or names a button. Looked for in the source, in every script and text of the 127 maps (`make maps`), in all
pictures of the maps and of `SY0`, `SY1`, `PC0`, `PC1`, `UT0` to `UT2` and `OP0.BIN`, and in the texture places of the primitives
while the menus, shops, card screens, editors, battles and mini games ran:

| place | how it is drawn | with another set of symbols |
|---|---|---|
| Options, Controller, "Controller Config." | ten pictures of `SY0.BIN`'s second sheet: four faces of 16 x 12 dots, L1 to R2 of 32 x 12, START and SELECT of 40 x 12 (`buttonGlyphs`, `src/main/menu_controller.c`), with sixteen colours that nothing else uses | all ten are others, and the colours |
| the title's line with START | one picture of 224 x 16 dots in `OP0.BIN` (`promptImage`, `src/opening/title_main.c`), drawn as 128 tiles and once more as its shadow | another word for START; the line is in the middle again |

Nowhere else:

- **Texts.** Where a script or a menu tells what to press, it names the action as "Controller Config." does (Accept, Cancel, Tools,
  Dash), never a button; the player can put the actions on other buttons there. No text has a sign or a code that draws a symbol.
- **Pictures without a user.** The same sheet has "LR" between two arrows. No code draws it.
- **Shops, name entry, the save screen, the icon and window editors, battles, mini games** have arrows, cursors and words such as OK,
  and no button.
- **The icon of the entry "Controller"** in the options is a small controller of no particular make.

**The sets.** A button of the game is a place on the controller, not a letter, so the letter follows from the place. Only Nintendo's own
controllers go by the letters:

| | cross (below) | circle (right) | square (left) | triangle (above) | L1, R1 | L2, R2 | Select, Start |
|---|---|---|---|---|---|---|---|
| PlayStation 5 | the four shapes, in white | | | | L1, R1 | L2, R2 | CREATE, OPTIONS |
| Xbox | A | B | X | Y | LB, RB | LT, RT | VIEW, MENU |
| Steam Deck | A | B | X | Y | L1, R1 | L2, R2 | VIEW, MENU |
| Nintendo, on another make's controller | B | A | Y | X | L, R | ZL, ZR | -, + |
| Nintendo, on its own, and on an AYN Thor | A (right) | B (below) | X (above) | Y (left) | L, R | ZL, ZR | -, + |
| Keyboard | Z | X | A | S | Q, W | 1, 2 | BKSP, SPACE |

The buttons that only the port's rows can have (`extras` in `buttonart.c`) are not on the disc, so with the PlayStation's symbols too they are the port's. They are drawn
into that screen in dots, not with a picture from video memory (`DrawExtra` in `port/game/controller.c`):

| | L3, R3 | on the back | in the middle |
|---|---|---|---|
| Xbox | LS, RS | P1 to P4, as on an Elite controller | SHARE |
| Nintendo | LS, RS | R4, L4, R5, L5 | CAPT |
| PlayStation 5 | L3, R3 | R4, L4, R5, L5 | MIC |
| the others | L3, R3 | R4, L4, R5, L5 | MISC |

In every set: the right stick pushed is R between two arrows, the touchpad PAD, and the keys TAB, F, CTRL, F5 and F9 look like keys.

The drawings are the port's own: rows of characters in `port/sys/buttonart.c`. The keyboard's letters are those printed on the
player's keys (on a French keyboard cross is W); the keys stay where they are.

**Automatic** goes by the controller that was used last, as SDL knows it: PlayStation 3 and 4; PlayStation 5 (a DualSense); Switch Pro, Joy-Cons and others that
SDL lists with Nintendo's letters; the Steam Deck's own; every other one gets Xbox's. Without a controller: the keyboard's.
It changes when a controller comes, goes or takes over, also while the symbols are on the screen.

**Nintendo's controllers.** On their own console A, on the right, says yes and B, below, goes back. Whoever has such a controller is used to
that, so there cross is A, circle B, square X and triangle Y (`ByLetter` in `window.c`; decided by the user, 2026-12-24). It goes by the controller, not by
the chosen symbols, and by the same rule as "Automatic". So there are two sets with Nintendo's letters: when
"Nintendo" is chosen by hand for a Steam Deck, an Xbox or a PlayStation controller, its buttons stay where they are, and the letters are
those a Nintendo controller has at these places. The port takes the set that fits the controller used last, so what
the screen says is always what has to be pressed. Xbox's letters, chosen by hand, are right on a Nintendo controller too.
SDL would go by letters or places on its own, and not the same way for every make: the port always asks it for the places (`Window_Init`).

**AYN's handhelds** (the Thor and the Odins) have Nintendo's letters printed on them, and a setting of the device says what the buttons send. By its own
style ("Odin Controller", 2020:0111) each sends the letter that is on it, so SDL's A is the right one already: the functions are those of Nintendo's controllers
without the port turning anything (`SendsLetters` in `window.c`), and "Nintendo" and "Automatic" show the letters of Nintendo's own. By Xbox's style
(2020:0112) the lower one sends A: it goes by the places, and both show Nintendo's letters by the places, which are the printed ones.
The style can be changed while the game runs: Android takes the controller away and brings another. (The name is from the user's Thor; the numbers and the second style are
read, `STUDY-ANDROID.md`.)

**How it gets on the screen** (`port/sys/buttons.c`). When the game draws with a texture that holds a button's picture, known by its place and
a sum over its dots, the port's drawing takes the picture's place in video memory. From there on it is like any other texture: palette,
shadow, blinking, resolution and shape need no care. The game must not notice, so as long as such a symbol is there, a
second video memory (`keptVram`) has what the console's would have. Everything the game loads, clears, moves or draws goes into
both, and it reads back only that one, as does `--shot-vram`. When the symbols have gone and both are the same again, it ends. With the PlayStation's
symbols it never exists.

**What to know.** Behind the open settings menu the old symbols stay until it closes; the menu shows the chosen set in its title meanwhile.
Steam can stand between a controller and the game: then every controller is an Xbox one to SDL (on a Deck: the Deck's), and "Automatic" cannot
know better. For a DualSense choose "PlayStation 5" by hand then; a Nintendo controller then goes by the places, B says yes, and "Nintendo" chosen by hand shows just that. With Steam's option to use
Nintendo's layout on as well, A is on the right for the port too, but as Xbox's A: choose Xbox's symbols then, whose letters are right.

## Into a battle

The original breaks the picture of the field up into tiles, or whirls it round before special battles; both take 48 frames. "Fast"
(`port/game/quickwipe.c`) keeps the last picture of the field instead, and lets it fade over into the battle, with everybody in their place, in 8 vertical
blanks; the menu opens meanwhile. Each of these has a step and a picture of its own, though a battle has only 30 pictures a second, and
fast forward goes on after them: at its speed two steps would be left. Battles that begin without a wipe
in the original still do.

**The scene at the start** (the camera sweeps in, the party walks to its places, the monsters grow) is not shown. Vertical blanks (60 a
second) from the encounter to the menu, in five battles:

| | original | quick, at first | quick |
|---|---|---|---|
| the wipe, or the fade to black | 52 | 12 | |
| the camera's sweep (`BTL_STATE_START`) | 104 | 104 | |
| the party's models | 10 | 10 | |
| the party walks in | 58 | 58 | |
| the camera goes home | 2 to 40 | 2 to 40 | |
| the monsters' models, and they grow | 32 to 62 | 32 to 62 | |
| until the menu can be used | 8 | 8 | 8 |
| together | 272 to 334 | 232 to 294 | about 13, with 60 to 80 ms (4 or 5 blanks) for the scene on the Ryzen |

- Nothing is left out: the game goes through every frame of the scene, as fast as it can (`port/sys/rush.c`), while the screen keeps the picture of the field. Its vertical blanks
  come a hundred times as fast (the clock of fast forward), what it would draw into its picture is not drawn, and its sounds take their voices
  but are silent. So the battle that then stands there is the original's: 220 frames after the wipe the console's memory is the same but for the play time,
  the same random numbers have been taken, and every picture from there on is the original's of the same frame, also with "Preemptive Strike!!!"
  and "Ambushed!!!". The music has a clock of its own and begins as it does without this. In the play time the scene still counts.
- A battle that a script of the map begins (`RUNF_SCRIPT`: bosses, events) shows its scene, for there somebody may speak or move first; the field fades to
  black in 8 frames, and the scene comes out of the dark by itself.
- How long the picture of the field stands still for it (2026-12-24): 60 to 100 ms on the Ryzen, 110 on a Steam Deck at 1 x and 140 at 3 x and 16:10. It was
  320 to 400 there when the kept picture still went to the window at every vertical blank: at 3 x that is most of the work.
- What is held on the field when the battle begins, or pressed before it can be seen, counts again when it has been let go. Else the direction one walked in, or the
  dash button, would choose something in the menu. Fast forward's button goes on.

- `Btl_DrawWipe` draws the wipe, and the linker leads the game's call of it to `QuickWipe_Draw` (`port/sys/before.S`), so `src/` is unchanged.
  For the fade to black the last picture of the field is drawn whole, as four sprites. Sprites are exact at every resolution, and in a wider
  picture they come with their sides. The fade into the battle mixes what the window gets (`Rush_Fade`): the kept picture with the small map and
  all, and the game's.
- The game's own wipe runs to its end in one go, into a list that is never drawn. So it has taken the same
  random numbers and leaves the same variables behind. The encounter, the sound and the start of the music come before it and are not touched.
- **What differs:** the battle comes 46 frames sooner, so the clocks (the play time, the frame counter), and with them the voices that still
  sound, are at another moment. 220 frames into the battle nothing else in the console's memory differs, but for the field's old
  lists for drawing; whole fights on Auto Battle last as long to the frame.
- A change in the settings menu in the middle of a wipe counts from the next one on.

## Battles at 60 pictures a second

A battle of the original has 30 pictures a second, the field 60. With "60 fps" the port draws one more between every two of the game's.
Nothing of the game runs twice or faster: its battles, its sound, its memory and what it saves are the same to the last bit.

**In time, there is no delay.** The game draws a picture (B) while the one before it (A) stands on the screen for two vertical blanks. So both are there in time for the blank between:

| vertical blank | the game | the screen |
|---|---|---|
| 0 | draws B; then the port draws the one between | A |
| 1 | waits | between A and B |
| 2 | draws C | B, at the same moment as without the option |

**Late, on a slower machine.** All of that has to be ready in one vertical blank, 16.7 ms: the game's work, its picture and the one between. On a Steam Deck the game's own
takes 9 to 13 ms at the game's pace, where the processor saves power, and then there is no room. But a picture has two vertical blanks, so there is time enough when both come one later:

| vertical blank | the game | the screen, in time | the screen, late |
|---|---|---|---|
| 0 | draws B; then the port draws the one between | A | the one before A |
| 1 | goes on with that, or waits | between A and B | A |
| 2 | draws C | B | between A and B |
| 3 | goes on with that, or waits | between B and C | B |

- *Only the window comes later,* by 16.7 ms. The game asks for its picture at blank 2 as always and knows of nothing;
  its course, memory, sound and cards are the same.
- *How* (`ShowBetweenLate` in `port/sys/screen.c`). At blank 2 both pictures are there. They are brought into the window's colours at once, with all that the port lays over them, and the second one is
  handed to the window ahead of its time (`Window_ShowAhead`). So nobody has to look at video memory at blank 3, when the game is busy with C, and nothing can have changed there. The window's queue
  counts it only when its time has come, so a screen that is too slow is told as before.
- *When* (`port/psyq/middle.c`). It begins in time. One that does not fit is left out; when that is more than now and then (three close to each other, or one in 15 for a while) they come late from that
  picture on. That holds one picture for one vertical blank more, once. Then it stays so, also in the next battles: a machine does not become quicker from one to the
  other. Only if 98 % of a battle's could have come in time after all does the next one begin in time again (it was busy with something else), and once only, so it does not go to and fro. Another resolution begins anew with the next battle.
- *The end of it.* A picture comes late only in a battle at its usual pace. At its end, in fast forward, in the settings menu, with a state taken up, in the light after a quick start or with the option off,
  the game's next picture comes at its own time. If the late one before it would have had the same vertical blank, it gives way.

**What is where in the middle.**

- *Which corner is which* (`port/psyq/between.c`). A primitive does not tell where it was before: the game gives them out anew for every picture. But nearly every corner comes out of the
  geometry unit, and there it is noted: the address of its vector and the thing it belongs to (the last rotation that was made into a matrix) are its name. Kept is where it stands before the
  eye, so the middle is right in perspective too. In 1.29 million pictures no name stood for two corners.
- *The camera* moves everything, so also what is new, or was put elsewhere, goes along by half of the camera's step: the ground's matrix tells how the camera went. A thing that turns over from one
  picture to the next keeps its new shape and has only its place in the middle.
- *What was put elsewhere* is told from what moves by the game's own moves (`port/game/scene.c`): it goes much further than the step of its move, and than in the picture before. Nothing flies across the screen.
- *A cut of the camera* is found in the same way, by the two points of its move. Between two such pictures there is none; 0.8 % of all.
- *Numbers of damage and the cursor on a fighter* go half of the way that their fighter goes on the screen.
- *How it is drawn* (`port/psyq/middle.c`). While the game's list is drawn it is written down as it goes into the picture, with the sides, the strips and the port's pieces of the ground. The same is then drawn once
  more with other corners, into rows of video memory that the game does not have. So the list itself runs only once.
  Several processor cores share the work, as for the game's own ("How the picture gets on the screen").

**What stays at 30:** windows, texts and gauges; colours, so flashes and fades, and pictures that change within a texture (the picture between has those of the next one); sprites of
an effect that are used again elsewhere (3 %), but for the camera's step; the picture that breaks up on the way into a battle, and the hidden scene of the quick one. Fast forward shows the game's own only.

**When there is no time, not even late,** it gives way. The one between is drawn when the game's work is done, and only if it should be ready by its blank, going by what the last ones took (and late with a quarter
and 3 ms to spare, for there it would hold up the game's next one). If not, it is left out; and when that happens more than now and then, there is none for 15 pictures, and for twice as many each time up to
120: 30 even pictures look better than now 60 and then 30. The resolution goes down only for the game's own. On
a screen of fewer than some 60 Hz, or one that is held to 40, there is none either: they would queue up before it, and the game's would come 40 ms later. It tries again after 4 seconds, 8, up to 2 minutes.

**What it takes** at 16:10 with the strips filled, on six cores of the Ryzen: 1.1 to 1.2 ms a picture between at 3 x, beside 1.8 to 2.0 ms for one of the game's own, and 0.5 to 0.6 beside 1.0 to 1.2 at 1 x; on
four cores 1.3 to 1.7 beside 2.3 to 3.0, and 0.6 to 0.8 beside 1.1 to 1.5. Noting the corners takes 0.1 ms a picture. On a Deck or another machine: `port/tests/battle60.sh`, whose top says how to take it along.
In a window (`sixty.py pace`), 20 seconds of a battle by the real clock. These are from before the game's own list was shared out over the cores. "Like a Deck": `--slow` is as large as it takes for the game's own picture to need 9 to 13 ms, at 16:10 with the strips filled:

| screen, resolution, machine | without: pictures a second | with | the game's own picture and one between take |
|---|---|---|---|
| 60 Hz | 30.0 | 59.4, in time | 1.5 and 1.2 ms |
| 90 Hz | 30.0 | 59.7, in time | 1.5 and 1.2 ms |
| 40 Hz | 30.0 | 30.4 | 1.4 and 1.1 ms |
| 60 Hz, three times as slow | 30.0 | 59.7, in time | 3.7 and 2.9 ms |
| 60 Hz, 1 x, like a Deck | 29.9 | 59.4, late | 10.8 and 5.6 ms |
| 90 Hz, 1 x, like a Deck | 30.0 | 58.8, late | 9.8 and 5.1 ms |
| 60 Hz, 2 x, like a Deck | 29.9 | 59.6, late | 12.7 and 2.5 ms |
| 60 Hz, 3 x, like a Deck | 29.9 | 59.6, late | 10.7 and 2.3 ms |
| 60 Hz, eight times as slow, on a busy machine | 29.9 | 53.6, late | 10.0 and 8.6 ms |

Before pictures could come late those like a Deck had 30 with the option as well.

**The notes lie beside the game's stack.** Some effects of the game read variables that were never set, for example how often a sprite plays: they get what earlier calls have left on the stack. So what is noted within
the game's own calls runs on a stack of the port (`Beside`, `between.h`), like all drawing.

A few battles do not always look the same from one run to the next, with one core or many, and did so before the cores shared the work: `draw_11` (four pieces of an effect more or fewer in the frames
446 to 450), `draw_15`, `high_13` and `auto_3_001_3`, of 299 looked at. In `draw_11` the game's own list has these pieces or not. Probably that is such a variable too, with an address in it that the
system picks; it was not looked for. `cores.py battles` names such battles.

## Bars for the enemies' HP

`--enemy-hp=analyzed` or `always`, or "Enemy HP bars" in the settings menu; off at first. A small bar over each enemy in a battle shows how much of its HP is left: green, yellow
from half down, red from a quarter. `port/sys/hpbars.c` draws, `port/game/enemies.c` reads the game's memory for it. Neither writes there.

**Drawn over the picture, on its way to the screen**, as the small map is: neither the console's memory nor its video memory has it. So the game is the same with it and without, and the bar is
as sharp as the resolution allows. It is 4 of the console's dots high, with its dark edge.

- *Where:* over the head. Its feet are no place for it: those of the large ones are behind the window with their names, and many hover. In the middle it is where the game puts the numbers of a hit
  (`btlObj_t.anchor`). How tall a monster is the game knows only roughly, so `ShapeOf` takes the highest corner of the model near that middle, once, when the monster stands there. So a tail or a lance beside
  it does not count, and the bar does not go up and down with each breath. What is too tall for the picture has it at the upper edge, and beside the picture there is none.
- *How long:* 26, 38 or 50 dots, by the size of the model, and always 50 for a boss. It stays the same near and far, for it has to be read.
- *What lies over it:* the windows, the ring of commands, messages, the numbers of a hit and the arrow at the one that is chosen. All others, also a fighter in front, are behind it. A white flash or a scene that goes dark
  takes the bar along (`screenFade`).
- *When:* from the moment the enemies stand there until nobody is left, the party runs away or is beaten (`IsFighting`). In the scenes of Guardians and spells it stays with the enemies: where they are out of
  sight, so is the bar.
- *60 fps:* the picture between two has it halfway.

**It does not tell a blow before the game does.** The game takes the HP off one picture after the number begins to appear, and a number needs up to eight pictures to be whole. So the bar goes by the HP of
eight pictures ago (`BEHIND`) and glides to it in about half a second, while the number is still there. An enemy that is beaten keeps an empty bar until it falls. A bar that is not quite full, or not quite
empty, always shows at least a dot of that.

**After Analyze:** only the kinds of enemy whose HP the spell has told the player at some time, whoever's bar it is: the others of that kind have one from the same moment on. The original keeps no list of them, so
the port does (`seen.c`), beside what has been seen of the maps: for each save, in the same file beside the card, and in the save states. It is noted whatever the setting is, at the moment the message with the HP comes
(`Enemies_Analyzed`; also for the item that casts the spell). An older port reads the file and leaves that part out.

- *A kind* is the number a monster has in the game's own table of names. All of one number have the same HP everywhere. Some bosses have several numbers for one name, a later and stronger one each (Zeikfried, Boomerang, Alhazad ..).
- *Bosses:* Analyze tells nothing about them. The original writes "?????" for the HP of everyone with the flag `MONF_BOSS`: the kinds from 175 on and a few more, such as Zombie. So they have no bar with this
  choice, only with "Always".

**Bosses that hide something.** What the data and the code have: a second shape is always a battle of its own, with HP of its own, and so with a full bar. No battle ends while the bar of the one that decides it has something left; but two
that stand beside the main one (Boomerang and Luceid) leave together with it, with what they have. Some can hardly be hurt: Raguragula takes nearly everything as healing, Doomsday and Angol Moa have a defence of 999. The bar
shows what the game counts for the unit that stands there, for these too, and makes nothing up: it just hardly moves.

## Bars for the party's HP

`--party-hp`, or "Party HP bars" in the settings menu, below the enemies'; off at first. It goes by itself: with the enemies' bars, without them, or neither. It is the same bar, drawn by the same code from one list of
fighters (`fighter_t`), so all that is said above holds here too: what lies over it, fades, 60 fps, wide pictures, that it waits for the number, that it starts and ends with the fight. All are 26 dots long, about as wide as a head.
A mark of a weakness the party never has. What is different with the party:

- *They leap, and the game hardly says so.* In a plain attack the game moves only the shadow along the ground; the leap over it is in the animation. A bar at the figure's place hung at the knees then. So for
  the party `HeadStep` looks where the head is, against where it was when the model was measured, and the bar goes along: in a leap, on a knee, in a lunge. A few units do not count (`BREATH`), or it would
  sway with every breath. The enemies' bars stay at their standing height, as before.
- *They kneel with few HP,* and can do so from the first picture on. So the measuring is done again once they stand upright. All three are about the same height, and get the same measure in every battle.
- *Who has fallen has no bar.* It empties while the last number is there, and goes when the body falls. A bar over somebody who lies there would hang in the air at the height of a head, and an empty one at each blow after
  that says nothing the body does not say; the window with the HP says 0 besides. It is also what the enemies' bars do. Revived, the bar is back with the green number, empty, and fills. Who has 0 HP and is
  saved by an accessory never lies there and keeps the bar.
- *The camera* stands behind them, and goes close. A bar keeps its length however large the figure is, stays inside the picture above and at the sides, and goes with who is out of the picture, as an enemy's does.
- *When two meet* the party's bar lies over an enemy's, and marks lie over both. Seen from the side by a boss the three stand close, and there their own bars cover each other in part, for a second or two.
- *A Guardian* takes the party off the stage, and the bars with them. They are back when it has gone.
- *"Formation"* puts them elsewhere at once, and the bars stand there in the next picture. At 60 fps the one picture between can have a bar halfway, as for an enemy who is put elsewhere.
- *At the end* they go when nobody is left to fight, before the poses of the winners, and when the party runs away.
- *One or two of them:* a bar for each who is there. The battles know only Rudy, Jack and Cecilia, in the scenes of the beginning too; no guest ever fights.

## The enemies' weaknesses

`--enemy-weakness=analyzed` or `always`, or "Enemy weakness" in the settings menu; off at first. A small mark at each enemy shows the element that hits it double: a mountain (earth), a drop (water), a flame (fire),
three lines that curl (wind), a zigzag (thunder), a star with four rays (holy) or a crescent (evil). After the way Octopath Traveler does it. The marks and the bars are two settings, and each may be on without the other.

`port/sys/hpbars.c` puts them on the picture together with the bars. So all that is said above of what lies over a bar, of fades, 60 fps, when they are there and that the game does not notice is true of the marks as well.

- *How they look:* `port/sys/weakmarks.c`. The game has no pictures of the elements to borrow: its rings and runes differ by colour or not at all. Ours are told apart by their shape, for those who cannot tell the colours, and lie on
  a round dark plate, for light ground. A mark is 11 of the console's dots across. At 1 x it is drawn by hand, dot for dot, and finer ones are worked out from circles and polygons.
- *Where:* at the left end of the bar. Without a bar it is as high, close to the middle of the head, but left of where the game's arrow comes: the mark is most wanted while the player chooses whom to hit. Always on the left, so that
  nobody has to look which of two neighbours it belongs to. At the left edge of the picture the bar moves up to 12 dots to the right for it.

**It says what the game reckons, and nothing else.** `Btl_ElementFactor` doubles a blow whose element is in `weakElements`, unless the enemy resists, absorbs or voids it as well; then that counts. `Enemies_WeakTo` says the same in
one line, and the command `weaknesses` of a script compares it with the game's own functions for every kind of monster on the disc. The game works the elements out anew after each command, and the marks go by that:

- *One at most.* Of the 222 kinds 152 have one weakness and 70 have none; nobody has two. The code has room for a row, for a mod could give a monster more.
- *What changes it:* only the spell Eraser, which takes all elements away for the rest of the battle; then the mark goes. Bosses cannot be hit by it.
- *No mark* with "Always" means that no element hits it double. It may still resist or absorb some: the marks do not tell that.
- *A blow with more than one element* can be less than double, when the enemy resists the other one.

**After Analyze:** for the kinds that the spell has told, as the bars (`seen.c`, one record for both), but from its last message on, "Weakness: ..", which comes a moment after the HP. That message names one element, and as there is never more than one it
tells all. Of a boss the spell says "????" there too, so no boss has a mark with this choice, only with "Always": 14 of the 46 have a weakness. Whoever analyzes an enemy for the first time after Eraser reads "None", and has the
mark from the next battle on.

*A "?" before the spell,* as in Octopath, is made but off: `weaknessAsks` in `hpbars.c`, `--weakness-asks` to try it. It stands at the enemies that have a weakness Analyze could still tell, and not at bosses. It would give away
which enemies have one.

## Idle in menus

In the original, party and monsters freeze as soon as the menu of a battle opens. The game goes on with everything else there, camera, lights and effects too; only `Btl_AnimateObjs`, which moves the
models, does nothing while `RUNF_MENU` is set. With `--idle-in-menus`, or "Idle in menus" in the settings menu, those who stand and wait go on breathing. The menus outside of battles stay as they are.

**Only the picture is another** (`port/game/idle.c`). The game's memory is at every moment what it is without the option, also while the menu is open, and so are the course, the sound and the save states:

- *Who:* a fighter that stands, has nothing to do and is in an animation that goes round and round. It gets a second set of parts, and the game's own `Btl_AnimateObj` moves that. So who has fallen, sleeps or is held in
  a pose stands still: `idle.py` compares, for every state, who moves in the menu with whom the game moves outside of it. (A monster that sleeps breathes in the original too.)
- *The picture:* the game draws its fighters as ever. Then its own `Btl_DrawObjs` draws them once more from copies, with the primitives in them, into two ordering tables of the port's. While the list is drawn, and only then, the entries of the
  game's tables lead there. Copies of all of them, for in one table they lie in between each other. There is room for 384 KB of models; the largest battle has 230. If a mod had more, one would see the game's own.
- *The way back:* there is none that one could see. When the menu closes, each goes on from where it stands, at the game's pace, for as long as the game leaves it in that animation. That ends when it does something or is hit, and the game cuts to that from any
  place of the waiting anyway. To run round to where the game has it would be some two seconds of hasty breathing after every menu, or a jump.
- *The pace* is the usual one while the menu is open, whatever "Battle Speed" says, as for all else in a menu; after it they go as fast as the battle.
- *What goes by the place* of a fighter and not by its pose stands as still as before: the arrow, numbers, bars and marks.
- *"60 fps":* a corner of a copy has the name of the game's own (`Idle_Home`), so `between.c` finds it again, also from the last picture before the menu to the first one in it.
- *A save state* does not have where they stand: after it they begin where the game has them.

It takes some 0.5 ms a picture on a desktop PC while somebody waits; off, nothing.

## The "255 item trick"

A command of the battle menu remembers the item and its place in the list. Whoever swaps two items later in the same turn changes the
list but not the commands. The item is then used, but one is taken from what lies in the old place now, also when nothing is left of that: a count
is one byte, and 0 - 1 = 255. With the fix (`port/game/itemfix.c`, off by default) the game's call of `Btl_UseItem` comes to
the port first, which looks up where the item is now.

**When none is left** the fix takes nothing, and the item still works: that is what the original does. Its menu does not give the last one away
twice (the second member sees a count of 0 and cannot choose it), and once a command is given nothing looks again whether any are left.

| way to use an item | can it go wrong in the original | with the fix |
|---|---|---|
| two members use an item, a third one swaps it with a single one | yes, the trick | right |
| Cecilia's Force Mystic, Jack's Double Attack | yes, the same way: all go through `Btl_UseItem` | right |
| a monster steals ("Pickpocket!") | it never takes from 0 itself, but after a swap it can take the single one in the old place, and the first user makes that 255 | right |
| Auto Battle | yes, without a swap: a member on Auto Battle chooses when their turn comes, and does not count the command of the member who was asked last. So the last one can go twice | both are healed, 0 left |
| outside battle, in shops, equipping | no: they look at the count at the moment itself | not touched |

With the fix off the game's own function is called as before.

## Fast forward

The game runs 2, 3 or 4 times as fast, and the music plays on as it was. Off by default. `port/sys/forward.c` says when it is on, `clock.c` does it.

**The button** switches it on and off: R3, the right stick pressed, or Tab on the keyboard. There is only this one way (user, 2026-12-25); until then a button could also be held for it.

**Not in battles** (user, 2026-12-25): "The speed of battles" is for that, and the same button changes it. What was switched on is on again after the battle.

So one row is enough for both: "Speed", one of the four that the port adds to "Controller Config." (see "The buttons, and Controller Config."). It is never dark: in a battle the button always works.

A button of the game that fast forward has does nothing else any more, except in the logos, films and the title, in the port's own menu and maps, and while the speed is
"Off". What R2, the first choice at first, does in the original:

| | R2 in the original | while it is fast forward's |
|---|---|---|
| lists: items, spells, equipment, shops | a page down (L2: a page up, L1 and R1: the member before and the next) | lost. Down goes line by line, faster when held |
| the field | nothing beyond the lists there | nothing lost |
| the editors for icon and window | one of the four shoulder buttons that all do the same | the other three do it |
| the way back to the title: Start, Select and all four | one of the six | works: with the other five held the game gets it |

**How.** Only the vertical blanks come faster. While it is on, the game's clock stands still as with `--fast`, and waiting for a blank takes a half, a third or
a quarter of the real time. So every frame has just the blanks it waits for. A machine that is too slow for the speed goes as
fast as it can: what it is behind is dropped, not made up for. When it is switched off the real clock takes over with
the next blank, at the same number.

| | at 2 to 4 x |
|---|---|
| music, voices of the disc | as always: they go by the samples made |
| sound effects | as always, but the game holds a sound for so many blanks, so long ones end sooner; fades of the music are shorter |
| pictures | the first of each real blank is shown, 60 a second; the others are not drawn |
| resolution | does not go down by itself meanwhile |
| the time played, in the save | the game counts blanks, so an hour at 4 x counts as four; so does the time until its screen saver. Left as it is: it is the time as the game lived it |
| the settings menu | the game stands still as always. What was switched on goes on afterwards |
| another window, Steam's overlay, a controller that goes | ends it; in a battle, where it rests, it is on again afterwards |
| the machine sleeps | goes on where it was, without a burst |

**The sign,** two small triangles in the upper right corner, is only in the picture for the screen (and in `--shot`), never in video memory.
When the small map has that corner, the sign is in the upper left one, whether the map is to be seen at the moment or not.

**At normal speed only.** These places keep time with the sound; the button does nothing there (`Program_IsPlayed`):
- the logos, the films and the title, which waits for the end of its track: the programs SCUS_946.08 and OPENING.EXE as a whole;
- the demonstration that the title starts.

What was looked at in the game itself, and goes faster:
- a script's wait -18 (`fld_script.c`): only until a track of the disc has *started*, a few frames;
- `Snd_StepXa`: ends a track, or begins it again, by the disc's place, which goes by the samples; it looks once a frame;
- `Snd_Tick`: fades, and how long an effect is held, by blanks: shorter, as in the table;
- `Snd_GetMusic` (`fld_player.c`) only compares numbers. Nothing else in main, the battle overlays or the maps' programs asks for a sound's progress.

**The same game.** A script at 4 x ends with the same memory, video memory and calls of the libraries as at 1 x, frame for frame, also by
the real clock. Only the sound driver's lists differ (`voiceSlots`, `voiceSfx`, `voiceFrames`, `sndTracks`): which voices the music leaves
free, and whether a track still plays, goes by the sound's clock. With `--fast` a blank at 4 x makes a quarter of its samples, so such a run is
repeatable too.

**Pictures that nobody sees are not drawn.** Which one will be shown is known only when it is complete, and the next one may be built on it. So the shapes of a picture are laid down as ever
("How the picture gets on the screen"), but at the end of the list they wait on (`Laid_EndList` in `port/sys/laid.c`). When the window takes the picture they are drawn. When the game clears it for its
next one, which it does with nearly every one, they are forgotten: their dots would be gone as well. That goes for the console's dots, the wider picture and the finer one.

- The game goes on loading textures meanwhile, and a picture that is drawn later needs them as they were. So what a load, a fill or a copy covers is kept, and changed back for the moment in which
  the picture is drawn. That is a few hundred dots in most frames (moving water, blinking lights); with more than 256000 all that waits is drawn first.
- A picture that takes textures from another one (the wipes, menus over a battle) is drawn before either changes.
- The picture that is shown is the same as without, and so is the video memory whenever somebody reads it, dot for dot (`cores.py`).

It goes by `Clock_Speed() > 1`: whatever lets the game run faster than the screen's pictures only has to say so there.

How fast 4 x really is (`cores.py speed`: by the real clock, in a window of 60 Hz, 16:10 with the strips filled). The Ryzen gets 4.00 by itself, before and after, so drawing was made
slower with `--slow`; twice is about a Steam Deck, whose own pace in the rest of the game this leaves out:

| in a battle | | 1 x | 2 x | 3 x | 4 x |
|---|---|---|---|---|---|
| drawing twice as slow | before | 4.0 | 4.0 | 2.8 | 2.2 |
| | now | 4.0 | 4.0 | 4.0 | 4.0 |
| three times as slow | before | 4.0 | 2.6 | 1.7 | 2.2, for it had gone down to 3 x |
| | now | 4.0 | 4.0 | 4.0 | 4.0, the same |

In the field it was 4.0 everywhere already. A picture that nobody sees costs 0.4 to 0.6 ms on the Ryzen, at every resolution: walking its list, and working its shapes out.

## The speed of battles

"Battle Speed" (user, 2026-12-25) lets battles go at 2, 3 or 4 times their speed, while their menus and messages keep their pace. At 1 x, the default, nothing is other than
in the original. `port/sys/battlespeed.c` has the button and the sign, `port/game/battlepace.c` knows when the player has something to choose or to read.

**How.** It is fast forward's clock (above): only the vertical blanks come sooner, so a battle goes frame by frame as it would have gone, and the music keeps its own pace.
Fast forward rests meanwhile. A battle has 30 pictures a second, so at 2 x it has 60 by itself: "60 fps" makes nothing up meanwhile, and goes on wherever the pace is the usual one.

**At the usual pace,** whatever the speed:

| | known by |
|---|---|
| the battle's menu: the ring, items, spells, ARMs, Fast Draws, Force, the formation, the status, and the choice of the target | `RUNF_MENU` |
| a text of the map's script, in a battle of the story, and a screen of its own (a name to be entered) | `RUNF_TEXTBOX`, `RUNF_SCREEN` |
| a message that waits for a button, or lets one close it: what was won, a new level, a skill mastered, a defeat | the box's `BOXF_HOLD` and `BOXF_SKIP` |
| a message that tells something: an ambush, what a spell did or did not do, who runs away, what was stolen | its text |
| the way into a battle and out of it, and everything outside battles | `RUNF_BATTLE`, `RUNF_WIPE` |

Everything else goes faster, and some messages with it: the names of skills, Force commands and Guardians, "A Critical Hit!!!" and "Counterattack!". The names are there in nearly every turn, over the skill itself:
at the usual pace a battle would be slow, fast and slow again. A name stays for 1.3 seconds in the original, 0.7 at 2 x, 0.4 at 3 x and 0.3 at 4 x. The other two stand over a blow, which would be in slow motion.

Nothing in a battle of this game goes by the player's timing: there is no wheel for the ARMs, whether one hits is a matter of random numbers.

**The button** goes to the next speed, 1, 2, 3, 4 and 1 again: R3, the right stick pressed, or Tab on the keyboard. It is fast forward's, which does nothing in a battle (user, 2026-12-25), so "Controller Config." has one row for both, "Speed".
- It changes the setting itself, and `settings.txt` with it. So the next battle has that speed too, and there are not two speeds to keep apart.
- It works in a battle only, its menus included. Elsewhere the button does what it always did; in a battle it does nothing else, unless it is the only one of an action of the game.
- With L3 it opens the port's menu, so a stick counts when it is let go and the other one was not pressed meanwhile.
- A `settings.txt` from before may have R3 for the maps. It is theirs then, and the speed has only its other one, until the player chooses.

**The sign,** "2x", "3x" or "4x", stands in the upper right corner for as long as a battle goes, also while its menu is open: it says what is set. After a change to 1 x that is there for a second and a quarter.
It makes way for a window in that corner. Like fast forward's two triangles it is only in the picture for the screen.

**1.5 x** was tried and left out. On a screen of 60 Hz two of three pictures stay for one blank and the third for two, fifteen times a second: walking and the camera stutter, which 30 pictures a second at an even pace
do not. (At 3 x every third picture is left out and at 4 x every second one, as with fast forward. At 90 Hz, on a Steam Deck with that screen, 1.5 x and 3 x are even.)

**The same battle.** Memory, video memory, log and length at the end, and at two moments before it, are the same at 1, 2, 3 and 4 x for the same input in the game's frames (`battlespeed.py course`). What differs:
- the sound driver's lists, as with fast forward;
- how often the game has to end a voice from the disc before it reads a file: the voice lasts as long as ever;
- after that, members of an effect that it never sets nor uses. It copies them from the stack, with what the last function left there.

A save state from the middle of a turn can be kept at one speed and taken up at another. The time played counts the game's frames, as with fast forward.

## Save states

The game saved at any moment, also in a battle, and loaded again there. The page "Save states" has an icon in the game's main menu, and is the second line of the menu behind F1. On the title and
where a save is chosen square opens it (see "The settings menu"). "Save new state" saves one. Of those that are there, the newest first, it shows a picture, the party as the game's own save screen does (each with a picture, the name the player gave,
and the level), the time played, the gella (or "In a battle") and the date. Cross on one offers "Load", "Overwrite" and "Delete"; the last two ask once more. Where no state can be saved, as on the title, the
cursor begins on the newest. There is room for 40.

**Quick save and quick load** (`port/sys/quicksave.c`). One state more, apart from the 40, that a button writes and a button takes up again, without a menu. On the page it is always the first, as "Quick save", and can be
loaded, overwritten and deleted there as any other.

- *The buttons* are two rows of "Controller Config.", with F5 and F9 on the keyboard and L3, the left stick pressed, for both. Only these two rows may have the same button. Such a one **saves** when it is let go within a third of a
  second, and **loads** when it is held for a second, while a bar in the corner fills. Let go in between it does nothing: whoever thinks better of loading must not lose the quick save that is there.
  A button in one of the rows only does its work at the press, however long it is held, a stick when it is let go. L3 and R3 together open the settings and do neither. What the maps or the speed have by an older
  `settings.txt` stays theirs, and the only button of an action of the game stays the game's.
- *A new one takes the place of the old one* without a question. The old file is there until the new one is whole; if it cannot be written the word is "Not saved:" with the reason, and the old one stays.
- *The words* are "Quick saved" (the file is there now), "Quick loaded", "No quick save", "Not now", for a second and a half. They and the bar stand in the lower right corner, above the names of the party in a battle; in the lower
  left one when the small map is there. They are only in the picture for the screen, never in a state.
- *Where it works* is where the page does: not in the logos, the films, on the title (loading works there), on the screens of the memory card and while a card is written. In a change of map or on the hidden way into a battle it waits for
  a second and a half at most, as the page does. Everything else is "Not now", with the reason in the log.
- *What needs a question is the page's.* A quick save that was made with other mods than are on now, that is damaged, or from a newer port is not loaded: "Look at the page Save states". There it says what is the matter, and with other mods asks. One
  of an older port is loaded as any other state.
- *No pause.* The game stands still for the copy, 1 to 2 ms. It is packed and written on a thread of its own. Fast forward and every speed of battles go on as they are; the speed is no part of a state.
- *The button that loaded* is not the game's until it is let go and pressed again; what else is held at that moment is as it was for the game, no new press.

**What a player has to know**

- **They are beside the saves of the memory card, not in place of them.** Keeping, taking up and throwing away never write to a card, and a card that has newer saves keeps them. What is saved
  at a seal after a state has been taken up goes to the card as it is now.
- **What RetroAchievements has counted so far** is in a state; taking one up earns nothing by itself.
- **Settings stay as they are now**: picture, sound, everything of the port's menu, and the buttons, also those of the game's own actions once the player has changed one. The original's own options (sound effects, cursor, its windows) are in the game's
  memory and in every ordinary save, so they are as they were at that moment.
- **What has been seen of the maps, and the trail, are as they were at that moment** too, as after loading a save.
- **Mods**: a state made with others than now is told and wants a second press; it is refused only when the files lay elsewhere on the disc then ("Mods").
- **They go on being good after an update**, and go from Linux to Windows and back: copy the file.
- **Not everywhere:** none over the logos, the films and the title, on the screens of the memory card, while a card is written, and in the moment of a change of map or on the hidden way into a battle:
  the page says why, or waits some pictures. One is taken up from everywhere, also from the title.
- One that was kept from the icon in the main menu begins with that menu open. With F1 it is not.

**The files** are `state-01.wastate` to `state-40.wastate`, and `quick.wastate`, in the folder `states` beside the memory cards (`--states=FOLDER`: another one; without a window there is none unless this names it), 1.9 to 2.0 MB each. They are
written as the cards are: beside their place, to the disk, then the name (`port/sys/statefile.c`). Who is in the party is not in the file's head: it is read from the game's memory in the state when the
cursor comes to it (some 10 ms), so states of older versions show it too. A file that is cut off, changed, of another disc or no state is said to be so, and left alone. So is one from a port
that is newer than the running one.

**How it works** (`port/sys/state.c`)

- *When.* `main`'s loop calls `VSync` once a picture, in the field, menus, scenes and battles alike. There nothing of the game's is on its stack that lasts, so a state needs no stack and no registers: taken up, the loop goes on as if
  it had just waited, with other memory. Only which of its two pictures it is at has to be the same; the running game waits one picture for that. From the title `WILDARMS.EXE` is started first.
- *What.* The console's 2 MB, its scratch pad and video memory, and 120 variables of our libraries and of the port, among them the sound chip with its music and echo, the geometry unit, where the disc is read, and
  the vertical blank it was at: 3.8 MB, kept in 1 ms and taken up in 3; packed and written in 15 to 18.
- *What not.* The cards, the settings, and all that only the port draws or notes for that: the finer and the wider picture, the pictures between of "60 fps", the corners they go by, the maps' pictures. Those begin
  anew. The last picture before stays on the screen until they have.
- *No address of ours is in one.* The program's functions stand in the game's memory by the console's addresses; the jumps over the game's own code are named by program and address, and made anew; no
  variable that is kept has a pointer to one of ours. Functions of the port that the game keeps, like a line of help, first go to a place in the console's memory.
- *By names.* Each file says beside its variables which belong to a state (`port/include/state.h`), or `port/stateless.txt` says why none does. **Linking fails when a variable is in neither**: whoever adds one has to say it.
- *Later versions.* `port/stateparts.txt` has every part that there ever was, with its version and size, and **linking fails when a part is not in there**. The message says what to do: a new part is written into the list
  (`make -C port state-parts`), and begins at its start value when a state lacks it; one that has changed gets the next version, and a function that makes it from the old one (`olderParts`). Never take a line out of that file.

**What cannot be the same.** Some effects of battles read variables that the game never sets, and get what is left on the stack ("A higher resolution"). A state does not have the stack's remains, so taking up
empties them: one state plays the same every time in one program. In another build or on the other system a few sprites of such an effect play longer or shorter. Nothing else differs.

## RetroAchievements

What the player does in the game counts for their account at retroachievements.org, in that site's casual mode ("softcore") only. Off by default, and then the port never touches the network: no thread, no
question, no file. A player has logged in at the real server (2026-12-25, on Windows); the tests have a server of their own (`port/tests/achieve.py`).

**What a player sees.** Two pages, apart at the user's wish (2026-12-25):

- "Achievements", an icon in the game's main menu and the first line of the settings menu: the list and nothing else, what is earned at the top, the last first, with the points, how far a count is, and the
  date. While nobody is logged in it says where that is done.
- "RetroAchievements", a line of the part "Settings", before "Mods": on or off; "Log in", with name and password; "Log out", pressed twice.
- Name and password are typed on a real keyboard, or on one that is drawn: the pad goes about, cross takes a letter, square takes the last one back, L1 and R1 lead to capitals and signs, START goes on, circle
  goes back. Ctrl+V pastes. The password is shown as stars, but for the letter typed last.
- What is earned is said over the picture for five seconds, "Achievement (5)" with its points and below that its title, one after another. The place is always the upper left (the user, 2026-12-25), beside the sign
  of fast forward, and beside the small map when that has this corner. In a battle it may lie over a skill's name for that long; while the battle's menu is open the message waits. The same box says how many are earned at the start, that the connection is gone, and that it is back.

**Rules** (https://docs.retroachievements.org/general/recomps-and-decomps, read on 2026-12-24 and again on 2026-12-25). Ports are welcome in casual mode without asking. Hardcore is switched off right after
`rc_client_create`, and nothing in the port turns it on; so there are no leaderboards either. The set is the original game's, found by the sum of the player's own disc. Only the name and their key ("token") are
kept, never the password. Every question carries a name of our own, `Holmcross/1.0.0 (Linux) rcheevos/12.5` or `(Windows)`, with nothing about the player or the machine in it. **They do not know that name yet**: until
the owner of the project tells them (a message to RAdmin on their site), a player gets a warning "Unknown Emulator", shown as a message and not as an achievement. Faults of achievements in this port are
reported to this project, not to them.

**What is where**

| | where | who sees it |
|---|---|---|
| on or off | `achievements = on` in `settings.txt`; `--achievements`, `--no-achievements` | |
| name and key | `achievements.txt` beside the settings; logging out removes it | the player's user only (mode 0600; on Windows the player's own folder). The key is as good as the password there |
| the password | nowhere: it goes to their login once and is wiped from memory | |
| what is earned | on their server | |
| how far a count is | in memory, and in a save state as a part of its own | |

Neither name, password nor key goes to the log, a report of a crash, a save state or a command line; nor does any text of the library or the server, for one of them could be in it. The log has numbers: "107 is earned".

**How it works**

- *The library* is rcheevos 12.5.0 (`rc_client`; MIT, https://github.com/RetroAchievements/rcheevos), as it is, in `port/rcheevos/` with its licence, which goes into the packages too. `port/sys/achieve.c` joins it to the port.
- *Moments.* It looks at the memory (`rc_client_do_frame`) after each vertical blank that the game gets, also at fast forward and in the scenes that the quick way into a battle does not show: those run, only
  faster. While the port's own menu or map holds the game it is told so (`rc_client_idle`). The slowest look in a test was 0.3 ms.
- *The disc's sum* is made by the library (`rc_hash`) from the image that is open, through the mods that are on: the boot program's path and bytes, without what the port puts over the game's code. It is not written in the code. The sum of our disc is
  known there, as game 11310, and is the only one of that game; that was looked up in their public list of all PlayStation sums (`dorequest.php?r=hashlibrary&c=12`), not asked for by name. The set has 154 achievements according to
  search results; the page itself refuses programs.
- *Save states* have how far each count is as the part `achievements`. Taking one up earns nothing: without that part, or with one that does not fit, all begin anew, and an achievement whose condition is already met has
  to see it unmet first.

**The network** (`port/sys/net.c`, `http.c`, `windows/http.c`). One thread asks, one question after another; the game takes the answers up at a blank. So a server that is slow costs no picture.

- *Linux:* the system's `curl` program, run by the port. The port is a 32-bit program, and a Steam Deck does not promise a 32-bit libcurl; a library for safe connections of our own would have to be
  kept up to date with each package. Address, name and what is sent go in through a pipe, never on the command line, which every user of a machine can read. `~/.curlrc` is left out (`-q`), and what Steam puts
  in a game's surroundings (`LD_PRELOAD`, `LD_LIBRARY_PATH`) too. SteamOS and nearly every desktop have curl; without it the page says so.
- *Windows:* WinHTTP, which is part of it.
- Certificates are looked at by both, and a bad one is refused. Plain `http` goes to this machine only, for the tests (`--achievements-server=`).

**Without a connection** the game plays as ever.

- *None at the start:* the port asks again after 5, 10, 20 seconds and so on, up to every two minutes. Until it is through, nothing can be earned: which there are only the server knows.
- *Gone in the middle:* what is earned is kept by the library, which tries again after 1, 2, 4 seconds and so on up to two minutes, and says how long ago it was.
- *Closing the game* gives what is on its way three seconds. **What has not arrived by then is lost**: the library keeps it only while the program runs. The log says so.
- *An answer that makes no sense* (the page of a hotel's network, half an answer, an error of the server) counts as none. The library alone would take some of them for a no.

**The memory it looks at.** They count the PlayStation's 2 MB from 0x000000 and the scratch pad from 0x200000 (`rc_consoles`), and the port has both at the console's own addresses. What is different here, at the end of a frame:

- *The same:* all of the game's variables (`gameState`, the flags, the units of a battle, the maps' scripts) lie at the original's addresses, for that is where the disc's programs have them, and pointers between them have the original's
  values. The library looks after every blank, as an emulator does. A battle and a walk of 900 frames end with the same memory, but for what the next points say.
- *The first 64 KB* belong to the console's own system, which the port does not have. A question for them gets no answer, and the library then counts the achievement as one that "cannot be earned here"; the list says so.
- *The top of the 2 MB:* the original has its stack there, from 0x801FFFFC down. Ours lies elsewhere, so nothing is ever written there. A condition on a variable of a function on the stack would never come true, or always.
- *The code* of the game: over the first instructions of each function is a jump to ours. Nobody has a reason to look there. A pointer to a function has the original's address where the disc's data
  holds it.
- *The sound driver's lists* (`voiceSlots`, `voiceSfx`, `voiceFrames`, `sndTracks`) go by the clock of our own sound: which voice has which effect, and to the frame when a track has ended, can differ. Which track plays does not.
- *Pointers in the lists of things to draw* are our own in places. Nobody looks there either.
- *Our options.* Measured with 900 frames of walking and a turn of a battle, each option alone: the wider picture, the resolution, the black strips, battles at 60, the button symbols, all the maps and the 255 item
  fix leave every word as it is without them, and so does no sound. Fast forward and the speed of battles change the sound driver's lists alone ("Fast forward"). "Battle transition: Fast" changes counters of time and the sound driver's lists, as the way there is shorter. Five words of an effect in
  a battle's working memory differ from run to run anyway: remains of a stack (see "A higher resolution").
- *What options change for the player,* and with that for conditions about it: with the 255 item fix the trick gives nothing; at fast forward and in faster battles the time played runs on faster; "Controller Config." is the game's own.
- *Save states* bring back memory of another moment, so a value can jump. The count of each condition is brought back with it.

Each achievement of the set uses addresses that only the server tells, to who is logged in. So whether one of them looks at such a place has not been seen; the 154 have to be played, or their addresses compared with this list by
somebody with an account.

## Mods

Changes of the game that somebody has made: other words, other music, a romhack, a translation. They are put over the player's disc while it is read; the disc image itself is never written to. The packages bring four to try, in their folder `modding`, and
none is in its place there. Without one that is on, nothing is between the game and its disc.

**Making one: [`MODDING.md`](MODDING.md)**, from the first mod in five minutes to all that a `mod.txt` can say. Here is what a player does, and how it works.

**What a player does.** Put the mod, one `.zip`, one file or one folder, into the folder `mods` beside the memory cards. That is all: the next time the game starts it is on, and a line at the top says so. The page "Mods" (F1, "Settings", "Mods")
makes that folder, says where it is, and lists the mods.

- One that is opened says what it is, by whom, and how much it changes. There it is switched off and on, and moved up or down when there are more.
- Below that stand **its own settings**, if its maker has given it any: which of the battles get other music, how strong a monster is. A sound can be listened to right there.
- Music and words change **at once**. What changes the disc counts **when the game begins anew**: at the next start, or at once by the line "Begin anew with this choice", pressed twice. It goes to the choice of a save. The game keeps what it
  has loaded in its memory (its program, the tables, the place of every file), so a change in the middle would be half of the old and half of the new.
- Some want **a disc of the player's own** from another game, for its music. The page names the one that is missing. Its image goes beside the mod, or into it.
- Where two change the same **the one further down wins**, and the page names the other one.
- A new one is not switched on by itself, and the line says why, when it changes the same as one that is on, when it brings a whole disc, or when there would be no more achievements with it. What the player has switched off stays off, also in a new version.
- One that cannot be used cannot be switched on, and the page says why. One that is on and is gone or changed for the worse at the next start is left out, and a box says so.

**What can be a mod**

| | what is read | how it is seen that it is for this disc |
|---|---|---|
| PPF 1 | all | nothing in it says so; see "check bytes" below |
| PPF 2 | the block of 1024 bytes, `FILE_ID.DIZ` | by the block. The size it gives is not held against it: images differ at their end |
| PPF 3 | the block, the undo data, `FILE_ID.DIZ` | by the block; and the bytes to undo it with have to be what is there, or what comes there |
| IPS | runs, and the shorter size at the end | nothing in it says so |
| xdelta, VCDIFF | version 3 as `xdelta3` writes it, also packed with LZMA | by the check sum of each part that changes something, and the size |
| a file, a folder | files by their names on the disc: `CDSTG.BIN` or `BIN/CDSTG.BIN`; patches for one file as `WILDARMS.EXE.ips` | |
| a folder `music` in it | sound files that play in place of the game's music: "Music of your own" | nothing on the disc changes |

A patch for the whole disc is for the raw image (2352 bytes a sector), as all emulators have it. In a folder of its own it may lie beside its maker's notes; several in one folder are several mods. A folder with files of
the disc is one mod, and so is one with a `mod.txt`, whatever is in it. A `.zip` is what a folder is ("A mod in one file" below); a `.7z` or `.rar` is said to be packed in a way that cannot be read.

- *IPS* has places of three bytes, so it reaches the first 16 MB: of a disc that is every program and `SYS` file, and the first sixth of the maps (`CDSTG.BIN`), but none of the battles; of
  a file nearly every one whole, and the first fifth of `CDSTG.BIN`. So it is best as a patch for one file, named after it.
- *Check bytes.* A tool that writes into a raw image also writes new sums for each sector it touches (EDC and ECC). The port does not need them and leaves them out, with sync and headers: they do not count
  as a change. But they tell something: a patch whose sums are all wrong with this disc's bytes was made for other ones. That is how a PPF 1 is recognised. One without sums cannot be, and a patch that
  only makes sense elsewhere may then be taken; the page can only say that it changes so many bytes.
- *A file that is longer* than the disc's gets a place behind the end of the disc, and the directory leads there. The game finds its files by name at the start, so that works; but it reads most of them by sizes in its own tables, so what
  is behind the original's end is mostly never read. *A shorter one* is good as long as nothing is missing that the game needs. *Films and speech* (`.STR`, `.IXA`) have to be raw copies, with 2352 or 2336 bytes a sector.
- *A patch that builds the disc anew*, with files in other places, works alone and not with others.

**What cannot work**

- **Machine code.** The game's code is compiled into the port from C, and the disc's is never run. So a mod that changes code would do nothing, or half of what it should, and is refused, with the name of the file on the disc where that is.
  the build writes down (`makenames.c`, in `port/names.txt`) which bytes of all 165 programs and overlays are functions, tables of a `switch` and other parts between them; the rest is the game's data. A word that leads to a function may be changed so that it leads to another
  one that the game has. One that leads anywhere else is new code. So a mod of numbers, texts, pictures, scripts, sound and films works, and one with new behaviour needs that behaviour written here.
- **What the port has in itself.** Some 160 short texts of the program are compiled in too, nearly all patterns such as `%4d`. On the screen one sees "OK?", "MISS!", "No" with a number, "O T D E ?" and
  "DEBUG MODE". They stay as they are; a mod that changes nothing else is refused, and otherwise the page says how many bytes do nothing.
- **Other discs.** The port plays the US disc. A patch for the European one, for the Japanese one or for another dump is refused where it can be seen (above).

**With the rest of the port**

- *Save states.* One that was made with other mods than now says so when it is picked, and wants a second press. It holds what the game had loaded, so the old mod's texts are there until they are loaded again; nothing breaks. It is refused
  only when the files lay elsewhere on the disc then ("Its mods had the files elsewhere"): the game has their places in its memory. States without mods are the same as before, byte for byte, and an older port reads them; one made with mods it calls newer than itself.
- *Memory cards* know nothing of mods. A save made with one loads without it. What a mod gives numbers of its own, such as an item, is then what the original has under that number.
- *RetroAchievements* gets the sum of the disc as it is with the mods, as an emulator would send it. That sum covers the program that starts first (`SCUS_946.08`) and its name, so a mod of the maps' texts or of
  `WILDARMS.EXE` keeps the set, and one of `SCUS_946.08` is a game they do not know. Their rules for changed games are theirs.
- *The maps for the player*, the number of treasures and what is in them are read through the mods, anew each time the program starts. What has been seen belongs to a save and stays; with a mod that builds a room
  differently the seen part is that of the old room.
- *Reports of a stop* name the mods that were on.

**How it works**

- *Pieces* (`port/sys/layer.c`). A mod becomes a list of pieces, each a place in the image, a length and where the bytes are: elsewhere in the disc image, in the mod's file, in memory, or one byte again and again. All the mods that are on become one list without overlaps.
  A read looks up its place there by halves. The list does not change while it is in use, so any thread may read, the sound's too. The mods' files stay open; nothing is copied, neither the disc nor a patch.
  Only bytes that are really different are kept.
- *What it costs.* With 41 571 pieces, all in the maps, a sector of the maps takes 1.0 microseconds instead of 0.55, and one elsewhere 0.1 more. To look a patch of that size over takes 70 ms, at the start and
  when the page opens.
- *xdelta* (`modvcdiff.c`, `unxz.c`). Such a patch describes the whole new image, 637 MB. The port does not make it: it reads the instructions once, and every "copy" that leaves bytes where they are is no
  change and costs nothing; one from elsewhere is a piece that points into the disc. So only what is new is in memory. The check sum covers the bytes made, so it can only be had by making them: that is done for the parts
  that change something, up to 64 MB. The second packing that `xdelta3` uses by default is LZMA (in the xz form), which `unxz.c` unpacks. The two others that it can (DJW, FGK) and tables of codes of one's own
  are refused with the advice to write it with `-S none`; nobody seems to use them.
- *Nothing in a mod's file is believed.* Every length and place is compared with what is there before it is used. There are at most 64 mods, 2 000 000 pieces and 192 MB of unpacked bytes for one.
- *The formats* are written from descriptions: RFC 3284 for VCDIFF, that of the xz format, `PPF3.txt` of PPF's makers, UniPatcher's page on IPS. No code of others is in it. For PPF 1 and 2 no such text was found, only
  what is commonly known of them, so those two want a try with a real patch first. xdelta was tried with what `xdelta3` itself writes.

**The choice** is in `mods.txt` beside the settings, a line for each, in the order: `on NAME` or `off NAME`, and below it a line for each choice within it. "All defaults" switches all of them off. `--mods=FOLDER` takes another folder, `--mod=NAME` (more than once: in that order) and
`--no-mods` count for one run and leave the file alone, and `--check-mods` prints of every mod what it is and why it cannot be used.

**What mods there are** (looked for on the web on 2026-12-25): no finished one for the US disc was found. The Spanish patch (number 2040 at romhacking.net) corrects the Spanish PAL disc. There is a tool that takes the texts out of the game's files and puts them back, with the
original's lengths (WA1Tools, https://github.com/cebix/wa1tools). What one makes with that is a set of changed files, which is why a folder of files is a mod here. So no mod of others has been tried yet: the tests make their own.

### A mod in one file

A `.zip` in the folder `mods` is read where it is (`zipfile.c`, `inflate.c`, both our own) and never unpacked as a whole. A folder around everything in it may be there or not. Everything that reads a mod goes through `modfiles.c`, which leads into a zip as
into a folder.

- *Patches and texts* are unpacked in memory when the mod is looked at.
- *Sounds that are only stored* are read from the zip as they play. *A packed one* is unpacked in memory first, so it may have 64 MB at most; an `.ogg` gets no smaller by packing anyway.
- *A disc image* of another game in it, packed or not, is gone through once for the files that the mod names; those are kept in `mods-cache` beside the folder `mods`. A packed one of 516 MB took 11 s on a PC. The page shows how far it is.
- *Refused*, each with a plain word: more than 2 GB or 10,000 files, a way that leads out of the zip, two files of one name, other packing than "deflate", a password, parts of a larger zip, and one whose list or sums are wrong.

### What a mod lets the player choose

`mod.txt` (`modtext.c`) says it, and `modpage.c` makes a page of it. `mods.txt` keeps each choice by the names of option and value, so a new version of a mod finds it again. What a choice does to the disc is part of the sum by which save states know their mods; music and words are not, for a state goes on well without them.
A word that a port does not know is passed over, so that a mod for a newer one still works; `needs` is there for when it does not.

### Other words in the texts

The line `text "Zepet" = "Gepetto"` of a `mod.txt` (`port/sys/modwords.c`, `port/game/words.c`). The rules for makers are in `MODDING.md`.

- *Nothing in the game's memory is changed.* The five functions of the game that draw a text get a changed copy of it for as long as the call lasts (`before.S`; without such a mod the game calls them directly). The text box types a letter a frame and keeps its place in the
  text of the script: that place is led over to the copy and back in every frame. So a save, a state and all that the game compares are as without the mod. A state from the middle of a word goes on with it or without it, wherever it was made; only the word that was half there
  is then half the one and half the other.
- *A name is the player's* when it is one of the characters', or stands in the game's tables other than on the disc: an ARM, a Fast Draw or a spell that was given a name.
- *Lines are broken anew* only where a word has changed, and only as far as needed. The box holds 32 letters in a line, which is also its room in the video memory. If a page gets more lines than the box shows, a wait for a button comes in.
- *Room.* A changed text may have 6000 letters; a longer one stays the game's. A printed line that would need more sprites than the frame has left stays as it is, too.

`translation-fixed` in `port/mods/` is such a mod: the game says "Holmcross" eight times and "Zepet" 42 times, all on the maps, and with the new words none of these places needs another line.

### Music of your own

A mod may bring sound files that play in place of pieces of the game's music: `MODDING.md`, "Music and sounds". Those it has nothing for stay the original's.

**What it does in the game.** It begins, stops, fades and pauses with the original's piece and is as loud as the game and the player want that one, in "Mono" too. Voices and effects go on over it. In fast forward and in fast
battles it keeps its pace, as the music always does. After a battle a map's tune begins again from its start, as the original's does.
A file gets none of the console's echo.

**How it works** (`port/sys/music.c`). The original's piece plays on, only nobody hears it: its voices are left out where the chip adds them up, and the disc's samples are put aside. So nothing in the course of the game can depend on a file: what it asks, waits for
and saves is the same to the last bit. `port/psyq/tune.c` makes a tune's name from its notes. A thread of its own (`musicfeed.c`) decodes 1.5 seconds ahead, so a slow disk or a busy machine makes no
picture late; with `--fast` it is waited for, and a run is the same every time. A minute of Ogg Vorbis takes 0.1 s to decode, and 0.2 MB while it plays. A save state gets a part with how far the file is, only while one plays: a state made without
the mod loads with it and the other way round, and the piece goes on where it was.

The files come from strangers. `soundfile.c` compares every length and place with what is there; Ogg Vorbis is read by stb_vorbis (`port/stb/`, MIT, by Sean Barrett), in a block of memory of a fixed size. `music.py hostile` gives them 25 000 damaged files, in a program
with the compiler's guards. FLAC was left out: a reader for it is 12 000 lines, and a WAV is the same to the bit.

### Music of Wild Arms 2

`port/mods/wild-arms-2-music/mod.txt` is an ordinary mod (`port/MODDING.md`): a list of the places where the music lies on the disc of Wild Arms 2, and of what the player can choose. There is nothing of that game in it. The music comes
from the player's own disc: the first one of the American release (`SCUS_944.84`), as the `.bin` of a BIN/CUE, beside the mod or in it. The port makes a piece from it when it is first wanted. We give away the list only: do not pass on
what is made with it.

The mod names 110 pieces: all music that was found on that disc. Its page has 25 lines to choose from: six for battles, four for the world map, five for towns, nine for dungeons, and the title. At first the ordinary battles and the two tunes of
bosses are the other game's, and the rest is "Original". A tune that is not named there stays this game's too: scenes, single battles, "all fallen", running away. Another choice is one line more in `mod.txt`, for all pieces have a name there.

    wildarms --mod-music="Music of Wild Arms 2:FOLDER"

writes them all as WAV files, 1.7 GB, to listen to.

**How it is known what plays where.** From that game's data, not from the ear. Its maps have scripts, as this game's have. One instruction loads a set of tunes, one starts a tune of it, and one before a battle says which set that battle has. The names
of the places are in a table, and what the people say stands beside the instructions. So for nearly every piece it is plain in which place or scene it is heard; where it is not, `mod.txt` says "fairly sure" or "a guess".
Which piece takes the place of which here is another matter: that is a matter of taste, and the reason why there is a choice. What the data say of it:

| in this game | from the other | |
|---|---|---|
| the usual battle, `tune-DCE85F3C` | its usual battle | both programs start it for every battle by chance |
| the bosses, `tune-B6F6509A` (23 battles) | its bosses: 42 of the battles that its scripts start | the most by far on both sides |
| the second tune for bosses, `tune-88FA5BEF` (14 battles) | the battles with the four of Cocytus | by its rank only |
| on foot, on the ship, in the air | on foot, in the Hovercraft, on Lombardia | the same use there |

The second disc of that game was not there to look at. Every set that a script asks for is on the first one, up to the names of the makers, so nothing seems to be missing.

**How that disc has its music.** As notes and instruments, in the formats of a later library of Sony's: 90 tunes in 177 sets for maps (`STG/STGMAP.BIN`), 13 sets for battles (`BTL/BATLSND.BIN`), three tunes that are always in memory
(`SYS/SYSSND.BIN`), the title, and one recorded track that nothing seems to ask for. Other recorded sound on it is voices and effects of battles. Films were left out.

**How it is made into sound** (`port/sys/othermusic.c`, `seqplay.c`). The port's own sound chip plays it (`port/sys/spu.c`), with the echo that game has, and a sequencer written after reading that game's: it counts and rounds as that one does. Every voice is
half as loud as there, since the sum is cut off now and then with all of it, and `loudness` makes up for that: each piece is as loud to the ear (ITU-R BS.1770) as the one it stands for.
The repeat is the tunes' own. A round begins with the echo of what came before, which is not the same the first time. So the part that repeats runs from where a round and the next have become the same.

`port/tests/othermusic.py` tests all this with tiny discs of a game that does not exist, and with the real one where there is one.

## Maps for the player

A small map in a corner while the party walks about, and on Select a large one: of the room, of all rooms of the place, or of the world. Both are off by default. What was found out about
all maps, and why it is as it is, is in `WISHLIST.md`.

**What it is drawn from** (`port/game/mapview.c`, which only reads). Everything is in memory for the game itself:

| on the map | from |
|---|---|
| the room | the map's rectangles (`fldMap.rects`), at whose edges the camera stops; the one the party is in is `currentRect` |
| a house in a town | an area (`fldMap.areas`), a room of its own: see "Houses" |
| the tiles | both layers, in the order the game draws them in; not a layer that moves by itself (clouds, mist) |
| the leader | place and direction, as the game keeps them |
| doors | actors without a picture that react to a touch and whose script has a `GoTo` on any of its ways |
| chests | actors that the game treats as chests (`ACTF_CHEST`); open ones by their flag (`actorDef_t.showFlag`), see below |
| hidden items | other actors with an item: in pots and crates, on shelves, lying about |
| Fast Draws | a list of the places where one is to be found (`drawPlaces` in `port/game/treasure.c`), see below |
| people | actors with a picture that turn to where they go, and those among the people's pictures that never move; animals are among them |

Nothing says how many rectangles a map has: the table ends where the map's next one begins. What lies behind it, read as a room, can be
thousands of tiles wide, so every room is held against the size of its map before anything is drawn. Reading a script does not
run it, so the map cannot know that a door is locked. A door is marked when it is a strip; a square one is a pit, a
switch or a teleporter as often as a way out, and is left out.

**Houses.** A house of a town is no rectangle but an area: its tiles lie at the side of the map, and when the party goes in the game copies them
over the town's, with whom and what is in it. 35 maps have areas, 292 of them all together. The maps show a house as a room like any other, always at the side where its own tiles are: what is over the
town at that moment (the leader, people, items, doors, what has been seen) is counted back to there, and what is under it comes from where the game keeps it meanwhile (`lzRing`).
So the town is the same from inside, and "seen" holds for each house by itself.
- A house is an area that a door leads into and that has a door of its own; the door into it has to be in a room, or in another house one can get into. The other areas are no places to
  go: another look of the same room (the lamps of map 40), or tiles that a script copies into the map for good.
- Adlehyde has three houses left over whose doors are in a quarter that no script puts into the town. They are not shown, and the two items in them not counted: 10, as in the later versions of the town.
- Down in a cellar the house still lies over the town, though the party is in a rectangle again, and the stairs lead to the place in the town under it. The map takes them for what they are.
- Floors that lie over the same spot of the town are rooms of their own, with a way between them.
- In a `.maps` file from before, a house that has been entered counts as a part of the town. It appears once the party has been in it again. The file is made as before.

**What it looks like** (`port/sys/mapdraw.c`). The player chooses:

| "Map style" | what it is |
|---|---|
| Game tiles (`tiles`, the default) | the game's own tiles, smaller, and in dark places up to 2.5 times as light |
| Silhouette (`flat`) | what one can walk on, as a shape in one colour with an edge |

The ground is found by walking from every door, from the leader and from every place where the party has stood, with the attributes that stop
them in the game. So a part that is only reached by a jump, a platform or a switch joins the ground once the party
has been there; until then it is missing from the silhouette. The tiles have no such fault. A third look, the tiles with
the rest darker, was taken out (user, 2026-12-25); its word `dark` in a file gives the tiles. `MapDraw` draws into a
buffer and does not know where that is shown, so a second screen can have it too.

**The marks**, the same in every look, each with its own line in the settings:

- the leader, a red arrow, and the doors, yellow bars: always;
- a chest that is still closed, a pink box with a lid; an open one, or one that never had anything in it, a grey box without its upper side;
- a hidden item that is still there, a blue diamond (the third choice of "Chests on maps"); one that has been taken has no mark;
- a place where the party can still learn a Fast Draw, two crossed blades of the same blue (with the hidden items);
- a person or an animal, a green dot. In all maps 716 actors count as such. One of them, in map 71, is a tile; dogs, monsters that
  stand about and the horse of map 2 are among them, chickens that can be lifted are not;
- the trail, white dots with a dark edge: see below.

Marks only show where the player has been able to see the place, or everywhere with whole rooms (below). A hidden actor has no mark, but for
the hidden items: most of those are actors without a picture, in front of the pot or the shelf that is a part of the map.

**Whole rooms** ("Minimap locations", `maprooms = whole`). All of the room is on both maps from the start, and what has not been seen is see-through:
half its own colour, half the darkened picture behind it. Doors, chests, hidden items and people in those parts are marked too, like the others: who asks for the whole room wants to
know where to go, and each kind of mark has its own line in the settings for who does not. What has been seen is noted
as ever, so one can go back to the other choice.

**Which chests there are** (`port/game/treasure.c`; `mapscript.c` reads the scripts). A chest has an item, or an amount of money (`actorDef_t.item` below -1), and a flag of the game that is set
when it is emptied. So the port knows of every chest of a map whether it is open, also of those in other rooms. Two things are not in that table and come from the kind's script:

- a chest without an item is empty: it gets the open mark from the start and is not counted (four in the Memory Temple, one in the Abyss). In Gemini's Corpse one like it gives a Fast Draw: a
  chest like any other;
- some hidden items have a number that is an amount of money, for the script adds it to the purse.

An actor without a script gives nothing, and is neither marked nor counted (the chests of map 3 in a version of the place that has none).

**The places with a Fast Draw** come with the hidden items. Only scripts give Fast Draws, and nothing in the data tells a place to be found from somebody to talk to. So all scripts that give one were
read, and the places are in a list: 20 on twelve maps, for nine Fast Draws. They are statues with a challenge, stones with a song, lamps to be lit, and spots where something happens to who has done the
right thing there. The mark is its own, not the diamond: often there is something to be done first, or Jack has to be in front, and who sees a diamond looks for a pot.
- It goes when the party has the Fast Draw, as a hint or mastered (`gameState.fastDraws`): that is right for any save. The songs and the lamps go one by one as well, by the flags their scripts set.
- A Fast Draw counts once with the hidden items, however many places it takes; "Chest contents" writes its name.
- Without a mark: the gust of wind in the Mountain Pass, which lies across the only way, the scenes in the Dragon Shrine and the Demon's Lab, the swordsman of Adlehyde who wants an item for his, and
  the pickpocket of Port Timney. The one of Gemini's Corpse is in a chest.

**The counter** ("Chest counter") says how many of the chests are open: on the small map in a strip at its edge, on the large one above it. With hidden items on the map they have a number of their own.
- It is of all rooms of the map, seen or not. In all of the game's places the chests are on one map, but for Malduke, which has them on four (25 chests); there the four are
  counted together, and the port reads the data of the other three from the disc. The other way round the six Elw Pyramids are one map: there each has a count of its own rooms. Other maps of one place are the same place at another time, with the same flags.
- It counts flags and not actors. In the Volcannon Trap eight chests share one: who opens one of them has emptied all. They are 21 on the map and 14 in the number.
- Ten chests of Adlehyde Castle are thanks, each for one of the townspeople brought to safety in the attack on the town. Those that will never come are not counted.
- What is there again at the next visit has no flag and is marked but not counted: three chests of the Ghost Ship and an animal in Surf Village.
- A place without chests has no counter.

**Shops and inns** ("Shops and inns"; `port/game/services.c` finds them, `port/sys/mapshops.c` draws them). Eight symbols: inn, items, weapons (and armour and accessories), Magic Guild, ARM
smith, who reloads the ARMs, a healer, a place to save. One is on the person, and one above each door that has to be gone through to get there. In six of the towns the one with the bullets
sits in the inn, so the inn's door has the bed and the bullets side by side.
- *Where it comes from.* No table says what a house is. But a script opens the screen of the shop (`MSCREEN_SHOP_BUY`), of the smith, the guild, the bullets and the card, and only an inn's calls
  `Map_RestParty`, a healer's `Map_CureParty`. A shop's kind is that of its goods: three things or more that are worn, three or more that are not, or both. Who only buys has no shop.
- *The story.* `mapscript.c` walks the scripts along the ways that the game's flags leave open now; what hangs on the player (an answer, money, who is in the party) goes both ways. So the marks of Surf
  Village go when it burns, those of Court Seim while its people are away, and in the ruins of Adlehyde the innkeeper is only a healer for a while. The people of a town share their scripts: each one puts a
  number into variable 0 and calls the same piece, so that variable and the calls are followed.
- *The doors.* Outside is the room with the ways to the world; every town has one. A door has the marks of those whom one can only reach through it. A town's doors to other maps have none: there is nothing but
  places to save (`shops.py beyond`). In a cave no door has a mark, or all of the way would be marked.
- *Visited and all.* "Visited" follows what has been seen (`seen.c`): the person has to have been in the picture, so an inn's door gets its bed once the party has been inside. "All" shows them on ground that is still
  dark as well, and the large map then shows so much more of the room that they are on it.
- *How they look.* 11 dots across, white in a coloured square, on every map and at every size of it, one dot of the console each: nothing else on the maps is a coloured square. The icons of the game's items were
  not taken, for of 16 dots across a small map has only room for one or two, and there is none for a bed. Where two lie on each other one goes aside. The large map's
  legend names them.
- *On the map of the world* the symbols of a town are in a row under its name, as they would be found there now, without the places to save, which nearly every town has. The maps behind the marks are read from the
  disc for it, a few in each picture, 24 ms all together on the test PC. The merchants who stand in the world itself have theirs where they stand, once the party has been near, also with "all" (user, 2026-12-26); with "Minimap locations" on whole all of them, as the names.
- *What it does not know.* Whether there is money enough, or the smith's part of the story is done. In Tarjon nobody reloads: a script for it is there, but the person is never put anywhere.

**What is in them** ("Chest contents", `port/sys/maplabels.c`) is written on the large map beside each closed chest and hidden item that is marked: the name of what it
gives, or the amount. A label takes the free place nearest to its mark, with a thin line to it, so that labels cover neither each other nor a mark.
An item that a scene gives (about 60 chests open with one) has no label.

**The trail** (`port/sys/trail.c`) is there so that one still knows after a battle where one came from. A step is a tile, and the last 32 are kept, about one
and a half times the width of the picture. 16, 32 and 64 were compared: 16 fade away inside the small map already; with 64 the dots
there are all nearly as light as the newest, so one no longer sees which end is which. The older a step the fainter, down to 40 of 100. The small map has every second one, for there they would touch. It begins at the door the party
came through and goes on through battles, menus and scenes, along with a scene that lets the party walk. A place walked over again has only the
newer step, so going to and fro makes no blot. A jump leaves a gap. Another room, a house, another map, a load or a new game begin it anew;
it is not kept with the save. On the world map a step is four tiles.

**Only what the player has seen.** A tile is on the map once it has been in the picture (a wider picture shows more). Unless whole rooms are chosen, how far a
room goes on is not told: the large map is as big as the part that has been seen, the small one lets the darkened picture show through.

**It is kept with the save** (`port/sys/seen.c`), in a file beside the memory card, `card1.mcd.maps` beside `card1.mcd`. The card itself stays as the game
makes it. The file has a part for each save, found by a sum over the save's own data, about a hundred bytes long. It is written when the
game saves, just before the card, and read when it loads. So:

- a save that is copied within the game, also to the other card, takes its maps along;
- a card without the file, from another emulator for instance, loads as ever, and the maps begin empty; a file without its card harms nothing;
- parts that no save on the card has are kept too, the newest 15, for a card may be swapped for an older one and back;
- a file that is damaged counts for nothing and the next save writes a new one; when it cannot be written the save itself goes on. The log says so;
- with the maps off nothing is noted, but what a save had is kept through the next one. The world is noted too, with either choice of "Locations on map".

**When** (`port/sys/minimap.c`). Only while the party walks about: `MapView_IsShown` looks at the game's own state, so there is none in battles
and on the way into them, menus, scripts, fades, a change of maps, and where a scene shows only a part of the picture. None in the programs
of the logos, films and the title, and no small one on the world map. The game puts a picture together
one frame before it is shown; the small map waits with it.

**The button** has one row more in "Controller Config.", "Map", with two places and any button (see there); at first it is Select. The row is dark
while both maps are off in the settings.

- *With the large map on* it opens and closes that. A button the open map has a use for itself (cross, circle, triangle, L1, R1) does not close it; Select always does. The line at the
  bottom shows the one that does. The small map is then there or not as its setting says.
- *With the large map off* it hides the small one and brings it back. That is for now only and is not kept: at the next start, after a change of the small map's setting, and when the large
  one is switched on, the map is there again. So nobody finds a map missing that the settings say is on.
- A button is taken from the game only where it does something: while the party walks about, and a map is on. In menus and battles it stays the game's.
- It is kept in `settings.txt`, not in the save. When an older save has the button for one of the game's actions as well, the map has it, unless it is the only one of that action.
  (Before 2026-12-24 any use from "Controller Config." went before the map.)
- For a day each map had buttons of its own (one for both: decided by the user, 2026-12-24). `largemapbutton` and `largemapbutton2` in a file still count, and get the new name when the
  button changes; `smallmapbutton` and `smallmapbutton2` do nothing and are left alone.
- With another of the six buttons that lead to the title held it is the game's, and over an open map two of the six no longer close it: the way there works from the map as well.

**Select** is the first choice because in the field the game reads it for five things only: the keys for finding faults (off), the letters over sleeping characters and
the time until the screen saver (any button counts), the way back to the title, with Start and all four shoulder buttons, and on the world map the
Magic Map (below).

Both open when the leader stands (`port/sys/pause.c`): who dashes or slides then gets no buttons for the third of a second it takes, which is
the stop of a dash button let go, and not a run that goes on by itself when the screen closes. On ice they wait for 45 frames at most.

While the large map is open the game stands still, as behind the settings menu; the direction pad moves a map that does not fit; its button, Select or circle
closes it, and the game does not see that press. Triangle leads to all rooms, cross opens the legend.

**The legend** (`port/sys/maplegend.c`; user, 2026-12-26) says what the signs on the large map mean: of the room, of all rooms and of the world. Cross opens and closes it on each of them.

- *What is in it.* Only what this map has now, each sign once and drawn by the same code as on the map: the party, doors, chests and what counts as one, people, the trail, ground not seen yet, places known and unknown,
  shops and inns, the green of a finished count, and "More map" when arrows at the edges say that it goes on. What the settings leave out is not in it.
- *It is closed at first* and stays as it was left, on every map, until the program ends. It is in no settings file and no save state (`STATE_OUT`).
- *It covers nothing.* The lines are below the map, which gets less height: a room is drawn smaller when it would not fit, the world keeps its place and size and loses its lower end. At 4:3 and 1 x the longest
  takes about a third of the picture.
- *On the world* the numbers of treasures come and go with it. Their room beside the names is always kept, so no name moves. It opens once the maps of all places have been read, some frames after the first opening.
- Before, cross closed the map of a room, chose a room among all of them (now triangle, as on the way there) and switched the numbers on the world on and off.

**All rooms** (`port/sys/maprooms.c`; `roomplan.c` says where each goes). The rooms of a dungeon do not fit together as they join, so this is a plan and
no map: the rooms beside each other, each where the ways to its neighbours are the shortest without covering another one, and lines from door to door. A door in
the upper wall has its room above it wherever that can be, but not always.

- The button shows the room first, and triangle all of them; a line at the bottom says so. Where to go in this room is what one asks most often, and for that nothing
  should come in between: it is one press to open and one to close, as before. With only one room to show the line has only the legend and the way out.
- The direction pad or the left stick goes from room to room. The chosen one has a white frame and bright ways, the one the party is in a red one. Triangle shows
  the chosen room close up, circle goes back, the map's button or Start closes everything.
- L1 and R1 change the size, up to four steps. It opens with all rooms in the picture; where that would be too small to see anything, larger and at the party's room.
- "Minimap locations" holds here too. Seen: only rooms the party has been in, each as far as it has been seen; a way to another room is not told. Whole: every room
  that a door leads to; those that are new to the player are darker and bluish.
- In a town the houses are around it, each near its door.
- The marks and the counters are those of the other maps. "Chest contents" writes what is in the chosen room in a line at the bottom: names beside the marks have no room here.
- The plan is worked out when it opens, a few milliseconds in each frame (35 rooms: 82 ms in all, the others less than half of that; Adlehyde with its 18 rooms: 5 to 10 ms), and so are the rooms drawn: until then
  they are empty frames. It comes from the doors' scripts, so it can show two rooms joined whose door is locked.

**The world** (`port/sys/mapworld.c`). The game has a map of its two worlds itself, the item Magic Map: a picture of 128 x 128 dots with a dot for each town that
the spell Teleport can go to. It opens from the item in the menu, and on the world map also by Select for a party that has the item. With the large map on, the
port's comes in its place, both ways (`before.S` leads the game's call of `Menu_EnterScreen` for that screen there); off, the game's comes as ever. Without the item there is none.
It is Select that the game has for this, whatever button the large map has; both open it then.

**"Early World Map"** (user, 2026-12-24: "Have world map before acquiring it") opens the port's map on the world map without the item. The party gets none: no item, no flag,
the same save (`largemaps.py world_early`). The rules below stay, so it shows what it would with the item: in a save of level 1 the two places that the party has been to. As with the item
all of the world's land and sea is there from the start, also where nobody can go yet.

- It is drawn from the world's own tiles, over the whole picture. L1 and R1 make it smaller and larger: the whole world, and 2, 4 and 8 dots of the
  original for a tile. The direction pad moves it, always at the same speed. Triangle brings it back to the party, at the size it has.
- It is one sheet and stops at the edges of its tiles, with arrows at the sides where it goes on (user, 2026-12-24). In the game Filgaia goes round there, Elw does not.
- The names are those the game shows when one stands in a place (actors with `ACTF_PLACE`, `placeNames`). Yellow ones are known: the game's own map would show
  them, or the party has been on a map of that name since the maps are on (`seen.c`). The others are there only with "Minimap locations" on whole, in grey, for they tell
  what is still to come. A place that the story has not put on the world yet is on neither.
- On the smallest size there is no room for 47 names: only the place nearest to the party has its own.
- The arrows at the edges stand in the middle, or beside it when a name or a mark is there: they cover nothing that is to be read.
- With "Chests on maps" on, how many treasures of each place the party has stands beside its name, see below.
- The world is always drawn as the game has it: "Map style" is for rooms. All of it is there, as on the game's own map; with "Locations on map" on explored (the user, 2026-12-25) only what the party has been
  near: as many tiles to each side as the picture shows on foot. That has nothing to do with the names, which "Minimap locations" rules. What was crossed before the port noted it cannot be known, so the land around
  every known place counts as explored.

**The treasures of each place** ("Items on world map", `port/game/mapplaces.c`). Beside a name on the map of the world is "3/12": as many as the counter of the maps would count there,
by the same rules and with the same code, in one number; hidden items and Fast Draws are in it only when those are marked. With everything found the name is green. A place without
treasures has only its name. The numbers are there while the legend is open (user, 2026-12-26). With "Chests
on maps" off there are none. It does not hang on "Chest counter": it has a switch of its own, and a player may well want only one of them.

- *Where it comes from.* The other maps are not in memory. They are read off the player's disc while the map is open, as many in a frame as go into 4 ms, and kept: all of them take
  10 ms on the test PC (90 on the Steam Deck), and 2 (6) at each later opening, for some depend on the story (below). Nearly always it is done before the page opens: while the party walks in the
  world one map is read in a frame. When it is not, the page shows its places without a name until then, for the names would move when the symbols come (user, 2026-12-26). No list of treasures is in the
  port, but for the places with a Fast Draw. How many the party has is looked up in the game's flags each time, so it is right for any save.
- *What belongs to a place:* what is behind its mark. That is the map its door leads to, and from there each map that a door, a shelf or a person leads on to, up to one that has a
  mark of its own. So Adlehyde has its castle and the Secret Passage, Curan Abbey the Sealed Library and De Le Metalica, Port Timney its
  harbour. The names of the maps do not tell that, the doors do. No treasure is in two places.
- *The same place at another time of the story* is a map of its own (Adlehyde has eight), nearly always with the same flags: a treasure counts once. Only the castle of Adlehyde
  gets ten chests more. There the script of the door is followed as the game would now, so the number is that of the castle the player would find, and it grows when the later one
  comes. Nothing announces that beforehand.
- *Places without a mark.* No door leads to Malduke and the Gate Generator from the world: only scenes bring the party there. And the teleporters of any Elw Pyramid now and then lead to the Abyss. They stand on a line of their own at the bottom, under
  the same condition as a name: the party has been there, or "Minimap locations" is on whole. What lies about in the world itself is on that line too, with the blue mark, when hidden
  items are marked.
- *What it tells.* The number is there where the name is. That a known place has more than the party has seen of it is told, as the counter does on the other maps, whose number is
  of all rooms, seen or not.
- *What it cannot know.* What has no flag is not counted, as ever: three chests of the Ghost Ship and an animal in Surf Village. Items that a person or a scene gives are no
  treasures here. And a number does not say whether what is missing can still be had: the Gate Generator, for one, is only on the way at one time of the story.

**The game stays the same.** The maps are drawn over the picture on its way to the screen, never into the game's memory or video memory.
`minimap.py` holds a field, menus, a walk and a battle with both on against the same without. (It found one word that was not the
same: `Fld_MapPtr` notes which data were asked for last. The port works that address out by itself now.) The memory card is the same as well.

**What it costs**: about 0.5 ms a frame at 1 x and 1.5 ms at 4 x, measured on the server. "Shops and inns" adds 0.03 ms in a town. The world, on the test PC at 16:10: 3 ms for each picture that moves at 3 x and 5 ms at
4 x, and 10 to 20 ms once, when it opens with the names and numbers of all 47 places, which look for room beside each other then; the legend takes 1 to 8 ms when it opens. All rooms, there too: up to 8 ms at 3 x and
10 ms at 4 x for the two to four pictures in which rooms are being drawn, then 1 to 3 ms for each step to another one. While nothing moves nothing is drawn. The room with
"Chest contents" is slow once, when it opens, while the names look for their places: 4 to 10 ms, and 23 ms where five chests stand close together (map 41).
The ground of the style "flat" was slow, for each dot asked all dots around it whether an edge is near: 9 to 38 ms for a large room at 3 x and 4 x on the test PC, at every step of the way when the map
moves. Now a quarter of a tile is asked once, only the dots beside a wall look around themselves, and the rows are shared out over the cores: 0.3 to 1.1 ms. 5700 drawings of 60 maps were compared, dot for dot the same.

**To look at it**: `port/pk port/tests/mapsheet.py` draws the rooms of every map in all looks (150 MB in `build/port/minimap/`); in a play `map SIZE NAME`
writes those of the map the party is on, `services FILE` what the people of all maps offer with the flags as they are, `maplook LOOK ALL` shows the maps in the game with all of the room, and `slowmaps 1` reads as slowly as a small machine.

## Sound

| file | what it is |
|---|---|
| `port/sys/spu.c` | the sound chip: 512 KB of samples, 24 voices, envelopes, the echo; written to by register |
| `port/sys/sound.c` | the clock: who asks for the next samples, the device, `--wav` |
| `port/sys/stream.c` | the disc's sound: finds the track's sectors and unpacks them (XA) |
| `port/sys/music.c`, `musicfeed.c`, `soundfile.c`, `modmusic.c` | a mod's sound files in place of the music, see "Music of your own"; the thread that decodes, the readers of WAV and Ogg Vorbis, and which file plays for which piece |
| `port/sys/musiclist.c`, `port/game/musiclist.c`, `port/psyq/tune.c`, `port/sys/musiclevels.c` | `--list-music`, the names of the tunes, and how loud each is |
| `port/sys/othermusic.c`, `seqplay.c`, `otherxa.c`, `makechip.c`, `otherimage.c` | music from the disc of another game, for a mod: finds a piece where its `mod.txt` says, plays its notes on a sound chip of its own, takes recorded sound out of a file; and the reader of such a disc |
| `port/psyq/libsnd.c`, `sequence.c` | the library: banks, tones, the choice of a voice, volumes; the player of sequences |

**The clocks.** The music's clock is the number of samples made, not the vertical blank. A tick of the sequencer comes every
735.735 samples (59.94 a second, as on the console), a sector of the disc every 294. The device asks for samples, 512 at a time (12
ms), on a thread of its own; when there is none, or it stops asking, the game's thread makes as many as time has passed. So
music goes on and ends with a slow game, without a device and with `--no-sound`. With `--fast` a vertical blank makes exactly its
own samples. `Sound_Lock` keeps the threads apart.

The game's own part, `Snd_Tick` (fades, the sound test), runs from its vertical blank as before.

Fast forward makes the game's vertical blanks faster and leaves all this alone; see there.

**How sure it is.** `port/pk port/tests/sound.py` checks in half a minute (its top says what each run is):
- `--sound-twins` runs the library's MIPS code in the interpreter of `port/sys/mips.c` for the same calls and ticks, and compares
  all registers of the 24 voices after each. Over the 118 maps that scripts lead to and the common sounds (`sound.py common map`,
  four minutes): 1.45 million calls, 2010 sounds and 352746 notes of 327 tunes, no difference.
- Two tracks of the disc are the same as a second unpacker in the test makes of the sectors (0.9999 alike, no drift).
- A tune's notes, read from its sequence, are found in the sound at their time and pitch.
- The chip itself has no original to compare with: it follows public descriptions of the hardware, and only ears can judge it.

**What differs from the console.**
- The chip's table for playing between two samples is not copied: a formula makes it, within 5 of 22963 where values are
  documented. The filter of the echo, 44100 to 22050, also comes from a formula, within 2 of 32768.
- The disc's 37800 samples a second become 44100 through a filter of the port's own; the drive has another.
- The disc seeks at once, so a track starts some tenths of a second earlier than from a real drive.
- Not there, because the game does not use it; most of it says so in the log when it is asked for: noise, voices that bend each
  other, main volumes that slide, the chip's interrupt, XA of 8 bits, and controllers that change a bank.

**What looks like a fault and is the original's.** The library sets a tune's volume with the bank that was used *last*, whichever
tune it is. Some tones have a place beyond the right side: their volume turns into a slide (maps 14, 35, 38, 45, 46, 55). A
track of the disc ends a second late, because the driver compares two ways to count sectors. The one track that repeats (the opening's
music) is silent for some seconds in between. Very loud moments of a battle are cut off (27 samples in 81 seconds). A sound
that starts again on the voice that still plays it cuts itself off with a small click.

**What to listen for on a real device**, with a save in a town:
1. Music in the town: no crackle, no stutter, also while the map changes or the window is dragged.
2. The menu: a click with every move; Options: "Sound" to mono and back, music and effects off and on.
3. Leaving a house, walking into a battle: the old music ends, the new one starts, no note hangs.
4. A battle: blows and spells come with their pictures (late is worse than soft: say so if they lag), the fanfare after winning.
5. The echo in a cave; a high, thin or dull sound that you remember differently (the formulas above).
6. A long stay: ten minutes of the same music, with the repeat in it.
7. Take the headphones out, or turn the device off and on: the game must go on, with sound or without.

## Films

`src/opening/movie_play.c` plays them, with the library's two halves: the streaming part of libcd puts the sectors of a picture
together (`port/psyq/film.c`), libpress unpacks its bits and makes dots of them (`libpress.c`).

**In step with the sound.** Pictures and sound lie side by side on the disc, 150 sectors a second, of which a picture takes ten:
four vertical blanks. The sound's clock says how many sectors have passed (`Stream_Sector`), but in jumps, for a sound device takes
its samples in lumps; pictures that follow it directly stay three blanks or five, and the film shakes (the Deck showed that,
2026-12-23). So the film has an even count of its own (`Place` in `film.c`), steered after the average of the sound's, and a picture
is due four blanks after the one before it. About one in 250 stays a blank shorter, to keep up with the sound. A slow
machine leaves pictures out instead of falling behind. `deck.py desk_film` measures it with lumps of 20, 100 and 300 ms.
With `--log=cd` every picture shown is a line with its sector and the disc's, and the end of a film gives the most and the least
distance, in which those lumps show as well.
The film's count takes 60 blanks for a second; fast forward does not touch the films and the title.

**What it costs.** About 1 ms a picture (2 ms in the ending) and 5 at most; 19 was the most on a processor shared with five programs
that never rest. There are 66 for each.

**How sure it is.**
- `--film-twins='\STR\WAOP.STR;1'` (and `WAEND`) unpacks every picture with the original's `DecDCTvlc` in the interpreter
  and with ours: 2021 and 4842 pictures, 115 million codes, no difference. The tables that the original gives the chip are the same.
- The chip (MDEC) has no original to compare with. Its calculation follows public descriptions, and four pictures of the
  film were compared with the recomp's: the same picture at the same number, 0.4 apart on average, at most 8 of 255. The
  last bit of its rounding is not known.
- The line of the publisher in the logos is the recomp's to the dot.

**What differs from the console.** The disc seeks at once, so the black moments while it reads are shorter or gone. Films of
version 3 are refused, and the 16-bit mode was never tried: this disc has only version 2 and 24 bits. The logos and the title are interlaced on the
console; here all 480 lines are shown at once.

## Pictures and films to show the port

`--record=FILE`, after `--fast`, writes what the screen shows to `FILE`, picture by picture, and the sound to `FILE.wav` (`port/sys/record.c`). In a script of the scripted player
`record FILE` begins a film and `record` ends it. With `--fast` time goes on by whole vertical blanks, so no picture is ever left out or shown twice, however slow the machine is, and two runs of a
script that differ only in what is on the screen can be laid side by side.

- A picture is a PPM of 4 x 4 dots for one of the console's (3 x 3 at 3 x), with all that the player sees: pages, signs, bars, the pictures between of "60 fps". The first one says how large all of them are.
- That is 300 MB a second at 16:9, so `FILE` should be a pipe: `mkfifo f; ffmpeg -framerate 60000/1001 -f image2pipe -c:v ppm -i f ... & build/port/wildarms --headless --fast --record=f ...`
- Fast forward and the speed of battles are in the film as the player sees them: the pictures in between are left out and the music keeps its pace.
- With a second screen (`--second=1240x1080 --second-screen`) its pictures go to `FILE.lower`, as many of them and each complete. The log says where a finger touches it and in which picture; `make.py` puts a light spot there.
- `along right 100 up 60` in a script walks as somebody with a pad does: each direction held without a gap, the next one pressed just before the last is let go. `walk` and `go` steer by single dots and look like it.
- `port/tests/record.py` looks whether all of that is so.

`port/media/make.py` makes the pictures and films of the page on GitHub: every scene is a script in `port/media/` with its options, listed in `scenes.py` under the headings of the text (`headings.py`). It needs
the image `wildarms-media` (`port/docker/Dockerfile.media`: the one of the tests with Debian's `ffmpeg`) and the memory cards in `build/port/cards`.

    docker build -t wildarms-media -f port/docker/Dockerfile.media port/docker
    LOOK=30 python3 port/media/make.py 07       # sheets of the films of heading 7, to choose from: build/port/media/work/
    JOBS=2 python3 port/media/make.py 07        # all of it: build/port/media/out/, a small film for a free account on GitHub beside each, and masters for a trailer
    python3 port/media/index.py build/port/media/out        # the page that shows them, index.html

The mod with the music of Wild Arms 2 is only in when `build/port/media-mods/wa2.zip` is there (with that game's disc); the film with that music goes to `for-you-only/`. The achievements are made up and come from the pretend server of the tests.

All of it is the game's: nothing of what comes out goes into git. After a change of the port the scenes of its heading are made again with one line.

## Tests

`--play=FILE` lets a scripted player press the buttons. Its commands are listed at the top of `port/sys/play.c`: it waits for
values in the game's memory by name (`until mapChange:s2 == 0`), walks to a place, makes pictures, and ends the
program with exit code 4 when something does not happen. Two commands play by themselves: `monkey N` presses anything,
`explore N` walks to the places it has been least, speaks to everybody, answers, fights. `go X Z` and `talk KIND` find a way to a place or an actor. With `--fast` a run is the same every
time. The tests need memory cards with saves; `saves.sh` runs a play from every save in a folder, on copies.

| in `port/tests/` | what it does |
|---|---|
| `load.play`, `loadall.play` | loads a save (`slot=N`); checks that its map comes up |
| `save.play`, `seal.play` | loads a save, saves it to another slot at the seal it stands on (`seal.play`: that part alone); then `port/tools/cards.py check` |
| `menus.play`, `options.play`, `editors.play` | every window of the main menu, every page of the options, the icon and window editor |
| `vehicle.play` | boards one of the three vehicles on the world map and rides |
| `goto.play`, `tour.sh` | brings the party to a map; visits all 248 entrances in the maps' scripts (needs `tools/dk make maps`) |
| `explore.play`, `monkey.play` | a long walk, or any buttons, from a save |
| `newgame.play` | a new game with one of the three characters, then the exploring player |
| `start.py` | the start of the game: logos, films, title, demonstration, every way back, in under a minute; its scripts are in `start/` |
| `deck.py` | the program on a player's machine: cards when the power goes, screens of other rates, sleep, controllers and sound devices that come and go, endings, the package; `deck_shim.c` plays the machine, `docker/Dockerfile.test` has a desktop |
| `resolution.py` | a higher resolution: the console's memories and the game's course are the same at every factor, flat pictures stay blocks, no seams, a slow machine, what it costs, a sheet to look at; nine minutes, most of them for measuring. `finer_test.c` is the part without the game: also shapes, loads, clears and textures that are pictures, by the thousand, drawn in bands and late against one after another |
| `widescreen.py` | a wider picture: the same course in scenes, at every save, every entrance of the maps, there also with the menu open, with every effect of the maps' programs and in 155 battles; the console's picture lies in the wide one dot for dot; no holes at the sides (what is black there is compared with 4:3 from further to the side), no seam where the old edge was in anything that lies over a map (`seams`), nor in a flight, whose sky has no line in it at any resolution (`flight`), no bar while a place on the world is entered or left (`doors`), whole figures while a scene moves the view (`pan`), the game's windows at their sides (`windows`); the strips above and below in the same ways (`filled_`), and that they show what the original shows there from a few steps further up or down; the window's shape, what it costs (`--all`: at every resolution), a sheet to look at; its scripts are in `widescreen/` |
| `zoom.py` | the field and the world map from nearer and farther: the same game in scenes, at an entrance of every map (`--all`: at every one), with the menu open, with the maps' effects; the original's dots lie in the other picture where they belong, and even; the steps, changing them from the menu, what it costs; a sheet to look at; with `BEFORE=FILE`, an older program, that nothing is another with it off; its script is in `zoom/`; a quarter of an hour |
| `buttons.py` | the button symbols: the same course and the same console memories with every set, both places in a picture with each, another set from the menu while they are on the screen, "Automatic" with controllers of all makes coming and going, Nintendo's by their letters and others by the places (needs the image with a desktop); the line on the title. And "Controller Config.": what a press does there, "Dash" along with the others, what is refused, older saves and states; 5700 random presses against the same rules told in Python; the port's pages and the game with the actions on other buttons. Sheets to look at; five minutes; its scripts are in `buttons/` |
| `quickbattle.py` | the quick way into a battle, picture by picture in every shape, the scene that is not shown (then every picture has to be the original's), also with every tenth group of monsters, and the battle after it; the "255 item trick" played with the buttons, the last item, the Force Mystic and a thief, each without the fix and with it; three sheets to look at; a minute; its scripts are in `quick/` |
| `hpbars.py` | the bars for the enemies' HP: in every shape one for each enemy, at its place in the game's memory and as full as that says, and nothing else in the picture is another; a blow picture by picture, that the bar never moves before the number is whole; none before a battle and after it; what Analyze has told, kept with a save and with a save state; the same game, sound and card with it as without; `sheet.png` to look at; the party's bars in the same ways, for three, two and one of them, in a leap, on a knee, after "Formation", fallen and revived, and with a state from before the blow; `sheet-party.png` for those; two minutes with `JOBS=6`; its scripts are in `hpbars/`, and `hpbars_test.c` is the part without the game |
| `weakness.py` | the marks of the enemies' weaknesses: for every kind of monster against the game's own arithmetic; each element, large and small ones and bosses in five shapes from 1 x to 4 x, with bars and without: each at its enemy, whole, and nothing else in the picture is another; every group of four or five; all settings beside all of the bars'; that the mark comes with the message of Analyze and not before, goes with Eraser, and stays away from bosses; before and after a battle, save states; the same game and sound; `sheet.png` and seven more to look at; three minutes with `JOBS=6`; its scripts are in `weakness/`, and the drawing without the game is in `hpbars_test.c` |
| `idle.py` | fighters that breathe in the menu: 27 battles, all windows and any buttons, off and on, the same to the byte at 420 moments, in the menus too; off, the same as an older program (`BEFORE=FILE`); in every eighth group of monsters (`ALL=1`: in all) they move; for every state of a unit who moves in the menu and whom the game moves outside of it; no jump when the menu closes; bars and marks stand still; save states; "60 fps"; other shapes; what it costs; `sheet.png` to look at; some ten minutes with `JOBS=6`; its scripts are in `idle/` |
| `touch.py` | buttons on the screen: where they are on 13 screens in three sizes and what any fingers do to them (`touch_test.c`, without the game); told fingers in the program's window: every button, two thumbs, the speed and the quick save; a controller that comes and goes, a remote control; the settings menu with a finger only; the same memory and the same window with them off or with a controller; pictures of three shapes to look at; its scripts are in `touch/` |
| `lower.py` | the second screen: the same game and the same pictures above with it; that it tells only what the settings tell, also after Analyze and with a save state from before it; its line in the settings menu; sizes from 320 x 320 to 2160 x 1920; that the arrow goes on in every frame of a walk by even steps, also where the map goes along; told fingers in a battle's ring, at targets and on the buttons, and those that have to do nothing; the bar: on the same dots on every page at six sizes, what is dark when, two taps that save and load and all that must not, the battery; the pace; with the image `wildarms-test` the window on a desktop. Three minutes with `JOBS=6`; its scripts in `lower/` show every kind of scene |
| `touchlists.py` | the large lists of the second screen: something chosen in every window by a finger and by the buttons gives the same commands, equipment, plan and order; the options that need a second tap; finger and buttons by turns, unusable options, a list that changes and a window that closes under a finger, a save state, a screen that goes and comes back; a picture of every window at six sizes, in `build/port/touchlists/`. A minute with `JOBS=4` |
| `mainmenu.py` | the main menu on the second screen: something done in every window of it by a finger and by the buttons gives the same party, items, skills and settings; what needs a second tap; finger and buttons by turns, "Trade", a save state, another size meanwhile; what stays above, with the pad alone; "Main menu" changed while it is open; every page at six sizes |
| `sixty.py` | battles at 60: `same`, the console's memories, sound, card and course with it and without, to the last bit, in 190 battles; `middle`, over all 1108 battles whether a dot of a picture between has a like one near it in one of its neighbours, the worst first; `sheets` to look at, each row a picture, the one between and the next; `time`; `late`, the same as `same` by the real clock, for pictures that come late; `pace` in a window at 60, 90 and 40 Hz and on slow machines, some of them like a Steam Deck; `ways`, into and out of late pictures: the settings menu, a state, fast forward, the end of a battle and the next one; `found`, how many shapes are found again |
| `cores.py` | pictures drawn by several cores, and in fast forward only when they are looked at: `scenes` and `battles`, a sum of every picture with one core, two, four and at 4 x, at every resolution, in every shape; `before`, the same pictures as another program makes; `speed`, how fast fast forward really is, also with drawing two and three times as slow |
| `forward.py` | fast forward: blanks a second at every speed, a tune sample for sample as without it, the same memory at the same frames, switching off, films and title, the buttons, whose R2 is when, its row in "Controller Config." and what is kept of them, the menu, focus and sleep, a machine that is too slow; two sheets to look at; some minutes (needs the image with a desktop for the keys); its scripts, and a test of the clock alone, are in `forward/` |
| `battlespeed.py` | the speed of battles: 26 battles of every kind, the same at 1, 2, 3 and 4 x to the byte (`ALL=1`: every tenth of the 1108), the button, in a battle and outside, its row in "Controller Config.", the sign in every shape, beside fast forward and "60 fps", save states, one from before this option, and by the real clock which parts go at which pace; `sheet.png` to look at; five minutes with `JOBS=6` (needs the image with a desktop for the last two); its scripts are in `battlespeed/` |
| `minimap.py` | the maps for the player: the arrow is where the leader is, the map shows what the picture shows (also after a door), nothing that has not been seen, or that see-through, the three looks, chests, people and the trail, on 116 maps every chest, hidden item and place with a Fast Draw with its contents and their number against the game's memory and scripts (needs `make maps`), the counter as it is drawn, the labels, what is kept with a save and what a damaged file does, every shape at 1 x and 4 x, gone where it should be, the same game with it as without, its buttons, with a large map and without, their row in "Controller Config."; a minute with `JOBS=8` (`port/pk env JOBS=8 ...`), else five; its scripts are in `minimap/` |
| `largemaps.py` | all rooms: each with a door has its place and covers no other, only those that have been seen, from one to the next, close up and back, the sizes; the houses of towns: the same plan, doors, items and town from outside, from inside and from the cellar; the map of the world on Select: the leader and the tiles are where they are in the game's picture, its edges and the way back to the party, the known places, no name over a place, by Select and by the item, and without the item by the option, with the same card afterwards; the number of treasures of each place against those in the memory of the game on all of its maps, with five sets of flags (needs `make maps`), before and after a chest is opened; the legend on every kind of map: closed at first, open, as it was left, each sign that the map has once and none that it has not, whole, in six shapes; the line at the bottom names no place too many; no arrow at an edge covers a name; after all of them the game goes on as if nothing had been; a good minute with `JOBS=4`; its scripts are in `largemaps/` |
| `shops.py` | the symbols for inns and shops: who offers what on all 127 maps, with five sets of flags, against a second reader of the scripts (needs `make maps`), the doors of every town, the one who reloads in each town that has one, three towns before and after something happens there, "visited" and "all", sizes, shapes and looks, each symbol in the legend once, the world, the same pictures as before without the option (`BEFORE=FILE`), the same game and the same save state with it; under a minute with `JOBS=8`; its scripts are in `shops/` |
| `mapsheet.py` | draws the rooms of every map, and sheets to look at; no test |
| `battle60.sh` | battles at 60 on a player's machine, in the real window at the game's pace, two minutes: pictures a second, how many of those between came in time, late or not at all, what they took, the processor's clock meanwhile. `battle60.sh pack` makes `build/port/wildarms-battle60.tar.gz` to take along |
| `speed.sh` | milliseconds a frame at each resolution (`ASPECT=16:9`: of a wider picture, `FACTORS=3`: at that one only), here or on another machine (`speed.sh pack`) |
| `settings.py` | the settings menu, the line that shows it on the title and at the saves, "Quit game", the icons in the main menu, its pages behind the entries of the Options window with the way on to the original's, and its file, in a minute; needs the image with a desktop for all of it; its scripts are in `settings/` |
| `achieve.py` | RetroAchievements against a server of our own on this machine (`achieve_server.py`), with a set made up for it: logging in with a wrong and a right password, earning once only, no connection at the start and in the middle, answers without sense, slow ones by the real clock, save states, name and password and key in no file; the game's memory is the same with it and without. With the real curl and a real keyboard where the image has them, and the program for Windows in the one with Wine. **No test asks the real server** |
| `mods.py` | mods, with patches made from the player's disc by the test itself (`patches.py`): the same change in seven forms gives the same game; patches that `xdelta3` wrote (image `wildarms-test`); refused ones with their reasons; longer files; the order; damaged files by the hundred thousand in a program with the compiler's guards (`mods_test.c`); the page and the game that begins anew; save states and achievements with them; with `BEFORE=FILE`, an older build, that without a mod all is as it was; the program for Windows in the image with Wine; some minutes |
| `modoptions.py` | what a mod lets the player choose: the page, each choice at once or at the next start, kept by name in a new version, a new mod on by itself, a `.zip` like a folder, the mistakes in `mod.txt` with their lines, the four mods of `port/mods/` |
| `words.py` | other words in the texts: the rules with 20 000 texts, the box and the menus in pictures, save states with and without the mod in all four ways, every place where the game says the two words of `translation-fixed`; `windows` and `wasm` for the other two programs |
| `modding.py` | `MODDING.md`: every example, line, command and message on the page as it stands there; two minutes |
| `music.py` | a mod's own music, with sound files made by the test: sample for sample over the seams, fades, tracks, a battle, the game's course the same with it and without, states either way, lists with faults, damaged files by the thousand, the page, the device; `windows` and `wasm` for the other two programs. Needs the image `wildarms-test` |
| `othermusic.py` | music from another game's disc, with tiny discs made by the test: pitch, length, seams, packed tunes, recorded sound, images in a `.zip`, damaged discs by the thousand; with the real disc (`WA2=FILE`) every piece of the mod. `windows` and `wasm` for the other two programs |
| `quicksave.py` | quick save and quick load: pressed, held and let go in between, buttons of their own and shared, held over the load; where they say "Not now"; replaced, not to be written, damaged, with other mods; in the middle of a turn at every speed; the page, the rows in "Controller Config.", the bar and the words in every shape; and by the clock that no picture comes later; a minute with JOBS=6; its scripts are in `quicksave/` |
| `record.py` | films of the game (`--record`): the same game with it and without, every picture there and the sound as long, that of a second screen, at 4 x and with "60 fps", in half a minute |
| `states.py` | save states: kept, played on, taken up and played again the same, picture by picture (`again`); the same in a program with all our addresses elsewhere (`other`, after `make -C port other`) and between Linux and Windows (`windows`, in the image with Wine) and between the 32-bit and the 64-bit program (`wasm`); damaged, foreign, older and newer files, with card and settings as they were (`files`); the page with one, two and three in the party, from the game and from the file (`look`); one every few seconds on a walk through every map (`maps`), in all 1108 battles (`battles`, a quarter of an hour) and in menus, a save, long walks and new games (`plays`); its scripts are in `states/` |
| `mac.sh`, `mac_app.sh` | the app for a Mac, as far as Linux can play it; see "On a Mac" |
| `wasm.py` | the 64-bit program against the 32-bit one, to the last bit: the start, films, a walk, 3 x and 16:9 in half a minute; with `map_`, `save_` and `battle_` every entrance, every save and all battles (image `wildarms-wasm`, after `make -C port zeroes`); see "64 bits" |
| `sound.py` | the sound, measured, in half a minute; its scripts are `commonsound`, `mapsound`, `tune`, `xa`, `loop`, `listen`, `menusound` |
| `windows.py` | the program for Windows against the one for Linux, to the last bit: films, maps, menus, a save, battles, and what the port puts into the game's pictures (the quick way into a battle, "Controller Config.", the map of the world). It says what to copy to a PC; `windows.py wine DIR` does it all here, with Wine, in a minute and a half: run that one after every change of the layout. `windows.py 64` does it with the 64-bit programs |
| `setup.sh`, `setup.py`, `setup_window.py`, `setup.ps1` | Setup: its window, a build in a bare container and on a real Windows, all that can go wrong, the checksums of its pictures, and what is in the downloads ("Setup") |
| `battles.py` | every action of a battle, every state, every group of monsters; see below |
| `rudy.play` | a new game with Rudy along the story: the mayor, the scene in his house, the world map, Berry Cave |

    port/pk port/tests/saves.sh port/tests/loadall.play                          # the folder is build/port/cards
    port/pk env LIMIT=300 port/tests/saves.sh port/tests/explore.play "" build/port/shots/explore seed=1,frames=10000
    port/pk python3 port/tools/compare.py sheet all.png 8 build/port/shots/explore/*.png

The command `settings EVERY [SEED]` opens the settings menu at random moments of any script, and changes the resolution, the picture's shape and the button symbols each time; the run
must end the same as without it.

**Battles.** `port/pk port/tests/battles.py` runs 1108 battles, eight at a time, in about ten minutes; `battles.py spell_2 guardian` only
those whose names begin so. Each is a script of `port/tests/battle/` with other numbers:

| names | what runs |
|---|---|
| `attack`, `defend`, `arm`, `draw`, `learn`, `spell`, `item`, `mystic`, `force`, `guardian`, `high`, `skill` (499) | one action each, a picture of its middle, then a plain attack to see that the battle goes on |
| `scene` (15) | the menu by its buttons through all its windows, formation, running away, Protector, counters, critical hits, Reflect, the eight elements, death and revival, what answers a blow, level up, defeat, the last blow by each kind of command |
| `state` (32) | three turns with every state of a unit on one of the party and a monster |
| `auto` (120) | the five Auto Battle plans against six groups, healthy, hurt, poor and both |
| `event` (22), `encounter` (420) | the battles that end in the map's script; every group of monsters there is: some turns and an end |

With `--sheets` it puts the pictures on sheets, with `--cover` it writes which code ran (`port/tools/cover.py report PROGRAM HITS... -l`
lists what never did), with `--resolution N` it draws finer (allow twice the time at 4), with `--aspect 16:9` wider, with `--twins N` it compares the handwritten drawing functions with the original.

**The handwritten functions.** `--twins=N` runs every Nth call of the six functions in `port/game/btl_blocks.c` twice: by a small
interpreter of the console's instructions (`port/sys/mips.c`) from `build/main.elf`, and by the C, from the same memory
(`port/sys/twins.c`).
All 0.6 million calls that were compared wrote the same words. Both use the port's geometry unit, so that one is not
tested by it.

**Long play.** In step 7 the exploring player walked 40,000 frames from each of the 63 saves (294 battles, 1037 talks, 51 maps),
the monkey 30,000 frames from each, and six new games ran for 60,000: no stop. Four windows ran at normal speed for 25 minutes: the
clock was right to the frame and the memory stayed below 24 MB.

**A new game** starts with each of the three characters. `rudy.play` gets through the village, over the world map and two halls into
Berry Cave, where it pulls a lever and lights a bomb. Beyond that the player loses a battle (at level 1, alone, and it only presses
cross); the game then goes back to the load screen, as it should. The bosses and the rest of the story have not been played.

**Not a fault of the port:** map 68 stops in `Sys_LzExpand` when it is started by hand. No script leads to it, and its own script
asks for a second sequence while the map has one: the offset is -1, an address the console would stop at as well.
A map started with the place of another one (`charStarts` with only the map changed) can show nothing but black.

| | step | done when |
|---|---|---|
| 1 | everything compiles and links; the program starts without a window | main's start-up and frame loop run, with a log of what is called: **done** (2026-12-23) |
| 2 | graphics and input: the primitives, video memory, a window, the controller; pictures of frames for tests | the first menu and the first map can be seen: **done** (2026-12-23); not tried on a real screen or controller |
| 3 | the field: map programs, scripts, menus; memory cards (from step 6) | every save loads, saving works, all maps, menus and vehicles run, a new game can be walked through: **done** (2026-12-23), except that a new game was only played by script as far as described under "Tests" |
| 4 | the battles and their overlays | every action and every group of monsters runs from start to end: **done** (2026-12-23); compared with the original by pictures: 23 actions, 7 backdrops, the states |
| 5 | sound: sequences, samples, streamed music | effects, sequences, echo, streamed music and voices, stereo and fades sound: **done** (2026-12-23) by measurement; nobody has listened yet |
| 6 | the start-up program, the title and the films | the whole game from the start, and back, any number of times: **done** (2026-12-23); the script command of the ending was run by hand in a save, not by playing the story to its end |
| 7 | the Deck: full screen, sharp picture, controls, a package to install | saves survive anything, sleep, screens and devices that change, a package that explains itself: **done** (2026-12-23) as far as it can be tested without a Deck; the list "What to try on a real Deck" is open |

Ideas for after that, all optional: `WISHLIST.md`.

## Layout

- `port/docker/`: the build image `wildarms-port` (GCC 12, 32-bit SDL2, and for `achieve.py` curl and openssl); `port/pk` runs a command in it. `Dockerfile.test` adds a
  desktop for `deck.py`, `Dockerfile.windows` the compiler for Windows, `Dockerfile.wine` Wine for `windows.py`, `Dockerfile.wasm` what the 64-bit program needs,
  `Dockerfile.zig` zig, for the one for Windows, `Dockerfile.test64` its desktop, `Dockerfile.mac` a compiler that knows a Mac, `Dockerfile.android` one that knows Android, `Dockerfile.apk` what makes and looks at an app, without Google's SDK.
- `port/android/`: what zig lacks for Android, made of Android's open source, SDL2 for it, the app (`app/`), the test of zig in an app (`zigtest/`), and what makes, checks and sends them; see "The app for Android".
- `port/names.txt`: where everything of the game lies in the console's memory ("Build and run").
- `port/layout.ld`: where the variables lie (decision 3).
- `port/include/psyq/`: the port's own headers in place of Sony's; its `README.md` says how to compare the two.
- `port/include/`: replacements for headers that hold MIPS assembly (`inline_c.h`, `stdarg.h`), `libgpu.h`, which looks at the addresses in tags, and `game.h`, included
  before every file of the game.
- `port/game/`: game functions that exist only as assembly, written in C (the battle's six drawing functions), and `fighter.c`,
  which gives the scripted player's orders in a battle; `scene.c`, what a battle's things are and how fast they move, for the pictures between; `sounds.c`, his sounds and tunes; `option.c`, the game's Options window with the pages of the settings in it; `mainmenu.c`, the port's two icons in its main menu; `controller.c`, "Controller Config." in the port's way, with the rows of the speed, of the maps and of quick save and load; `startscreens.c`, whether the title or the choice of a save is there;
  `quickwipe.c`, the quick way into a battle, `itemfix.c`, the fix of the "255 item trick", `idle.c`, fighters that go on waiting while a menu is open, `sides.c`, what lies beside the field in a wider picture, `zoom.c`, the field from nearer or farther, `backdrops.c`, the maps' own clouds and lights there, `maps.c`, effects and scripts of a map for tests, `mapplaces.c`, the treasures of the maps that the party is not in and which maps make up a place, `mapview.c`, what a map can be drawn from, `enemies.c`, where the monsters of a battle are, their HP and what lies over them, `battlepace.c`, whether the player has something to choose or to read in a battle, `treasure.c`, the chests and hidden items of a map, `services.c`, who has an inn, a shop and the like, `mapscript.c`, which reads scripts for all of them.
- `port/psyq/`: the library functions, a file per library; `raster.c` draws the primitives, `finer.c` draws them with more dots, `corners.c` keeps the fractions of
  their corners (`dots.h`: what the three share), `wide.c` puts everything a second time into a wider picture, `zoomed.c` the field there from nearer or farther, `sequence.c` plays the music,
  `middle.c` draws the picture between two of a battle's and `between.c` knows where its corners were before, `film.c` and `libpress.c` show the films.
- `port/sys/`: memory map, start, the change of programs (`program.c`), disc, overlays, clock, input, log, crash report, NULL (`lowmem.c`), pictures and PNG
  files (`screen.c`), the finer picture (`fine.c`), shapes that wait to be drawn (`laid.c`), work shared out over the cores (`rows.c`), the wider one (`stage.c`, and `before.S`, which gets in before a few functions of the game), the window (`window.c`), the memory cards' images (`card.c`), files written so that nothing is lost (`files.c`), save states (`state.c`, their files `statefile.c`, packed by `pack.c`, their page `statemenu.c`, quick save and quick load `quicksave.c`), the
  settings (`settings.c`) and their menu (`setmenu.c`), the line on the title and at the saves (`startline.c`), the player's buttons for the game's actions and what they are on the port's pages (`actions.c`), RetroAchievements (`achieve.c`, its page `achievemenu.c` with the drawn keyboard `typing.c`, its messages `achievemessage.c`, the questions `net.c` and `http.c`), the mods (`mods.c`, the page of all `modmenu.c` and that of one `modpage.c`, `mod.txt` in `modtext.c`, what is in one `modcontent.c`, its folder or `.zip` `modfiles.c` with `zipfile.c` and `inflate.c`, whether it can work `modcheck.c`, the readers `modppf.c`, `modips.c`, `modvcdiff.c` and `unxz.c`, `layer.c`, which `disc.c` reads through, what is made from another disc `modmade.c`, other words in `modwords.c`, and for makers `modmaker.c` with `--new-mod` and `discfiles.c` with `--disc-files`), the button symbols (`buttons.c`, their drawings in `buttonart.c`), fast forward (`forward.c`), the speed of battles (`battlespeed.c`), a stretch of the game that is not shown (`rush.c`), holding the game for the port's own screens (`pause.c`), the bars for the enemies' HP and the marks of their weaknesses (`hpbars.c`, the drawings in `weakmarks.c`), the maps for the player (`minimap.c`, the small one and when a large one opens; `largemap.c`, that of a room, `maprooms.c`, of all rooms, whose places are from `roomplan.c`, and `mapworld.c`, of the world, all three on `mappage.c`; all drawn by `mapdraw.c`; `maplabels.c`, the names on them; `mapshops.c`, the symbols for shops and inns; `maplegend.c`, the legend; `seen.c`, what has been seen, and its file; `trail.c`, the last steps; `mapsheet.c` writes them to files), the scripted player (`play.c`), the
  one that explores (`explore.c`), and some for tests: which code has run (`cover.c`), save states (`statetest.c`), pictures between beside their neighbours (`middletest.c`), the original beside the port (`twins.c` for drawing, `soundtwins.c`
  for sound, `filmtwins.c` for films, `mips.c` the interpreter of all three). The sound's files: see "Sound".
- `port/rcheevos/`: the library of RetroAchievements, not ours and unchanged (`PORT.txt` says which version, and what was left out).
- `port/stb/`: stb_vorbis, which reads Ogg Vorbis, not ours and unchanged as well (`PORT.txt`).
- `port/sys/windows/`: what Windows does differently; see "For Windows". Its icon is drawn by `port/tools/makeicon.py`.
- `port/wasm/`, `port/wasm.mk`: the 64-bit program; `inside/` is compiled for wasm like the rest of the port, `outside/` is what stands around the block; see "64 bits".
- `port/tests/`: what the players do, and the scripts that run them.
- `port/media/`: the pictures and films that show the port to people ("Pictures and films to show the port").
- `port/tools/`: `modtool`, which makes the names, the addresses and the function table; `wasmtool`, the same for the 64-bit program (`symbols.c`: how both read `port/names.txt`; `makenames.c` writes that list); `compare.py`, for pictures and
  memory dumps, and sheets of pictures; `stateparts.py`, which looks after `port/stateparts.txt`; `cards.py`, which lists, checks and compares memory cards; `wavcheck.c`, which measures sound files; `musiclevels.py`, which measures with it how loud each piece of the music is, for `port/sys/musiclevels.c`.
- `port/package/`: the packages for Linux and Windows (32 and 64 bits): SDL2, the script that brings it into Steam, the texts for the player, the licences; `mac/` and `make-mac.sh`: what a Mac makes its app with.
- `port/setup/`: Setup, which builds the game on a player's machine, and what makes its downloads ("Setup"); its image is `port/package/Dockerfile.setup`.
- `port/Makefile`: `port/pk make -C port`; output in `build/port/`.
