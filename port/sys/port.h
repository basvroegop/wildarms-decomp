// port.h -- what the parts of the port give each other
//
// Included by port/sys/ (host headers) and by port/psyq/ (the SDK's headers), so it names no type of either.
#ifndef PORT_PORT_H
#define PORT_PORT_H

/* ===== Memory (memory.c) ===== */

// the console's memory, mapped at the console's addresses
#define RAM_BASE            0x80000000u
#define RAM_SIZE            0x200000u
#define RAM_COPIES          4                   // on the console it stands this often from RAM_BASE on (lowmem.c)
#define SCRATCH_BASE        0x1F800000u
#define SCRATCH_SIZE        0x400u
#define BIOS_RESET          0xBFC00000u             // a program that jumps here starts the console again

void Mem_Map( void );
int  Mem_IsRam( const void *p, unsigned size );     // whether p..p + size lies in the console's memory

/* ===== Messages (log.c) ===== */

// the kinds of messages --log takes
typedef enum {
    LOG_SYS,                // programs, callbacks, events
    LOG_CD,
    LOG_GPU,
    LOG_SND,
    LOG_PAD,
    LOG_CARD,
    LOG_WIN,                // every picture shown in the window, and when
    LOG_MID,                // the shapes of a battle found again in the next picture
    LOG_PRIM,               // every primitive drawn: a lot
    LOG_DOTS,               // a sum of every picture of the game's
    LOG_PRESS,              // every button: on together with LOG_PAD, but not in a player's log
    LOG_COUNT
} logKind_t;

int  Log_SetKinds( const char *list );              // "cd,gpu" or "all"; 0 when a name is unknown
void Log_LeaveOut( logKind_t kind );
int  Log_On( logKind_t kind );
void Log_Print( logKind_t kind, const char *format, ... ) __attribute__(( format( printf, 2, 3 ) ));
void Log_Always( const char *format, ... ) __attribute__(( format( printf, 1, 2 ) ));

// Stops the program with a message and the calls that led to it.
void Port_Stop( const char *format, ... ) __attribute__(( noreturn, format( printf, 1, 2 ) ));
void Port_MissingFunction( const char *name ) __attribute__(( noreturn ));
// A function that only pretends: said once, the first time, whatever is logged. The list is printed at the end.
void Port_Stub( const char *name, const char *what );
void Port_Exit( int code ) __attribute__(( noreturn ));     // the normal end: prints the totals

typedef enum { SYSTEM_LINUX, SYSTEM_MAC, SYSTEM_WINDOWS, SYSTEM_ANDROID } system_t;     // the 64-bit program's outside knows these numbers (Host_System)

#ifdef __wasm__
system_t Port_System( void );                               // the 64-bit program learns there where it runs: port/wasm/inside/posix.c
#define BITS            ""
#else
#ifdef _WIN32
#define Port_System()   SYSTEM_WINDOWS
#else
#define Port_System()   SYSTEM_LINUX
#endif
#define BITS            "32-bit "                           // libraries that it needs
#endif
#define Port_OnMac()    ( Port_System() == SYSTEM_MAC )
#define Port_OnWindows() ( Port_System() == SYSTEM_WINDOWS )
#define Port_OnAndroid() ( Port_System() == SYSTEM_ANDROID )

/* ===== Started by a player (package.c) ===== */

#include "places.h"
#define OWN_SDL         ( Port_OnMac() ? MAC_SDL : Port_OnWindows() ? WINDOWS_SDL : PACKAGE_SDL )
#define MAC_DATA        "Library/Application Support/Wild Arms/"            // in the player's folder

// These write a path of at most PATH_MAX bytes.
int  Package_Path( const char *name, char *path );      // a file beside the program; whether it is there
void Package_DataPath( const char *name, char *path );  // a file in $XDG_DATA_HOME/wildarms or ~/.local/share/wildarms
void Package_MakeFolders( const char *path );           // the folders a file is in
int  Package_IsPackaged( void );
const char *Package_FindDisc( void );                   // the disc image when --disc= does not name one
void Package_Start( void );                             // the log to a file, and a box when the program stops
void Package_End( void );                               // the player has ended the game: an app has to know that
void Package_ShowFiles( void );                         // the app's own page for the disc image, the saves and the log
void Package_SayStop( const char *text );               // that box; returns when there is none
// Something is wrong but the game can be played: a box, after which it goes on. Before the window opens.
void Package_Warn( const char *format, ... ) __attribute__(( format( printf, 1, 2 ) ));

/* ===== Files written whole or not at all (files.c) ===== */

int  File_WriteAll( int fd, const void *data, unsigned size );
int  File_OpenFolder( const char *path, char *target );     // target: the path with its links followed, PATH_MAX bytes
unsigned Port_Sum( unsigned before, const void *data, unsigned size );   // CRC-32, as in PNG files: of these bytes, behind those with the sum
                                                                        // "before" (0: none). In pack.c
int  File_Replace( const char *target, int folder, const void *data, unsigned size );   // 0: as it was, and errno why
int  File_ReplaceSecret( const char *target, int folder, const void *data, unsigned size );     // the same, for the player's eyes only

/* ===== What the player can set (settings.c), and the screen for it (setmenu.c) ===== */

typedef struct {
    const char  *word;                              // in the file
    const char  *text;                              // in the menu, at most 17 letters
    const char  *option;                            // on the command line
    const char  *oldWord, *oldOption;               // what they were once, still understood
} choice_t;

// An option: either a list of choices, the last one empty, whose places are the values 0, 1, ... or a number from 0 to most.
typedef struct {
    const char      *name;                          // in the file
    const char      *label;                         // in the menu, at most 18 letters
    const char      *heading;                       // over it, for it and those after it on its page; or NULL
    const char      *help[2];                       // two lines of at most 38 letters
    int             page;                           // of the menu: PAGE_SCREEN .. (port/include/option.h); 0: it has no line there
    int             *value;                         // the variable; what it holds at the start is the default
    const choice_t  *choices;
    int             most;
    const char      *option;                        // on the command line: of a number, "--volume=", or of choices that have none
    const char      *oldName, *oldOption;           // what they were once, still understood
    void            (*apply)( void );               // called on the game's thread after a change; most variables need none
} setting_t;

void Settings_Init( void );                         // the variables hold the defaults now
int  Settings_TakeOption( const char *argument );   // 1 when it was an option of the table
int  Settings_ChooseFile( const char *path );       // --settings
void Settings_Load( int playerFile );
int  Settings_Beside( const char *name, char *to );     // a file in the folder of the settings, PATH_MAX bytes; 0 when the run keeps nothing
int  Settings_Count( void );
const setting_t *Settings_Get( int i );
int  Settings_Most( int i );                        // the highest value
int  Settings_IsGiven( int i );                     // on the command line
int  Settings_Default( const int *value );          // of the option with that variable
void Settings_Set( int i, int value );
const char *Settings_Save( void );                  // writes the file if anything has changed; NULL, or what is wrong
const char *Settings_Reset( void );                 // all defaults, also in the file
void Settings_VBlank( void );

