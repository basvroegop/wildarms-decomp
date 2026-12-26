// main.c -- the start: options, the console's memory, and what tests do at every frame
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "port.h"
#include "mods.h"
#include "state.h"
#include "statefile.h"
#include "touch.h"
#include "../psyq/middle.h"

int                     frameCount;
static int              frameLimit;

// --watch: values in the console's memory, logged when they change
#define MAX_WATCHES         32

static struct {
    unsigned    addr, value;
    int         size, known;
} watches[MAX_WATCHES];
static int              watchCount;

static int ParseWatches( const char *list )
{
    while ( *list ) {
        char        *end;
        unsigned    addr = strtoul( list, &end, 16 );
        int         size = 4;

        if ( end == list || watchCount == MAX_WATCHES ) {
            return 0;
        }
        if ( *end == ':' ) {
            size = strtol( end + 1, &end, 10 );
        }
        if ( !Mem_IsRam( (void *)addr, 4 ) || ( size != 1 && size != 2 && size != 4 ) || addr % size ) {
            return 0;
        }
        watches[watchCount].addr = addr;
        watches[watchCount++].size = size;
        list = end + ( *end == ',' );
    }
    return 1;
}

static void CheckWatches( void )
{
    int i;

    for ( i = 0; i < watchCount; i++ ) {
        unsigned value = 0;

        memcpy( &value, (void *)watches[i].addr, watches[i].size );
        if ( !watches[i].known || value != watches[i].value ) {
            Log_Always( "watch 0x%08X: 0x%X", watches[i].addr, value );
            watches[i].value = value;
            watches[i].known = 1;
        }
    }
}

// --poke: values written into the console's memory at a frame, to bring the game where a test wants it
#define MAX_POKES           32

static struct {
    unsigned    addr, value;
    int         size, frame;
} pokes[MAX_POKES];
static int              pokeCount;

static int ParsePokes( const char *list )
{
    while ( *list ) {
        char    *end;

        if ( pokeCount == MAX_POKES ) {
            return 0;
        }
        pokes[pokeCount].frame = strtol( list, &end, 10 );
        if ( end == list || *end != ':' ) {
            return 0;
        }
        pokes[pokeCount].addr = strtoul( end + 1, &end, 16 );
        if ( *end != ':' ) {
            return 0;
        }
        pokes[pokeCount].size = strtol( end + 1, &end, 10 );
        if ( *end != '=' || !Mem_IsRam( (void *)pokes[pokeCount].addr, 4 ) || pokes[pokeCount].size < 1
             || pokes[pokeCount].size > 4 ) {
            return 0;
        }
        pokes[pokeCount++].value = strtoul( end + 1, &end, 0 );
        list = end + ( *end == ',' );
    }
    return 1;
}

static void DoPokes( void )
{
    int i;

    for ( i = 0; i < pokeCount; i++ ) {
        if ( pokes[i].frame == frameCount ) {
            memcpy( (void *)pokes[i].addr, &pokes[i].value, pokes[i].size );
            Log_Always( "poke 0x%08X: 0x%X", pokes[i].addr, pokes[i].value );
        }
    }
}

static unsigned drawTotal, drawMost, drawMostAt;        // microseconds in DrawOTag; the slowest frame

void Port_LogTimes( void )
{
    if ( frameCount ) {
        Log_Always( "drawing: %.2f ms a frame, %.2f ms at most (frame %u); %.2f ms a frame in all",
                    drawTotal / 1000.0 / frameCount, drawMost / 1000.0, drawMostAt,
                    Clock_Microseconds() / 1000.0 / frameCount );
    }
}

int drawCost = 1;

void Port_DrawingTook( unsigned microseconds )
{
    drawTotal += microseconds;
    if ( microseconds > drawMost ) {
        drawMost = microseconds;
        drawMostAt = frameCount + 1;
    }
}

void Port_FrameDrawn( void )
{
    frameCount++;
    Screen_TakeShots();
    CheckWatches();
    DoPokes();
    StateTest_Play();
    if ( frameLimit && frameCount >= frameLimit ) {
        Port_Exit( 0 );
    }
}

// The game's thread: the program's first one or, with a window, one of its own.
static void *RunGame( void *unused )
{
    Crash_InitThread();
    Program_RunAll();
    return NULL;
}

/* ===== The command line ===== */

