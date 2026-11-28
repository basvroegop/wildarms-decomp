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
  | 2.8.1 | 1/7 | de wrappers en het 8-byte-frame van `func_8002F328` |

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
- **`$gp`-model [geverifieerd 2026-11-25]:** maspsx kiest `$gp` zelf, net als aspsx: alleen voor de `.sdata`,
  `.sbss` en kleine commons van het eigen bestand. GNU as draait daarom met **`-G0`**, en maspsx met
  `--use-comm-section` (de standaard van ccpsx). Gevolgen voor de bron:
  - **Gp-relatief:** een global die een unit via `$gp` aanspreekt, wordt in die unit gedefinieerd. Een kleine
    global zonder initialisatie krijgt een tentatieve definitie (`s16 D_x;`, de linker maakt er een common van).
  - **Absoluut:** een unit die dezelfde global absoluut aanspreekt, ziet alleen de `extern` in de header.
  - **Verboden:** `extern T x[]` of `x[0]` om een absolute toegang te forceren. Dat is een verkeerd type (R6) en
    geen bron.

  (Eerder stond as op `-G8`. Daardoor ging elke kleine `extern` via `$gp`, en dat is fout.)
- **aspsx 2.6x [geverifieerd 2026-11-25]:** maspsx draait met `--aspsx-version=2.60`; 2.60–2.69 gedragen zich in
  maspsx gelijk. Kenmerk: `$gp`+offset (`sym+4`) mag voor de eigen geïnitialiseerde `.sdata`, maar **nooit voor
  commons**. Retail laat dat 16 keer zien in 11 functies.
  - **Gevolg:** geïnitialiseerde data moet een echte definitie met beginwaarde zijn (`RECT D_x = { ... };`) in de
    eigenaar-unit, met de dot-vorm-subsegment. Een tentatieve definitie maakt er een common van en breekt de
    offsets.
  - **Strings met asm-gebruikers:** strings waarvan de eerste gebruiker nog asm is, staan tijdelijk als
    benoemde array (`char D_x[] = "%4d";`). Zodra die gebruiker C is, worden het weer literals.
- **maspsx-patch [2026-11-26]:** `docker/maspsx-indexed-gp.patch`. Een geïndexeerde toegang `sym($reg)` heeft al
  een basisregister en is dus nooit gp-relatief. Ongepatcht voegde maspsx bij zo'n toegang naar eigen `.sdata` een
  load-delay-nop toe die retail niet heeft (`func_80031338`). Na de patch matchen alle bestaande functies nog.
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
  `11D28_rodata_pad`), zijn verwijderd. Met die wijziging geeft de byte gate OK en matchen alle 1208 C-functies. Een
  unit-`.sdata` van bijvoorbeeld 0xD bytes in C heeft dus geen pad meer nodig.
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
  - **Gedeeld:** 123A8, 1E30C, 51BE4, 53710 en 53D38.
  - **Namen:** de placeholdernamen van main gelden in alle programma's. `symbols.boot.txt` en
    `symbols.opening.txt` geven ze hun adres per programma.
  - **Matched:** een functie in een gedeeld bestand telt als matched in elk programma dat het bestand linkt.
- **Tooling [geverifieerd]:** splat 0.50.1 (`config/main.yaml`), met alle tools in het image `wildarms-tools`
  (`docker/Dockerfile`, aanroepen via `tools/dk`). De spelcode staat in **40 units** (na de split van 2026-11-27) (`src/main/<file-offset>.c`,
  placeholdernamen). Bewijs, zekerheid en open grenzen staan in `reports/units.md`.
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
| units | `prefix_topic.c` | `btl_damage.c`, `menu_item.c` |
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
3. **Sibling binaries [aanname: nog niet verzameld]:**
   - de Japanse release (SCPS-10028);
   - de Europese release;
   - demoschijven met Wild Arms-builds.

   Een build met andere optimalisatie of symbolen kan namen en typen leveren. Verschillen tussen regio's
   wijzen data-units aan.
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
| permuter | `/opt/permuter` in het image. Alleen voor een gediagnosticeerde register- of schedulingmuur (skill `permute`). Een resultaat is een aanwijzing, geen bron (R17) |

De Makefile draait met `pipefail`: een fout van cc1 in de pijp `cpp | cc1 | maspsx | as` laat de build falen.
Vóór 2026-11-25 ging zo'n fout ongemerkt verloren. Met `.DELETE_ON_ERROR` (2026-11-26) blijft na een mislukte
compile ook geen half object achter dat bij de volgende `make` up-to-date lijkt.

Alleen de succesregel van de byte gate telt. Een functie is pas matched als de gate OK is *en* de rules haalt.

### Checkerconventies

- **R36-markering:** een local die nergens gebruikt wordt, telt niet als nepcode (R17) als op zijn regel, of op de
  commentaarregel er direct boven, `R36` of `BUG` staat. Dat label vraagt het bewijs uit R36.
- **R13:** niet geïmplementeerd. Het project is C, dus de rule is niet van toepassing.
- **Bekende gaten** (de reviewer let erop):
  - R4 vangt niet `((u8 *)p)[N]` en niet `(s32)p + N`;
  - R17 vangt geen locals die geschreven maar nooit gelezen worden;
  - `volatile` in `#define`-bodies wordt niet gecontroleerd;
  - `#if`-takken worden zonder preprocessor gelezen.