// settings whose work is done in port/game/, where a new program makes every variable new
extern int  quickWipe;                              // a short fade into a battle (quickwipe.c)
extern int  sixty;                                  // battles at 60 pictures a second (port/psyq/middle.c)
extern int  idleInMenus;                            // fighters go on waiting while a battle's menu is open (idle.c)
extern int  itemFix;                                // the "255 item trick" does not work (itemfix.c)

extern volatile int setMenuOpen;                    // the menu or the large map is on the screen and the game stands still

void SetMenu_Ask( void );                           // opens it at the next moment the game waits for the screen
void SetMenu_AskWithoutStates( void );              // the same, without the line "Save states"
void SetMenu_ForgetArt( void );                      // the disc has other files now
void SetMenu_Look( int safe );                      // the game waits: opens it when it was asked for; returns when it is closed
int  SetMenu_IsAsked( void );                       // it opens as soon as it can, or the game its own page for it
const char *SetMenu_UnderCursor( void );            // the first words on the cursor's row, "" when no page is open (play.c)
void SetMenu_AskNow( void );                        // the same, but not even for a leader who dashes (play.c)
// Writes a text in the game's letters into a picture of w x h dots, by x by of them for one of a letter's. Without the disc's: none.
#define MENU_LETTER_H   12
#define MENU_LETTER_STEP 7                          // the game's own menus set them that close
void SetMenu_Write( unsigned *dots, int w, int h, int x, int y, int by, const char *text );
void SetMenu_WriteIn( unsigned *dots, int w, int h, int x, int y, int by, int letters, const char *text );  // in another colour:
enum { LETTERS_WHITE = 1, LETTERS_DONE = 4 };       // the game's numbers for them
int  SetMenu_WriteButton( unsigned *dots, int w, int h, int x, int y, int by, int number );    // of a button (Input_ButtonOf); its width

/* ===== Holding the game for them (pause.c) ===== */

int  Pause_IsReady( void );                         // the leader stands: a screen may open. If not, ask again at the next frame
void Pause_NextFrame( void );
int  Pause_IsWaiting( void );                       // the game is to get no buttons
void Pause_Hold( int on );                          // the game's time and the disc's sound stand still

/* ===== A stretch of the game without showing it (rush.c) ===== */

extern int  rushing;                                // the game runs as fast as it can, and the screen is black
void Rush_Begin( void );
void Rush_Cover( void );                            // another game is taken up: the picture before it fades over
void Rush_NextFrame( void );
void Rush_VBlank( void );
void Rush_Shown( void );                            // a picture has gone to the window
int  Rush_IsBlind( void );                          // nothing need be drawn into the game's picture
int  Rush_IsLight( void );                          // the screen is as usual; else Rush_Fade mixes in the picture from before
void Rush_Fade( unsigned *dots, int count, const unsigned *before, int beforeCount );
void Screen_Keep( void );                           // the picture that is shown now, for Rush_Fade
#define RUSH_SPEED          100                     // for Clock_SetSpeed: a sixth of a millisecond for a vertical blank, if the game can

/* ===== Faults (crash.c) ===== */

void Crash_Init( void );
void Crash_InitThread( void );                      // the game's own thread needs its own stack for faults
void Crash_EndOnSignal( void );                     // before other threads: SIGTERM and its like end the program in order
void Crash_PrintCalls( void );                      // who called whom, up to here
void Crash_PrintPlace( unsigned addr );             // the function at an address, by name
// lowmem.c: whether the signal came from an access through NULL or just past the console's memory, and is settled
int  LowMem_OnSignal( int number, unsigned addr, void *context );

/* ===== What has run (cover.c) ===== */

int  Cover_Start( const char *argument );           // --cover=PLACES:HITS; 0 when it is wrong
int  Cover_OnSignal( int number, void *context );   // 1 when it was one of its breakpoints
void Cover_Write( void );

/* ===== Code of the original beside the port's (twins.c) ===== */

int  Twins_Start( const char *argument );           // --twins=N; 0 when it cannot be done
int  Twins_OnSignal( int number, void *context );
void Twins_Report( void );
int  SoundTwins_Start( void );                      // --sound-twins, the sound library (soundtwins.c)
int  SoundTwins_OnSignal( int number, void *context );
void SoundTwins_Report( void );
int  FilmTwins_Choose( const char *path );          // --film-twins=FILE, the unpacking of a film (filmtwins.c)
int  FilmTwins_On( void );
void FilmTwins_Run( void ) __attribute__(( noreturn ));

int  MusicList_Choose( const char *path );          // --list-music, and with a folder also their sound (musiclist.c); path: "" for none
int  MusicList_On( void );
void MusicList_Run( void );                         // ends the program
double MusicLevel_Of( const char *name );           // how loud "tune-DCE85F3C" is, in LUFS; LOUDNESS_NONE (loudness.h): no such piece (musiclevels.c)

// modmaker.c; DiscFiles_: discfiles.c
int  ModMaker_ChooseNew( const char *name );         // --new-mod=NAME: a folder with a mod that works, to begin with
int  ModMaker_WantsNew( void );
int  ModMaker_WriteNew( void );                     // for the program's exit
int  DiscFiles_Choose( const char *path );          // --disc-files=FOLDER: the files of the disc, for who wants to change one
int  DiscFiles_On( void );
int  DiscFiles_Run( void );                         // for the program's exit
int  ModMusic_Choose( const char *text );           // --mod-music=MOD:FOLDER: all music that a mod brings, as WAV files
int  ModMusic_On( void );
int  ModMusic_Run( void );                          // for the program's exit

/* ===== The game's functions (modules.c) ===== */

// Writes jumps to the native functions over the MIPS functions in a sector just read.
void Module_Init( void );
void Module_PatchSector( int sector, unsigned char *data );
// For a save state: a copy of the console's memory without our addresses, and back. A jump is kept as what it leads to.
typedef struct {
    unsigned    at;                                 // where in the console's memory: mostly function, but a file can lie elsewhere too
    unsigned    function;                           // its address on the console
    char        module[8];                          // of a module; the longest names fill it
} jump_t;

unsigned Module_TakeJumps( unsigned char *memory, jump_t *to );     // out of the copy; how many. to NULL: only counts them
int  Module_GiveJumps( unsigned char *memory, const jump_t *from, unsigned count );     // 0: there is no such function. memory NULL: only looks
int  Module_IsNative( unsigned addr );              // whether a jump to a native function is at addr
const char *Module_FunctionAt( unsigned addr );     // the name of the MIPS function that starts at addr, or 0
void Module_WriteJump( unsigned char *code, unsigned native );
// The program (no overlay) whose start-up code is at entry, or 0, and the variables that code clears.
const char *Module_ProgramAt( unsigned entry, unsigned *clearFrom, unsigned *clearTo );
int  Module_MapAt( unsigned entry );                // the number of the map whose program starts at entry, or -1

/* ===== The programs (program.c) ===== */

extern int  skipIntro;                              // --skip-intro: straight to WILDARMS.EXE