static void Usage( void )
{
    fprintf( stderr, "usage: wildarms [options]\n"
        "  --disc=PATH      the disc image, the .bin of a BIN/CUE dump (default: $WILDARMS_DISC,\n"
        "                   an image beside the program in a package, or disc/Wild Arms (USA).bin)\n"
        "  --card1=FILE, --card2=FILE\n"
        "                   the memory cards, raw images of 128 KB; made when absent; none: an empty slot\n"
        "                   (default: card1.mcd, card2.mcd in $XDG_DATA_HOME/wildarms or ~/.local/share/wildarms)\n"
        "                   (for Windows: in $WILDARMS_DATA or the player's folder Saved Games\\Wild Arms)\n"
        "  --check          only looks whether the disc image and the libraries are there\n"
        "  --window         a window (the default when there is a display)\n"
        "  --headless       no window\n"
        "  --settings=FILE  where the settings menu (F1) keeps what the player has set; none: nowhere (default:\n"
        "                   settings.txt beside the memory cards, and none without a window)\n"
        "  --states=FOLDER  where the save states of that menu are (default: the folder states beside the memory cards, and\n"
        "                   none without a window)\n"
        "  --no-resume      begins at the beginning, also when the last run was ended while something else was in front (Android)\n"
        "  --mods=FOLDER    where the mods are: patches (PPF, IPS, xdelta) and files for the disc (default: the folder mods beside\n"
        "                   the memory cards, and none without a window). Which are on is in mods.txt beside the settings\n"
        "  --mod=NAME       this one of that folder is on in this run; more than one: in this order. mods.txt is left alone\n"
        "  --no-mods        none is on in this run\n"
        "  --check-mods     only says of every mod in the folder what it is and whether it can be used\n"
        "  --list-music     only names the pieces of the game's music, for a mod with other music: how long they are, where they\n"
        "                   repeat, and where they are heard; --list-music=FOLDER also writes each to a WAV file there\n"
        "  --new-mod=NAME   only makes a new mod in the folder, which works and says how it goes on (MODDING.md)\n"
        "  --disc-files=FOLDER   only writes the files of the disc there, but for films and speech, to make a patch for one\n"
        "  --mod-music=MOD:FOLDER   only writes the music that a mod takes from another disc to WAV files, to listen to\n"
        "These win over the file of the settings:\n"
        "  --fullscreen, --no-fullscreen   the full screen (the default in a package) or a window (F11)\n"
        "  --scale=fit, --scale=whole      as high as the screen, or a whole multiple of the original (F10)\n"
        "  --dither, --no-dither           the console's dot pattern in smooth colours\n"
        "  --aspect=W:H                    4:3 (the console's), 16:10, 16:9 or screen: wider shows more at the sides\n"
        "  --field-zoom=Z, --world-zoom=Z  1/2, 2/3 (farther), original, 4/3, 3/2 or 2 (nearer): towns and dungeons, and the world map\n"
        "  --resolution=N                  1 (the console's) to 4: so many times the dots across and down\n"
        "  --smooth, --no-smooth           with a higher one, corners of models between whole dots\n"
        "  --sixty, --no-sixty             battles at 60 pictures a second, or 30 as the original\n"
        "  --buttons=SET                   the button symbols the game shows: playstation (the default), ps5, xbox,\n"
        "                                  deck, nintendo, keyboard, or auto: those of the controller that plays\n"
        "  --volume=N                      0 to 10 (the default)\n"
        "  --quick-battle, --no-quick-battle   a short fade and everybody stands ready, or the original's way into a battle\n"
        "  --enemy-hp=KIND                 bars of the enemies' HP: off (the default), analyzed (only of those the spell\n"
        "                                  Analyze has told of once), or always\n"
        "  --party-hp, --no-party-hp       the same bars at the party, or none\n"
        "  --enemy-weakness=KIND           marks of the element that hits an enemy double: off (the default), analyzed, always\n"
        "  --idle-in-menus, --no-idle-in-menus   whether the fighters who wait keep moving while a menu of a battle is open\n"
        "  --item-fix, --no-item-fix       whether the trick that turns one item into 255 is taken out\n"
        "  --fast-forward=N                off (the default), 2, 3 or 4: so many times as fast, the music as it was\n"
        "  --speed-button=B, --speed-button2=B   the buttons that switch it on and off, and in a battle go to its next\n"
        "                                  speed, as in the game's Controller Config.: none, a button of the PlayStation (r2, triangle, start), l3 or r3\n"
        "                                  (a stick pressed; r3 is the default), rstick (pushed), back1 to back4, misc, touchpad,\n"
        "                                  tab (the second default), f, rctrl, f5 or f9\n"
        "  --quick-save-button=B, --quick-save-button2=B, --quick-load-button=B, --quick-load-button2=B   the same for quick\n"
        "                                  save (l3 and f5) and quick load (l3 and f9). One that is in both saves when it is\n"
        "                                  pressed and loads when it is held\n"
        "  --own-buttons                   the buttons of the game's own actions are these, whatever a save has: --menu-button=B,\n"
        "                                  --tools-button=B, --accept-button=B, --cancel-button=B, --role-button=B and --dash-button=B\n"
        "                                  (and each with a 2 before the =), of the PlayStation. The game's Controller Config. sets them\n"
        "  --small-map=CORNER              off (the default), upperright, upperleft, lowerright or lowerleft: a map of the\n"
        "                                  room the party walks about in, as much of it as has been seen\n"
        "  --large-map=on, --large-map=off  a button shows it large, and all rooms, and the world's (off is the default)\n"
        "  --map-button=B, --map-button2=B   the buttons for that, as for fast forward: select and none. Without a large map they\n"
        "                         hide the small one and bring it back\n"
        "  --early-world-map, --no-early-world-map   whether the world's is there before the party has the Magic Map\n"
        "  --map-look=LOOK                 of both: tiles (the game's own picture, small; the default) or flat (only the\n"
        "                                  ground one can walk on, as a shape)\n"
        "  --map-chests, --no-map-chests   whether chests that are still closed are marked on them\n"
        "  --map-people, --no-map-people   whether people and animals are marked on them\n"
        "  --map-shops=visited|all, --no-map-shops   whether inns, shops, guilds, places to save and who\n"
        "                                  reloads the ARMs are marked on them: those the party has seen, or all (off is the default)\n"
        "  --world-on-map=whole            on the map of the world all of its land; explored: only where the party has been\n"
        "  --map-trail, --no-map-trail     whether the party's last steps in the room are on them, as dots\n"
        "  --map-dark, --no-map-dark       whether the maps are there also in dark rooms, where a light shows only what is near\n"
        "  --intro, --skip-intro           with the logos, the film and the title, or straight to the choice of a save\n"
        "  --keyboard, --no-keyboard       whether the keyboard plays as well while a controller is connected\n"
        "  --achievements, --no-achievements   RetroAchievements, for who is logged in there (off is the default)\n"
        "For tests and for finding faults:\n"
        "  --no-sound       do not open the sound device\n"
        "  --wav=FILE       write the sound to a file, also without a window\n"
        "  --record=FILE    after --fast: write every picture as the screen shows it to FILE, a pipe for ffmpeg, and the sound to\n"
        "                   FILE.wav (record.c)\n"
        "  --log=KINDS      show library calls: sys,cd,gpu,snd,pad,card,win,mid,prim,dots or all (all but the last four)\n"
        "  --fast           do not wait for the clock: every run is the same, as quick as it can be\n"
        "  --screen=WxH     without a window: the size that --aspect=screen goes by\n"
        "  --windows-in-middle  the game's windows are not at the sides of a wider picture\n"
        "  --weakness-asks  with --enemy-weakness=analyzed: a \"?\" at an enemy whose weakness Analyze has not told yet\n"
        "  --second=WxH     there is a second screen of so many dots; with a window it is one more\n"
        "  --battery=N[,charging]  its battery has N per cent: for tests, on Android the system says it\n"
        "  --slow=N         drawing takes N times as long, as on a slow machine\n"
        "  --cores=N        N threads draw together, whatever the machine has: 1 to 6\n"
        "  --frames=N       stop after N frames\n"
        "  --watch=LIST     log values in memory as they change: ADDR[:SIZE],... (hexadecimal; 1, 2 or 4 bytes)\n"
        "  --poke=LIST      write values into memory: FRAME:ADDR:SIZE=VALUE,...\n"
        "  --shot=LIST      write what the screen shows as a PNG file: FRAME:FILE,...\n"
        "  --shot-vram=LIST the same for the whole video memory\n"
        "  --shot-middle=FRAME-FRAME:FILE   with --sixty: write each picture between two of a battle's, with those two beside it\n"
        "  --dump=LIST      write the console's memory to a file: FRAME:FILE,...\n"
        "  --press=LIST     press buttons: FRAME:BUTTON[*FRAMES],... (up down left right cross circle square\n"
        "                   triangle l1 l2 r1 r2 start select; l3 is one half of the menu's l3+r3;\n"
        "                   for fast forward and the maps also rstick tab f rctrl)\n"
        "  --cover=PLACES:HITS\n"
        "                   write which code of the game has run (port/tools/cover.py)\n"
        "  --twins=N        do every Nth call of each handwritten function also as the original does, and compare\n"
        "  --sound-twins    with --fast and --skip-intro: do every call of the sound library also as the original does, and compare\n"
        "  --film-twins=FILE  unpack a film of the disc (\\\\STR\\\\WAOP.STR;1) also as the original does, and compare\n"
        "  --state-test=FRAME:N[:EVERY]  with --fast: keep a save state, play N pictures, take it up, play them again and\n"
        "                   compare; again every EVERY pictures\n"
        "  --state-record=FILE   with it: write the state and what came after it to a file, and end\n"
        "  --state-replay=FRAME:FILE   take up the state of such a file, play its pictures and compare, and end\n"
        "  --state-parts    print what a save state consists of (port/stateparts.txt)\n"
        "  --achievements-server=URL   another server than theirs, on this machine only: http://127.0.0.1:PORT\n"
        "  --play=FILE[,NAME=VALUE...]  let a scripted player play (its commands: port/sys/play.c)\n" );
    exit( 1 );
}

