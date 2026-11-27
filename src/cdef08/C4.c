// C4.c -- BIN\CDEF.BIN entry 8, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef08/C4.h"

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C0C4);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C1F0);

/*
================
func_8017C354

Command callback
================
*/
void func_8017C354( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 6 );
    func_800A2194( ctx, target, 0x10, 1, 4, 0x50, 0x50 );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C3D0);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C3F8);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C420);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C4D8);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C634);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C6F4);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017CC60);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017CDA4);

/*
================
func_8017CE90

Command callback
================
*/
void func_8017CE90( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 3, 4, 0x6C, 0x6C );
    func_800A2470( ctx, target, 6, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017CF28);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017CF98);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017D090);

/*
================
func_8017D18C

Command callback
================
*/
void func_8017D18C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x27 );
    func_800A2ACC( ctx, target, 0x58, 0x58 );
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017D1D8);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017DA18);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E008);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E06C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E45C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E82C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017EDDC);
