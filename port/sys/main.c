// main.c -- the start: options, the console's memory, and what the start-up program leaves for the game
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <pthread.h>
#include "port.h"

#define GAME_STACK_SIZE     0x80000

// boot's data in its program file (SCUS_946.08), at the addresses the matching build gives them
#define BOOT_PROGRAM        "\\EXE\\SCUS_946.08;1"
#define BOOT_DIRS           0x80011430u     // char *bootDirs[]
#define BOOT_EXTS           0x80011478u     // char *bootExts[]
#define BOOT_FILES          0x800114B0u     // bootFile_t bootFiles[]
// what boot fills in for the next program, below every program's own memory
#define BOOT_SETTINGS       0x80011018u     // bootSettings_t
#define FILE_LOCS           0x80011020u     // the disc position of every file id

#define GAME_PROGRAM        "\\EXE\\WILDARMS.EXE;1"

// Below 16 MB (port/README.md, 3); context.S switches to it.
static unsigned char    gameStack[GAME_STACK_SIZE] __attribute__(( aligned( 16 ) ));

int                     frameCount;
static int              frameLimit;

static jmp_buf          nextProgram;
static char             programPath[128];
static void             (*programEntry)( void );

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

void Port_FrameDrawn( unsigned microseconds )
{
    frameCount++;
    drawTotal += microseconds;
    if ( microseconds > drawMost ) {
        drawMost = microseconds;
        drawMostAt = frameCount;
    }
    Screen_TakeShots();
    CheckWatches();
    DoPokes();
    Play_Frame();
    if ( frameLimit && frameCount >= frameLimit ) {
        Port_Exit( 0 );
    }
}

/* ===== Programs ===== */

// Loads a program file the way the BIOS does and returns its entry.
static unsigned LoadProgram( const char *path )
{
    unsigned char   header[SECTOR_BYTES];
    unsigned        entry, addr, size, clearAddr, clearSize;
    int             sector, fileSize;

    if ( !Disc_FindFile( path, &sector, &fileSize ) ) {
        Port_Stop( "there is no program %s on the disc", path );
    }
    Disc_ReadSector( sector, header );
    if ( memcmp( header, "PS-X EXE", 8 ) ) {
        Port_Stop( "%s is no program", path );
    }
    entry = *(unsigned *)&header[0x10];
    addr = *(unsigned *)&header[0x18];
    size = *(unsigned *)&header[0x1C];
    clearAddr = *(unsigned *)&header[0x28];
    clearSize = *(unsigned *)&header[0x2C];
    if ( !Mem_IsRam( (void *)addr, size ) || ( clearSize && !Mem_IsRam( (void *)clearAddr, clearSize ) ) ) {
        Port_Stop( "%s does not fit in memory: 0x%X bytes at 0x%08X", path, size, addr );
    }
    Log_Print( LOG_SYS, "%s: 0x%X bytes at 0x%08X, entry 0x%08X", path, size, addr, entry );
    for ( ; size >= SECTOR_BYTES; size -= SECTOR_BYTES, addr += SECTOR_BYTES ) {
        Disc_ReadSector( ++sector, (void *)addr );
    }
    if ( clearSize ) {
        memset( (void *)clearAddr, 0, clearSize );
    }
    return entry;
}

static void RunProgram( void )
{
    programEntry();
    Port_Stop( "the program %s returned", programPath );
}

void Port_StartProgram( const char *path )
{
    snprintf( programPath, sizeof( programPath ), "%s", path );
    longjmp( nextProgram, 1 );
}

/* ===== The start-up program's work ===== */

static int Bcd( int n )
{
    return n / 10 << 4 | n % 10;
}

// SCUS_946.08 shows the logos and meanwhile finds every file of its list on the disc; the port does only the second
// part (step 6 brings the logos). The list, with the names, is read from the program itself.
static void DoBootWork( void )
{
    static const unsigned char  settings[8] = {
        0xD8,                           // sysFlags: SYSF_FILES, SYSF_CD, SYSF_CARD_SCREEN and 0x8
        2,                              // map
        3,                              // sndFlags: effects and music
        0, 1, 0, 0, 0                   // attract, cdAudio, debug, ending, demo
    };
    const struct { signed char dir, ext; unsigned short onDemo; const char *name; } *file;
    char *const     *dirs = (char *const *)BOOT_DIRS;
    char *const     *exts = (char *const *)BOOT_EXTS;
    unsigned char   *loc = (unsigned char *)FILE_LOCS;
    int             count = 0, missing = 0;

    LoadProgram( BOOT_PROGRAM );
    for ( file = (const void *)BOOT_FILES; file->dir >= 0; file++, loc += 4 ) {
        char    path[128];
        int     sector, size;

        memset( loc, 0, 4 );
        if ( file->dir == 0 ) {
            continue;
        }
        snprintf( path, sizeof( path ), "%s%s%s;1", dirs[file->dir], file->name, exts[file->ext] );
        if ( Disc_FindFile( path, &sector, &size ) ) {
            loc[0] = Bcd( ( sector + 150 ) / 4500 );
            loc[1] = Bcd( ( sector + 150 ) / 75 % 60 );
            loc[2] = Bcd( ( sector + 150 ) % 75 );
            count++;
        } else {
            Log_Print( LOG_SYS, "boot: %s is not on the disc", path );
            missing++;
        }
    }
    memset( loc, 0xFF, 4 );
    memcpy( (void *)BOOT_SETTINGS, settings, sizeof( settings ) );
    Log_Print( LOG_SYS, "boot: %d files found, %d missing", count, missing );
}

