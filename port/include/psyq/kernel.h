// kernel.h -- what the console's BIOS works with: programs, events, clocks and the names on a memory card
#ifndef PORT_KERNEL_H
#define PORT_KERNEL_H

// What the BIOS has to know of a program to start it. It lies in the file of each, behind 16 bytes of the file's own.
struct EXEC {
    unsigned long   pc0, gp0;           // where it begins, and its register for small variables
    unsigned long   t_addr, t_size;     // code, what has a first value, what has none
    unsigned long   d_addr, d_size;
    unsigned long   b_addr, b_size;
    unsigned long   s_addr, s_size;     // stack
    unsigned long   sp, fp, gp, ret, base;  // room for the registers of who starts it
};

struct XF_HDR {
    char            key[8];             // "PS-X EXE"
    unsigned long   text, data;
    struct EXEC     exec;
};

// a file on a memory card, for firstfile and nextfile
struct DIRENTRY {
    char            name[20];
    long            attr;
    long            size;
    struct DIRENTRY *next;
    long            head;               // its first block
    char            system[4];
};

// Events: who tells (the memory card by its driver and by the BIOS, the second clock), what there is to tell, and how one wants to hear it.
#define HwCARD          0xF0000011
#define SwCARD          0xF4000001
#define RCntCNT1        0xF2000001

#define EvSpIOE         0x0004          // ready
#define EvSpTIMOUT      0x0100          // no answer: no card
#define EvSpNEW         0x2000          // another card than before
#define EvSpERROR       0x8000

#define EvMdINTR        0x1000          // a function is called
#define EvMdNOINTR      0x2000          // TestEvent says so

#define RCntMdNOINTR    0x2000          // a clock that tells nobody

#endif
