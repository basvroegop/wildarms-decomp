# BIN\CDSTG.BIN: which map each program is

Source: the location-name table at 0x80018198 in WILDARMS.EXE: 128 pointers into the strings at
0x80018398-0x800186C7 ("Filgaia", "Elw World", "Surf Village", ...). The index is the map id
`D_80133DD8.unk_6`, which Fld_SeekMap (fld_load) uses as the entry number in CDSTG.BIN (reports/overlays.md
section 6), so entry n of CDSTG.BIN is the program of the map named by entry n of this table.

**Evidence** (2026-11-28):
- The table has 128 entries, as CDSTG.BIN has; entry 25 is the empty string, and CDSTG entry 25 is the
  one without a program.
- Checked at run time with the recomp (supporting evidence only, AGENTS.md section 4): a save made at
  "Surf Village" (the load menu shows that name) loads CDSTG.BIN +0x122000 = entry 2, and
  `D_80133DD8.unk_6` is 2 afterwards.

**Use:** naming evidence for the map units (R7, strings in the EXE): `src/cdstg<nnn>/map_<nnn>_<place>.c`. The
place is the one of `reports/overlays.md`, section 6 ("The places"), which corrects this table for maps 120,
123 and 125. The table itself is main data in the shared table block 0x80011A90-0x8001E50C (no owner yet).
Entries 74-109 have an empty name: maps that the save menu never names (perhaps sub-areas or event maps), not
checked.

