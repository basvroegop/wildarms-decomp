// soundtwins.c -- runs the original's sound library beside the port's: --sound-twins
//
// Every call of the game's sound driver and every tick of the sequencer is done twice: once by the original library
// (main's psyq/libsnd and libspu) in the interpreter of mips.c, once by port/psyq/. The original keeps its variables where
// it had them in the console's memory, which the port leaves alone, and writes to a copy of the sound chip's registers.
// After every call those must be what the port has written to its own chip; both read the envelopes of the port's chip,
// so they choose the same voices for as long as they agree.
#define _GNU_SOURCE
#include <signal.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include "port.h"
#include "mips.h"

#define BREAKPOINT      0xCC
#define TRAP_BREAKPOINT 3
#define MAX_ARGS        7
#define CHIP            0x1F801C00u         // the registers' address on the console
#define OTHER_CHIPS     0x1F800000u         // 64 KB in which the rest of its hardware lies
#define MOST_REPORTS    20

typedef enum { GIVES_NOTHING, GIVES_NUMBER } gives_t;

#define TWIN( name, gives )     { #name, psx_##name, gives, 0, 0, 0, 0 }
#define DECLARE( name )         extern void psx_##name( void );

DECLARE( SsInit ) DECLARE( SsStart ) DECLARE( SsEnd ) DECLARE( SsQuit ) DECLARE( SsSetTickMode ) DECLARE( SsSetTableSize )
DECLARE( SsSetMVol ) DECLARE( SsSetMono ) DECLARE( SsSetStereo ) DECLARE( SsSetSerialAttr ) DECLARE( SsSetSerialVol )
DECLARE( SsUtReverbOn ) DECLARE( SsUtSetReverbType ) DECLARE( SsUtSetReverbDepth ) DECLARE( SpuClearReverbWorkArea )
DECLARE( SsVabOpenHead ) DECLARE( SsVabTransBody ) DECLARE( SsVabClose ) DECLARE( SsUtGetVagAtr ) DECLARE( SsUtSetVagAtr )
DECLARE( SsSeqOpen ) DECLARE( SsSeqClose ) DECLARE( SsSeqPlay ) DECLARE( SsSeqStop ) DECLARE( SsSeqSetVol )
DECLARE( SsUtKeyOn ) DECLARE( SsUtKeyOff ) DECLARE( SsUtAllKeyOff ) DECLARE( SsSeqCalledTbyT )

static struct {
    const char      *name;
    void            (*native)( void );
    gives_t         gives;
    unsigned        mips;
    unsigned char   byte;                   // the native function's first
    int             calls, wrong;
} twins[] = {
    TWIN( SsInit, GIVES_NOTHING ), TWIN( SsStart, GIVES_NOTHING ), TWIN( SsEnd, GIVES_NOTHING ),
    TWIN( SsQuit, GIVES_NOTHING ), TWIN( SsSetTickMode, GIVES_NOTHING ), TWIN( SsSetTableSize, GIVES_NOTHING ),
    TWIN( SsSetMVol, GIVES_NOTHING ), TWIN( SsSetMono, GIVES_NOTHING ), TWIN( SsSetStereo, GIVES_NOTHING ),
    TWIN( SsSetSerialAttr, GIVES_NOTHING ), TWIN( SsSetSerialVol, GIVES_NOTHING ), TWIN( SsUtReverbOn, GIVES_NOTHING ),
    TWIN( SsUtSetReverbType, GIVES_NUMBER ), TWIN( SsUtSetReverbDepth, GIVES_NOTHING ),
    TWIN( SpuClearReverbWorkArea, GIVES_NUMBER ), TWIN( SsVabOpenHead, GIVES_NUMBER ), TWIN( SsVabTransBody, GIVES_NUMBER ),
    TWIN( SsVabClose, GIVES_NOTHING ), TWIN( SsUtGetVagAtr, GIVES_NUMBER ), TWIN( SsUtSetVagAtr, GIVES_NUMBER ),
    TWIN( SsSeqOpen, GIVES_NUMBER ), TWIN( SsSeqClose, GIVES_NOTHING ), TWIN( SsSeqPlay, GIVES_NOTHING ),
    TWIN( SsSeqStop, GIVES_NOTHING ), TWIN( SsSeqSetVol, GIVES_NOTHING ), TWIN( SsUtKeyOn, GIVES_NUMBER ),
    TWIN( SsUtKeyOff, GIVES_NUMBER ), TWIN( SsUtAllKeyOff, GIVES_NOTHING ), TWIN( SsSeqCalledTbyT, GIVES_NOTHING )
};
#define TWIN_COUNT      (int)( sizeof( twins ) / sizeof( twins[0] ) )

