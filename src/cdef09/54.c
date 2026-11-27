// 54.c -- BIN\CDEF.BIN entry 9, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef09/54.h"

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C054);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C07C);

/*
================
func_8017C1BC

Command callback
================
*/
void func_8017C1BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x20 );
    func_800A2194( ctx, target, 0x10, 1, 8, 0x7E, 0x3C );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C23C);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C334);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C528);

/*
================
func_8017C6E8

Command callback
================
*/
void func_8017C6E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 4, 4, 0x51, 0x51 );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C764);

/*
================
func_8017C878

Command callback
================
*/
void func_8017C878( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x22 );
    func_800A2ACC( ctx, target, 0x18, 0x18 );
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C8C4);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017CBCC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017CFE8);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017D140);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017D2B0);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017D398);

/*
================
func_8017D468

Command callback
================
*/
void func_8017D468( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2470( ctx, target, 7, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017D4D8);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017DD28);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017E194);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017E9F0);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017EDA8);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017F1B8);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017F53C);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017F7CC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017FAEC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_801803AC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_801804EC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8018074C);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C000);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C010);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C020);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C030);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C050);
