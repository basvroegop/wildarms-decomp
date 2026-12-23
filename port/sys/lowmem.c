// lowmem.c -- reads and writes through NULL, which the console lets pass
//
// The console's memory begins at address 0 as well as at 0x80000000, so the game's reads through a pointer that is NULL
// give it some words of the BIOS, and its writes do no harm. A PC faults. The fault handler finds the register that holds
// the address in the faulting instruction, lets it point into the console's memory for that one instruction, and puts it
// back. Each place is said once, by name: a list of the game's own mistakes, not of the port's.
#define _GNU_SOURCE
#include <signal.h>
#include <ucontext.h>
#include "port.h"

#define TRAP_FLAG           0x100               // the processor stops after one instruction

// the general registers in the order of an instruction's 3 bits
static const int    registers[8] = { REG_EAX, REG_ECX, REG_EDX, REG_EBX, REG_ESP, REG_EBP, REG_ESI, REG_EDI };

static int          moved = -1;                 // the register that points into the console's memory for now
static unsigned     movedValue;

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
    greg_t *regs = ( (ucontext_t *)context )->uc_mcontext.gregs;

    if ( number == SIGTRAP && moved >= 0 ) {                        // the instruction is done
        if ( (unsigned)regs[moved] == movedValue ) {                // and did not load the register itself
            regs[moved] -= RAM_BASE;
        }
        regs[REG_EFL] &= ~TRAP_FLAG;
        moved = -1;
        return 1;
    }
    // "mov eax, address" and "mov address, eax", for a pointer the compiler knew to be NULL
    if ( number == SIGSEGV && moved < 0 && addr < RAM_SIZE && !( regs[REG_ERR] & 0x10 )
         && ( *(unsigned char *)regs[REG_EIP] & 0xFD ) == 0xA1 ) {
        Report( regs[REG_EIP], addr, regs[REG_ERR] & 2 );
        if ( *(unsigned char *)regs[REG_EIP] == 0xA1 ) {
            regs[REG_EAX] = *(int *)( RAM_BASE + addr );
        }
        regs[REG_EIP] += 5;
        return 1;
    }
    if ( number == SIGSEGV && moved < 0 && addr < RAM_SIZE && !( regs[REG_ERR] & 0x10 ) ) {     // 0x10: a jump there
        moved = BaseRegister( (const unsigned char *)regs[REG_EIP] );
        if ( moved >= 0 ) {
            Report( regs[REG_EIP], addr, regs[REG_ERR] & 2 );
            regs[moved] += RAM_BASE;
            movedValue = regs[moved];
            regs[REG_EFL] |= TRAP_FLAG;
            return 1;
        }
    }
    return 0;
}
