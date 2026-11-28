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
#ifdef NON_MATCHING
/*
================
func_8017F2B8

Effect handler. Step 1: shows each entry's obj (kind unk_1, 1) on a circle around its place,
a turn split evenly between the entries, moving out from radius 0 to its unk_4.unk_4 over 24
frames after 0xE0, colours the scene (0x2000 grey, then D_8017F9D4, grey 0x20) and points the
camera at the first entry. Step 2: steps each move (func_8006C37C) while its frames last; when
none is left the record ends, takes one from D_800D3034, is freed (func_800A189C), and the
colours and camera return over 32 frames
NON_MATCHING: build flags, as func_8017F0AC: retail keeps &D_8017F9D4 (a 4-byte CVECTOR, the last
word of .data) in $s0, the hoisted address GCC gives only objects outside -G8 small data, so the
unit was built at -G0. Also open: retail's frame is 8 bytes smaller and its loop pointer is
&entry->unk_4 (this build: &entry->unk_4.unk_1C.vz)
================
*/
void func_8017F2B8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     step;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                move->unk_1C.vy = angle;
                move->unk_1C.vz = 0;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
                move->unk_1C.vy = angle;
                move->unk_C.vx = move->unk_2C.vx;
                move->unk_C.vy = move->unk_2C.vy;
                move->unk_C.vz = move->unk_2C.vz;
                move->unk_1C.vz = rec->unk_8[i].unk_4.unk_4;
                func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz );
                move->unk_8 = 0xE0;
                move->unk_4 = 0x18;
                move->unk_0 = 0x18;
                move->unk_1C.vx = move->unk_2C.vx;
                move->unk_1C.vy = move->unk_2C.vy;
                move->unk_1C.vz = move->unk_2C.vz;
            }
            angle += step;
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C37C( move );
                func_8006CF9C( move, &obj->unk_4 );
                if ( entry->unk_4.unk_4 > 0 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
        }
        break;
    }
}
#endif

INCLUDE_ASM("asm/cdef08/nonmatchings/30AC", func_8017F5D8);

INCLUDE_RODATA("asm/cdef08/nonmatchings/30AC", D_8017C0A0);

INCLUDE_RODATA("asm/cdef08/nonmatchings/30AC", D_8017C0C0);
