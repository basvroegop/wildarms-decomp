// crash.c -- for Windows, in place of port/sys/crash.c: what happened when the program faults, by name, and how it is told
// to end
//
// Windows calls OnFault for every fault in the program, first of all handlers. It gives the ones of port/sys/ that settle
// a fault (reads through NULL, breakpoints of tests) the registers as Linux would, and puts theirs back.
#include <windows.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>
#include "../port.h"

/* ===== Names ===== */

extern const char   __ImageBase[];  // the program in memory; the linker gives the place

static const IMAGE_NT_HEADERS *ProgramHeaders( void )
{
    return (const IMAGE_NT_HEADERS *)( __ImageBase + ( (const IMAGE_DOS_HEADER *)__ImageBase )->e_lfanew );
}

static int InProgram( unsigned addr )
{
    return addr - (unsigned)__ImageBase < ProgramHeaders()->OptionalHeader.SizeOfImage;
}

typedef struct {
    unsigned    addr;
    const char  *name;
} symbol_t;

static symbol_t *symbols;           // the functions, in the order of their addresses
static int      symbolCount;

static int CompareSymbols( const void *a, const void *b )
{
    unsigned x = ( (const symbol_t *)a )->addr, y = ( (const symbol_t *)b )->addr;

    return x < y ? -1 : x > y;
}

// The program's own symbol table, which is only in its file.
static void LoadSymbols( void )
{
    const IMAGE_FILE_HEADER     *header = &ProgramHeaders()->FileHeader;
    const IMAGE_SECTION_HEADER  *section = IMAGE_FIRST_SECTION( ProgramHeaders() );
    char                        path[MAX_PATH * 3];
    char                        *table, *texts;
    unsigned                    i, size, count = header->NumberOfSymbols;
    FILE                        *file;

    GetModuleFileNameA( NULL, path, sizeof( path ) );
    file = count ? fopen( path, "rb" ) : NULL;
    if ( !file ) {
        return;
    }
    fseek( file, 0, SEEK_END );
    size = ftell( file ) - header->PointerToSymbolTable;
    fseek( file, header->PointerToSymbolTable, SEEK_SET );
    table = calloc( 1, size + 1 );
    symbols = malloc( count * sizeof( *symbols ) );
    if ( table && symbols && fread( table, 1, size, file ) == size ) {
        texts = table + count * IMAGE_SIZEOF_SYMBOL;        // the names of more than 8 letters
        for ( i = 0; i < count; i++ ) {
            const IMAGE_SYMBOL  *s = (const IMAGE_SYMBOL *)( table + i * IMAGE_SIZEOF_SYMBOL );
            int                 where = s->SectionNumber;

            if ( where > 0 && where <= header->NumberOfSections && ( section[where - 1].Characteristics & IMAGE_SCN_CNT_CODE )
                 && ( s->StorageClass == IMAGE_SYM_CLASS_EXTERNAL || s->StorageClass == IMAGE_SYM_CLASS_STATIC ) ) {
                char        text[9] = "";
                const char  *name = texts + s->N.Name.Long;

                if ( s->N.Name.Short ) {
                    memcpy( text, s->N.ShortName, 8 );
                    name = _strdup( text );
                }
                if ( *name == '_' ) {                       // others are the names of sections
                    symbols[symbolCount].addr = (unsigned)__ImageBase + section[where - 1].VirtualAddress + s->Value;
                    symbols[symbolCount++].name = name + 1;
                }
            }
            i += s->NumberOfAuxSymbols;
        }
        qsort( symbols, symbolCount, sizeof( *symbols ), CompareSymbols );
    }
    fclose( file );
}

