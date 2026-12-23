// port.h -- what the parts of the port give each other
//
// Included by port/sys/ (host headers) and by port/psyq/ (the SDK's headers), so it names no type of either.
#ifndef PORT_PORT_H
#define PORT_PORT_H

/* ===== Memory (memory.c) ===== */

// the console's memory, mapped at the console's addresses
#define RAM_BASE            0x80000000u
#define RAM_SIZE            0x200000u
#define SCRATCH_BASE        0x1F800000u
#define SCRATCH_SIZE        0x400u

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
    LOG_PRIM,               // every primitive drawn: a lot
    LOG_COUNT
} logKind_t;

int  Log_SetKinds( const char *list );              // "cd,gpu" or "all"; 0 when a name is unknown
int  Log_On( logKind_t kind );
void Log_Print( logKind_t kind, const char *format, ... ) __attribute__(( format( printf, 2, 3 ) ));
void Log_Always( const char *format, ... ) __attribute__(( format( printf, 1, 2 ) ));

// Stops the program with a message and the calls that led to it.
void Port_Stop( const char *format, ... ) __attribute__(( noreturn, format( printf, 1, 2 ) ));
void Port_MissingFunction( const char *name ) __attribute__(( noreturn ));
// A function that only pretends: said once, the first time, whatever is logged. The list is printed at the end.
void Port_Stub( const char *name, const char *what );
void Port_Exit( int code ) __attribute__(( noreturn ));     // the normal end: prints the totals

/* ===== Faults (crash.c) ===== */

void Crash_Init( void );
void Crash_PrintCalls( void );                      // who called whom, up to here

/* ===== The game's functions (modules.c) ===== */

// Writes jumps to the native functions over the MIPS functions in a sector just read.
void Module_Init( void );
void Module_PatchSector( int sector, unsigned char *data );
int  Module_IsNative( unsigned addr );              // whether a jump to a native function is at addr
const char *Module_FunctionAt( unsigned addr );     // the name of the MIPS function that starts at addr, or 0

/* ===== The disc (disc.c) ===== */

#define SECTOR_BYTES         2048

void Disc_Open( const char *path );
int  Disc_FindFile( const char *name, int *sector, int *size );     // "\\DIR\\NAME.EXT;1"; 0 when it is not there
const char *Disc_FileAt( int sector, int *first );  // the file a sector belongs to
void Disc_ReadSector( int sector, void *data );     // its 2048 bytes, native jumps written in

/* ===== Time (clock.c) ===== */

#define LINES_PER_FRAME     263

extern int  clockFast;                              // --fast: a vertical blank passes only when the game waits for it

void Clock_Init( void );
int  Clock_VBlanks( void );                         // vertical blanks since the start
int  Clock_Lines( void );                           // horizontal blanks since the start
void Clock_WaitVBlank( void );                      // returns after the next one

/* ===== Input (input.c) ===== */

// the controller's buttons, a set bit is held (PAD_ in input.c)
int  Input_ParsePresses( const char *list );        // --press=FRAME:BUTTON[*FRAMES],...; 0 when it is wrong
unsigned Input_Buttons( int port );

/* ===== The start (main.c, context.S) ===== */

extern int  frameCount;                             // frames drawn (DrawOTag)

void Port_FrameDrawn( void );                       // counts a frame; ends the run after --frames
// Leaves the running program for good and starts another one from the disc.
void Port_StartProgram( const char *path ) __attribute__(( noreturn ));
void Port_CallOnStack( void (*function)( void ), void *top );

#endif
