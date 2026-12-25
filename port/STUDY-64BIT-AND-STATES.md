# Study: a 64-bit port, and save states

Made on 2026-12-24, on top of the merge of `port/28-world-counts`. No feature was built. The experiments were thrown away; section 6 says
what they did and how to do them again.

How sure something is, is always said:
- **measured**: seen in a run or a compile for this study;
- **read**: from a source on the web or from the code (section 7);
- **guess**: a judgement. All hours are guesses; the port's lanes so far took 1 to 3 hours each.

**Since then (2026-12-25):** the save states are built, and the first step of "64 bits by wasm", the one that decides, is done: the whole game runs that way, without a window.
Section 9 says what came out, what was otherwise than guessed here, and what is left. `README.md`, "64 bits", says how it works.

## 1. Conclusions

1. **Save states can be made now.** They do not have to wait for 64 bits. A state kept in one build was taken up in another build and gave the
   same pictures, to the last dot, in the field (two saves), in the main menu, in a scene, in two battles and in a battle's menu.
2. **What makes that work is small.** The game asks for its next picture at one place in `main`. At that moment nothing of the game is under way
   on its stack. So a state needs no stack, no return addresses, and only a handful of function addresses, which can be written as numbers.
3. **Do not make the port "really" 64-bit** (pointers of 8 bytes). 80 structs would change, about 12,800 pointers in the programs on the disc no longer
   fit, and the game's memory would not be the PlayStation's any more. That memory is what states, RetroAchievements and the tests stand on.
4. **For the Mac and for phones: a 64-bit program in which the game keeps pointers of 4 bytes.** The way there is to compile the game to
   WebAssembly and turn that back into C (`wasm2c`). All of `WILDARMS.EXE` and our PlayStation library went that way and came out as object
   files for x86-64 and arm64. Nothing of it ran yet as a game.
5. **Mapping the console's addresses directly on Apple silicon is a dead end for us.** It needs a permission that Apple gives only to paid
   developer teams.
6. **Linux and Windows keep the 32-bit program.** It is the fastest to work on, it is tested, and nothing is gained there by 64 bits today.
7. **The order: save states, then 60 pictures a second, then the Mac.** None of the first two is thrown away by the last, if section 4's rules are kept.
8. **What a later 64-bit build will read:** the same states, because the game's memory stays the same. That is by design, not tried.

| | hours (guess) | when |
|---|---|---|
| Save states | 9 to 13, in 5 lanes | now |
| 60 pictures a second in battles | 6 to 10, in 3 or 4 lanes | next |
| 64-bit by wasm, headless on Linux | 8 to 14, in 4 or 5 lanes | when the Mac is wanted |
| the Mac program itself | 4 to 6 more | after that |
| Android | 6 to 10 more | after the Mac |

One thing to settle in the first lanes: after taking up a state in *another build*, one sound that was already playing differed in two of
the seven scenes, for 0.4 and 1.3 seconds. The pictures were the same. The cause was not found (section 3.4).

## 2. Can the port become 64-bit?

### 2.1 What in the port is 32-bit today

Read, in our own code.

| what | where | needs redoing for |
|---|---|---|
| console memory at 0x80000000, scratch pad at 0x1F800000, as they are | `port/sys/memory.c` | any system without free low addresses |
| each game global is an absolute address in GCC's assembly | `port/tools/modtool.c` | any other processor |
| each MIPS function's first 7 bytes are a jump in x86 code | `port/sys/modules.c` | any other processor |
| own stacks, `setjmp` and `longjmp` | `port/sys/context.S`, 106 lines | everything |
| functions of the game that the port takes over | `port/sys/before.S`, 114 lines | everything |
| reads at address 0, repaired by decoding the instruction | `port/sys/lowmem.c`, 96 lines | everything but wasm, where 0 is ordinary memory |
| primitives below 16 MB, because a tag holds 24 bits | `port/layout.ld` | nothing, if the game's memory is a block of its own |
| two SSE instructions, one `rep movsl` | `port/psyq/finer.c`, `port/game/sides.c` | other processors; a few lines |
| crash report, signals, the Windows layer | `port/sys/crash.c`, `port/sys/windows/` | each system, in part |

### 2.2 (a) Real 64-bit: pointers of 8 bytes

Measured with clang 19 over all 261 source files of the game.

| | number |
|---|---|
| structs of the game / of the SDK | 222 / 133 |
| structs that hold a pointer themselves | 80 (50 of the game), with 248 pointers |
| structs of another size, `long` kept at 4 bytes | 92 (61 of the game) |
| structs of another size, `long` 8 bytes as on Linux and the Mac | 175 (94 of the game) |
| pointer put in an integer that is too small | 42 places (`long` 8) or 400 (`long` 4) |
| integer turned into a pointer | 15 or 29 places |
| pointers of 4 bytes in the programs on the disc | about 12,800: main 5026, map programs 6293, other 1505 |

