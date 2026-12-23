# Wild Arms (USA, SCUS-94608): matching decomp, code rules en projectprofiel

Dit is het projectprofiel voor de skill `decomp-code-rules`. Het profiel gaat boven de skill. Rulenummers (R1-R37)
verwijzen naar de catalogus van die skill. Feiten met **[geverifieerd]** zijn op 2026-11-24 op onze eigen dump
gemeten. **[aanname]** moet nog bevestigd worden voordat er op gebouwd wordt.

## 0. Waarom: de lezerstest

Het doel is bron die (a) byte-voor-byte dezelfde code geeft met de originele compiler, en (b) leest alsof een
programmeur van Media.Vision hem in 1996 schreef. Gelijke bytes zijn het bewijs, leesbare bron is het doel.

- **Wet 1, de bytes winnen.** Een stijlwijziging mag de output niet veranderen. Bij conflict houd je de bytes en
  schrijf je `// RULE-EXCEPTION: <rule>, <reden uit de bytes>`.
- **Wet 2, gelijke bytes zijn niet genoeg.** Een functie telt pas als matched als ze ook alle [match]-rules haalt:
  R1, R2, R4, R13, R17 en R18. Anders heet ze `MATCH-PENDING`. Placeholdernamen (R7) blokkeren geen match. Ze
  zijn open naamwerk.

## 1. Target [geverifieerd]

Bron: `playstationdisc.chd` (archive.org `psx_wildarms`, MD5 `894637564345033fcd5f4a63eccc8a6e`), uitgepakt
naar `disc/Wild Arms (USA).bin/.cue`.

| | waarde |
|---|---|
| Track 01 (MODE2/2352) | 637163856 bytes, MD5 `19f6de83eb8b7525d7bf8eb27566ce30` (= Redump, = de recomp) |
| `SYSTEM.CNF` | `BOOT = cdrom:\EXE\SCUS_946.08;1`, TCB 4, EVENT 10, STACK 801FFFFC |
| `SCUS_946.08` | SHA-256 `856548b3…f39fc44b` (= de recomp). Text op 0x80011420, 0x23800 bytes, entry 0x80026F54 |
| `OPENING.EXE` | text op 0x80140000, 0x37000 bytes, entry 0x80149B7C |
| `WILDARMS.EXE` | **het eigenlijke spel**: text op 0x80011420 (zelfde adres als de boot-EXE), 0xC1800 bytes, entry 0x800B065C, ±2100 `jr ra` |
| overlays/data | `SYS/*.BIN` (SY0/SY1, PC0/PC1, OP0, UT0-2, CH_*), `SYS/UT0.OVR` (memory card: `bu%02X:`), `BIN/CD*.BIN`, `IXA/*.IXA`, `STR/*.STR` |

Splitsing in modules (elk een eigen splat-target): **boot** (`SCUS_946.08`), **opening** (`OPENING.EXE`),
**main** (`WILDARMS.EXE`) en per overlay een eigen segment met eigen laadadres. Die laadadressen moeten nog
uitgezocht worden. De boot-EXE en `WILDARMS.EXE` delen maar ±18% van hun 64-byte-blokken, vrijwel allemaal
PsyQ-bibliotheek. Het zijn dus verschillende programma's.

## 2. Projectprofiel

### Compiler en dialect

- **SDK [geverifieerd 2026-11-24]: PsyQ 3.7.** In `WILDARMS.EXE` zijn 238 objecten en 507 functies byte voor byte
  herkend met de publieke signatureset `lab313ru/psx_psyq_signatures`:
  - 3.7 dekt 99.072 bytes, 4.0 maar 59.972;
  - de libraryheaderwoorden dragen versiebyte `0x37`;
  - `MOUSE.OBJ` komt uit de 3.0-set.

  Namen en objecten staan in `config/symbols.main.txt`, de objecten zelf in `asm/main/psyq/<lib>/<obj>.s`.
  Versiestrings:
  - `libgpu sys.c 1.129 1996/12/25`
  - `libcd bios.c 1.81 1996/12/16`
  - `intr.c 1.74 1996/12/04`
  - `libetc pad.c 2.0 1994/07/05`
  - libgte (matrix-stackmeldingen) en libspu.

  `sim:\AF.CD` wijst op SN Systems-tooling (PCsim).
- **Compiler [geverifieerd 2026-11-24]:** **GCC 2.7.2** (decompals/old-gcc `gcc-2.7.2-psx`), `cc1 -O2 -G8`,
  daarna maspsx (`--aspsx-version=2.79 --expand-div -G8`) en GNU as met `-G8`. Proefmatches van zeven functies:

  | compiler | matches | waarop hij afvalt |
  |---|---|---|
  | 2.7.2 | 5/7 | alleen op de twee proeven die door mijn eigen declaraties nog niet klopten |
  | 2.6.3 | 4/7 | `func_800267E4` |
  | 2.8.1 | 1/7 | de wrappers en het 8-byte-frame van `Fld_IsTileAnimRunning` (was `func_8002F328`) |

  De aspsx-versie 2.79 werkt, maar is nog niet gediscrimineerd tegen naburige versies.
- **PsyQ-headers [2026-11-25]:**
  - **Versie:** Run-time Library **4.4**, uit de door de gebruiker aangeleverde `PSYQ_SDK.zip`
    (`/mnt/user/appdata/wildarms-sdk/dl/`, DTL-S2002, met daarin `Lib44.zip`). Geïnstalleerd met
    `tools/psyq-headers <zip>` in `include/psyq/` (kleine letters, inhoud letterlijk, nooit gecommit; `tools/dk`
    mount ze ook in worktrees).
  - **Waarom 4.4:** de zip heeft 3.5, 4.4, 4.5 en 4.6, maar geen 3.7. Van de libfuncties die het spel gebruikt,
    zijn er 264 identiek in 3.5 en 4.4. 44 staan alleen in 4.4, en het spel linkt die uit 3.7. 3.5 is dus te oud,
    en 4.4 is de dichtstbijzijnde complete set.
  - **Bekende verschillen 3.5 tegenover 4.4:**
    - `EnterCriticalSection`: `void` of `int`;
    - `SetDrawMove`: 1 of 4 argumenten;
    - `memset`: wel of geen prototype (een `unsigned char`-parameter verandert de call site).

    Leg zo'n geval per aanroep vast tegen de retail-bytes, met een `RULE-EXCEPTION: R6` als 3.7 aantoonbaar
    afwijkt.
  - **Gebruik:** `include/common.h` haalt `<sys/types.h>`, `<libetc.h>`, `<libgte.h>` en `<libgpu.h>` binnen. Andere
    SDK-headers (`<libcd.h>`, `<libspu.h>`, `<libsnd.h>`, `<libapi.h>`, `<stdlib.h>`, `<rand.h>`, ...) neemt een unit
    zelf op. Declareer nooit zelf een PsyQ-functie of -type (R6). `int rand( void )` in `main.h` moet nog naar de
    SDK-header.
  - **Checker:** findings binnen `include/psyq/` vervallen, want dat is vendormateriaal. Een botsing tussen de SDK
    en onze bron wordt aan onze kant gemeld.
- **`char` signedness [open]:** `-funsigned-char` staat uit tot een functie met een gewone `char` het laat zien
  (`lb` of `lbu`). Gebruik tot die tijd expliciet `s8`/`u8`.
- **`-G0` voor de battle-overlays [geverifieerd 2026-11-28]:** cdef/cdgd worden met `-G0` gecompileerd (cc1 en
  maspsx; `GSIZE` per module in de Makefile). Bewijs: geen enkele van de 655 functies spreekt iets via `$gp` aan,
  geen overlay heeft eigen `.sdata`/`.sbss`, en kleine eigen data (een CVECTOR-initialisatie van 4 bytes, losse
  `.data`-woorden) staat in retail in `.rodata`/`.data` met `lui`/`addiu`. Met `-G0` blijven alle 165 gates OK.
  CDSTG en ut0 bouwen om dezelfde reden met `-G0` (geen `$gp`-toegang; kleine data via `lui`/`addiu`). Alleen
  main, boot en opening gebruiken `-G8`.
- **`$gp`-model [geverifieerd 2026-11-25]:** maspsx kiest `$gp` zelf, net als aspsx: alleen voor de `.sdata`,
  `.sbss` en kleine commons van het eigen bestand. GNU as draait daarom met **`-G0`**, en maspsx met
  `--use-comm-section` (de standaard van ccpsx). Gevolgen voor de bron:
  - **Gp-relatief:** een global die een unit via `$gp` aanspreekt, wordt in die unit gedefinieerd. Een kleine
    global zonder initialisatie krijgt een tentatieve definitie (`s16 D_x;`, de linker maakt er een common van).
  - **Absoluut:** een unit die dezelfde global absoluut aanspreekt, ziet alleen de `extern` in de header.
  - **Verboden:** `extern T x[]` of `x[0]` om een absolute toegang te forceren. Dat is een verkeerd type (R6) en
    geen bron.

  (Eerder stond as op `-G8`. Daardoor ging elke kleine `extern` via `$gp`, en dat is fout.)
- **aspsx 2.5x [geverifieerd 2026-11-25, versie bijgesteld 2026-12-12]:** maspsx draait met `--aspsx-version=2.56`
  (was 2.60). Kenmerk: `$gp`+offset (`sym+4`) mag voor de eigen geïnitialiseerde `.sdata`, maar **nooit voor
  commons** (aspsx 2.21–2.67). Retail laat dat 16 keer zien in 11 functies.
  - **`.lcomm` (statics) [geverifieerd 2026-12-12]:** elke static op 4, grootte naar boven afgerond op 4 (aspsx
    2.08–2.56 in maspsx' testmatrix). maspsx geeft 2.60+ de regel van 2.67 (macht van twee: 8 bytes op 8, `s16`'s 2
    uit elkaar); er is geen 2.60-binary getest. Retail: fld_anim's `s32[2]` op +4 in zijn `.sbss`, `s16`-statics 4 uit
    elkaar in btl_fastdrawcmd, btl_menu, menu_name, menu_shop, menu_controller. 2.56 en 2.60 verschillen in maspsx verder
    alleen in `sltu` met een negatieve immediate, die retail nergens heeft. EU (`EU_ASPSX`) staat nog op 2.60.
  - **Ongebruikte bytes in een `.sbss`:** blijven asm in een eigen subsegment na de dot-vorm (`fld_anim_tail`,
    `btl_uppereffect_tail`). Een gat *tussen* twee statics van één bestand kan zo niet: besluit U.
  - **Gevolg:** geïnitialiseerde data moet een echte definitie met beginwaarde zijn (`RECT D_x = { ... };`) in de
    eigenaar-unit, met de dot-vorm-subsegment. Een tentatieve definitie maakt er een common van en breekt de
    offsets.
  - **Strings met asm-gebruikers:** strings waarvan de eerste gebruiker nog asm is, staan tijdelijk als
    benoemde array (`char D_x[] = "%4d";`). Zodra die gebruiker C is, worden het weer literals.
- **maspsx-patch [2026-11-26]:** `docker/maspsx-indexed-gp.patch`. Een geïndexeerde toegang `sym($reg)` heeft al
  een basisregister en is dus nooit gp-relatief. Ongepatcht voegde maspsx bij zo'n toegang naar eigen `.sdata` een
  load-delay-nop toe die retail niet heeft (`Fld_ShuffleDirPads` (was `func_80031338`)). Na de patch matchen alle bestaande functies nog.
- **`.sbss`/`.bss` in C [opgelost, 2026-11-27]:** de bss is een NOLOAD-sectie (`ld_bss_is_noload: True`), dus
  spimdisasm geeft elke asm-subsegment labels en zijn echte grootte (`.space`). `make split` pint het begin van
  `.main_bss` op het einde van `.sdata`, omdat de lege `.bss` van de C-objecten met alignment 16 het anders
  opschuift. Daarna kan een unit haar `.sbss`/`.bss` naar de dot-vorm omzetten.
  - **Voorwaarde:** de unit definieert al haar statics in dat bereik, in retail-volgorde.
  - **Controle:** een verkeerde grootte verschuift de adressen erna, en dat ziet de byte gate.
  - **Linkerwaarschuwingen:** "alignment 1 of symbol ... smaller than 4" zijn onschuldig. Een tentatieve definitie
    in C valt nu samen met het asm-label in plaats van met een absoluut adres.
- **Input-secties op 4 bytes [geverifieerd 2026-11-27]:** `subalign: 4`, net als retail (PSYLINK lijnt elk object
  op 4 bytes uit). De `pad`-subsegmenten die lanes eerder toevoegden om dat na te bootsen (`*_sdata_pad`,
  `gfx_screen_rodata_pad`), zijn verwijderd. Met die wijziging geeft de byte gate OK en matchen alle 1208 C-functies.
  Een unit-`.sdata` van bijvoorbeeld 0xD bytes in C heeft dus geen pad meer nodig.
- **DMPSX [geverifieerd 2026-11-26]:** na `as` draait `build/tools/dmpsx` over elk C-object (de Makefile).
  - **Wat hij doet:** de GTE-placeholders uit `inline_c.h`/`inline_o.h` in `.text` worden de echte
    COP2-commando's.
  - **Herkomst:** regels en tabel komen uit Sony's eigen `DMPSX.EXE` 3.01 (in de SDK-zip).
  - **Gecontroleerd:** tegen de headers, de voorbeeldconversie in de SDK en elk COP2-commando in retail.
  - **Gebruik:** schrijf GTE-code met de SDK-macro's (`#include <inline_c.h>`), precies zoals de header ze
    definieert.
- **gp-relatieve data [geverifieerd]:** `WILDARMS.EXE` heeft ±2300 gp-relatieve loads/stores. Kleine globals
  staan dus in `.sdata/.sbss`. Grootte en type van een `extern` bepalen of GCC via `$gp` adresseert (zie R2).
- **Taal:** C (GNU C89). Er zijn geen aanwijzingen voor C++ (geen mangling of vtables), dus R13 is n.v.t.
- **Dialect (R22):**
  - declaraties bovenaan het blok;
  - geen C99 (`stdint.h`, `stdbool.h`, declaraties in een `for`-kop);
  - GNU-extensies alleen waar GCC 2.7.2 ze aanneemt;
  - `//`-commentaar mag, omdat GNU C het accepteert.
- **Enums** zijn int-breed (geen `-fshort-enums`). Velden die de binary als `u8`/`s16` opslaat, houden die breedte
  (R5).
- **Inlining:** GCC 2.x inlinet alleen `inline`/`static inline` die *voor* het gebruik gedefinieerd zijn. Een
  inline-helper (R16) moet dus bovenaan de unit of in een header staan (R3).
- **Functievolgorde (R15):** GCC emit functies in bronvolgorde. De binaryvolgorde is dus de bronvolgorde.

### Annotatie, parkeren en assembly

- **Gedeelde bronbestanden over modules (2026-11-27):** een unit die het origineel in meerdere programma's
  compileerde, staat één keer in `src/main/<unit>.c`, met haar header in `include/main/`. Boot en opening wijzen er
  in hun config naar met `dir: ../main`. Elk programma compileert het bestand zelf, in zijn eigen linkvolgorde.
  - **Gedeeld:** cd_file, gfx_vram, snd_driver, sys_print, sys_lz en sys_init (de gemeenschappelijke staart, G3;
    gebouwd met `-G0`, want het `.data`-woord staat in retail in `.data`, niet in `.sdata`).
  - **Namen:** de namen van main gelden in alle programma's. `symbols.boot.txt` en
    `symbols.opening.txt` geven ze hun adres per programma.
  - **Matched:** een functie in een gedeeld bestand telt als matched in elk programma dat het bestand linkt.
- **Tooling [geverifieerd]:** splat 0.50.1 (`config/main.yaml`), met alle tools in het image `wildarms-tools`
  (`docker/Dockerfile`, aanroepen via `tools/dk`). De spelcode staat in **89 units** (na lane 142)
  (`src/main/<prefix>_<onderwerp>.c`, verzonnen namen). Bewijs, zekerheid, open grenzen en het bestandsplan staan in
  `reports/units.md`.
- **Een functie omzetten naar C binnen een unit:** verwijder haar `INCLUDE_ASM` en de `INCLUDE_RODATA` van haar
  eigen literals, en schrijf de C op dezelfde plek. De rest gaat vanzelf goed:
  - rodata-migratie staat aan, dus jump tables zitten in de `.s` van hun functie;
  - strings en const-data staan als `INCLUDE_RODATA` vlak voor hun eerste gebruiker, de volgorde die GCC zelf
    aanhoudt.
- **Data van een unit staat nog als asm** (`data`/`sdata`/`sbss`/`bss`-subsegmenten per unit). Een unit die zijn
  data in C schrijft, zet die subsegment om naar de dot-vorm (`.data` enz.). **Let op:** voor 11 `.sdata`-, 13
  `.data`- en 1 `.bss`-symbool is de toewijzing in de huidige split bekend fout. Zie `reports/units.md`.
- **Gedeelde rodata zonder eigenaar:**
  - het leadblok 0x80011420–0x80011498;
  - de grote speltabellen 0x80011A90–0x8001E50C (item-, spreuk- en monsternamen, stats);
  - de nultabel 0x8001F110–0x80020910;
  - `rest_sbss`/`rest_bss` (commons van game en libs door elkaar).
- **Parkeren:** een functie die nog niet klaar is, staat als `INCLUDE_ASM("asm/main/nonmatchings/<unit>", <func>)`.
  Een poging zonder match staat ernaast in `#ifdef NON_MATCHING`. Beide zijn uitgezonderd van R37, en geen van
  beide telt als matched (R18).
- **`ORIGINAL-ASM` (R18):** PsyQ-bibliotheekobjecten die in assembly zijn geschreven, zoals de
  libapi-syscallstubs (`A0`/`B0`/`C0`-tabellen), delen van libgte en `memcpy`-achtigen. Die tellen niet mee in
  matched of in het totaal.
- **PsyQ C-bibliotheek:** wordt gematcht door de originele PsyQ-`.OBJ` te herkennen (signature matching), niet
  door haar te decompileren. **Alle 507 libfuncties** (assembly én vendor-C) staan in `config/original_asm.txt`,
  tellen niet mee in beide getallen en worden apart gerapporteerd.
  - **Zwakker bewijs:** `_SsSetNrpnVabAttr15/17/18/19` zijn byte-identiek, en hun namen volgen alleen uit de
    linkvolgorde. Dat staat zo gemarkeerd in `config/symbols.main.txt`.
  - **Open:** de lib-bss is nog niet afgesplitst, want game- en lib-commons zijn verweven. De lib-data is per
    library afgesplitst, niet per object.
  - **Valse `D_`-symbolen:** `D_800C97D0`, `D_800C9FD0` en `D_800CA7D0` in de game-`.data` zijn offsetbases van
    `rsin`/`rcos` (GEO_00/01) en geen spelsymbolen.
- **Toegestane inline-asm-helpers (R18-uitzondering):** de GTE-macro's uit PsyQ's `inline_c.h`/`gtemac.h`
  (`gte_ldv0`, `gte_rtps`, `gte_stsxy`, …). Dat is origineel helpergebruik in verder-C-functies (±430
  COP2-instructies in `WILDARMS.EXE`). Zulke functies worden gelijst, maar tellen wel mee.

### Naamgeving

Er is geen overgebleven Media.Vision-bron en er zijn geen symbolen. **Besluit van de gebruiker (2026-11-24):** we
gebruiken **Tabel 1 (C-stijl, Quake III)** uit `style-defaults.md`, met twee afwijkingen. Dat geldt voor alle
modules en alle workers:

| entiteit | stijl | voorbeeld |
|---|---|---|
| PsyQ-functies, -typen en -macro's | **letterlijk zoals in de SDK-headers** [evidence] | `ResetGraph`, `CdSearchFile`, `POLY_FT4`, `setRGB0`, `u_long` |
| spelfuncties | `Prefix_VerbNoun`, prefix per subsysteem (`Btl_`, `Fld_`, `Menu_`, `Snd_`, `Cd_`, `Card_`) | `Btl_ApplyDamage` |
| units | `prefix_topic.c` | `btl_turn.c`, `menu_party.c` |
| typen | `lowerCamel_t` | `battleUnit_t` |
| constanten en flags | `UPPER_SNAKE`, flags in hex in één blok | `ITEM_HEAL_BERRY`, `UNITF_DEAD` |

- **Placeholders (die de checker rapporteert):** `func_[0-9A-F]{8}`, `D_[0-9A-F]{8}`, `jtbl_`, `unk_`, `sp[0-9A-F]+`,
  `var\d+`, `temp_\w+`, `FUN_`, `DAT_` en splat-namen.
- **Bewijs voor namen (R7):**
  - de PsyQ-signatures, die exact zijn;
  - de spelteksten in de EXE zelf: itemnamen (`Heal Berry`, …), wapen- en uitrustingstabellen en menuteksten
    (`Use item`, `Auto Battle:`). Die benoemen de tabellen en hun handlers.
  - `pad.c`-meldingen als `PadInit: unsupported mode`.

  Er zijn geen `assert`- of foutmeldingen met spelfunctienamen. De meeste spelnamen worden dus *verzonnen*:
  markeer ze als verzonnen of laat de placeholder staan, en schrijf nooit een zelfverzekerde fantasienaam.
- **Bestandsnamen (lane 134, 2026-12-22):** elke unit heeft een verzonnen naam (R7) in plaats van haar file-offset:
  kleine letters, `prefix_onderwerp`, uniek binnen het programma.
  - **main, boot, opening, ut0:** het prefix van het subsysteem (`btl_turn.c`, `fld_script.c`, `sys_main.c`,
    `boot_main.c`, `title_main.c`, `card_save.c`).
  - **cdef/cdgd:** `btl_fx_<skills>.c` (`ally`/`foe`: spreuken op de partij of de vijanden) en `btl_guardian_<rune>.c`.
  - **cdstg:** `map_<nummer>_<plaats>.c`, zonder plaats waar de scripts er geen geven; de gedeelde unit is
    `src/cdstg000/map_common.c`.
  - **Header, asm en config** volgen de naam van de unit (`include/<m>/<unit>.h`, `asm/<m>/nonmatchings/<unit>/`,
    `config/<m>.yaml`). Alleen `menu_text.c`, `menu_panel.c`, `menu_sprite.c`, `menu_window.c` en `menu_prim.c` delen één
    header, de subsysteemheader `menu_window.h`, met een sectie per bestand.
  - **Omrekentabel oud -> nieuw:** `reports/units.md` §12. De notities van oude rondes en lanes (hieronder en bij
    "Verzoeken voor subsysteemheaders") en de commits gebruiken nog de oude namen.
  - **Splitsen (besluit van de gebruiker, 2026-12-22): klaar (lanes 135-140).** Het plan, de uitkomst per bestand, het
    bewijs per grens en wat open blijft, staan in `reports/units.md` §11.
  - **Na een hernoeming of splitsing:** `tools/dk make split`, en verwijder de objecten van de oude namen onder
    `build/` (of bouw schoon). `make progress` en `make diff` lezen elk object dat er staat, dus oude objecten geven
    foute cijfers.
