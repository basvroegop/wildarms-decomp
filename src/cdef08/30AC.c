// 30AC.c -- BIN\CDEF.BIN entry 8, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef08/30AC.h"

INCLUDE_ASM("asm/cdef08/nonmatchings/30AC", func_8017F0AC);
#ifdef NON_MATCHING
/*
================
func_8017F0AC

Effect handler. Step 1: for each entry that func_800A1778 finds no model for, colours the
record target's func_80071AAC object (identity colour matrix, grey 0x40) on its first frame
(64 frames left), then counts it down and drops the colour when it runs out; the record ends
when no entry is left, takes one from D_800D3034 and is freed (func_800A189C). cdef11's
func_8017D188 is this function
NON_MATCHING: build flags. Exact when the unit is compiled with -G0 (cc1 and maspsx; tested):
GCC 2.7.2 at -G8 puts the 4-byte initialiser of colour in .sdata, which the overlay link
discards, where retail has it in .rodata (D_8017C0C0, after the matrix D_8017C0A0). All
cdef/cdgd units built at -G0 keep their 34 gates OK, so the overlays were probably built at -G0
(they have no $gp area of their own)
================
*/
void func_8017F0AC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    MATRIX                  colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR                 colour = { 0x40, 0x40, 0x40 };
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkObj_8008E14C         *target;
    s32                     i;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                target = func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_4 );
                if ( entry->unk_4.unk_4 == 0x40 ) {
                    func_800890F8( target, colours, colour );
                }
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    live++;
                } else {
                    func_80089394( target );
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
    }
}
#endif

INCLUDE_ASM("asm/cdef08/nonmatchings/30AC", func_8017F2B8);

INCLUDE_ASM("asm/cdef08/nonmatchings/30AC", func_8017F5D8);

INCLUDE_RODATA("asm/cdef08/nonmatchings/30AC", D_8017C0A0);

INCLUDE_RODATA("asm/cdef08/nonmatchings/30AC", D_8017C0C0);
