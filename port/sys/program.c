// program.c -- the programs of the disc: loading one, starting it with everything as new, and changing to another
//
// The disc has three: SCUS_946.08 (the logos), OPENING.EXE (the films and the title) and WILDARMS.EXE (the game). Each
// starts the next through the BIOS, LoadExec (which loads it) or Exec (when the program has loaded it itself), and
// none ever returns. On the console a program that starts finds new variables, because its file is loaded over the old
// ones and its start-up code clears the rest. Here three kinds of memory have to be made new (port/README.md, "How one
// program follows another"):
// - the console's memory: loading does it, and ClearVariables does what the start-up code did;
// - the native variables of the game's C and of the libraries (port/psyq/, port/game/): the Makefile puts them in two
//   sections of their own, and RenewVariables brings those back to what they were at the start;
// - what stands for the hardware and the player's machine (port/sys/): it stays, as on the console. The new program's
//   library calls (ResetCallback, CdInit, SsInit, ResetGraph) bring it to a known state.
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

#define BOOT_PROGRAM        "\\EXE\\SCUS_946.08;1"
#define OPENING_PROGRAM     "\\EXE\\OPENING.EXE;1"
#define GAME_PROGRAM        "\\EXE\\WILDARMS.EXE;1"

#define BOOT_SETTINGS       0x80011018u     // bootSettings_t: what one program tells the next

// Vertical blanks the console takes, more or less: to read a program with its first files, and to start with the logo
// of its own.
#define READ_BLANKS         120
#define RESET_BLANKS        900

static jmp_buf          nextProgram;
static unsigned         programEntry;       // of the program that is about to start
static const char       *programName;       // the module that runs: "boot", "opening" or "main"
static int              programCount;

int                     skipIntro;

/* ===== Making everything new ===== */

// the native variables of the game and the libraries (port/Makefile, RENAME_DATA); the linker gives the places
extern char     __start_program_data[], __stop_program_data[], __start_program_bss[], __stop_program_bss[];
static char     *startData;                 // what program_data holds before any of it has run

static void KeepVariables( void )
{
    size_t size = __stop_program_data - __start_program_data;

    startData = malloc( size );
    memcpy( startData, __start_program_data, size );
}

// What Program_Memory gives. A place in the program, not one from the system: that would be another one in each run, and some
// functions of the game read addresses that earlier calls have left on the stack (Port_Apart).
#define LARGE_SIZE          0xF00000

static char             large[LARGE_SIZE] __attribute__(( aligned( 16 ) ));
static unsigned         largeUsed;

void *Program_Memory( unsigned size )
{
    unsigned at = largeUsed;

    if ( size > sizeof( large ) - at ) {
        Port_Stop( "no room for %u bytes: LARGE_SIZE has %u, and %u are taken", size, (unsigned)sizeof( large ), at );
    }
    largeUsed = ( at + size + 15 ) & ~15;
    return large + at;
}

void Port_BadTag( const void *address )
{
    Port_Stop( "a primitive or a list at %p cannot be in a list: a tag has 24 bits, so it has to lie below 16 MB (port/README.md, 3)", address );
}

static void RenewVariables( void )
{
    // the sound's thread may be in the sequencer, whose variables these are
    Sound_Lock();
    Sound_SetTick( NULL );
    memcpy( __start_program_data, startData, __stop_program_data - __start_program_data );
    memset( __start_program_bss, 0, __stop_program_bss - __start_program_bss );
    memset( large, 0, largeUsed );
    largeUsed = 0;
    Sound_Unlock();
}

static void ClearVariables( unsigned from, unsigned to )
{
    if ( to < from || !Mem_IsRam( (void *)from, to - from ) ) {
        Port_Stop( "the variables of the program do not lie in memory: 0x%08X to 0x%08X", from, to );
    }
    memset( (void *)from, 0, to - from );
}

/* ===== Loading and starting ===== */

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

// The console needs seconds to read a program, and the player lets go of the buttons that asked for it. Here the next
// program would find them still held, and the ones that lead back to the title are the same that there start the
// console again. So the screen stays black until they are free, or as long as the console would take.
static void WaitForButtons( int blanks )
{
    static const displayArea_t dark;

    Clock_SetSpeed( 1 );
    for ( ; blanks > 0 && Input_Buttons( 0 ); blanks-- ) {
        Screen_SetDisplay( &dark );
        Clock_WaitVBlank();
        Screen_VBlank( 0 );
        Port_FrameDrawn();
    }
}

#ifdef __wasm__
// There are no frames to follow there, so main's calls of VSync say it themselves: port/tools/wasmtool.c puts a call of this before each.
static int              isFromLoop;