void Program_RunAll( void );                        // the game, from the first program on
// These leave the running program for good.
void Program_StartFile( const char *path ) __attribute__(( noreturn ));     // "\\DIR\\NAME.EXT;1", loaded here
void Program_StartLoaded( unsigned entry ) __attribute__(( noreturn ));     // one that is in memory already
int  Program_IsEntry( unsigned entry );             // whether a program starts there, not an overlay
const char *Program_Name( void );                   // the one that runs: "boot", "opening", "main"
int  Program_Count( void );                         // how many have been started
// Memory for port/game/ and port/psyq/, empty, until the next program starts: for what is so large that it would push their variables
// past 16 MB. No primitive may lie in it (port/README.md, 3). Ask once, and keep it in a static pointer: that is NULL again then.
void *Program_Memory( unsigned size );
int  Program_IsInLoop( const void *frame );          // whether the function with this frame was called by the game's main loop
void Program_StartGame( void ) __attribute__(( noreturn ));     // WILDARMS.EXE, as if the logos and the title had been there
int  Program_IsPlayed( void );                      // "main", and not as the demonstration that the title shows

/* ===== The disc (disc.c) ===== */

#define SECTOR_BYTES         2048
#define RAW_SECTOR_BYTES     2352

void Disc_Open( const char *path );
int  Disc_FindFile( const char *name, int *sector, int *size );     // "\\DIR\\NAME.EXT;1"; 0 when it is not there
const char *Disc_FileAt( int sector, int *first );  // the file a sector belongs to
void Disc_ReadSector( int sector, void *data );     // its 2048 bytes, native jumps written in
void Disc_ReadOriginal( int sector, void *data );   // the same as they are on the disc
int  Disc_ReadRaw( int sector, void *raw );         // all its bytes, from any thread; 0 when it cannot be read
void Disc_ReadAhead( int sector, int count );       // these will be needed soon

/* ===== Time (clock.c) ===== */

#define LINES_PER_FRAME     263

extern int  clockFast;                              // --fast: a vertical blank passes only when the game waits for it

void Clock_Init( void );
int  Clock_VBlanks( void );                         // vertical blanks since the start, as the game counts them
int  Clock_HostVBlanks( void );                     // the same, going on while the game is held
void Clock_Hold( int on );                          // the game's time stands still; Clock_WaitVBlank goes on waiting
extern int  drawCost;                               // --slow=N, for tests: drawing takes N times as long
int  Clock_Lines( void );                           // horizontal blanks since the start
void Clock_GoOnFrom( int vblank );                   // it is this one for the game now
void Clock_WaitVBlank( void );                      // returns after the next one
int  Clock_Until( int vblank );                     // the microseconds until that one of the game's; less than 0 when it has been
unsigned Clock_BlankTime( int hostVBlank );         // in microseconds
void Clock_SetSpeed( int to );                      // so many vertical blanks for each real one (at most 150); more than 1: fast forward
int  Clock_Speed( void );
void Clock_StandStill( int on, int blanks );        // nobody sees the game: after so many vertical blanks more it stops where it next waits for one, and misses nothing
void Clock_Pause( void );                           // sleeps for a millisecond
unsigned Clock_Microseconds( void );                // the host's time, to measure with
unsigned Clock_Worked( void );                      // microseconds of this thread's own work
unsigned Clock_Drag( unsigned worked );             // --slow=N: waits for N - 1 times the work since then, and gives that

/* ===== Fast forward (forward.c) ===== */

extern int  forwardSpeed;                           // a setting: 0 off, 1 to 3 one less than the factor
extern int  speedButtons[2];                        // settings too: they switch it on and off, and in a battle go to its next speed (Input_ButtonOf)

unsigned Forward_Look( unsigned held );             // the buttons now, on the game's thread; without those it keeps from the game
unsigned Forward_Taken( void );                     // those it keeps from the game, held or not
typedef struct {
    unsigned    before;                             // held at the last look
    unsigned    sticks;                             // pressed since both were free
} press_t;

unsigned Speed_Buttons( void );                     // those of speedButtons that are neither the map's nor needed by the game, and BUTTON_SPEED
int  Press_Counts( press_t *press, unsigned held, unsigned own );
int  Forward_FoundButton( void );                   // while "Controller Config." is open: a button the game does not know, or 0
int  Forward_Speed( void );                         // the speed for the next vertical blank: 1 to 4
int  Forward_IsOn( void );
void Forward_Toggle( void );                        // on or off by a finger, whatever the buttons are; when the setting is "Off" it becomes twice as fast
void Forward_End( void );                           // from any thread: a press that had turned it on no longer counts
void Forward_DrawSign( unsigned *dots, int row, int w, int h, int more, int by );

#define SIGN_W              13                      // a sign in the corner, of the console's dots, with its edge
#define SIGN_H              11
#define SIGN_MARGIN         6
#define SIGN_TOP            SIGN_MARGIN

int  Forward_SignLeft( int w );
void Forward_DrawInCorner( int (*isWhite)( int x, int y ), unsigned *dots, int row, int w, int h, int more, int by );

/* ===== The speed of battles (battlespeed.c) ===== */

extern int  battleSpeed;                            // a setting: one less than the factor

unsigned BattleSpeed_Look( unsigned held );         // the buttons now, on the game's thread; without those it keeps from the game
int  BattleSpeed_Now( void );                       // the speed for the next vertical blank: 1 to 4
int  BattleSpeed_InBattle( void );                  // at the last vertical blank
void BattleSpeed_Next( void );                      // to the next speed
void BattleSpeed_Frame( void );                     // the game waits for the screen: looks whether a window is in the sign's place
void BattleSpeed_NextPicture( void );               // the screen gets the picture of the frame before
void BattleSpeed_DrawSign( unsigned *dots, int row, int w, int h, int more, int by );

/* ===== Quick save and quick load (quicksave.c) ===== */

extern int  quickSaveButtons[2], quickLoadButtons[2];       // settings (Input_ButtonOf). One that is in both saves, or held for a moment loads

unsigned QuickSave_Look( unsigned held );           // the buttons now, on the game's thread; those that it keeps from the game, held or not
void QuickSave_Ask( int isLoad );                   // saves, or loads, as its buttons do
int  QuickSave_IsThere( void );                     // there is one to load
void QuickSave_Frame( int isFilm );                 // the game waits for the screen: does what was asked for
void QuickSave_Say( const char *line, const char *second );     // in its corner for a moment; 30 letters each
void QuickSave_Finish( void );                      // waits until none is being written any more
int  QuickSave_HasChanged( void );                  // since the last picture: what it has to show
void QuickSave_Draw( unsigned *dots, int row, int w, int h, int more, int by );    // as Forward_DrawSign

// leave.c: another app in front, and Android may end this one meanwhile
extern int leaveNoResume;                           // the state of then is not taken up at the start (--no-resume)
void Leave_Seen( int is );                          // on the window's thread
void Leave_Frame( void );                           // the game waits for the screen, or the port's menu does
int  Leave_IsAway( void );
void Leave_Finish( void );                          // waits until that state is written

/* ===== Input (input.c) ===== */

