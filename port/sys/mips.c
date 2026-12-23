// mips.c -- a small interpreter of the console's processor, to run the original's functions in tests
//
// The functions come from the matching build (build/main.elf, build/opening.elf), as they are on the disc. They read and write the console's
// memory, mapped where the console has it; everything else goes past the hooks of the test (twins.c, soundtwins.c,
// filmtwins.c). It
// knows the instructions those functions use and stops at any other.
#include <elf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mips.h"
#include "../include/gte.h"

#define STEP_LIMIT      20000000
#define RETURN_ADDRESS  0xFFFFFFF0u
#define STACK_WORDS     2048
#define STACK_TOP       ( STACK_WORDS - 64 )

enum { V0 = 2, SP = 29, RA = 31 };

static const unsigned   *code;          // the program, as it is on the disc
static unsigned         codeStart, codeEnd;
static unsigned         stack[STACK_WORDS];

int Mips_Load( const char *module )
{
    static const char   *loaded;
    char                path[64];
    FILE            *file;
    Elf32_Ehdr      head;
    Elf32_Phdr      part;
    unsigned char   *data;
    int             i;

    if ( loaded ) {
        return !strcmp( loaded, module );       // one program for a run
    }
    snprintf( path, sizeof( path ), "build/%s.elf", module );
    file = fopen( path, "rb" );
    if ( !file || fread( &head, sizeof( head ), 1, file ) != 1 ) {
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
    loaded = module;
    return code != NULL;
}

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
    Port_Stop( "mips: geometry register %d", number );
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
        Port_Stop( "mips: geometry command 0x%X", op );
    }
}

/* ===== The processor ===== */

// Where the memory at an address is.
static void *Place( const mipsHooks_t *hooks, unsigned addr, int size, int store )
{
    // the console sees its memory at 0 as well, and the originals use the 24-bit links of a drawing list as addresses
    if ( addr < RAM_SIZE ) {
        addr += RAM_BASE;
    }
    if ( Mem_IsRam( (void *)addr, size ) || addr - (unsigned)stack < sizeof( stack ) ) {
        return (void *)addr;
    }
    return hooks->place( addr, size, store );
}