- **Fantoomframe van 8 bytes:** GCC 2.7.2 reserveert een stackslot voor elke pseudo die de combine-pass
  dood achterlaat (bijvoorbeeld de gekopieerde instaptest van een `for`-lus). Een frame van 8 bytes zonder
  stacktoegang komt dus uit echte C, vaak uit leestoegang via de juiste struct (`D_80133DD8.unk_8[...]`), en
  nooit uit een dummy-local.
- **`volatile` op `D_800D300C` (besluit orchestrator, 2026-11-25):** geaccepteerd als origineel. Retail laadt de
  global twee keer in één argumentenlijst (`func_80058A98`) zonder store ertussen. GCC 2.7.2 voegt twee gewone
  loads samen, en er is geen alternatieve bron gevonden. Kan de gebruiker terugdraaien naar `MATCH-PENDING`.
- **Impliciete `int` (K&R):** functies zonder `return` waarvan retail `$v0` bij de exit levend houdt, waren
  waarschijnlijk definities zonder returntype. Die schrijf je als `s32` met een R36-label: "valt van het eind
  af, zoals retail".
  - **Waar het bekend is:** de state-handlers van `62670`.
  - **Waar de bron nog open is:** `func_8005DA60` en `func_8005C130` (48D0C) sluiten alleen met een niet-void
    returntype. Bij C130 moet het een callee zijn (`func_8005C054`, `func_80045954` of `func_80057DEC`), maar
    welke is onbewezen.
- **Ongebruikt stackobject van 8 bytes:** `func_8005FE24`, `func_800602F8` en `func_8005DA60` (alle drie in 48D0C)
  matchen alleen met een ongebruikte `RECT` (8 bytes). Ze zijn `MATCH-PENDING`. Mogelijke echte oorzaak: een
  `RECT`-local die alleen in een debugbuild gebruikt werd. Dat is genuine volgens R17, maar onbewezen.
  **Besluit van de gebruiker (2026-11-25): strikt.** Ze blijven `MATCH-PENDING`. Zie "Uitgestelde besluiten".
- **Lege functies** die splat als `void f(void) {}` schrijft, tellen mee als matched. Hun prototype (de
  parameters) is nog niet bewezen.

### Campagne-afspraken

- **Maximaal twee lanes tegelijk** (besluit van de gebruiker, 2026-11-26). Zo blijft de campagne binnen de
  gebruikslimiet van 5 uur, en valt er minder werk halverwege weg. Lanes die alleen draaien (headers, structuur)
  tellen als één.
- **Workers committen vaak.** Een worker die stopt op de limiet, kan niet hervat worden. Een nieuwe worker gaat
  verder vanaf de commits in de slot.

### Besluiten over de uitgestelde lijst (gebruiker, 2026-11-27)

De gebruiker volgt het advies van de orchestrator. Uitvoering in een aparte lane.
- **A. Ontbrekende prototypes en impliciete `int`: geaccepteerd.**
  - **Om welke gevallen het gaat:** de ariteit van `func_8007D660`, `func_80071AAC` en `func_8003B270`; de
    returntypen van `func_80070600`, `func_8006C6A0`, `func_800AB91C` en `func_8009D8D8`; welke callee bij
    `func_8005C130` een waarde teruggeeft; het returntype van de callback `UnkActFn_8008E25C`; het type van de
    handlertabel `D_800CA690`/`D_800CA6C4`; `flags` in `func_80056510`.
  - **Hoe:** een aanroep zonder prototype in scope, of een definitie met impliciete `int`, precies zoals de bytes
    laten zien. Elke plek krijgt `// RULE-EXCEPTION: R25, <bewijs uit de bytes>`.
  - **Voorwaarde:** het patroon moet voor die functie bewezen zijn. Een gok wordt het niet.
- **B, uitkomst van de pass (2026-11-27):** met expressievormen sluit geen enkele functie. Het bewijs wijst op
  gedeclareerde maar ongebruikte locals in het origineel:
  - **Plaats:** in `func_80083C74` ligt de ongelezen 0x40 *onder* een echte geïnitialiseerde local. GCC 2.7 zet
    temporaries, frames van inline helpers en dode pseudo's altijd *na* de gedeclareerde locals. Op die plek kan het
    dus alleen een gedeclareerd aggregaat zijn.
  - **Grootte:** 0x40 is precies een `UnkMove_8006C250`, de eerste local van de tweeling `func_8008225C`.
  - **Tweelingen:** de RECT-gevallen hebben een tweeling met een echte `RECT` op dezelfde plek (`func_80064958`).
  - **Gedrag van GCC 2.7 (gemeten):** een ongebruikt aggregaat houdt zijn stackslot. Dat geldt ook in een dood
    blok, na een `return`, en in een inline helper.

  Over het accepteren van zo'n restant-local (R17 "genuine", met een R36-label) moet de gebruiker beslissen.