- **Bestanden gesplitst (lanes 135-140, 2026-12-22): klaar.** Main heeft nu **89** eigen bronbestanden (45 vóór lane
  135; 91 tot lane 142), opening twee. Geen grens geweigerd; de bytes zijn gelijk. Een groene gate bewijst alleen dat een grens *kan*,
  niet dat het origineel hem had.
  - `fld_actor` -> `fld_leaderanim`, `fld_actor`, `fld_actorstate`; `fld_effect` -> `fld_effect`, `fld_ground`;
  - `fld_program` + `fld_player` -> `fld_program`, `fld_player` (tot lane 142 ook `fld_party`);
  - `fld_layer` -> `sys_res`, `sys_pad`, `fld_layer` (tot lane 142 ook `fld_layerinit`), `fld_anim`, `gfx_fade`;
  - `fld_script` -> `fld_contact`, `menu_list`, `game_item`, `game_spell`, `fld_tool`, `fld_script`, `fld_expr` (lane 136;
    alleen de common `partySize` gaat over de grenzen, en elke handlertabel houdt haar type in haar eigen header);
  - lane 137: `btl_main` -> `sys_meter`, `btl_main`, `btl_util`; `btl_turn` + `btl_state` -> `btl_model`, `btl_turn`,
    `btl_status`, `btl_target`, `btl_state` (nu met `Btl_StateStart`; alleen `partySize` gaat over de grenzen); `btl_draw`
    -> `btl_anim`, `btl_draw`; `btl_camera` -> `btl_camera`, `btl_shot`; `Btl_RunPartyHandler` en `partyHandlers` staan nu
    in `btl_party`;
  - lane 138: `btl_enemycmd` + `btl_menu` -> `btl_enemycmd`, `btl_itemcmd`, `btl_stateeffect`, `btl_menu` (alleen
    `partySize` gaat over de grenzen); `btl_spellcmd` -> `btl_effect`, `btl_armcmd`, `btl_fastdrawcmd`, `btl_spellcmd`
    (`btlSkillCmd_t` staat nu in `btl_local.h`); `btl_auto` + `btl_auto_jack` -> `btl_forcewin`, `btl_tmd`, `btl_ai`,
    `btl_auto`, `btl_auto_rudy`, `btl_auto_jack`;
  - lane 139: `btl_auto_cecilia` + `btl_uppereffect` -> `btl_auto_cecilia`, `btl_armhit` (met de vier ARM-accessors),
    `btl_fastdrawhit`, `btl_enemyhit`, `btl_guardianhit`, `btl_upperstart`, `btl_uppereffect`, `menu_screen` (alleen
    `partySize` gaat over de grenzen; `skillFn_t` en `btlEffectArgs` staan nu in `btl_local.h`). Het gat van besluit U
    ligt nu aan het eind van `btl_uppereffect` en is weer asm;
  - lane 140: `menu_controller` + `menu_saver` -> `menu_controller`, `menu_map`, `menu_saver`, `menu_runners`;
    `menu_skill` -> `menu_item`, `menu_skill`; `menu_window` -> `menu_text`, `menu_panel`, `menu_sprite`,
    `menu_window`, `menu_prim`; `btl_menu` -> `btl_menu`, `btl_monsterwin`; `menu_name` -> `game_save`, `menu_name`; opening's `title_main` ->
    `title_main`, `movie_play`. Geen enkel woord gaat via `$gp` over deze grenzen.

  **Heel gebleven:** `fld_player`, `fld_script`, `menu_shop` (dezelfde kleine data via `$gp` van begin tot eind),
  `btl_main`, `btl_unit` (strings of consts van latere functies staan vóór de jump tables van eerdere: één bestand),
  `fld_effect`, `game_spell` (elk één tabel met haar handlers), en de battle-overlays en mapprogramma's (geen grens te
  zien).

  **EU's objectindeling als bewijs voor grenzen (lanes 139-140):** EU's linker zet `.sbss` en `.bss` per object neer, in
  linkvolgorde en op 8 bytes uitgelijnd: eerst de statics, dan de commons die dat object als eerste definieert, in vaste
  volgorde. Een static *na* een common, of een common die in de volgorde teruggaat, begint dus een nieuw object. Getoetst
  aan de gedeelde bestanden, de libraryobjecten en opening: de regel klopt.
  - **Vier grenzen erbij (besluit orchestrator):** `menu_prim`, `btl_monsterwin`, `menu_name` (na `game_save`) en
    `menu_runners` beginnen waar EU een nieuw object begint. Ook `title_main` | `movie_play` is zo bewezen.
  - **Weer samengevoegd (besluit van de gebruiker, lane 142):** `fld_party` + `fld_player` = `fld_player`, en
    `fld_layerinit` + `fld_layer` = `fld_layer`. Van elk paar staan de commons in EU door elkaar in één ononderbroken
    reeks: waarschijnlijk was het telkens één bestand. De bytes zijn gelijk; de dubbele definities zijn weg.
  - **Open:** `btl_monsterwin` en `btl_partywin` kunnen één bestand zijn; `game_save` kan het eind van `menu_screen` zijn;
    `menu_main` | `menu_party` ligt waarschijnlijk na `Menu_RunPartyMenu`.
  - **Grens van de methode:** EU zwijgt waar een bestand geen eigen commons of statics heeft. Bewijs:
    `reports/units.md` §11.

  Werkwijze per splitsing (bevindingen komen in `reports/units.md` §11, tabel "Done"):
  1. **Meet eerst** in de disassembly van retail welke globals elk deel via `$gp` en welke het absoluut bereikt. Een
     common die twee delen via `$gp` bereiken, krijgt in beide een tentatieve definitie; anders definieert alleen het
     deel dat hem via `$gp` bereikt hem, en houdt de rest de `extern`. Een `static` over de grens pleit tegen de grens.
  2. **`config/main.yaml`:** knip de tekst op file-offset, en `.rodata`/`.data`/`.sdata`/`.sbss`/`.bss` op adres. Staat
     een subsegment in C, dan verhuizen de definities mee, in retail-volgorde. Een asm-staart volgt de naam.
  3. **Bron:** verplaats de code ongewijzigd, met banners. Pas het pad in elke `INCLUDE_ASM` aan. Guards, macro's en
     `#include`s gaan alleen naar het bestand dat ze gebruikt.
  4. **Header:** per bestand een eigen header, in linkvolgorde in `main.h`. Een `extern` hoort bij de definiërende unit;
     controleer dat ook voor commons die al in een andere header stonden (lane 136: `grappleState`, `encounterDelay`,
     `keepPartyPlace`, `newGame`; lane 137: `btlLinesUsed`, `camShotKind`, `btlHoldFrames`, `actionFiles`,
     `effectOverlay`, `effectBin`, `actingObjId`, alle nu in `btl_main.h`; lane 138: `debugFlags`, `leaderScreenX` in
     `sys_main.h`, `fldRunning`, `toolRequest`, `windowsOn`, `forcedEnemySkill` in `fld_player.h`;
     lane 139: `screenDepth`, `screenStack` in `menu_screen.h`; lane 140: `gameFlags`, `savedMap`, `workBuffer` in
     `game_save.h`, `mapDots` in `menu_map.h`).
  5. **cc1 draait met `-w`**, dus een vergeten `#include` valt niet op: compileer de nieuwe bestanden een keer met
     `-Wimplicit`, ook met `-DNON_MATCHING` (zo kwam `SetSp` in `fld_layer` boven).
  6. **Verwijzingen:** zoek de oude naam in `src`, `include`, `config`, `reports`, `tools` en de `Makefile`, en zet per
     plek de naam van het bestand waar de functie nu staat. Verwijder oude objecten onder `build/`.
  7. **Gate:** 165 keer OK, `rulecheck`, `drafts`, `progress` (zelfde totalen) en `eucheck M=main` (zelfde uitvoer).
- **Verzonnen functienamen (lane 108, 2026-12-19):** een spelfunctie krijgt haar naam in `config/symbols.<m>.txt`
  (blok "Game functions with invented names (R7)"), zodat asm, overlays en tools meegaan. Na een merge die namen
  toevoegt: `tools/dk make split` vóór de build. `make diff/why/eucheck F=` nemen de nieuwe naam. Eerste ronde: het
  venstersysteem van 41554/472B0 (`Menu_*`), de typen in `menu_window.h` (`menuPanel_t`, `menuWindow_t`, ...) en de
  constanten `PANEL_*`, `PANELF_*`, `WINMSG_*`, `WINF_*`, `WINR_*`, `SPRF_*`, `MENU_*` (de laatste uit de icoonteksten).
  Hernoem je een main-functie die in opening een stand-in heeft (3B9C: `Menu_LoadText`, `Fld_RedrawLayers`), geef de
  stand-in dezelfde naam in `symbols.opening.txt`; anders meldt `make progress` hem als ongematcht. Tweede ronde (lane
  109): het veld (`view_t`, `fldLayer_t`, `fldBody_t`, `fldActor_t`, `fldPlayer_t`, `gameState_t`, `gameChar_t`, ...;
  `Fld_*`/`Gfx_*`; `SCREEN_W`/`H`, `FLD_*`, `LAYERF_*`). Globals houden voorlopig hun `D_`-naam (open vraag).
- **Naamrondes 111-112 (2026-12-20):** het gevecht (`btlCtx_t`, `btlCam_t`, `btlUnit_t`, `btlObj_t`, `Btl_*`, `BTL_*`,
  `CAMF_*`, `SPAWNF_*`) en de speltabellen (`itemDef_t`, `armDef_t`, `spellDef_t`, `fastDrawDef_t`, `charLevel_t`,
  `gameSettings_t`-members, `ELEM_*`, `CHAR_*`, `EQUIP_*`, `ITEM_*`, `SPELL_*`, `Game_*`). Tabelnamen en constanten komen
  uit de eigen spelteksten (sterk bewijs); `ITEM_*`/`SPELL_*` alleen voor ids die de C test.
- **Naamronde 115 (lane 115, 2026-12-21): de gevechtslogica (62670, 5BA18, 7762C).** De toestanden van een gevecht
  (`BTL_STATE_*`, `Btl_State*` in 62670; `Btl_StateStart` in 5BA18), `BTLF_*`, `BTL_MSG_*` (ids van `btlMessages`),
  `FORCE_*` (`forceNames`), `ABIL_*` (de helpregels van de accessoires), `STAT_*` (de stats van `gameChar_t`,
  `btlMonster_t`, `btlUnit_t`, uit de helpregels van de stat-items), de element-members van `btlUnit_t` en `CMD_*`.
  5BA18 en 7762C hebben banners per groep en een kaart met voorgestelde bestanden in `reports/units.md` (§5). 7762C's
  tabellen zijn naar de speltabellen benoemd: `armCmds` (per `armNames`-id, `Btl_Arm*`), `fastDrawCmds` (per
  `fastDrawNames`, `Btl_FastDraw*`, genoemd naar het eerste item dat de driver gebruikt) en `spellCmds` (per
  `spellNames`-id, `Btl_SpellCmd*`), met de drivers `Btl_Run{Support,Attack,State,Drain}Spell`; verder `btlEffectFns`,
  `btlReflects` (`UST_REFLECT`), `btlEncounter`, `btlBackdropId`, `btlRemovals`. Open: de muur van `Btl_CalcDamage`
  (registerprioriteit, geen type verklaart hem); de grens `5BA18 | 62670` misschien op 0x80073150 (punt 12).
- **Naamronde 116 (lane 116, 2026-12-21): unit 8CCB8.** Acht banners in zes groepen, met een kaart en voorgestelde bestanden
  in `reports/units.md` (§5); geen grens verlegd. De treffers achter de gevechtscommando's, naar de speltabellen: `armFns`
  (per `armNames`-id, `Btl_ArmHit*`; `Game_UseArm`, `Btl_FireArm`), `fastDrawFns` (per `fastDrawNames`,
  `Btl_FastDrawHit*`, want 7762C's drivers heten al `Btl_FastDraw*`; `Btl_UseFastDraw`, `trumpCardLevel`, `slashRaveHits`,
  `FASTDRAW_*` in `game_tables.h`), `enemySkillFns` (alle 214 entries van `enemySkillNames`, `Btl_Skill*`;
  `Btl_UseEnemySkill`) en `guardianFns` (per rune, `Btl_Guardian*Rune`; `Btl_SummonGuardian`). De effecten vanaf kind 100
  (`btlUpperEffectFns`, `Btl_StartUpperEffect`, `Btl_RunUpperEffects`, de starters `Btl_Start*` en de handlers
  `Btl_Effect*`, genoemd naar de spreuk of toestand die ze start: absorb, reflect, Awaken, Dummy Doll). De menuschermstapel
  (`Menu_EnterScreen`/`LeaveScreen`/`ScreenInput`/`DrawScreen`, `screenStack`, `screenDepth`, `screenArgs`; `MSCREEN_*` naar
  de schermen die de cases openen). Typen `armFn_t`, `fastDrawFn_t`, `skillFn_t`, `btlEffectFn_t`. Kind 109 (spreuk 80,
  zonder naam), lege functies en presets zonder duidelijke rol houden `func_`.
- **Naamronde 117 (lane 117, 2026-12-22): units 712B4, 74684 en 8B14C.** De handlers van een gevechtsunit, naar wat elke
  stap doet: `partyHandlers` (712B4's `Btl_Party*`) en `monsterHandlers` (74684's `Btl_Monster*`), dezelfde stap op dezelfde
  index, met de indexen als `UNITH_*` in `btl_local.h` (14 en 15 hebben per tabel een eigen naam) en de dispatchers
  `Btl_RunPartyHandler`/`Btl_RunMonsterHandler`. Cecilia's Auto Battle (8B14C) naar `autoBattleNames`
  (`Btl_CeciliaAllOut` .. `Btl_CeciliaReserve`, `Btl_CeciliaAutoCmd`; de helpregels van "Defense" en "Survival" lijken
  verwisseld), `Game_IsArmUsable`/`Game_GetArmTarget` naar het Fast Draw-paar. Verder `btlRay_t`/`beatenRays`,
  `btlModelTex_t`/`guardianModel`, `spellDef_t.absorbable`, `CMD_RUN_AWAY`/`CMD_RESTLESS`, `UST_RANDOMIZER`/`UST_PROTECTOR`,
  `BTL_MSG_*` uit `btlMessages` en `SPELL_*`/`ITEM_*` waar de code ze test. Kaarten in `reports/units.md` (§5); geen grens
  verlegd (de symmetrie wijst op `712B4 | 74684` bij 0x80085314; de ARM-accessors openen waarschijnlijk 8CCB8). De twee
  lege handlers buiten de tabellen en `func_8009D8B4` houden `func_`.
- **Naamronde 118 (lane 118, 2026-12-22): unit 6C9EC.** Dertien banners (R33) in drie thema's, met een kaart en
  voorgestelde bestanden in `reports/units.md` (§5); geen grens verlegd. De berichten en getallen van het gevecht
  (`Btl_ShowMessage` naar `btlMessages`/`BTL_MSG_*`, `btlMessageKinds`, `btlMessageText`; `Btl_ShowNum` met `BTLNUM_*`),
  de keuzes van het gevechtsmenu (`Btl_Pick*`: de ring-iconen vluchten/vechten en de commando's `CMD_*`, doelen,
  beurtvolgorde; `Btl_IsSkillUsable`, `Btl_CanAffordSkill` per partylid: ARM, Fast Draw, spreuk), de stats, toestanden en
  elementen van een unit (`Btl_SetupStats`, `Btl_ApplyStateStats` met `boostStates`/`sonicVisionBoosts`,
  `Btl_ElementFactor`, de timers `Btl_Step*State*` met `timedStates`/`stateEndChances`), de Force-meter
  (`Btl_UpdateGauge` met `GAUGE_*`, `Btl_GainForce` met `forceGains` in `game_tables.h`, `Game_InitForces`), de klappen
  (`Btl_StartTakeHit(s)` met `HITF_*`, de zes wrappers `Btl_HitTargets` .. `Btl_FlinchTargetsBy`, `nextHitByGroup`/`Slot`,
  `Btl_TakeDamage`), `Btl_ForEachUnit` met `UNITS_*`, `Btl_TryCounter`, `Btl_TryReflect` en de animatiehelpers van de
  monsters (`Btl_GetMonsterAnim*`, `Btl_GetMonster*MoveKind`). Members: `btlUnit_t.defends` (was `unk_10D`) en
  `gauge` (was `unk_1`) van het Force-record op `gameState.forces` (was `unk_414`). Vijf functies zonder caller of zonder duidelijke
  rol houden `func_`: `func_8007E064`, `func_8007E92C` (leeg), `func_8007F42C`, `func_8007EC70` (nu `Btl_SetCmdArg`),
  `func_80081BA0` (nu `Btl_GetMonsterHitIndex`).
- **Naamronde 119 (lane 119, 2026-12-22): units 827E4, 83188, 858BC (en 8ACEC).** De vensters van het gevechtsmenu naar
  hun plaats in `battleMenuWindows` en de ring-iconen (`MENU_UNIT`, `MENU_FORCE`, `MENU_FIGHT`, `MENU_ATTACK`,
  `MENU_DEFEND`, `MENU_RUN` in `menu_window.h`, uit `btlCmdCaptions`): het partyvenster (`Btl_PartyWin*`, 827E4), de
  opstelling ("Unit: Change unit formation.", `Btl_FormationWin*`, `formationOld`/`New`/`Cursors`; `gameState.formation`
  was `unk_420`), status, items (`Menu_CanUseItem`, `Menu_GetItemTarget`; `ITEM_BULLET_CLIP`, `ITEM_DIST_DIMS`) en skills
  (`Btl_SkillWin*`, `dualCastPicked`, `skillTargetBits`) in 83188, en het Force-venster (`Btl_ForceWin*`; `forceRecord_t`
  met `known`, `gameState.forces` was `unk_414`) in 858BC. `menuState_t`: `itemId`/`itemTop`/`itemSlot` en
  `skillId`/`skillTop`/`skillSlot`. Verder in 858BC de TMD-omzetter (`Btl_TmdConv*`, `Btl_ConvertTmd` zonder caller;
  `tmdConv_t`, `btlMeshHeader_t`, `tmdF3_t` .. `tmdGT3_t`), de AI van de monsters (`monsterAiFns`/`monsterAiFn_t`,
  `Btl_Ai*`, `Btl_PickMonsterSkill`, `Btl_RunMonsterAi`, `Btl_TargetMonsterCmd*`; `btlMonster_t.runRates`, `skills`,
  `skillRates`, `aiSkillRates`/`aiRunRates`) en de Auto Battle naar `autoBattleNames` en de Cecilia-namen van 8B14C
  (`Btl_ListAuto*`/`Btl_FindAuto*`, `Btl_GetAutoForce`, `Btl_AutoHealBerry*`, `Btl_Auto{Love,Life}Rune`, `Btl_AutoTurn`,
  `Btl_PickAutoCmd`, `Btl_Rudy*`, `Btl_Jack*` tot in 8ACEC; `autoArmOrder`, `autoFastDrawOrder`, `autoSpellOrder`,
  `rudy*`/`jack*` `DefendPcts`/`HealPcts`/`BalancedMasks`/`HealOrder`; `FASTDRAW_HEAL_BLADE`). Kaart en voorgestelde
  bestanden in `reports/units.md` (§5); geen grens verlegd. `func_800995D0`/`func_800995D8` (leeg) en `D_800CA5E8` (geen
  gebruiker) houden hun naam; de vensteropties 0x100/0x200/0x1000/0x8000 blijven getallen (per venster een eigen betekenis).
- **Naamronde 120 (lane 120, 2026-12-22): unit 1EEF4 (en 1EE88).** De partij op het veld, in vijftien banners (R33):
  de mapprogramma's van CDSTG (`Fld_ResetMapProgram` in 1EE88, `Fld_CallMapProgram`, `Fld_DoMapRequests`,
  `Fld_RunMapProgram`), de partij en een nieuw spel (`Game_InitNewGame`, `Game_FindInParty`, `Game_SetTool`, `Fld_SetMap`,
  `Sys_ResetSaver`; `charStarts`/`charStart_t` was `D_80011A94`/`unk80011A94_t`; `gameState.map` was `unk_6` en
  `charMaps` was `unk_434`: 12B34 zoekt het blok van de map, 515FC toont `placeNames[charMaps[...]]`) en de keten van
  stappen in `Fld_RunPlayer`: `Fld_StepInput`, `Fld_StepTurn`, de lift (`Fld_GrabActor`, `Fld_StepLift`, `liftShadow`),
  de dash (`dashMaxSpeed`), `momentum` (grond met attribuut 0x40000), knock-back, sprong, stuit, val, drop (elk
  `Fld_Start*`/`End*`/`Step*`; de acties 0-8 van `Fld_ScrAnimate`), mode, schaal (`fldLeaderMove_t`/`fldScale_t` was
  `unk8012F9F8_t`/`...Move_t`, `gameState.leaderMove` was `unk_40C`), tinten (`Fld_SetTint` ..), vloeren
  (`Fld_StepDamageFloor`, `Fld_StepPushFloor`, `pushX`/`pushZ`) en de spreuken naar hun helpregels: Escape ("Warp to
  dungeon entrance"), Invisible ("Decrease encounter rate"), Curse ("Increase encounter rate"; 546B4 telt de stappen tot
  een gevecht 8 keer zo snel, met Invisible 4 keer zo traag). Verder `Fld_StartStrips`/`Fld_StepStrips` (de stroken van
  de sprite, `stripSpeeds`/`stripOffsets`), `Fld_PlayerFrame`, `leaderShadow` (was `D_800E1110`), `windowsOn`/`windowsDelay`,
  `fldRunning`, `toolRequest`, `vehicleBoarded`, `dirPadBits`, `sectorDirs`. Kaart en voorgestelde bestanden in
  `reports/units.md` (§5); geen grens verlegd. Zonder duidelijke rol: `func_80030ED8` (geen caller), `func_80032964`
  (leeg), `groundSlippery` (was `D_80117A34`)/`groundSlipperyLast` (was `D_80117A38`) (attribuut 0x40000 nu en vorige frame; de guard van besluit R zou mee
  moeten) en de geluiden van 281D4 die `Fld_DoMapRequests` zet (`stepSound` (was `D_800D2604`) ..).
