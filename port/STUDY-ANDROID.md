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

**On the user's Thor (2026-12-26): it ran at the first try.** The one that is not a Lite: Android 13, a Snapdragon 8 Gen 2 (QCS8550), pages of 4 KB; the upper screen 1080 × 1920, the lower one 1080 × 1240, both 120 and 60 Hz.

| | |
|---|---|
| Installed, 637 MB of disc sent, started (`thor.sh all`) | 53 s. The app reads the disc that `adb` put there |
| Picture, sound, controller | the film, both screens fetched (the lower one shows the launcher); sound by AAudio; "Odin Controller", for which Xbox's symbols are the right ones |
| zig **inside an app** (`thor.sh zigtest`) | works: it starts in 14 ms, the first `zig cc` takes 3.1 s, the next 0.08; the library loads and is called. So lane 5 has no wall in its way that is known |
| Drawing, ms a picture, usual / most, of 16.7 | in the table of chapter 5 |
| Away for 8 s and back | the same process goes on; but Android's bars stayed in the picture: mended since then, see chapter 3 |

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

## 3. What has changed in the program

What is outside the block is small, and Android goes the ways of Linux in it. Lane 2 has made an app of it (`port/README.md`, "The app for Android"):

| | how it is now | tried |
|---|---|---|
| `main` of a program | a function in a library that SDL starts in a thread of its own, in a process of its own (`:game`). Below it lies the app's page, in another process, which comes up when the first one has ended | on the Thor |
| the player goes away | the game and its sound stand still, the settings are written, and a save state is made of that moment, in a file of its own | on the Thor, and on Linux (`deck.py window_leave`) |
| and comes back after Android has ended the game | **they are where they were, by itself, without a question**; "Back where you were" is on the screen for a moment | on the Thor: in the field, twice in a row, and in a battle; on Linux |
| the whole display | taken again after every return, after a dialog and after the screen was dark, the edge with a camera too | on the Thor, which has no such edge |
| messages, the end by a fault | the app's page says it, with "Start again", "Choose the disc image", "Files and saves", "Share the log" | on the Thor: a message, and a process that was ended with force |
| the disc image | Android's picker, then a copy in the app's folder with a bar, its size and sum looked at on the way | on the Thor: a wrong file, then the right one; the copy takes some seconds. With Java on a computer (`android_app.py`) also files that are cut off, too long, changed, or go away in the middle |
| saves out and in | the picker: one ZIP of all, or a card. What would be replaced is asked about first, and kept in a ZIP as well | on the Thor, cards and states of another device too, the same in every byte afterwards; damaged ones on a computer |
| achievements | Java's `HttpsURLConnection`, https only | on the Thor, with the test server: logged in and earned; one with a certificate of nobody's gets nothing |
| the log | in the app's folder, and "Share the log" gives it as a text to any other app | in the folder: yes. Sharing: not pressed yet |
| Back | opens the settings menu, and goes back on the app's page | on the Thor |

**Why without a question.** On a handheld one presses the start button and expects to find the game as it was; Android ends an app that nobody sees when it wants the memory, and the player cannot know whether it did. A question would come only then, and could not be explained in a line. Nothing is lost by it: the state is
no save of the player's, no card, state or quick save is touched, and whoever wants the title ends the game with "Quit the game" and starts it again. It is thrown away when the player comes back to a game that is still there. None is made in a film, on the title and on the memory-card screens: there it
begins at the beginning. A state with which the program ended at once is not taken up a second time.

**Why the disc is copied.** The picker gives an open file, not a place. Behind it may be a card that is taken out or a cloud, and then a read in the middle of a battle takes seconds or fails; and the right to it can be gone at the next start. The copy costs 637 MB; the page says that the chosen file is not needed any more.

**Saves** lie in the app's own folder: an update keeps them, removing the app does not. Those of a PC are the same files. The login for the achievements is never in the ZIP.

**Only by a cable**: the folder for mods, and what "before-DATE.zip" keeps, for other apps cannot look into the app's folder. A row "Take a mod in" would be the same work as for the saves.

**The controller** of the Thor calls itself "Odin Controller" and has a switch in Android's quick settings between Nintendo's and Xbox's letters (read). By its own style each button sends the letter printed on it, by Xbox's the lower one sends A (2020:0111 and 2020:0112; read, tshop's pull request 82 and Severed Chains' 3). The port knows both since the user's report: `README.md`, "Button symbols".

**First settings on Android: proposed, not done.** Now all is off and the picture the original's, as everywhere.

| | proposal | why |
|---|---|---|
| Resolution | 3 x | the display has 4.5 times the original's lines; the worst picture takes 7.9 ms of 16.7. 4 x goes as well, 8.5 ms, and is warmer |
| Picture | 16:9 | the display is exactly that; else a quarter of it is black |
| Battles at 60 | on | there is time enough for it |
| Button symbols | by the controller, as now | "Xbox" is found by itself or is one row away |

