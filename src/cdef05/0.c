// 0.c -- BIN\CDEF.BIN entry 5, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef05/0.h"

/*
================
func_8017C000

Command callback
================
*/
void func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 5, 3, 0xB, 0xB );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C07C

Command callback
================
*/
void func_8017C07C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x20 );
    func_800A2194( ctx, target, 0x10, 1, 8, 0x7E, 0x3C );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C0FC

Command callback
================
*/
void func_8017C0FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 2, 6, 0x51, 0x50 );
    func_800A2470( ctx, target, 5, 1, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C198

Command callback
================
*/
void func_8017C198( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 2, 6, 0x6C, 0x59 );
    func_800A2470( ctx, target, 6, 1, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C234

Command callback
================
*/
void func_8017C234( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 5, 3, 0x6F, 0x5E );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017C2B4);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017C394);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017C49C);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017C5AC);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017C714);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017C85C);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017C9B8);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017CAE4);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017CB80);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017CCCC);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017CE34);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017CF2C);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017D010);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017D178);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017D1E8);

/*
================
func_8017D448

Command callback
================
*/
void func_8017D448( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2310( ctx, target, 0x10, 2, 0xA, 0x50 );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017D4C0);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017D778);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017DB18);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017DEB0);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017E484);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017E8B0);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017ECB0);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017EEDC);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017F220);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017FB40);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_80180114);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_801804E4);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8018087C);

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_80180E80);