- **B, extra bewijs uit de overlays (2026-11-28):** tien overlays (cdef08, cdgd00/05/07/09/10/15/17/19/20)
  bevatten dezelfde handler die een spawn op een willekeurige plek rond entry 0 doet. Die heeft telkens 0x40
  ongebruikte bytes, precies de grootte van één `UnkEffectEntry_80087A74`. Negen daarvan zijn verder byte-exact, en
  in cdgd20 ligt de 0x40 direct onder een VECTOR die wel gebruikt wordt. Nog 48 handlers hebben dezelfde layout.
- **B. Ongebruikte stackruimte: niet met dummies.** Eerst een gerichte pass met expressievormen waarbij GCC zelf
  ruimte maakt (zie het bewijs bij `func_8002DCFC`). Wat dan overblijft, blijft open of `MATCH-PENDING`.
- **Uitgevoerd (2026-11-27):** A, C en de muisfuncties.
  - **C bleek grotendeels overbodig.** GCC 2.7 voegt twee vergelijkingen van velden van hetzelfde object samen tot
    één gemaskeerde woordvergelijking. Gewone veldvergelijkingen matchen dus, en er was geen union nodig. Omgekeerd
    bewijst zo'n samengevoegde vergelijking dat de velden in één object liggen (bijvoorbeeld `D_8011FB08`).
  - **Nog open uit A:**
    - `func_8005C130`: welke callee iets teruggeeft, is niet bewezen;
    - `func_80056510`: een K&R-definitie botst met het `s16`-prototype in `main.h`;
    - zeven grote callers van `func_8007D660`: nog niet geschreven.
  - **Nog open uit C:** `func_8002A0EC`. Alleen de cast-pun houdt de positie op de stack.
- **C. Twee kijken op hetzelfde geheugen: als `union`.** Retail gebruikt beide kijken, dus een union is de eerlijke
  C-vorm, en die haalt R4. Een cast-pun doet dat niet.
- **D. Layoutkeuzes zonder byte-effect: laten staan**, met een `guess:`-commentaar. `D_8012D790` (array of pointer)
  blijft open tot er meer bewijs is.
- **E. Losse gevallen:**
  - **Muisfuncties:** zelf declareren, met de signature uit de code van `MOUSE.OBJ` en `// RULE-EXCEPTION: R6`
    (het object komt uit de 3.0-set en heeft geen SDK-header).
  - **Libsnd-namen uit de linkvolgorde:** houden, met hun markering.
  - **Open blijven:** `volatile` op `D_800D3024`, de no-op-store in `func_80063B00`, de `u8`-helper in
    `func_800989F0`, de gemeenschappelijke staart van 10770, en het leadblok.

### Uitgestelde besluiten

**Besluit van de gebruiker (2026-11-25):** keuzes die op zwak of onbewezen bewijs rusten, houden we strikt.
Bewaar ze tot het gros van de code gedaan is; dan is er misschien meer bewijs. Workers en orchestrator beslissen
zulke gevallen niet zelf. Ze laten de functie `MATCH-PENDING` of open, en zetten het geval in deze lijst.