void Program_CallsVSync( void )
{
    isFromLoop = 1;
}

int Program_IsInLoop( const void *frame )
{
    int is = isFromLoop;

    isFromLoop = 0;
    return is && !strcmp( Program_Name(), "main" );
}

#define KEEP_FRAME()
#else
#define KEEP_FRAME()    programFrame = __builtin_frame_address( 0 )

static const void       *programFrame;      // RunProgram's, on the game's stack
#endif

static void RunProgram( void )
{
    KEEP_FRAME();
    ( (void (*)( void ))programEntry )();
    Port_Stop( "the program %s returned", programName );
}

const char *Program_Name( void )
{
    return programName ? programName : "";
}

int Program_Count( void )
{
    return programCount;
}

int Program_IsPlayed( void )
{
    const unsigned char *attract = (const unsigned char *)BOOT_SETTINGS + 3;

    return !strcmp( Program_Name(), "main" ) && !*attract;
}

#ifndef __wasm__
// frame: of a function of ours that has been called with the frame pointer in use. Whether WILDARMS.EXE's main() has called it, and
// nobody else: a frame begins with the address of its caller's.
int Program_IsInLoop( const void *frame )
{
    const void *const *caller = *(const void *const *const *)frame;

    return !strcmp( Program_Name(), "main" ) && *caller == programFrame;
}
#endif

int Program_IsEntry( unsigned entry )
{
    unsigned from, to;

    return Module_ProgramAt( entry, &from, &to ) != NULL;
}

void Program_StartLoaded( unsigned entry )
{
    WaitForButtons( READ_BLANKS );
    zoomFiner = 0;                      // that was for the field (port/game/zoom.c)
    programEntry = entry;
    longjmp( nextProgram, 1 );
}

void Program_StartFile( const char *path )
{
    Program_StartLoaded( LoadProgram( path ) );
}

// What the BIOS does when a program jumps to its beginning: it starts the disc again.
static void Reset( void )
{
    Log_Print( LOG_SYS, "the console is reset" );
    WaitForButtons( RESET_BLANKS );
    Program_StartFile( BOOT_PROGRAM );
}

/* ===== The start-up program's work, without the logos ===== */

// its data in its file, at the addresses the matching build gives them
#define BOOT_DIRS           0x80011430u     // char *bootDirs[]
#define BOOT_EXTS           0x80011478u     // char *bootExts[]
#define BOOT_FILES          0x800114B0u     // bootFile_t bootFiles[]
// what it fills in for the next program, below every program's own memory: BOOT_SETTINGS (above), and
#define FILE_LOCS           0x80011020u     // the disc position of every file id

static int Bcd( int n )
{
    return n / 10 << 4 | n % 10;
}

// For --skip-intro: finds every file of the list on the disc, as SCUS_946.08 does while it shows the logos. The list,
// with the names, is read from the program itself.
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

/* ===== One program after another ===== */

void Program_StartGame( void )
{
    DoBootWork();
    Program_StartFile( GAME_PROGRAM );
}

void Program_RunAll( void )
{
    unsigned from, to;

    KeepVariables();
    State_Init();
    if ( FilmTwins_On() ) {
        LoadProgram( OPENING_PROGRAM );         // for its tables
        FilmTwins_Run();
    }
    Module_WriteJump( (unsigned char *)BIOS_RESET, (unsigned)Reset );
    if ( skipIntro ) {
        DoBootWork();
        programEntry = LoadProgram( GAME_PROGRAM );
    } else {
        programEntry = LoadProgram( BOOT_PROGRAM );
    }
    if ( MusicList_On() ) {
        programName = "main";
        Port_CallOnStack( MusicList_Run, gameStackEnd );
    }
    setjmp( nextProgram );                  // Program_StartLoaded comes back here, off the last program's stack

    programName = Module_ProgramAt( programEntry, &from, &to );
    if ( !programName ) {
        Port_Stop( "no program of the port starts at 0x%08X", programEntry );
    }
    programCount++;
    Log_Always( "program %d: %s", programCount, programName );
    RenewVariables();
    ClearVariables( from, to );
    Port_CallOnStack( RunProgram, gameStackEnd );
}

void Port_Apart( void (*function)( void ) )
{
    static unsigned stack[16384] __attribute__(( aligned( 16 ) ));
    static int      busy;

    if ( busy ) {
        function();
        return;
    }
    busy = 1;
    Port_CallOnStack( function, stack + sizeof( stack ) / sizeof( *stack ) );
    busy = 0;
}
