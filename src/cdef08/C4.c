// C4.c -- BIN\CDEF.BIN entry 8, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef08/C4.h"

#include <rand.h>

/*
================
func_8017C0C4

Starts effect 0x1F5 on unit: 5 entries of the given kind at the unit's place plus its offset
================
*/
s32 func_8017C0C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 time )
{
    UnkEffectEntry_80087A74 entries[5];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 5; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
    }
    n = func_800A1C6C( ctx, 0x1F5, 5, entries );
    if ( n >= 0 ) {
        effect = &D_800D2CDC[n];
        effect->unk_6 = time;
        effect->unk_8[0].unk_4.unk_4 = func_80071B0C( func_80071B00( unit ) ) / 256 + 0x14;
    }
    return 0;
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C1F0);
#ifdef NON_MATCHING
/*
================
func_8017C1F0

Starts effect 0x1F4 from unit on target six times: one entry of kind 0x5E at target's place
plus its offset, at height 0, its unk_1C.vz target's func_80071B0C value / 256, D_800D2D30
pointed at that place; record i keeps both units and i (unk_10), its timer i * 4
NON_MATCHING: header. Exact once D_8012D3F0[].unk_10 is an s32 (8CCB8.h has u8 unk_10[4]; retail
stores it with sw; tested with that change).
================
*/
s32 func_8017C1F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;
    s32 n;      // BUG: never set; retail stores whatever $s4 holds into unk_C

    entry.unk_0 = 2;
    entry.unk_1 = 0x5E;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    D_800D2D30 = &entry.unk_4.unk_C;
    entry.unk_4.unk_C.vy = 0;
    entry.unk_4.unk_1C.vz = func_80071B0C( func_80071B00( target ) ) / 256;
    for ( i = 0; i < 6; i++ ) {
        id = func_800A1C6C( ctx, 0x1F4, 1, &entry );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
            D_8012D3F0[id].unk_C = n;
            D_8012D3F0[id].unk_10 = i;
        }
    }
    return 0;
}
#endif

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

/*
================
func_8017C3D0
================
*/
void func_8017C3D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C0C4( ctx, target, 0x49, 0x49 );
}

/*
================
func_8017C3F8
================
*/
void func_8017C3F8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C0C4( ctx, target, 0x4B, 0x4B );
}

/*
================
func_8017C420

Command callback: func_800A1BB0 kind 4, 0x3D at target's place plus its offset, raised by its
height
================
*/
s32 func_8017C420( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy -= func_80071AF4( target );
    func_800A1BB0( ctx, 4, 0x3D, entry.unk_4.unk_C, 0x20 );
    return 0;
}

/*
================
func_8017C4D8

Starts effect 0x1F6 on target: 12 entries of kind 0x7F at its place plus its offset, raised by
its height, each after a random delay below 16
================
*/
s32 func_8017C4D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[12];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x7F;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy -= func_80071AF4( target );
        entries[i].unk_4.unk_0 = rand() % 16;
    }
    id = func_800A1C6C( ctx, 0x1F6, 12, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_8[0].unk_4.unk_4 = func_80071B0C( func_80071B00( target ) ) / 256 + 0x14;
        effect->unk_6 = 0;
    }
    return 0;
}

/*
================
func_8017C634

Command callback: func_800A1BB0 kind 0, 0x7F at target's place plus its offset, raised by its
height; sound 9
================
*/
s32 func_8017C634( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy -= func_80071AF4( target );
    func_800A1BB0( ctx, 0, 0x7F, entry.unk_4.unk_C, 0x7D00 );
    func_800641E0( 9 );
    return 0;
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C6F4);

/*
================
func_8017CC60

Starts effect 0x1F7 from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x60, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017CC60( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x60;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x1F7, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017CDA4

Starts effect 0x1F8 on target: one entry of kind 0x5F at its place plus its offset, for 16
frames; the record keeps target and its func_80071B0C value
================
*/
s32 func_8017CDA4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5F;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    entry.unk_4.unk_4 = 0x10;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x1F8, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 256;
        D_8012D3F0[id].unk_0 = target;
    }
    return 0;
}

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