| geval | functies | wat er beslist moet worden |
|---|---|---|
| Ongebruikte `RECT` (frame van 8 bytes) | 48D0C: `func_8005FE24`, `func_800602F8` (en de draft `func_8005DA60`); 53710: `func_80065010`; 41554: `func_80054AA8` (draft) | debug-restant (R17-genuine), kopieerrestant of nog onbekende bron. Nieuw bewijs: de tweeling `func_80064958` heeft een echte `RECT` op dezelfde stackplek. |
| Fantoomframe van 16 bytes | 41554: `func_8005529C` | geen spelling gevonden die het geeft |
| `flags` als `short` of `int` | 41554: `func_80056510` | de callers sign-extenden naar short, de body niet opnieuw; dat kan een definitie zijn die het prototype van de callers niet zag |
| `D_8010E158`/`D_8010E14C` als members van `D_8010DFB8` (+0x1A0/+0x194) | 53710: `func_800653E0`; 74684: `func_80086880` | de grootte van het blok is open. Nieuw bewijs: `func_800A73A0` kopieert één gebied van 0x200 bytes naar `D_8010DFB8`, en dat reikt voorbij +0x1A0. |
| Struct of `s16[2]` voor `D_800D2554`, en waar het aggregaat begint | alle users (beide vormen geven overal dezelfde bytes) | layout |
| `D_8012D790`: array of pointer | 13CAC indexeert hem als array van woorden; 55710/6491C laden hem en schrijven via hem als pointer | één declaratie kan niet beide |
| Type van `D_800F7F28`, en het 3e argument van `func_8006751C` | 6491C-callers | onbekend |
| `id` via een inline helper die `u8` teruggeeft | 858BC: `func_800989F0` (retail heeft een extra `andi 0xFF` vóór beide tests; alleen die helper is exact, en er is geen bewijs voor) | helper of andere bron |
| Type van handlertabel `D_800CA690`/`D_800CA6C4` | 8CCB8: `func_8009DC80`, `func_8009EB60` (roepen de handlers aan met 2 argumenten, de dispatchers met 5 of 6) | tabeltype zonder prototype, of een cast |
| Returntype van callback `UnkActFn_8008E25C` | 8CCB8: `func_800A32A4`, `A33B0`, `A3170` zijn niet-void in retail; 7762C geeft ze door als dit (void) type | void of int |
| Returntype van `func_80070600` (5BA18) | 33EE8: `func_80049AC4`, `48604`, `48B7C`, `49A0C`, `49A68`, `49984` (alleen exact als `s32`, wat op een impliciete `int`-definitie wijst; getest: alle C-functies blijven dan exact) | impliciete `int` of niet |
| Ariteit van `func_80071AAC` | 6C9EC: `func_80081E2C`, `func_80080F94`; 33EE8: `func_8004A964`; 6824C: `func_8007B400`, `func_8007B4A8`, `func_8007BA54`, `func_8007B8E4`, `func_8007C188` | 9 callers geven 1 argument mee, 62670 geeft er 2. Met een prototype van één parameter blijven 5BA18 en 62670 exact. |
| `func_8006C6A0` als `int` gezien | 6824C: `func_80079E64`, `func_80079FF8`, `func_8007B744` | retail slaat het resultaat op zonder sign-extensie (zelfde patroon als `func_800AB91C`) |
| Aanroep van `func_800AB91C`/`func_8009D8D8` zonder prototype (resultaat niet gemaskeerd of gesign-extend) | 6C9EC: `func_8007E340` (`func_8009D8D8`); 8CCB8: `func_8009D99C`; 858BC: `func_800987B8` (alleen exact als `func_800AB91C`, in 97C70 gedefinieerd als `s16`, ongedeclareerd wordt aangeroepen; retail sign-extendt het resultaat niet) | een ontbrekend prototype in het origineel (R25-uitzondering), net als bij `func_8007D660` |
| Ariteit van `func_8003B270` | 281D4: `func_8003B270` (de gematchte `func_8003B330` geeft 1 argument mee, de definitie en twee andere callers 3) | hetzelfde patroon als bij `func_8007D660` |
| Leadblok 0x80011420 als parameterblok | 1EEF4: `func_8002FD50`, `func_8002FC1C` lezen en schrijven woorden op +0x10/+0x14/+0x24/+0x28/+0x30/+0x60/+0x68 | gedeeld met het programma dat `Exec` start? (hoort bij de eigenaarsvraag van het leadblok) |
| `D_8011FB10` als woord of als twee halfwords | 1EEF4: `func_80031188`; 281D4: `func_8003C3A4` | één struct of een union |
| Twee halfwords als één woord vergeleken | 5BA18: `func_800706E0` (`unit->unk_0`/`unk_2` tegen 0x40001) | union of cast-pun |
| Twee kleurbytes als één woord getest | 1EEF4: `func_80034330` (`anim+0x1C` tegen 0x80800000) | union of losse bytes |
| Type van de stackstruct van `main()` | 1EEF4: `func_80038D70` (geeft hem alleen door) | onbekend |
| Layout van het gat in `unkGame_t` | `unk_B0[0x34]` plus drie records van 0x30 bytes op `unk_E4` | +0xE4 is gekozen omdat drie records dan precies op `unk_174` eindigen; dat is het zachtste stuk van de layout |
| Ariteit van `func_8007D660` | 33EE8: `func_80047B88`; 712B4: `8225C`, `833C8`, `83874`, `83C74`, `846F4`, `84A88`; 74684: `85EA8`, `86328`, `871B4`, `87520`, `876C4` | 712B4/74684 geven 7 argumenten mee, 62670/7EDCC 6, en de callee leest alleen arg 4 en 5. Waarschijnlijk ontbrak in het origineel een prototype (R25-uitzondering), maar dat is onbewezen. |
| `CVECTOR`/`DVECTOR` als woord gebruikt (`*(u_long *)&`) | 7762C: `func_800887AC`, `func_800889E8` (een vergelijking met masker 0xFFFFFF); 13CAC: `func_8002A0EC` (kopie van een DVECTOR als `lw`/`sw`, terwijl een gewone toewijzing `lwl`/`lwr` geeft). Alle drie zijn exacte drafts, geparkeerd. | een cast-pun in het origineel (R4), of een union/macro |
| Ongebruikte stackgebieden (**nieuw bewijs, 2026-11-27:** `func_8002DCFC` krijgt een frame van 0x178 bytes dat niets leest, uit gewone C zonder dummies. GCC maakt zulke ruimte zelf aan voor tijdelijke waarden in bepaalde expressies, onder meer bij het testen van de waarde van een toewijzing. Herbekijk deze gevallen met die vormen.) | 0x40 bytes: `func_800A2C5C` (8CCB8, ruimte voor een `UnkEffectEntry`); 0x20 bytes: `func_80047E08` (33EE8), `func_8007790C` (6824C, een MATRIX); 16 bytes (een `VECTOR`): `func_8007B744` (6824C); 0x68 bytes: `func_80024F48` (13CAC); 8 bytes: `func_80089688` (7762C), `func_8002F42C`; 0x14 bytes: `func_80089A50` (7762C); waarschijnlijk ook `func_8008C438` (7762C) (13CAC; de permuter sluit hem alleen met een `volatile`-pad, en dat is een fakematch); 0x440 bytes: `func_8008457C`, `func_80087484`; 0x40 bytes: `func_80083078`; 0x20 bytes (de grootte van een `VagAtr`): `func_80063C94` | wat er in het origineel stond |
| No-op-store (load en store van dezelfde waarde) | 51BE4: `func_80063B00` (`lhu`/`sh`); 33EE8: `func_8004F9D8` (`lw`/`sw` van `D_8012D108.unk_5C` in de neergaande tak, terwijl de opgaande tak `end + 59` schrijft). Beide `MATCH-PENDING` (R17-zelftoewijzing). Twee gevallen van hetzelfde patroon wijzen op een gemeenschappelijke vorm (een macro?). | een macro, een volatile of een hardwareveld, of een andere bron |
| Welke callee een waarde teruggeeft | 48D0C: `func_8005C130` | `func_8005C054`, `func_80045954` of `func_80057DEC` als impliciete `int` |
| Recordgrootte bij `D_800D2DF4`/`D_800D2E04`/`D_800D2E0C` | `D_800D2E12` (= `D_800D2E0C`+6, als byte gebruikt), `D_800D2DFA`; **nieuw bewijs (2026-11-27):** `func_8008225C` (712B4) en `func_800871B4` (74684) zijn exact met `D_800D2DFA` als losse `s16` | records van 6 bytes met losse +6-globals (nu gesteund), of 8 bytes met een member op +6 |
| `volatile` op `D_800D3024` | 11D28: `func_8002298C` | alleen de storevolgorde wijst op volatile; geen andere aanwijzing |
| Eigen declaratie van muisfuncties (`SetMouse`, `MouseRead`, `InitMouse`, `SenseMouse`, `RangeMouse`) | 10770: `func_800213D8`, 966F8: `func_800A7FF0`, 13CAC: `func_80025504`, `func_800255C0` | `MOUSE.OBJ` komt uit de 3.0-set en heeft geen SDK-header; zelf declareren vraagt een R6-uitzondering |
| Eigenaar van het leadblok 0x80011420–0x80011498 | 13CAC: `func_8002FAA8` schrijft er tijdens het draaien in (dus minstens deels data, geen rodata) | welke unit het bezit, en of het data is |
| Gemeenschappelijke staart van 10770 | main 10770, boot 8F70, opening 3B9C eindigen met dezelfde vier functies en hetzelfde laatste `.data`-woord, maar de `.data`-tabel ervoor verschilt per programma | één bestand met `#if` per programma, of een apart gemeenschappelijk bestand |
| Namen uit alleen de linkvolgorde | libsnd `_SsSetNrpnVabAttr15/17/18/19` | namen houden of terug naar placeholders |

