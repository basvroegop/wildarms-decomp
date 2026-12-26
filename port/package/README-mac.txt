Holmcross, a native port of Wild Arms (USA, SCUS-94608) for a Mac: first test version. It runs on Apple's processors and on Intel's, from macOS 11 on.

Making the app
1. In the Terminal, in this folder:     ./make-app.sh
   It compiles the program here, some minutes, and makes "Holmcross.app" in this folder. It needs Apple's command line tools; without them it takes the program
   that is in the archive already, as does     ./make-app.sh --ready
2. ./make-app.sh --check "/path/of/Wild Arms (USA).bin"   also plays two minutes of the game without a window and compares pictures and sound with those of the
   PC. (./check.sh DISC x86_64 does it once more as an Intel Mac, through Rosetta.)
3. ./try-window.sh "/path/of/Wild Arms (USA).bin"   opens the app for 40 seconds, ends it and shows what the log says of window, sound and pace.
4. Put your own disc image "Wild Arms (USA).bin" (637163856 bytes) beside the app, or into this folder, which the app makes when it starts without a disc:
       ~/Library/Application Support/Wild Arms/disc
   Holmcross Setup has seen to that already: the game knows from it where the image is.
5. Start the app. If it came from another Mac or through a browser, macOS says that it cannot check who made it: right-click on it, Open; or System
   Settings, Privacy & Security, Open Anyway. Started like that it may not see what lies beside it: then the disc image has to be in the folder above.
   macOS may also ask whether the app may read the folder where the disc image is (Downloads, Desktop, Documents): say yes, or use the folder above.

When Holmcross Setup has made the app: start Setup again for a newer version, to repair the game or to remove it.

What there is
It starts on the full screen. Everything of the 32-bit version for the Steam Deck is there, also what its settings menu has: resolution, picture shape, save
states, mods, maps, achievements, fast forward, faster battles. Saves, settings, states and log.txt lie in
       ~/Library/Application Support/Wild Arms
(in the Finder: Go, Go to Folder). Memory cards and save states are the same files as on a PC and can be copied either way.

Mods: other words, other music, patches. A mod is one file or folder: put it into "mods" in that folder, and it is on from the next start. Settings, "Mods" has a
page for each, with what it lets you choose. To make one yourself you need no more than a text editor: MODDING.txt shows how, step by step, and four mods lie beside
it to try. Right-click the app, Show Package Contents, Contents/Resources/modding.

Keys: arrows; Z or Enter = cross, X or Escape = circle, A = square, S = triangle, Q W 1 2 = L1 R1 L2 R2, Space = Start, Backspace = Select, Tab = fast
forward on and off when it has a speed in the settings, and in a battle the next speed of battles. F5 = quick save, F9 = quick load; on a controller the left
stick for both: pressed it saves, held until the bar in the corner is full it loads.
Command + comma (or F1): the settings. Option + Enter (or F11): full screen and back. F10: enlarge by whole numbers. Command + Q: ends the game. The F-keys
need fn held on most Macs. Controllers of Xbox, PlayStation and Nintendo work over Bluetooth and USB; both sticks pressed open the settings.

When something goes wrong
log.txt and log-previous.txt in the folder above. From the Terminal the log comes there instead:
       "Holmcross.app/Contents/MacOS/Holmcross"
With --check behind it, it only says whether everything it needs is there.

The app is built from your own disc's data and for your own use: do not pass it on, nor this archive. What others have made of it is in the folder "licences".
