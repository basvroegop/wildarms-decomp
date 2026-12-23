// twins.c -- runs the original's handwritten code beside the port's version of it: --twins=N
//
// The battle's drawing functions exist only as assembly for the geometry unit, and port/game/btl_blocks.c writes them
// again in C. With --twins=N every Nth call of each is done twice: once by a small interpreter of the console's
// processor, which reads the function from the matching build (build/main.elf), and once by the C, from the same memory.
// What differs afterwards is reported. Both sides use the port's geometry unit, so that one is not tested here.
#define _GNU_SOURCE
#include <elf.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include "port.h"
#include "../include/gte.h"

#define BREAKPOINT      0xCC
#define TRAP_BREAKPOINT 3
#define MAX_ARGS        9
#define MAX_WRITES      4096            // outside the console's memory: the caller's own variables
#define STEP_LIMIT      2000000
#define RETURN_ADDRESS  0xFFFFFFF0u

enum { SP = 29, RA = 31 };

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
static const unsigned   *code;          // main's program, as it is on the disc
static unsigned         codeStart, codeEnd;
static unsigned char    *before, *after;

static struct {
    unsigned    *place, old, new;
} writes[MAX_WRITES];
static int              writeCount;
static unsigned         stack[256];     // the interpreted function's

/* ===== The geometry unit's registers ===== */

static void *GteRegister( int number )
{
    switch ( number ) {
    case 0: case 2: case 4:
        return gte.v[number / 2];                       // x and y
    case 6:
        return gte.rgbc;
    case 7:
        return &gte.otz;
    case 8:
        return &gte.ir0;
    case 9: case 10: case 11:
        return &gte.ir[number - 9];
    case 12: case 13: case 14:
        return gte.sxy[number - 12];
    case 16: case 17: case 18: case 19:
        return &gte.sz[number - 16];
    case 20: case 21: case 22:
        return gte.rgb[number - 20];
    case 24:
        return &gte.mac0;
    case 25: case 26: case 27:
        return &gte.mac[number - 25];
    }
    Port_Stop( "twins: geometry register %d", number );
}

static unsigned ReadGte( int number )
{
    unsigned value;

    if ( number == 1 || number == 3 || number == 5 ) {
        return gte.v[number / 2][2];
    }
    memcpy( &value, GteRegister( number ), 4 );
    return value;
}

static void WriteGte( int number, unsigned value )
{
    if ( number == 1 || number == 3 || number == 5 ) {
        gte.v[number / 2][2] = value;
    } else {
        memcpy( GteRegister( number ), &value, 4 );
    }
}

static void RunGte( unsigned op )
{
    int i;

    switch ( op & 0x3F ) {
    case 0x01:
        Gte_Rtps( 0, 1 );
        break;
    case 0x06:
        Gte_Nclip();
        break;
    case 0x12:
        Gte_MvmvaVector( op >> 17 & 3, op >> 15 & 3, op >> 13 & 3, op >> 19 & 1 ? 12 : 0, op >> 10 & 1 );
        break;
    case 0x2D:
        Gte_Avsz3();
        break;
    case 0x30:
        Gte_Rtpt();
        break;
    case 0x3F:
        for ( i = 0; i < 3; i++ ) {
            Gte_Nccs( i );
        }
        break;
    default:
        Port_Stop( "twins: geometry command 0x%X", op );
    }
}

/* ===== The processor ===== */

// The console sees its memory at 0 as well, and the originals use the 24-bit links of a drawing list as addresses.
static unsigned Address( unsigned addr )
{
    return addr < RAM_SIZE ? addr + RAM_BASE : addr;
}

static void Store( unsigned addr, unsigned value, int size )
{
    addr = Address( addr );
    if ( !Mem_IsRam( (void *)addr, size ) && addr - (unsigned)stack >= sizeof( stack ) ) {
        unsigned *place = (unsigned *)( addr & ~3 );

        if ( writeCount == MAX_WRITES ) {
            Port_Stop( "twins: too many writes" );
        }
        writes[writeCount].place = place;
        writes[writeCount++].old = *place;
    }
    memcpy( (void *)addr, &value, size );
}

