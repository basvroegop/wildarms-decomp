# Making mods for Holmcross

A mod changes something of the game: a word, a song, a price, a picture. This page is for whoever wants to make one. You need a text editor, and for some kinds one more free program; you need not be able to program.

A mod is one folder, or one `.zip`, in the folder `mods`. It never changes your disc image: the port puts it over what it reads from there. Take it away, and the game is as it was.

| what you want to change | what you need | chapter |
|---|---|---|
| a name or a sentence | a text editor | [Your first mod](#your-first-mod-in-five-minutes), [Words](#words) |
| music | sound files | [Music and sounds](#music-and-sounds) |
| prices, weapons, monsters, what is in a chest | a hex editor | [Numbers](#numbers) |
| something that somebody has made as a patch | the patch | [Patches and files](#patches-and-files) |
| the music of another game, from the player's own disc of it | patience | [Music from another disc](#music-from-another-playstation-disc) |
| how the game behaves | that cannot be a mod | [What a mod cannot do](#what-a-mod-cannot-do) |

And whatever a mod changes, the player can have [choices](#letting-the-player-choose) for it, on a page in the settings.

**The commands on this page** begin with `holmcross`. That is the game's program, called from a command line:

| | how |
|---|---|
| Windows | open the game's folder in Explorer, type `cmd` in the address bar, and write `Holmcross.exe` for `holmcross` |
| Linux, Steam Deck | open a terminal in the game's folder, and write `./Holmcross` |
| Mac | the same, and write `Holmcross.app/Contents/MacOS/Holmcross` |
| Android | there is none: make the mod on a computer |

None of these commands changes anything in the game. You can make mods without them, but `--check-mods` finds your mistakes for you.

## Your first mod in five minutes

The game has an item "Heal Berry". This mod calls it "Healing Berry", wherever the game says it.

1. **Find the folder `mods`.** In the game press F1 (or both sticks), and choose "Mods". The page makes the folder if there is none, and says where it is.
2. **Make a folder in it,** with the name of your mod: `My words`.
3. **Make a file `mod.txt` in that folder** with a text editor, with these lines:

```ini
name    My words
author  Me
about   The Heal Berry has a better name.

text    "Heal Berry" = "Healing Berry"
```

   In Windows' Notepad choose "Save as" and write `"mod.txt"` with the quotes, or it becomes `mod.txt.txt`.

4. **Look whether it is right:**

```sh
holmcross --check-mods
```

   It says in how many places the game has the word. If something is wrong, it says in which line and what.

5. **Start the game.** A new mod is on at once, and a line says so. Look at your items. To switch it off: F1, "Mods".

The folder now looks like this:

```text
mods/
    My words/
        mod.txt
```

That is a whole mod. Every other kind works the same way: a folder, files in it, and a `mod.txt` if there is more to say.

`holmcross --new-mod="My second mod"` makes a folder with a `mod.txt` to begin with. It works as it is, and it says in its own lines how to go on.

### Sharing it

Pack the folder as a `.zip` and give that file to others. They put it into their folder `mods`, as it is: nobody has to unpack anything. A `.7z` or `.rar` cannot be read.

**What you may share is what you made yourself:** your words, your sounds, your `mod.txt`, and patches. A patch says what is different and does not have the game in it.
Never share files of a game's disc, neither of this game nor of another, and no music that you got out of a game. That is why the port reads patches at all, and why a mod with another game's music asks for the player's own disc.
A song from a record is not yours either, even when you have recorded it from there.

When you make a new version, give it another `version` and keep its `name`, and the names of what can be chosen. Then the player's choices stay as they are.

### Examples to look into

They lie beside this page, in the folder [`mods`](mods/): with the game that is its folder `modding`, in the source `port`. You may do with them what you like. Copy one into your own folder `mods` to try it.

| | shows |
|---|---|
| `translation-fixed` | words: "Homunculus" for the game's "Holmcross", "Gepetto" for its "Zepet", each to switch off |
| `example-music` | sounds: for a battle, the title and the map of the world, with choices |
| `example-choices` | patches: other prices, and a stronger item |
| `wild-arms-2-music` | music from another game's disc, 110 pieces with 25 things to choose |

## Words

```ini
name    Translation fixed
text    "Holmcross" = "Homunculus"
text    "Zepet" = "Gepetto"
```

On the left the game's words, on the right yours. That counts everywhere: in what people say, in menus, in battles, on the port's own maps. Any number of lines.

**Which words are meant**

- *Whole ones.* `"Zepet"` is not found in "Zepetto", but in "Zepet's": the `'s` stays behind the new word. For a plural write a line of its own.
- *Several in a row* are good too, up to 200 letters: a whole sentence. A space on the left also stands for a new line in the game's text.
- *Large and small letters.* The word is found however it is written. Where the game writes it as you do, your new word comes as you wrote it. Elsewhere it follows the game: "HOLMCROSS" becomes "HOMUNCULUS", and "holmcross" "homunculus".
- *How the game spells it* is what counts. The old man is called "Zepet" there, not "Zepett". `--check-mods` says when the game never says a word.

**What fits**

- What people say is broken into lines anew where that is needed, 32 letters in each. When a page becomes longer than the box, the player gets the rest by one more press. `--check-mods` says how often that happens.
- In a menu a name has the room that the menu has. The longest names of items have 13 letters, those of places 15. A longer one runs into what stands beside it; nothing breaks, but it looks bad, and `--check-mods` tells you.
- *Letters:* those of English, digits and the usual signs. The game has no picture of an "é" or an "ü", so there are none.

**What stays**

- The names that the player has given to the characters, and to an ARM, a Fast Draw or a spell.
- A few words that are pictures, such as those on the title, and some short ones that are in the port itself: "OK?", "MISS!".
- The saves. They have nothing of your words in them: a save made with the mod is the same as one without.

Where two lines fit the same place, the longer one wins, and of two mods the one further down on the page. What was changed once is not looked through again, so `"Rudy" = "Jack"` and `"Jack" = "Rudy"` change places.

A whole translation can be made this way, sentence by sentence, as long as English letters are enough for it and 10,000 lines. Nobody has done one yet.

## Music and sounds

A sound file plays in place of a piece of the game's music. For one song you need no `mod.txt`: give the file the name of the piece.

```text
mods/
    My battle/
        music/
            tune-DCE85F3C.ogg
```

**Which piece is which?** `tune-DCE85F3C` is the usual battle. All 147 have such a name, and this lists them, with their length and the maps where each is heard:

```sh
holmcross --list-music
```

To hear them, let it write them all as sound files into a folder. That takes half a minute and 820 MB. They are the game's music: do not pass them on.

```sh
holmcross --list-music=pieces
```

**The file** is Ogg Vorbis (`.ogg`) or WAV. Every sound editor can write both, for example Audacity, which is free: choose 44100 Hz, stereo. MP3, FLAC and Opus are not read. Behind the name of the piece there may be a space and
anything else: `tune-DCE85F3C my battle.ogg`.

**What repeats, and how loud.** A tune of the game plays for ever, so your file begins again at its end. Mostly you want something better: a beginning that is heard once, and then a part that repeats. With a `mod.txt` you say so:

```ini
name    My music
author  Me

music   tune-DCE85F3C = music/battle.ogg ; from 4.5 ; to 61.25 ; loudness auto
music   tune-A44EDC6B = music/won.ogg ; once ; loudness auto
music   tune-0E31051A, tune-4958D3BD = music/town.ogg ; loudness 60
```

- `from 4.5 ; to 61.25`: it plays from the beginning to 61.25 seconds, goes back to 4.5, and so on. Look the two places up in the sound editor: they have to sound alike, best at the first beat of a bar. Without `to` it plays to the end of the file.
- `once`: it does not repeat.
- `loudness auto`: as loud as the piece that it stands for. That is nearly always what you want. `loudness 60` is 60 percent of what is in the file. The game's music is soft; a finished song wants 40 to 60.

An Ogg Vorbis file may have the tags `LOOPSTART` and `LOOPLENGTH`, counted in samples, and a WAV its own loop, as programs for game music write them. Those count where neither `from` nor `to` is given.

**Which pieces there are.** *Tunes* (`tune-` and eight digits) repeat. *Tracks* and *voices* (`disc-M00-0` and the like) are recorded on the disc, play once, and always end when the game's own does, for scenes wait for them. The sounds of
steps, blows and menus have no names, so no mod can change them yet.

## Letting the player choose

What you put under an `option` is something the player can choose, on a page of its own in the settings: F1, "Mods", your mod. Nothing more is needed.

**A choice of sounds.** `for` says which piece of the game it is about, and each `value` is a sound. One without a sound leaves the game's own:

```ini
name    Battles of mine
option  Ordinary battles
help    What plays in most battles.
for     tune-DCE85F3C
value   This game's
value   Guitar = music/guitar.ogg ; from 4.5 ; loudness auto
value   Piano = music/piano.ogg ; loudness auto
default Guitar
```

**On or off.** What stands under a `switch` counts while it is on:

```ini
name    Translation fixed
switch  Homunculus
help    For "Holmcross", as the game calls it.
  text  "Holmcross" = "Homunculus"
switch  Gepetto
  text  "Zepet" = "Gepetto"
default Off
```

**Patches and files to choose from.** Each stands in a folder of its own in the mod, and `use` names the folder:

```ini
name    Prices
option  Price of a Heal Berry
value   As ever
value   Cheap
  use   cheap
value   Dear
  use   dear
```

```text
mods/
    Prices/
        mod.txt
        cheap/
            WILDARMS.EXE.ips
        dear/
            WILDARMS.EXE.ips
```

**Everything together,** under titles:

```ini
name    A bit of everything
heading Battles
option  Music
for     tune-DCE85F3C, tune-B6F6509A
value   This game's
value   Mine = music/battle.ogg ; loudness auto
switch  Harder
  use   harder
default Off
heading Words
option  The being is called
value   Holmcross
value   Homunculus
  text  "Holmcross" = "Homunculus"
value   Living doll
  text  "Holmcross" = "Living Doll"
default Homunculus
```

Music and words change at once when the player chooses. What changes the disc counts when the game begins anew, and the page offers that. The player's choices are kept for them; your files stay as they are.

## Numbers

Prices, strength, HP and the like are numbers in the files of the disc. As an example a Heal Berry that costs 100 Gella instead of 20.

**1. Take the files out of your disc.** This writes them to a folder `work`, 222 MB, and beside them `places.txt`:

```sh
holmcross --disc-files=work
```

`places.txt` says where the numbers are: of all items, ARMs, Fast Draws and spells, of what enemies do, of the monsters in every battle, and what is in every chest. Look for "Heal Berry". The line says `price 20 (at 02DC6)`.

**2. Change it with a hex editor.** That is a program that shows a file as numbers: HxD on Windows, Hex Fiend on a Mac, GHex on Linux; all are free. Open `work/EXE/WILDARMS.EXE` and go to the place `2DC6`. There stands `14 00`. Write `64 00` over it, and save.

- These numbers are hexadecimal: 14 is 20, and 64 is 100. The calculator of your computer changes one into the other, in its mode for programmers.
- A number of two bytes has its *lower byte first*: 300 is 012C, and stands there as `2C 01`.
- Write over what is there. Never add or remove a byte: all behind it would be in the wrong place.

**3. Try it.** Put the changed file into a mod, by its name:

```text
mods/
    Dear berries/
        WILDARMS.EXE
```

```sh
holmcross --check-mods
```

It says "1 bytes": the port has compared your file with the disc and takes only what is different. Start the game anew, and look in a shop.

**4. Make a patch of it,** for the changed file is still the game's, and you may not share it. How that is done is the next chapter. Then take `WILDARMS.EXE` out of the mod and put `WILDARMS.EXE.ips` in.

Good to know:

- *A monster* has its numbers in every battle where it is met, so change it in each of them. Its HP stands there twice, now and at most: `places.txt` tells the first place, and the second is four bytes further. Both have four bytes.
- *What is in a chest* is the number of an item, as `places.txt` counts them, in two bytes. Or it is money: 65536 less the amount. 200 Gella are 65336, FF38, and stand as `38 FF`.
- *What a help line says* does not change with the number. If the berry gives back 400 HP, change the words as well: `text "Recover 200HP" = "Recover 400HP"`.

## Patches and files

What the port reads, in a folder or a `.zip`:

| | |
|---|---|
| a changed file of the disc, by its name | `CDSTG.BIN`, or `BIN/CDSTG.BIN` in a folder `BIN`. For yourself only |
| a patch for one file, by the file's name | `WILDARMS.EXE.ips`, `CDSTG.BIN.xdelta` |
| a patch for the whole disc image, by any name | `.ppf` (1, 2 and 3), `.xdelta`, `.vcdiff`, `.ips` |

A patch for the whole image is for the usual one, a `.bin` with 2352 bytes a sector and 637,163,856 bytes in all. A patch may lie in the folder `mods` alone: then it is a mod without a page of its own to choose from.

**Making a patch from a changed file.** You need the file as it was, from `--disc-files`, and yours.

- *Small files* (all of `EXE` and `SYS`): Floating IPS ("Flips") on Windows and Linux. "Create patch", the old file, the new one, and as the kind **IPS**, not BPS, which is not read here. Call it `WILDARMS.EXE.ips`.
- *Large ones* (`CDSTG.BIN` with the maps, `CDEN.BIN` with the monsters): an IPS reaches only the first 16 MB. Take xdelta, `xdelta3` on the command line or the program Delta Patcher:

```sh
xdelta3 -e -s work/BIN/CDEN.BIN changed/CDEN.BIN CDEN.BIN.xdelta
```

- *A whole disc image* that you have changed with some other tool: `xdelta3` in the same way, with the two images. The port only looks at what is different, so the size does no harm.

`xdelta3` may pack what it writes as it likes, but not with `-S djw` or `-S fgk`.

**When it is taken.** A patch that was made for another disc, such as the European or the Japanese one, is refused where that can be seen: by the check sums in an xdelta, by the block in a PPF 2 or 3. An IPS says nothing about it, so write in `about` what it is for.

## Which file has what

What this project knows, and what one can do with it today.

| | in | how to change it |
|---|---|---|
| every text: what people say, names, help, messages | `EXE/WILDARMS.EXE`, `BIN/CDSTG.BIN` | the line `text`. By hex editor only by writing over it, no longer than before |
| items, weapons, ARMs, Fast Draws, spells, what enemies do | `EXE/WILDARMS.EXE` | hex editor, with `places.txt` |
| monsters: HP, strength, money, what they leave | `BIN/CDEN.BIN` | the same |
| what is in chests, pots and crates | `BIN/CDSTG.BIN` | the same |
| who stands where, what happens, which battles come where, what a shop sells | `BIN/CDSTG.BIN` | the scripts and tables of the maps: see below |
| music | many | sound files, as above; not in these files |
| the pictures of maps, people, windows and icons | `BIN/CDSTG.BIN`, `SYS/SY0.BIN`, `SYS/SY1.BIN`, `SYS/CH_*.BIN`, `SYS/PC*.BIN` | **no tool.** Most are packed, and nobody has written down how to put changed ones back |
| the models and pictures of battles | `BIN/CDEN.BIN` (monsters), `BIN/CDPL00.BIN`, `CDPL01.BIN` (the three), `BIN/CDFLR.BIN` (places), `BIN/CDEF.BIN`, `BIN/CDGD.BIN` (spells, Guardians) | **no tool** |
| the pictures of the title | `SYS/OP0.BIN` | **no tool** |
| films and speech | `STR/*.STR`, `IXA/*.IXA` | a whole file with 2352 or 2336 bytes a sector, made by a tool for PlayStation films. Not tried with one of others |

**The scripts of the maps.** Whoever can use the source of this project gets a listing of every map from their own disc with `tools/dk make maps`: its people, tables, battles, texts, and its scripts command by command, each with its place. How they are
built is in [`reports/mapdata.md`](../reports/mapdata.md). A number in there can be changed by hex editor, as long as nothing becomes longer. The place in `CDSTG.BIN` is

    the map's number x 91000 + the last five digits of the address - 4F000        (all hexadecimal)

For map 5 and the address 4F947 that is 2D5947. There is no tool that makes a map from a changed listing, so whole new scenes cannot be made yet.

WA1Tools (https://github.com/cebix/wa1tools), by others, takes the texts out of these files and puts them back. What it makes is changed files, so step 4 above goes for it too. It was not tried with this port.

## Trying it, and what goes wrong

**Without a window,** what is wrong with any mod in the folder:

```sh
holmcross --check-mods
```

**Another folder,** to work in without touching your own mods, and **one mod alone** for this start:

```sh
holmcross --check-mods --mods=try
```

`holmcross --mods=try --mod="My words"` starts the game that way, and `holmcross --no-mods` without any. None of that is kept.

**The log.** `log.txt` beside your saves says at each start which mods there are, how much each changes, and how long that took. When the game stops with a report, that names the mods too.

| it says | what it is |
|---|---|
| `mod.txt, line 4: ...` | a mistake in that line. Where "(the rest works)" stands behind it, the mod is used all the same |
| `the game never says "..."` | another spelling. Look how the game writes it |
| `Nothing in it is different from the disc. Files go by their names on it, as CDSTG.BIN.` | a file has another name than on the disc, or it is the disc's own. Or your text file is called `mod.txt.txt` |
| `It changes nothing of this disc.` | the patch was made of twice the same file, or this disc has the change already |
| `It was made for another disc: ...` | mostly the European disc. Such a patch cannot be made to fit |
| `It is packed in a way that cannot be read here. ...` | a `.7z` or `.rar`: pack it as a `.zip` |
| `This kind of patch cannot be read here. ...` | a BPS, for example. Make it anew as an IPS or an xdelta |
| `There are 2 patches for the whole disc in it, ...` | a zip or folder with several versions. Say with `use` which one is meant, or make them choices |
| `It changes machine code (in ...). ...` | see the next chapter |

If the mod is fine and yet nothing changes:

- Is it on? F1, "Mods".
- Files of the disc and patches count from the next start of the game, or by "Begin anew with this choice" on that page.
- A save state has in it what the game had loaded. A new price is there after the next start and a save from the memory card.
- Another mod further down on the page changes the same. The page says so.

## What a mod cannot do

- **New behaviour.** The program of the game was written again for this port, and the one on the disc never runs. So a patch that changes the program's code would do nothing, and is refused, with the name of the file. Numbers, words, pictures, scripts and
  music are data, and those are read from the disc. If you want other behaviour, that is work on the port itself: its source is open.
- **Other discs of this game.** The port plays the American one (SCUS-94608). Mods for the European or Japanese one have all in other places.
- **The port's own texts.** Its settings, and some 160 short texts that were compiled in, such as "OK?" and "MISS!".
- **Longer files, mostly.** A file may be longer than the disc's, but the game reads most of them by sizes it knows and never looks behind the old end.

Limits that you may meet: 64 mods; in one 64 options with 32 values each, 10,000 lines of music, words and files, and a `mod.txt` of 1 MB; a `.zip` of 2 GB and 10,000 files; 64 MB for a sound file that is packed in a zip. A sound in a folder, or one that the zip has unpacked ("store"), may be longer.

## All that mod.txt can say

`mod.txt` is a text file at the top of a mod: a folder, or a `.zip` of one. It says what the mod is called, what the player can choose, and what belongs to which choice. A mod does not need one: without it
everything in the mod counts, and the page has only "on" and "off".

One line is one thing: a word, and behind it what it is about. Blank lines are passed over, and lines that begin with `#`. The first word may be written large or small. In front of a line there may be
spaces, to show what belongs together; they mean nothing. What is more to say of one thing stands behind a semicolon in the same line: `; from 12.5 ; to 95.25`.

All files are named from the folder where `mod.txt` is, with `/` between folder and file. A name with `=` or `;` in it stands in quotes: `"music/a;b.ogg"`.

### What the mod is

| line | |
|---|---|
| `name My arrangements` | what the page calls it, up to 34 letters. Without it: the name of the file or folder |
| `author Somebody` | |
| `version 1.2` | whatever you call it |
| `about A line or two.` | more than once: they become one text. Up to 300 letters |
| `needs 0.1.0` | the oldest Holmcross that it works with. An older one says so and does not use the mod |

### What is in it

| line | |
|---|---|
| `use strong` | a folder in the mod, with all that a mod can have in it: files of the disc, patches for them, a folder `music` |
| `use patches/hard.ips` | one patch for the whole disc |
| `use BIN/CDSTG.BIN.ips` | one file of the disc, or a patch for one |
| `music tune-DCE85F3C = music/guitar.ogg` | a sound file for a piece of the game's music |
| `music tune-DCE85F3C, tune-B6F6509A = guitar` | for several, and the sound is a `piece` (below) |
| `text "Heal Berry" = "Healing Berry"` | other words in the game's texts: "Words" above has the rules |

**What `mod.txt` names counts only where it is named.** All other files of the mod count always, as in a mod without `mod.txt`. So what belongs to a choice can never count beside it by mistake.

A sound may have, behind semicolons:

| | |
|---|---|
| `from 12.5`, `to 95.25` | seconds: what repeats. Without `to`: to the end |
| `once` | it does not repeat |
| `loudness 80` | percent of what it is, up to 400 |
| `loudness auto` | as loud as the piece of the game that it stands for: the port measures both. `loudness auto 80`: 80 percent of that |

### What the player can choose

```ini
heading Battles

option  Ordinary battles
help    What plays in most battles.
for     tune-DCE85F3C
value   This game's
value   Guitar = music/guitar.ogg ; loudness 60
value   Piano = music/piano.ogg ; loudness 60

option  Strength of monsters
value   As ever
value   More
  use   more
value   Much more
  use   much more
default More

switch  Music on the world map
  music tune-0E31051A = music/map.ogg
```

| line | |
|---|---|
| `heading Battles` | a title on the page, above the options that follow |
| `option NAME` | something to choose. The page shows name and value in one line: together at most 34 letters |
| `help TEXT` | what the page says of the option, up to 76 letters |
| `for tune-..., tune-...` | the pieces of the game's music that the option is about |
| `value NAME` | one that can be chosen. What stands under it (`use`, `music`, `text`) counts while it is chosen |
| `value NAME = SOUND` | short for a value with a line `music` in it, for all pieces of `for` |
| `default NAME` | the value that it has at first. Without it: the first one |
| `switch NAME` | an option with the values "Off" and "On". What stands under it counts while it is on. It is on at first, unless `default Off` |

- A value with nothing under it changes nothing: the game's own stays.
- What stands before the first `option` counts always.
- Lines under one value count in their order: where two change the same, the later one wins. The same goes for the options.
- Up to 64 options, and 32 values for each.
- Music and words change at once when the player chooses. What changes the disc works when the game begins anew, and the page says so.
- The player's choice is kept by the names of option and value. In a new version of the mod keep those names, and the choice stays.

### Music from another PlayStation disc

A mod may play music that is on the disc of another game. Only `mod.txt` says where; the disc is the player's own. Nobody may pass such a disc on, so the mod comes without it, and the player puts the image
beside it: into the zip, into the mod's folder, or into the folder `mods`. It may have any name: the port knows it by the program that the disc starts with.

```ini
disc   wa2 = SCUS_944.84 ; title Wild Arms 2, disc 1 ; echo 3 0x2000

piece  battle      = wa2:SYS/SYSSND.BIN ; bank 0x10860 ; samples 0x10F60 ; tunes 0x29AE0 ; tune 0
piece  castle      = wa2:STG/STGMAP.BIN ; set 0x7F000 ; tune 1
piece  title       = wa2:SYS/TIT.BIN ; bank 0x20 ; samples 0x468 ; sequence 0x25F98
piece  recorded    = wa2:IXA/E15.IXA ; sectors 0-19701 ; xa 1 0 ; from 3.2 ; to 60
piece  my guitar   = music/guitar.ogg ; from 3.2 ; to 60

option Ordinary battles
for    tune-DCE85F3C
value  This game's
value  Its battle = battle
value  A castle = castle ; loudness 80
```

| line | |
|---|---|
| `disc NAME = BOOT` | a disc by the file that it starts (`BOOT` in its `SYSTEM.CNF`), and a short name for it in this file |
| ` ; title TEXT` | what the page calls it when it asks for it |
| ` ; echo KIND DEPTH` | the echo of its music: one of the console's kinds 0 to 9 and how much, 0 to 0x7FFF. A piece may have another |
| `piece NAME = DISC:FILE` | a piece of its music, by a name of its own that `music` and `value` can use. The file as it is called on that disc |
| `piece NAME = FILE` | the same for a sound file of the mod: its loop is said once then |

Where in the file it is, in bytes from its start; numbers are decimal, or `0x` and hexadecimal:

| | the disc has |
|---|---|
| `set AT` | a pack with a head: the places of instruments, samples and up to four tunes |
| `bank AT ; samples AT ; tunes AT` | the three parts without a head |
| `bank AT ; samples AT ; sequence AT` | the same with one tune, which is not packed |
| `tune 0` to `tune 3` | which one; without it the first |
| `sectors FIRST-LAST ; xa FILE CHANNEL` | recorded sound (XA) in these sectors of the file. `from`, `to` and `once` as with a sound file |

- The notes are read in the later format of Sony's own library ("SShd", "SSsq"), of which some games of 1999 and 2000 made use. Which game has it where is for you to find out.
- A tune repeats as its notes say. It is as loud as the piece it stands for (`loudness auto`), unless a `loudness` is given: that one is then percent of this.
- The port makes a piece when it is first wanted, one or two seconds long, and keeps it. The game's own plays until then.

### Music without a mod.txt

A mod that is only music needs no `mod.txt`: the files' names are enough, as above. For files with other names, and for what repeats, there may be a `music.txt` beside them, in the folder `music`:

```music.txt
loudness 60
tune-DCE85F3C = battle.ogg ; from 4.5 ; to 61.25
disc-M00-1, disc-M00-2 = "slow; and long.wav" ; once ; loudness 90
```

It has no choices. `loudness` in a line of its own counts for all files of the folder. In a new mod take `mod.txt`, which can say all of this and more.

### What is wrong

`--check-mods` says every mistake of every mod, with its line. The page "Mods" says the first one.

- A mistake in what the player can choose, or a file for `use` that is not there: the mod cannot be used.
- A mistake in a line about music or words: the game's own is heard or read there, and all else works.
- A word that Holmcross does not know: the line is passed over. It may be one of a later Holmcross; `needs` says so.