// Runs the function at pc to its end. A loaded value arrives one instruction late, a branch leaves one late.
unsigned Mips_Run( unsigned pc, const unsigned *args, int count, const mipsHooks_t *hooks )
{
    unsigned        r[32] = { 0 }, next = pc + 4, lo = 0, hi = 0;
    unsigned        lateValue = 0;
    int             calling[2] = { 0, 0 };
    int             late = 0, called = 0, steps, i;

    for ( i = 0; i < count; i++ ) {
        stack[STACK_TOP + i] = args[i];
        if ( i < 4 ) {
            r[4 + i] = args[i];
        }
    }
    r[SP] = (unsigned)&stack[STACK_TOP];
    r[RA] = RETURN_ADDRESS;
    for ( steps = 0; pc != RETURN_ADDRESS; steps++ ) {
        unsigned    op, a, b, jump = next + 4, loaded = 0;
        int         rs, rt, rd, imm, load = 0, set = 0, willCall = 0;
        unsigned    value = 0;

        if ( pc < codeStart || pc >= codeEnd || steps > STEP_LIMIT ) {
            Port_Stop( "mips: lost at 0x%08X", pc );
        }
        if ( called && hooks->call ) {
            if ( late ) {
                r[late] = lateValue;
                late = 0;
            }
            if ( hooks->call( pc, r ) ) {           // the test has done this function itself
                calling[0] = calling[1] = 0;
                pc = r[RA];
                next = pc + 4;
                called = 0;
                continue;
            }
        }
        called = 0;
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
            case 0x09: jump = a; value = next + 4; willCall = 1;    break;
            case 0x10: value = hi;                          break;
            case 0x11: hi = a; set = 0;                     break;
            case 0x12: value = lo;                          break;
            case 0x13: lo = a; set = 0;                     break;
            case 0x18:
                lo = (long long)(int)a * (int)b;
                hi = (long long)(int)a * (int)b >> 32;
                set = 0;
                break;
            case 0x19:
                lo = (unsigned long long)a * b;
                hi = (unsigned long long)a * b >> 32;
                set = 0;
                break;
            case 0x1A: case 0x1B:                           // the compiler tests for a divisor of 0 itself, afterwards
                if ( b ) {
                    lo = op & 1 ? a / b : (unsigned)( (int)a / (int)b );
                    hi = op & 1 ? a % b : (unsigned)( (int)a % (int)b );
                }
                set = 0;
                break;
            case 0x20: case 0x21: value = a + b;            break;
            case 0x22: case 0x23: value = a - b;            break;
            case 0x24: value = a & b;                       break;
            case 0x25: value = a | b;                       break;
            case 0x26: value = a ^ b;                       break;
            case 0x27: value = ~( a | b );                  break;
            case 0x2A: value = (int)a < (int)b;             break;
            case 0x2B: value = a < b;                       break;
            default:
                Port_Stop( "mips: instruction 0x%08X at 0x%08X", op, pc );
            }
            break;
        case 0x01:
            if ( rt > 1 ) {
                Port_Stop( "mips: instruction 0x%08X at 0x%08X", op, pc );
            }
            if ( ( (int)a < 0 ) == !rt ) {
                jump = next + imm * 4;
            }
            break;
        case 0x02: jump = ( next & 0xF0000000 ) | ( op & 0x3FFFFFF ) << 2;      break;
        case 0x03:
            jump = ( next & 0xF0000000 ) | ( op & 0x3FFFFFF ) << 2;
            set = RA;
            value = next + 4;
            willCall = 1;
            break;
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
        case 0x10:                                              // mfc0, mtc0: nothing interrupts here
            if ( rs == 0 ) {
                load = rt;
            } else if ( rs != 4 ) {
                Port_Stop( "mips: instruction 0x%08X at 0x%08X", op, pc );
            }
            break;
        case 0x12:
            if ( op >> 25 & 1 ) {
                RunGte( op );
            } else if ( rs == 0 ) {
                load = rt;
                loaded = ReadGte( rd );
            } else if ( rs == 4 ) {
                WriteGte( rd, b );
            } else {
                Port_Stop( "mips: instruction 0x%08X at 0x%08X", op, pc );
            }
            break;
        case 0x20: load = rt; loaded = *(signed char *)Place( hooks, a + imm, 1, 0 );   break;
        case 0x21: load = rt; loaded = *(short *)Place( hooks, a + imm, 2, 0 );   break;
        case 0x22: case 0x26: {                                 // lwl, lwr: a word that lies askew, in two halves
            unsigned addr = a + imm, word = *(unsigned *)Place( hooks, addr & ~3, 4, 0 ), shift = ( addr & 3 ) * 8;
            unsigned old = late == rt ? lateValue : b;

            load = rt;
            loaded = op >> 26 == 0x22 ? word << ( 24 - shift ) | ( old & ( ( 1u << ( 24 - shift ) ) - 1 ) )
                                      : word >> shift | ( shift ? old & ~( 0xFFFFFFFFu >> shift ) : 0 );
            break;
        }
        case 0x2A: case 0x2E: {                                 // swl, swr
            unsigned addr = a + imm, *word = Place( hooks, addr & ~3, 4, 1 ), shift = ( addr & 3 ) * 8;

            *word = op >> 26 == 0x2A ? b >> ( 24 - shift ) | ( shift < 24 ? *word & ~( 0xFFFFFFFFu >> ( 24 - shift ) ) : 0 )
                                     : b << shift | ( *word & ( ( 1u << shift ) - 1 ) );
            break;
        }
        case 0x23: load = rt; loaded = *(unsigned *)Place( hooks, a + imm, 4, 0 );   break;
        case 0x24: load = rt; loaded = *(unsigned char *)Place( hooks, a + imm, 1, 0 );   break;
        case 0x25: load = rt; loaded = *(unsigned short *)Place( hooks, a + imm, 2, 0 );   break;
        case 0x28: *(unsigned char *)Place( hooks, a + imm, 1, 1 ) = b;         break;
        case 0x29: *(unsigned short *)Place( hooks, a + imm, 2, 1 ) = b;        break;
        case 0x2B: *(unsigned *)Place( hooks, a + imm, 4, 1 ) = b;              break;
        case 0x32: WriteGte( rt, *(unsigned *)Place( hooks, a + imm, 4, 0 ) );                    break;
        case 0x3A: *(unsigned *)Place( hooks, a + imm, 4, 1 ) = ReadGte( rt );                    break;
        default:
            Port_Stop( "mips: instruction 0x%08X at 0x%08X", op, pc );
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
        calling[0] = calling[1];                    // the delay slot comes first
        calling[1] = willCall;
        called = calling[0];
    }
    return r[V0];
}