The last number counts words that look like a console address, in all sections; pointers in the maps' own data come on top of it.

Examples: `btlCtx_t` grows from 30,072 to 31,536 or 40,736 bytes, `fldActor_t` from 160 to 200, `btlUnit_t` from 472 to 536.

What that means:
- Each file of the disc that holds a pointer needs a reader that knows its layout. Today the game reads the disc's bytes as they are.
- Many globals lie at fixed distances from each other; those distances change.
- `src/` would need many `#ifdef PORT`, against rule 7 of the project.
- Memory is no longer the console's. RetroAchievements' conditions fail, states of the 32-bit port fail, and the tests can no longer compare memory.

**Hours: 40 or more. Risk: high, with faults that show only in one map or one battle. Advice: no.**

### 2.3 (b) A 64-bit program with pointers of 4 bytes, by the compiler

Measured: every file compiled for each target, 398 compiles (some files belong to several programs).

| target | failed | remark |
|---|---|---|
| x32 (gcc) | 0 | Linux on x86-64 only |
| arm64 `-mabi=ilp32` (gcc) | 0 | Linux only; no ordinary system has its libraries (read) |
| arm64_32 (clang, for watches) | 19 | Apple's watch only |
| wasm32 (clang) | 19 | |

The 19 are the same files each time. clang refuses missing return values and unlike function types; with four `-Wno-…` options all of `main` compiles. So **the game's C is
fine with 4-byte pointers on a 64-bit processor**. What fails is that no normal system offers it.

- **x32** (read): does not exist outside Linux, and most kernels have it switched off.
- **`__ptr32`**, a pointer of 4 bytes marked by hand. Measured on a small struct with a pointer to data and one to a function:

| | clang 19 | clang 22 |
|---|---|---|
| x86-64: Linux, Mac, Windows | works | works |
| arm64: Linux, Android, Mac, Windows; data | no: the struct has the wrong size | works |
| arm64: the call through such a pointer | no | **the compiler stops with an internal error** |

  It also *sign-extends*: 0x80104F08 becomes 0xFFFFFFFF80104F08, which no program can have. (`__uptr` is the word for the other way; not
  tested.) Each `*` in 222 structs and all code around it would need the mark, and the memory must still lie below 4 GB. **Advice: no.**
- **A pass of our own over the compiler's code** that adds a base to each access: possible, but `wasm2c` is exactly that and exists already (2.5).

### 2.4 (c) The console's addresses as they are, on 64-bit systems

| system | can we have 0x80000000? | how sure |
|---|---|---|
| Linux, Windows on x86-64 | yes | general knowledge; not tried for a 64-bit program without wasm |
| Mac with Apple silicon | only with a special permission | read |
| Android on arm64 | not certain: the system's own runtime uses the first 4 GB too, at places that vary | read, old sources |

