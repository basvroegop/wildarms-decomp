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

/*
================
func_8017CA80

Starts effect 0x25E on target: eight entries of kind 0x3D at its place plus its offset, timer
0x60; the record keeps target's func_80071B0C value and its height (func_80071AF4), each
/ 2560; then func_8017C940 from unit on target (cdef06's func_8017C494 with effect 0x25E)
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
#ifdef NON_MATCHING
/*
================
func_8017D1D8

Effect handler, as cdef07 func_8017D59C: step 1 shows each entry's model (func_80078A7C, flags
0x1, 0x4, 0x8; model rec->unk_6, or entry i's kind from D_8017F6E4 when that is negative;
colour its frames unk_4) on a circle around its place: angle i * 0x1000 / n (unk_1C.vy) at
radius 0x32 (unk_1C.vz), func_800A1918, turned 0x400 - angle, at height scale 0; the light fades
to 0x40 over 16 frames, the colour goes to the last model's and the camera looks at the
record's unit. Steps 2 and 3: each model turns back by 0x80 a frame, grows by 0x100 in height
and brightens each lit colour channel by its unk_4 and shows that colour; at step 2 an entry
reaching 0x80 turns its step round, at step 3 one reaching 0 goes. When no entry counts as
left, step 2 moves on to 3, and step 3 ends the record and takes one from D_800D3034; the last
one sets the colours and view back
NON_MATCHING: entry and move/live swap $s1/$s2 (17 words); the permuter's exact states only
wrap step 1's loop body in do { } while ( 0 ) or duplicate a branch (loop-depth weighting)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D1D8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    UnkEffectEntry_80087A74 burst;
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    UnkEffectEntry_80087A74 *entry;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                move = &entry->unk_4;
                model->unk_1 |= 0x1;
                move->unk_1C.vy = angle;
                move->unk_1C.vz = 0x32;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -move->unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = 0;
                if ( rec->unk_6 >= 0 ) {
                    model->unk_2 = rec->unk_6;
                } else {
                    model->unk_2 = D_8017F6E4[i];
                }
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = move->unk_4;
                model->unk_1 |= 0xC;
            }
        }
        func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, model->unk_6C[0], model->unk_6C[1], model->unk_6C[2], 0, 0, 4 );
        func_80079FDC( ctx );
        pos = func_80071A8C( D_8012D3F0[rec - D_800D2CDC].unk_0 )->unk_2C;
        func_80079FA8( ctx, pos );
        break;
    case 2:
    case 3:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                        entry->unk_4.unk_1C.vy -= 0x80;
                    func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy, entry->unk_4.unk_1C.vz ),
                                   &model->unk_4 );
                    model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                    model->unk_4.unk_1C.vy += 0x100;
                    if ( model->unk_6C[0] ) {
                        model->unk_6C[0] += entry->unk_4.unk_4;
                    }
                    if ( model->unk_6C[1] ) {
                        model->unk_6C[1] += entry->unk_4.unk_4;
                    }
                    if ( model->unk_6C[2] ) {
                        model->unk_6C[2] += entry->unk_4.unk_4;
                    }
                    model->unk_1 |= 0x8;
                    if ( rec->unk_0 == 2 ) {
                        if ( model->unk_6C[0] == 0x80 ) {
                            entry->unk_4.unk_4 = -entry->unk_4.unk_4;
                        } else {
                            live++;
                        }
                    } else if ( rec->unk_0 == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                        } else {
                            live++;
                        }
                    }
                }
                func_80088870( ctx, model->unk_6C[0], model->unk_6C[1], model->unk_6C[2], 0, 0,
                               4 );
                pos = func_80071A8C( D_8012D3F0[rec - D_800D2CDC].unk_0 )->unk_2C;
                func_80079FA8( ctx, pos );
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
            } else {
                rec->unk_0 = 0;
                if ( --D_800D3034 <= 0 ) {
                    D_800D3034 = 0;
                    func_800889E8( ctx, 0x20, 6 );
                    func_80079FE4( ctx, 0x20 );
                    func_800887AC( ctx, 0x20 );
                }
            }
        }
        break;
    }
}
#endif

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
                    if ( !obj->unk_50.unk_16 ) {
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

/*
================
func_8017D984

Effect handler. Step 1: the record moves on; each entry with a model turns it on
(func_80078A7C, flags 0x1 and 0x8) at scale (0, 0x1000, 0) in the grey unk_4.unk_4, and each
one with an object shows it (kind unk_1, 1) on a circle around its place, angle
i * 0x1000 / n (unk_1C.vy) at the first entry's radius (unk_1C.vz). Step 2, while the
record's timer runs or an entry's unk_4.unk_4 is set: each model turns by 0x40 and grows by
0x400 a frame in x and z up to the first entry's unk_8 * 64, fading by 4 a frame while
unk_4.unk_4 is set; each object's radius grows by 4 up to the first entry's unk_8
(func_800A1918), and once the timer has run out the objects go. The record ends when nothing
is left and takes one from D_800D3034 (as cdef07's func_8017DD20)
================
*/
void func_8017D984( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; cdef06 func_8017CB60 uses it at sp+0x10
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    func_8006CF9C( &entry->unk_4, &model->unk_4 );
                    model->unk_4.unk_1C.vy = 0x1000;
                    model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vz = 0;
                    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->unk_4.unk_4;
                    model->unk_1 |= 0x8;
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    move = &entry->unk_4;
                    move->unk_1C.vy = angle;
                    move->unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        break;
    case 2:
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    move = &entry->unk_4;
                    if ( rec->unk_6 != 0 || move->unk_4 != 0 ) {
                        model->unk_4.unk_4.vy += 0x40;
                        model->unk_4.unk_1C.vx += 0x400;
                        model->unk_4.unk_1C.vz += 0x400;
                        if ( model->unk_4.unk_1C.vz >= rec->unk_8[0].unk_4.unk_8 << 6 ) {
                            model->unk_4.unk_1C.vx = rec->unk_8[0].unk_4.unk_8 << 6;
                            model->unk_4.unk_1C.vz = rec->unk_8[0].unk_4.unk_8 << 6;
                        }
                        func_8006CF9C( move, &model->unk_4 );
                        if ( move->unk_4 != 0 ) {
                            if ( model->unk_6C[0] ) {
                                model->unk_6C[0] -= 4;
                            }
                            if ( model->unk_6C[1] ) {
                                model->unk_6C[1] -= 4;
                            }
                            if ( model->unk_6C[2] ) {
                                model->unk_6C[2] -= 4;
                            }
                            model->unk_1 |= 0x8;
                            if ( model->unk_6C[0] ) {
                                live++;
                            }
                        } else {
                            live++;
                        }
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                } else if ( rec->unk_6 != 0 ) {
                    move = &entry->unk_4;
                    move->unk_1C.vz += 4;
                    if ( move->unk_1C.vz >= rec->unk_8[0].unk_4.unk_8 ) {
                        move->unk_1C.vz = rec->unk_8[0].unk_4.unk_8;
                    }
                    live++;
                    func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                                   &obj->unk_4 );
                } else {
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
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

/*
================
func_8017DD8C

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) on a
circle around its place: angle i * 0x1000 / n (unk_1C.vy) at the first entry's radius
(unk_1C.vz), func_800A1918; the light goes to 0x40 and the camera looks at the first entry's
place. Step 2: each entry whose object plays widens its radius by 4 a frame up to the first
entry's unk_8, then waits out its frames; then it rises by 0x600 a frame to its place, where its
object stops, and one entry picked at random shows func_800A1BB0's kind 0, unk_1 + 1 at its place
(while the record's timer unk_6 is not negative). The camera follows the first entry still
playing; the record ends when none is left, takes one from D_800D3034, is freed (func_800A189C)
and the colours and view go back. B2 holds for the unused 0x40 (cdef06 func_8017CB60's burst).
A byte twin of cdef06 func_8017C798 (and of cdef07 func_8017E128)
================
*/
void func_8017DD8C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     pick;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, 0x40, 0x40, 0x40, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
    } else {
        entry = rec->unk_8;
        pick = rand() % rec->unk_4;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                obj = &D_800D2C60[entry->unk_2];
                if ( obj->unk_50.unk_16 ) {
                    entry->unk_4.unk_1C.vz += 4;
                    move = &entry->unk_4;
                    if ( move->unk_1C.vz >= rec->unk_8[0].unk_4.unk_8 ) {
                        move->unk_1C.vz = rec->unk_8[0].unk_4.unk_8;
                        if ( move->unk_4 != 0 ) {
                            move->unk_4--;
                        } else {
                            if ( move->unk_2C.vy < 0 ) {
                                move->unk_2C.vy += 0x600;
                            } else {
                                obj->unk_50.unk_16 = 0;
                            }
                            if ( i == pick && rec->unk_6 >= 0 ) {
                                func_800A1BB0( ctx, 0, entry->unk_1 + 1, move->unk_2C, 0x7D00 );
                            }
                        }
                    }
                    func_8006CF9C( func_800A1918( &entry->unk_4, move->unk_1C.vy,
                                                  move->unk_1C.vz ),
                                   &obj->unk_4 );
                    live++;
                }
            }
        }
        if ( live ) {
            func_80079FA8( ctx, rec->unk_8[rec->unk_4 - live].unk_4.unk_2C );
        } else {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
        }
    }
}

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017E154);