| map id | module | location | note |
|---|---|---|---|
| 0 | cdstg000 | Filgaia |  |
| 1 | cdstg001 | Elw World |  |
| 2 | cdstg002 | Surf Village |  |
| 3 | cdstg003 | Curan Abbey |  |
| 4 | cdstg004 | Adlehyde |  |
| 5 | cdstg005 | Adlehyde |  |
| 6 | cdstg006 | Adlehyde Castle |  |
| 7 | cdstg007 | Milama Village | no map code (only the 0x20-byte main) |
| 8 | cdstg008 | Baskar Village |  |
| 9 | cdstg009 | Port Timney |  |
| 10 | cdstg010 | Timney Harbor |  |
| 11 | cdstg011 | Saint Centour |  |
| 12 | cdstg012 | Ship Graveyard |  |
| 13 | cdstg013 | Rosetta Town |  |
| 14 | cdstg014 | Court Seim |  |
| 15 | cdstg015 | Tarjon Village |  |
| 16 | cdstg016 | Vassim's Lab |  |
| 17 | cdstg017 | Ancient Arena |  |
| 18 | cdstg018 | Elw Pyramid |  |
| 19 | cdstg019 | Sealed Library |  |
| 20 | cdstg020 | Curan Abbey |  |
| 21 | cdstg021 | Isolated Guild |  |
| 22 | cdstg022 | Isolated Guild |  |
| 23 | cdstg023 | Adlehyde |  |
| 24 | cdstg024 | Forest Mound |  |
| 25 | cdstg025 | (empty string) | no program (no header, no code) |
| 26 | cdstg026 | Graveyard Docks |  |
| 27 | cdstg027 | Adlehyde |  |
| 28 | cdstg028 | Adlehyde Castle |  |
| 29 | cdstg029 | Adlehyde |  |
| 30 | cdstg030 | Adlehyde |  |
| 31 | cdstg031 | Adlehyde |  |
| 32 | cdstg032 | Adlehyde |  |
| 33 | cdstg033 | Adlehyde |  |
| 34 | cdstg034 | Sacred Shrine |  |
| 35 | cdstg035 | Berry Cave |  |
| 36 | cdstg036 | Memory Temple |  |
| 37 | cdstg037 | Lolithia's Tomb |  |
| 38 | cdstg038 | Mountain Pass |  |
| 39 | cdstg039 | Secret Passage | no map code (only the 0x20-byte main) |
| 40 | cdstg040 | Guardian Shrine |  |
| 41 | cdstg041 | Mount Zenom |  |
| 42 | cdstg042 | Maze of Death |  |
| 43 | cdstg043 | Sweet Candy |  |
| 44 | cdstg044 | Cage Tower |  |
| 45 | cdstg045 | Sand River |  |
| 46 | cdstg046 | Pleasing Garden |  |
| 47 | cdstg047 | Ghost Ship |  |
| 48 | cdstg048 | Volcannon Trap |  |
| 49 | cdstg049 | Tripillar |  |
| 50 | cdstg050 | Giant's Cradle |  |
| 51 | cdstg051 | Epitaph Sea |  |
| 52 | cdstg052 | Sacred Shrine |  |
| 53 | cdstg053 | Photosphere |  |
| 54 | cdstg054 | Dragon Shrine |  |
| 55 | cdstg055 | Wandering Isle |  |
| 56 | cdstg056 | Dead Sanctuary |  |
| 57 | cdstg057 | Demon's Lab |  |
| 58 | cdstg058 | Gate Generator |  |
| 59 | cdstg059 | Forest Prison |  |
| 60 | cdstg060 | De Le Metalica |  |
| 61 | cdstg061 | Gemini's Corpse |  |
| 62 | cdstg062 | Heaven Corridor |  |
| 63 | cdstg063 | Pandemonium |  |
| 64 | cdstg064 | Arctica Castle |  |
| 65 | cdstg065 | Gate Generator |  |
| 66 | cdstg066 | Ka Dingel |  |
| 67 | cdstg067 | Malduke |  |
| 68 | cdstg068 | Gate Generator |  |
| 69 | cdstg069 | Malduke |  |
| 70 | cdstg070 | The Abyss |  |
| 71 | cdstg071 | Malduke |  |
| 72 | cdstg072 | Malduke | no map code (only the 0x20-byte main) |
| 73 | cdstg073 | Malduke |  |
| 74 | cdstg074 | (empty string) |  |
| 75 | cdstg075 | (empty string) | no map code (only the 0x20-byte main) |
| 76 | cdstg076 | (empty string) |  |
| 77 | cdstg077 | (empty string) |  |
| 78 | cdstg078 | (empty string) |  |
| 79 | cdstg079 | (empty string) |  |
| 80 | cdstg080 | (empty string) |  |
| 81 | cdstg081 | (empty string) |  |
| 82 | cdstg082 | (empty string) | no map code (only the 0x20-byte main) |
| 83 | cdstg083 | (empty string) |  |
| 84 | cdstg084 | (empty string) |  |
| 85 | cdstg085 | (empty string) | no map code (only the 0x20-byte main) |
| 86 | cdstg086 | (empty string) |  |
| 87 | cdstg087 | (empty string) |  |
| 88 | cdstg088 | (empty string) |  |
| 89 | cdstg089 | (empty string) |  |
| 90 | cdstg090 | (empty string) | no map code (only the 0x20-byte main) |
| 91 | cdstg091 | (empty string) |  |
| 92 | cdstg092 | (empty string) |  |
| 93 | cdstg093 | (empty string) | no map code (only the 0x20-byte main) |
| 94 | cdstg094 | (empty string) | no map code (only the 0x20-byte main) |
| 95 | cdstg095 | (empty string) |  |
| 96 | cdstg096 | (empty string) |  |
| 97 | cdstg097 | (empty string) | no map code (only the 0x20-byte main) |
| 98 | cdstg098 | (empty string) |  |
| 99 | cdstg099 | (empty string) | no map code (only the 0x20-byte main) |
| 100 | cdstg100 | (empty string) |  |
| 101 | cdstg101 | (empty string) | no map code (only the 0x20-byte main) |
| 102 | cdstg102 | (empty string) |  |
| 103 | cdstg103 | (empty string) | no map code (only the 0x20-byte main) |
| 104 | cdstg104 | (empty string) |  |
| 105 | cdstg105 | (empty string) |  |
| 106 | cdstg106 | (empty string) |  |
| 107 | cdstg107 | (empty string) |  |
| 108 | cdstg108 | (empty string) |  |
| 109 | cdstg109 | (empty string) |  |
| 110 | cdstg110 | Forgotten Ruins | no map code (only the 0x20-byte main) |
| 111 | cdstg111 | Illusion Temple | no map code (only the 0x20-byte main) |
| 112 | cdstg112 | Deserted Island | no map code (only the 0x20-byte main) |
| 113 | cdstg113 | Ancient Altar | no map code (only the 0x20-byte main) |
| 114 | cdstg114 | Snow Ravine | no map code (only the 0x20-byte main) |
| 115 | cdstg115 | Photosphere | no map code (only the 0x20-byte main) |
| 116 | cdstg116 | Adlehyde Castle |  |
| 117 | cdstg117 | Adlehyde |  |
| 118 | cdstg118 | Berry Cave |  |
| 119 | cdstg119 | Lolithia's Tomb |  |
| 120 | cdstg120 | Mountain Pass |  |
| 121 | cdstg121 | Sweet Candy |  |
| 122 | cdstg122 | Cage Tower |  |
| 123 | cdstg123 | Sand River |  |
| 124 | cdstg124 | Volcannon Trap |  |
| 125 | cdstg125 | Wandering Isle |  |
| 126 | cdstg126 | Gemini's Corpse |  |
| 127 | cdstg127 | (empty string) |  |
