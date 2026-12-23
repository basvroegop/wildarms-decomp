// ucontext.h -- for Windows: the registers at a fault, as Linux gives them. windows/crash.c fills them in and takes them
// back, so that lowmem.c, cover.c and the twins need not know the difference.
#ifndef PORT_WINDOWS_UCONTEXT_H
#define PORT_WINDOWS_UCONTEXT_H

typedef int greg_t;

enum {
    REG_EDI, REG_ESI, REG_EBP, REG_ESP, REG_EBX, REG_EDX, REG_ECX, REG_EAX,
    REG_TRAPNO,                 // 1: after one instruction, 3: a breakpoint, 14: memory
    REG_ERR,                    // of memory: 2 for a write, 0x10 for a jump
    REG_EIP, REG_EFL,
    REG_COUNT
};

typedef struct {
    struct {
        greg_t  gregs[REG_COUNT];
    } uc_mcontext;
} ucontext_t;

#endif
