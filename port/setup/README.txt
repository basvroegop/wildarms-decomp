Holmcross, a native port of Wild Arms (USA, SCUS-94608): Setup

This download has nothing of the game's in it: no pictures, no sound, no texts. It has the port's source and a compiler, and builds
the game on your own machine. What the game shows and plays it reads from your own disc.

What you need: the image of your own disc, the American release, as "Wild Arms (USA).bin" (637,163,856 bytes); about 1.2 GB of free
disk while it builds, 60 MB afterwards. Nothing has to be installed, and no network is used.

1. Unpack all of the download into one folder.
2. Open a terminal there and start:
       Linux, Mac:   ./holmcross-setup --copy-disc --disc="/path/of/Wild Arms (USA).bin" --to="/path/of/the/folder/for/the/game"
       Windows:      holmcross-setup.exe --copy-disc --disc="C:\path\of\Wild Arms (USA).bin" --to="C:\path\of\the\folder\for\the game"
   It takes some minutes, and you can go on using the machine. Ctrl+C stops it.
3. The game is in the folder that you have named, with a README.txt that says how to play it.

An older game in that folder is replaced, and only when the new one has been built and tried out. Your saves and settings are
somewhere else and are not touched.

When something goes wrong: Setup says why, and where the file log.txt is with all that was done. Your folders' names are not in it.

LICENSE.txt and README.txt in the folder "licences" say who has made what.
