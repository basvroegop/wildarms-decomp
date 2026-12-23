// twins.c -- runs the original's handwritten code beside the port's version of it: --twins=N
//
// The battle's drawing functions exist only as assembly for the geometry unit, and port/game/btl_blocks.c writes them
// again in C. With --twins=N every Nth call of each is done twice: once by a small interpreter of the console's
// processor (mips.c), and once by the C, from the same memory.
// What differs afterwards is reported. Both sides use the port's geometry unit, so that one is not tested here.
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include "port.h"
#include "mips.h"
#include "../include/gte.h"

#define BREAKPOINT      0xCC
#define TRAP_BREAKPOINT 3
#define MAX_ARGS        9
#define MAX_WRITES      4096            // outside the console's memory: the caller's own variables

#define TWIN( name )    { #name, name, 0, 0, 0, 0, 0, 0 }

extern void Btl_DrawBlockGT3( void ), Btl_DrawBlockGT3Lit( void ), Btl_DrawBlockG3( void );
extern void Btl_DrawFieldBlock( void ), Btl_DrawShadowBlock( void ), Btl_CastShadow( void );

static struct {
    const char  *name;
    void        (*native)( void );
    unsigned    mips;
    unsigned char byte;                 // the native function's first
    int         calls, compared, words, wrong;
} twins[] = {
    TWIN( Btl_DrawBlockGT3 ), TWIN( Btl_DrawBlockGT3Lit ), TWIN( Btl_DrawBlockG3 ), TWIN( Btl_DrawFieldBlock ),
    TWIN( Btl_DrawShadowBlock ), TWIN( Btl_CastShadow )
};
#define TWIN_COUNT      (int)( sizeof( twins ) / sizeof( twins[0] ) )

static int              every;
static unsigned char    *before, *after;

static struct {
    unsigned    *place, old, new;
} writes[MAX_WRITES];
static int              writeCount;

/* ===== Both ===== */

// Notes the word at an address outside the console's memory before the original changes it.
static void *Place( unsigned addr, int size, int store )
{
    unsigned *place = (unsigned *)( addr & ~3 );

    if ( store ) {
        if ( writeCount == MAX_WRITES ) {
            Port_Stop( "twins: too many writes" );
        }
        writes[writeCount].place = place;
        writes[writeCount++].old = *place;
    }
    return (void *)addr;
}

static void Report( int t, unsigned addr, unsigned original, unsigned native )
{
    if ( ++twins[t].wrong <= 5 ) {
        Log_Always( "twins: %s, call %d: 0x%08X is 0x%08X, in the original 0x%08X", twins[t].name, twins[t].calls, addr,
                    native, original );
    }
}

static void RunNative( int t, const unsigned *args )
{
    ( (void (*)( unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned ))twins[t].native )(
        args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8] );
}

static void RunBoth( int t, const unsigned *args )
{
    static const mipsHooks_t hooks = { Place, NULL };
    gteState_t  start = gte;
    unsigned    i;
    int         k;

    writeCount = 0;
    memcpy( before, (void *)RAM_BASE, RAM_SIZE );
    Mips_Run( twins[t].mips, args, MAX_ARGS, &hooks );
    memcpy( after, (void *)RAM_BASE, RAM_SIZE );
    memcpy( (void *)RAM_BASE, before, RAM_SIZE );
    for ( k = 0; k < writeCount; k++ ) {
        writes[k].new = *writes[k].place;
    }
    for ( k = writeCount - 1; k >= 0; k-- ) {
        *writes[k].place = writes[k].old;
    }
    gte = start;
    RunNative( t, args );
    twins[t].compared++;
    for ( i = 0; i < RAM_SIZE; i += 4 ) {
        twins[t].words += *(unsigned *)( after + i ) != *(unsigned *)( before + i );
    }
    for ( i = 0; i < RAM_SIZE; i += 4 ) {
        if ( *(unsigned *)( after + i ) != *(unsigned *)( RAM_BASE + i ) ) {
            Report( t, RAM_BASE + i, *(unsigned *)( after + i ), *(unsigned *)( RAM_BASE + i ) );
            break;
        }
    }
    for ( k = 0; k < writeCount; k++ ) {
        if ( writes[k].new != *writes[k].place ) {
            Report( t, (unsigned)writes[k].place, writes[k].new, *writes[k].place );
            break;
        }
    }
}

int Twins_OnSignal( int number, void *context )
{
    greg_t  *regs = ( (ucontext_t *)context )->uc_mcontext.gregs;
    int     t;

    if ( number != SIGTRAP || regs[REG_TRAPNO] != TRAP_BREAKPOINT || !every ) {
        return 0;
    }
    for ( t = 0; t < TWIN_COUNT; t++ ) {
        unsigned char *entry = (unsigned char *)twins[t].native;

        if ( regs[REG_EIP] - 1 == (unsigned)entry ) {
            unsigned *top = (unsigned *)regs[REG_ESP];

            *entry = twins[t].byte;
            if ( twins[t].calls++ % every ) {
                RunNative( t, top + 1 );
            } else {
                RunBoth( t, top + 1 );
            }
            *entry = BREAKPOINT;
            regs[REG_EIP] = top[0];               // it is done: back to the caller
            regs[REG_ESP] += 4;
            return 1;
        }
    }
    return 0;
}

void Twins_Report( void )
{
    int t;

    for ( t = 0; every && t < TWIN_COUNT; t++ ) {
        Log_Always( "twins: %-20s %6d calls, %5d compared, %7d words written, %d differ", twins[t].name, twins[t].calls,
                    twins[t].compared, twins[t].words, twins[t].wrong );
    }
}

int Twins_Start( const char *argument )
{
    int t;

    every = atoi( argument );
    if ( every < 1 || !Mips_Load( "main" ) ) {
        return 0;
    }
    before = malloc( RAM_SIZE );
    after = malloc( RAM_SIZE );
    for ( t = 0; t < TWIN_COUNT; t++ ) {
        unsigned char *entry = (unsigned char *)twins[t].native;

        twins[t].mips = Play_Symbol( twins[t].name );
        if ( !twins[t].mips || mprotect( (void *)( (unsigned)entry & ~4095 ), 4096, PROT_READ | PROT_WRITE | PROT_EXEC ) ) {
            return 0;
        }
        twins[t].byte = *entry;
        *entry = BREAKPOINT;
    }
    return 1;
}