A way between: at the first start one page with two buttons, "As it was in 1996" and "Made for this screen".

## 4. The second screen

**What it is** (read): 3.92 inches, 1240 × 1080, 60 Hz, touch, display number 4 for apps, meant for a *Presentation*, that is, a second window of an app on another display. On other handhelds the numbers and even which one is the main screen differ: we take
the first display marked for presentations that is not the one the game is on, and listen for displays that come and go.

**How**: SDL knows one window on Android. So we make the other one: a `Presentation` with a surface, some 200 lines of Java (guess), and a thread of the program that writes dots into that surface when something has changed. It must never take the focus
(`FLAG_NOT_FOCUSABLE`), or a touch below takes the controller away from the game (read, others had it). A second *Activity* below brought the system's launcher to the front on a Thor (read). Other games and emulators do it with a Presentation on a Thor, so it works there.

**What we have for it**: `MapDraw` (`mapdraw.h`) draws a map into any buffer of any size, `minimap.c` knows when there is one, `mapworld.c` and `largemap.c` choose the part. But the large maps are pages that hold the game and take its buttons (`mappage.h`): what they draw
has to be parted from the page. They cost 1 to 5 ms for a picture on the test PC, 10 to 20 when opened, and that would fall in a thread that is not the game's.

The game's memory may be read only between two frames, by the game's own thread. So that one takes a small copy (place, party, what is seen), and the second thread draws from it.