// the controller's buttons, a set bit is held: the first byte the controller sends, then the second
#define BUTTON_SELECT       0x0001
#define BUTTON_L3           0x0002                  // the sticks pressed: the port's own, the game never sees them
#define BUTTON_R3           0x0004
#define BUTTON_START        0x0008
#define BUTTON_UP           0x0010
#define BUTTON_RIGHT        0x0020
#define BUTTON_DOWN         0x0040
#define BUTTON_LEFT         0x0080
#define BUTTON_L2           0x0100
#define BUTTON_R2           0x0200
#define BUTTON_L1           0x0400
#define BUTTON_R1           0x0800
#define BUTTON_TRIANGLE     0x1000
#define BUTTON_CIRCLE       0x2000
#define BUTTON_CROSS        0x4000
#define BUTTON_SQUARE       0x8000
// more that the game never sees, for the port's rows of "Controller Config."
#define BUTTON_RSTICK       0x10000                 // the right stick pushed to any side
#define BUTTON_BACK1        0x20000                 // on the back of a controller, held in the hands: right above,
#define BUTTON_BACK2        0x40000                 // left above,
#define BUTTON_BACK3        0x80000                 // right below,
#define BUTTON_BACK4        0x100000                // left below
#define BUTTON_MISC         0x200000                // one more in the middle: SHARE of an Xbox controller, the microphone of a DualSense
#define BUTTON_TOUCHPAD     0x400000                // the touchpad pressed
#define BUTTON_TAB          0x800000                // keys
#define BUTTON_F            0x1000000
#define BUTTON_RCTRL        0x2000000
#define BUTTON_F5           0x4000000
#define BUTTON_F9           0x8000000
#define BUTTON_SPEED        0x10000000              // on a phone's screen (touch.c): as speedButtons, whatever they are
#define BOTH_STICKS         ( BUTTON_L3 | BUTTON_R3 )   // together they open the settings menu
#define GAME_BUTTONS        ( 0xFFFF & ~BOTH_STICKS )
#define TO_TITLE            ( BUTTON_SELECT | BUTTON_START | BUTTON_L1 | BUTTON_L2 | BUTTON_R1 | BUTTON_R2 )    // the game's way there

int  Input_ParsePresses( const char *list );        // --press=FRAME:BUTTON[*FRAMES],...; 0 when it is wrong
void Input_SetHeld( unsigned buttons );             // from the window's thread: what is held now
int  Input_IsHeld( void );                          // any button of the window's, now
unsigned Input_Buttons( int port );
void Input_IgnoreHeld( void );                      // what is held now does not count until it has been let go
void Input_HeedHeld( void );                        // and this takes it back
unsigned Input_ButtonByName( const char *name, int length );    // 0 when there is none
// The buttons by numbers from 1 on: up to 12 those of the game's "Controller Config." (L3 and R3 are 10 and 11), then the ones above.
#define NUMBER_L2           1
#define NUMBER_R2           2
#define NUMBER_L1           3
#define NUMBER_R1           4
#define NUMBER_TRIANGLE     5
#define NUMBER_CIRCLE       6
#define NUMBER_CROSS        7
#define NUMBER_SQUARE       8
#define NUMBER_SELECT       9
#define NUMBER_L3           10
#define NUMBER_R3           11
#define NUMBER_START        12
#define NUMBER_RSTICK       13
#define NUMBER_TAB          20
#define NUMBER_F5           23
#define NUMBER_F9           24
#define NUMBERS             24
unsigned Input_ButtonOf( int number );              // 0 for 0

int  Play_Load( const char *argument );             // --play=FILE[,NAME=VALUE...] (play.c); 0 when it is wrong
void Play_Frame( void );
unsigned Play_Buttons( void );
unsigned Play_SymbolIn( const char *module, const char *name );     // the address of a name of port/names.txt, or 0
unsigned Play_Symbol( const char *name );           // of the program that runs; main's also in ut0
void Explore_Start( unsigned seed );                // explore.c, a player that finds its way
void Explore_StartGoal( int x, int z, int kind, int inside );   // to a place, or to the actor of a kind >= 0; inside: through no other door
int Explore_Arrived( void );
unsigned Explore_Buttons( void );
void Explore_Report( void );
extern unsigned randomSeed;                         // of the game's rand (libc.c)

/* ===== Memory cards (card.c); the files on them are port/psyq/libcard.c's ===== */

#define CARD_SECTOR_BYTES   128
#define CARD_SECTORS        1024                    // 16 blocks of 64, the first holds the directory

typedef enum {
    CARD_ABSENT,
    CARD_IS_NEW,                                    // put in the slot since the last write
    CARD_PRESENT
} cardState_t;

int  Card_Choose( int slot, const char *path );     // --card1, --card2: an image, or "none"
void Card_Open( void );                             // finds the images, warns of what is wrong with them
void Card_Init( void (*format)( int slot ) );       // a program starts the cards: makes the images that are not there
cardState_t Card_State( int slot );                 // reads the image again when its file has changed
void Card_ClearNew( int slot );
int  Card_Read( int slot, int sector, int count, void *data );          // 0 when there is no card
int  Card_Write( int slot, int sector, int count, const void *data );   // to memory; the file follows with:
int  Card_Save( int slot );                         // now; 0 when the disk refuses, and the card is as it was before
void Card_SaveSoon( int slot );                     // in half a second, unless more is written to the card
void Card_VBlank( void );                           // a vertical blank passes: does that
const char *Card_Path( int slot );
int  Card_IsBusy( void );                           // something is on its way to the file
int  Card_KeepOld( int slot );                      // before it is formatted: a copy of the file, if it holds anything

/* ===== The sound chip (spu.c) ===== */

#define SPU_RAM_BYTES       0x80000                 // for samples and the echo
#define SPU_VOICES          24

// Its registers, by their distance from the first; the ones port/psyq/ writes.
#define SPU_REGS            0x100                   // of 16 bits
#define SPU_VOICE( n )      ( ( n ) * 16 )          // a voice's registers start here:
#define SPU_LEFT            0x0                     // volumes, 0x3FFF is full
#define SPU_RIGHT           0x2
#define SPU_PITCH           0x4                     // 0x1000: 44100 samples a second
#define SPU_START           0x6                     // where its sample is, in 8 bytes
#define SPU_ADSR1           0x8                     // the envelope
#define SPU_ADSR2           0xA
#define SPU_ENVELOPE        0xC                     // how far it is; 0: silent
#define SPU_MAIN_LEFT       0x180                   // 0x3FFF is full
#define SPU_MAIN_RIGHT      0x182
#define SPU_ECHO_LEFT       0x184                   // 0x7FFF is full
#define SPU_ECHO_RIGHT      0x186
#define SPU_KEY_ON          0x188                   // a bit for each voice, in two registers
#define SPU_KEY_OFF         0x18C
#define SPU_ECHO_VOICES     0x198                   // the voices that have echo
#define SPU_ECHO_START      0x1A2                   // where its memory starts, in 8 bytes; it runs to the end
#define SPU_CONTROL         0x1AA
#define SPU_STREAM_LEFT     0x1B0                   // the disc's sound, 0x7FFF is full
#define SPU_STREAM_RIGHT    0x1B2
#define SPU_ECHO_SHAPE      0x1C0                   // 32 registers: times, volumes and places in its memory