About the Mac (read, in the source of its kernel and on Apple's forum):
- The kernel refuses an arm64 program whose first 4 GB are not blocked. A program with a smaller block is killed at the start.
- Since Xcode 27 there is a permission for compatibility layers (`com.apple.developer.cross-architecture-support`). It needs an app bundle
  and a profile of a *paid* developer team. Free accounts cannot get it, and it is hardly documented.
- macOS 27 is the last one that runs Intel programs in general. So neither the Windows program under Wine nor an Intel build for the Mac has a future.

Even with free addresses we would still need 4-byte pointers (2.3), 4-byte places for functions, stacks below 4 GB, and new assembly.
**Advice: no.** A base that is added to each address avoids all of it.

### 2.5 (d) Other ways to the Mac and to phones

| way | verdict | why |
|---|---|---|
| recompile our i386 program ahead of time | no | no ready tool; faults hard to find (guess) |
| recompile the MIPS code of the disc | no | that is another project; it loses every change we made in C |
| an emulator inside the program | no | not what this port is |
| **C → wasm32 → C → any processor** | **yes** | below |

**What wasm gives.** The game's pointers are 4 bytes, and its memory is one block that starts at 0. `wasm2c` writes C in which each access is
"the block's place + the address". That C compiles for any 64-bit processor.

Measured:

| step | result |
|---|---|
| `main`'s 89 files and the 17 of the library in `port/psyq`, to wasm | 106 of 106 |
| globals at the console's addresses, by a pass over the compiler's text (30 lines of Python) | links, 801,518 bytes |
| `wasm2c` | 9.2 MB of C |
| that C for x86-64 (clang) | 17 seconds, 1.6 MB |
| that C for arm64 (gcc) | 25 seconds, 1.4 MB |
| the address 0x80104F08 in such a block, just as the game has it | reads and writes right; 1.7 MB of real memory used |
| our drawing code by this way, on x86-64 and on arm64 (`qemu`) | the same pictures as each other, and on x86-64 the same as the 32-bit one |

So the console's addresses can stay as they are inside the block: 2 GB of address space, of which only the used pages cost memory.

**Speed of drawing**, 1500 polygons a picture, milliseconds a picture. The PC was shared, and the same program varied by a quarter between runs, so only large
differences count.

| | the console's size | 3 times as fine |
|---|---|---|
| gcc, 32-bit, as the port has it | 11 to 13 | 42 to 52 |
| clang, 64-bit | 11 | 37 |
| wasm with vector instructions | 16 | 54 |
| wasm without them | 15 | 120 |
| wasm with vectors, each access checked in code | 21 | 74 |

- The game's own work and the sound are small: about 1 of the 2 to 3 milliseconds a whole picture takes without a window. Twice as slow is no problem.
- Vector instructions are a must for the finer picture (`wasm2c` 1.0.34 has them, 1.0.32 stops on them).
- Better: the drawing stays native and gets the block's place. `raster.c` and `finer.c` read only the primitives and the picture memory.
  Then nothing is lost (guess).

**What has to be made for it:**

| what | how | how sure |
|---|---|---|
| calls through pointers | the disc's tables hold MIPS addresses, wasm wants a table number, and it stops when the function's type differs. So one own function that looks up the address, and `wasm2c`'s check replaced by it | guess |
| functions called with other arguments than they have | 7 in `main`: `Btl_GetUnitObj`, `Btl_PickAttack`, `Btl_PickSkill`, `Btl_ShowMessage`, `Menu_DrawTextBoxes`, `Sys_Print`, `func_800995D8`; each a small bridge | measured |
| the 164 other programs and overlays | the same pass, the names as `modtool` makes them now | guess |
| `setjmp`, the change of program | on the host's side: only `main` uses it | read |
| own stacks | wasm's stack is a variable; `SetSp` and the port's own stacks set it | guess |
| the border to `port/sys` | that stays native; each pointer that crosses it gets the block's place added | read |
| the sound's thread | it calls the sequencer inside the block, and needs its own stack variable there | guess |
| `before.S`, `context.S`, the jumps, `modtool` | gone, or done by the pass | guess |
| reads at address 0 | nothing: 0 is ordinary memory in the block | read |

**What Linux and Windows lose:** nothing, if they keep the 32-bit program. The price is two ways to build. Both must stay in the tests.

**How the tests prove it.** The 32-bit program is the answer key. The same scripted players run in both, headless, and after each picture the picture
memory, the console's memory and the sound must be the same. Memory may differ only in the 1849 jumps and in the leftovers of section 3.3. The suites are there: `battles.py` (1108
battles), `tour.sh` (all maps), `saves.sh` (63 saves), `sound.py`, `widescreen.py`, `resolution.py`.

### 2.6 When

- Not before the save states. They do not need it.
- When a Mac or phone program is really wanted. It brings the Linux and Windows player nothing.
- The step that decides is the first: `main` by wasm, headless on Linux, to the title and into the field. That takes 4 to 6 hours. If it fails, no more than that is lost.

## 3. Save states

### 3.1 The moment

Read, and then proved by the experiment.

- In `WILDARMS.EXE` the loop in `main` calls `VSync` once a picture, in the field, menus, scenes and battles alike. At that call the game's
  stack holds only `main`'s own few variables, which the next round sets again.
- So **both keeping and taking up happen there**, in our own `VSync`. A press waits for it, at most two pictures.
- Not possible: in the boot, the title, the films, the memory card's screens (they have loops of their own). From the title, the port first starts the game program and
  then takes the state up at the first round of its loop. The experiment did just that: it took up from the card's screen.

What else runs then, and what to do about it:

| what | what to do |
|---|---|
| the sound's thread | hold its lock (`Sound_Lock`) |
| the window's thread | nothing; it shows the last picture |
| reads of the disc | none under way: they are done at once. Music from the disc is known by its sector |
| a memory card being written | refuse, or wait: `Card_IsBusy` |
| the quick, hidden start of a battle; the picture beside the picture | refuse (`rushing`, `sidesRunning`) |
| the port's own menu | it stands still in `VSync` already; a good place for the page |

### 3.2 What is in a state