- **Naamronde 121 (lane 121, 2026-12-22): units 55710, 6491C, 6824C.** Het frame, het tekenen en de camera van het
  gevecht, in 12 + 7 + 12 banners (R33). 55710: de debugmeter van main (`Sys_InitMeter` .. `Sys_DebugKeys`, `meterBar_t`),
  `Fld_DrawModeChars`, de zeven handgeschreven GTE-tekenaars (ORIGINAL-ASM, naar hun primitive: `Btl_DrawBlockGT3`,
  `Btl_DrawFieldBlock`, `Btl_CastShadow`, ...), de bestanden (`Btl_GetFile` met `fieldFiles` .. `guardianFiles` naar
  CDFLR/CDPL/CDEN/CDEF/CDGD; `btlFile_t`/`btlFileGroup_t`/`btlFileSlot_t`; `Btl_StepRead`, `Btl_LoadFile`,
  `Btl_LoadImages`, `btlImageArea_t`, `effectFileNames`/`guardianFileNames`), de opzet (`fieldDefs`/`btlFieldDef_t`,
  `eventEncounters`, `Btl_Reset`, `Btl_CountRounds`; `gameState.rounds`/`escapes`/`battles` waren `unk_42C`/`430`/`432`),
  `Btl_Enter`/`Btl_Leave`, de berichtvakken (`btlBox_t`, `BOXF_*` in `btl_local.h`; `btlMsgBox`, `btlStatusBox`) en de
  getallen (`Btl_StackNums`, `Btl_DrawNums`, `btlNumCount_t`). 6491C: `Btl_PosePart`/`Btl_PosePartAt` (commando's 1 en 10
  van het modelscript, `poseCmdSizes`/`poseAtCmdSizes`), `Btl_MarkGroundFaces`, `fieldInBack`. 6824C: de ringen van lijnen
  (`Btl_ForceRings`, Jack's Force; `Btl_StepLineRing`), de camera (`Btl_Cam*`, `camFixed*`, `camPresets`) en de shots naar
  hun soort in `camShotKind` (`Btl_Shot*` 0-12, de vervolgen `Btl_Shot*Next`, `Btl_Pick*Shot`, `Btl_SupportSpellShot`/
  `Btl_AttackSpellShot`, `unitShotTurns`, `targetShotTurns`, `camShotStep`). Kaart, voorgestelde bestanden en het bewijs
  voor de grens `6491C | 6824C` in `reports/units.md` (§5); geen grens verlegd. Zonder duidelijke rol of caller:
  `func_80066BB4`, `func_80068394`, `func_8006C04C`, `func_80076104` (leeg), `func_80067074` (ORIGINAL-ASM, geen caller),
  `Btl_InitLayerPrims` (was `func_80067714`)/`Btl_InitLayer` (was `func_800677E8`)/`Btl_AddLayer` (was `func_800770C4`) (onbereikbaar, besluit I), `func_800799D0` (geen caller); globals
  `btlTmdColorInit` (was `D_800D2748`)..`btlColorG3Init` (was `D_800D2750`), `btlWorkFree` (was `D_800D3020`) en de `.sbss`-commons die `Btl_Start`/`Btl_Enter` wissen.
- **Naamronde 122 (lane 122, 2026-12-22): units 13CAC, 2D704.** 13CAC is het frame van het veld rond de lagen, in 11
  banners (R33): het hervatten van het veld (`Fld_ReloadMap`, `Fld_Resume`), `Sys_ExecOpening` (start OPENING.EXE,
  `exeFileIds[EXE_OPENING]`), `Menu_EnterOverlayScreen` (laadt UT0.OVR), de resources (`Sys_GetResource`,
  `Sys_GetDevBuffer`, `Sys_LoadUtBin` naar UT0-2.BIN), de controllers en de muis (`Sys_InitPads` .. `Sys_ReadPads`,
  `padActionMasks`, `padActions`, `padPressed`, `padReleased`, `mouseCursor`/`mouseCursor_t`), de quadlijsten en de
  animaties (`quadLists`/`quadList_t`/`quadPair_t`, `Fld_RunAnim`, `Fld_QueueItemIcon` naar `itemNames`, `animRes_t`), de
  fades (`screenFade`/`screenFade_t`, `Gfx_*Fade*`; ook via `unk_4C` van de interface van de mapprogramma's), de
  tekengebieden en de plaatsnaam (`Fld_DrawPlaceName` naar `placeNames`). De vensters van het veld heten `fldWindows`
  (`fldWindow_t`: `tileX`/`tileZ`, `w`/`h`, `x`/`y`). 2D704 zijn de veldeffecten, in 18 banners: `fldEffects`
  (`fldEffect_t` `anim`/`place`/`kind`), `effectKinds` (`fldEffectKind_t` `start`/`run`) en de soorten `FLDFX_*`, met de
  handlers `Fld_Start*`/`Fld_Effect*` genoemd naar het gereedschap van `toolNames` dat ze start (Bombs, P-Glove, Guitar,
  Skates, Hanpan, Grapple, Tear Drop, Radar; bewijs: `Fld_RunTool`) of naar wat ze doen (de voetstappen, het stof
  `Fld_StartScatter`, de stukken `Fld_StartShard`, `Fld_StartOrbit`), `Fld_BreakActor` (een gegooide actor landt) en de
  grond (`Fld_GetQuarterAttr`, `quarterAttrs`, `Fld_ReadTileAhead`, `Fld_FindSlope`, `Fld_BlockStep`). De lijn van de
  Grapple: `grappleRope` (was `D_800D2CA0`; de guard van besluit R heet nu `GRAPPLE_ROPE_AS_ARRAY`) en `ropeLines`.
  Boot en opening volgen voor hun stand-ins (`Fld_ReloadMap`, `Sys_InitPads`, `Sys_StopPads`, `Sys_GetResource`).
  Kaart en voorgestelde bestanden in `reports/units.md` (§5); geen grens verlegd. Zonder duidelijke rol: `Sys_PadHook` (was `func_800258EC`)
  (lege hook), `Sys_GetPadActionsCopy` (was `func_8002652C`) (geeft de kopie `padActionsCopy` (was `D_800D2F30`)); de soorten 6..11 en 13 van de effecten (geen naam, geen
  bewijs); globals `syBuffer` (was `D_800D25B0`)..`utBuffer` (was `D_800D25DC`) (de vaste buffers), `grappleReachX` (was `D_800D305C`)/`grappleReachZ` (was `D_800D3060`), `layerTileSize` (was `D_800D2F48`).
- **Naamronde 123 (lane 123, 2026-12-22): units 48D0C, 4A38C, 4C9D8, 4E220, 546B4 (en 472B0, 515FC).** De vensters van het
  hoofdmenu, parallel aan de gevechtsvensters van ronde 119: per venster `Menu_XxxWinOpen/Close/Update/Draw` met
  `xxxWinPanels`/`Rects`/`Handlers`: party (`Menu_PartyWin*`, met het partymenu `Menu_RunPartyMenu`), Item en het itemmenu
  ("Use/Trade", "Arrange"; `Menu_ItemMenuWin*`), Skill, Equip en de uitrustingslijst (`Menu_EquipListWin*`), Status
  (`statusSprtX`..`V`), Auto Battle, Options (`OPTION_*` naar `optionEntries`, ook de pagina's van 4F968) en Tools. De
  vensternummers van `mainMenuWindows` zijn `MAINWIN_*` naast `MENU_*`; de resultaten van `Menu_MoveCursor` `CURSOR_*` (in
  alle menu-units), `cursorSounds` met `CURSND_*`, `menuSound`. De lijst die de item-, skill- en winkelvensters tonen:
  `menuListIds`/`Counts`/`Len`/`Shown` (was `D_8010E6C0`/`D_80104E00`/`D_800D2D5A`/`D_800D2F88`), `skillNameTables`,
  `skillHelpTables`, `statTotals`. `partyMenuRequest` (was `D_800D2E12`) is de losse byte van besluit N. Members:
  `menuState_t.target`/`equipSlot`, `gameChar_t.states`. Verder `levelCap`, `debugFlags`, `Game_GetCharLook` (33EE8).
  546B4 zijn de willekeurige gevechten van het veld (`fldEncounter`, `ENCF_*`, `Fld_StepEncounters`, `Fld_SetEncounter`,
  `Fld_ScrEncounter`; de maptabellen `encounterSet_t`/`encounterTables_t`/`mapRegion_t` in `fldMap_t`, en `encounters` in het
  rechthoekrecord, dat zes mapprogramma's zetten) en de overgang naar het gevecht (`Btl_StartWipe`, `Btl_DrawWipe`,
  `wipe*`). Kaart en voorgestelde bestanden in `reports/units.md` (§5); geen grens verlegd. De vensteropties (0x100, 0x1000,
  0x8000) en de modes (100.., 200..) blijven getallen. Zonder duidelijke rol: `func_8005C054` (leeg), `Menu_SetAutoBattleListLen` (was `func_800458BC`) (zet
  alleen de lijstlengte op 6), `noneTexts` (was `D_80017FAC`), `encounterSound` (was `D_8010E158`) (het geluid van een gevecht, maar in het bereik van `scriptBlock` (was `D_8010DFB8`))
  en zeven statics van de overgang die gezet maar nooit gelezen worden (`D_800D29F8`..`D_800D2A0C`, `D_800D2A14`).
- **Naamronde 124 (lane 124, 2026-12-22): units 7EDCC, 97C70, 4F968, 966F8, 9E058.** 7EDCC: het gevechtsmenu
  (`Btl_InitMenu`, `Btl_RunMenu`, `Btl_CloseMenu` met `MENUCLOSE_*`, de twee ringen `battleMenuIcons`/`ringCol`/`ringRow`, het
  monstervenster `Btl_MonsterWin*`, `BTLWIN_*`), de item- en Guardian-commando's (`itemCmds`, `guardianCmds`, `Btl_ItemCmd*`
  naar `itemNames`) en de effecten van de toestanden (`Btl_*StateEffect*`). 97C70: de winkelschermen van de schermstapel,
  benoemd naar de teksten die de mapscripts van CDSTG in `scriptBlock.texts` (was `D_8010DFB8`) zetten (sterk bewijs): kopen en verkopen
  (`Menu_*ShopBuy`/`*ShopSell`, `SHOPTEXT_*`, `BUYFIT_*`, `buyStats`), de ARM-upgrade (`ARMTEXT_*`), de Magic Guild
  (`Menu_*MagicGuild`, `*BindSpell`, `*SpellList`; `GUILDTEXT_*`, `GUILD_*`, `bindSpells`, `crestOne`/`Two`) en de munitie
  (`Menu_*Reload`, `RELOADTEXT_*`); de panelen en de toestand (`shop*`) zijn van alle schermen samen. 4F968: de optiepagina's
  (`optionPage*`, `screenEntry`; `Menu_OptionPage*` stond al) en de kaartletters van de debuglijst (`mapLetters`), met
  `teleportPlaces` (`teleportPlace_t`, de spreuk Teleport en de Magic Map), `hiddenMaps`, `fldMusic` en `dimTextColour`.
  966F8: de save terugzetten (`Game_RestoreSave`, `saveBlock` in de gedeelde buffer `workBuffer`, `Gfx_LoadImage`/
  `StoreImage`) en de naaminvoer (`Menu_*NameEntry*`, `name*`, `NAME_*`, `NAMEBTN_*`; `runnerNames` naar "Best 5
  Runners!!"); `"%10s"` en `" "` zijn weer literals. 9E058: "Controller Config." (`Menu_*Controller*`, `controller*`,
  `CTRLROW_*`, `CTRLTEXT_*`) en `Menu_DrawMagicMap` (`mapDots`). Nieuw in `MSCREEN_*`: `MAGIC_GUILD`, `RELOAD`,
  `CONTROLLER`; 13 en 14 zijn van 9EC7C en houden hun nummer. Kaart en voorgestelde bestanden in `reports/units.md` (§5);
  geen grens verlegd (aanwijzingen: `7D52C | 7EDCC` eerder, `966F8` vanaf 0x800A792C, `9E058 | 9EC7C` op 0x800AF580). Geen
  functie van deze units houdt `func_`. Zonder duidelijke rol: `stereoText` (was `D_80017D90`) (het label "Stereo" op de pagina Controller, een
  restant), `D_800D2718` (een literal van een draft) en de gedeelde records `scriptBlock` (was `D_8010DFB8`), `viewClip` (was `D_80120340`), `padBlock` (was `D_8012D228`),
  `frameTimer` (was `D_801322B8`); de knopbits (0x4000, 0x200000, ..) blijven getallen.
- **Naamronde 125 (lane 125, 2026-12-22): units 281D4, 12B34, 1E30C, 10770, 11D28.** 281D4: de actors van een map, in acht
  banners (R33): de animatie van de leider (`Fld_PickLeaderAnim` met de tabelparen `standAnims`/`standFlags` ..
  `vehicle2Anims`/`vehicle2Flags`, `toolAnims`), de definities (`actorDef_t`, `actorKind_t`, `actorSpawn_t`; vlaggen
  `ACTF_*`), het lichaam dat actors en personages delen (`fldBody_t`, `BODYF_*`), de toestanden (`actorStateFns`, `ACTS_*`,
  `Fld_Actor*`; vanaf `ACTS_PROGRAM` van het mapprogramma), de actors van een gebied (`mapArea_t`) en wat de commando's
  `Fld_Scr*` aanroepen; `fldActors`, `moveTarget`, `vehicleDefs`. De spreuken op `fldPlayer_t`: `invisible` (was `unk_F4`)
  en `curse` (was `unk_F6`) zijn de *toestand* van Invisible (0..3) en Curse (±1 begint, ±2 actief), geen resterende
  stappen; `spellTime` (was `unk_F0`) is hun gedeelde resterende tijd in frames. 12B34: de bestanden van het veld
  (`Sys_LoadSyBin`, `Sys_LoadPcBin`, `Sys_LoadChBin`) en het blok van een map in CDSTG.BIN (`Fld_SeekMap`, `Fld_ReadMap`,
  `Fld_LoadMapImages`, `Fld_RequestReload`; `MAPDATA_SIZE`, `MAPIMAGES_SIZE`, `MAPSOUNDS_SIZE`; `fldMap.images`,
  `mapImages_t`). 1E30C (gedeeld met opening): de bewegende tegels (`Fld_*TileAnim*`, `tileAnim_t`, `TILEANIM_*`), het
  patroon van de cursorbalk (`Menu_StepCursorPattern`) en de bewegende kleuren (`Gfx_*ClutAnim*`, `clutAnim_t`,
  `CLUTF_*`). 10770: `runFlags` met `RUNF_*` (in alle units die hem testen; in opening is hetzelfde woord de stap van
  `main` en de film), `frameTimer`, `frameStep` en `vsyncMode` (beide nog `volatile`, met hun notitie), de start
  (`Sys_StartUp`, `Game_Init`, `startState`, `startChoice` met `START_*`, `bootSettings_t`, `attractMode`, `showEnding`), de
  mapwissel (`Fld_StepMapChange`, `mapChange`, `MAPCHGF_*`), het vliegen (`flightView`, `flightLevel`, `viewZoom`) en de
  ordening (`bigOts`, `smallOts`, `rootOts`, `otMask`); `SYSF_METER`, `SYSF_CARD_SCREEN`, `SYSF_DEBUG_KEY`, `SYSF_DEBUG`;
  33EE8's `Fld_ScrEnding` (start OPENING.EXE voor de eindfilm). 11D28: het scherm (`Gfx_InitScreen`, `Gfx_SetClearColour`,
  `Gfx_UpdateDrawArea`, `Gfx_PutEnvs`; `frameEnvs`, `displayState` van besluit M, `drawAreas`). Boot, opening, ut0 en CDSTG
  volgen. Kaart en voorgestelde bestanden in `reports/units.md` (§5); geen grens verlegd. Alleen op gedrag berusten
  `ACTF_LIFTABLE`, `ACTF_CHEST`, `ACTF_LOOSE`, `ACTF_HANPAN`, `ACTF_PLACE`, `ACTF_ANY_SIDE`, `BODYF_TESTED`,
  `BODYF_PASSES_LEADER` en `BODYF_SOLID`; van `RUNF_ACTORS_HELD` is in main geen schrijver gevonden. Zonder duidelijke rol:
  `func_80022980` (zet `D_800D2EFC`, dat niets leest), `D_800D2550`, `emptyString` (was `D_800D2560`, de tekst achter `emptyText`), `keepPartyPlace` (was `D_800D2F0C`), `textSpacing.unk_2` en
  `fldActor_t.unk_84`/`unk_9C`/`unk_9E` (werkwoorden van de mapprogramma's); de extensies `binExt`/`adrExt`/`ovrExt` (was `D_800D2568`/`70`/`78`; lane 133) en
  33EE8's `func_80044F64`/`78`/`88` met `D_800D2624` (`viewZoom` bij een plaats op de wereldkaart): benoemd in ronde 126.
- **Naamronde 126 (lane 126, 2026-12-22): units 7D52C, 9EC7C, de laatste placeholdertypen en de restjes van main.**
  7D52C: de commando's achter de skills van de monsters (`enemySkillCmds`, 214 entries naar `enemySkillNames`, en
  `enemySkillKinds` met `ESKF_*`; `Btl_RunEnemySkill`, `Btl_*EnemySkillCmd*`) en de genezende items
  (`Btl_ItemCmdHealBerry` .. `Btl_ItemCmdSheriffWhop`: de index in `itemCmds` is het id van `itemNames`, sterk bewijs).
  9EC7C: de Magic Map (`Menu_*MagicMap*`), de schermbeveiliging (`Menu_*Saver*`, `saverWork`, `MSCREEN_SAVER`; de optie
  "Screen Svr") en "Best 5 Runners!!" (`Menu_*BestRunners*`, `MSCREEN_BEST_RUNNERS`). Wat main met de mapprogramma's deelt:
  `mapIface`/`mapIface_t` (het leadblok 0x80011420; members naar main's objecten) en `mainIface` in alle 127 programma's,
  `MAPREQ_*`, `scriptBlock` (precies de 128 scriptvariabelen; `wonMap`, `monstersBeaten`, `returnArea`, `showGella`,
  `encounterSound`, `timerSound`, `breakScriptForced` zijn variabelen 100..106), `mapTint`, `viewClip`, `padBlock`,
  `progRecs` en `mapRect_t`. Het gevecht: `actionFiles_t` (`ids[0]` is het nummer van de CDEF-overlay, sterk bewijs;
  `enemySkillFiles`, `summonFiles`, `actionFileLists`, `Btl_LoadActionFiles`), de maten van een unit
  (`radius`, `height`, `sizeKind`), `armMuzzles`/`muzzlePos`, de klappen en ringen van 8CCB8, en één set TMD-typen in
  `btl_local.h` (R1: `tmdGT3_t` stond er twee keer). 33EE8: `Fld_*ViewZoom` (`viewZoomTarget`), `Fld_ScrMapProgram`,
  `Fld_ScrBreakActor`, `Fld_ScrSetEntrance` (`gameState.entranceX`..: waar Escape heen gaat), `gameState.partyX`.. (was
  `unk_470`..), `partyRoles` (was `unk_43A`), `keepPartyPlace`, de tellers van de gereedschappen. 41554: de members van
  `menuTextBox_t` met `TEXTBOX_*`, en de pools (`textSprtPool`, `sprtPool`, ...). Er is geen `unk*_t` meer in main. Kaarten in
  `reports/units.md` (§5); geen grens verlegd (aanwijzing: `7D52C | 7EDCC` misschien op 0x8008EF38). Alleen op gedrag
  berusten `breakScriptForced`, `Btl_SkillSetBadOmen`, `Spell_DownState` (geen gebruiker) en
  `Menu_SetAutoBattleListLen` (zet alleen 6). Zonder duidelijke rol, caller of inhoud: `func_80047C88`, `func_8004D5E0`,
  `func_8005523C`, `func_800885C0`, `func_8008A668`, `func_8008DD28`, `func_8008E1CC`, `func_8009D950`/`D958`, `Btl_GetFastDrawHitChance` (was `func_8009E090`),
  `func_8009E154`/`E15C`, `func_8009EED4`, `func_800A2C54`, `func_800A32A4`, `func_800A34B0`, `func_800A5AC4` (spreuk 80
  zonder naam), `Menu_PrintDebug` (was `func_800A72C0`); `scriptBlock.unk_50`..`unk_C0` en `unk_D4` (benoemd in lane 147). Zo'n 220 `D_`-globals van main wachten nog,
  de meeste in 13CAC, 8CCB8, 55710, 1EEF4, 7762C en 5BA18.
- **Naamronde 127 (lane 127, 2026-12-22): de laatste globals en members van main.** De `unk_XX`-members van de
  gevechts- en veldtypen en de `D_`-globals die main's C nog gebruikte. Tabellen (bewijs: de eigen spelteksten, sterk): de
  bitvelden `usable` en `targets` van items, spreuken, ARMs, Fast Draws en skills (`USABLE_*`, `TARGET_*`/`TARGETS_*`; de helpregels
  eindigen op "/enemy", "/group", "/all enemies", "/ally", "/party"), `itemDef_t.mysticUse`, `spell`, `abilities`, `*Elements`,
  `spellDef_t.guild`/`crests` (herhalen `bindSpells`; geen lezer), `elementNames`, `guardianNames`, `cardMessages` en de
  tekstlijsten van UT0.OVR. Het gevecht: `btlMonster_t` (`ai`, `traits` met `MONT_*`, `flags` met `MONF_*`, `dropItem`,
  `stealItem`, `skills`), `btlCmd_t.entry`/`arg`, `btlEffectEntry_t.gfxId`/`objId`/`arg`, de meshrecords, `btlCtx_t.layerView`/
  `layer`, `btlFrameMode` (`BTLMODE_*`), `cdef00EffectFns` .. `cdef12EffectFns` (de effecttabel per CDEF-overlay), de tabellen van
  5BA18 (`firstStrikeChances`, `randomizer*`, `criticalChances`), de frametabellen van 7762C. Het veld: de vaste buffers van
  `Sys_GetResource` (`syBuffer` .. `utBuffer`), de tekenlijsten van de lagen (`layerTile*`, `layerUpper*`, `layerGlow*`), de stappen van
  `fldPlayer_t` (`drop`, `jump`, `bounce`, ...). De panelen van de kaart- en opslagschermen (`card*`, `save*`, `editor*`,
  `startChar*`). Guards: `LAYER_GLOW_COUNTS_AS_POINTER` (I), `GROUND_SLIPPERY_LAST_AS_ARRAY` (R). Alleen op gedrag berusten
  `actingObjId`, `btlWorkFree`, `debugEncounter`, `padHook*`, `noCarryQuarters`, `groundSlippery`, `walkOnly`, `fallBehind`,
  `workA`/`workB`, `MONT_*`. Houden hun placeholder: `fldEffect_t.unk_64`..`unk_7C` (sinds ronde 133 `workA`..`workF` en
  `actorId`; werkwoorden met per soort een eigen betekenis), members zonder lezer (`enemySkillDef_t.unk_4`, `armDef_t.unk_8`, `fldMap_t.unk_48`, ...), en globals die alleen
  gewist of gezet worden (`D_800D29F8`..`D_800D2A14`, `D_800D2CF4`..`D_800D2D7C`, `D_800D2EAC`, `D_800D2EC0`, ...; `D_800D2D5C`
  wordt alleen met 4 vergeleken).
  Geen grens verlegd.
- **Naamronde 128 (lane 128, 2026-12-22): de effect-overlays cdef00-cdef04.** Eerste ronde van de overlays; het patroon
  geldt ook voor cdef05-12 en cdgd00-20. Welke skill een overlay bedient, volgt uit main (sterk bewijs: `actionFiles_t.ids[0]`,
  `armCmds`, `fastDrawCmds`, `enemySkillKinds`, `Btl_PartyAim`, met de naamtabellen van het spel): cdef00 = ARMs 0-3, cdef01 =
  ARMs 4-7, cdef02 = Fast Draws 0-7, cdef03 = Fast Draws 8-15 en de enemy skills "Guilty Blade!"/"Magnum Fang!", cdef04 = de
  Force-commando's ARM Lock On, Fury Shot en Mystic. Het patroon:
  - `Btl_Fx<Skill>[Part]`: een effect dat main (of een ander effect) start, naar de skill (`Btl_FxBazooka`, `Btl_FxPhazerZappHit`;
    enemy skills `Btl_FxEnemy<Skill>`).
  - `Btl_SpawnEffects`: de spawner op het record `spawn` (`btlSpawn_t`), met `Btl_Spawn<Naam>` per gedeelde soort en
    `Btl_SetSpawn*`/`Btl_SetObj*` voor de instellingen (`spawnScale`, `spawnTurn`, `objColorMatrix`).
  - `Btl_Effect<Naam>`: de handler van `FXKIND_<NAAM>` (`cdefNNEffectFns`). `Btl_Step<Mode>` (eind van een etappe) en
    `Btl_Move<Mode>` (de frames ertussen, met `FXF_MOVE`): de helften van een mode `MODELS_<MODE>` van `Btl_EffectModels`.
  - Constanten: `FXKIND_CDEFnn` (de honderdtallen van main), main's eigen soorten `FXKIND_PLAIN` .. `FXKIND_FADE_OUT` en de
    gedeelde vlaggen `FXF_*` in `btl_local.h`; de soorten, modes en eigen vlaggen van een overlay in haar header.
  - Main noemt een overlayfunctie alleen bij naam als hij het adres voor één overlay gebruikt (negen functies, blok achter
    "Battle overlays" in `symbols.main.txt`); anders blijft `func_8017xxxx` staan, met de overlaynaam in commentaar. Een
    tweeling krijgt in elke overlay dezelfde naam (cdef03/cdef08 `Btl_FxFreezeHit`).

  Alleen op gedrag berusten Scatter, Glow, Spray, Models, SkyBeam, CirclingOrbs en `Btl_MoveStretchIn`. Houden hun placeholder:
  cdef00 `func_8017C690`, cdef01 `func_8017C6AC`, cdef02 `func_8017C700` (zetten zes woorden die niemand leest), cdef01
  `func_8017D178` (geen caller) en de lege cdef02 `func_8017D54C`, cdef03 `func_8017E4C4`, cdef04 `func_8017C168`. Het commentaar van
  alle cdef- en cdgd-units volgt nu de membernamen van main's typen. Kaart per overlay: `reports/overlays.md` §4.
- **Naamronde 129 (lane 129, 2026-12-22): de effect-overlays cdef05-cdef12.** Volgens het patroon van ronde 128. Welke
  skill een overlay bedient, volgt weer uit main (sterk bewijs: `actionFiles_t.ids[0]`, `spellCmds`, `itemCmds`,
  `enemySkillKinds`, met `spellNames`, `itemNames`, `enemySkillNames`): cdef05 = de meeste enemy skills, cdef06 = de items,
  cdef07 en cdef10 = Cecilia's spreuken op de partij, cdef08, cdef09, cdef11 en cdef12 = haar spreuken op vijanden (met
  enkele enemy skills). Aanvullingen op het patroon, ook voor cdgd00-20:
  - `Btl_Fx<Skill>Start`/`Btl_Fx<Skill>`/`Btl_Fx<Skill>Hit`: de eerste, tweede en laatste callback van een skill (Sleep, Flash).
  - `Btl_Run<Skill>Spell`: een hele commandohandler in de overlay (Blow, Analyze, Prison, Valkyrie).
  - `Btl_FxEnemy<Familie>`: een callback van een record van `enemySkillKinds` dat veel skills bedient (cdef05).
  - `Btl_Spawn<Naam>` start in een overlay zonder spawner zelf de gedeelde soort `FXKIND_<NAAM>`.
  - Een overlaynaam mag niet gelijk zijn aan een main-functie op een ander adres: de overlay verliest dan ongemerkt die
    functie (de gate faalt, `make progress` telt er een minder). Daarom `Btl_EffectRiseRing` (cdef08) en `Btl_EffectAwakenCopy`
    (cdef11, bytetweeling van main's `Btl_EffectAwaken`).

  Main gebruikt de naam waar hij het adres voor één overlay gebruikt; acht adressen houden `func_8017xxxx` met de
  overlaynaam in commentaar (C000, C07C, C2B4, C65C, CBF4, CF28, CFC8, D368). `0x8017C654` is opgelost: cdef06's lege
  `Btl_FxSheriffWhop`. Alleen op gedrag berusten Aura, Motes, Spread, Swell, Gather, Sparkle, Coil, RiseRing, TargetLight,
  BlastRise, FreezeModel, FlashRing en in cdef05 de familienamen (Attack, Ailment, Magic, Bolt, Blast, Missile, Beam, Breath,
  Fireball, Invert). Houden hun placeholder: cdef05 `func_8017CAE4`/`func_8017ECB0` (geen caller) en `func_8017CE34`/
  `func_80180114`, `func_8017CF2C`/`func_801804E4` (`enemySkillKinds[28]`/`[29]`, die geen skill heeft), de lege cdef11
  `func_8017C200`, `func_8017C500`, `func_8017D700`, en `D_800D2D30`. Kaart per overlay: `reports/overlays.md` §4.
- **Naamronde 130 (lane 130, 2026-12-22): de Guardian-overlays cdgd00-cdgd20.** Volgens het patroon van ronde 128 en 129;
  daarmee zijn alle battle-overlays benoemd. cdgdNN is de Guardian van rune NN (sterk bewijs: `summonPlace` = action %
  `RUNE_COUNT`, `guardianCmds`, `guardianFileNames`, `guardianNames`), van Gurdijeff (Earth, 00) tot Zephyr (Hope, 20).
  - `Btl_Run<Guardian>Cmd` is de commandohandler (`guardianCmds[NN]`), `Btl_Cam<Moment>[High]` zijn de camera's (Enter, Grown,
    Charge, Attack, Hit), `Btl_Spawn<Naam>`/`Btl_Effect<Naam>` starter en handler van `FXKIND_<NAAM>` (`FXKIND_OVERLAY` + index
    in `btlOverlayEffectFns`, in de header van de overlay).
  - `highGuardian`: de Force "High Guardian" (action vanaf `RUNE_COUNT`) in plaats van "Summon Guardian", met een eigen aanval;
    cdgd07 houdt het omgekeerde (`plainGuardian`). Verder `guardianAnims`, `guardianSounds`, `lightColor`.
  - Alleen op gedrag berusten alle effectnamen (Shards, Whirl, Barrage, Blast, Puffs, Gather, Fall, Shots, ShotTrail, Rays,
    Pillar, Portal, Throw, en de losse: Jets, Charge, Arc, Bolt, Emerge, SpriteCircle, Ripple, Surge, Halo, Freeze, Swirl, Beam,
    RiseRing, Dash, Crack). Hetzelfde sjabloon heet in elke overlay hetzelfde.
  - `Btl_CamGrown` van cdgd10 en cdgd13 kreeg een `btlUnit_t` (hp als plaats); dat is het model (`btlObj_t`), zelfde bytes.

  Main roept de functies van een Guardian alleen via zijn tabellen aan (nog asm-data). Vijf adressen zijn ook van een
  cdef-overlay en houden `func_8017xxxx` met beide namen in commentaar (C65C, CBF4, CF28, CFC8, D368). Houden hun placeholder:
  de lege cdgd12 `func_8017C504` en `func_8017C50C`. Kaart per overlay: `reports/overlays.md` §5.
- **Naamronde 131 (lane 131, 2026-12-22): de mapprogramma's cdstg000-cdstg127.** De eerste ronde: wat de 127 programma's
  delen. Alles staat per programma in het blok met verzonnen namen van `config/symbols.cdstgNNN.txt` (de adressen
  verschillen), met dezelfde naam in elk programma dat een kopie heeft. Prefix `Map_`.
  - Het frame: `mainIface`, `mapHandlers` (`mapHandler_t` {`start`, `step`}), `mapRecs`, `mapRecAnims`; `mapOts_t.ot`,
    `mapPlace_t`, `layerSpot_t` (het derde veld is een laag), `mapSprite_t`. Main start een effect met argc n, tekent het elk
    frame met argc 0 en laat een actor in toestand `ACTS_PROGRAM` + n lopen met argc -n. De scripts roepen de overige
    functies op adres aan (opcode 24, `Fld_ScrCallCode`).
  - `Map_Start<Effect>`/`Map_Step<Effect>` zijn de twee helften van een effect, `Map_Actor<Gedrag>` het gedrag van een actor,
    `Map_<VerbNoun>` een scriptfunctie of helper. De gemeenschappelijke unit 103D0: `Map_GetLeaderDir`, `Map_GetDashState`,
    `Map_IsActorChest`, `Map_RestParty`, `Map_CureParty`, `restLuckSteps`.
  - Bewijs: effectnamen berusten alleen op gedrag. Sterker zijn `Map_PushTouchedActor` (`TOOL_P_GLOVE`), `Map_IsNameRight`
    (na de naaminvoer), `Map_TeachForce` en de functies die HP, MP, vlaggen, geluiden, plaatsen en gevechten zetten.
  - Map n is entry n; de plaats komt uit `placeNames` (map 74-109 en 127 zijn naamloos: uit de scripts, zwakker). Tabellen
    van effecten, scriptfuncties, plaatsen en voorgestelde lanes: `reports/overlays.md` §6.
  - Een naam mag niet gelijk zijn aan een symbool van main: dan falen alle gates. Wat open bleef, staat in ronde 132.
- **Naamronde 132 (lane 132, 2026-12-22): de rest van de mapprogramma's.** 184 functies (de effecten en scriptfuncties van
  één map en haar tweede kopie) en alle 457 datasymbolen die de C gebruikt, naar het effect dat ze bezit (`skyQuads`,
  `rushPoints`), in elke kopie gelijk. De records van een effect zijn typen in de header van de unit (`zoomLine_t`,
  `targetLine_t`, `route_t`, `effectWork_t`, `flashStep_t`, `placeStep_t`, `fountainPoint_t`).
  - **`progRec_t`:** geteld per effect. `y` is in 43 van de 50 effecten de y van een plaats of scroll. De andere velden hebben
    geen duidelijke meerderheid (`workA` is 31 van 58 keer de x, `workB` 37 van 64 keer een teller) en heten `workA`..`workH`.
    De docs van `Map_Start*`/`Map_Step*` zeggen wat het effect erin bewaart; houd dat bij als je een effect wijzigt.
  - **`fldAnim_t.flags`:** 0x400 tekent achter de hele map, 0x200 vóór de map en achter de vensters.
  - **Bewijs:** teksten van de scripts voor de Ultimate Chicken, "Lucky Mole Catching", "Best 5 Runners!!" en de
    Force-commando's; de overige effecten alleen op gedrag.
  - Houden `func_`: 002 `func_8015E090` en 036 `func_8015C1C8` (leeg), 037 `func_8015E25C` en 119 `func_8015BA30` (geven 0,
    geen caller). De datablokken van de maps en `scriptBlock_t.unk_50`..`unk_C0`: zie lane 147. Open: de
    bestandsnamen van de units.