// SPU_CONTROL
#define SPU_ECHO_ON         0x0080
#define SPU_STREAM_ECHO     0x0004
#define SPU_STREAM_ON       0x0001

void Spu_Init( void );
void Spu_Set( int reg, int value );
int  Spu_Get( int reg );
void Spu_Write( int addr, const void *data, int size );     // to its memory; data NULL: zeros
void Spu_Leave( unsigned voices );                  // these play on, and nobody hears them (music.c)
// The next count samples, left and right in turn. stream: as much of the disc's sound. instead: of a file that plays for music of the game, or NULL.
// out NULL: nobody listens.
void Spu_Render( short *out, const short *stream, const int *instead, int count );

/* ===== The sound's clock and output (sound.c) ===== */

#define SOUND_RATE          44100

#define VOLUME_FULL         10

extern int  soundOff;                               // --no-sound
extern int  soundVolume;                            // 0 to VOLUME_FULL, which leaves the sound as it is

void Sound_Init( void );
void Sound_CloseWav( void );                        // that is all of it; another can be opened
int  Sound_OpenWav( const char *path );             // --wav; 0 when it cannot be written
unsigned Sound_WavBytes( void );                    // of samples in it so far
void Sound_OpenDevice( void );                      // with a window
void Sound_Lock( void );                            // around everything with the chip, the sequencer and the stream
void Sound_Unlock( void );
void Sound_SetTick( void (*function)( void ) );     // called locked, 60000 / 1001 times a second of sound
void Sound_VBlank( void );                          // on the game's thread, after its work for a vertical blank
void Sound_Blip( int hertz );                       // a short, soft tone, for the port's own menu
void Sound_TakenUp( void );                         // another game is taken up, with the lock held
void Sound_Finish( void );                          // completes the file

/* ===== The disc's sound (stream.c) ===== */

void Stream_Init( void );
void Stream_SetFilter( int on, int file, int channel );     // which sectors sound; off: all
int  Stream_NameOf( int sector, int channel, char *to, int size );  // "disc-M00-1"; 0: there is no file there
void Stream_Start( int sector, int sectorsPerSecond );      // the disc plays from there, by itself
void Stream_Stop( void );
void Stream_Hold( int on );                         // it waits where it is, silent
void Stream_TakenUp( void );                        // another game is taken up, with the lock held
int  Stream_Sector( void );                         // where the disc is, -1 when it does not play
void Stream_Render( short *out, int count );        // called locked: the next count samples, left and right in turn; silence if none

/* ===== Sound files in place of the game's music (music.c), all of it called with the sound locked ===== */

enum { MUSIC_TUNE, MUSIC_DISC, MUSIC_PLAYERS };             // the two that can play at once: a tune of the sequencer, and a piece from the disc

int  Music_HasAny( void );                          // whether a mod has any
int  Music_Start( int player, const char *name, long long played );     // 0: there is no file for this piece. played: samples since its beginning
int  Music_Plays( int player, const char *name );    // whether that is on, with the file that is to play for it now
int  Music_GoOn( int player, const char *name, long long guess );       // the same in a game that is taken up, from where the state says
void Music_Stop( int player );
void Music_Hold( int player, int on );              // it waits where it is, silent
void Music_SetGain( int player, float left, float right, int isMono );  // 1: as it is in the file
int  Music_IsHeard( int player );
int  Music_HasFailed( int player );                 // its file cannot be read any more: the game's own is to be heard
void Music_Render( int player, int *to, int count );    // adds the next samples, left and right in turn; none when it is silent
int  Music_PreviewIsHeard( void );
void Music_RenderPreview( short *samples, int count );  // of the page of the mods, in the place of what is there
void Music_Frame( void );
void Sequence_FilesChanged( void );                 // sequence.c, stream.c: other files play for the pieces now, or none
void Stream_FilesChanged( void );
int  Music_Keep( void *to );                        // for a save state: how far they are; 0 bytes when none plays. to NULL: how many bytes
void Music_GiveKept( const void *from, unsigned size );     // before Music_TakenUp (libsnd.c). NULL: the state has none

/* ===== The finer picture (fine.c), and drawing in it (port/psyq/finer.c) ===== */

#define FINE_MOST           4

extern int              resolution;                 // the setting: 0 to FINE_MOST - 1, one less than the factor
extern int              fineBy;                     // the factor in force; 1: there is no finer picture
extern unsigned short   *fineDots;                  // VRAM_ROWS * fineBy rows, fineStride dots apart
extern int              fineStride;

extern int              coarseCorners;              // a setting: corners of polygons on whole dots, as on the console

void Fine_Follow( void );                           // the setting may have changed
#define BLANK_TIME          16683                   // microseconds from one vertical blank to the next

void Fine_Drawn( unsigned microseconds );           // so long did the drawing take
void Fine_Pace( unsigned microseconds, int blanks );    // the whole frame, and what the game waits for: down when it is late
// Places are the console's dots, the last ones included.
void Fine_NeedLater( int x0, int y0, int x1, int y1, void (*copy)( int x0, int y0, int x1, int y1, int before ) );
void Fine_Copy( int x0, int y0, int x1, int y1 );
void Fine_TakeBack( int x0, int y0, int x1, int y1, int before );
void Fine_Need( int x0, int y0, int x1, int y1 );   // before drawing there, or reading there
void Fine_Fill( int x0, int y0, int x1, int y1 );   // before every dot there is drawn: what it held is not needed
void Fine_Coarse( int x0, int y0, int x1, int y1 ); // the console's video memory has new dots there and the finer one not
int  Fine_Flat( int x0, int y0, int x1, int y1 );   // before drawing blocks; whether they are to be drawn in the finer one too
int  Fine_Any( int x0, int y0, int x1, int y1 );    // whether anything was drawn there since it was loaded
int  Fine_Move( int x, int y, int w, int h, int toX, int toY );
void Fine_Settle( void );
void Fine_ReadRow( int x, int y, int row, int w, unsigned short *to );

// rows.c
#define ROWS_THREADS        4                       // at most, the game's own among them

typedef void ( *rowsWork_t )( const void *on, int who, int from, int to );      // rows from to to - 1; who: 0 to ROWS_THREADS - 1

void Rows_Do( rowsWork_t todo, const void *on, int rows, int atOnce );
int  Rows_Threads( void );                          // how many there are, the game's own among them
extern int      rowsThreads;                        // --cores=N, for tests: so many, whatever the machine has; 0: by its cores

/* ===== Shapes that wait to be drawn (laid.c, port/psyq/laid.h) ===== */

// Places are dots of vram, the last ones included.
void Laid_Read( int x0, int y0, int x1, int y1 );   // somebody is about to read these dots
void Laid_Change( int x0, int y0, int x1, int y1 ); // or to change them
void Laid_Clear( int x0, int y0, int x1, int y1 );  // or to give all of them one colour. Laid_Change comes after it
void Laid_Settle( void );                           // all are drawn now
void Laid_EndList( void );
void Laid_Forget( void );

