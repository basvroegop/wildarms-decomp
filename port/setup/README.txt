Holmcross, a native port of Wild Arms (USA, SCUS-94608): Setup

This download has no file of the game's in it: no pictures, no sound, no maps, no story. It has the source and a compiler, and builds
the program on your own machine. What the game shows and plays it reads from your own disc.

What you need: the image of your own disc, the American release, as "Wild Arms (USA).bin" (637,163,856 bytes); about 1 GB of free
disk while it builds, 10 MB afterwards. Nothing has to be installed, and no network is used.

[linux]
How to start it (on a Steam Deck in its desktop mode):

1. Unpack all of the download into one folder: right-click the file, Extract.
2. Open that folder and double-click "holmcross-setup". When the system asks whether to run it: yes.
[windows]
How to start it:

1. Unpack all of the download into one folder: right-click the file, Extract All.
2. Open that folder and double-click "Holmcross Setup". Windows says "Windows protected your PC", because nobody has paid for a
   signature on this program: click "More info", then "Run anyway".
[mac]
How to start it:

1. Double-click the download: Finder unpacks it. The app "Holmcross Setup" is in the folder that comes out.
2. Open the app. macOS says that Apple could not check it, because nobody has paid Apple for that; click "Done", not "Move to Trash".
   Then, once:
       macOS 15 and newer:  System Settings, Privacy & Security, all the way down: "Holmcross Setup" was blocked, "Open Anyway".
       macOS 11 to 14:      right-click the app, Open, and once more "Open".
   Or in Terminal, with the folder of the download:  xattr -dr com.apple.quarantine "/path/of/Holmcross-setup-mac"
3. Press "Find it", and Setup looks for the disc image in Downloads and on drives; or "Choose...", and show it: the .bin file, or the
   .cue that belongs to it. macOS then asks whether Setup may look there.
[linux windows]
3. Setup looks for the disc image by itself, in your folders and on drives that are connected. If it finds none, choose it: the .bin
   file, or the .cue that belongs to it.
[all]
   Choose the folder for the game, and whether the game reads the disc image from where it lies or gets a copy of its own. Then
   "Build the game". It takes some minutes, and you can go on using the machine.
[linux]
4. When it is ready: "Play", and "Add to Steam", which also puts the game in the application menu. From then on it is in Steam's
   library, on a Steam Deck in the game mode too.
[windows]
4. When it is ready: "Play", and "Add to the start menu" if you want it there.
[mac]
4. When it is ready: "Play". The game is an app like any other; you may move it to another folder. It has been made on your own Mac,
   so macOS does not ask about it.
[all]

Setup's window can be used with a controller, touch, a mouse or the keyboard.

A newer version: load its download and start the Setup in it. It finds your game, says which version that is, and has "Update". With
the same version it has "Repair", which builds the game anew. The game that is there is replaced only when the new one has been built
and tried out. Your saves and settings are somewhere else and are not touched. When you have moved the disc image: "Repair", and
choose it at its new place. When you have moved the game: choose its folder.

To remove the game: "Remove...". Setup shows first what goes and what stays. Only the files go that Setup has put there; it has a list
of them, setup-files.txt in the game's folder. Your saves, save states, settings and mods stay, and so does your disc image; a copy
of it in the game's folder goes only if you say so. Setup itself is not installed: delete the folder that you have unpacked.

When something goes wrong: Setup says why, and where the file log.txt is with all that was done. Your folders' names are not in it.

Without a window, for a terminal:
[linux]
    ./holmcross-setup --disc="/path/of/Wild Arms (USA).bin" --to="/path/of/the/folder/for/the/game"
    ./holmcross-setup --remove="/path/of/the/folder/with/the/game"
[windows]
    files\holmcross-setup.exe --disc="C:\path\of\Wild Arms (USA).bin" --to="C:\path\of\the\folder\for\the game"
    files\holmcross-setup.exe --remove="C:\path\of\the\folder\with\the game"
[mac]
    "Holmcross Setup.app/Contents/MacOS/holmcross-setup" --disc="/path/of/Wild Arms (USA).bin" --to="/path/of/the/folder/for/the/game"
    "Holmcross Setup.app/Contents/MacOS/holmcross-setup" --remove="/path/of/the/folder/with/the/game"
[all]
The first builds a game or replaces one, the second removes it. With --copy-disc the disc image is copied to the game's folder; --help
says what else there is.

[linux windows]
files/licences: LICENSE.txt and README.txt there say who has made what.
[mac]
LICENSE.txt and README.txt say who has made what: right-click the app, Show Package Contents, Contents/Resources/licences.
