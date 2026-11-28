// 0.c -- BIN\CDEF.BIN entry 10, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef10/0.h"

#include <rand.h>

/*
================
func_8017C000

Starts effect 0x258 on target: 8 entries of kind 0x4F at its place on the ground, n frames long
================
*/
s32 func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 n )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 8;
    }
    id = func_800A1C6C( ctx, 0x258, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = n;
        D_8012D3F0[id].unk_0 = target;
    }
    return 0;
}

/*
================
func_8017C120

Starts effect 0x259 on target: 16 entries of the given kind that rise from random points within
radius of it, each after a random delay
================
*/
s32 func_8017C120( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                   s32 radius )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 angle;
    s32 dist;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = kind;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        entries[i].unk_4.unk_C = entries[i].unk_4.unk_1C;
        angle = rand() & 0xFFF;
        dist = rand() % radius;
        entries[i].unk_4.unk_C.vx += rcos( angle ) * dist / 4096 << 8;
        entries[i].unk_4.unk_C.vz += rsin( angle ) * dist / 4096 << 8;
        entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
        entries[i].unk_4.unk_1C.vz = entries[i].unk_4.unk_C.vz;
        entries[i].unk_4.unk_C.vy = -( rand() & 0x1F ) << 8;
        entries[i].unk_4.unk_1C.vy = entries[i].unk_4.unk_C.vy - ( ( ( rand() & 0x3F ) + 0x10 ) << 8 );
        entries[i].unk_4.unk_4 = ( rand() & 0x1F ) + 1;
        entries[i].unk_4.unk_8 = 1;
    }
    id = func_800A1C6C( ctx, 0x259, 16, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = target;
    }
    return 0;
}

/*
================
func_8017C328

Starts effect 0x25A on target: count entries of the given kind at its place, raised by its
height, each starting two frames after the one before
================
*/
// R36: no return value; falls off the end as retail does (retail keeps $v0 live at the exit:
// an implicit-int definition)
s32 func_8017C328( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                   s32 count, s32 arg5, s32 time )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < count; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_3 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy -= 0x800 + func_80071AF4( target );
        entries[i].unk_4.unk_4 = i * 2;
    }
    id = func_800A1C6C( ctx, 0x25A, count, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = time;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = arg5;
        D_8012D3F0[id].unk_0 = target;
    }
}

/*
================
func_8017C488

Starts effect 0x25B on target: one entry of the given kind at its place, 240 frames long
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as func_8017C328)
s32 func_8017C488( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 kind,
                   s32 arg4, s32 time )
{
    UnkEffectEntry_80087A74 entries[1];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = kind;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_4 = 240;
    }
    id = func_800A1C6C( ctx, 0x25B, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = time;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = arg4;
        D_8012D3F0[id].unk_0 = target;
    }
}

/*
================
func_8017C5C4

Starts effect 0x25C on unit: 16 entries of the given kind at the unit's place, raised by its
height, each starting two frames after the one before
================
*/
s32 func_8017C5C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 time )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_3 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_C.vy -= 0x800 + func_80071AF4( unit );
        entries[i].unk_4.unk_4 = i * 2;
    }
    n = func_800A1C6C( ctx, 0x25C, 16, entries );
    if ( n >= 0 ) {
        effect = &D_800D2CDC[n];
        effect->unk_6 = time;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = func_80071AE8( unit ) / 256;
    }
    return 0;
}

/*
================
func_8017C710

Starts effect 0x25F count times on unit, four frames apart: 16 entries of the given kind at its
place plus its offset; the records' D_8012D3F0 word unk_C is arg4
================
*/
s32 func_8017C710( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 count, s32 arg4 )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        id = func_800A1C6C( ctx, 0x25F, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = arg4;
        }
    }
    return 0;
}

/*
================
func_8017C854
================
*/
void func_8017C854( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, unit, target, 0 );
}

/*
================
func_8017C874

Command callback: unless target has state bit 0xB at 100 or more, and when it has unk_C, effect
0x25A with four entries of kind 0x65; then 0x258 for 5 frames
================
*/
void func_8017C874( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( ( func_800705D0( target->unk_1D, 0xB ) == 0 || target->unk_5C[0xB] < 100 )
         && target->unk_C != 0 ) {
        func_8017C328( ctx, unit, target, 0x65, 4, func_80071AE8( target ) / 256 * 4, 0x18 );
    }
    func_8017C000( ctx, unit, target, 5 );
}