/* ===== The wider picture (stage.c; port/psyq/wide.c says what is drawn there) ===== */

#define WIDE_MOST           128                     // dots more on each side, at most: a screen of 21:9
#define STAGE_W             ( 320 + 2 * WIDE_MOST )
#define STAGE_X             WIDE_MOST               // where the console's column 0 lies on it
#define SECOND_TOP          232                     // rows from the console's first picture to its second one
#define PICTURES_W          320                     // the columns and
#define PICTURES_H          480                     // the rows of video memory that hold pictures
#define STAGE_STEP          256                     // rows from the stage's first to its second: 240, and some black ones
#define STAGE_H             ( 2 * STAGE_STEP )
#define STRIP               8                       // rows the game leaves black above and below its field (Gfx_UpdateDrawArea)

struct displayArea_s;

extern int  aspect;                                 // the setting: 0 is 4:3, 1 16:10, 2 16:9, 3 as the screen
extern int  wideBy;                                 // dots more on each side, in force; 0: there is no wider picture
extern int  windowsInMiddle;                        // for the tests: the game's windows do not go to its sides (windows.c)
extern int  stripsFilled;                           // the setting: the strips above and below are drawn as well
extern int  tallBy;                                 // STRIP with it, in force; 0: they are black
extern int  fieldZoom, worldZoom;                   // the settings: how near the field's view is, and the world map's (ZOOM_*, port/game/zoom.c)
extern int  zoomFiner;                              // the resolution a zoomed picture needs for even dots, 0: the setting's (fine.c)
extern int  stageOn;                                // the window shows the stage: one of these is in force
extern int  windowsNoted;                           // before.S writes down which window the game draws (port/game/windows.c)
extern int  lowerTakes;                             // whose windows are on the second screen alone (lower.c, port/include/lower.h)
// The steps of the two, from far to near: 1/2, 2/3, 1, 4/3, 3/2 and 2
#define ZOOM_USUAL          2

// The game draws once more, for what lies beside its picture (port/game/sides.c). Its memory is put back afterwards, and
// nothing else may change: no sounds, no pictures loaded.
extern int  sidesRunning;
extern unsigned sidesTook;                              // the microseconds that took, for the next drawing

int  Stage_Follow( void );                          // the settings may have changed; 1: they have
void Stage_Display( struct displayArea_s *area );   // a picture is about to be shown: the wider one instead
int  Stage_Second( int y0, int y1 );                // whether these rows of the console's lie in its second picture, or its first: 0
int  Stage_IsCleared( int second, int x0, int y0, int x1, int y1, int *from, int *to );
int  Stage_Down( int second );                      // so many rows further down than in video memory it lies on the stage
// What the first or second picture holds from now on: columns left to right - 1, black beyond them. Column 0 is
// the console's; the console's own picture lies shift columns further left and rise rows further up.
typedef struct {
    int     left, right, shift, rise;
    double  zoom, zoomLeft, zoomTop;                // the field is seen from nearer or farther (zoomed.h), 0: it is not. For the log
} stageRange_t;

void Stage_SetRange( int second, const stageRange_t *range );
const stageRange_t *Stage_Range( int second );
// The console's video memory has new dots there; the stage follows before it is next used (Stage_Settle).
void Stage_Loaded( int x, int y, int w, int h );
void Stage_Filled( int x, int y, int w, int h, unsigned short colour );
void Stage_Stale( void );                           // all of the display may have
void Stage_TakenUp( void );                         // another game is taken up
void Stage_Settle( void );
int  Stage_Move( int x, int y, int w, int h, int toX, int toY );    // a copy; 1: finer dots went along

/* ===== The screen (raster.c, screen.c, window.c) ===== */

#define VRAM_W              1024
#define VRAM_H              512
#define MIDDLE_TOP          ( VRAM_H + STAGE_H )    // the port's own below the console's: the stage (stage.c),
#define MIDDLE_ROWS         240
#define VRAM_ROWS           ( MIDDLE_TOP + MIDDLE_ROWS )    // and a picture between two of the game's (port/psyq/middle.c)
#define ZOOMED_TOP          VRAM_ROWS               // below those, never finer: the field from nearer or farther, before it is
#define ZOOMED_ROWS         496                     // put on the stage (port/psyq/zoomed.c), for each of the two pictures
#define VRAM_ALL            ( ZOOMED_TOP + 2 * ZOOMED_ROWS )
#define PICTURE_MAX_W       640
#define PICTURE_MAX_H       512
#define PICTURE_DOTS        ( STAGE_W * FINE_MOST * 256 * FINE_MOST )   // more than the two above

extern unsigned short   vram[VRAM_ALL][VRAM_W];    // video memory (screen.c)

extern int  noDither;                               // --no-dither: leave out the pattern in smooth colours

// the part of video memory the display shows
typedef struct displayArea_s {
    int     x, y;                                   // in dots of 16 bits
    int     w, h;                                   // in dots of the picture
    int     more;                                   // so many of w are more than the television's 4:3 has
    int     staged;                                 // it lies on the stage
    int     rgb24;                                  // three bytes a dot
    int     on;                                     // else the screen is black
} displayArea_t;

void Screen_SetDisplay( const displayArea_t *shown );
void Screen_ShowBetween( int x, int down );         // the picture that lies so many columns and rows from the shown one is shown instead
void Screen_LogMiddle( int x, int y );               // for tests: a sum of one, which lies here
void Screen_NextComes( void );                       // before the vertical blank after which the game shows its next picture
void Screen_VBlank( int nextComes );                 // nextComes: the game shows its next picture right after it
int  Screen_ShowsFilm( void );
// A picture is w x h of the console's dots, and by times as many across and down: at most PICTURE_DOTS, 0xRRGGBB.
// more: as in displayArea_t.
int  Screen_Read( unsigned *dots, int *w, int *h, int *more, int *by );     // the game's; 0 when there is none
int  Screen_ReadShown( unsigned *dots, int *w, int *h, int *more, int *by );    // the same with all that is over it, or the port's page
#define ROUGH_W             PICTURE_MAX_W
#define ROUGH_H             480
void Screen_ReadRough( unsigned to[ROUGH_H][ROUGH_W], int *w, int *h );     // the same without the finer dots and the sides
void Screen_ShowInstead( const unsigned *dots, int w, int h, int more, int by );    // the port's own; NULL: the game's again

typedef enum { SHOT_SCREEN, SHOT_VRAM, SHOT_RAM } shot_t;

int  Screen_ParseShots( const char *list, shot_t what );    // --shot=FRAME:FILE,...; 0 when it is wrong
void Screen_TakeShots( void );                      // writes the pictures asked for at this frame
void Screen_WriteShot( const char *path, shot_t what );     // writes one now
unsigned Screen_WritePicture( const char *path, const unsigned *dots, int w, int h );   // any other, 0xRRGGBB, packed; its bytes