### Verzoeken voor subsysteemheaders (verwerkt door een header-lane)

Alle verzoeken tot en met de structuurlane van 2026-11-26 zijn verwerkt. Nog open:
- **`UnkUnit_80071C48`:** velden op `unk_120` (pas toevoegen zodra gematchte code het type laat zien).
- **Ontbrekende prototypes:** `func_80044360` (2D704), `func_80044BF4` en `func_800457C8` (33EE8).
- **281D4 `func_8003A850`:** heeft symbolen nodig voor de defs op 0x80019B34 en de spawn-records op 0x80019B80
  (geïndexeerd met `c + 1`), plus een spawntype van 0x20 bytes.
- **Uit lane 1EEF4 (2026-11-26):**
  - **`D_80133DD8.unk_408`** wijst naar `&unk_E4[party[0]]`, dus `UnkStruct_801341E0` en `UnkStruct_80133EBC` zijn
    één type. De eerste 0x28 bytes zijn `unkActorBody_t` (nu in `281D4.h`), gevolgd door s16 op 0x28/0x2A en s32
    op 0x2C.
  - **`unk_40C`** wijst naar `D_8012F9F8`. Type: s32 op 0x0/0x4; s16 op 0x8/0xC/0xE; s32 op 0x10/0x14; s16 op
    0x18/0x1A/0x1C.
  - **`unk801341E8_t`:**
    - `unk_28` is een `unkActorAnim_t`, met velden op +0x21 (u8) en +0x22/24/26/28 (s16). `unk_4E`/`unk_50`
      worden members van die anim.
    - Velden ontbreken: s16 op 0x10, 0x58, 0x5A, 0x5C, 0x76, 0xE2, 0xE8, 0xEA, 0xF0, 0xF8 en 0x148; s32 op 0x78,
      0xE4 en 0xEC.
    - `unk_80` is 8 records van 0xC bytes `{u8, u8, s16 ×5}`.
    - `unk_7C`/`unk_7E` worden als halfword én als woord gelezen: een union.
  - **`D_8012D108.unk_4C`** wordt `struct EXEC *`.
  - **`13CAC.h`:** `void func_8002FAA8( void );`.
- **Uit lane 55710 (2026-11-26):**
  - **`btl_local.h`, `UnkCtx_80071C48`** (blokkeert het grootste deel van de rest van 55710):
    - `unk_4` is de pointer naar de state-handler, en `unk_A` is `s16`;
    - op +0x7048 en +0x7084 staan getypeerde `UnkMove_8006C250`-members;
    - `s32` op +0x7024..30, +0x7038..40 en +0x7108..14;
    - het blok 0x6D68–0x6F9x, en +0x7514..20 en +0x752C;
    - de totale grootte is 0x7578 (`func_800678EC` wist zoveel).
  - **`D_80104C88`** is een `UnkStruct_80114CD0`, geen `s16`. Hij krijgt `u8 unk_2/3` en `s32 unk_24/28`, en de
    users lezen `.unk_0`.
  - **`UnkObj_800A17F0`:** members op +0x50..60, en `s32 unk_78`.
  - **`game_state.h`:**
    - `unkGame_t.unk_42C` wordt `u32`, `unk_432` wordt `u16` (`D_8013420A`);
    - `UnkStruct_801341E0.unk_26`;
    - `unk801341E8_t.u8 unk_45`.
  - **`13CAC.h`:** `func_80024C40`.
  - **`D_800D2EA0`** (`u16 *`, gedefinieerd in 11D28.c) staat tijdelijk in `55710.h`. Verhuizen naar `11D28.h`.
