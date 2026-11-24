/* mips.c -- R3000 (PlayStation) disassembler for diff listings, and relocation field masks. */
#include "common.h"

#include <string.h>

static const char *const gpr[32] = {
    "$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
    "$t0",   "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
    "$s0",   "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
    "$t8",   "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra",
};

uint32_t mips_reloc_mask(uint32_t rtype)
{
    switch (rtype) {
    case 2:  /* R_MIPS_32 */
        return 0xFFFFFFFF;
    case 4:  /* R_MIPS_26 */
        return 0x03FFFFFF;
    case 5:  /* R_MIPS_HI16 */
    case 6:  /* R_MIPS_LO16 */
    case 7:  /* R_MIPS_GPREL16 */
    case 8:  /* R_MIPS_LITERAL */
    case 9:  /* R_MIPS_GOT16 */
    case 10: /* R_MIPS_PC16 */
        return 0x0000FFFF;
    default:
        return 0;
    }
}

/* Signed immediate in splat's style: 0x10, -0x18. */
static const char *shex(int16_t v, char *buf)
{
    if (v < 0)
        sprintf(buf, "-0x%X", -(int)v);
    else
        sprintf(buf, "0x%X", v);
    return buf;
}

void mips_disasm(uint32_t w, uint32_t pc, char *b, size_t n)
{
    char h[16];
    uint32_t op = w >> 26, rs = (w >> 21) & 31, rt = (w >> 16) & 31, rd = (w >> 11) & 31;
    uint32_t sa = (w >> 6) & 31, fn = w & 63;
    int16_t simm = (int16_t)(w & 0xFFFF);
    uint32_t uimm = w & 0xFFFF;
    uint32_t btarget = pc + 4 + ((int32_t)simm << 2);

    if (w == 0) {
        snprintf(b, n, "nop");
        return;
    }
    switch (op) {
    case 0: {
        static const char *const sp[64] = {
            [0] = "sll", [2] = "srl", [3] = "sra", [4] = "sllv", [6] = "srlv", [7] = "srav",
            [8] = "jr", [9] = "jalr", [12] = "syscall", [13] = "break",
            [16] = "mfhi", [17] = "mthi", [18] = "mflo", [19] = "mtlo",
            [24] = "mult", [25] = "multu", [26] = "div", [27] = "divu",
            [32] = "add", [33] = "addu", [34] = "sub", [35] = "subu",
            [36] = "and", [37] = "or", [38] = "xor", [39] = "nor", [42] = "slt", [43] = "sltu",
        };
        const char *m = sp[fn];
        if (!m)
            break;
        switch (fn) {
        case 0: case 2: case 3:
            snprintf(b, n, "%-10s %s, %s, %u", m, gpr[rd], gpr[rt], sa);
            return;
        case 4: case 6: case 7:
            snprintf(b, n, "%-10s %s, %s, %s", m, gpr[rd], gpr[rt], gpr[rs]);
            return;
        case 8:
            snprintf(b, n, "%-10s %s", m, gpr[rs]);
            return;
        case 9:
            if (rd == 31)
                snprintf(b, n, "%-10s %s", m, gpr[rs]);
            else
                snprintf(b, n, "%-10s %s, %s", m, gpr[rd], gpr[rs]);
            return;
        case 12: case 13:
            snprintf(b, n, "%-10s 0x%X", m, (w >> 6) & 0xFFFFF);
            return;
        case 16: case 18:
            snprintf(b, n, "%-10s %s", m, gpr[rd]);
            return;
        case 17: case 19:
            snprintf(b, n, "%-10s %s", m, gpr[rs]);
            return;
        case 24: case 25: case 26: case 27:
            snprintf(b, n, "%-10s %s, %s", m, gpr[rs], gpr[rt]);
            return;
        default:
            snprintf(b, n, "%-10s %s, %s, %s", m, gpr[rd], gpr[rs], gpr[rt]);
            return;
        }
    }
    case 1: {
        const char *m = rt == 0 ? "bltz" : rt == 1 ? "bgez" : rt == 16 ? "bltzal" : rt == 17 ? "bgezal" : NULL;
        if (!m)
            break;
        snprintf(b, n, "%-10s %s, 0x%08X", m, gpr[rs], btarget);
        return;
    }
    case 2: case 3:
        snprintf(b, n, "%-10s 0x%08X", op == 2 ? "j" : "jal", (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2));
        return;
    case 4: case 5:
        if (op == 4 && rs == 0 && rt == 0)
            snprintf(b, n, "%-10s 0x%08X", "b", btarget);
        else
            snprintf(b, n, "%-10s %s, %s, 0x%08X", op == 4 ? "beq" : "bne", gpr[rs], gpr[rt], btarget);
        return;
    case 6: case 7:
        snprintf(b, n, "%-10s %s, 0x%08X", op == 6 ? "blez" : "bgtz", gpr[rs], btarget);
        return;
    case 8: case 9: case 10: case 11: {
        static const char *const m[] = {"addi", "addiu", "slti", "sltiu"};
        snprintf(b, n, "%-10s %s, %s, %s", m[op - 8], gpr[rt], gpr[rs], shex(simm, h));
        return;
    }
    case 12: case 13: case 14: {
        static const char *const m[] = {"andi", "ori", "xori"};
        snprintf(b, n, "%-10s %s, %s, 0x%X", m[op - 12], gpr[rt], gpr[rs], uimm);
        return;
    }
    case 15:
        snprintf(b, n, "%-10s %s, 0x%X", "lui", gpr[rt], uimm);
        return;
    case 16: case 18: {
        int z = op - 16;
        if (rs == 0 || rs == 2 || rs == 4 || rs == 6)
            snprintf(b, n, "%-10s %s, $%u", rs == 0 ? (z ? "mfc2" : "mfc0") : rs == 2 ? (z ? "cfc2" : "cfc0")
                     : rs == 4 ? (z ? "mtc2" : "mtc0") : (z ? "ctc2" : "ctc0"), gpr[rt], rd);
        else if (op == 16 && fn == 16)
            snprintf(b, n, "rfe");
        else if (op == 18 && (rs & 16))
            snprintf(b, n, "%-10s 0x%07X", "cop2", w & 0x1FFFFFF);
        else
            break;
        return;
    }
    case 32: case 33: case 34: case 35: case 36: case 37: case 38:
    case 40: case 41: case 42: case 43: case 46: case 50: case 58: {
        static const char *const m[64] = {
            [32] = "lb", [33] = "lh", [34] = "lwl", [35] = "lw", [36] = "lbu", [37] = "lhu", [38] = "lwr",
            [40] = "sb", [41] = "sh", [42] = "swl", [43] = "sw", [46] = "swr", [50] = "lwc2", [58] = "swc2",
        };
        if (op == 50 || op == 58)
            snprintf(b, n, "%-10s $%u, %s(%s)", m[op], rt, shex(simm, h), gpr[rs]);
        else
            snprintf(b, n, "%-10s %s, %s(%s)", m[op], gpr[rt], shex(simm, h), gpr[rs]);
        return;
    }
    default:
        break;
    }
    snprintf(b, n, ".word      0x%08X", w);
}