int  Record_Start( const char *path );              // record.c: a film of what the screen shows, with --fast; 0 when it cannot
void Record_Stop( void );
int  Record_IsOn( void );
int  Record_HasLower( void );                       // and one of the second screen
void Record_Finger( int isDown, int x, int y );     // for the log, while there is one
void Record_VBlank( void );                         // before the next one

extern int  windowOpen, windowFull, windowWhole, windowKeyboard;

int  Window_Possible( void );                       // whether there is a display
void Window_Init( void );                           // finds SDL2 and the screen, or stops the program
void Window_Open( void );
int  Window_Message( const char *text );            // a box, before Window_Open; the program's exit code
void Window_OpenSound( void (*fill)( short *out, int count ) );     // without a device it only says so
unsigned *Window_Buffer( void );                    // where the game's thread puts the next picture, then:
void Window_Show( int w, int h, int more, int by );
void Window_ShowAhead( int w, int h, int more, int by, int blank, unsigned due );   // later: at that time, which belongs to that vertical blank
int  Window_TakeBack( int from );                   // 1: one for that vertical blank or a later one had not been shown, and will not be
extern int  windowSkipped;                          // pictures that the screen was too slow for
extern volatile int screenW, screenH;               // what the picture has to fill, 0 without a window
void Window_TakeText( int on );                     // on: the keyboard's letters are a text now and no buttons
int  Window_NextLetter( void );                     // the next byte of it (UTF-8), '\b' to take one back, 0: none
void Window_LogPictures( void );                    // at the end: how evenly they came
void Window_Run( void ) __attribute__(( noreturn ));        // on the program's first thread

/* ===== The maps for the player (minimap.c), and the tool that draws every room (mapsheet.c) ===== */

enum { SMALLMAP_OFF, SMALLMAP_UPPER_RIGHT, SMALLMAP_UPPER_LEFT, SMALLMAP_LOWER_RIGHT, SMALLMAP_LOWER_LEFT };

enum { MAPCHESTS_OFF, MAPCHESTS_ON, MAPCHESTS_HIDDEN };     // the last: also what lies hidden in pots and crates

enum { MAPSHOPS_OFF, MAPSHOPS_VISITED, MAPSHOPS_ALL };      // the first: once the party has seen who is there

extern int  mapAsked;                               // the game wants its Magic Map: the large map comes instead (before.S)
extern int  worldMapEarly;                          // setting
extern int  smallMap, largeMap, mapLook, mapRooms, mapChests, mapCount, mapPlaces, mapContents, mapPeople, mapShops, mapTrail, mapDark, mapWorldSeen;     // settings
extern int  mapAll, mapSlow;                        // no settings: for tests

void MiniMap_Frame( int safe );                     // the game waits for the screen: looks where the party is, runs the large map
void MiniMap_NextPicture( void );                   // the screen gets the picture of the frame before
void MiniMap_DrawSmall( unsigned *dots, int row, int w, int h, int by );
unsigned MiniMap_Look( unsigned held );             // the buttons now; without the one of the maps, where it does something
unsigned MiniMap_Buttons( void );                   // those of the maps
extern int  mapButtons[2];                          // settings: they open the large map or, without one, hide the small one (Input_ButtonOf)
void MiniMap_TakenUp( void );                       // another game is taken up
void Seen_Load( const unsigned char *data );        // what has been seen, kept beside the cards (seen.c): a save was loaded,
void Seen_BeforeCard( int slot, const unsigned char *image );      // a card is about to be written
int  MapView_IsSaveOfNow( const unsigned char *data );             // port/game/mapview.c: whether it is a save of the running game
void MapSheet_Write( const char *name, int size );
void MapSheet_WriteServices( const char *name );

/* ===== The bars of the fighters' HP (hpbars.c) ===== */

extern int  enemyBars;                              // 0: none, 1: of those the spell Analyze has told of, 2: of all
extern int  partyBars;                              // 1: each of the party has one
extern int  enemyWeakness;                          // as enemyBars for the marks of what they are weak against
extern int  weaknessAsks;                           // no setting: a "?" for what the spell could still tell
void HpBars_Frame( void );                          // the game waits for the screen: looks where the fighters are
void HpBars_NextPicture( void );                    // the screen gets the picture of the frame before
void HpBars_Draw( unsigned *dots, int row, int w, int h, int more, int by, int isBetween );
void HpBars_TakenUp( void );                        // another game is taken up

// What the bars tell of a fighter, for the second screen: the number of the figure as in port/include/enemies.h. The HP are as late as the bar.
typedef struct {
    int     isThere, hasFallen;                     // it takes part in the battle; one of the party who lies there
    int     hasBar, hasNumber;                      // as the settings are, the player may see how much is left, and in numbers. The party's always
    int     hp, maxHp;
    float   part;                                   // that the bar shows
    int     weak;                                   // a bit for each mark (weakmarks.h)
} hpTold_t;

const hpTold_t *HpBars_Told( int figure );
unsigned HpBars_Colour( float part, int isUpper );  // of a bar: 0xRRGGBB, its upper half or its lower one

/* ===== The second screen (lower.c) ===== */

extern int  secondScreen;                           // the settings: whether it is used;
extern int  secondBattles, secondMenus;             // the menus of a battle and the main menu: 1 below, 0 above as the game has them;
extern int  secondButtons;                          // and the bar of buttons
void Lower_Frame( void );                           // the game waits for the screen. After MiniMap_Frame and HpBars_Frame
int  Lower_IsOn( void );                            // there is one, and it is used
int  Lower_IsPossible( void );                      // there is one: the settings menu has its line
int  Lower_ParseSize( const char *text );           // --second=1240x1080: there is one of that size; 0 when it is wrong
void Lower_WriteShot( const char *path, int isNow );        // for tests: the picture of the next frame, with all that is new on it; isNow: as it goes to the screen,
int  Lower_HasShot( void );                         // and whether that has been written
void Lower_TakenUp( void );                         // another game is taken up
void Lower_SetSize( int w, int h );                 // window.c: of the screen there is now, 0: there is none
void Lower_GetSize( int *w, int *h );
void Lower_SetBattery( int percent, int isCharging );        // the same; percent -1: it is not known, and nothing is shown of it
int  Lower_ParseBattery( const char *text );        // for tests: --battery=37 or 37,charging; 0 when it is wrong
typedef enum { LOWER_DOWN, LOWER_MOVE, LOWER_UP, LOWER_AWAY } lowerFinger_t;       // away: it has become something else, as a gesture of the system
unsigned Lower_Keys( void );                        // BUTTON_*, what they are on the port's pages: held on the pad there, or pressed since this was last asked (lowertouch.c)
void Lower_Finger( lowerFinger_t what, int id, int x, int y );         // from any thread, in the dots of the last picture (lowertouch.c)
int  Lower_FindSpot( const char *what, int number, int *x, int *y );   // for tests: the middle of "icon", "line", "card", "back", ... (its list of names); 0: there is none
// window.c: the newest picture, w x h of 0xRRGGBB; NULL when that has been taken. It stays until the next call. part: x, y, w, h of what is new since the last one
const unsigned *Lower_Take( int *w, int *h, int part[4] );
const unsigned *Lower_Last( int *w, int *h );       // for record.c: the last one that was made, when nobody else takes them
int  Lower_Wait( unsigned milliseconds );           // window.c: until there is one, or so long