- **De scripts gelezen (lane 147, 2026-12-23):** `make maps` (`reports/mapdata.md`) laat zien wat de scriptvariabelen van
  `scriptBlock_t` zijn. 20..48 zijn het werkgeheugen van de map zelf, per map iets anders: `mapVars` en `mapVars30` (twee
  arrays, omdat retail de tweede vanaf variabele 30 indexeert). 49, 50 en 52 houden hun betekenis van map tot map: `arrival`,
  `entrance`, `scene` (verzonnen namen, alleen uit de scripts: main leest ze niet). `fldMap_t.unk_48` houdt zijn placeholder.
  Open: variabelen 81..96 en 110..114.
- **Naamronde 133 (lane 133, 2026-12-22): ut0, opening, boot; de laatste naamronde.**
  - **ut0:** de toestanden van het kaartscherm en de editors (`cardMode`, `cardScreenState`, `editorTool`, `windowParts`, ...),
    `editorPrims_t`/`editorIcon_t`/`editorSprite_t`, de members van `saveData_t` en `CARDSTATE_*`, `CARDMODE_*`, `CARDMENU_*`,
    `CARDMSG_*`, `CARDTEXT_*`, `EDTOOL_*`; `SAVEMODE_*` staat in `8CCB8.h` (ook main). Bewijs: de teksten van de overlay zelf
    (`cardMessages`, `cardTexts`, de editorteksten); de tellers (`*Pulse*`) alleen gedrag.
  - **opening:** het titelscherm (`Title_*`, `titleImage`, `promptImage`, `demoImage`, naar de uitgepakte beelden van OP0.BIN), de
    stappen `OPSTEP_*` en `MOVIE_*` (naar de filmbestanden). De filmspeler heeft de namen van het SDK-sample `TUTO0.C`
    (`strInit`, `strNextVlc`, `dec`, `Ring_Buff`, ...; sterk bewijs); wat het spel eromheen zelf schreef, heet `Movie_*`.
  - **boot:** `bootFiles` (`bootFile_t`), `Boot_*`, `presents*`, `logo*` (naar de uitgepakte beelden). Gedeeld: main's namen
    waar de global dezelfde is, `frameEnv_t`, `DEMOF_*` in `10770.h`.
  - **Door nieuwere namen beslist:** `fldEffect_t.workA`..`workF`, `mapIface_t.padActions`, `fastDrawDef_t.hitChance` e.a.
  - **Wat overblijft:** elke placeholder met zijn reden staat in `reports/placeholders.md`; kaarten in `reports/units.md` (§5);
    geen grens verlegd. De checker meldt ook `FXKIND_CDEFnn` als placeholder (het `D_`-patroon): vals alarm.
- **Globals (besluit van de gebruiker, 2026-12-20): lowerCamel, zonder prefix.** Een global met een duidelijke rol krijgt
  een naam zoals typen en members (`gameState`, `fldView`, `viewW`, `scaleX`, `player`), gemarkeerd als verzonnen (R7)
  waar dat zo is, en via `config/symbols.<m>.txt` zodat asm en overlays meegaan. Onduidelijke globals houden `D_`.
  Het raakt veel headers: één lane tegelijk, eigenaar van de headers die ze hernoemt.
  Eerste ronde (lane 110): het veld en het venstersysteem (`gameState`, `fldPlayer`, `gameSettings`, `fldView`,
  `fldLayers`, `viewW`/`viewH`, `scaleX`/`scaleY`, `cull*`, `worldMode`, `menuState`, `menuRing`, `mainMenuWindows`,
  `textBox`, de venster-, panel- en spritelijsten, ...), in het blok "Game globals with invented names (R7)" van
  `symbols.main.txt`, zonder grootte (de asm houdt zijn labels binnen de objecten). Een guard-macro van besluit I/N/R
  volgt de global in UPPER_SNAKE (`BATTLE_MENU_RING_AS_FIELDS`). Een nieuwe naam mag geen local of parameter
  overschaduwen in een functie die de global gebruikt (daarom `fldPlayer`, niet `player`).
  Tweede ronde (lane 111): de battle. Typen in `btl_local.h` (`btlCtx_t`, `btlCam_t`, `btlLight_t`, `btlMove_t`,
  `btlGroups_t`/`btlGroup_t`/`btlUnit_t`, `btlObj_t`, `btlModel_t`, `btlLineSet_t`, `btlAnimObj_t`, `btlEffect_t`,
  `btlSpawn_t`, ...), `Btl_*`-functies (55710, 6491C, 6824C, 5BA18), globals `btlCtx`, `btlObjs`, `btlEffects`,
  `btlEffectArgs`, ... en de constanten `BTL_PROJ_DIST`, `BTL_OT_LEN`, `CAM_EYE`/`CAM_AT`, `CAMF_*`, `CAMH_*`,
  `LIGHTF_*`/`LIGHTH_*`, `GROUP_PARTY`, `OBJF_*`, `LSF_*`, `MDLF_*`, `AOF_*`, `SPAWNF_*`. Een global die al een regel
  met grootte heeft (`D_x = 0x...; // size:..`), wordt op die regel hernoemd; een tweede regel op hetzelfde adres laat
  `make split` falen.
- **Naamronde 113 (2026-12-20): de systeemlaag.** Bestanden en CD (123A8: `Cd_*`, `fileLocs`, `fileIds`, de views per
  groep; `FILE_*`/`EXE_*`/`SYS_*`/`BIN_*` volgen de bestandslijst van boot, `SYSF_*` de startvlaggen die boot zet), geluid
  (51BE4: `Snd_*`, `sndTrack_t`, `sndXa_t`, `sndSfx_t`; `SND_*`, `TRACKF_*`, `SNDF_*` uit de opties "SE"/"BGM"), de
  opstart (11BCC), printer en LZSS (53710, 53D38) als `Sys_*`, de VRAM-wachtrij van 1E30C (`Gfx_*`, `VRAMQ_*`) en
  UT0.OVR (`Card_*`, `cardFile_t`, `cardSave_t`, `saveData_t`, `CARD_*`/`CARDEV_*`; de twee editors als `Menu_*`, naar
  hun titels "Icon"/"Window"). `cardHeader_t` volgt de `_CARD`-namen van de samples en blijft een `guess:`. Gedeelde
  units: de namen gelden ook in `symbols.boot.txt`/`symbols.opening.txt`.
- **Naamronde 114 (2026-12-20): unit 33EE8.** Twaalf banners (R33) delen de unit in negen groepen; de kandidaatbestanden
  staan in `reports/units.md` (5), geen grens verlegd. De scriptinterpreter: de commando's `Fld_Scr*` naar hun opcode in
  `scriptCmds` (`scriptCmd_t`, 41 entries), de operatoren en operanden `Fld_Expr*` naar `exprOps` (`exprOp_t`),
  `Fld_RunScript`, `Fld_Start*Script`, `scriptResult`, de vlaggen `gameFlags` (`Game_SetFlag`/`ClearFlag`/`TestFlag`) en
  het mapblok `fldMap` (`fldMap_t`, was `unk8012D108_t`; `scriptLoop_t`). `SCR_NEXT`/`SCR_YIELD` zijn de resultaten die
  `Fld_RunScript` test; `SCR_*`-opcodes alleen voor de opcodes die een commando zelf test. Item- en spreukhandlers volgen
  `itemNames`/`spellNames` via hun tabellen (`itemUseFns`, `spellFns`: `Game_Use*`, `Spell_*`), de gereedschappen
  `toolNames` (`TOOL_*`, `Fld_*Tool*`), de toestanden de spreuken (`UST_*`/`BST_*` in `btl_local.h`, alleen toegepast
  waar het argument `stateBits` of `states.bits` is). Dertien functies zonder duidelijke rol houden `func_`.
- **Lay-out:** K&R-accolades, 4 spaties, max. 100 kolommen, `/* ===== Naam ===== */`-banners (R33), en elke unit
  begint met `// unit.c -- doel` (R32).
- **Regelinformatie (R23):** de retail-binary heeft geen debugdata en er zijn geen `assert`/`__LINE__`-strings.
  Opmaak is dus werkelijk [free]. Draai na elke batch toch de byte gate.

### Header-eigenaarschap (2026-11-25)

`include/main/main.h` is alleen een overkoepelende header. De declaraties staan in:
- **subsysteemheaders:** `menu_window.h`, `game_state.h`, `game_tables.h` en `btl_local.h`;
- **één header per unit:** `<unit>.h`, met de prototypes van de functies die de unit definieert en de externs van
  haar eigen data.

Wie wat bezit, staat in `include/main/README.md`. Regels voor lanes:
- een lane bezit de headers van haar eigen units;
- **subsysteemheaders** wijzigen alleen via de orchestrator of een aparte header-lane. Een matching-lane die daar
  iets nodig heeft (een veld of een type), meldt dat in haar rapport en past het niet zelf aan;
- declareer nooit een tweede keer iets wat al in een header staat. Hoort het elders, verplaats het dan.

### Data-annotatie

- **Globals** hebben in splat een `symbol_addrs.txt`-regel met adres en type/grootte (`D_8001xxxx = 0x8001xxxx;
  // size:0x10`).
- **Definitie (R2):** de definitie staat in de unit waarvan het data-, rodata- of bss-bereik het adres bevat.
- **Annotaties in de bron:** er staan geen adressen in commentaar (R21), behalve de `unk_XX`-offsets in structs
  (R27).

### Bewijsbronnen, in volgorde van gewicht

1. **PsyQ-SDK:** de headers (`libgpu.h`, `libgte.h`, `libcd.h`, `libspu.h`, `libetc.h`, `libapi.h`) en de
   `.LIB`/`.OBJ`-signatures van de versie die we vaststellen.