- **Na header-lane ronde 5 (2026-11-27):** de verzoeken uit ronde 4 zijn verwerkt. Daarnaast:
  - `UnkVec_8006C250` is vervangen door PsyQ `VECTOR`;
  - `UnkUnitDef_8009BA8C` is opgegaan in `unkCharacter_t`.

  Nog open:
  - **`UnkUnit_80071C48.unk_120`:** nog geen C-gebruiker.
  - **`u8 D_800D2CAC[2]`:** moet in 1EEF4 gedefinieerd worden (voor `func_80030058`), en `func_80080B90` in 6C9EC
    moet dan anders gespeld worden (dezelfde bytes).
  - **`UnkNumRect_8007DDBC`:** is misschien PsyQ `RECT`, maar dat is onbewezen.
- **Uit lane 33EE8, deel 3 (2026-11-28):**
  - **`game_tables.h` `unkLevel_t`:** `unk_4_0`/`unk_4_8` worden `u8`-members in plaats van bitfields van 8 bits.
    De layout blijft gelijk. Getest: maakt `func_80046CE8` exact, en alle 165 gates blijven OK.
  - **`unk801341E8_t`:** krijgt een subrecord op +0x14A (state, kind). Daarmee is `func_8004AB98` eerlijk te
    schrijven.
  - **Nog open, al eerder gevraagd:** prototypes uit 281D4 (`func_8003B330`, `func_8003B8DC`), `D_800D2D4E` als
    `s16` (1EEF4) en het prototype van `func_8002F130`.
- **Uit lane 6C9EC (2026-11-27):** verwerkt in header-lane ronde 6.
- **Na header-lane ronde 6 (2026-11-27):** nog open:
  - `func_800995D8`: prototype onbewezen. Twee callers geven `(ctx, n)` mee; ze staan nu met een
    `RULE-EXCEPTION: R25`.
  - `func_80076714` (6491C): spimdisasm noemt hem "Handwritten", maar hij heeft geen trapping-ops. `cfc2` en
    `rtpt` komen ook uit de GTE-macro's, dus het bewijs is zwak. Hij blijft open en is niet ORIGINAL-ASM.
- **Uit lane 8CCB8 (2026-11-27):**
  - **Prototypes:**
    - `6C9EC.h`: `func_80080F64`;
    - `33EE8.h`: `func_80048FF8( UnkUnit_80071C48 * )`;
    - `4F968.h`: `func_80051568`.
  - **`game_tables.h`:** `UnkEntry_8001DA30.unk_3[7]` splitsen, zodat +4 `u8 unk_4` wordt. `D_8001CC84` verhuist naar
    `game_tables.h` zodra een tweede unit hem in C leest.
  - **Unitgrenzen (niet verlegd):**
    - `func_800A6548`–`func_800A72C0` is een menu- en overlayblok, waarschijnlijk een eigen bestand;
    - de grens `8B14C | 8CCB8` op 0x8009D8D8 is twijfelachtig, omdat de accessors aan beide kanten tweelingen
      zijn.
  - **Voor alle units:** een kleine literal zoals `""` komt onder `-G8` in `.sdata` terecht.
- **Uit lane 33EE8 (2026-11-27):**
  - **`game_tables.h`, `UnkStruct_800139CC`:**
    - bytes 0–1 als u16-bitfield én als byte op +1;
    - u16 op +8/+A/+C/+E/+0x18;
    - bytes op +3, +0x1C (nu als u16 gedeclareerd: conflict), +0x1E, +0x1F en +0x21/+0x22.

    Blokkeert 9 functies in 33EE8.
  - **`game_state.h`, `unk8012D108_t`:**
    - `unk_4` is een `UnkStruct_8012CC18 *` (de tekstbox);
    - `unk_40`/`unk_44` zijn `u16 *`;
    - +0x80 is de loopstack van het script (20 records van 8 bytes);
    - de callstack op `D_8012D060` krijgt een symbool.
  - **`game_state.h`, `unk8010DFB8_t`:** begint met s32-scriptvariabelen die voorbij `unk_0[10]` geïndexeerd worden, en
    heeft een member op +0x4C.
  - **`btl_local.h`:**
    - `UnkUnit_80071C48` krijgt een s16 op +0xE0;
    - **R1-vraag:** `UnkUnitDef_8009BA8C` heeft dezelfde layout als `unkCharacter_t` (`unk_1`, `unk_4..A`, `unk_2E`).
      Waarschijnlijk één type.
  - **Ontbrekende prototypes:**
    - 1EEF4: `func_80030568`;
    - 2D704: `func_80042870`, `func_800428A8`, `func_800428E0`;
    - eigenaar nog onbekend: `func_80081D3C`, `func_80080EC4`, `func_8007FA2C`, `func_80043024`, `func_800449B0`,
      `func_8003E324`, `func_8003E3A8`, `func_800426A0`, `func_8002FC1C`.
  - **Unitgrenzen binnen 33EE8:** waarschijnlijk minstens vijf bronbestanden, elk met een eigen dispatch-tabel.
    De sterkste grens ligt op 0x80050BD4: daar begint de expressie-evaluator, en tabel `D_800C8680` noemt alleen
    functies uit dat bereik. Verder 0x80047114, 0x80048038 en 0x8004AB98/0x8004BB0C. Niet verlegd.