**Decided** (user, 2026-12-26): in a battle the ring of commands and the HP of the party and the monsters are below, and only there: above are only the figures and, if switched on, their HP bars; in the field and on the world the map, as large as it goes. After playing with it: the messages of a battle (a skill's name, what a victory brings) are above, below is only what tells of
the party and the monsters, and the menu; the ring larger and for a finger; the arrow on the map glides; and below also buttons for the speed and the save states.

| the game shows | the lower screen |
|---|---|
| a town, a dungeon | the room's map, as large as it goes, with what the player has switched on (chests, shops, people, trail); the party only in a small line, if there is room beside the map |
| the world | the world's map with the explored part, as large as it goes |
| a battle | the ring of commands, as the game's menu has it; the party: HP, MP, Force, states; the monsters: name and HP. Of the monsters only what the settings let the player know (always, or after Analyze) |
| the game's menus, shops | the last map, darker |
| title, films, loading | dark, the name only |

**Built (2026-12-26)**: `README.md`, "A second screen". It is as above, with these answers: the port draws it, some of it in each frame of the game, and Java only shows it, from a thread of its own; in a battle at most 30 pictures a second; one line in the settings, on or off.
**On the Thor (2026-12-26)**, by `android_device.py` and with touches that `adb` sends:

- Android gives the display as number 4, 1240 x 1080, marked for presentations. The launcher has a page of its own there; ours lies over it, goes with the game to the start screen and comes back with it, also after both screens were dark.
- A touch below does not take the focus from the game, and the buttons go on working.
- No picture above was skipped, in 55 seconds of a battle each: at 30 a second 98 of 1468 came unevenly without it and 30 with it, with 60 fps battles 35 and 31 of 2577. One of its steps takes 0.2 ms, the longest 11.

Not tried: a real finger, another app on that screen, that screen alone off and on, the warmth after half an hour, and how light it is beside the upper one.

- **Touch**: the menu of a battle, the speed and the save states (user, 2026-12-26), **built**, not tried with a real finger yet: `README.md`, "A second screen". Later perhaps a tap for room / place / world, two fingers for nearer and farther, long: put a mark. Never something the controller cannot do too.
- It redraws only on a change, the map at most 10 times a second and whoever walks on it in every frame, is dimmed after a while and has nothing bright that always stands in one spot, for it is an AMOLED. A line in the settings: map, party, both, off.
- **One screen**: nothing changes, the maps are where they are now. If the second goes away while playing, they come back.

## 5. Speed

Measured on the Thor with `thor.sh speed`, ms a picture, usual / most; a picture has 16.7:

| | 2 x | 3 x | 4 x |
|---|---|---|---|
| field | 0.75 / 3.59 | 0.80 / 2.98 | 1.10 / 5.22 |
| battle | 1.98 / 5.80 | 2.79 / 7.89 | 2.59 / 8.54 |
| the world from the air | 1.60 / 3.59 | 1.89 / 5.91 | 2.14 / 6.60 |

So 3 x is no trouble, with room for the lower screen on another core. That is without a window and for minutes only: heat and battery want measuring over half an hour. A Thor *Lite* has an 865, three years older (read), and has not been measured.

## 6. Testing

| | what it shows | needs |
|---|---|---|
| `qemu` with Android's C library, in Docker | the whole game without a window: all of `wasm.py` | there |
| Android's emulator with two displays | window, life cycle, Presentation; not the speed | Google's SDK terms, and `/dev/kvm`, which the PC's Docker does not have now: a module of its kernel would have to be loaded |
| Android in a container (redroid) | the same | a kernel with Android's `binder`; the PC's has none |
| any Android phone, "Simulate secondary displays" in the developer settings | the second screen | a phone of the user's |
| **the Thor by adb over Wi-Fi** | everything | below |

**Advice: the Thor.** What the user does there, once, five minutes: Settings → About → tap the build number seven times; Developer options → *Wireless debugging* on; "Pair device with pairing code". A small window opens with six digits and an address with a port: these are wanted, and only while it is open.
**The page behind it shows the same address with another port**; that one is wanted afterwards, for connecting, and it is a new one each time that the switch is put on. The two are easily taken for each other.
Then installing, starting, pictures of both screens (`screencap -d`), logs and buttons go by command from a container on the PC. `adb` is open source and in Debian. After a restart wireless debugging has to be switched on again.

## 7. Lanes

A lane of the port took an agent like me one to three hours so far, and these should be no longer, but for the time in which the user has to have the Thor at hand.

1. **A picture on the Thor.** *(Done.)* The package without Google's SDK, SDL2 with its Java, the game's library inside, *for the user's own device only and never passed on*. Window, sound, controller, disc sent by adb; `speed.sh` there. *Can go wrong:* the package's tools; sound that comes late; the letters of the buttons.
2. **An app and not a program.** *(Done; `port/tests/android_device.py` tries it on the Thor.)* Background and return, a state when it is ended, Back, message boxes, log, achievements, the picker for the disc image, saves out and in. *Can go wrong:* the picture after a return; the picker on a card.
3. **The second screen.** First a picture that stands still, on the real one; then the maps parted from their pages; then the party; the setting. *Can go wrong:* the focus; sleep and waking up; the firmware's own ideas about the lower screen.
4. **Touch on it**, and what playing has shown. *(Built; the real finger is still to come.)*
5. **The app builds the game.** zig and the rest in the app, Setup's list with a target more, the bar, the test in a second process, the update of the app with a new building. *Can go wrong:* most of all this one: zig in an app's sandbox, memory. So **one hour of it comes with lane 1**: starting `libzig.so` in the app and compiling one file (`port/android/zigtest/`, `thor.sh zigtest`).
6. **For others.** The key and where it is kept, the registration, the page, other devices: one screen, a phone with a controller.

Since then, asked for by the user (2026-12-26) and **built**: buttons on the screen for playing without a controller, `README.md`, "Buttons on the screen". Not tried on a phone. Not in it: Android TV; x86.

## For the user to decide

1. **The app builds the game itself**, or a PC does? *Advice: the app; lanes 1 to 4 are the same for both.*
2. **The first settings on Android** (end of chapter 3): the original's, as everywhere, the proposal there, or a page that asks once. *Advice: the page that asks.*
3. **Back where one was without a question** (chapter 3): it is made so. *Advice: leave it.*
4. **Google's SDK terms**: not needed for the package. The emulator is not worth them, nor a change of the PC's kernel.
5. **The lower screen**: decided, see the table above: the ring and the windows leave the upper one.
6. **A name for the package**, which can never change afterwards: *advice: one that names neither the game nor a person, such as `app.holmcross`.*
7. **Registering with Google**: only when others are to get it. *Advice: wait until lane 6; the free account ends at 50 devices, the full one wants money and an identity document.*

## Not known

- Delay of the sound and the buttons, heat, battery, both screens at once; whether zig in the app also gets through the whole game, with the memory that it wants.
- The buttons on the screen under real thumbs: whether they are large enough and well placed, on a phone with a camera in its corner and on a tablet; whether Android's gestures at the sides stay away from them as asked; how a quick double tap feels.
- The app on Android 11, 12, 14 and later, on a display with a camera in it, and with the disc image on a memory card or in a cloud: only the copy that goes away in the middle was tried, on a computer.
- The page by the buttons of the real controller: the test sends their key codes, not from a controller. Android's own picker opens its keyboard over everything when a name is asked for; the controller's B takes it away.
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
- The controller's two styles: https://github.com/anaisbetts/tshop/pull/82 (from a Thor's own software), https://github.com/zepherith/Severed-Chains-Android/pull/3 (tried on an Odin 3).
- The second screen as others use it, read for what the system does, nothing taken: DroidDeck, pull request 1901 (Nov 2026, on a Thor); GSRecomp, pull request 47 (Dec 2026, on a Thor); Azahar, `SecondaryDisplay.kt`; daggerfall-unity-android, issue 1 (the focus).
