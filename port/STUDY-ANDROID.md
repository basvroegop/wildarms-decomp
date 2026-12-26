# Study: Holmcross on Android, and on a handheld with two screens

2026-12-26. The question: how does the game get on an AYN Thor (a controller, a 16:9 screen above and a smaller one below), with the map on the lower screen, and on other Android devices with a controller?

**Recommendation: one app of ours, without a line of the game compiled in it, that builds the game on the device from the player's own disc image**, as Setup does on a PC. Before that is made, the same app is played on the
user's own Thor with a library built here and sent there by hand. zig compiles for Android without Google's SDK, SDL2 stays, and the second screen is a small piece of Java of our own.

**Tried** means: done in this lane, without a device. **Read** has its source at the end. **Guess** is a guess.

## Tried

| | |
|---|---|
| The 64-bit program compiled for Android on arm64 with zig | yes, all of it, without a change to compile it; 6.7 MB, pieces on borders of 16 KB; 25 s with 6 processors, from the generated C |
| What zig lacks for it | the headers and names of Android's C library. `port/android/kit.py` makes them of Android's open source in 1.4 s: 8 MB, and Google's terms are not needed |
| **Played** without a window, with the linker and C library of Android 13 under `qemu`, against the 32-bit program (`wasm.py`) | **96 of 96 the same**, to the last bit: start, title, field, finer, wide, the Guardians, battle scenes, 27 entrances of maps, three saves, zoom, bars, speed |
| The same as a **library** that another program loads and starts in a thread of its own, as an app does | 7 MB, read-only; 5 of 5 the same |
| SDL2 2.30.9 for Android, all its C, with the same means | compiles and links in 8.5 s, 1.4 MB; not run, for that wants a device |
| zig's own compiler for arm64 Linux | runs under `qemu`: C to wasm, C to Android, linking a library. All its calls to the system are on Android 13's list of what an app may call |

    docker build -t wildarms-android -f port/docker/Dockerfile.android port        # after wildarms-zig, 0.15 GB more
    make -f port/wasm/host.mk HOST=android WASMTOOL=build/port/wasm/tools/wasmtool -j6     # in it, after "make -C port WASM=1" in wildarms-wasm: build/port/wasm/android/wildarms
    PROGRAM="qemu-aarch64 build/port/wasm/android/wildarms" python3 port/tests/wasm.py     # in it as well

So the riskiest part, the game itself, is not one. **Nothing here has shown a picture on Android yet**: window, sound, controller, speed and the second screen want a device (lanes 1 and 3).

**Since then (lane 1, as far as it goes without a device):**

| | |
|---|---|
| The package without Google's SDK | made, signed and looked through in 13 s: 3 MB. Debian's JDK, `apksigner`, `zipalign`, `dexdump` and `adb`, `d8` and `aapt2` from Google's Maven, Android 15's names from Robolectric; none wanted terms accepted |
| Looked through by `dex2oat` of Android 13 itself, under `qemu`, against its own framework, as a device does when it installs | all 51 classes, SDL2's too, without a complaint; one with a method that is not there it does complain about |
| The game's library in a thread with the small stack that Java's have (`port/tests/android_load.c`) | 33 of 33 runs of `wasm.py` the same |
| In the background, picture lost | the game stands still and goes on; tried on Linux with SDL's messages played to it (`deck.py window_away`) |
| zig for arm64, with the 52 MB of files that it needs and the test app's own command | compiles and links a library, 27 s the first time and 1.8 s after that, under `qemu`; the library loads and answers. In an app: not tried |
| `port/android/thor.sh`, all of its commands | played against a stand-in for `adb` with Android 13's own shell behind it |

## 1. How the player gets it

| | the app builds the game | Setup on a PC makes an app | our app, a library from the PC |
|---|---|---|---|
| the player | installs one file, points at the disc image, waits some minutes | needs a PC, and a cable or adb or copying a file | needs a PC, installs the app and copies a file |
| download | guess: 60 MB, of which zig 53 | Setup, 50 to 60 MB, and what makes and signs an app | an app of 3 MB, and Setup |
| signed with | one key, ours | a key per player. Another PC or a lost key: the app has to be removed first, **with its saves** | one key, ours |
| Google's new check of who made an app (below) | we can register once | every player's app is unknown | we can register once |
| what can go wrong | what Android lets an app do; memory; the building ends when the app goes to the background | the PC, the driver, the cable, the key | a library for another version of the app |