// Runs the function at pc to its end. A loaded value arrives one instruction late, a branch leaves one late.
static void Interpret( unsigned pc, const unsigned *args )
{
    unsigned        r[32] = { 0 }, next = pc + 4, lo = 0, hi = 0;
    unsigned        lateValue = 0;
    int             late = 0, steps, i;

    for ( i = 0; i < MAX_ARGS; i++ ) {
        stack[200 + i] = args[i];
        if ( i < 4 ) {
            r[4 + i] = args[i];
        }
    }
    r[SP] = (unsigned)&stack[200];
    r[RA] = RETURN_ADDRESS;
    for ( steps = 0; pc != RETURN_ADDRESS; steps++ ) {
        unsigned    op, a, b, jump = next + 4, loaded = 0;
        int         rs, rt, rd, imm, load = 0, set = 0;
        unsigned    value = 0;

        if ( pc < codeStart || pc >= codeEnd || steps > STEP_LIMIT ) {
            Port_Stop( "twins: lost at 0x%08X", pc );
        }
        op = code[( pc - codeStart ) / 4];
        rs = op >> 21 & 31;
        rt = op >> 16 & 31;
        rd = op >> 11 & 31;
        imm = (short)op;
        a = r[rs];
        b = r[rt];
        switch ( op >> 26 ) {
        case 0x00:
            set = rd;
            switch ( op & 0x3F ) {
            case 0x00: value = b << ( op >> 6 & 31 );       break;
            case 0x02: value = b >> ( op >> 6 & 31 );       break;
            case 0x03: value = (int)b >> ( op >> 6 & 31 );  break;
            case 0x04: value = b << ( a & 31 );             break;
            case 0x06: value = b >> ( a & 31 );             break;
            case 0x07: value = (int)b >> ( a & 31 );        break;
            case 0x08: jump = a; set = 0;                   break;
            case 0x10: value = hi;                          break;
            case 0x12: value = lo;                          break;
            case 0x18:
                lo = (long long)(int)a * (int)b;
                hi = (long long)(int)a * (int)b >> 32;
                set = 0;
                break;
            case 0x20: case 0x21: value = a + b;            break;
            case 0x22: case 0x23: value = a - b;            break;
            case 0x24: value = a & b;                       break;
            case 0x25: value = a | b;                       break;
            case 0x26: value = a ^ b;                       break;
            case 0x2A: value = (int)a < (int)b;             break;
            case 0x2B: value = a < b;                       break;
            default:
                Port_Stop( "twins: instruction 0x%08X at 0x%08X", op, pc );
            }
            break;
        case 0x01:
            if ( rt > 1 ) {
                Port_Stop( "twins: instruction 0x%08X at 0x%08X", op, pc );
            }
            if ( ( (int)a < 0 ) == !rt ) {
                jump = next + imm * 4;
            }
            break;
        case 0x02: jump = ( next & 0xF0000000 ) | ( op & 0x3FFFFFF ) << 2;      break;
        case 0x04: jump = a == b ? next + imm * 4 : jump;                       break;
        case 0x05: jump = a != b ? next + imm * 4 : jump;                       break;
        case 0x06: jump = (int)a <= 0 ? next + imm * 4 : jump;                  break;
        case 0x07: jump = (int)a > 0 ? next + imm * 4 : jump;                   break;
        case 0x08: case 0x09: set = rt; value = a + imm;                        break;
        case 0x0A: set = rt; value = (int)a < imm;                              break;
        case 0x0B: set = rt; value = a < (unsigned)imm;                         break;
        case 0x0C: set = rt; value = a & ( op & 0xFFFF );                       break;
        case 0x0D: set = rt; value = a | ( op & 0xFFFF );                       break;
        case 0x0E: set = rt; value = a ^ ( op & 0xFFFF );                       break;
        case 0x0F: set = rt; value = op << 16;                                  break;
        case 0x12:
            if ( op >> 25 & 1 ) {
                RunGte( op );
            } else if ( rs == 0 ) {
                load = rt;
                loaded = ReadGte( rd );
            } else if ( rs == 4 ) {
                WriteGte( rd, b );
            } else {
                Port_Stop( "twins: instruction 0x%08X at 0x%08X", op, pc );
            }
            break;
        case 0x20: load = rt; loaded = *(signed char *)Address( a + imm );   break;
        case 0x21: load = rt; loaded = *(short *)Address( a + imm );   break;
        case 0x23: load = rt; loaded = *(unsigned *)Address( a + imm );   break;
        case 0x24: load = rt; loaded = *(unsigned char *)Address( a + imm );   break;
        case 0x25: load = rt; loaded = *(unsigned short *)Address( a + imm );   break;
        case 0x28: Store( a + imm, b, 1 );                                      break;
        case 0x29: Store( a + imm, b, 2 );                                      break;
        case 0x2B: Store( a + imm, b, 4 );                                      break;
        case 0x32: WriteGte( rt, *(unsigned *)Address( a + imm ) );                    break;
        case 0x3A: Store( a + imm, ReadGte( rt ), 4 );                          break;
        default:
            Port_Stop( "twins: instruction 0x%08X at 0x%08X", op, pc );
        }
        if ( late ) {
            r[late] = lateValue;
        }
        if ( set ) {
            r[set] = value;
        }
        late = load;
        lateValue = loaded;
        pc = next;
        next = jump;
    }
}

/* ===== Both ===== */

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
    gteState_t  start = gte;
    unsigned    i;
    int         k;

    writeCount = 0;
    memcpy( before, (void *)RAM_BASE, RAM_SIZE );
    Interpret( twins[t].mips, args );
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
    FILE            *file = fopen( "build/main.elf", "rb" );
    Elf32_Ehdr      head;
    Elf32_Phdr      part;
    unsigned char   *data;
    int             i, t;

    every = atoi( argument );
    if ( every < 1 || !file || fread( &head, sizeof( head ), 1, file ) != 1 ) {
        return 0;
    }
    for ( i = 0; i < head.e_phnum; i++ ) {
        fseek( file, head.e_phoff + i * sizeof( part ), SEEK_SET );
        if ( fread( &part, sizeof( part ), 1, file ) == 1 && part.p_type == PT_LOAD && part.p_filesz > codeEnd - codeStart ) {
            data = malloc( part.p_filesz );
            fseek( file, part.p_offset, SEEK_SET );
            if ( fread( data, 1, part.p_filesz, file ) != part.p_filesz ) {
                return 0;
            }
            code = (unsigned *)data;
            codeStart = part.p_vaddr;
            codeEnd = codeStart + part.p_filesz;
        }
    }
    fclose( file );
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