static int ParseSize( const char *text )
{
    int w, h;

    if ( sscanf( text, "%dx%d", &w, &h ) != 2 || w < 1 || h < 1 || w > 16384 || h > 16384 ) {
        return 0;
    }
    screenW = w;
    screenH = h;
    return 1;
}

int main( int argc, char **argv )
{
    const char  *disc = NULL;
    int         i, wantWindow = Window_Possible(), packaged = Package_IsPackaged(), soundTwins = 0, checkMods = 0;

    if ( argc == 3 && !strcmp( argv[1], "--message" ) ) {
        return Window_Message( argv[2] );       // from Package_SayStop
    }
    if ( argc == 2 && !strcmp( argv[1], "--check" ) ) {
        Window_Init();
        Disc_Open( Package_FindDisc() );
        printf( "Everything is there.\n" );
        return 0;
    }
    if ( argc == 2 && !strcmp( argv[1], "--state-parts" ) ) {
        State_PrintParts();
        return 0;
    }
    windowFull = packaged;
    Settings_Init();
    for ( i = 1; i < argc; i++ ) {
        const char *a = argv[i];

        if ( !strncmp( a, "--disc=", 7 ) ) {
            disc = a + 7;
        } else if ( ( !strncmp( a, "--card1=", 8 ) || !strncmp( a, "--card2=", 8 ) ) && Card_Choose( a[6] - '1', a + 8 ) ) {
        } else if ( !strcmp( a, "--fast" ) ) {
            clockFast = 1;
        } else if ( Settings_TakeOption( a ) ) {
        } else if ( !strcmp( a, "--window" ) ) {
            wantWindow = 1;
        } else if ( !strcmp( a, "--headless" ) ) {
            wantWindow = 0;
        } else if ( !strcmp( a, "--no-mods" ) ) {
            Mods_ChooseNone();
        } else if ( !strcmp( a, "--check-mods" ) ) {
            checkMods = 1;
        } else if ( !strcmp( a, "--no-resume" ) ) {
            leaveNoResume = 1;
        } else if ( !strcmp( a, "--list-music" ) && MusicList_Choose( "" ) ) {
            wantWindow = 0;
        } else if ( !strncmp( a, "--list-music=", 13 ) && a[13] && MusicList_Choose( a + 13 ) ) {
            wantWindow = 0;
        } else if ( !strncmp( a, "--new-mod=", 10 ) && ModMaker_ChooseNew( a + 10 ) ) {
        } else if ( !strncmp( a, "--disc-files=", 13 ) && DiscFiles_Choose( a + 13 ) ) {
        } else if ( !strncmp( a, "--mod-music=", 12 ) && ModMusic_Choose( a + 12 ) ) {
        } else if ( !strcmp( a, "--no-sound" ) ) {
            soundOff = 1;
        } else if ( !strcmp( a, "--sound-twins" ) && SoundTwins_Start() ) {
            soundTwins = 1;
        } else if ( !strcmp( a, "--windows-in-middle" ) ) {
            windowsInMiddle = 1;
        } else if ( !strcmp( a, "--weakness-asks" ) ) {
            weaknessAsks = 1;
        } else if ( !strncmp( a, "--frames=", 9 ) ) {
            frameLimit = atoi( a + 9 );
        } else if ( !strncmp( a, "--screen=", 9 ) && ParseSize( a + 9 ) ) {
        } else if ( !strncmp( a, "--second=", 9 ) && Lower_ParseSize( a + 9 ) ) {
        } else if ( !strncmp( a, "--battery=", 10 ) && Lower_ParseBattery( a + 10 ) ) {
        } else if ( !strncmp( a, "--touch-screen=", 15 ) && Touch_ChooseScreen( a + 15 ) ) {
        } else if ( !strncmp( a, "--cores=", 8 ) && atoi( a + 8 ) > 0 ) {
            rowsThreads = atoi( a + 8 );
        } else if ( !strncmp( a, "--slow=", 7 ) && atoi( a + 7 ) > 0 ) {
            drawCost = atoi( a + 7 );
        } else if ( !( !strncmp( a, "--log=", 6 ) && Log_SetKinds( a + 6 ) )
                    && !( !strncmp( a, "--settings=", 11 ) && Settings_ChooseFile( a + 11 ) )
                    && !( !strncmp( a, "--wav=", 6 ) && Sound_OpenWav( a + 6 ) )
                    && !( !strncmp( a, "--record=", 9 ) && Record_Start( a + 9 ) )
                    && !( !strncmp( a, "--watch=", 8 ) && ParseWatches( a + 8 ) )
                    && !( !strncmp( a, "--poke=", 7 ) && ParsePokes( a + 7 ) )
                    && !( !strncmp( a, "--shot=", 7 ) && Screen_ParseShots( a + 7, SHOT_SCREEN ) )
                    && !( !strncmp( a, "--shot-vram=", 12 ) && Screen_ParseShots( a + 12, SHOT_VRAM ) )
                    && !( !strncmp( a, "--shot-middle=", 14 ) && MiddleTest_ParseShots( a + 14 ) )
                    && !( !strncmp( a, "--dump=", 7 ) && Screen_ParseShots( a + 7, SHOT_RAM ) )
                    && !( !strncmp( a, "--cover=", 8 ) && Cover_Start( a + 8 ) )
                    && !( !strncmp( a, "--twins=", 8 ) && Twins_Start( a + 8 ) )
                    && !( !strncmp( a, "--film-twins=", 13 ) && FilmTwins_Choose( a + 13 ) )
                    && !( !strncmp( a, "--achievements-server=", 22 ) && Achievements_ChooseServer( a + 22 ) )
                    && !( !strncmp( a, "--states=", 9 ) && StateFiles_Choose( a + 9 ) )
                    && !( !strncmp( a, "--mods=", 7 ) && Mods_ChooseFolder( a + 7 ) )
                    && !( !strncmp( a, "--mod=", 6 ) && Mods_ChooseOne( a + 6 ) )
                    && !( !strncmp( a, "--state-test=", 13 ) && StateTest_Choose( a + 13 ) )
                    && !( !strncmp( a, "--state-record=", 15 ) && StateTest_ChooseRecord( a + 15 ) )
                    && !( !strncmp( a, "--state-replay=", 15 ) && StateTest_ChooseReplay( a + 15 ) )
                    && !( !strncmp( a, "--play=", 7 ) && Play_Load( a + 7 ) )
                    && !( !strncmp( a, "--press=", 8 ) && Input_ParsePresses( a + 8 ) ) ) {
            Usage();
        }
    }

    Crash_Init();
    if ( ModMaker_WantsNew() || ModMusic_On() ) {
        Mods_Init( 1 );
        if ( ModMusic_On() ) {
            Disc_Open( disc ? disc : Package_FindDisc() );
        }
        return ModMusic_On() ? ModMusic_Run() : ModMaker_WriteNew();
    }
    if ( DiscFiles_On() ) {
        Disc_Open( disc ? disc : Package_FindDisc() );
        return DiscFiles_Run();
    }
    if ( checkMods ) {
        Mods_Init( 1 );
        Disc_Open( disc ? disc : Package_FindDisc() );
        return Mods_Print() ? 1 : 0;
    }
    if ( packaged && wantWindow ) {
        Package_Start();
    }
    Settings_Load( wantWindow );
    if ( Port_OnAndroid() ) {
        windowFull = 1;             // there is nothing else, so the menu has no line for it
    }
    StateFiles_Init( wantWindow );
    Mods_Init( wantWindow );
    if ( soundTwins && !skipIntro ) {
        fprintf( stderr, "--sound-twins needs --skip-intro: it runs the library that is in WILDARMS.EXE\n" );
        return 2;
    }
    if ( wantWindow ) {
        Crash_EndOnSignal();
    }
    Mem_Map();
    Disc_Open( disc ? disc : Package_FindDisc() );
    Clock_Init();               // for what is measured from here on; the game's time begins below
    Mods_Start();
    Module_Init();
    Card_Open();
    Rows_Threads();             // they begin here, so that every run has them, and its log, at the same moment
    Sound_Init();
    if ( wantWindow ) {
        pthread_t game;

        Window_Open();
        Clock_Init();
        Sound_OpenDevice();
        if ( pthread_create( &game, NULL, RunGame, NULL ) ) {
            Port_Stop( "no thread for the game" );
        }
        Window_Run();
    }
    Clock_Init();
    RunGame( NULL );
    return 0;
}