- **Na header-lane ronde 3 (2026-11-27):** alle verzoeken tot en met de modellen-lane zijn verwerkt. Nog open:
  - **`UnkVec_8006C250` → PsyQ `VECTOR`.** Het bewijs uit retail is er; voor de omzetting moeten alle users
    hernoemd worden, waaronder 24 plekken in 6824C.c.
  - **`UnkUnit_80071C48.unk_120`:** nog geen C-gebruiker.
  - **6824C `func_8007B000`:** is nu exact, maar staat nog geparkeerd voor de eigenaar van 6824C.
- **Uit lane 858BC (2026-11-26):**
  - **`game_state.h`:** `unkList1_t.unk_0` wordt `u8`. Getest: maakt `func_80098B30` exact, en 48D0C blijft
    gelijk.
  - **`game_tables.h`:** `D_80016460` declareren, als records van 12 bytes met een u16 op +4 (targetbits 2..6).
    Maakt `func_8009AF2C` en `func_8009B500` vrij.
  - **`827E4.h`:** `void func_8009648C( unkWindow_t *win )`, de open-handler in `D_800CA518`. Nodig om de `.data`
    van 858BC en `func_80096BE8` in C te schrijven.
  - **Mogelijke unitgrens `827E4 | 858BC` op 0x8009648C:** zwak, niet verlegd.
- **Uit lane DMPSX (2026-11-26):** `game_state.h` `unk80120280_t` krijgt `u16 unk_18`, `u16 unk_1A` en
  `DVECTOR *unk_3C`, en `unk80120280Ref_t` een SVECTOR-array op +4. Dat is nodig voor `func_8002A0EC`, al blijft die
  ook dan op het uitgestelde DVECTOR-besluit wachten.
- **Uit lane 5BA18 (2026-11-26):**
  - **Prototypes:**
    - `33EE8.h`: `s32 func_8004600C( s32, s32 )`;
    - `8CCB8.h`: `s32 func_8009E06C( s32 id )`;
    - `858BC.h`: `s32 func_800996D8( ctx, unit )` en `func_80098264( ctx, unit )`;
    - `6C9EC.h`: `func_8007FEF0`;
    - `55710.h`: `func_80069CE0`, en `func_80069604` geeft `s32` terug.
  - **`55710.h`:** `D_800C8B7C` wordt `UnkVec_8006C250`, net als `ctx->unk_7540`.
  - **`game_tables.h`:**
    - `UnkStruct_800139CC.unk_1E[6]` splitsen in `unk_1E[2]` en `u8 unk_20[4]` (getest exact);
    - `D_8001C8D8` en `D_8001D7EA` declareren.
  - **`10770.h`:** `D_800D2554` (de tekstafstand) is een struct-member, waarschijnlijk samen met `D_800D2558`. Dat
    blijkt uit de in-struct-aliasregel van GCC 2.7 in `func_800711E0`, en met die wijziging is die functie exact.
    Dit maakt ook open punt 9 af.
- **Volgende structurele stap:** `func_8002FAA8` (nu de unit 1EE88, alleen deze functie) hoort waarschijnlijk aan het
  begin van 1EEF4. Hij spreekt `D_800D2D38` via `$gp` aan en schrijft het leadblok, net als `func_8002FB14` en
  `func_8002FD50`. Volgens het `$gp`-model is dat bewijs voor dezelfde unit.
- **Verwijzingen bijgewerkt na de split:**
  - `func_80065010` staat nu in 53D38 en `func_80063B00` in 51BE4;
  - `D_800D2EA0` hoort in `123A8.h`;
  - verwijzingen hieronder naar 515FC en 53710 kunnen nu naar 51BE4, 53D38 of 546B4 wijzen.
- **Unitgrenzen in main, nu met sterk bewijs (2026-11-27), en verlegd:** De modules boot en opening bevatten deze blokken als
  hele bestanden, steeds met dezelfde begin- en eindfunctie:
  - **515FC** splitst op `func_80062804`. Wat eerst een zwakke grens was, is nu bevestigd.
  - **11D28** splitst op `func_80022FC8`.
  - **53710** is drie bestanden, met grenzen op `func_80064958` en `func_800652D4`. Boot en opening linken het
    tweede deel vóór het eerste.
  - **13CAC** splitst op `func_8002EF2C`; `func_8002FAA8` valt buiten dat bestand.
  - **10770** eindigt met hetzelfde blok van vier functies en dezelfde `.data`-tabel als de eigen code van boot en
    opening. Waarschijnlijk is het één bronbestand, gebouwd in drie versies.