Measured: 233 parts, 14.9 MB in memory, 1.52 MB packed. Keeping took 6 to 14 milliseconds, taking up about 10. Packing is not in that; it can be done after the picture.

| part | size | remark |
|---|---|---|
| the console's memory | 2 MB | with program, overlays and all game data |
| scratch pad | 1 KB | |
| picture memory | 2 MB | with the wider picture's rows |
| sound chip's memory | 512 KB | |
| sound chip, stream and clock of the sound | 70 KB | `voices`, `regs`, `volumes`, echo; `made`, `ticks`, `parts`; the stream's place |
| our PlayStation library | 224 KB | GTE, `libsnd` and its sequencer, `libcd`, `libetc`, `libgpu`, events, random numbers |
| native variables of the game's units | small | 14 variables in 5 files |
| large buffers | 9.4 MB | notes of the corners (8 MB), which each picture makes anew; can probably stay out (guess) |
| the clock | a few words | only as a distance: `Clock_Hold` has the way to let time stand still |
| in a real one also | 260 KB | which program runs; the party's trail; the seen parts of maps; a copy of both cards |

**Not** in it: settings, the window, the finer picture (made anew), the player's cards on the disc (never written by a state).

### 3.3 Addresses of our program in a state

Measured by building the port twice, the second time with some thousand bytes put before everything, and comparing the memory at the same picture.

| words of the 2 MB that differ | field, scene | battle | battle's menu |
|---|---|---|---|
| jumps at the start of MIPS functions | 1823 | 1841 | 1849 |
| the return address in `main`'s `setjmp` | 1 | 1 | 1 |
| real pointers to functions | 0 | 3 | 3 |
| leftovers: old return addresses that the game copied and never uses | 0 | 15 | 46 |

- The three are the state, the monsters' and the party's handler of the battle. In all, the game takes the address of 63 functions in C, almost all for effects of battles. They can
  appear in a battle's memory at other moments.