/*
================
func_8017E69C

Effect handler. Step 1 (after the record's delay): shows each entry's obj (kind unk_1, 1),
scatters it by a random amount in both directions within the record's D_8012D3F0 ranges (unk_C
across, unk_10 up, in 10-unit steps), places it and starts it i * 4 + 1 frames later. Step 2:
counts each entry down, then lets its obj play (unk_66, unk_64 2) and drops the entry once it
has stopped; the record ends when no entry is left, and takes one from D_800D3034. cdef10's
func_8017E69C is this function
================
*/
void func_8017E69C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     n;
    s32                     d;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        if ( rec->unk_6 > 0 ) {
            rec->unk_6--;
            break;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                n = rand() % D_8012D3F0[rec - D_800D2CDC].unk_C * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->unk_2C.vx += d;
                n = rand() % D_8012D3F0[rec - D_800D2CDC].unk_C * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->unk_2C.vz += d;
                n = rand() % D_8012D3F0[rec - D_800D2CDC].unk_10 * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->unk_2C.vy += d;
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                obj->unk_50.unk_16 = 0;
                move->unk_4 = i * 4 + 1;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_4 == 0 ) {
                    if ( obj->unk_0 != 0 ) {
                        if ( obj->unk_50.unk_16 == 0 ) {
                            entry->unk_0 &= ~0x1;
                            obj->unk_0 = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    if ( --entry->unk_4.unk_4 == 0 ) {
                        obj->unk_50.unk_16 = 1;
                        obj->unk_50.unk_1A = -1;
                        obj->unk_50.unk_14 = 2;
                    }
                    live++;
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

/*
================
func_8017EA98

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (func_80078A7C, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's D_8012D3F0 size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames; the light D_8017F714 starts
at 0x20 and the camera looks at the first entry's start (at height 0). Step 2: the models go
when the record's timer runs out; each object moves and shrinks with its frames left and goes
once its move ends; while something is left the light grows by one up to 0x80 and the camera
keeps looking, else the record ends, and once D_800D3034 runs out the colours go back
================
*/
void func_8017EA98( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  center;
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    s32                     i;
    s32                     r;
    s32                     m;
    s32                     n;
    s32                     more;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        // R36: copied and never read, as retail (a dead store to the stack; func_8017D7F0 in
        // cdef00 has the same)
        center = rec->unk_8[0].unk_4.unk_2C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    func_8006CF9C( &entry->unk_4, &model->unk_4 );
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    obj->unk_70.vx = obj->unk_70.vy = D_8012D3F0[rec - D_800D2CDC].unk_C << 12;

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->unk_4.unk_1C.vx = entry->unk_4.unk_2C.vx;
                    entry->unk_4.unk_C.vx = entry->unk_4.unk_2C.vx + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->unk_4.unk_1C.vy = entry->unk_4.unk_2C.vy;
                    entry->unk_4.unk_C.vy = entry->unk_4.unk_2C.vy + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->unk_4.unk_1C.vz = entry->unk_4.unk_2C.vz;
                    entry->unk_4.unk_C.vz = entry->unk_4.unk_2C.vz + n * ( i + 1 );

                    entry->unk_4.unk_4 = entry->unk_4.unk_0 = ( rand() & 0x1F ) + 12;
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                }
            }
        }
        D_8017F714.r = D_8017F714.g = D_8017F714.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017F714.r, D_8017F714.g, D_8017F714.b, 0, 0, 4 );
        func_80079FDC( ctx );
        pos = rec->unk_8[0].unk_4.unk_1C;
        pos.vy = 0;
        func_80079FA8( ctx, pos );
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register
        n = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    if ( model->unk_0 ) {
                        if ( rec->unk_6 <= 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                        } else {
                            n++;
                        }
                    }
                } else if ( obj->unk_0 ) {
                    obj->unk_70.vx = obj->unk_70.vy = D_8012D3F0[rec - D_800D2CDC].unk_C *
                                                ( entry->unk_4.unk_4 << 12 ) / entry->unk_4.unk_0;
                    more = func_8006C250( &entry->unk_4 );
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                    if ( !more ) {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
                    } else {
                        n++;
                    }
                }
            }
        }
        if ( n ) {
            if ( D_8017F714.r < 0x80 ) {
                D_8017F714.r++;
                D_8017F714.g++;
                D_8017F714.b++;
                func_80088870( ctx, D_8017F714.r, D_8017F714.g, D_8017F714.b, 0, 0, 4 );
            }
            pos = rec->unk_8[0].unk_4.unk_1C;
            pos.vy = 0;
            func_80079FA8( ctx, pos );
        } else {
            rec->unk_0 = 0;
            if ( --D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_800889E8( ctx, 0x20, 6 );
                func_80079FE4( ctx, 0x20 );
            }
        }
    }
}

INCLUDE_ASM("asm/cdef10/nonmatchings/0", func_8017F028);

/*
================
func_8017F490

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) at
angle 0 and its radius (unk_1C.vz) around its place (func_800A1918). Step 2: each entry's
radius follows unk_1C.vx, which shrinks by unk_8 a frame (in 1/256), while its angle turns by
0xC0 and its place sinks by unk_0; every fourth frame shows func_800A1BB0's kind 0, the record's
unk_6 at its place; the record ends when every entry's frames are out, takes one from D_800D3034
and is freed (func_800A189C). cdef04 func_8017C7F4 is the same handler
================
*/
void func_8017F490( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                entry->unk_4.unk_1C.vy = 0;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vy += 0xC0;
                move->unk_1C.vx -= move->unk_8;
                move->unk_1C.vz = move->unk_1C.vx / 256;
                move->unk_2C.vy -= move->unk_0;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
                if ( !( move->unk_4 & 3 ) ) {
                    func_800A1BB0( ctx, 0, rec->unk_6, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    move->unk_4--;
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
        break;
    }
}