void Crash_PrintPlace( unsigned addr )
{
    const char  *name = Module_FunctionAt( addr );
    HMODULE     module;
    int         i;

    if ( name ) {
        fprintf( stderr, "    0x%08X  %s (the MIPS function, no native version)\n", addr, name );
        return;
    }
    if ( InProgram( addr ) ) {
        if ( !symbols ) {
            LoadSymbols();
        }
        for ( i = symbolCount - 1; i > 0 && symbols[i].addr > addr; i-- ) {
        }
        if ( i >= 0 && symbols[i].addr <= addr ) {
            fprintf( stderr, "    0x%08X  %s + 0x%X\n", addr, symbols[i].name, addr - symbols[i].addr );
            return;
        }
    } else if ( GetModuleHandleExA( GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                    (const char *)addr, &module ) ) {
        char path[MAX_PATH * 3];

        GetModuleFileNameA( module, path, sizeof( path ) );
        name = strrchr( path, '\\' );
        fprintf( stderr, "    0x%08X  %s + 0x%X\n", addr, name ? name + 1 : path, addr - (unsigned)module );
        return;
    }
    fprintf( stderr, "    0x%08X\n", addr );
}

/* ===== The calls ===== */

// Follows the frame pointers, which everything of the port and the game keeps.
static void PrintFrames( const unsigned *frame )
{
    MEMORY_BASIC_INFORMATION    info;
    int                         depth;

    for ( depth = 0; depth < 32; depth++ ) {
        const unsigned *next;

        if ( ( (unsigned)frame & 3 ) || !VirtualQuery( frame, &info, sizeof( info ) ) || info.State != MEM_COMMIT
             || ( info.Protect & ( PAGE_NOACCESS | PAGE_GUARD ) ) || !frame[1] ) {
            break;
        }
        Crash_PrintPlace( frame[1] );
        next = (const unsigned *)frame[0];
        if ( next <= frame || (unsigned)next - (unsigned)frame > 0x100000 ) {
            break;
        }
        frame = next;
    }
}

void Crash_PrintCalls( void )
{
    PrintFrames( __builtin_frame_address( 0 ) );
}

/* ===== Faults ===== */

static int NumberOf( unsigned code )        // the signal Linux would send, 0 for what is no fault
{
    switch ( code ) {
    case EXCEPTION_ACCESS_VIOLATION:
    case EXCEPTION_IN_PAGE_ERROR:
    case EXCEPTION_STACK_OVERFLOW:
        return SIGSEGV;
    case EXCEPTION_ILLEGAL_INSTRUCTION:
    case EXCEPTION_PRIV_INSTRUCTION:
        return SIGILL;
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
    case EXCEPTION_INT_OVERFLOW:
        return SIGFPE;
    case EXCEPTION_BREAKPOINT:
    case EXCEPTION_SINGLE_STEP:
        return SIGTRAP;
    }
    return 0;
}

static const char *NameOf( int number )
{
    return number == SIGSEGV ? "Segmentation fault" : number == SIGILL ? "Illegal instruction"
           : number == SIGFPE ? "Division by zero" : "Breakpoint";
}

static void ToLinux( const EXCEPTION_RECORD *fault, const CONTEXT *from, greg_t *to )
{
    int breakpoint = fault->ExceptionCode == EXCEPTION_BREAKPOINT;
    int memory = fault->ExceptionCode == EXCEPTION_ACCESS_VIOLATION;

    to[REG_EDI] = from->Edi;
    to[REG_ESI] = from->Esi;
    to[REG_EBP] = from->Ebp;
    to[REG_ESP] = from->Esp;
    to[REG_EBX] = from->Ebx;
    to[REG_EDX] = from->Edx;
    to[REG_ECX] = from->Ecx;
    to[REG_EAX] = from->Eax;
    to[REG_EFL] = from->EFlags;
    to[REG_EIP] = from->Eip + breakpoint;       // Windows gives the place of the breakpoint, Linux the one after it
    to[REG_TRAPNO] = breakpoint ? 3 : memory ? 14 : 1;
    to[REG_ERR] = !memory ? 0 : fault->ExceptionInformation[0] == 1 ? 2 : fault->ExceptionInformation[0] == 8 ? 0x10 : 0;
}

