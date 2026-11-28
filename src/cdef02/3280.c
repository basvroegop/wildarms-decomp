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

/*
================
func_8017F4A0

Entry step: at step 1 places the entry at the unit's place plus its offset (func_80071AA4),
moving 0x64 up over 24 frames, turned half a turn and black, and the last entry sets bit 0x80
of the record's flags and moves the record on; at step 2 the entry moves back down over 48
frames, and the last one shows func_800A1BB0's kind 4, 0x49 at its place, runs
func_8017D2C8 and moves the record on; at step 3 drops the entry. Returns 1 while the entry
lives (nothing for other steps, and for step 2)
================
*/
s32 func_8017F4A0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 live;      // BUG: not set at step 2; retail returns whatever $fp holds

    switch ( rec->unk_0 ) {
    case 1:
        entry->unk_4.unk_0 = 0x18;
        entry->unk_4.unk_4 = 0x18;
        entry->unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071AA4( unit ) );
        entry->unk_4.unk_1C = entry->unk_4.unk_C;
        entry->unk_4.unk_1C.vy -= 0x6400;
        func_8017C74C( entry, model, 0x800, 0, 0 );
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
        model->unk_1 |= 0x8;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        entry->unk_4.unk_0 = 0x30;
        entry->unk_4.unk_4 = 0x30;
        entry->unk_4.unk_C = entry->unk_4.unk_1C;
        if ( i == rec->unk_4 - 1 ) {
            func_800A1BB0( ctx, 4, 0x49, entry->unk_4.unk_2C, 0x2D );
            func_8017D2C8( ctx, unit, target );
            rec->unk_0++;
        }
        break;
    case 3:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}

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

/*
================
func_8018082C

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x20), placed, white, for 64
frames, and runs func_8006DCA0 on the record target's func_80071C04 id. Step 2: each model,
coloured (0x8), spins by 0x10 a frame and fades by two a frame until its frames run out, then
is dropped; the record ends when no entry is left, and takes one from D_800D3034 (as cdgd20's
func_8017CBDC)
================
*/
void func_8018082C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_1 |= 0x20;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_6C[0] = 0x80;
                model->unk_6C[1] = 0x80;
                model->unk_6C[2] = 0x80;
                entry->unk_4.unk_4 = 0x40;
                func_8006DCA0( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), -1, 1 );
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vz += 0x10;
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    model->unk_1 |= 0x8;
                    model->unk_6C[0] -= 2;
                    model->unk_6C[1] -= 2;
                    model->unk_6C[2] -= 2;
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}
