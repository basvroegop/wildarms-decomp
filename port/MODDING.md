# Making mods for Holmcross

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

**What `mod.txt` names counts only where it is named.** All other files of the mod count always, as in a mod without `mod.txt`. So what belongs to a choice can never count beside it by mistake.

A sound may have, behind semicolons:

| | |
|---|---|
| `from 12.5`, `to 95.25` | seconds: what repeats. Without `to`: to the end |
| `once` | it does not repeat |
| `loudness 80` | percent of what it is, up to 400 |
| `loudness auto` | as loud as the piece of the game that it stands for: the port measures both. `loudness auto 80`: 80 percent of that |

### What the player can choose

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

| line | |
|---|---|
| `heading Battles` | a title on the page, above the options that follow |
| `option NAME` | something to choose. The page shows name and value in one line: together at most 34 letters |
| `help TEXT` | what the page says of the option, up to 76 letters |
| `for tune-..., tune-...` | the pieces of the game's music that the option is about |
| `value NAME` | one that can be chosen. What stands under it (`use`, `music`) counts while it is chosen |
| `value NAME = SOUND` | short for a value with a line `music` in it, for all pieces of `for` |
| `default NAME` | the value that it has at first. Without it: the first one |
| `switch NAME` | an option with the values "Off" and "On". What stands under it counts while it is on. It is on at first, unless `default Off` |

- A value with nothing under it changes nothing: the game's own stays.
- What stands before the first `option` counts always.
- Lines under one value count in their order: where two change the same, the later one wins. The same goes for the options.
- Up to 64 options, and 32 values for each.
- Music changes at once when the player chooses. What changes the disc works when the game begins anew, and the page says so.
- The player's choice is kept by the names of option and value. In a new version of the mod keep those names, and the choice stays.

### Music from another PlayStation disc

A mod may play music that is on the disc of another game. Only `mod.txt` says where; the disc is the player's own. Nobody may pass such a disc on, so the mod comes without it, and the player puts the image
beside it: into the zip, into the mod's folder, or into the folder `mods`. It may have any name: the port knows it by the program that the disc starts with.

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

### What is wrong

`--check-mods` says every mistake of every mod, with its line. The page "Mods" says the first one.

- A mistake in what the player can choose, or a file for `use` that is not there: the mod cannot be used.
- A mistake in a line about music: the game's own plays there, and all else works.
- A word that Holmcross does not know: the line is passed over. It may be one of a later Holmcross; `needs` says so.
