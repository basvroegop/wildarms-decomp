// 3280.c -- BIN\CDEF.BIN entry 2, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef02/3280.h"
#include "cdef02/AC.h"

INCLUDE_ASM("asm/cdef02/nonmatchings/3280", func_8017F280);

INCLUDE_ASM("asm/cdef02/nonmatchings/3280", func_8017F4A0);

/*
================
func_8017F718
================
*/
void func_8017F718( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;

    switch ( rec->unk_0 - 1 ) {
    case 1:
        model->unk_4.unk_4.vz += 0x100;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80 - move->unk_4 * 5;
        model->unk_1 |= 8;
        func_8017C910( move );
        break;
    case 2:
        model->unk_4.unk_4.vx += 0x80;
        model->unk_4.unk_4.vy = rsin( model->unk_4.unk_4.vx ) / 8;
        break;
    }
}

INCLUDE_RODATA("asm/cdef02/nonmatchings/3280", D_8017C014);

INCLUDE_ASM("asm/cdef02/nonmatchings/3280", func_8017F7E0);

INCLUDE_ASM("asm/cdef02/nonmatchings/3280", func_801800EC);

INCLUDE_ASM("asm/cdef02/nonmatchings/3280", func_80180484);

INCLUDE_ASM("asm/cdef02/nonmatchings/3280", func_8018082C);