// What the original asks of the rest of the console: it gets the answer that all is well and done.
static struct {
    const char      *name;
    unsigned        gives, addr;
} answers[] = {
    { "ResetCallback", 0, 0 }, { "EnterCriticalSection", 1, 0 }, { "ExitCriticalSection", 0, 0 }, { "VSyncCallback", 0, 0 },
    { "InterruptCallback", 0, 0 }, { "ResetRCnt", 1, 0 }, { "SetRCnt", 1, 0 }, { "OpenEvent", 1, 0 }, { "EnableEvent", 1, 0 },
    { "DisableEvent", 1, 0 }, { "CloseEvent", 1, 0 }, { "WaitEvent", 1, 0 }, { "printf", 0, 0 }, { "SpuWrite", 1, 0 },
    { "_spu_t", 0, 0 }, { "SpuIsTransferCompleted", 1, 0 }, { "_SpuDataCallback", 0, 0 }, { "GetVideoMode", 0, 0 },
};
#define ANSWER_COUNT    (int)( sizeof( answers ) / sizeof( answers[0] ) )

static int              on, reports, notes;
static unsigned         setInTransfer;
static unsigned short   chip[SPU_REGS];     // the original's
static unsigned char    otherChips[0x10000];

static void *Place( unsigned addr, int size, int store )
{
    if ( addr - CHIP < sizeof( chip ) ) {
        int reg = ( addr - CHIP ) & ~1;

        if ( !store && reg < SPU_VOICE( SPU_VOICES ) && reg % SPU_VOICE( 1 ) == SPU_ENVELOPE ) {
            chip[reg / 2] = Spu_Get( reg );
        }
        return (char *)chip + ( addr - CHIP );
    }
    if ( addr - OTHER_CHIPS < sizeof( otherChips ) ) {
        return otherChips + ( addr - OTHER_CHIPS );
    }
    return (void *)addr;                    // the caller's own variable
}

static int Call( unsigned addr, unsigned r[32] )
{
    int i;

    for ( i = 0; i < ANSWER_COUNT; i++ ) {
        if ( answers[i].addr == addr ) {
            r[2] = answers[i].gives;
            return 1;
        }
    }
    return 0;
}

static void Report( int t, const char *what, int number, unsigned original, unsigned native )
{
    twins[t].wrong++;
    if ( reports++ < MOST_REPORTS ) {
        Log_Always( "sound twins: %s, call %d: %s 0x%X is 0x%X, in the original 0x%X", twins[t].name, twins[t].calls, what,
                    number, native, original );
    }
}

static void CompareChips( int t )
{
    int reg;

    for ( reg = 0; reg < SPU_REGS * 2; reg += 2 ) {
        unsigned original = chip[reg / 2], native = Spu_Get( reg ) & 0xFFFF;
        int      voice = reg < SPU_VOICE( SPU_VOICES );

        // left out: what the port has no use for (the transfer of samples, noise, one voice bending another)
        if ( voice ? reg % SPU_VOICE( 1 ) > SPU_ADSR2
                   : ( reg >= SPU_KEY_OFF + 4 && reg < SPU_ECHO_VOICES ) || ( reg >= SPU_ECHO_VOICES + 4 && reg < SPU_ECHO_START )
                     || ( reg > SPU_ECHO_START && reg < SPU_CONTROL ) || ( reg > SPU_CONTROL && reg < SPU_STREAM_LEFT )
                     || ( reg > SPU_STREAM_RIGHT && reg < SPU_ECHO_SHAPE ) ) {
            continue;
        }
        if ( reg == SPU_CONTROL ) {
            original &= SPU_ECHO_ON | SPU_STREAM_ECHO | SPU_STREAM_ON;
            native &= SPU_ECHO_ON | SPU_STREAM_ECHO | SPU_STREAM_ON;
        }
        if ( original != native ) {
            Report( t, "register", reg, original, native );
        }
        notes += voice && reg % SPU_VOICE( 1 ) == 0 && twins[t].native == psx_SsSeqCalledTbyT
                 && chip[( SPU_KEY_ON + ( reg >= SPU_VOICE( 16 ) ? 2 : 0 ) ) / 2] >> reg / SPU_VOICE( 1 ) % 16 & 1;
    }
}