/* ===== "Settings" and "Save states" on the title and where a save is chosen (startline.c) ===== */

unsigned StartLine_Look( unsigned held );           // the buttons now; without the two that open the settings and the save states there
void StartLine_Draw( unsigned *dots, int row, int w, int h, int more, int by );

/* ===== The button symbols (buttons.c), and the port's own drawings of them (buttonart.c) ===== */

// the setting, in this order, and what Buttons_Set gives (never SYMBOLS_AUTOMATIC). Nintendo's own controllers go by the letters and
// not by the places (window.c), so for them the letters are on other buttons than when Nintendo's symbols are chosen for another one.
enum { SYMBOLS_PLAYSTATION, SYMBOLS_PS5, SYMBOLS_XBOX, SYMBOLS_DECK, SYMBOLS_NINTENDO, SYMBOLS_KEYBOARD, SYMBOLS_AUTOMATIC, SYMBOLS_NINTENDO_OWN };

// the pictures of a set: L2, R2, L1, R1, triangle, circle, cross, square, SELECT and START, as the game has them
#define BUTTON_SYMBOLS      10
#define SYMBOL_L2           0
#define SYMBOL_R2           1
#define SYMBOL_L1           2
#define SYMBOL_R1           3
#define SYMBOL_FACES        4                       // the first of the four
#define SYMBOL_TRIANGLE     4
#define SYMBOL_CIRCLE       5
#define SYMBOL_CROSS        6
#define SYMBOL_SQUARE       7
#define SYMBOL_SELECT       8
#define SYMBOL_START        9
#define BUTTON_W            40                      // the widest
#define BUTTON_H            12
#define TITLE_W             224                     // the title's line with START
#define TITLE_ROWS          16

typedef unsigned char   buttonPicture_t[BUTTON_H][BUTTON_W];    // numbers of the sixteen colours, 0 is a hole
typedef unsigned char   titlePicture_t[TITLE_ROWS][TITLE_W];

extern int  buttonSymbols;                          // the setting
// NULL as long as no symbol of the port's is on the screen. Then vram has what is shown, and this the console's video memory.
extern unsigned short (*keptVram)[VRAM_W];

int  Buttons_Set( void );                           // the set in force
void Buttons_SetPad( int set );                     // from the window's thread: what "Automatic" is now
void Buttons_SetKey( unsigned button, char letter );    // the same: what is printed on the button's key
void Buttons_Draw( int set, int symbol, buttonPicture_t picture );
void Buttons_Place( int symbol, int *x, int *y );    // of the game's picture in the second sheet of SY0.BIN
void Buttons_BeginFrame( void );
void Buttons_TakenUp( void );                       // another game is taken up: vram is the console's again
void Buttons_LookAt( int x0, int y0, int x1, int y1 );  // this part of video memory is about to be drawn with

// the buttons that the game has no picture of, by their numbers (Input_ButtonOf): the width of what is drawn
int  Buttons_DrawExtra( int number, buttonPicture_t picture );
int  ButtonArt_DrawExtra( int set, int number, buttonPicture_t picture );

int  ButtonArt_Width( int symbol );
#define ART_LETTER_H        7
unsigned ButtonArt_Rgb( char sign );                // for touch.c: a colour by its sign there, 0xRRGGBB
int  ButtonArt_TextWidth( const char *text );
int  ButtonArt_HasInk( const char *text, int x, int y );    // y: below ART_LETTER_H
const char *ButtonArt_Name( int set, int symbol, char *ink );       // what stands on it; ink: the sign of its colour
void ButtonArt_Colours( unsigned short *to );       // sixteen, as in video memory
void ButtonArt_Draw( int set, int symbol, char key, buttonPicture_t picture );      // key: another letter on it, or 0
void ButtonArt_DrawTitle( int set, titlePicture_t game, titlePicture_t to );        // from the game's line

/* ===== Save states (state.c) ===== */

void State_Init( void );                            // before the first program
void State_Look( const void *frame );               // the game waits for the screen, in the function with this frame
void Mods_Frame( void );                            // the same moment: the game begins anew when the player wants other mods. It may not return
int  State_Frame( int mode );                       // the same moment, after the menu; what the game waits for. It may not return
void State_KeepSlot( int slot );                    // for play.c, in memory, at the next moment that is good for it
int  State_TakeSlot( int slot );                    // 0: there is none
void State_PrintParts( void );                      // --state-parts
int  State_IsAsked( void );                         // that has not come yet
#define STATE_SLOTS         4
// what the parts of port/psyq/ do when another game is taken up
void Music_TakenUp( void );                         // libsnd.c, with the lock held
void Display_TakenUp( void );                       // libgpu.c
void Wide_TakenUp( void );                          // wide.c
void Middle_Forget( void );                         // middle.c and between.c
void Corner_Forget( void );                         // corners.c
void CardFiles_Forget( void );                      // libcard.c

/* ===== RetroAchievements (achieve.c, achieve.h) ===== */

extern int  achievements;                           // a setting; off: none of these does anything
int  Achievements_ChooseServer( const char *url );  // for tests: one on this machine; 0 when it is another
void Achievements_Frame( void );                    // a vertical blank of the game's has passed. On the game's thread, as the rest
void Achievements_NewDisc( void );                  // other mods are on, and the game begins anew
void Achievements_Idle( void );                     // one has passed while a screen of the port's own holds the game
void Achievements_End( void );                      // the program ends
unsigned Achievements_ProgressSize( void );         // for a save state; 0: there is nothing to keep
void Achievements_KeepProgress( void *to, unsigned size );
void Achievements_TakeUp( const void *from, unsigned size );        // NULL: a state without it
// The message into one row of a picture for the screen, as Forward_DrawSign (achievemessage.c)
void AchieveMessage_Draw( unsigned *dots, int row, int w, int h, int more, int by );
int  AchieveMessage_HasChanged( void );             // since the last picture: it came or went

/* ===== Frames (main.c), and the game's stack (context.S) ===== */

extern int  frameCount;                             // frames drawn (DrawOTag)

void Port_DrawingTook( unsigned microseconds );     // for the frame that comes to its end
void Port_FrameDrawn( void );                       // counts a frame; ends the run after --frames
void Port_LogTimes( void );
void Port_CallOnStack( void (*function)( void ), void *top );
extern char gameStack[], gameStackEnd[];

// Runs a function of the port on a stack of its own (program.c). The game reads some variables it has never set, for
// example how often the sprites of some spells play (the effects that set an entry's flags to 4 and not its arg). They hold what
// earlier calls left on the stack, on the console mostly other functions of the game. What differs from run to run must
// not be left there: times, the host's addresses (writing a file leaves some), and whatever drawing does.
void Port_Apart( void (*function)( void ) );

#endif
