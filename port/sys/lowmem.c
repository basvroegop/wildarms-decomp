// lowmem.c -- reads and writes through NULL and just past the console's memory, which the console lets pass
//
// The console's memory begins at address 0 as well as at 0x80000000, so the game's reads through a pointer that is NULL
// give it some words of the BIOS, and its writes do no harm. And behind its 2 MB the same 2 MB follow three times more, up to
// 0x80800000: an animation that goes on when its file has made room for another (Btl_StepQuadAnim, after a Guardian) takes
// numbers that lead there. A PC faults. The fault handler finds the register that holds the address in the faulting
// instruction, lets it point into the console's memory for that one instruction, and puts it back. Each place is said once,
// by name: a list of the game's own mistakes, not of the port's. (In the 64-bit program the memory does stand at all these
// addresses: port/wasm/outside/block.c.)
#define _GNU_SOURCE
#include <signal.h>
#include <ucontext.h>
#include "port.h"

#define TRAP_FLAG           0x100               // the processor stops after one instruction

// the general registers in the order of an instruction's 3 bits
static const int    registers[8] = { REG_EAX, REG_ECX, REG_EDX, REG_EBX, REG_ESP, REG_EBP, REG_ESI, REG_EDI };

static int          moved = -1;                 // the register that points into the console's memory for now
static unsigned     movedValue, movedBy;

// What has to be added to an address to come to the same byte where our memory is; 0 when the console has none there either, or it is right.
static unsigned WayHome( unsigned addr )
{
    if ( addr < RAM_SIZE ) {
        return RAM_BASE;
    }
    return addr >= RAM_BASE && addr - RAM_BASE < RAM_COPIES * RAM_SIZE ? -( ( addr - RAM_BASE ) / RAM_SIZE * RAM_SIZE ) : 0;
}

// The register an instruction's memory operand starts from, -1 when it has none or cannot be moved.
static int BaseRegister( const unsigned char *code )
{
    int mod, rm, base, index;

    while ( *code == 0x66 || *code == 0xF2 || *code == 0xF3 ) {     // prefixes
        code++;
    }
    if ( *code == 0xA4 || *code == 0xA5 || *code == 0xAA || *code == 0xAB ) {
        return -1;                                                  // movs, stos
    }
    code += *code == 0x0F ? 2 : 1;                                  // the operation; gcc's others all have operands
    mod = *code >> 6;
    rm = *code & 7;
    if ( mod == 3 ) {
        return -1;
    }
    if ( rm == 4 ) {
        base = code[1] & 7;
        index = code[1] >> 3 & 7;
        return base == index || ( base == 5 && mod == 0 ) ? -1 : registers[base];
    }
    return rm == 5 && mod == 0 ? -1 : registers[rm];
}

static void Report( unsigned eip, unsigned addr, int write )
{
    static unsigned known[64];
    static int      count;
    int             i;

    for ( i = 0; i < count; i++ ) {
        if ( known[i] == eip ) {
            return;
        }
    }
    if ( count < 64 ) {
        known[count++] = eip;
        Log_Always( "%s address 0x%X, as on the console, in", write ? "writes" : "reads", addr );
        Crash_PrintPlace( eip );
    }
}

int LowMem_OnSignal( int number, unsigned addr, void *context )
{
    greg_t      *regs = ( (ucontext_t *)context )->uc_mcontext.gregs;
    unsigned    way;

    if ( number == SIGTRAP && moved >= 0 ) {                        // the instruction is done
        if ( (unsigned)regs[moved] == movedValue ) {                // and did not load the register itself
            regs[moved] -= movedBy;
        }
        regs[REG_EFL] &= ~TRAP_FLAG;
        moved = -1;
        return 1;
    }
    way = WayHome( addr );
    if ( number != SIGSEGV || moved >= 0 || !way || ( regs[REG_ERR] & 0x10 ) ) {        // 0x10: a jump there
        return 0;
    }
    // "mov eax, address" and "mov address, eax", for a pointer the compiler knew to be NULL
    if ( ( *(unsigned char *)regs[REG_EIP] & 0xFD ) == 0xA1 ) {
        Report( regs[REG_EIP], addr, regs[REG_ERR] & 2 );
        if ( *(unsigned char *)regs[REG_EIP] == 0xA1 ) {
            regs[REG_EAX] = *(int *)( addr + way );
        }
        regs[REG_EIP] += 5;
        return 1;
    }
    moved = BaseRegister( (const unsigned char *)regs[REG_EIP] );
    if ( moved < 0 ) {
        return 0;
    }
    Report( regs[REG_EIP], addr, regs[REG_ERR] & 2 );
    movedBy = way;
    regs[moved] += way;
    movedValue = regs[moved];
    regs[REG_EFL] |= TRAP_FLAG;
    return 1;
}