// Runs one program after another, on the program's first thread or, with a window, on one of its own.
static void *RunGame( void *unused )
{
    Crash_InitThread();
    DoBootWork();
    strcpy( programPath, GAME_PROGRAM );
    setjmp( nextProgram );              // Port_StartProgram comes back here

    programEntry = (void (*)( void ))LoadProgram( programPath );
    if ( !Module_IsNative( (unsigned)programEntry ) ) {
        Port_Stop( "%s is not in the port yet", programPath );
    }
    Port_CallOnStack( RunProgram, gameStack + sizeof( gameStack ) );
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
        "  --window         a window (the default when there is a display); F11 or Alt+Enter: full screen,\n"
        "                   F10: scale by whole numbers\n"
        "  --headless       no window\n"
        "  --fullscreen     start on the full screen (the default in a package; --no-fullscreen: a window)\n"
        "  --keyboard       the keyboard plays as well while a controller is connected\n"
        "  --scale=whole    scale by whole numbers only (default: --scale=fit)\n"
        "  --no-sound       do not open the sound device\n"
        "  --wav=FILE       write the sound to a file, also without a window\n"
        "  --no-dither      leave the console's dot pattern in smooth colours out\n"
        "  --log=KINDS      show library calls: sys,cd,gpu,snd,pad,card,prim or all (all but prim)\n"
        "  --fast           do not wait for the clock: every run is the same, as quick as it can be\n"
        "  --frames=N       stop after N frames\n"
        "  --watch=LIST     log values in memory as they change: ADDR[:SIZE],... (hexadecimal; 1, 2 or 4 bytes)\n"
        "  --poke=LIST      write values into memory: FRAME:ADDR:SIZE=VALUE,...\n"
        "  --shot=LIST      write what the screen shows as a PNG file: FRAME:FILE,...\n"
        "  --shot-vram=LIST the same for the whole video memory\n"
        "  --dump=LIST      write the console's memory to a file: FRAME:FILE,...\n"
        "  --press=LIST     press buttons: FRAME:BUTTON[*FRAMES],... (up down left right cross circle square\n"
        "                   triangle l1 l2 r1 r2 start select)\n"
        "  --cover=PLACES:HITS\n"
        "                   write which code of the game has run (port/tools/cover.py)\n"
        "  --twins=N        do every Nth call of each handwritten function also as the original does, and compare\n"
        "  --sound-twins    with --fast: do every call of the sound library also as the original does, and compare\n"
        "  --play=FILE[,NAME=VALUE...]  let a scripted player play (its commands: port/sys/play.c)\n" );
    exit( 1 );
}

int main( int argc, char **argv )
{
    const char  *disc = NULL;
    int         i, wantWindow = Window_Possible(), packaged = Package_IsPackaged();

    if ( argc == 3 && !strcmp( argv[1], "--message" ) ) {
        return Window_Message( argv[2] );       // from Package_SayStop
    }
    windowFull = packaged;
    for ( i = 1; i < argc; i++ ) {
        const char *a = argv[i];

        if ( !strncmp( a, "--disc=", 7 ) ) {
            disc = a + 7;
        } else if ( ( !strncmp( a, "--card1=", 8 ) || !strncmp( a, "--card2=", 8 ) ) && Card_Choose( a[6] - '1', a + 8 ) ) {
        } else if ( !strcmp( a, "--fast" ) ) {
            clockFast = 1;
        } else if ( !strcmp( a, "--window" ) ) {
            wantWindow = 1;
        } else if ( !strcmp( a, "--headless" ) ) {
            wantWindow = 0;
        } else if ( !strcmp( a, "--fullscreen" ) ) {
            windowFull = 1;
        } else if ( !strcmp( a, "--no-fullscreen" ) ) {
            windowFull = 0;
        } else if ( !strcmp( a, "--keyboard" ) ) {
            windowKeyboard = 1;
        } else if ( !strcmp( a, "--no-sound" ) ) {
            soundOff = 1;
        } else if ( !strcmp( a, "--sound-twins" ) && SoundTwins_Start() ) {
        } else if ( !strcmp( a, "--no-dither" ) ) {
            noDither = 1;
        } else if ( !strcmp( a, "--scale=whole" ) || !strcmp( a, "--scale=fit" ) ) {
            windowWhole = a[8] == 'w';
        } else if ( !strncmp( a, "--frames=", 9 ) ) {
            frameLimit = atoi( a + 9 );
        } else if ( !( !strncmp( a, "--log=", 6 ) && Log_SetKinds( a + 6 ) )
                    && !( !strncmp( a, "--wav=", 6 ) && Sound_OpenWav( a + 6 ) )
                    && !( !strncmp( a, "--watch=", 8 ) && ParseWatches( a + 8 ) )
                    && !( !strncmp( a, "--poke=", 7 ) && ParsePokes( a + 7 ) )
                    && !( !strncmp( a, "--shot=", 7 ) && Screen_ParseShots( a + 7, SHOT_SCREEN ) )
                    && !( !strncmp( a, "--shot-vram=", 12 ) && Screen_ParseShots( a + 12, SHOT_VRAM ) )
                    && !( !strncmp( a, "--dump=", 7 ) && Screen_ParseShots( a + 7, SHOT_RAM ) )
                    && !( !strncmp( a, "--cover=", 8 ) && Cover_Start( a + 8 ) )
                    && !( !strncmp( a, "--twins=", 8 ) && Twins_Start( a + 8 ) )
                    && !( !strncmp( a, "--play=", 7 ) && Play_Load( a + 7 ) )
                    && !( !strncmp( a, "--press=", 8 ) && Input_ParsePresses( a + 8 ) ) ) {
            Usage();
        }
    }

    Crash_Init();
    if ( packaged && wantWindow ) {
        Package_Start();
    }
    Mem_Map();
    Disc_Open( disc ? disc : Package_FindDisc() );
    Module_Init();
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
