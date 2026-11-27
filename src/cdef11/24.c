// 24.c -- BIN\CDEF.BIN entry 11, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef11/24.h"

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017C024);

/*
================
func_8017C168

Command callback
================
*/
void func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x11, 2, 7, 0x88, 0x88 );
    func_800A2470( ctx, target, 2, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

void func_8017C200(void) {
}

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017C208);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017C34C);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017C3BC);

void func_8017C500(void) {
}

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017C508);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017CA8C);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017CE9C);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017D188);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017D394);

void func_8017D700(void) {
}

INCLUDE_RODATA("asm/cdef11/nonmatchings/24", D_8017C000);

INCLUDE_RODATA("asm/cdef11/nonmatchings/24", D_8017C020);