static unsigned RunBoth( int t, const unsigned *args )
{
    static const mipsHooks_t    hooks = { Place, Call };
    static unsigned char        left[0x820];            // what the original wrote: a bank's header, a tone
    unsigned                    original, native;
    const void                  *written = NULL;
    int                         size = 0;

    twins[t].calls++;
    original = Mips_Run( twins[t].mips, args, MAX_ARGS, &hooks );
    if ( twins[t].native == psx_SsVabTransBody ) {
        static const unsigned done = 0;

        Mips_Run( setInTransfer, &done, 1, &hooks );        // what the end of the transfer does on the console
    } else if ( twins[t].native == psx_SsVabOpenHead ) {
        written = (void *)args[0];
        size = sizeof( left );
    } else if ( twins[t].native == psx_SsUtGetVagAtr ) {
        written = (void *)args[3];
        size = 14;
    }
    if ( size ) {
        memcpy( left, written, size );
    }
    native = ( (unsigned (*)( unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned ))twins[t].native )(
        args[0], args[1], args[2], args[3], args[4], args[5], args[6] );
    if ( twins[t].gives == GIVES_NUMBER && (short)original != (short)native ) {
        Report( t, "the result", 0, original, native );
    }
    if ( size && memcmp( left, written, size ) ) {
        Report( t, "what it wrote at", (int)written, 0, 0 );
    }
    CompareChips( t );
    return native;
}

int SoundTwins_OnSignal( int number, void *context )
{
    greg_t  *regs = ( (ucontext_t *)context )->uc_mcontext.gregs;
    int     t;

    if ( number != SIGTRAP || regs[REG_TRAPNO] != TRAP_BREAKPOINT || !on ) {
        return 0;
    }
    for ( t = 0; t < TWIN_COUNT; t++ ) {
        unsigned char *entry = (unsigned char *)twins[t].native;

        if ( regs[REG_EIP] - 1 == (unsigned)entry ) {
            unsigned *top = (unsigned *)regs[REG_ESP];

            *entry = twins[t].byte;
            regs[REG_EAX] = RunBoth( t, top + 1 );
            *entry = BREAKPOINT;
            regs[REG_EIP] = top[0];                     // it is done: back to the caller
            regs[REG_ESP] += 4;
            return 1;
        }
    }
    return 0;
}

void SoundTwins_Report( void )
{
    int t, calls = 0, wrong = 0;

    for ( t = 0; on && t < TWIN_COUNT; t++ ) {
        calls += twins[t].calls;
        wrong += twins[t].wrong;
        if ( twins[t].wrong ) {
            Log_Always( "sound twins: %-24s %7d calls, %d differ", twins[t].name, twins[t].calls, twins[t].wrong );
        }
    }
    if ( on ) {
        Log_Always( "sound twins: %d calls, %d notes, %d differences", calls, notes, wrong );
    }
}

int SoundTwins_Start( void )
{
    int i;

    if ( !Mips_Load( "main" ) ) {
        return 0;
    }
    for ( i = 0; i < ANSWER_COUNT; i++ ) {
        answers[i].addr = Play_Symbol( answers[i].name );
    }
    setInTransfer = Play_Symbol( "_spu_setInTransfer" );
    for ( i = 0; i < TWIN_COUNT; i++ ) {
        unsigned char *entry = (unsigned char *)twins[i].native;

        twins[i].mips = Play_Symbol( twins[i].name );
        if ( !twins[i].mips || mprotect( (void *)( (unsigned)entry & ~4095 ), 4096, PROT_READ | PROT_WRITE | PROT_EXEC ) ) {
            return 0;
        }
        twins[i].byte = *entry;
        *entry = BREAKPOINT;
    }
    on = 1;
    return 1;
}