/*
================
func_8017CF28

Starts effect 0x1F9 on target: one entry of kind 0x60, 0x40 frames left
================
*/
s32 func_8017CF28( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x60;
    entry.unk_4.unk_4 = 0x40;
    id = func_800A1C6C( ctx, 0x1F9, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017CF98

Starts effect 0x1FA on target: 16 entries of kind 0x48 at its place plus its offset; sound 5
================
*/
s32 func_8017CF98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffectEntry_80087A74 *entry;
    s32 i;

    for ( i = 0; i < 16; i++ ) {
        entry = &entries[i];
        entry->unk_0 = 4;
        entry->unk_1 = 0x48;
        entry->unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071A94( target ) );
        entry->unk_4.unk_4 = func_80071B0C( func_80071B00( target ) ) / 256 + 0x14;
    }
    func_800A1C6C( ctx, 0x1FA, 16, entries );
    func_800641E0( 5 );
    return 0;
}

/*
================
func_8017D090

Starts effect 0x1FB from unit to target: one entry of kind 0x5C from the one's place to the
other's (each plus its offset); the record keeps target
================
*/
s32 func_8017D090( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5C;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x1FB, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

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
#ifdef NON_MATCHING
/*
================
func_8017E008

Every eighth frame of the record's first entry, shows func_800A1BB0's kind 0, the record's
unk_6, at the entry's place
NON_MATCHING: group B (unused stack). Retail's frame is 0x68, this one 0x28: 0x40 more bytes
of locals that nothing reads, the size of one UnkEffectEntry_80087A74 (func_800A1BB0's own local).
Also retail passes rec->unk_6 as lh without truncating it to the u8 of func_800A1BB0's prototype
(as every caller of it with a variable does, main's func_800A43C8 too): its arg2 is not u8
================
*/
void func_8017E008( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *entry )
{
    if ( !( rec->unk_8[0].unk_4.unk_0 & 7 ) ) {
        func_800A1BB0( ctx, 0, rec->unk_6, entry->unk_4.unk_2C, 0x7D00 );
    }
}
#endif

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E06C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E45C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E82C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017EDDC);
#ifdef NON_MATCHING
/*
================
func_8017EDDC

Effect handler. Step 1: each model entry, on its first frame (16 frames left), shows its model,
scales it by the record's D_8012D3F0 word unk_C (in 1/60 steps, a quarter of it kept as the
entry's shrink step) and runs func_8006DCA0 on the record unit's func_80071C04; it places the
model, and when the delay runs out moves the record on with 4 frames left. Step 2: each model
shrinks by its step until its frames run out, then is dropped; the record ends when no entry
is left, and takes one from D_800D3034
NON_MATCHING: all 16 calls of func_80071C04 in the overlays sign-extend its result to 16 bits
(before func_8006DCA0, func_8006DCEC and func_80071BF8 alike), so its prototype returns s16
(5BA18.h, 5BA18.c: a main header change). With that, two registers in step 1 still differ
================
*/
void func_8017EDDC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;
    s32                     n;
    s32                     scale;
    s32                     step;

    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_4 == 0x10 ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    n = rec - D_800D2CDC;
                    scale = ( D_8012D3F0[n].unk_C << 12 ) / 60;
                    entry->unk_4.unk_8 = scale / 4;
                    model->unk_4.unk_1C.vx = scale;
                    model->unk_4.unk_1C.vy = scale;
                    model->unk_4.unk_1C.vz = scale;
                    func_8006DCA0( ctx, func_80071C04( D_8012D3F0[n].unk_0 ), -1, 1 );
                }
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                } else {
                    rec->unk_0++;
                    entry->unk_4.unk_4 = 4;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                step = entry->unk_4.unk_8;
                model->unk_4.unk_1C.vx -= step;
                model->unk_4.unk_1C.vy -= step;
                model->unk_4.unk_1C.vz -= step;
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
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
#endif