- **Zwakke unitgrenzen, niet verlegd:** binnen 515FC op 0x80062804, en `6491C | 6824C`.

### Rule-wijzigingen ten opzichte van de catalogus

- **Aangescherpt:** geen.
- **Versoepeld:** geen. R2 blijft streng, ook al schreef veel C uit de jaren negentig `extern`s in de `.c`. Er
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
| R17 | geen nepcode (dummy-locals, `volatile`-truc, lege blokken, padding, `do {} while (0)` in een body) | `volatile` mag alleen op hardwareregisters (`0x1F801xxx`) en op data die met interrupts gedeeld wordt, met een `// volatile: <bewijs>`-notitie |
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
3. ~~Unitgrenzen~~: klaar (34 units).
   - **Open:** 10 grensposities met lage zekerheid.
   - **Waarschijnlijk meerdere units:** `33EE8` (216 functies), `8CCB8` (142), `5BA18` (135), `7762C` (98) en
     `13CAC` (84).
   - **`48D0C` is waarschijnlijk ook meerdere bronbestanden** (2026-11-25):
     - **Bewijs:** retail heeft aparte kopieën van `"%2d"`, `"%4d/%4d"`, `"%3d"`, `"%2d%%"`, `"%8s"` en
       `"%7ld"` in A3EC, B5F8, CBB8, E17C en F278, terwijl GCC gelijke literals binnen één bestand samenvoegt.
     - **Waarschijnlijk:** één bestand per window.
     - **Gevolg:** splitsen vóór die functies met gewone literals in C komen.
   - **`D_800C8928`** hoort bij `472B0` (13e record van `D_800C8868`). Het staat als asm in subsegment
     `472B0_tail`.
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
     - `0x8017C654` (een aanroep vanuit 7D52C) is in geen enkele CDEF/CDGD-entry een functiestart;
     - de `.data` van CDSTG is nog niet aan units toegewezen;
     - de gecomprimeerde resources in de databestanden zijn niet uitgepakt, dus verborgen code is daar nog niet
       uitgesloten. Oude tekst:
   **`SCUS_946.08`, `OPENING.EXE` en de overlays:** eigen configs en een eigen byte gate. De laadadressen van de
   overlays vind je via de `CdSearchFile`/`CdRead`-calls of de recomp-runtime.
5. ~~R6-uitzondering `RECT`~~: klaar. `RECT` komt nu uit `<libgpu.h>`.
6. ~~Overlappende globals in `D_80133DD8`~~: klaar (header-lane).
7. **Tussenstappen tot de data-conversie (geen [match]-blokkade, wel open):**
   - **Data van `4F968`/`97C70`:** omgezet naar C. Strings met asm-gebruikers staan nog als benoemde arrays
     (zie §2, aspsx 2.6x).
   - **Cast in `func_800620B0`:** `(RECT *)D_800C8AE8` geeft de lege rect-lijst door via het adres van de
     rangletters. Die lijst heeft nog geen eigen symbool. `RECT x[] = { };` geeft een leeg `.data`-object op dat
     adres, maar het symbool en de rangletters vragen dan eerst een naamkeuze.
   - **Draft van `func_8005B5F8`:** roept `func_80057A7C` nog met drie argumenten aan, terwijl het prototype er
     één heeft. Controleer dat tegen retail.
8. ~~Window-cursor als `s16[2]`~~: klaar. De draft van `func_80057FF0` compileert, maar heeft nog een registermuur.
9. ~~`D_800D2554` als aggregaat~~: gedaan (2026-11-27). Het is een struct van twee s16, en de users lezen `.unk_0`.
   `D_800D2558` blijft los, omdat `func_800AE594` niet matcht als hij in dezelfde struct staat. Oorspronkelijke
   tekst: **`D_800D2554`** (tekstafstand) is vrijwel zeker een member van een aggregaat (`func_80061490`). Omzetten raakt
   alle gebruikers en vraagt een besluit op main-niveau. `D_80019600`/`D_80019604` zijn waarschijnlijk elementen
   20 en 21 van een tabel van 22 pointers op 0x800195B0.
10. **R30-patroon:** in `97C70`/`4F968` staan 7 onderbouwde `RULE-EXCEPTION: R30`, en in `858BC` nog 4 (2026-11-26). Retail houdt twee betekenissen
    in één pseudo, en een tweede local verplaatst een register. Waarschijnlijk hergebruikte het team generieke
    locals (`n`, `i`, `id`). Elke uitzondering blijft bewijs uit de bytes nodig hebben.
11. **`827E4` is waarschijnlijk meerdere bronbestanden:** er zijn dubbele `"%8s"`/`"%4d"`-literals, en het eerste
    bestand eindigt vóór `func_80093DA8`.
12. **Tabel `D_800C8FD0`** (battle-state-handlers) staat in de `.data` van `6491C`, maar noemt `func_80073150`
    (`5BA18`) en alle 20 functies van `62670`. Waarschijnlijk hoort hij bij `62670`, en is `func_80073150` daar de
    eerste functie.
13. ~~Niet-additieve typewijzigingen~~: klaar (`unk_110[2]`, party als struct van 12 bytes, `unk_408`).
14. **Sibling binaries** (JP SCPS-10028, PAL, demo's) verzamelen en controleren op symbolen.
