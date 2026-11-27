// 0.c -- BIN\CDEF.BIN entry 12, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef12/0.h"

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C000);

/*
================
func_8017C258

Command callback
================
*/
void func_8017C258( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2310( ctx, target, 0x10, 2, 0xA, 0x50 );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C2D0);

/*
================
func_8017C414

Command callback
================
*/
void func_8017C414( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x11, 2, 7, 0x87, 0x87 );
    func_800A2470( ctx, target, 8, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C4AC);

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C5F0);

/*
================
func_8017C7EC

Command callback
================
*/
void func_8017C7EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x27 );
    func_800A2ACC( ctx, target, 0x53, 0x53 );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C854);

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017CE3C);

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017D3C0);

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017D6AC);