static void FromLinux( const greg_t *from, CONTEXT *to )
{
    to->Edi = from[REG_EDI];
    to->Esi = from[REG_ESI];
    to->Ebp = from[REG_EBP];
    to->Esp = from[REG_ESP];
    to->Ebx = from[REG_EBX];
    to->Edx = from[REG_EDX];
    to->Ecx = from[REG_ECX];
    to->Eax = from[REG_EAX];
    to->EFlags = from[REG_EFL];
    to->Eip = from[REG_EIP];
}

static void Stop( int number, unsigned addr, const CONTEXT *regs )
{
    static LONG stopping;

    if ( InterlockedExchange( &stopping, 1 ) ) {
        _exit( 3 );                             // a fault in here
    }
    fprintf( stderr, "[%5d] STOP %s", frameCount, NameOf( number ) );
    if ( number == SIGSEGV ) {
        fprintf( stderr, " at address 0x%08X", addr );
    }
    fprintf( stderr, ", in\n" );
    Crash_PrintPlace( regs->Eip );
    // a jump to an address that is no code: the caller's address is on top of the stack
    if ( addr == regs->Eip && !InProgram( regs->Eip ) ) {
        Crash_PrintPlace( *(unsigned *)regs->Esp );
    }
    PrintFrames( (const unsigned *)regs->Ebp );
    Cover_Write();
    Package_SayStop( "The program has stopped because of a fault in it." );
    _exit( 3 );
}

// Faults inside Windows and its drivers are often expected there and settled by them, so those go on to their own handlers,
// unless it is the game's thread that runs: its stack is in the program, where Windows does not look for handlers.
static LONG CALLBACK OnFault( EXCEPTION_POINTERS *fault )
{
    CONTEXT         *regs = fault->ContextRecord;
    int             number = NumberOf( fault->ExceptionRecord->ExceptionCode );
    unsigned        addr = number == SIGSEGV ? fault->ExceptionRecord->ExceptionInformation[1] : 0;
    ucontext_t      context;
    HMODULE         module;

    if ( !number ) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    if ( !InProgram( regs->Eip ) && !InProgram( regs->Esp )
         && GetModuleHandleExA( GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                (const char *)regs->Eip, &module ) ) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    ToLinux( fault->ExceptionRecord, regs, context.uc_mcontext.gregs );
    if ( Cover_OnSignal( number, &context ) || Twins_OnSignal( number, &context ) || SoundTwins_OnSignal( number, &context )
            || LowMem_OnSignal( number, addr, &context ) ) {
        FromLinux( context.uc_mcontext.gregs, regs );
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    Stop( number, addr, regs );
    return EXCEPTION_CONTINUE_SEARCH;
}

// One that nobody has settled.
static LONG WINAPI OnLostFault( EXCEPTION_POINTERS *fault )
{
    const EXCEPTION_RECORD  *record = fault->ExceptionRecord;
    int                     number = NumberOf( record->ExceptionCode );

    Log_Always( "exception 0x%08lX", record->ExceptionCode );
    Stop( number ? number : SIGSEGV, record->NumberParameters > 1 ? record->ExceptionInformation[1] : 0, fault->ContextRecord );
    return EXCEPTION_CONTINUE_SEARCH;
}

void Crash_InitThread( void )
{
    // Windows calls OnFault on the stack the fault was on
}

void Crash_Init( void )
{
    AddVectoredExceptionHandler( 1, OnFault );
    SetUnhandledExceptionFilter( OnLostFault );
    SetErrorMode( SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX );
}

/* ===== Told to end ===== */

// Ctrl+C or the end of the terminal the program was started from; Windows calls it on a thread of its own. The window has its
// own ways (SDL_QUIT), also for the end of the session.
static BOOL WINAPI OnConsole( DWORD what )
{
    Log_Always( "told to end by the terminal" );
    Port_Exit( 0 );
}

void Crash_EndOnSignal( void )
{
    SetConsoleCtrlHandler( OnConsole, TRUE );
}
