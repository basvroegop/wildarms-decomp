// 3280.c -- BIN\CDEF.BIN entry 2, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef02/3280.h"
#include "cdef02/AC.h"

INCLUDE_ASM("asm/cdef02/nonmatchings/3280", func_8017F280);
#ifdef NON_MATCHING
/*
================
func_8017F280

Entry step: at step 1 places the entry at its target's place plus its offset, standing, as a
12-frame move that starts 12 frames per entry later, white, with model kinds[k] (k the
record's D_8012D3F0 word unk_C), and the last entry sets bit 0x80 of the record's flags and
moves the record on; at step 2 drops the entry. Returns 1 while the entry lives (nothing for
other steps)
NON_MATCHING: the code is exact, but the image is not. kinds is the 8-word rodata
initialiser at 0x8017C014, and retail has a pad word after it, then jtbl_8017C038
(func_8017F7E0) at 0x8017C038. GCC emits jump tables with .align 3; with the linker's
SUBALIGN(4) that table lands at 0x8017C034 once this initialiser is C. The retail layout
fits only if each object's .rodata keeps its own alignment (8 with a jump table) and kinds
ends AC.c's .rodata (func_8017F280 then belongs to AC.c, not 3280.c)
================
*/
s32 func_8017F280( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 kinds[8] = { 0, 6, 5, 4, 7, 2, 3, 1 };
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 k = D_8012D3F0[n].unk_C;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        entry->unk_4.unk_0 = 0xC;
        entry->unk_4.unk_4 = i * 0xC + 0xC;
        entry->unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071A94( target ) );
        entry->unk_4.unk_1C = entry->unk_4.unk_C;
        model->unk_2 = kinds[k];
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_1 |= 0x2C;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}
#endif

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