The first is Setup once more, so most of it is there: `port/setup/build.c` with its list of steps, `wasm2c`, the test at the end. What Android wants different:

- **An app may not start a program that it wrote itself, but may load a library that it wrote** (from API 29 on; read, in Android's own rules of 13 and 17). Programs that come *in* the app may be started. So zig, `wasm2c` and `wasmtool` lie in it under
  names like `libzig.so`, are unpacked by the system when it is installed (`extractNativeLibs`), and what comes out is a library, never a program. An app for API 37 has to make it read-only before loading it; we do so from the beginning.
- The test after the building cannot start the game as a program: it loads the library in a second process of the app (a service).
- zig for arm64 Linux is one file that wants no library of the system. That it also starts in an app is likely, not shown.
- Time: Setup takes 126 s of processor time on a Ryzen 7 7800X3D, 34 to 43 s in all. On a Thor 1 to 3 minutes is a guess; memory 1 to 1.7 GB, disk 0.7 GB while it builds. The app stays in front meanwhile, with a bar.

If it should fail on the device, the third column is the way back, with nothing lost: the app is the same but for where the library comes from. The second is not worth making.

**Google's check of developers** (read, state of 30 Nov 2026): from 2027 on, all over the world, a device with Google's services installs only apps of developers it knows. adb stays free of it, and for others there is a way through the developer settings,
with a day's wait, once. Known one becomes with a full account ($25 and an identity document), or with a free limited one for at most 50 devices. Google Play itself is not planned: an app that compiles and loads code is not what it wants (guess).

## 2. What it is built with

| | for what | size | terms |
|---|---|---|---|
| zig 0.17.1 | all C | there | MIT |
| Android's C library, headers and lists of names (`android-17.0.0_r2`) | instead of the NDK | 8 MB | BSD and the like |
| lists and headers of `libandroid`, `liblog`, OpenGL ES, OpenSL ES, EGL | SDL2 | 2 MB | Apache 2.0 |
| SDL 2.30.9, source | window, sound, controllers; 9 Java files | comes to 1.4 MB | zlib |
| a JDK, `d8`, `aapt2`, `apksig`, and Android's Java names (`android-all` of Robolectric) | Java, the package, the signature | 1 GB, only here | GPL with an exception; BSD, Apache 2.0 |

- **Google's SDK and NDK are not needed**: the package is made without them (`port/docker/Dockerfile.apk`).
- **SDL2, not SDL3**: our loader (`port/sys/sdl.h`) is written for it, and SDL3 has only one window on Android too (read in 3.4.22). SDL2's `SDLActivity` takes the path of the game's library from a function that ours overrides, so SDL stays unchanged.
- **From API 30 (Android 11)**: `memfd_create` is there since then. **For API 35**; 37 later, for it brings rules of its own. Only arm64. Pages of 16 KB are fine: all of ours is cut at 16 KB, and the game's block goes by 64 KB.
- **The Thor has Android 13 (API 33)**, arm64 only, with Google Play (read).

## 3. What has to change in the program

What is outside the block is small, and Android goes the ways of Linux in it. In order of weight:

| now | on Android | |
|---|---|---|
| `main` of a program | a function in a library that SDL starts in a thread of its own | tried |
| a window is there until the end | an app goes to the background at any time, loses its picture, and may be ended there without a word: stop the game and the sound, save the settings, and write a save state to be taken up next time | `window.c` knows only the loss of the focus |
| folders by `HOME`, disc beside the program (`package.c`) | the app's own folder, given by Java | the variables for it are there already |
| the disc image by path | **Android's picker** gives no path but an open file. Read through that, or copied once into the app's folder (637 MB) | advice: ask, as Setup does; the copy is the safe one |
| message boxes by a second start of the program, kdialog, zenity (`say.c`) | SDL's box, or one in Java | |
| achievements by starting `curl` (`http.c`) | there is none: Java's `HttpsURLConnection` | as WinHTTP on Windows |
| the log on stderr, the crash report | to a file, with a line in the app to share it. Android looks at faults first and passes on what is not its own (read) | |
| `open( "/" )` for all paths | an app may go through `/` but not read it (read) | done: `O_PATH` in `outside/files.c` |
| F1 and both sticks for the menu, Esc | the Back button too; the drawn keyboard for names is there | |
| `flock`, `fsync`, threads, 8 GB of addresses, clocks | the same | tried, but not in an app |

**Saves** lie in the app's own folder: an update keeps them, removing the app does not. So the app gets "Copy the saves out" and "Take saves in" through the same picker, as a ZIP or as single cards; those of a PC are the same files.

**The controller** of the Thor calls itself "Odin Controller" and has a switch in Android's quick settings between Nintendo's and Xbox's letters (read). Our button symbols and "yes and no by the letters" have to be looked at with both.

## 4. The second screen

**What it is** (read): 3.92 inches, 1240 × 1080, 60 Hz, touch, display number 4 for apps, meant for a *Presentation*, that is, a second window of an app on another display. On other handhelds the numbers and even which one is the main screen differ: we take
the first display marked for presentations that is not the one the game is on, and listen for displays that come and go.

**How**: SDL knows one window on Android. So we make the other one: a `Presentation` with a surface, some 200 lines of Java (guess), and a thread of the program that writes dots into that surface when something has changed. It must never take the focus
(`FLAG_NOT_FOCUSABLE`), or a touch below takes the controller away from the game (read, others had it). A second *Activity* below brought the system's launcher to the front on a Thor (read). Other games and emulators do it with a Presentation on a Thor, so it works there.

**What we have for it**: `MapDraw` (`mapdraw.h`) draws a map into any buffer of any size, `minimap.c` knows when there is one, `mapworld.c` and `largemap.c` choose the part. But the large maps are pages that hold the game and take its buttons (`mappage.h`): what they draw
has to be parted from the page. They cost 1 to 5 ms for a picture on the test PC, 10 to 20 when opened, and that would fall in a thread that is not the game's.

The game's memory may be read only between two frames, by the game's own thread. So that one takes a small copy (place, party, what is seen), and the second thread draws from it.

**Decided** (user, 2026-12-26): in a battle the ring of commands and the HP of the party and the monsters are below; in the field and on the world the map, as large as it goes.

| the game shows | the lower screen |
|---|---|
| a town, a dungeon | the room's map, as large as it goes, with what the player has switched on (chests, shops, people, trail); the party only in a small line, if there is room beside the map |
| the world | the world's map with the explored part, as large as it goes |
| a battle | the ring of commands, as the game's menu has it; the party: HP, MP, Force, states; the monsters: name and HP. Of the monsters only what the settings let the player know (always, or after Analyze) |
| the game's menus, shops | the last map, darker |
| title, films, loading | dark, the name only |

- **Touch**, as a second step: a tap for room / place / world, two fingers for nearer and farther, long: put a mark. Never something the controller cannot do too.
- It redraws only on a change, at most 10 times a second (guess: enough), is dimmed after a while and has nothing bright that always stands in one spot, for it is an AMOLED. A line in the settings: map, party, both, off.
- **One screen**: nothing changes, the maps are where they are now. If the second goes away while playing, they come back.

## 5. Speed

The Thor has a Snapdragon 8 Gen 2, **but the "Lite" an 865** (read), three years older. A Steam Deck takes 2 to 3 times as long as the test PC, and shows battles at 60 with the finer picture, and 4 x. One fast core of the 8 Gen 2 should be about a Deck's or better, one of the 865 somewhat slower: both guesses,
until `speed.sh` has run there. Then, from the PC's figures at 3 x: field 1.2 ms usual, 3.2 most; battle 1.9 and 5.7; the world from the air 3.3 and 8.1, so in the worst picture 11 to 24 ms on a Thor, where a picture has 16.7.

To start with: 16:9, **2 x** in place of 3 x, battles at 60 on, the lower screen drawn on a slower core, the upper screen at 60 Hz. Heat and battery want measuring over half an hour, not a minute.

## 6. Testing

| | what it shows | needs |
|---|---|---|
| `qemu` with Android's C library, in Docker | the whole game without a window: all of `wasm.py` | there |
| Android's emulator with two displays | window, life cycle, Presentation; not the speed | Google's SDK terms, and `/dev/kvm`, which the PC's Docker does not have now: a module of its kernel would have to be loaded |
| Android in a container (redroid) | the same | a kernel with Android's `binder`; the PC's has none |
| any Android phone, "Simulate secondary displays" in the developer settings | the second screen | a phone of the user's |
| **the Thor by adb over Wi-Fi** | everything | below |

**Advice: the Thor.** What the user does there, once, five minutes: Settings → About → tap the build number seven times; Developer options → *Wireless debugging* on; "Pair device with pairing code", and give the six digits and the address to me at that moment.
Then installing, starting, pictures of both screens (`screencap -d`), logs and buttons go by command from a container on the PC. `adb` is open source and in Debian. After a restart wireless debugging has to be switched on again.

## 7. Lanes

A lane of the port took an agent like me one to three hours so far, and these should be no longer, but for the time in which the user has to have the Thor at hand.

1. **A picture on the Thor.** *(All but the device is there: `port/android/make-apk.sh`, `thor.sh`.)* The package without Google's SDK, SDL2 with its Java, the game's library inside, *for the user's own device only and never passed on*. Window, sound, controller, disc sent by adb; `speed.sh` there. *Can go wrong:* the package's tools; sound that comes late; the letters of the buttons.
2. **An app and not a program.** Background and return, a state when it is ended, Back, message boxes, log, achievements, the picker for the disc image, saves out and in. *Can go wrong:* the picture after a return; the picker on a card.
3. **The second screen.** First a picture that stands still, on the real one; then the maps parted from their pages; then the party; the setting. *Can go wrong:* the focus; sleep and waking up; the firmware's own ideas about the lower screen.
4. **Touch on it**, and what playing has shown.
5. **The app builds the game.** zig and the rest in the app, Setup's list with a target more, the bar, the test in a second process, the update of the app with a new building. *Can go wrong:* most of all this one: zig in an app's sandbox, memory. So **one hour of it comes with lane 1**: starting `libzig.so` in the app and compiling one file (`port/android/zigtest/`, `thor.sh zigtest`).
6. **For others.** The key and where it is kept, the registration, the page, other devices: one screen, a phone with a controller.

Not in it: buttons drawn on the screen for playing without a controller; Android TV; x86.

## For the user to decide

1. **The app builds the game itself**, or a PC does? *Advice: the app; lanes 1 to 4 are the same for both.*
2. **Which Thor is it**, a Lite or another one, and which Android does it show? It decides about speed only.
3. **Wireless debugging on the Thor**, when lane 1 begins. *Advice: yes; there is no other good test.*
4. **Google's SDK terms**: not needed for the package. The emulator is not worth them, nor a change of the PC's kernel.
5. **The lower screen**: decided, see the table above. Open: whether the ring and the windows then leave the upper screen.
6. **A name for the package**, which can never change afterwards: *advice: one that names neither the game nor a person, such as `app.holmcross`.*
7. **Registering with Google**: only when others are to get it. *Advice: wait until lane 6; the free account ends at 50 devices, the full one wants money and an identity document.*

## Not known

- Everything that needs a device: picture, sound, delay, speed, heat, both screens at once, zig inside an app.
- Whether the Thor's lower screen really refuses nothing: what is said of it here is from others' code and notes, some made with the device in hand, some not.
- The lists of what an app may call were compared for Android 13 only.

## Read

All on 2026-12-26, but where a page has a date of its own.

- Android's rules for apps: `system/sepolicy`, `private/untrusted_app_all.te`, `private/app_neverallows.te`, `private/app.te`, `public/domain.te` (`android-13.0.0_r80`; the first two also in `android-17.0.0_r2`); `WindowManagerService.java` (13): a Presentation is refused on a display that is not public for it; `art/sigchainlib`. https://android.googlesource.com
- Android 10, "Removed execute permission for app home directory": https://developer.android.com/about/versions/10/behavior-changes-10. Android 17, "Safer Native DCL": https://developer.android.com/about/versions/17/behavior-changes-17
- Developer verification, questions and answers, entries to 30 Nov 2026: https://developer.android.com/developer-verification/guides/faq
- SDK terms, 27 July 2021: https://developer.android.com/studio/terms
- SDL: `src/video/android/SDL_androidwindow.c` in 2.30.9 and 3.4.22: "Android only supports one window". https://github.com/libsdl-org/SDL
- The Thor: https://www.ayntec.com/products/ayn-thor; https://retrogamecorps.com/2025/10/27/dual-screen-android-handheld-guide (3 Apr 2026); notes made with the device: https://github.com/hazm8/heimdall (`research/ayn-thor`, 29 Nov 2026) and https://github.com/stormpanda/better-dual-screen-assistant (`docs/devices/AYN_THOR.md`). The last one gives the lower screen 120 Hz as well.
- The second screen as others use it, read for what the system does, nothing taken: DroidDeck, pull request 1901 (Nov 2026, on a Thor); GSRecomp, pull request 47 (Dec 2026, on a Thor); Azahar, `SecondaryDisplay.kt`; daggerfall-unity-android, issue 1 (the focus).