- In the native variables: four callbacks (disc, vertical blank, drawing, the sequencer's tick) and three pointers to data of our own.
- **Searching for addresses does not work.** 16,700 to 24,500 words look like one and are ordinary data. A first try that replaced them broke the state.

What to do, each done in the experiment and working:
1. **Jumps:** find them by their function. In the experiment by name; in the real one the port writes them anew from its own table for each loaded program.
2. **The 63 functions:** `modtool` writes the function's *console* address in our code instead of ours. The jump there leads on to it. Then no
   address of our program enters the game's memory at all. Pictures and sound stayed the same as before in the field, a battle and a battle's menu.
3. **Callbacks:** as a number in a fixed list.
4. **`main`'s `setjmp`** and its stack: those of the running program stay.
5. **Our pointers to data:** those of the running program stay.

### 3.4 The experiments

**Keep and take up in one run.** The buttons were noted the first time and given again the second time.

| scene | pictures after it | picture memory | sound | console memory |
|---|---|---|---|---|
| field | 600 | same | same | same |
| field, another save | 600 | same | same | same |
| main menu | 300 | same | same | same |
| battle's menu | 300 | same | same | same |
| scene | 600 | same | same | same |
| battle | 900 | same | same | 8 to 24 words differ |
| another battle | 800 | same | same | about 24 words differ |

"Same" is each byte of each picture and of up to 5.3 MB of sound. The words that differ are leftovers: fields of an effect that the game never sets.

**Keep in one build, take up in another.** The other build was at the card's screen when it took the state.

| scene | pictures | picture memory | sound | console memory |
|---|---|---|---|---|
| field, the same with another save, main menu | 600, 600, 300 | same | same | same |
| scene | 600 | same | same | same (with an earlier version of the experiment) |
| battle | 900 | same | same | leftovers |
| another battle | 800 | same | **40 pictures differ**: from 0.05 to 1.3 s after it | leftovers |
| battle's menu | 300 | same | **14 pictures differ**: from 0.03 to 0.5 s after it | leftovers |

"Same" for the sound leaves out the picture during which the state is taken up. Memory is compared without the jumps and `main`'s `setjmp`.

What was learnt on the way:
- The first wait after taking up must use the state's own `vsyncMode`. With the one of the running program the sound was one vertical blank off for the whole battle.
- Without step 2 of section 3.3 a battle stopped at once: a pointer led into the old build.
- The experiment's own work must not touch the game's stack: the game copies what lies there.

**The open question.** In the last two rows one sound that was already playing sounds different until it ends. All 233 parts were compared right after taking up: they were the same but for
the pointers named above. Copying the old stack's leftovers changed nothing. So something outside the list matters, in `port/sys` or on another stack. In one run it does not show.
It is the first thing for lane 2; the way to find it is to compare all other variables of `port/sys` in both programs.

### 3.5 States and other builds, systems and processors

| from → to | will it work? | how sure |
|---|---|---|
| same build | yes | measured |
| a newer build of the same system | yes, but for the sound above | measured, with moved addresses; not with changed variables |
| Linux ↔ Windows | should: same sizes and layout, both compiled by GCC with 32 bits. The parts must go by name, not by place | guess |
| 32-bit → wasm, x86-64 or arm64 | should: same memory, same sizes. The jumps are left out of a state and made anew | guess |
| 32-bit → real 64-bit | no | measured (sizes) |

When a later build changes a variable of our library, its part has another size or version. Rule: each part has a name, a version and a size. An unknown
part is left out. A part of another version gets a small function that turns the old into the new, or the state is refused with a clear message.
As a last way back **each state also holds an ordinary save**, made by the game's own code where the game allows it, and the last one of the card where not.

**Built** (2026-12-25; `README.md`, "Save states"). What came out otherwise than thought here: the sound of another build is the same to the last sample (the weights of the music
from the disc are now made at the start), Linux and Windows read each other's, and there is no copy of the cards and no ordinary save in a state (`WISHLIST.md` says why).

### 3.6 The recommended design

1. **At `main`'s `VSync` only**, for both ways.
2. **A list of named parts.** Each file of `port/sys` and `port/psyq` says itself which of its variables belong to a state, with a version.
3. **No address of ours in a state.** Functions of the game are named by their console address everywhere; jumps are blanked when keeping and
   written anew when taking up; callbacks are numbers.
4. **The clock goes on from where it was**, by `Clock_Hold`'s way.
5. **An ordinary save and a small picture beside it.**
6. The file starts with: a mark, the version, the disc's fingerprint, the build. It is packed, and written to a new file that then takes the old one's name.

Other ways that were weighed:

| way | why not |
|---|---|
| copy everything of our program | dies with each new build |
| variables at fixed places | hard to keep up, helps nothing against changed sizes, different on Windows |
| translate all pointers by the names in the program | needs both programs' lists of names; cannot tell a pointer from data |
| only ordinary saves | not at any moment, not in a battle |

## 4. The order

**Save states first, now.** Nothing of it is thrown away by a later 64-bit build, if these rules hold:
- a part holds no pointer of ours, only numbers;
- a part has fixed sizes (`int`, `short`, no `long`, no pointer inside a struct);
- jumps never go into the file.

The third point of the design (3.6) (functions by console address) is even a step that the wasm way needs too.

**60 pictures a second next.** It can be made now as well. It is plain C beside `libgpu`, and works on the lists of primitives. By wasm it either goes along or stays native
with the drawing. It has two ties to the states: the picture before is dropped after taking up, and its history does not go into a state. That is why states come first: then
it is clear from the start what may not be forgotten. In return a state gives this lane a test: the same battle, from the same moment, again and again.

**The Mac last.** By then the states help there too: a state from the 32-bit program, taken up in the new one, is the shortest way to a hard scene.

## 5. The plan

Hours are guesses.

### Save states

| lane | what | tests | hours |
|---|---|---|---|
| S1 | functions by console address in `modtool`; the list of parts; keep and take up in memory, in one run; a command for the scripted player | new `tests/states.py`: the seven scenes of section 3.4's first table; the whole battle suite must be as before | 2 to 3 |
| S2 | **the open sound** (3.4); the file; jumps and callbacks as numbers; from the title and other programs; another build | the same scenes, with a second build that has moved addresses | 2 to 3 |
| S3 | Linux ↔ Windows; cards, trail, seen maps; refusals; versions of parts; damaged and foreign files | states of Linux in the Windows program and back; the player's cards byte for byte the same afterwards; cut and changed files | 2 |
| S4 | the page "Save states": list, pictures, questions, both menus; the ordinary save beside it | pictures of the page; keep, throw away, write over; go on from the ordinary save | 2 to 3 |
| S5 | a long run: a state every some seconds through the tour, the battles and the scenes, on the Deck too | everything the same after each | 1 to 2 |

### 60 pictures a second

| lane | what | hours |
|---|---|---|
| F1 | keep the last picture's list; find the shape that belongs to it; measure how many are found over all battles | 2 to 3 |
| F2 | draw the picture between; cuts, effects, numbers and windows left out | 2 to 3 |
| F3 | give way when there is no time; the setting; the Deck | 1 to 2 |
| F4 | what the user sees and does not like | 1 to 2 |

### 64 bits by wasm

| lane | what | tests | hours |
|---|---|---|---|
| W1 | the pass as a tool; `main` and the library; calls through pointers; headless on Linux to the title and the field. **Then decide** | pictures and memory as the 32-bit program's | 4 to 6 (two lanes) |
| W2 | all 165 programs and overlays; change of program; own stacks; sound | tour, battles, saves | 2 to 4 |
| W3 | drawing native against the block; speed | `resolution.py`, `speed.sh` | 1 to 2 |
| W4 | window, menus, maps, states | all other suites; states of the 32-bit program | 1 to 2 |
| M1 | the Mac: building, an app bundle, signing, controllers, folders | by hand on a Mac, and the suites headless | 4 to 6 |
| A1 | Android: touch, life cycle, files, pages of 16 KB | by hand | 6 to 10 |

## 6. The experiment, for whoever does it again

About 400 lines, in C and Python. The patch is not in the repository; this is what it did.

- In `VSync` (`port/psyq/libetc.c`), before the wait: a function that works on a stack of its own (`Port_CallOnStack`).
- At a chosen picture it copies the parts of section 3.2 and notes `main`'s place with our `setjmp`. The variables of the library are found by the program's own list of names: everything
  between `__start_program_data` and `__stop_program_bss`.
- After each picture it makes a checksum of the console's memory, the scratch pad, the picture memory and the sound made. It also notes the buttons.
- After some hundred pictures it copies the parts back, jumps to that place, gives the same buttons, and compares.
- For two builds: the parts go to a file with their names. The second program reads them and does the five things of section 3.3. The buttons come from a file too.
- The second build has an object in front with some bytes in each section, so that all addresses move.
- `modtool`: an operand that is the address of a game function gets the function's console address.
- For wasm: clang writes its text form for `wasm32`; each global that the game's program has at a fixed address becomes that number; then
  `wasm-ld`, `wasm2c`, and a compiler for x86-64 and arm64.
- All with `--headless --fast`, seeded players and cards of the tests. Compilers: gcc 12, clang 19 and 22, wabt 1.0.32 and 1.0.34.

## 7. What was read

- Apple, kernel source, `bsd/kern/mach_loader.c` (github.com/apple-oss-distributions/xnu): the blocked first 4 GB of an arm64 program.
- Apple Developer Forums, thread 845976: the permission, who gets it, and what happens without it.
- Apple Developer News, id w5ngl9k2: macOS 27 is the last with Rosetta for Intel programs in general.
- LLVM, changes 111879 and 112793: `__ptr32` on arm64.
- Android Developers, "Support 16 KB page sizes".
- wabt, `wasm2c/README.md`: what it supports, and how accesses are checked.
- 00f.net, 2026-07-08, on the speed of wasm runtimes: `wasm2c` with vectors was the fastest of those compared there.

## 8. What is not known

- The cause of the different sound after taking up in another build (3.4).
- Whether a state goes from Linux to Windows. Not tried.
- Whether the game *runs* by way of wasm. It compiles and links; no picture of the game was made with it, only one of our drawing code.
- How fast it is on Apple silicon. The only arm64 run was under emulation, which says nothing about speed.
- Whether Android leaves 0x80000000 free. It does not matter for the wasm way.
- States in films, on the card's screens and in the seconds of a change of program: by reading, not possible or not wise; not tried.
- States over many hours, with all maps and all battles. Seven moments were tried.

## 9. What came of "64 bits by wasm" (2026-12-25)

**It works, and I would go on.** Lane W1 was to bring `main` into the field. The way that was needed for it (calls through the disc's own jumps) goes for every program and overlay alike, so all 165 came with it:
W2 is in it, and most of W3 and W4. On x86-64 the program does the same as the 32-bit one, to the bit, in all scenes, maps, saves and battles that were compared (`port/tests/wasm.py`); on arm64, under
`qemu`, in those that were tried there. States go from one to the other.

### What was otherwise than guessed

| guessed (2.5) | came out |
|---|---|
| `port/sys` stays native; each pointer over the border gets the block's place | the border lies at the operating system. All of `port/sys` is in the block; outside are 1100 lines (`README.md` says why) |
| drawing should stay native, for speed: 16 against 11 to 13 ms, 54 against 42 to 52 | not needed. In the game the 64-bit program is as fast as the 32-bit one, at 3 times as fine too. The guess was made with an older `wasm2c`, and with a copy of one file; which of the two it was, was not looked into |
| 7 functions called with other arguments | 13 bridges in all programs, and more shapes through pointers |
| a look-up of addresses for calls through pointers | the jumps that `modules.c` writes on the disc's functions anyway hold the number |
| memory "may differ only in the jumps and in the leftovers" | true for a 32-bit program in which variables that are never set are 0 as well (`make -C port zeroes`). Against the ordinary one the battles go apart, as two builds of it do from each other |
| reads at 0: nothing to do | right |

**Four faults that only the comparison showed**, each in the way C is meant to be and this game's is not. All are mended in the tool, for all programs at once:
- a result that is taken from a function that gives none (the windows of the battle's menu);
- a table on the stack that is read in a later call (`Btl_PartyAttack`: a plain attack never ended);
- an address of the console with bits that clang took for 0, because it would have placed the variable at a multiple of 16 (the backdrop of map 100, and the way there from a save);
- functions without a prototype that clang took to be as the first call was.

That is also the main risk: another such habit in a place that no test reaches. The 32-bit program has the same kind of risk with a new GCC.

### What is left, with new guesses

Lane W1 took two and a half hours. W4 came the same day (below).

| lane | what | hours (guess) |
|---|---|---|
| W2 | done | 0 |
| W3 | speed: done on the PC. On a real arm64 machine nothing was measured; if it is too slow there, `raster.c` and `finer.c` can still go outside | 0 to 1 |
| W4 | done | 0 |
| M1 | the Mac: its program is compiled already (with zig, on the PC, without a warning) and there is one script for the app; left is to run it, to try it by hand, and what comes of that | 1 to 4 |
| A1 | Android: touch, life cycle, files, pages of 16 KB | by hand | 6 to 10 |

## 6. The experiment, for whoever does it again

About 400 lines, in C and Python. The patch is not in the repository; this is what it did.

- In `VSync` (`port/psyq/libetc.c`), before the wait: a function that works on a stack of its own (`Port_CallOnStack`).
- At a chosen picture it copies the parts of section 3.2 and notes `main`'s place with our `setjmp`. The variables of the library are found by the program's own list of names: everything
  between `__start_program_data` and `__stop_program_bss`.
- After each picture it makes a checksum of the console's memory, the scratch pad, the picture memory and the sound made. It also notes the buttons.
- After some hundred pictures it copies the parts back, jumps to that place, gives the same buttons, and compares.
- For two builds: the parts go to a file with their names. The second program reads them and does the five things of section 3.3. The buttons come from a file too.
- The second build has an object in front with some bytes in each section, so that all addresses move.
- `modtool`: an operand that is the address of a game function gets the function's console address.
- For wasm: clang writes its text form for `wasm32`; each global that the game's program has at a fixed address becomes that number; then
  `wasm-ld`, `wasm2c`, and a compiler for x86-64 and arm64.
- All with `--headless --fast`, seeded players and cards of the tests. Compilers: gcc 12, clang 19 and 22, wabt 1.0.32 and 1.0.34.

## 7. What was read

- Apple, kernel source, `bsd/kern/mach_loader.c` (github.com/apple-oss-distributions/xnu): the blocked first 4 GB of an arm64 program.
- Apple Developer Forums, thread 845976: the permission, who gets it, and what happens without it.
- Apple Developer News, id w5ngl9k2: macOS 27 is the last with Rosetta for Intel programs in general.
- LLVM, changes 111879 and 112793: `__ptr32` on arm64.
- Android Developers, "Support 16 KB page sizes".
- wabt, `wasm2c/README.md`: what it supports, and how accesses are checked.
- 00f.net, 2026-07-08, on the speed of wasm runtimes: `wasm2c` with vectors was the fastest of those compared there.

## 8. What is not known

- The cause of the different sound after taking up in another build (3.4).
- Whether a state goes from Linux to Windows. Not tried.
- Whether the game *runs* by way of wasm. It compiles and links; no picture of the game was made with it, only one of our drawing code.
- How fast it is on Apple silicon. The only arm64 run was under emulation, which says nothing about speed.
- Whether Android leaves 0x80000000 free. It does not matter for the wasm way.
- States in films, on the card's screens and in the seconds of a change of program: by reading, not possible or not wise; not tried.
- States over many hours, with all maps and all battles. Seven moments were tried.

## 9. What came of "64 bits by wasm" (2026-12-25)

**It works, and I would go on.** Lane W1 was to bring `main` into the field. The way that was needed for it (calls through the disc's own jumps) goes for every program and overlay alike, so all 165 came with it:
W2 is in it, and most of W3 and W4. On x86-64 the program does the same as the 32-bit one, to the bit, in all scenes, maps, saves and battles that were compared (`port/tests/wasm.py`); on arm64, under
`qemu`, in those that were tried there. States go from one to the other.

### What was otherwise than guessed

| guessed (2.5) | came out |
|---|---|
| `port/sys` stays native; each pointer over the border gets the block's place | the border lies at the operating system. All of `port/sys` is in the block; outside are 1100 lines (`README.md` says why) |
| drawing should stay native, for speed: 16 against 11 to 13 ms, 54 against 42 to 52 | not needed. In the game the 64-bit program is as fast as the 32-bit one, at 3 times as fine too. The guess was made with an older `wasm2c`, and with a copy of one file; which of the two it was, was not looked into |
| 7 functions called with other arguments | 13 bridges in all programs, and more shapes through pointers |
| a look-up of addresses for calls through pointers | the jumps that `modules.c` writes on the disc's functions anyway hold the number |
| memory "may differ only in the jumps and in the leftovers" | true for a 32-bit program in which variables that are never set are 0 as well (`make -C port zeroes`). Against the ordinary one the battles go apart, as two builds of it do from each other |
| reads at 0: nothing to do | right |

**Four faults that only the comparison showed**, each in the way C is meant to be and this game's is not. All are mended in the tool, for all programs at once:
- a result that is taken from a function that gives none (the windows of the battle's menu);
- a table on the stack that is read in a later call (`Btl_PartyAttack`: a plain attack never ended);
- an address of the console with bits that clang took for 0, because it would have placed the variable at a multiple of 16 (the backdrop of map 100, and the way there from a save);
- functions without a prototype that clang took to be as the first call was.

That is also the main risk: another such habit in a place that no test reaches. The 32-bit program has the same kind of risk with a new GCC.

### What is left, with new guesses

Lane W1 took two and a half hours. W4 came the same day (below).

| lane | what | hours (guess) |
|---|---|---|
| W2 | done | 0 |
| W3 | speed: done on the PC. On a real arm64 machine nothing was measured; if it is too slow there, `raster.c` and `finer.c` can still go outside | 0 to 1 |
| W4 | the window, sound, keyboard and controllers: `port/sys/window.c` inside, with SDL's functions called outside (some 40 functions, structs of events to copy); the way to a network (`http.c`); the box that says why it stopped; the suites with a window (`deck.py`, `sixty.py pace`), `achieve.py` | 2 to 3 |
| M1 | the Mac: building the C there or with a cross compiler, SDL2 for it, an app bundle, signing (a free account can only sign for its own Mac; for others Apple's paid one, or the player allows it by hand), the folders for saves and mods, the Command key, controllers, trying it by hand | 3 to 5 |
| A1 | Android: as before, with W4's window as its beginning | 5 to 9 |

### Risks that are left

- **Apple's own.** Pages of 16 KB (all pieces of the block are multiples of 64 KB), 8 GB of addresses set aside (allowed as far as is known), signals on another stack. The ways beside Linux's own (`shm_open` ..) have run on Linux (`HOST=plain`),
  those under `__APPLE__` have been compiled only. It makes no code while it runs, so it needs none of the permissions that 2.4 names.
- **Speed on Apple's processors and phones** is not measured. `qemu` says nothing about it.
- **64-bit Windows** is not tried and nobody needs it: the 32-bit program runs there. `long` is no matter, for it has 4 bytes inside; outside no `long` is used for an address. It would want `VirtualAlloc2` for the memory that stands at two places.
- **Two ways to build.** A change in `port/sys` or `port/game` must go through both. `wasm.py` without a name takes half a minute.
- **The compilers.** wasi-sdk 34, wabt 1.0.42, pinned with their sums. A new clang can find another thing to take for granted; then `wasm.py` with `battle_ map_ save_` (half an hour) shows it.
- **Crash reports** name functions as `wasm2c` does, without lines, and without what was in the variables.

### What came of W4 (the same day)

The window, the sound and the controllers are the 32-bit program's own code: `window.c` calls SDL2 from inside, by name, and 45 functions stand outside for it, most of them one line. An event has the same 56 bytes on both sides. What was otherwise than thought:

- **The locks between threads were none.** W1 had told `wasm2c` that the memory is not shared, for speed, and believed that what is atomic in our C would stay so. It does not: `wasm2c` then writes ordinary reads and writes. Nothing had shown it, because WASI says that a machine
  has one processor, so the port had started no helpers, and without a window there is hardly another thread. With a window the program stood still after some seconds. `outside/after.h` has them now, and the build fails when our C comes to use one that is not there.
- **WASI's `dup3` only says that it cannot.** So a disc image that went away and came back was not found again.
- SDL2's sound thread is a stranger to the inside; one of ours lends it its place.
- A PC can compile for a Mac without anything of Apple's: zig brings the headers along.