2. **Strings in de binaries:** menu- en itemteksten, `printf`-formaten, `cdrom:\…`-paden.
3. **Sibling binaries [geverifieerd 2026-12-02]:** de EU- (SCES-00321) en JP-schijf (SCPS-10028) staan in
   `/mnt/user/appdata/wildarms-regions/{eu,jp}/extracted/` (zelfde 51 bestandsnamen als US; nooit committen).
   Geen van beide heeft symbolen of debugstrings met spelnamen.
   - **EU = dezelfde bron, gebouwd met Cygnus GCC 2.7.2-970404** (`SN32.3.7.0004 (SonyPSX)`, decompals'
     `gcc-2.7.2-cdk`, `/opt/cc/2.7.2-cdk`), aspsx 2.60 en dezelfde `-G` als US; PsyQ-libs uit 1997/98. Gemeten met
     `make eucheck` (zie Commando's en `reports/eucheck.md`): cdk reproduceert EU exact voor 84% van main's C-functies
     (2.7.2-psx 37%, 2.8.1 19%), en het frame voor 2218 van 2239. CDSTG heeft geen sleutel: 108 programma's zijn
     byte-identiek aan US, de andere 19 verschillen alleen in data.
   - **Een tweede antwoordsleutel.** Echte bron compileert onder cdk naar EU's code. Geeft onze bron dat niet, dan
     verschilt onze spelling ergens die 2.7.2 niet ziet (of de EU-bron veranderde). Zijn EU's bytes gelijk aan US
     (de EU-build veranderde niets), dan is zo'n verschil zeker een andere spelling dan het origineel.
   - **Fantoomslots tegenover gedeclareerde locals:** cdk maakt de dode-pseudo-slots van 2.7.2 niet, maar houdt een
     ongebruikt gedeclareerd aggregaat wel (`func_80065010`: 72 met de `RECT`, 64 zonder; EU 72). `eucheck` deelt elk
     tekort en elk ongelezen stackgebied in als **source** (ook in EU: gedeclareerd object), **artefact** (alleen
     2.7.2: een andere spelling zoeken) of **mixed**. 42 van de 44 B2-locals met een R36-label geven onder cdk EU's
     frame.
   - **JP is een eerdere, andere build** (text 0xCB000, libs uit 1995/96); maar ±380 US-functies hebben daar
     dezelfde opcodes. Nog niet verder gebruikt.
   - demoschijven: niet verzameld.

4. **Gedrag uit de recomp-runtime (§4):** telt alleen als ondersteunend bewijs voor een verzonnen naam, nooit
   als "origineel".

### Commando's

| doel | commando |
|---|---|
| toolchain bouwen (eenmalig) | `docker build -t wildarms-tools docker` |
| asm en linkerscript regenereren | `tools/dk make split` (overschrijft geen bestaande `src/*.c`) |
| bouwen | `tools/dk make -j12` |
| byte gate | `tools/dk make -j12 check`: `sha1sum -c config/checksums.sha1`, met als uitvoer `build/main.exe: OK` |
| per-functiecheck | `tools/dk make diff F=<func>` (meerdere: `F="a b"`, listing: `V=1`); zonder `F`: alle C-functies |
| rulechecker | `tools/dk make rules` (alleen [match]: `build/tools/rulecheck -q`); exit 1 bij een [match]-finding |
| voortgang | `tools/dk make progress`: matched onder de rules en bytes matched, per module en unit, plus `MATCH-PENDING` |
| baseline | `reports/progress.txt`, bijgewerkt bij elke merge (orchestrator) |
| eerste C-concept | `tools/m2c <unit> <func>` (m2c, gepind in het image). De uitvoer is een concept, nooit bron: herschrijf het tot het de rules haalt |
| drafts | `tools/dk make drafts`: compileert elke unit met `NON_MATCHING` (de geparkeerde drafts) en meldt drafts die niet meer compileren, bijvoorbeeld na een headerwijziging. Draai hem na elke headerronde |
| twin finder | `tools/dk make twins A="-p -m 'cdstg*'"`: groepen gelijke functies over alle modules (relocaties gemaskeerd); `-p` = groepen met een C- en een asm-lid |
| template finder | `tools/dk make twins A="-t -m main"` (`-a`: ook sjablonen met alleen asm-leden; `-r 0.8`: drempel voor bijna-paren; `-q`: alleen paarregels): per asm-functie de C-functie (gematcht onder de rules) met hetzelfde sjabloon (opcodes en registers; immediates, stackoffsets en relocaties gemaskeerd), of een bijna-paar (opcodes alleen, banded LCS, score ≥ 0.90), met per paar welke immediates, callees en data verschillen. Bytetweelingen laat hij aan `twinport`. ±25 s over alle modules |
| EU-kruiscontrole | `tools/dk make eucheck` (`M=`, `F=`, `V=1`, `A=-a`): compileert onze C en de drafts met EU's compiler (cdk) en vergelijkt met EU's code; lijsten (a) gematcht maar niet EU, (b) stackgaten source/artefact/mixed, (c) drafts exact tegen EU. Uitleg en cijfers: `reports/eucheck.md` |
| wanddiagnose | `tools/dk make why F=<func>` (`M=` bij een naam in meer units, `V=1`: volledige listings): één rapport voor een draft, gecompileerd zoals `make drafts` (zonder de `INCLUDE_ASM`). (1) Woorden af tegen US (positioneel zoals `make diff`, LCS zoals `eucheck`) en de eerste afwijkende instructie naast retail; (2) dezelfde rest tegen EU onder cdk, met het oordeel: rest in US én EU = bronspelling, alleen in US = codegen van 2.7.2, of geen helder EU-signaal (EU roept anders aan of wijkt veel verder af: EU's bron veranderde); (3) registers: per variabele (sdb uit een `-g`-compile, gekoppeld aan haar reg/v-pseudo) ons register of stackslot, het register dat retail daar gebruikt, global-alloc's uses/live/calls/prioriteit en volgorde (`-dg`/`-dl`), plus wie de afwijkende registers krijgt (globale variabelen of temporaries/local-alloc); (4) per lus uit `-dL` de bivs en elke giv-beslissing ("not worth while, X vs Y", reduced, combined); (5) frames ours/US/EU/ours@cdk met eucheck's klasse. ±2 s (eerste keer ±10 s: compileert de unit). Een diagnose, geen bewijs (R17) |
| mapdata | `tools/dk make maps` (`M=cdstg005`: één map; `A=-c`: alleen dekking en round trip, schrijft niets): leesbare listings van de tabellen, scripts en teksten van de 127 maps uit je eigen `CDSTG.BIN`, in `build/maps/` (±2 s). De listings zijn spelinhoud: nooit committen en er niets uit overnemen in reports, commentaar of commits. Elke listing geeft bij opnieuw assembleren dezelfde bytes. Het formaat, de dekking en wat onbekend is: `reports/mapdata.md` |
| gedragstest | `tools/dk make equiv F=<func>` (`M=<module>`; zonder `F`: alle drafts, ±40 s; `V=1`: dekking en de sprongen die nooit genomen zijn; `A="-c"`: ook gematchte functies, `-M n`: mutanten): voert retails code en onze gecompileerde C uit vanuit dezelfde verzonnen toestanden en vergelijkt aanroepen, geheugen, GTE en returnwaarde. `equal` telt alleen samen met de dekking en is een test, geen bewijs. Bewerk je een draft, dan moet hij `equal` blijven, ook als de bytes dichterbij komen. Het zegt niets over een match (Wet 1 en 2 blijven gelden). Stand per open functie en wat de tool niet ziet: `reports/open.md` |
| twin porter | `tools/dk make twinport A="SRC:FUNC [DST:FUNC]..."` (of `-a -m 'cdstg*'`): zet een gematchte functie over naar haar tweelingen, met hernoemde symbolen; houdt alleen exacte resultaten die de gate en de rules halen (`-n` dry run) |
| permuter-wachtlus | wacht op je eigen runs met de PID's die je bij de start bewaart (`wait $pid` of `kill -0 $pid`), niet met `pgrep -f permuter`: dat patroon telt de eigen opdrachtregel van de lus mee en eindigt nooit |
| permuter | `tools/permute setup [<module>/]<unit> <func>` werkt ook op GTE-functies (asm in `PERM_IGNORE`, operanden in `PERM_PRETEND`; setup controleert dat de basis gelijk compileert). `/opt/permuter` in het image. Alleen voor een gediagnosticeerde register- of schedulingmuur (skill `permute`). Een resultaat is een aanwijzing, geen bron (R17) |

De Makefile draait met `pipefail`: een fout van cc1 in de pijp `cpp | cc1 | maspsx | as` laat de build falen.
Vóór 2026-11-25 ging zo'n fout ongemerkt verloren. Met `.DELETE_ON_ERROR` (2026-11-26) blijft na een mislukte
compile ook geen half object achter dat bij de volgende `make` up-to-date lijkt.

Alleen de succesregel van de byte gate telt. Een functie is pas matched als de gate OK is *en* de rules haalt.

### Checkerconventies

- **R36-markering:** een local die nergens gebruikt wordt, telt niet als nepcode (R17) als op zijn regel, of op de
  commentaarregel er direct boven, `R36` of `BUG` staat. Dat label vraagt het bewijs uit R36.
- **R33 en notities:** een blok `//`-regels direct boven de functie dat met `R36`, `BUG` of `RULE-EXCEPTION` begint, mag
  tussen de banner en de functie staan (sinds 2026-12-22). Ander commentaar hoort in de banner.
- **R13:** niet geïmplementeerd. Het project is C, dus de rule is niet van toepassing.
- **Bekende gaten** (de reviewer let erop):
  - R4 vangt niet `((u8 *)p)[N]` zonder `&` en niet `(s32)p + N` (wel `((T *)&x)[i]`, sinds 2026-12-04);
  - R17 vangt geen locals die geschreven maar nooit gelezen worden;
  - `volatile` in `#define`-bodies wordt niet gecontroleerd;
  - `#if`-takken worden zonder preprocessor gelezen.
- **Fantoomframe van 8 bytes:** GCC 2.7.2 reserveert een stackslot voor elke pseudo die de combine-pass
  dood achterlaat (bijvoorbeeld de gekopieerde instaptest van een `for`-lus). Een frame van 8 bytes zonder
  stacktoegang komt dus uit echte C, vaak uit leestoegang via de juiste struct (`D_80133DD8.unk_8[...]`), en
  nooit uit een dummy-local.
- **`volatile` op `frameStep` (was `D_800D300C`) (besluit orchestrator, 2026-11-25):** geaccepteerd als origineel. Retail laadt de
  global twee keer in één argumentenlijst (`func_80058A98`) zonder store ertussen. GCC 2.7.2 voegt twee gewone
  loads samen, en er is geen alternatieve bron gevonden. Kan de gebruiker terugdraaien naar `MATCH-PENDING`.
- **Impliciete `int` (K&R):** functies zonder `return` waarvan retail `$v0` bij de exit levend houdt, waren
  waarschijnlijk definities zonder returntype. Die schrijf je als `s32` met een R36-label: "valt van het eind
  af, zoals retail".
  - **Waar het bekend is:** de state-handlers van `btl_state`.
  - **Waar de bron nog open is:** `Menu_EquipWinDraw` (was `func_8005DA60`) en `Menu_SkillWinOpen` (was
    `func_8005C130`) (menu_equip, menu_skill) sluiten alleen met een niet-void returntype. Bij C130 moet het een callee zijn
    (`func_8005C054`, `Menu_FillSkillList` (was `func_80045954`) of `func_80057DEC`), maar welke is onbewezen.
- **Ongebruikt stackobject van 8 bytes:** `Menu_AutoBattleWinDraw` (was `func_8005FE24`), `Menu_OptionsWinDraw` (was
  `func_800602F8`) en `Menu_EquipWinDraw` (was `func_8005DA60`) (menu_status, menu_equip) zijn sinds 2026-12-02 matched onder
  besluit B3: EU houdt dezelfde `RECT`-ruimte (`make eucheck`: source).
- **Lege functies** die splat als `void f(void) {}` schrijft, tellen mee als matched. Hun prototype (de
  parameters) is nog niet bewezen.

### Campagne-afspraken

- **Eén lane tegelijk** (besluit van de gebruiker, 2026-12-04, bij 6% van de weeklimiet; was twee sinds 2026-11-26).
  Kleine lanes met een korte, vaste lijst, zodat er weinig halverwege wegvalt.
- *(oud)* **Maximaal twee lanes tegelijk** (besluit van de gebruiker, 2026-11-26). Zo blijft de campagne binnen de
  gebruikslimiet van 5 uur, en valt er minder werk halverwege weg. Lanes die alleen draaien (headers, structuur)
  tellen als één.
- **Workers committen vaak.** Een worker die stopt op de limiet, kan niet hervat worden. Een nieuwe worker gaat
  verder vanaf de commits in de slot.

### Besluiten over de uitgestelde lijst (gebruiker, 2026-11-27)

De gebruiker volgt het advies van de orchestrator. Uitvoering in een aparte lane.
- **A. Ontbrekende prototypes en impliciete `int`: geaccepteerd.**
  - **Om welke gevallen het gaat:** de ariteit van `Btl_ShowMessage` (was `func_8007D660`), `Btl_GetUnitObj` (was `func_80071AAC`) en `func_8003B270`; de
    returntypen van `Btl_SetBit` (was `func_80070600`), `Btl_AngleTo` (was `func_8006C6A0`), `func_800AB91C` en `Btl_GetArmBulletsLeft` (was `func_8009D8D8`); welke callee bij
    `Menu_SkillWinOpen` (was `func_8005C130`) een waarde teruggeeft; het returntype van de callback `UnkActFn_8008E25C`; het type van de
    handlertabel `armFns` (was `D_800CA690`)/`fastDrawFns` (was `D_800CA6C4`); `flags` in `func_80056510`.
  - **Hoe:** een aanroep zonder prototype in scope, of een definitie met impliciete `int`, precies zoals de bytes
    laten zien. Elke plek krijgt `// RULE-EXCEPTION: R25, <bewijs uit de bytes>`.
  - **Voorwaarde:** het patroon moet voor die functie bewezen zijn. Een gok wordt het niet.
- **B, uitkomst van de pass (2026-11-27):** met expressievormen sluit geen enkele functie. Het bewijs wijst op
  gedeclareerde maar ongebruikte locals in het origineel:
  - **Plaats:** in `Btl_PartyStartSkill` (was `func_80083C74`) ligt de ongelezen 0x40 *onder* een echte geïnitialiseerde local. GCC 2.7 zet
    temporaries, frames van inline helpers en dode pseudo's altijd *na* de gedeclareerde locals. Op die plek kan het
    dus alleen een gedeclareerd aggregaat zijn.
  - **Grootte:** 0x40 is precies een `UnkMove_8006C250`, de eerste local van de tweeling `Btl_PartyAim` (was `func_8008225C`).
  - **Tweelingen:** de RECT-gevallen hebben een tweeling met een echte `RECT` op dezelfde plek (`func_80064958`).
  - **Gedrag van GCC 2.7 (gemeten):** een ongebruikt aggregaat houdt zijn stackslot. Dat geldt ook in een dood
    blok, na een `return`, en in een inline helper.

  Over het accepteren van zo'n restant-local (R17 "genuine", met een R36-label) moet de gebruiker beslissen.
- **B, extra bewijs uit de overlays (2026-11-28):** tien overlays (cdef08, cdgd00/05/07/09/10/15/17/19/20)
  bevatten dezelfde handler die een spawn op een willekeurige plek rond entry 0 doet. Die heeft telkens 0x40
  ongebruikte bytes, precies de grootte van één `UnkEffectEntry_80087A74`. Negen daarvan zijn verder byte-exact, en
  in cdgd20 ligt de 0x40 direct onder een VECTOR die wel gebruikt wordt. Nog 48 handlers hebben dezelfde layout.
- **F. Het stackobject van `main()` (besluit van de gebruiker, 2026-11-28): een array van OT-pointers.** Bewijs: main
  vult woorden 0-3 met `ClearOTagR`, en `Fld_DrawModeChars` (was `func_80066BBC`) gebruikt woord 4 als OT. Typ het als `u_long *ot[N]` (of een
  struct die met zo'n array begint, als de bytes meer velden tonen). N en de rest van het object volgen uit main
  (`func_80038D70`, fld_player) en zijn gebruikers; wat niet bewezen is, krijgt een `guess:`-commentaar (D). Het
  ontgrendelt `func_80069128`, `Fld_DrawModeChars` (was `func_80066BBC`) (sys_meter) en de tekenfuncties van btl_draw.
- **B2. Ongebruikte stackruimte als gedeclareerde, ongebruikte local (besluit van de gebruiker, 2026-11-29).** Een
  gedeclareerde local die nergens gebruikt wordt, telt als echt (R17-genuine, met een R36-label) als aan **alle vier**
  voorwaarden voldaan is:
  1. de ongelezen stackruimte is precies de grootte van één type dat de functie of haar familie gebruikt
     (`UnkEffectEntry_80087A74`, `VECTOR`, `MATRIX`, `RECT`, ...);
  2. ze ligt tussen de gedeclareerde locals, waar GCC 2.7 alleen gedeclareerde locals zet, niet in het gebied voor
     temporaries of uitgaande argumenten;
  3. een tweeling of zusterfunctie uit hetzelfde sjabloon heeft op dezelfde plek een echte, gebruikte local van dat
     type. **Dezelfde plek** betekent dezelfde positie tussen de locals (besluit van de gebruiker, 2026-11-29): de
     `sp`-offset mag verschillen door een ander uitgaand-argumentengebied, want dat volgt uit de aanroepen en niet uit
     de declaraties. Een local die wel geschreven maar nooit gelezen wordt, telt niet als "gebruikt";
  4. de functie is verder exact met alleen die ene declaratie (of de set declaraties die de zuster echt gebruikt).

  **Uitgevoerd (2026-11-29):** 18 functies (16 overlays, `func_80065010`, `func_80054AA8`). Afgewezen (voorwaarde 3):
  menu_status/menu_equip `Menu_AutoBattleWinDraw` (was `func_8005FE24`), `Menu_OptionsWinDraw` (was `func_800602F8`),
  `Menu_EquipWinDraw` (was `func_8005DA60`) (`func_80064958` is een ander sjabloon) en de 0x50-familie. Kandidaten
  onder de relatieve lezing (nog uit te voeren): cdef08 `Btl_LeaveRingTrail` (was `func_8017E008`), btl_draw
  `func_80078280`/`784E4`/`787E0`/`78B18`, snd_driver `func_80063C94`, btl_shot `Btl_ShotCircle` (was
  `func_8007B744`), cdef00/01 `Btl_EffectGlow` (was `func_8017DCDC`/`func_8017DBC8`). Het label noemt de zuster en de
  offset: `// R36: declared, unused; cdef08 Btl_FxBreak uses it at sp+0x10` (bij een andere `sp`-offset: `... uses it
  at sp+0x40, the same slot among its locals`). Gevallen zonder zuster met een echte local op die plek blijven open. De
  checker verandert niet (een R36-label laat een ongebruikte local al door); de reviewer controleert bij de merge dat het label een zuster en offset noemt.
- **H. `volatile` op `vsyncMode` (was `D_800D3024`) (besluit van de gebruiker, 2026-11-30): geaccepteerd**, zoals `frameStep` (was `D_800D300C`). Bewijs:
  `Btl_SetVSyncMode` (was `func_8006C638`) leest hem direct na zijn eigen store terug, de lege wachtlus in `func_800784E4` laadt hem elke ronde,
  en `Gfx_InitScreen` (was `func_8002298C`) zet de store vóór die van `frameStep` (was `D_800D300C`). Met `volatile`
  blijven alle C-functies exact; sys_meter's `Sys_DrawMeter` (was `func_8006656C`) leest hem één keer (`if ( ( mode =
  vsyncMode ) != 0 ) div = mode;`), zoals retail.
- **I. `layerGlowCounts` (was `D_8012D790`): twee declaraties in het origineel (besluit van de gebruiker,
  2026-12-01).** fld_layer gebruikt de global als laagaantallen (`s32[2][2]`); de onbereikbare functies btl_main
  `Btl_InitLayerPrims` (was `func_80067714`) en btl_draw `Btl_AddLayer` (was `func_800770C4`) zijn alleen exact met
  `extern s32 *layerGlowCounts;`. Die twee units definiëren `LAYER_GLOW_COUNTS_AS_POINTER` (was
  `D_8012D790_AS_POINTER`) (verbergt fld_layer.h's declaratie) en declareren de pointer zelf, met een `BUG`-label en
  `// RULE-EXCEPTION: R2` op de declaratieregel. De checker laat R2 alleen door met die notitie op of direct boven de
  regel; elke andere R2-uitzondering vraagt een besluit van de gebruiker.
- **J. Eigenaar van het leadblok 0x80011420 (besluit van de gebruiker, 2026-12-02): uit het bewijs.** Een lane bepaalt
  welke unit het blok definieert en of het data is (schrijvers zoals `Fld_ResetMapProgram` (was `func_8002FAA8`), linkvolgorde, sectiebereik), zet het
  type `mapIface_t` (was `unk80011420_t`) over naar main's headers en de definitie naar die unit. De gate controleert elke byte. Wijst het
  bewijs twee kanten op, dan stopt de lane en gaat de keuze terug naar de gebruiker.
  **Uitkomst (2026-12-02):** het is één object (`Fld_ResetMapProgram` (was `func_8002FAA8`)/`Fld_RunMapProgram` (was `func_8002FD50`) bereiken meerdere members vanaf één
  basis) in `.rdata` (dus `const` in C). Twee lezingen, met dezelfde bytes: (A) een apart data-object dat vóór sys_main
  gelinkt is; (B) het eerste `const`-datum van sys_main.c. Een C-definitie vraagt casts van de eigen adressen in de
  initialisaties. **Besluit van de gebruiker (2026-12-02):** de eigenaar blijft open en de data blijft asm (geen bewijs
  dat A en B onderscheidt); type en `extern mapIface_t mapIface;` (was `unk80011420_t`, `D_80011420`) staan in
  `game_state.h`, de users lezen members. Daarmee matchen `func_8003D060`, `Fld_ScrCallCode` (was `func_8004ECF8`),
  `Fld_DoMapRequests` (was `func_8002FC1C`), `Fld_RunMapProgram` (was `func_8002FD50`). `Fld_ResetMapProgram` (was `func_8002FAA8`) (fld_program) is nog asm.
- **B3. EU-bewijs vervangt de zuster bij B2 (besluit van de gebruiker, 2026-12-02).** Een gedeclareerde, ongebruikte
  local telt ook zonder zuster als echt (R17-genuine, R36-label) als (1) `make eucheck` het ongelezen gebied als
  **source** indeelt (EU's cdk-build heeft dezelfde ruimte, en cdk maakt geen dode-pseudo-slots), (2) de grootte precies
  één type is dat de functie of haar familie gebruikt (B2.1), (3) het gebied tussen de gedeclareerde locals ligt (B2.2)
  en (4) de functie verder exact is met alleen die declaratie (B2.4). Het label noemt het EU-bewijs:
  `// R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)`. **Mixed**: alleen het deel van
  EU's grootte; de rest is een spelling. **Artefact**: geen local, zoek de spelling. De reviewer controleert de klasse
  met `make eucheck F=<func>`.
- **L. Gematcht maar niet EU (besluit van de gebruiker, 2026-12-02): blijft matched, wel herwerken.** De 303 functies
  uit lijst (a) van `reports/eucheck.md` tellen als matched (US-bytes en rules kloppen). Ze staan op een herwerklijst;
  lanes zoeken met EU de echte spelling, eerst de vier waar EU's bytes gelijk zijn aan US (`func_80063F48`,
  `func_80064DA8`, `Btl_ShotTurnDue` (was `func_8007BD34`), `Btl_MonsterWinOpen` (was `func_80092928`)). Een herschrijving moet de US-gate en de rules blijven halen.
- **K. Woordkopie via een cast (besluit van de gebruiker, 2026-12-02): toegestaan, smal.** `*(u_long *)&x` (twee
  halfwords of een `DVECTOR`/`CVECTOR` als één woord, retail `lw`/`sw`) mag alleen (1) binnen één benoemde macro per
  patroon, nooit los in een functie, (2) als per patroon is aangetoond dat een gewone toewijzing en een union andere
  bytes geven, en (3) met `// RULE-EXCEPTION: R4, <bewijs>` bij de macro. Toegepast (2026-12-02): `setTileXY4` en
  `setVertexXY` (fld_layer), `clearCdLoc` (cd_file), elk met de bytegroottes van toewijzing en union als bewijs.
- **M. `displayState` (was `D_80104F00`..`F08`) als één object van 12 bytes (besluit van de gebruiker, 2026-12-07).** `main()` houdt
  `&displayState.buffer` over de framelus in een register, wat GCC 2.7 alleen doet voor een object groter dan small data. De drie
  aangrenzende globals (displaymasker, vorig masker, buffer) zijn één struct `displayState_t` (was `unk80104F00_t`) in
  `gfx_screen.h`; `main()` is matched.
- **N. De records op `D_800D2DF4`/`D_800D2E04`/`D_800D2E0C`: twee declaraties, zoals besluit I (besluit van de gebruiker,
  2026-12-07).** De header houdt de record-struct van 8 bytes (btl_menu leest `unk_6`). Units die het veld op +6 alleen
  als losse `s16` lezen (fld_player `func_80036AFC`: `grappleStepZ` (was `D_800D2E0A`); btl_party `Btl_PartyAim` (was
  `func_8008225C`), btl_monster `Btl_MonsterStartSkill` (was `func_800871B4`): `D_800D2DFA`; `partyMenuRequest` (was
  `D_800D2E12`) waar dat geldt) verbergen de struct-declaratie met een guard-macro in de header en declareren de losse
  global zelf, met een `BUG`-label en `// RULE-EXCEPTION: R2, decision N` op de declaratieregel. Elke unit alleen als
  de bytes het tonen. (Nu `battleMenuRing`/`mainMenuRing`/`partyMenuRing` met de guards `BATTLE_MENU_RING_AS_FIELDS`,
  `MAIN_MENU_RING_AS_FIELDS`, `PARTY_MENU_RING_AS_FIELDS`; `D_800D2DFA` is nu `battleMenuRingSound`, lane 110.)
- **O. Een dode regel uit een zusterstap (besluit van de gebruiker, 2026-12-12).** Een toewijzing die in deze stap niet
  gelezen wordt, telt als echte bron (R17-genuine, R36-label) als (1) dezelfde regel letterlijk zo in een zusterstap of
  zusterfunctie staat waar hij wel gebruikt wordt (gekopieerde code), en (2) EU onder cdk met de regel exact is. Het
  label noemt beide. Wordt EU er slechter van (cdef07 `Btl_EffectField` (was `func_8017F510`)), dan blijft het een
  fakematch. Toegepast: btl_spellcmd `Btl_RunAttackSpell` (was `func_8008BC8C`), `Btl_RunStateSpell` (was
  `func_8008C438`), `Btl_RunDrainSpell` (was `func_8008CC7C`) (de `target = ...`-kop van steps 0/1).
- **P. Kopieën van stack-argumenten (besluit van de gebruiker, 2026-12-12): geaccepteerd.** De locals die de 5e en volgende
  argumenten bij de entry kopiëren (btl_draw `func_80076908`, `func_80076B88`) tellen als echte locals, omdat US en EU
  exact zijn en lane 53 acht andere vormen uitsloot. Label: R36 met dat bewijs.
- **Q. B3 voor arrays (besluit van de gebruiker, 2026-12-12).** B3 geldt ook voor een array van één type uit de functie of
  haar familie (`RECT rects[2]`, `UnkEffectEntry_80087A74 entries[17]`), als `make eucheck` het gat als **source** indeelt.
  Het label noemt type, aantal en het EU-bewijs. Zonder EU-bevestiging (eu-only, mixed zonder EU-deel) blijft het open.
- **R. Twee views op één global, zoals I en N (besluit van de gebruiker, 2026-12-12).** fld_effect ziet `grappleRope`
  (was `D_800D2CA0`) als groter object (`Fld_EffectGrapple` (was `func_80041AE8`)), fld_player ziet
  `groundSlipperyLast` (was `D_80117A38`) zo (`Fld_StepDash` (was `func_800329B8`)). Die unit verbergt de
  header-declaratie met een guard en declareert de global zelf als array, met een `BUG`-label en `// RULE-EXCEPTION:
  R2, decision R`. Alleen waar de bytes het tonen. Ongesized (`extern RECT D_800D2CA0[];`) waar de bytes alleen tonen
  dat het object niet klein is en geen grootte (een gesizede `s32[3]` zou libcd's `D_80117A3C` overlappen); dit is de
  enige toegestane vorm van `extern x[]`, en alleen onder deze guard. Uitgevoerd 2026-12-12 (`GRAPPLE_ROPE_AS_ARRAY`
  (was `D_800D2CA0_AS_ARRAY`), `GROUND_SLIPPERY_LAST_AS_ARRAY` (was `D_80117A38_AS_ARRAY`)). **Uitgebreid (gebruiker,
  2026-12-13):** R geldt ook voor de eigenaar zelf als er maar één view is, mits US en EU het object als groot behandelen (btl_unit `D_800C9468_AS_ARRAY`, `func_8007F42C`).
- **S. Een local met een handleradres (besluit van de gebruiker, 2026-12-12): geaccepteerd als EU het bevestigt.**
  btl_main `Btl_Enter` (was `func_80068D1C`), `func_800681C8`, `func_8006839C`: de local die bovenaan het adres van
  `Btl_RunPartyHandler` (was `func_800852A4`) krijgt, telt als echt als de functie onder cdk EU's code exact geeft
  (`make eucheck`); anders blijft hij open.
- **T. Besluit A met een keuze zonder byte-effect (besluit van de gebruiker, 2026-12-12).** Is het patroon van A voor een
  functie bewezen (een callee geeft een waarde terug, een parameter is `int`), maar geven twee of meer kandidaten overal
  dezelfde bytes in US en EU, dan kiezen we de meest aannemelijke met een `guess:`-commentaar dat de alternatieven noemt
  (zoals besluit D). Toegepast op menu_skill `Menu_SkillWinOpen` (was `func_8005C130`), btl_main `func_80067F00`,
  menu_window `func_80056510`. Terug te draaien.
- **U. Een ongebruikte static voor een gat in de eigen `.sbss`/`.bss` (besluit van de gebruiker, 2026-12-12).** Moet een
  unit haar `.sbss` in C schrijven (retail spreekt een static via `$gp`+offset aan) en ligt er tussen twee statics ruimte die
  niets leest, dan mag die als ongebruikte static van precies die grootte (R36-label met het gat en het EU-bewijs), alleen als
  EU's `.sbss` hetzelfde gat op dezelfde plek heeft. Een gat aan het eind blijft asm (zoals fld_anim's tail).
  **Nu zonder toepassing (lane 139, 2026-12-22):** het eerste geval, 0x800D2B24 in het oude btl_uppereffect, is door de
  splitsing vervallen. Het gat ligt nu aan het eind van `btl_uppereffect`'s `.sbss` en is asm (`btl_uppereffect_tail`);
  de ongebruikte static is weg.
- **V. Een no-op-store die EU bewijst (besluit van de gebruiker, 2026-12-12).** Een regel die een veld ongewijzigd
  terugschrijft (`x = x;`), telt als echt als EU onder cdk met de regel exact is en zonder niet, en geen SDK-macro of andere
  spelling het geeft. Label: `// BUG (decision V): ...` met het bewijs, en `// RULE-EXCEPTION: R17, decision V` direct
  boven de regel (de checker laat de self-assignment alleen met die notitie door). Toegepast: fld_script `Fld_ScrTimer`
  (was `func_8004F9D8`), snd_driver `func_80063B00`.
- **W. Een inline helper met US- en EU-bewijs (besluit van de gebruiker, 2026-12-12).** Een `static inline` helper telt
  als echt als hij US en EU (cdk) exact maakt, geen gewone C-vorm zonder helper dat doet, en hij een benoembare taak heeft
  (R16). Het label noemt het bewijs. Toegepast: btl_draw `func_800784E4`; fld_ground
  `Fld_FindSlope` (lane 142). btl_auto `Btl_ListAutoFastDraws` heeft geen helper nodig (`% 16`, lane 142).
- **X. Een generieke local hergebruikt als extra referentie (besluit van de gebruiker, 2026-12-14).** btl_turn
  `func_8006EB1C`: `k` (het snelheidsverschil) houdt ook de wisselkans (`k = D_800C8E88[j]; if ( func_8006C054( 100, k
  ) )`). Direct meegeven laat `k` `$a3` verliezen aan de giv `&ids[k]` (17 woorden); US en EU (cdk) zijn exact met het
  hergebruik. Telt als matched met `RULE-EXCEPTION: R30, decision X`, zoals de hergebruikte locals van §6 punt 10. Een
  stuurkopie (`best = k;`) blijft een fakematch.
- **Y. `who = NULL` in de spawn-wrappers (besluit van de gebruiker, 2026-12-17).** Zegt de vlag `0x1000000` dat `who` twee
  `VECTOR`s is, dan staat er `pos = who; who = NULL;` en daarna `target = who;` (er is dan geen unit als doel). Telt als echte bron:
  US en EU (cdk) zijn er exact mee, en geen andere vorm (helper, `target = NULL`, `target` na de `if`) is dat in een van beide.
  Toegepast op cdef00 `Btl_SpawnScatter` (was `func_8017C7DC`)/`Btl_SpawnGlow` (was `func_8017C8AC`), cdef01 `Btl_SpawnScatter` (was `func_8017C7F8`)/`Btl_SpawnGlow` (was `func_8017C8C8`); dezelfde vorm geldt voor
  cdef02 `Btl_SpawnGlow` (was `func_8017CAAC`) en cdef03 `Btl_SpawnGlow` (was `func_8017CB70`) als US en EU ermee exact zijn.
- **Z. Het rastersjabloon van CDSTG (besluit van de gebruiker, 2026-12-23): geaccepteerd als gelabelde aanname.** De zes
  stapfuncties `Map_StepFlightSky` (000), `Map_StepTileGrid` (001), `Map_StepHorizon` (038) en `Map_StepTwinGrids` (073, 084,
  125) declareren `SVECTOR v[3]` en gebruiken alleen `v[0]`; in 038, 073, 084 en 125 staat ook de scrollregel van de laag uit
  `Map_StepFlightSky`, die daar niets doet. Bewijs: verder byte-exact, in alle zes dezelfde 16 ongelezen bytes, en vijf van de
  zes starters laten op dezelfde manier `tw[0]` van hun `RECT tw[3]` ongebruikt. Er is geen EU-sleutel, dus het label (R36)
  noemt het een aanname. Geldt alleen voor deze zes; elk ander geval zonder EU-bewijs blijft onder B2/B3/O vallen.
- **AA. `Map_GetTargetRing` (besluit van de gebruiker, 2026-12-23): geaccepteerd.** cdstg005: `ring` houdt eerst de afstand in
  z (`ring = 0x48; ring -= actor->body.z;`) en daarna de ring; een eigen `dz` is op zijn best 2 woorden af. Telt als matched
  met `RULE-EXCEPTION: R30, decision AA`. **Afgewezen op dezelfde dag:** `Btl_MonsterReact` met de -1 via de pointerparameter
  `obj`. Dat blijft een fakematch, ook al zijn US en EU er exact mee.
- **B. Ongebruikte stackruimte: niet met dummies.** Eerst een gerichte pass met expressievormen waarbij GCC zelf
  ruimte maakt (zie het bewijs bij `Gfx_RunFades` (was `func_8002DCFC`)). Wat dan overblijft, blijft open of `MATCH-PENDING`.
- **Uitgevoerd (2026-11-27):** A, C en de muisfuncties.
  - **C bleek grotendeels overbodig.** GCC 2.7 voegt twee vergelijkingen van velden van hetzelfde object samen tot
    één gemaskeerde woordvergelijking. Gewone veldvergelijkingen matchen dus, en er was geen union nodig. Omgekeerd
    bewijst zo'n samengevoegde vergelijking dat de velden in één object liggen (bijvoorbeeld `moveTarget` (was `D_8011FB08`)).
  - **Nog open uit A:**
    - `Menu_SkillWinOpen` (was `func_8005C130`), `func_80056510`: uitgevoerd onder besluit T (2026-12-12);
    - zeven grote callers van `Btl_ShowMessage` (was `func_8007D660`): nog niet geschreven.
  - **Nog open uit C:** `func_8002A0EC`. Alleen de cast-pun houdt de positie op de stack.
- **C. Twee kijken op hetzelfde geheugen: als `union`.** Retail gebruikt beide kijken, dus een union is de eerlijke
  C-vorm, en die haalt R4. Een cast-pun doet dat niet.
- **D. Layoutkeuzes zonder byte-effect: laten staan**, met een `guess:`-commentaar. `layerGlowCounts` (was `D_8012D790`) (array of pointer)
  blijft open tot er meer bewijs is.
- **E. Losse gevallen:**
  - **Muisfuncties:** zelf declareren, met de signature uit de code van `MOUSE.OBJ` en `// RULE-EXCEPTION: R6`
    (het object komt uit de 3.0-set en heeft geen SDK-header).
  - **Libsnd-namen uit de linkvolgorde:** houden, met hun markering.
  - **Open blijven:** `volatile` op `vsyncMode` (was `D_800D3024`), de no-op-store in `func_80063B00`, de gemeenschappelijke staart van sys_main, en het leadblok.

### Opgeschoond en beslist door de orchestrator (2026-11-29, op verzoek van de gebruiker)

Alleen keuzes zonder byte-effect of die de gate controleert, die terug te draaien zijn en geen [match]-rule versoepelen.
- **No-op-stores: de bron is een SDK-macro (orchestrator, 2026-11-29).** Retails laden-en-ongewijzigd-terugschrijven
  komt exact uit `setVector` (libgpu.h) over de bestaande waarden, bijvoorbeeld `setVector( v, v->vx, v->vy + d, v->vz )`:
  `func_80078B18` is er byte-exact mee, en battle-overlays deel 5 schreef zulke draaiingen al zo. Dat is R16 (de
  PsyQ-macro herstellen), geen nieuwe rule. Pas het per functie toe op de 9 gevallen (CDSTG 027/029/117/098/109,
  cdef01 `Btl_FxBazooka` (was `func_8017CA5C`), cdgd01 `Btl_RunStoldarkCmd` (was `func_8017C020`), main `func_80063B00`, `Fld_ScrTimer` (was `func_8004F9D8`)) met de SDK-macro die het
  geeft (`setVector`, `setRGB0`, `setXY0`, ...). Ook `applyVector( v, dx, dy, dz, op )` geeft het patroon (een
  component 0 is laden-en-terugschrijven; cdef01 `Btl_FxBazooka` (was `func_8017CA5C`), cdgd01 `Btl_RunStoldarkCmd` (was `func_8017C020`)). Waar geen SDK-macro het
  patroon geeft, blijft de functie open: `Fld_ScrTimer` (was `func_8004F9D8`) (één `s32`-woord) en `func_80063B00` (één `s16`-vlag).
  **Derde bron (CDSTG deel 7, 2026-11-30):** een geketende toewijzing met een conditionele waarde,
  `a->x = a->y = c ? 240 : 160;`, laat GCC 2.7 zelf het binnenste veld herladen en terugschrijven. Zo sloten de vijf
  CDSTG-gevallen, zonder macro.
- **Al beslist en uitgevoerd, van de lijst gehaald:** de handlertabel `armFns` (was `D_800CA690`)/`fastDrawFns` (was `D_800CA6C4`), `UnkActFn_8008E25C`,
  `Btl_SetBit` (was `func_80070600`), `Btl_GetUnitObj` (was `func_80071AAC`), `Btl_AngleTo` (was `func_8006C6A0`), `func_800AB91C`/`Btl_GetArmBulletsLeft` (was `func_8009D8D8`) en `Btl_ShowMessage` (was `func_8007D660`) (besluit A); de
  twee woordvergelijkingen (besluit C); de muisfuncties en de libsnd-namen (besluit E); `D_800D2554` (open punt 9).
  Hun gebruikers zijn C en halen de rules. Wat daar nog asm is (`Btl_ShotCircle` (was `func_8007B744`), `Btl_CanAffordSkill` (was `func_8007E340`), `Btl_PartyAim` (was `func_8008225C`),
  `Btl_MonsterReact` (was `func_80085EA8`), ...), is gewoon werk of valt onder een ander open punt (groep B).
- **G1. Het gat in `unkGame_t`:** blijft `unk_B0[0x34]` plus drie records van 0x30 op `unk_E4`, met een
  `guess:`-commentaar (besluit D: layout zonder byte-effect).
- **G2 ingetrokken (2026-11-29):** niet risicoloos. `UnkStruct_800D2E04` is 8 bytes en btl_menu gebruikt zijn `unk_6`,
  terwijl `menu_party.h` `partyMenuRequest` (was `D_800D2E12`) (= `D_800D2E0C`+6) als losse global declareert. Terug op
  de uitgestelde lijst.
- **G3 (uitgevoerd 2026-11-29: unit sys_init). De gemeenschappelijke staart van sys_main** (main, boot, opening:
  dezelfde vier functies en hetzelfde laatste `.data`-woord): een apart gedeeld bronbestand, volgens het bestaande
  model (`dir: ../main`, zoals cd_file en CDSTG's map_common). De `.data`-tabel ervoor blijft per programma in
  sys_main/boot_main/title_main. De gate beslist of de grens klopt.
- **Besluit C voor `Fld_ActorMoves` (was `func_8003C3A4`): uitgevoerd (2026-11-29).** Gewone membervergelijkingen zijn exact (GCC voegt ze
  samen tot één `lw`), een union was niet nodig.

### Uitgestelde besluiten

**Besluit van de gebruiker (2026-11-25):** keuzes die op zwak of onbewezen bewijs rusten, houden we strikt.
Bewaar ze tot het gros van de code gedaan is; dan is er misschien meer bewijs. Workers en orchestrator beslissen
zulke gevallen niet zelf. Ze laten de functie `MATCH-PENDING` of open, en zetten het geval in deze lijst.

| geval | functies | wat er beslist moet worden |
|---|---|---|
| `encounterSound` (was `D_8010E158`)/`monstersBeaten` (was `D_8010E14C`) als members van `scriptBlock` (was `D_8010DFB8`) | **opgelost 2026-12-13 onder besluit R** (lane 85): sys_res en btl_monster zien +0x190/+0x194 als members van een unit-view `scriptBlockExt_t` (was `unk8010DFB8Ext_t`) (guard `SCRIPT_BLOCK_AS_EXT` (was `D_8010DFB8_AS_EXT`) in `game_state.h`; EU adresseert ze als blok-offsets); `returnArea` (was `D_8010E150`) blijft los voor `Fld_ScrReturn` (was `func_8004C150`); fld_encounter `Fld_RunEncounter` (was `func_800653E0`) leest `encounterSound` (was `D_8010E158`) los (zelfde bytes, besluit D) | — |
| Ongebruikte stackgebieden zonder zuster | na besluit B3 (2026-12-02) alleen nog gaten die niet in één type passen: game_item `Btl_UseItem` (was `func_80047E08`) (0x20; `s32[8]` zou letterlijk onder Q vallen, maar `s32` is geen familietype: open), sys_res `Sys_ExecOpening` (was `func_80024F48`) (0x68), btl_party `Btl_RunSkillCmd` (was `func_8008457C`)/`Btl_MonsterRunSkill` (was `func_80087484`) (0x440 = 17 effect-entries), cdgd10 `Btl_EffectHalo` (was `func_8017D16C`) (0x20 onder model), boot `main` (`RECT rect` 8 bytes en `TILE tile[2]` 0x20, ongelezen; byte-exact, MATCH-PENDING; EU's `main` is andere bron, eucheck: eu-only); plus de CDSTG-gevallen (geen EU-sleutel) en de 'mixed'-gevallen | een ander type, een array, of een spelling |
| Registerprioriteit door een ongeïnitialiseerde local | **opgelost 2026-12-23 (lane 146):** btl_turn `Btl_CalcDamage` matched met twee statements per arm in plaats van een geneste `Btl_Vary` | — |
| CDSTG-rastersjabloon: 16 ongelezen bytes na een SVECTOR | **opgelost 2026-12-23 onder besluit Z**: `Map_StepFlightSky`, `Map_StepTileGrid`, `Map_StepHorizon` en `Map_StepTwinGrids` (073, 084, 125) zijn matched | — |
| Twee betekenissen in één local (R30) | **beslist 2026-12-23:** cdstg005 `Map_GetTargetRing` telt (besluit AA, matched); btl_monster `Btl_MonsterReact` met de -1 via de parameter `obj` telt niet en blijft open | een andere bron voor `Btl_MonsterReact` |
| Scalaire store via `unk_44` | cdstg005 `Map_EnterBestTime` (was `func_8015D3E8`): alleen exact met `*(s32 *)mainIface->unk_44 = ...` (was `D_8015F634`) (GCC 2.7.2 herlaadt dan de globale pointer). **Open gelaten (gebruiker, 2026-12-17):** geen union-view in de interface op basis van één store | ander bewijs voor een `s32 *`-view |
| `func_80079FA8` krijgt een pointer waar main een `VECTOR` by value declareert | **opgelost 2026-12-05 onder besluit A** (orchestrator): de overlays roepen hem zonder prototype aan (`FUNC_80079FA8_UNPROTOTYPED`-guard in `btl_camera.h`, `BUG` + `RULE-EXCEPTION: R25`); cdgd20 `Btl_EffectBarrage` (was `func_8017C960`) matched. cdgd00 `Btl_RunGurdijeffCmd` (was `func_8017C01C`) blijft open: 0x18 ongelezen bytes (geen één type) en een `s0`/`s1`-wissel | — |

### Verzoeken voor subsysteemheaders (verwerkt door een header-lane)

Alle verzoeken tot en met header-lane ronde 7 (2026-11-28) zijn verwerkt. Wat nog openstaat, staat bij
"Uitgestelde besluiten" of hieronder.
- **Zwak, niet beslist:**
  - `UnkNumRect_8007DDBC` als PsyQ `RECT`;
  - het prototype van `func_800995D8`;
  - `func_80076714` (wel of niet ORIGINAL-ASM).
- **Open uit de CDSTG-lane (2026-11-28):**
  - `mapIface_t` (was `unk80011420_t`) (het leadblok als interfacetabel van de mapprogramma's) staat voorlopig in
    `include/cdstg/cdstg.h`. Zodra het leadblok een eigenaar heeft (uitgestelde lijst), neemt main het type over.
- **Header-lane ronde 8 (2026-11-29):** de verzoeken uit ut0, battle-overlays deel 5, main 55710 en CDSTG deel 4
  zijn verwerkt. Niet toegepast: gedeelde helpers voor de groepsindexering in `btl_local.h` (kosten bytes in
  `Btl_CountMonsters` (was `func_8006E36C`), `Btl_SetMonsterObjFlags` (was `func_8006D32C`), `Btl_GetMonstersSizeKind` (was `func_8006E3D0`)). Opgelost 2026-12-12: het record op +0x7E in `unk801341E8_t` (lane 69; `Fld_SetMode` (was `func_80033FA0`) matched). Open: `func_800647A0` zonder prototype bij `Fld_DrawModeChars` (was `func_80066BBC`).
- **Header-lane ronde 9 (2026-11-29):** de verzoeken uit main-lane 2 zijn verwerkt. `D_800C75EC` bleek een member
  (`flightViews[i][2]`, was `D_800C75E8`), en `UnkObj_8008E14C.unk_54` een union (`DVECTOR`/`long`, besluit C). Opgelost 2026-12-12 (lane 76): het sub-object
  `UnkGroups_80071C48` op `ctx + 0x50` (0x2598 bytes; `func_8006839C` matched). Open:
  het commentaar "1EEF4 telt het op met 0x40" bij `flightView[2]` (was `D_800D2D9C`) in `game_state.h` (verloren bij het opvouwen van
  `D_800D2DA0`, 2026-11-29).
- **Header-lane ronde 10 (2026-11-29):** de verzoeken uit main-lane 3 zijn verwerkt; `effectLightColor` (was `D_800D2B20`) is 8CCB8's
  `CVECTOR` (8CCB8's `.sbss` begint nu op 0x800D2B20).
- **Header-lane ronde 11 (2026-11-30):** de verzoeken uit main-lane 4 en 5 zijn verwerkt (`UnkMdl_800761D4`,
  `Btl_SetTrumpCardLevel( ctx, s32 arg1 )` (was `func_8009E300`) met ongelezen arg1, `effectHostOverlay` (was `D_800D2DB0`) in 55710). Open: `D_800D2E98` (55710 definieert hem,
  extern staat in `5BA18.h`).
- **Header-lane ronde 12 (2026-11-30):** de verzoeken uit main-lane 6b zijn verwerkt (`D_8012D108.unk_74` als union
  van de twee views, besluit C; `partyMenuOffsets` (was `D_800C892C`) hoort bij 48D0C). Open: 7EDCC's `.sdata` naar de dot-vorm zodra
  `Btl_MonsterWinDraw` (was `func_80092E0C`) C is (die mist alleen nog 8 frame-bytes zonder B2-zuster).
- **Bekende spelling (CDSTG deel 9):** GCC 2.7 vouwt een constante over een `+`: `(P - K) + Q` wordt `P + (Q - K)`.
  Retails `div + (x - 8)` komt dus uit `div - 8 + x`. Dat is gewone C, geen fakematch; herbekijk zulke muren zo.
- **Header-lane ronde 13 (2026-12-01):** de verzoeken uit main-lane 7 en CDSTG deel 9 zijn verwerkt (`Btl_PosAround` (was `func_80081F84`)
  K&R onder besluit A, `unkActorAnim_t.unk_26` als `SVECTOR`, `scriptBlock_t.unk_BC` (was `unk8010DFB8_t`)/`unk_C0`, tabelrecords met bitfields).
  `viewZoom` (was `D_800D2EE8`) blijft signed (main's `Fld_StepViewZoom` (was `func_80044F88`) bewijst het); de unsigned view hoort bij cdstg's interfaceveld `unk_64`.
  De `<rand.h>`- en prototypegaten in cdef06, cdgd18, cdgd01 en cdgd06 zijn gedicht (overlays deel 10).
- **Header-lane ronde 14 (2026-12-01):** de verzoeken uit main-lane 8 en overlays deel 11 zijn verwerkt (dash- en
  lift-sub-structs, `VSYNC_EVERY( mask )` in `10770.h` (verzonnen naam), `Btl_StartEntryAnim( …, s32, s32 )` (was `func_800A17F0`)). Open: de draft van
  55710 `Btl_InitAnimObjs` (was `func_80067D60`) gebruikt membernamen die niet meer bestaan (al stuk vóór deze ronde).
- **Header-lane ronde 15 (2026-12-01):** de verzoeken uit main-lane 10, 11 en 12 zijn verwerkt: `UnkTex_8006C95C.unk_24`,
  `unk80120280_t.unk_14`/`unk_16` als `u16` (alle drie de lezers `lhu`), `D_80011B00`/`D_80011B4C` in `game_tables.h`,
  `UnkCmd_8008EE10` met `__attribute__(( aligned( 4 ) ))` (een `u32`-bitfield voor de vier bytes verschuift main's data), de
  tabellen van `Btl_ShowMessage` (was `func_8007D660`) (`btlMessageKinds` (was `D_800C9420`) in `6C9EC.h`, `skillNameTables` (was `D_800C75FC`) in `10770.h`). `unk8012DEA8_t.unk_30` is een hele
  `unk80133EBC_t` (2D704 schrijft het geraakte actor-id via place + 0x28).
- **Bekende spelling (header-lane ronde 15): de plaatsingsmuur.** Retail berekent het hele product in elke tak:
  `sx = ( ( ( x - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;` in de ene, zonder `& 0xFFF` in de andere. GCC
  2.7 cross-jumpt dan de gemeenschappelijke staart (halvering, schaal, vermenigvuldiging) en dat geeft retails registers en
  volgorde. Een `x = ...;` per tak met het product erna geeft de muur. Zo sloten 2D704 `Fld_EffectFootprint` (was `func_80040140`), `Fld_EffectAnim` (was `func_8003E4C0`),
  `Fld_EffectScatter` (was `func_8003EC40`) (en de nieuwe `Fld_EffectShard` (was `func_8003F5D8`), `Fld_EffectOrbit` (was `func_80040420`)); 281D4's `func_8003BC4C` heeft dezelfde vorm.
- **Header-lane ronde 16 (2026-12-02):** de verzoeken uit main-lane 13 zijn verwerkt: de secties van een actoranimatie
  in `game_state.h` (`unkActorAnimRec_t.unk_2` als `u16`, `unk_8`/`unk_C` als `unkActorAnimPart_t *`/`unkActorAnimCell_t *`),
  `stepSound` (was `D_800D2604`)/`footprintStepSound` (was `D_800D2614`) in `281D4.h`, en `unk801322B8_t.unk_0`/`unk_8` (nu `frameTimer_t.vsyncs`/`frameVsyncs`) als `u32` (de lezers schuiven en delen
  unsigned; `unk_8` volgt omdat `Gfx_InitScreen` (was `func_8002298C`) beide in één geketende toewijzing wist). 281D4 `func_80038DF4` matcht.
- **Bekende spelling (header-lane ronde 16): een `?:`-index.** `&p[c ? i + d : i]` laat fold de som over beide armen
  verdelen: de basis wordt vóór de test geladen, retail telt basis + index op (basis eerst), en cse volgt de join van
  de armen niet, zodat een pointer-local erna in een register blijft (`func_80038DF4`; ook de wraps in 13CAC
  `func_80027B58`). Een toewijzing aan een pointer-local (`part = &a->unk_8[i];`) geeft ook basis-eerst.
- **Bekende spelling (header-lane ronde 16): stackhomes in declaratievolgorde.** Reload geeft gespilde locals hun
  stackslot in declaratievolgorde; de volgorde van retails homes is dus de declaratievolgorde (13CAC `func_80027B58`).
- **Open uit CDSTG deel 12 (2026-12-02):** `game_state.h` `scriptBlock_t` (was `unk8010DFB8_t`): `s32 unk_B8` op +0xB8 (nu in `unk_A0[0x1C]`); cdstg046 `Map_ActorRoute` (was `func_80159500`) leest en wist hem als woord.
- **Open uit main-lane 14 (2026-12-02):** `btl_local.h`: misschien een sub-object op `UnkCtx_80071C48` +0x6D64
  (`unk_6D64`..`unk_6DE8`); EU's code van `func_80067B5C` houdt een pointer naar `ctx + 0x6D64` in `$s3`. Opgelost (lane 98):
  de aanroep van `func_800647A0` zonder prototype in `Fld_DrawModeChars` (was `func_80066BBC`).
- **Bekende spelling (main-lane 14): de lusdrempel van strength reduction.** `cc1 -dL` toont per lus "giv ... not
  worth while, X vs Y": GCC 2.7.2 reduceert een adres als `&a[i - 1]` niet meer zodra de lus ±63 instructies heeft.
  Een extra statement in de lus (`x = src->y; x |= 1;` in plaats van één expressie) kan zo de vorm van retail geven
  (`Btl_StartEffect` (was `func_800877E8`)).
- **Bekende spellingen (B3-lane, 2026-12-02):**
  - drie `+=` op één struct, geschreven x, y, z, geven stores in de volgorde x, z, y;
  - een `move`-local die op meer dan één plek gezet wordt, houdt 2.7.2 ervan af `&entry->unk_4` een eigen
    lusregister te geven (sloot meerdere step-1-lussen);
  - `rec->unk_6 *= -1` geeft retails `lh`, `= -rec->unk_6` geeft `lhu`;
  - EU's code beslist tussen entry- en move-toegang (cdgd01 D4A4, cdgd06 C7D8, cdgd14 C79C, cdgd00 C580).
- **Open uit de B3-lane:** 7EDCC `Btl_MonsterWinDraw` (was `func_80092E0C`) (8 bytes, waarschijnlijk een `RECT`) wacht op 7EDCC's `.sdata` in de
  dot-vorm. (`Btl_EffectField` en `Btl_EffectRevive` zijn matched in lane 142.)
- **Opgelost (main-lane 16, 2026-12-04):** `UnkFileSlot_800D2FB0.unk_0` is een union (`word`/`file[4]`, besluit C);
  `Btl_StateLoadMonsters` (was `func_80073934`) matched. R4 vangt nu ook `((T *)&x)[i]`.
- **Header-lane ronde 17 (2026-12-07):** de verzoeken uit ut0 (lanes 26, 27, 29, 32) zijn verwerkt: `D_80019978[3]` staat
  in `game_tables.h`, `startChoice` (was `D_800D2C5E`) in `10770.h` (rest_sbss-common; 10770 leest hem absoluut), `cardBackdropModes[2]` in `8CCB8.h`
  (rest_bss, direct na 41554's glyphschaduw `glyphShadow` (was `D_800DFE98`), die `D_800D2F82 * 9` = 0x90 bytes is; main heeft geen gebruiker).
  `D_801BFA0C`/`D_801BFA0E` zijn `D_801BFA08[2]`/`[3]` (één object, `s16[4]`; de US-bytes zijn gelijk, een struct blijft
  een `guess:`). De opmerkingen met unitnamen in de subsysteemheaders volgen de split van 48D0C en 827E4.
  Open: `unkCardHeader_t` volgt de `_CARD`-layout van de SDK-samples uit het geheugen van de worker (de samples zitten niet
  in de zip); `guess:`-commentaar staat er sinds lane 28.
- **Bekende spelling (lane 33): een lus met de test bovenaan.** Waar retail test-bovenaan-en-terugspringen heeft (een
  `firstfile`/`nextfile`-lus), komt dat uit *eerste element apart + `while ( next(...) )`*: GCC voegt de twee gelijke
  staarten samen tot retails vorm. `while`/`for`/`for (;;)` zetten de test onderaan. Een binnenlus die retail aflopend
  toont, kan in de bron oplopend staan (`for ( j = 0; j < 15; j++ )`); GCC keert hem zelf om (ut0 `func_801B2B50`). Toont EU's cdk-code de lus oplopend, schrijf hem oplopend (lane 93, ut0 `func_801B6F28`).
- **Bekende spelling (lane 41): een staart per tak verhoogt de registerprioriteit.** Staat dezelfde statement aan het eind
  van beide takken (`if ( pass ) *depth += pass << 11;`), dan telt GCC 2.7 de extra referenties mee voor de
  registerprioriteit, en voegt hij de kopieën pas na de allocatie samen (cross-jumping). Zo wisselen twee variabelen van
  register zonder dat de code verandert (13CAC `Fld_RunAnim` (was `func_8002C0F8`); verwant aan de plaatsingsmuur).
- **Opgelost (lane tool-sbss, 2026-12-12): `.sbss` met 8-byte-statics.** Oorzaak: maspsx' 2.60-regel voor `.lcomm`
  (macht van twee); retail volgt de regel van aspsx 2.56 (op 4, afgerond op 4). maspsx draait nu met 2.56 (§2); 13CAC's
  `.sbss` staat in C.
- **Bekende spelling (lane 42): `move` in alle stappen.** In de effect-handlers van de overlays wisselen `move` en een
  andere variabele van register als de ene stap `move` gebruikt en de andere `entry->unk_4`. `move = &entry->unk_4;` in
  elke stap en overal via `move` geeft `move` genoeg referenties (cdef03 `Btl_EffectVoid` (was `func_80181EE4`), cdef10 `Btl_EffectAura` (was `func_8017D1D8`); US en EU
  exact). Andere handlers die beide mengen, zijn kandidaten.
- **Opgelost (lane 45):** `displayState` (was `D_80104F00`) staat in `symbols.main.txt` (zonder grootte; main's asm blijft gelijk), ut0
  `func_801B9E5C` matched. `tools/permute` geeft ongeprototypeerde callees `int f();` in de base (besluit A).
- **Opgelost (lane 142; open sinds lane 45):** cdef07 en cdef10 `Btl_EffectField`: `move = &entry->move;` staat een tweede keer
  tussen twee aanroepen in de lus, niet in de `for`-kop; US en EU exact.
- **Open uit lane 44 (2026-12-07):** 4A38C `Menu_SkillWinDraw` (was `func_8005CBB8`) roept `func_800AB9D0` zonder prototype aan (retail sign-extendt
  het resultaat niet, 97C70 wel): guard `FUNC_800AB9D0_UNPROTOTYPED` in `97C70.h` onder besluit A; de aanroep heeft nog een
  `RULE-EXCEPTION: R25`-notitie nodig zodra de draft matcht. `game_tables.h`: `D_80017EFC` heeft minstens 10 entries;
  splats `D_80017F20` is element [9] (headerverzoek: grootte/commentaar).
- **Bekende spelling (lane 49): schrijf via de lus-pointer zelf.** Een kopie van een poolpointer (`prim = ft4;`) is na een
  `if`-join geen inductievariabele meer, dus GCC maakt van de field-stores geen eigen register per pool. Stores via de
  pointers zelf (`ft4->`, `semi->`) geven retails vorm (13CAC `func_800286F4`, US en EU exact).
- **Bekende spelling (lane 50): één join vóór de laatste `return`.** Retail laat de staarten van switch-cases samenvallen
  op die van de eerste case. Dat lukt alleen als ze naar een label springen dat al bestond toen jump2 liep: een
  `if (...) {...} else {...}` met één `return 1;` erna. Twee losse `return 1;` maken een nieuw label (`INSN_UID < max_uid`
  faalt) en de staarten blijven apart (8B14C `Btl_CeciliaSurvival` (was `func_8009CE78`)).
- **Bekende spelling (lane 51): global of local allocatie.** Een local die in twee blokken gebruikt wordt (bijvoorbeeld in
  beide takken gezet), gaat naar de globale allocatie; een local die maar in één blok leeft, krijgt local-alloc. Dat
  verschuift registers. Een gedeelde local die op één plek wegvalt (een veld direct lezen in plaats van via `cmd`) kan
  een register vrijmaken (712B4 `Btl_PartyStartSkill` (was `func_80083C74`)).
- **Opgelost (lane 142; open sinds lane 54):** btl_anim `Btl_StepQuadAnim` (was `func_800761D4`) en btl_draw `Btl_DrawTmd` (was
  `func_80077D08`).
- **Bekende spellingen (lane 56):** een wislus oplopend schrijven (`for ( i = 0; i < 8; i++ ) a[i] = -1;`): GCC keert hem
  om en zet de teller na de gehoiste constante, zoals retail (`Btl_FastDrawTrickster` (was `func_8008B468`)). Lusvariabelen op functieniveau of per
  case-blok declareren verandert de allocatie.
- **Bekende spellingen (lane 57):** een groepsindex die bovenaan en vóór meerdere groepslussen gezet wordt, is één local op
  functieniveau (krijgt `$a0`; 7762C `Btl_FastDrawSonicBuster` (was `func_8008AF94`)). Elke geraakte unit in een groepslus via dezelfde pointer-local
  benoemen (`target = &group->unk_1C[...]; act( ctx, unit, target, 0 );`) verhoogt de prioriteit van die local
  (`Btl_ArmShot` (was `func_80089688`)). Retail indexeert `D_8001D4E4` als één array (`slot * 4 + arg3`) en `elementNames[0]` als records van 8.
- **Bekende spellingen (lane 58):** een local die in elke arm van een `if` apart gedeclareerd wordt, krijgt local-alloc per
  arm (6C9EC `Btl_ShowNum` (was `func_8007DDBC`)). `( a + i )->f` in plaats van `a[i].f` draait de operanden van de adresoptelling om
  (`Btl_SetNumDigits` (was `func_8007DB28`)). 5BA18 `func_8006EB1C` wacht op het sub-object op `ctx + 0x50` (`btl_local.h`, header-lane ronde 9).
- **Bekende spellingen (lane 64):** een `?:` naar een nieuwe local (`target = ( slot == -1 ) ? cmd->unk_6 : slot;`) breekt
  cse's hergebruik van een constante over de join (8CCB8 `Btl_FireArm` (was `func_8009DD08`)). Eén gedeelde store na de takken in plaats van
  een store per tak verlaagt de registerprioriteit van de pointer (`Btl_SkillDangerousObject` (was `func_8009FC08`)). 8CCB8 `Btl_EffectDummyDoll` (was `func_800A5730`) gebruikt een
  dode `move = &entry->unk_4;` uit zijn sjabloon `Btl_EffectAbsorb` (was `func_800A4AA8`) onder besluit O (EU exact).
- **Lokalen met een betekenis (orchestrator, 2026-12-12):** een single-use local is geen Section F-temp als hij een eigen
  betekenis heeft en de functie ook tegen EU exact is (33EE8 `func_8004BB0C`: `scale`, `dist` naast `w`, `h`). Zonder
  EU-bevestiging blijft zo'n functie geparkeerd (`Game_TestFlag` (was `func_80050E4C`): EU 1 woord af, zusterfuncties zonder die locals).
- **Boot (lane 66, orchestrator 2026-12-12):** `logoAreas` (was `D_800326A8`/`D_800326B0`; de tekengebieden van de uitgeversregel en van
  de boog in het logo, beide naar `SetDrawArea`) is één `RECT[2]` in `include/boot/8F70.h`, net als besluit M: boot's `main` houdt het adres
  van `[1]` in een register, wat GCC 2.7 alleen bij een groter object doet. Terug te draaien. Opening's `main`: de
  worker meldde dat `runFlags` (was `D_800D2C50`) als `u32` main heel laat; dat klopt niet (main's gate faalt), dus open.
- **Bekende spellingen (lane 68, CDSTG):** één pointer-local twee keer zetten (`layer = ...[1]; ...; layer = ...[0];`)
  ordent de loads vóór de tweede toewijzing en hergebruikt het register (cdstg035 `Map_StepHoppers` (was `func_8015B7CC`)). Eerst de basis, dan
  `+= index` (cdstg005 `Map_GetTargetRing` (was `func_8015D310`)). Een pointer in de `for`-init zetten verkort zijn live range en kan een bijna-gelijke
  registerprioriteit omdraaien (cdstg106 `Map_StepQuadRow` (was `func_801592C0`)).
- **Bekende spellingen (lane 75):** een giv krijgt alleen een eigen register als hij vroeg in de lusbody berekend wordt
  (`left = i * 16 - 4;` bovenaan, 546B4 `Btl_DrawWipe` (was `func_80065B20`)). Hoogt retail `i` vóór `p` op, dan hoort `p++` in de `for`-kop.
- **Bekende spelling (lane 89): de SDK-macro groepeert de som.** Waar retail een optelling anders associeert dan de
  draft, geeft vaak `setXYWH( p, x, y, w, h )` (of `setXY4`) de goede groepering: een `+1` in de breedte wordt
  `( x0 + 1 ) + w` (83188 `Btl_StatusWinDraw` (was `func_8009488C`)). Een smalle cast `( s16 )( ... )` op een coördinaat kan nodig zijn als beide
  compilers hem tonen; noteer het gemeten bewijs.
- **Bekende spellingen (lane 94):** houdt retail een sign-extensie (`sll/sra 16`) die elke spelling laat vallen, kijk dan hoe
  een operand eerder in de functie opgehoogd wordt: `to += 0x1000` geeft dezelfde `ori` als `to |= 0x1000`, maar combine kan dan
  niet meer bewijzen dat de waarde past en houdt de extensie (5BA18 `Btl_AngleStep` (was `func_8006C7E0`)). Laadt retail een argument al in het
  testblok vóór de branch, dan las de bron het vóór de test in een local, ook als maar één arm hem gebruikt (`Btl_ResetPartyPose` (was `func_8006D880`)).
- **Bekende spellingen (lane 95):** laat retail een net opgehoogde global bij de exit in `$v0`, dan geeft de functie hem terug
  (`return ++D_800D2E58;`, 1E30C `func_8002EF54`; `void` geeft hem een later register). Kopieert retail een lopende pointer pas na
  de gehoiste lusopzet uit `$v0`, schrijf dan `base + n * size` in plaats van `p += size` (12B34 `Fld_LoadMapImages` (was `func_800247AC`)). Een `s16`-member
  met `lhu` plus `sll/sra`: de eerste gebruiker is een smalle `s16`-berekening, zet die vóór het `int`-gebruik (11D28). Een
  tekentest op een `s16`: `x & 0x80000000` geeft `srl 15; beq` onder 2.7.2 en `sll 16; bgez` onder cdk; `x < 0` geeft overal
  `sll 16; bgez`.
- **Bekende spellingen (lane 96):** een absolute waarde naast een getekende local (retail `negu` naar de abs-variabele, de
  getekende blijft voor tekentests): `if ( d >= 0 ) a = d; else a = -d;`. De ternary, `ABS()`, `abs()` en `if ( d < 0 )` worden
  `a = d; ...; a = -a;` en cse wisselt dan de twee variabelen (2D704 `Fld_BlockStep` (was `func_80044360`), US en EU exact). Een constante per tak
  met één store in `$v0`: een if/else met een store per arm; een ternary houdt de waarde over de test levend (10770
  `Fld_StepMapChange` (was `func_8002198C`)).
- **Bekende spellingen (lane 97):** test retail `== k`, dan `< k+1`, dan de volgende waarde, dan had de switch nog een case
  buiten k (een no-op-case met `break`); zijn test verdwijnt maar vormt de boom (1EEF4 `Fld_StepCurse` (was `func_80035150`), de actieve toestanden
  ±2). `x = ( x != 0 ? --x : 23 ) % 24` houdt beide stores (fold duwt `% c` in de armen); `x--; x %= 24;` verliest de eerste
  (`Fld_StepTurn` (was `func_80031E64`)). `% 2^n == 0` op een signed teller geeft de temp een eigen register, `!( x & 3 )` niet. Een gedeelde
  `||`-test in aparte armen met elk dezelfde toewijzing geeft de variabele een referentie extra, zoals een staart per tak
  (`func_800365D8`). `func_80036AFC` is alleen exact met een `do { } while ( 0 )` om één call: open.
- **Lane 98 (55710):** `Fld_DrawModeChars` (was `func_80066BBC`) matched: de aanroep van `func_800647A0` zonder prototype (besluit A, guard
  `FUNC_800647A0_UNPROTOTYPED` in `53710.h`; de enige aanroeper met niet-constante coördinaten toont het, geen `andi`/`sll/sra`).
  `Sys_InitMeter` (was `func_80066330`) is byte-exact alleen met adresrekenkunde op `D_800C8B2C[j]` (fakematch, MATCH-PENDING-draft); open spoor: het
  gedeclareerde type van het record. Houdt retail een tabelbasis in een register en rekent hij `base + j*size + k` per veld, dan
  waren de reads adresrekenkunde; `cc1 -dL` ("move-insn forces N") toont welke. De zeven kleine 55710-functies zijn ORIGINAL-ASM.
- **Bekende spellingen (lane 99):** maskeert de callee een argument zelf (`andi 0xFF`, `sll/sra 16`) en geven de callers
  `x & 0xFF` mee, dan is de parameter `u8` (`s16`) (51BE4 `func_80062A50`). `lbu`, `sll 24`, `bltz`, `sra` komt uit
  `s16 v = (s8)rec->veld;`. Zet retail iets vóór het adres uit een indexparameter, schrijf de parameter als `first` en loop met
  `for ( i = first; ...)` (281D4 `Fld_FindBreakable` (was `func_8003A130`)). Absolute `lui`-toegang tot twee members, gelezen en geschreven: `p = &D_x;
  p->a += ...;` (546B4 `Fld_StepEncounters` (was `func_800659B0`); EU houdt de basis in een register). Herlaadt EU een net opgeslagen waarde, dan
  switcht de bron op het veld zelf (41554 `func_80054950`). In een cijferlus de store vóór `n /= base` (53710 `func_80064330`).
- **Bekende spellingen (lane 100):** een lopende pointer die ook op offset 0 gelezen wordt, kost een register; indexeer bij
  elk gebruik (`Fld_GetRect( i )->`, 13CAC `func_80026A40`). Stores in hetzelfde blok als een constante returnwaarde komen na
  `v0 = const`; zet ze aan het eind van elke arm (33EE8 `Fld_ScrSetTarget` (was `func_8004F458`)). `setRECT` laadt x, y, w, h vóór elke store (13CAC
  `Gfx_AddDrawArea` (was `func_8002E9D8`)). Vormt EU een memberadres als symbool + k en telt het er nog een constante bij, dan verwees de bron naar het
  member op +k, vaak een pointer-local uit de zusterfunctie (858BC `Btl_ForceWinDraw` (was `func_8009693C`), besluiten B3 en O).
- **Bekende spellingen (lane 101):** `s16`-locals voor tabelwaarden (palet, schaduw) geven retails kopieën per lus; één
  `return` na het werk binnen één `if` verlaagt de referenties van een pointerparameter (41554 `func_800546A4`). In een groepslus
  een verse local als eerste in de body en een eigen pointer-local per lus (8CCB8 `Btl_UseEnemySkill` (was `func_800A0A54`)). `x * 64` naar een `u8` houdt
  de afgekapte waarde, `x << 6` niet; `angle += step, line++` in de `for`-kop (6824C `Btl_ForceRings` (was `func_80078E6C`), US exact, EU niet: lijst L;
  6824C's `.sbss` staat in C, met `6824C_tail`). In tekstprinters het teken als `s32` en de kleur eerst in de lusbody. Open:
  33EE8 `Spell_Heal` (was `func_80048038`)
  (US 23, EU 25: `slot`/`first` en `ch` een register verschoven; bronspelling; matched in lane 144).
- **Bekende spellingen (lane 102):** `if ( c ) r = A; else r = B;` voor de eindwaarde houdt een bestaand label vóór `r = B`,
  zodat jump2 de staarten samenvoegt; een `?:` maakt een nieuw label (33EE8 `Fld_ScrWait` (was `func_8004D5FC`)). `int` tegenover `s32`: een
  `while ( n-- )`-teller als `s32` (typedef van `signed int`) houdt een kopie van de oude waarde, als `int` wordt het
  verlagen-en-vergelijken-met--1 (53710 `func_8006440C`; gemeten: `s32` kost 60 woorden). Een bufferadres in een saved register
  komt uit een pointer-local die elke ronde gezet wordt; een andere kopievolgorde van parameters bij de entry komt uit het
  lopen over een kopie (`for ( p = fmt; ... )`). Open: 74684 `Btl_MonsterReact` (was `func_80085EA8`) (2 woorden).
- **Bekende spellingen (lane 104):** GCC voegt gelijke staarten van switch-cases samen; houdt retail de staart van één case
  apart, zet dan `live = 1;` in de andere cases ná de staptest (cdef03 `Btl_StepTrumpCard` (was `func_8017F158`), US en EU exact; ook de declaratievolgorde
  `move`, `unit`, `target`, `flags` telde voor EU). Blijft een constante store na een call bij ons naar beneden schuiven, dan helpt
  geen plaatsing: zoek een echte lus of macro (cdef03 `Btl_StepCosmicNova` (was `func_80180C04`), open). Besluit Y toegepast op zes spawn-wrappers (ook
  cdef02 `Btl_SpawnGlow` (was `func_8017CAAC`), cdef03 `Btl_SpawnGlow` (was `func_8017CB70`)).
- **Bekende spellingen (lane 105, CDSTG):** de luspass haalt constanten alleen uit de lus zolang het budget het toelaat, en
  dat krimpt per verplaatste waarde: de volgorde van de verplaatsbare waarden bepaalt welke constanten in de lus blijven
  (cdstg083). Een constante die in `$a1` in de lus herbouwd wordt, is nooit verplaatst; `$a3` wijst op reload (cdstg106).
  `addPrim( ot, &g->arr[buf][j] )` in een lus herlaadt de globale basis; een luspointer geeft retails ene variabele (cdstg076).
  In `w + ( sum )` tegenover `sum + w` beslist de evaluatievolgorde waar de index geladen wordt (cdstg020). Alleen een store via
  een gewone scalaire pointer op offset 0 laat GCC 2.7.2 gecachte globals vergeten; member- en array-stores niet (cdstg005).
- **Bekende spellingen (lane 106):** `ptr[i + 2]` wordt `(ptr + 2) + i` met een extra lusvariabele; een platte pointer met
  `buf + ( i + 2 ) * N` niet (8CCB8 `Btl_EffectFadeOut` (was `func_800A5EAC`)). Houdt retail `$v0` levend bij de exit, dan blijven de branch-slots onderaan
  de lus leeg: los eerst het returntype op (besluit A), dan de lusvorm. Een clamp test tegen de constante zelf (`r < 0`). Een
  store via een pointer laat 2.7.2 via pointers gelezen waarden vergeten: zet de vlag-`|=` vóór de andere stores als retail
  een veld herlaadt; zet een pointer-local vóór zijn eigen veldtest (281D4 `func_8003DD70`). `*dst = ...; src++; dst++;` en
  `*dst++ = ...; src++;` ordenen de ophogingen anders. Open: 33EE8 `Game_TestFlag` (was `func_80050E4C`) (EU 1 woord), 472B0 `Menu_MoveCursor` (was `func_80057FF0`) (17; matched in lane 144).
- **Bekende spellingen (lane 142): registers en prioriteit.**
  - **Dezelfde regel in beide armen.** GCC voegt de kopieën pas na de allocatie samen. Een toewijzing, een store of een hele staart met
    aanroepen die in elke arm voluit staat, telt dus vaker mee en wisselt registers: `Btl_CeciliaBalanced`,
    `Btl_RunValkyrieSpell` (retail laadt aan het eind van beide armen dezelfde waarde), `Map_StartRisingStrips` (tag en code). Zo ook
    gelijke switch-cases: schrijf ze twee keer uit in plaats van `case 2: case 4:` (`Btl_StepBazookaBlast`).
  - **Gedeelde local.** Een waarde in een ander register dan local-alloc zou geven, leeft in meer dan één blok. Eén `i` voor de zoeklus
    en de lus erin, één `p` voor alle puntarrays (`Map_StartHorizon`, `Map_StartFlightSky`, `Game_InitNewGame`). Een local met twee
    ongerelateerde taken kan ook de framegrootte verklaren (`Btl_EffectRevive`: `live` is ook de tweede index van het schudden; R30).
  - **Eigen local.** Elke tekenlus neemt haar primitive in een eigen pointer (`Menu_DrawSprites`). Een aparte teller voor één array
    (`i++, n++`) bepaalt de volgorde van de ophogingen (`Btl_RunValkyrieSpell`). Een constante die vreemd vroeg in een register staat, is
    een local die daar gezet is (`Btl_StepQuadAnim`).
  - **Prioriteit.** Een pseudo met een constante waarde krijgt een dubbele levensduur; registers van inkomende argumenten komen het
    laatst aan de beurt.
- **Bekende spellingen (lane 142): het lusregister van `&entry->move`.** De luspass voegt alle adressen samen in de *laatste* toegang in de
  bron. Schrijft de laatste regel het member op offset 0 (`move->frames = 32;` na `move->left = ...`), dan is dat adres
  `&entry->move` zelf en blijven alle toegangen op `move` (`Btl_EffectRevive`, cdgd01 `Btl_EffectJets`). Een tweede
  `move = &entry->move;` tussen twee aanroepen houdt `move` buiten de lusvariabelen (`Btl_EffectField`). Staan er twee armen, dan
  begint elke arm met die regel, vóór `Btl_StartEntryAnim` (`Btl_EffectEmLaser`). EU's listing toont per toegang welke pointer het is.
- **Bekende spellingen (lane 142): lussen.**
  - Een lijst oplopend vullen (`order[i] = i;`): GCC keert de lus om, en dat geeft de volgorde van de kop na een deling.
  - Een zoeklus met een spookslot van 8 bytes en index en cursor verwisseld: `i = 0; if ( count > 0 ) { n = count; do { ... goto found;
    ... i++; } while ( i < n ); }` (`Btl_PlaceCamera`) (staat nu in de inline helper `Btl_HasBoss`, besluit W: `return` in plaats van een `goto`). Twee pointers die vóór de lus gezet zijn, lopen samen op (`Snd_Tick`).
  - Records doorlopen met de grootte in een local (`Btl_MarkGroundFaces`); een pointer die eerst zelf stapt en dan gekopieerd wordt
    (`nf3++; hdr = (tmdHeader_t *)nf3;`, `Btl_DrawTmd`).
  - Dode voorwaardelijke code overleeft cse tot flow: ze telt mee in de lusdrempel en houdt variabelen in leven. Een uitdrukking in de
    binnenlus (`row % 2 * 64`) wordt eruit gehaald en verlaagt de drempel voor wat erna komt (`Map_StepTwinGrids`).
- **Bekende spellingen (lane 142): waarden.**
  - `x % 16` in plaats van `x & 0xF` op een `u8`-member dat twee keer gelezen wordt, geeft retails extra `andi 0xFF`
    (`Btl_ListAutoFastDraws`, `Game_InitNewGame`).
  - Members eerst in `s16`-locals lezen en elk resultaat via een eigen `s16`-local opslaan (`Gfx_UpdateDrawArea`). Een kopie van een
    `lh`-waarde in een delay slot plus 8 bytes frame: de local is `s16` en wordt in elke arm gezet (`Menu_Printf`).
  - Kleine arrays met een beginwaarde (tot 8 bytes: `s32 ofsX[2] = { -0x5000, 0x5000 };`) worden per element opgeslagen, na alle
    register-saves en in bronvolgorde; losse toewijzingen geven een andere proloog (`Btl_EffectEmLaser`).
  - Een deelsom in een local direct vóór de aanroep, en dan `b * 16 + gaps` (`Card_DrawFileScreen`); de toewijzing in de test van een
    clamp: `if ( ( vol += step ) > target ) vol = target;` (`Snd_Tick`); members lezen vóór de pointers naar hetzelfde object gevormd
    worden (`Fld_StepViewMotion`); één local die na elkaar x, y en z houdt, ordent de loads (`Btl_FxSpark`).
  - Een wissel via `memcpy` met één `u8 tmp[16]` (`Menu_SkillWinUpdate`); een kleine tabel als platte `s16`-array
    (`charStarts[i * 4 + 1]`, `Game_InitNewGame`).
- **Werkwijze (lane 142):** series varianten (volgorden, plaatsen, locals) parallel compileren tegen US én EU sloot meer dan losse
  pogingen. Zoek bij een lusmuur een gematchte functie met hetzelfde instructiepatroon en vergelijk deel 4 van `make why`. Wat open
  bleef en wat al uitgesloten is, staat in `reports/open.md` en boven elke draft.
- **Bekende spellingen (lane 143): givs tellen.** De luspass voegt alleen givs samen met dezelfde factor en dezelfde optelling, en
  reduceert een giv pas als zijn gebruik de lusgrootte waard is (`cc1 -dL`: "not worth while, X vs Y"). Tel dus hoe vaak retail
  `i + 1` (of `( i + 1 ) * 2`) *opnieuw* uitrekent: elke keer dat de bron het uitschrijft, komt er een giv bij, en boven de drempel
  wordt het één register. Een local die vóór een sprong gezet wordt (`y2 = y + 2;` vóór de `if`), is een giv die niet vervangen
  kan worden maar wel samengaat met zijn uitgeschreven tweeling (`( i + 1 ) * 2` in de test). Zo sloot `Map_StepWaveStrips` in zes
  programma's: `y2` voor de onderste lijn, de test uitgeschreven, en `i + 1` voor `v2` apart.
- **Bekende spellingen (lane 143): geen local voor een waarde in een argument en een latere test.** `odd = i & 1;` bovenaan laat
  het register van `odd` leven vanaf de eerste operand van de aanroep; `i & 1` uitgeschreven in het argument en in de test laat
  het pas na het argument beginnen. Twee instructies korter leven is genoeg om een registerprioriteit om te draaien (cdstg036).
- **Fantoomslots van 8 bytes, waar ze vandaan komen (lane 143).** GCC 2.7.2 maakt er een voor elke pseudo die een combine van drie
  instructies achterlaat: de gekopieerde instaptest van een `for` waarvan de 0 nog leeft, en een `switch` op een `s16` waarvan het
  geladen halfword daarna door `rec->step++` hergebruikt wordt. Tel ze per lus en per switch (`cc1 -dc`); cdk maakt ze niet. Is
  ons frame 8 te groot, dan heeft retail één zo'n combine minder (cdef08 `Btl_EffectDispell`, open).
- **Een store vóór een load die er niet van afhangt (lane 143).** De scheduler laat een store naar de branch zakken als hij
  kan zien dat de volgende loads een ander veld lezen (zelfde pointer, andere offset), en CSE voegt twee loads van hetzelfde veld
  samen als er geen store tussen staat. Houdt retail de store vóór de load en leest hij het veld daarna nog een keer, dan las de
  bron het veld door een pointer die de compiler niet tot dezelfde kan herleiden (cdef09 `Btl_EffectFlame`, open: welke is onbekend).
- **Bekende spellingen (lane 144): een eigen local voor het bedrag.** Houdt een `result` eerst een bedrag en daarna de vlag die
  de functie teruggeeft, dan erft het bedrag de registervoorkeur van de returnwaarde en schuift de hele lus een register op. Een
  eigen `amount` naast `result`, en de tabelpointer (`e = &spellDefs[id];`) vóór de kopie van de parameter (`first = slot;`),
  gaven `Spell_Heal` in US en EU exact. Lane 101 mat de splitsing zonder die volgorde (63 woorden): probeer ze samen.
- **Bekende spellingen (lane 144): één paar locals voor twee toetsen.** `Menu_MoveCursor`: `scroll` en `step` op functieniveau,
  door page-down en page-up gedeeld; elke arm houdt de paginagrootte in een eigen `page` (`step = page; if ( rest < step ) step =
  rest; scroll = step;` en `scroll = page; step = page;` tegenover `scroll = win->top; step = win->top;`). Een vlag als
  `step = 0; if ( c ) step = 1;` geeft een andere pseudo dan `step = c;`. Meerdere vormen zijn in US gelijk; EU beslist ertussen.
- **Bekende spellingen (lane 144): `( s16 )` op de plaats in `setXYWH`.** Zonder cast hergroepeert fold `x0 + w` over de som van de
  plaats en deelt CSE delen ervan tussen de hoeken; `setXYWH( p, ( s16 )( a + x ), ( s16 )( b + y ), w, h )` houdt de plaats als één
  afgekapte waarde, die retail per hoek opnieuw optelt. Zo sloten cdstg003/020 `Map_StepSpriteField` en cdstg076 `Map_StepRushBand`
  (daar vielen de locals `left`/`top` weg; `setXY4` ernaast houdt zijn uitgeschreven sommen). CDSTG heeft geen EU-sleutel; lane 89
  vond dezelfde cast met EU in `Btl_StatusWinDraw`. Kandidaat voor elke open tekenfunctie waar alleen de groepering van een som afwijkt.
- **De scheduler van 2.7.2, gemeten (lane 144).** `sched.c` plant een blok van achter naar voren op prioriteit (de langste keten
  naar het eind van het blok; een load telt 2). Een instructie die de enige set van een pseudo is, komt direct vóór haar gebruiker;
  een variabele die twee keer gezet wordt, krijgt die voorrang niet en haar berekening komt vroeg. Een instructie zonder gebruiker
  in het blok (`live = 1;`, een store) hangt aan de laatste sprong en zakt naar het eind, voorbij een call als de pseudo geen call
  kruist. Lusnotities zijn barrières: alleen een lusgrens houdt zo'n statement boven een call. De volgorde van scalaire statements
  en vroege locals doet er dus niet toe, de volgorde van stores wel (cdef03 `Btl_StepCosmicNova`, open).
- **Local-alloc: wie krijgt `$v0` (lane 144).** In een blok krijgt de quantity met de hoogste `floor_log2( refs ) * refs / leven`
  het laagste vrije register, en een bestemming deelt het register van een operand die daar sterft. In `i = rand() % 8; a = t[i].x;
  b = t[i].z;` beslist dat of de rest of het product `i * 30` in `$v0` komt; retail's vorm vraagt één referentie meer naar het
  product (cdstg046 `Map_ActorRoute`, open). Tel de referenties in `cc1 -df` voordat je varianten probeert.
- **De levensduur van verplaatsbare waarden (lane 144).** Of de luspass een constante uit de lus haalt, hangt ook af van hoe lang
  de eerder verplaatste waarden leven: in cdstg106 `Map_StepQuadRow` blijft het masker van `addPrim` in de lus zodra die 20 tot 26
  instructies langer leven. Alleen dode code gaf dat tot nu toe (open).
- **Bekende spellingen (lane 146): referenties die een latere pass weghaalt, tellen mee.** Flow telt de referenties voor
  global-alloc vóór combine. Een geneste aanroep als twee statements (`value = Btl_Vary( x, 10, 0 ); value = Btl_Vary( value,
  pct, n );` in plaats van `value = Btl_Vary( Btl_Vary( x, 10, 0 ), pct, n );`) geeft dezelfde code, maar `value` krijgt per arm
  twee referenties meer: zo sloot `Btl_CalcDamage` (drie registers gewisseld; US exact, EU alleen het adres van
  `forceLevelPcts` anders). Kandidaat voor elke registermuur waar een variabele net te weinig referenties heeft.
- **Bekende spellingen (lane 146): tabel, tweeling, helper.**
  - Rekent retail `base + j * size + k` per veld vanaf één tabelbasis, dan is de tabel een platte `s16`-array met benoemde
    kolommen (`meterBars[j * BAR_SIZE + BAR_R]`, `Sys_InitMeter`), zoals `charStarts` in lane 142.
  - De kopie van een functie in een mapprogramma kan de spelling geven: `Game_TestFlag` sloot met de vorm van cdstg049's
    `Map_TestFlag` (`flag = gameFlags[i / 32] & ( 1 << ( i % 32 ) ); return flag ? -1 : 0;`), US en EU exact.
  - **Geen match:** een inline helper die in de ene functie altijd 1 geeft (`Fld_EffectPGlove`, parameter `blinks` 0) is de
    constante vlag in een andere vorm, ook al zijn US en EU exact. Besluit W vraagt een taak die de functie zelf nodig heeft.
  - Een `switch` met alleen gelijkheidstests in retail (geen `slti`-boom) heeft een unsigned index (opening's `main`).
  - Een local die eerst een deeluitdrukking houdt (`l = r >> 4; i = l % 32;`), verklaart dat retail die in het register van de
    latere lusteller zet.
- **Global-alloc: een pseudo met een constante waarde (lane 146, gemeten).** Het adres van een tabel dat de luspass uit de lus
  haalt, telt zijn levensduur dubbel; tegenover een teller van dezelfde lus verliest het daardoor nipt (opening's `main`: 16
  referenties over 142 tegen 11 over 72). Alleen een lusniveau dieper of twee referenties meer draait dat om (open).
- **Opgelost (lane 91, 2026-12-14):** `unk_0_0`/`unk_0_4` zijn `u8`-bitfields (EU leest ze met `lbu`; US-bytes gelijk);
  97C70 `func_800A9FBC` matched (US en EU exact). 97C70 is af.
- **Unitgrenzen, niet verlegd:**
  - het menublok van het oude btl_uppereffect is sinds lane 139 `menu_screen`, vanaf 0x800A6510 (`Menu_GetScreenImage`);
  - `btl_draw | btl_camera`;
  - `Fld_ResetMapProgram` (was `func_8002FAA8`) staat sinds lane 135 met de andere functies van de mapprogramma's in
    fld_program.
- **Overlays:** de `.data` van CDSTG is nog niet aan
  units toegewezen.

### Rule-wijzigingen ten opzichte van de catalogus

- **Aangescherpt:** geen.
- **Versoepeld (besluit van de gebruiker, 2026-11-28): R17, `volatile` uit overgebleven bron.** Een `volatile`
  buiten hardwareregisters en interruptdata mag alleen als overgebleven bron (een SDK-sample, een andere
  originele bron) precies die declaratie heeft. De notitie noemt die bron met pad en regel:
  `// volatile: ... (psyq/addons/cd/MOVIE/TUTO0.C:439)`. De checker laat een `volatile` local alleen door met
  een `volatile:`-notitie die een `<bestand>.c:<regel>` of `<bestand>.h:<regel>` noemt. Eerste geval: opening
  `strSync` (was `func_801458D4`; de naam uit de moviesample). Niet bedoeld voor `volatile` die alleen uit de bytes is
  afgeleid (`frameStep` (was `D_800D300C`), `vsyncMode` (was `D_800D3024`)): die volgen hun eigen besluit.
- **Verder versoepeld:** alleen besluit I (R2 voor `layerGlowCounts` (was `D_8012D790`) in twee units, met notitie). R2 blijft verder streng, ook al schreef veel C uit de jaren negentig `extern`s in de `.c`. Er
  is geen overgebleven bron die laat zien dat Media.Vision dat deed, en door de gp-relatieve adressering kost
  een verkeerde `extern` hier echt bytes.
- **Projectspecifiek (verduidelijking, geen nieuwe rule):**
  - PsyQ-bibliotheekcode telt apart, niet als spelcode (§2);
  - GTE-macro's gelden als toegestane originele asm-helpers onder R18.

## 3. De rules in het kort, toegespitst op PS1/GCC

**[match], blokkeert de match:**

| rule | kern | let op bij Wild Arms |
|---|---|---|
| R1 | elk type één keer, in een gedeelde header | PsyQ-typen (`DRAWENV`, `SVECTOR`, `MATRIX`) uit de echte SDK-headers halen, nooit nabouwen (R6) |
| R2 | elke global één `extern` in een header, één definitie in de eigenaar-unit | het type en de grootte van de `extern` bepalen gp- versus `lui/addiu`-adressering. Een fout type laat een andere functie mismatchen. Een adres binnen een struct is een member, geen aparte global |
| R4 | getypte members, geen `*(s16 *)((u8 *)p + 0x1C)` | geldt ook voor de scratchpad (`0x1F800000`): een getypte struct via één macro. Byte-aritmetiek alleen in echte parsers (bestandsformaten voor `.IXA`/`.BIN`) |
| R13 | vtables uit bewijs | n.v.t. (C) |
| R17 | geen nepcode (dummy-locals, `volatile`-truc, lege blokken, padding, `do {} while (0)` in een body) | `volatile` mag alleen op hardwareregisters (`0x1F801xxx`), op data die met interrupts gedeeld wordt, met een `// volatile: <bewijs>`-notitie, en waar overgebleven bron hem heeft (notitie met `<bestand>.c:<regel>`, §2 "Rule-wijzigingen") |
| R18 | assembly is geen bron | `INCLUDE_ASM` is niet matched. GTE-macro's zijn toegestaan (zie hierboven) |

**[checked]/[evidence], met per-functiecheck en byte gate:**

- **R5, R9-R11: enums en constanten.** Itemnummers, statusflags en GPU-codes krijgen een naam. Hex gebruik je
  voor masks, kleuren en `tpage`/`clut`, decimaal voor aantallen.
- **R16, R31: herstel de PsyQ-macro's.** Een opengeschreven primitive-opbouw (`p->code = 0x2C`, tag en
  OT-pointer met de hand) is bijna altijd een vergeten `setPolyFT4`, `setRGB0`, `setXY4`, `addPrim`,
  `getTPage` of `getClut`. Zet de macro terug op *elke* plek. Dat is ook de meest voorkomende fakematch-bron
  op de PS1.
- **R25: overal een prototype.** Zonder prototype promoveert GCC `char`/`short`-argumenten en verandert de
  call site.
- **R26: `void *` alleen aan de rand.** Callbacks (`DrawSyncCallback`, `VSyncCallback`, `CdReadCallback`)
  krijgen een getypte local.
- **R30: één local, één betekenis.** GCC hergebruikt registers. Splits samengevoegde decompilervariabelen.
- **R15, R34: binaryvolgorde en functiegrenzen.** Niet splitsen en niet samenvoegen. Lange battle- of
  scriptfuncties met grote `switch`es zijn origineel.
- **R36: bugs blijven staan.** Je labelt ze (`// BUG:`), alleen nadat de correcte versie geprobeerd is en niet
  matcht.

**[free]:** naamstijl (R8, R28, R29), struct-layout met commentaar en `unk_XX` voor onbekende offsets (R27),
headervorm (R3), banners (R32, R33) en opmaak in aparte commits (R23).

**Sectie F, de typische PS1-fakematches en wat ze meestal verbergen:**

| fakematch | wat er meestal achter zit |
|---|---|
| een `temp` om de laadvolgorde te sturen | een PsyQ-macro, of een fout type `s16`/`u16` |
| `register`-trucs | de declaratievolgorde |
| `x & 0xFFFF` of casts naar hetzelfde type | het veld is `u16` |
| `if (x) {}` | een `do/while`-lusvorm van GCC 2.7 |

Echt, en dus gewoon schrijven: `*dst++ = *src++`, `while (--n)`, `goto` naar één cleanup-label en lange
`switch`es.

## 4. De bestaande recomp: wat hij wel en niet geeft

Repo: `alexbeavs-ps1-ports/wild-arms-recomp`, commit `816cc58` (2026-11-16), v0.1.3, gebouwd op psxrecomp. Een
read-only kopie staat in `/tmp/wa-recomp-src/repo`. De repo is een *owned-input kit*: ze bevat geen
handgeschreven spelcode. psxrecomp vertaalt de MIPS-code machinaal naar C op de machine van de gebruiker.

**Bruikbaar als inspiratie en context:**

- **Identiteit:** de track-MD5 en de SHA-256 van de boot-EXE kloppen met onze dump. Hun `game.toml` en
  `disc_probe.json` bevestigen het laadadres, de entry, `text_size` en de stack.
- **`seeds/ghidra_funcs.txt`:** 313 JAL-doelen plus de entry, als eerste functiegrenzen voor splat. **Let op:**
  ze gelden alleen voor `SCUS_946.08`, niet voor `WILDARMS.EXE`, `OPENING.EXE` of de overlays.
- **Runtime-ontdekking:** een draaiende recomp-build (diagnosemodus, `overlay_cache`) kan zichtbaar maken welke
  functie-entries, indirecte calls (jump- en functiepointertabellen) en overlay-laadadressen er tijdens het
  spelen echt gebruikt worden. Dat is goede invoer voor de splat-config en de segmentgrenzen.
- **Gedragstest:** hun replay-routes laten zien wat het spel doet. Dat helpt bij het kiezen van namen
  (bewijs voor R7: "deze functie draait bij het openen van het itemmenu").

**Niet bruikbaar, of verboden:**

- **Gegenereerde C nooit als bron overnemen.** Het is een registerniveau-vertaling: alles is
  offset-aritmetiek, er zijn geen typen en de namen zijn placeholders. Dat schendt R4, R17 en R7 en zakt
  volledig voor de lezerstest. Je mag het lezen om gedrag te begrijpen, net als disassembly.
- **`symbols.toml` en `psx_symbols.h`** bevatten één entry (`BootEntry`, status `guessed`). Dat is een
  verzonnen naam, geen bewijs (R7).
- **Gegenereerde code en uitgepakte gamedata** zijn afgeleid van het spel. Ze gaan nooit de repo in.
- **Hun licentie** geldt alleen voor de kitbestanden. Kopieer er niets uit zonder hun `LICENSE` te volgen.

## 5. Bestanden en wat niet gecommit wordt

- **Repo:** `github.com/basvroegop/wildarms-decomp` (remote `origin`, sinds 2026-12-07). De orchestrator pusht `main` na
  elke merge. Gebruikers leveren zelf hun schijf (`tools/extract`, gecontroleerd met `config/extracted.sha1`) en de
  PsyQ-headers (`tools/psyq-headers`) aan; zie `README.md`. Een BIOS is niet nodig.
- `playstationdisc.chd`, `disc/` (BIN/CUE) en `extracted/` (EXE's, `SYS`-overlays, `filelist.txt`) zijn
  auteursrechtelijk beschermd materiaal en worden **nooit gecommit**.
- Gegenereerd materiaal (`asm/`, `build/`, voortgangsrapporten) wordt opnieuw gegenereerd, nooit met de hand
  bewerkt (R24).

## 6. Open punten, in volgorde

Klaar (2026-11-24):
- **Compiler:** GCC 2.7.2 met `-G8` (§2).
- **Hoofdprogramma:** de splat-config en de byte gate voor `WILDARMS.EXE`. De gate is OK, ook met twee C-functies.

Open:
1. ~~Tooling in C~~: klaar (`make diff`, `make rules`, `make progress`).
2. ~~PsyQ-libs~~: klaar (PsyQ 3.7, 238 objecten afgesplitst, 507 functies ORIGINAL-ASM). Open: lib-bss.
3. ~~Unitgrenzen~~: klaar (89 units: 91 na lane 140, de laatste splitsing, en twee paren weer samengevoegd in lane 142); per grens het bewijs in
   `reports/units.md` §3 en §11.
   - **Open:** 10 grensposities met lage zekerheid.
   - **`menu_party` gesplitst (2026-12-03)** op de aparte literalkopieën: `menu_party` | `menu_skill` (0x8005AFAC,
     sinds lane 140 `menu_item`; zekerheid medium; ook 0x8005B028 kan) | `menu_status` (0x8005EE40). **Besloten (gebruiker, 2026-12-12):**
     `menu_skill` | `menu_equip` op 0x8005D5F8. De bytes laten ook 0x8005DE0C toe; gekozen omdat window 4 (slot) window
     5 (`Menu_EquipListWinDraw` (was `func_8005E17C`)) opent en het slot doorgeeft. Bewijs: `reports/units.md` §10.
   - **`D_800C8928`** hoort bij `menu_main` (13e record van `D_800C8868`). Het staat als asm in subsegment
     `menu_main_tail` (nog 4 bytes; de 12 bytes erna, `partyMenuOffsets` (was `D_800C892C`), horen sinds ronde 12 bij
     menu_party).
   - **Rodata zonder eigenaar:** de gedeelde blokken (§2).
4. ~~`SCUS_946.08` en `OPENING.EXE`~~: klaar (2026-11-27). Ze zijn de modules `boot` en `opening`, met elk een eigen
   config, symbolen, `config/original_asm.<m>.txt`, `src/<m>/` en een eigen byte gate.
   - **Libs:** dezelfde PsyQ 3.7-build als main (alle drie hebben dezelfde headerwoorden met versiebyte 0x37), plus
     LIBSN `SNMAIN` (de crt0 van boot), LIBETC `PAD`, LIBAPI `A22`, de streaming-objecten van libcd, LIBPRESS en
     `CMB_00`.
   - **Gedeelde code:** het grootste deel van hun spelcode is functie voor functie code uit main, met dezelfde
     instructies; alleen de relocaties verschillen. 68 van die functies zijn in main al C en kunnen direct
     overgezet worden. Zie het modulerapport in de commit.
   - **Overlays (2026-11-27):** `UT0.OVR` is de module `ut0` (geladen op 0x801B0000). De battle-overlays uit de
     archieven `BIN/CDEF.BIN` en `BIN/CDGD.BIN` zijn de modules `cdef00`–`cdef12` en `cdgd00`–`cdgd20`. Hun blobs
     worden bij het bouwen uit `extracted/` gesneden en nooit gecommit. In totaal zijn er 38 byte gates.
   - **`BIN/CDSTG.BIN`:** bevat 127 mapprogramma's (EXEC-images die via BIOS `Exec` op 0x8014F000 draaien). Dat
     zijn de modules `cdstg000`–`cdstg127`; entry 25 heeft geen code.
     - Elk programma eindigt met hetzelfde gemeenschappelijke bronbestand van vijf functies.
     - De crt0 is `NONE2.OBJ`.
   - **Alle overige overlaybestanden zijn data:** SY0/SY1, PC0/PC1, UT0–2.BIN, OP0, CH_* (LZSS), CDFLR, CDPL00/01
     en CDEN. Zie `reports/overlays.md`.
   - **Totaal:** 165 byte gates, en een schone rebuild duurt ongeveer 2 minuten.
   - **Open:**
     - ~~`0x8017C654` (een aanroep vanuit btl_enemycmd)~~: opgelost (lane 129), cdef06's lege `Btl_FxSheriffWhop`;
     - de `.data` van CDSTG is nog niet aan units toegewezen;
     - de gecomprimeerde resources in de databestanden zijn niet uitgepakt, dus verborgen code is daar nog niet
       uitgesloten. Oude tekst:
   **`SCUS_946.08`, `OPENING.EXE` en de overlays:** eigen configs en een eigen byte gate. De laadadressen van de
   overlays vind je via de `CdSearchFile`/`CdRead`-calls of de recomp-runtime.
5. ~~R6-uitzondering `RECT`~~: klaar. `RECT` komt nu uit `<libgpu.h>`.
6. ~~Overlappende globals in `D_80133DD8`~~: klaar (header-lane).
7. **Tussenstappen tot de data-conversie (geen [match]-blokkade, wel open):**
   - **Data van `menu_optionpage`/`menu_shop`:** omgezet naar C. Strings met asm-gebruikers staan nog als benoemde
     arrays (zie §2, aspsx 2.6x).
   - **Cast in `Menu_OptionPageWindow` (was `func_800620B0`):** `(RECT *)mapLetters` (was `D_800C8AE8`) geeft de
     lege rect-lijst door via het adres van de
     rangletters. Die lijst heeft nog geen eigen symbool. `RECT x[] = { };` geeft een leeg `.data`-object op dat
     adres, maar het symbool en de rangletters vragen dan eerst een naamkeuze.
   - **Draft van `Menu_ItemWinDraw` (was `func_8005B5F8`):** roept `func_80057A7C` nog met drie argumenten aan, terwijl het prototype er
     één heeft. Controleer dat tegen retail.
8. ~~Window-cursor als `s16[2]`~~: klaar. `Menu_MoveCursor` (was `func_80057FF0`) is matched (lane 144).
9. ~~`D_800D2554` als aggregaat~~: gedaan (2026-11-27). Het is een struct van twee s16, en de users lezen `.unk_0`.
   `D_800D2558` blijft los, omdat `Menu_DrawReload` (was `func_800AE594`) niet matcht als hij in dezelfde struct staat. Oorspronkelijke
   tekst: **`D_800D2554`** (tekstafstand) is vrijwel zeker een member van een aggregaat (`func_80061490`). Omzetten raakt
   alle gebruikers en vraagt een besluit op main-niveau. `D_80019600`/`D_80019604` zijn waarschijnlijk elementen
   20 en 21 van een tabel van 22 pointers op 0x800195B0.
10. **R30-patroon:** in `menu_shop`/`menu_optionpage` staan 7 onderbouwde `RULE-EXCEPTION: R30`, en in `btl_ai`,
    `btl_auto_rudy` en `btl_auto_jack` samen nog 8. Retail houdt twee betekenissen in één pseudo, en een tweede local
    verplaatst een register. Waarschijnlijk hergebruikte het team generieke locals (`n`, `i`, `id`). Elke uitzondering
    blijft bewijs uit de bytes nodig hebben.
11. ~~`btl_partywin` meerdere bronbestanden~~: gesplitst (2026-12-03): `btl_partywin` | `btl_memberwin` (0x80093DA8);
    `btl_forcewin` begint op 0x8009648C (`btlForceWinHandlers` (was `D_800CA518`) noemt `Btl_ForceWinOpen` (was
    `func_8009648C`) als open-handler).
12. **Tabel `D_800C8FD0`** (battle-state-handlers) (nu `btlStateHandlers`) staat in de `.data` van `btl_anim`, maar
    noemt alleen functies van `btl_state` (sinds lane 137 ook `Btl_StateStart`, was `func_80073150`). Waarschijnlijk hoort
    hij daar.
13. ~~Niet-additieve typewijzigingen~~: klaar (`unk_110[2]`, party als struct van 12 bytes, `unk_408`).
14. ~~Sibling binaries~~: EU en JP verzameld (2026-12-02), geen symbolen; EU is een cdk-build (Cygnus 2.7.2-970404) van dezelfde
    bron (§2, bewijsbronnen 3); `make eucheck` is de kruiscontrole. Open: demoschijven.

## 7. De port (sinds 2026-12-23)

De gebruiker wil een native port, eerst Linux (Steam Deck). Alles staat in `port/`; ontwerp, besluiten en stappen in
`port/README.md`. Voor port-lanes geldt:
- `src/` en `include/` blijven de matching decompilatie: de byte gate blijft 165 keer OK. Een wijziging voor de port mag
  daar alleen onder `#ifdef PORT` met een `// PORT:`-reden, en alleen als het in `port/` niet kan.
- De code in `port/` is gewone moderne C (geen R-regels, wel leesbaar, met een korte uitleg per bestand).
- Alles draait via `port/pk` (met geheugenlimiet) en met een `timeout`; nooit een programma buiten de container starten.
- Geen speldata, schermbeelden, SDK-tekst of BIOS in de repo. Code uit de recomp (`wildarms-recomp`) of een emulator niet overnemen.