/*
================
func_8017C940

Starts effect 0x25D on target: 16 entries of kind 0x3B at its place plus its offset, on the
ground; the record keeps target and its func_80071B0C value
================
*/
void func_8017C940( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x3B;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = 0;
    }
    id = func_800A1C6C( ctx, 0x25D, 16, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
        D_8012D3F0[id].unk_0 = target;
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 256;
    }
}

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017CA80);
#ifdef NON_MATCHING
/*
================
func_8017CA80

Starts effect 0x25E on target: eight entries of kind 0x3D at its place plus its offset, timer
0x60; the record keeps target's func_80071B0C value and its height (func_80071AF4), each
/ 2560; then func_8017C940 from unit on target (cdef06's func_8017C494 with effect 0x25E)
NON_MATCHING: header. Exact once D_8012D3F0[].unk_10 is an s32 (8CCB8.h has u8 unk_10[4];
retail stores it with sw; tested with that change).
================
*/
void func_8017CA80( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0x3D;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x25E, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x60;
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 2560;
        D_8012D3F0[id].unk_10 = func_80071AF4( target ) / 2560;
    }
    func_8017C940( ctx, unit, target );
}
#endif

/*
================
func_8017CBF4
================
*/
void func_8017CBF4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C5C4( ctx, target, 0x58, -1 );
}

/*
================
func_8017CC1C

Starts effect 0x25C on target: 8 entries of the kinds D_8017F6DC at its place plus its offset,
raised by its height and 0x800, each two frames after the one before
================
*/
s32 func_8017CC1C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = D_8017F6DC[i % 8];
        entries[i].unk_3 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy -= 0x800 + func_80071AF4( target );
        entries[i].unk_4.unk_4 = i * 2;
    }
    id = func_800A1C6C( ctx, 0x25C, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = func_80071AE8( target ) / 256;
    }
    return 0;
}

/*
================
func_8017CD74
================
*/
void func_8017CD74( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C710( ctx, target, 0x1C, 1, 4 );
}

/*
================
func_8017CDA4

Starts effect 0x260: 7 entries of kind 0x53 at the origin, 8 frames
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as func_8017C328)
s32 func_8017CDA4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[7];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 7; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x53;
        entries[i].unk_4.unk_C.vx = entries[i].unk_4.unk_C.vy = entries[i].unk_4.unk_C.vz = 0;
    }
    id = func_800A1C6C( ctx, 0x260, 7, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = 0x80;
    }
}

/*
================
func_8017CE40

Starts effect 0x261 on target, 0x7F frames: one entry of kind 0x68 at its place plus its
offset, 48 frames, sized by its func_80071B0C value and its height; the record keeps target
================
*/
s32 func_8017CE40( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x68;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_1C.vx = func_80071B0C( func_80071B00( target ) );
    entry.unk_4.unk_1C.vz = entry.unk_4.unk_1C.vx / 256;
    entry.unk_4.unk_4 = 0x30;
    entry.unk_4.unk_0 = ( func_80071AF4( target ) + 0xA00 ) / 32;
    entry.unk_4.unk_8 = entry.unk_4.unk_1C.vx / 64;
    id = func_800A1C6C( ctx, 0x261, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x7F;
        D_8012D3F0[id].unk_0 = target;
    }
    return 0;
}

/*
================
func_8017CF80

Starts effect 0x261 on target, 0x2F frames: one entry of kind 0x8C at its place plus its
offset, 48 frames, sized by its func_80071B0C value and its height; the record keeps target
================
*/
s32 func_8017CF80( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x8C;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_1C.vx = func_80071B0C( func_80071B00( target ) );
    entry.unk_4.unk_1C.vz = entry.unk_4.unk_1C.vx / 256;
    entry.unk_4.unk_4 = 0x30;
    entry.unk_4.unk_0 = ( func_80071AF4( target ) + 0xA00 ) / 32;
    entry.unk_4.unk_8 = entry.unk_4.unk_1C.vx / 64;
    id = func_800A1C6C( ctx, 0x261, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x2F;
        D_8012D3F0[id].unk_0 = target;
    }
    return 0;
}

/*
================
func_8017D0C0

Starts effect 0x258 on target: 8 entries of kind 0x4F at its place plus its offset, on the
ground, 8 frames left; the effect's timer -1
================
*/
s32 func_8017D0C0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 8;
    }
    id = func_800A1C6C( ctx, 0x258, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = -1;
        D_8012D3F0[id].unk_0 = target;
    }
    return 0;
}

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017D1D8);

/*
================
func_8017D770

Effect handler: shows the obj of each entry in use; then, per entry, counts down its delay
unk_4.unk_4 while unk_4.unk_8 is set (and restarts it as a 16-frame move when it runs out),
or moves the obj until it ends. The record ends when no entry is left; it takes one from
D_800D3034
================
*/
void func_8017D770( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 0 );
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
            }
        }
    } else {
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_4 != 0 && entry->unk_4.unk_8 != 0 ) {
                    if ( --entry->unk_4.unk_4 == 0 ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                        entry->unk_4.unk_8 = 0;
                        entry->unk_4.unk_4 = 16;
                        entry->unk_4.unk_0 = 16;
                    } else {
                        live++;
                    }
                } else if ( obj->unk_0 ) {
                    func_8006C250( &entry->unk_4 );
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                    if ( !obj->unk_66 ) {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    }
}

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017D984);

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017DD8C);

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017E154);

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017E69C);

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017EA98);

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017F028);

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017F490);
