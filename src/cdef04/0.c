// 0.c -- BIN\CDEF.BIN entry 4, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef04/0.h"

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C000);

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C0B4);

/*
================
func_8017C168

Command callback that does nothing
================
*/
s32 func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    return 0;
}

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C170);

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C270);

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C7F4);
