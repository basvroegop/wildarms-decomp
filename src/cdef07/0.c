// 0.c -- BIN\CDEF.BIN entry 7, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef07/0.h"

#include <rand.h>

/*
================
func_8017C000

Starts effect 0x190 on target: 8 entries of kind 0x4F at its place on the ground, n frames long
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
    id = func_800A1C6C( ctx, 0x190, 8, entries );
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

Starts effect 0x191 on target: 16 entries of the given kind that rise from random points within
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
    id = func_800A1C6C( ctx, 0x191, 16, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = target;
    }
    return 0;
}

/*
================
func_8017C328

Starts effect 0x192 on target: count entries of the given kind at its place, raised by its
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
    id = func_800A1C6C( ctx, 0x192, count, entries );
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

Starts effect 0x193 on target: one entry of the given kind at its place, 240 frames long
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
    id = func_800A1C6C( ctx, 0x193, 1, entries );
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

Starts effect 0x194 on unit: 16 entries of the given kind at the unit's place, raised by its
height, each starting two frames after the one before (cdef06's func_8017C000 with another
effect and no timer)
================
*/
s32 func_8017C5C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 arg3 )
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
    n = func_800A1C6C( ctx, 0x194, 16, entries );
    if ( n >= 0 ) {
        effect = &D_800D2CDC[n];
        effect->unk_6 = 0;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = func_80071AE8( unit ) / 256;
    }
    return 0;
}

/*
================
func_8017C704

Starts effect 0x195 count times on unit, four frames apart: 16 entries of the given kind at its
place plus its offset; the records' D_8012D3F0 word unk_C is arg4
================
*/
s32 func_8017C704( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 count, s32 arg4 )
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
        id = func_800A1C6C( ctx, 0x195, 16, entries );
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
func_8017C848

Command callback: when target has unk_C, effect 0x192 with four entries of kind 0x61; then 0x190
for 2 frames
================
*/
void func_8017C848( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( target->unk_C != 0 ) {
        func_8017C328( ctx, unit, target, 0x61, 4, func_80071AE8( target ) / 256 * 4, 0x18 );
    }
    func_8017C000( ctx, unit, target, 2 );
}

/*
================
func_8017C8E8

Command callback: when target has unk_C, effect 0x192 with four entries of kind 0x62; then 0x190
for 3 frames
================
*/
void func_8017C8E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( target->unk_C != 0 ) {
        func_8017C328( ctx, unit, target, 0x62, 4, func_80071AE8( target ) / 256 * 4, 0x18 );
    }
    func_8017C000( ctx, unit, target, 3 );
}

/*
================
func_8017C988
================
*/
void func_8017C988( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A2F24( ctx, unit, target );
}

/*
================
func_8017C9A8

Command callback: effect 0x196 from unit to target (one entry of kind 0x53 at target's place
plus its offset, on the ground; the effect's timer 60), then an effect of kind 0x22 on target
================
*/
s32 func_8017C9A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[1];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x53;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = 0;
    }
    id = func_800A1C6C( ctx, 0x196, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    func_8017C120( ctx, unit, target, 0x22, 0x40 );
    return 0;
}

/*
================
func_8017CAF0

Starts effect 0x197 on target: 16 entries of kind 0x3B at its place plus its offset, on the
ground; the record keeps target and its func_80071B0C value
================
*/
void func_8017CAF0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x197, 16, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
        D_8012D3F0[id].unk_0 = target;
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 256;
    }
}

/*
================
func_8017CC30
================
*/
void func_8017CC30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017CAF0( ctx, unit, target );
}

/*
================
func_8017CC50
================
*/
void func_8017CC50( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C5C4( ctx, target, 0x15, 0 );
}

/*
================
func_8017CC78
================
*/
void func_8017CC78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A3170( ctx, unit, target );
}

/*
================
func_8017CC98

Starts effect 0x198: 7 entries of kind 0x54 at the origin, 8 frames
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as func_8017C328)
s32 func_8017CC98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[7];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 7; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x54;
        entries[i].unk_4.unk_C.vx = entries[i].unk_4.unk_C.vy = entries[i].unk_4.unk_C.vz = 0;
    }
    id = func_800A1C6C( ctx, 0x198, 7, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = 0x80;
    }
}

/*
================
func_8017CD34
================
*/
void func_8017CD34( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, unit, target, 8 );
}

/*
================
func_8017CD54
================
*/
void func_8017CD54( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, unit, target, 2 );
}

/*
================
func_8017CD74

Sets up the n lines from the rays of D_8017FCD4 around obj's screen position: grey to black
from the inner to the outer end, the outer end shrinking and the ray turning each frame. Returns
the rays still running. Main's func_80086620 (74684) is this function with its own rays, turning
16 a frame instead of 32
================
*/
s32 func_8017CD74( UnkPartData_80078DB0 *line, s32 n, UnkObj_8008E14C *obj )
{
    UnkRay_80086620 *ray;
    DVECTOR         centre;
    s32             len;
    s32             i;
    s32             live;

    centre.vx = obj->unk_54.xy.vx - 160;
    centre.vy = obj->unk_54.xy.vy - 120;
    live = 0;
    for ( i = 0; i < n; i++, line++ ) {
        ray = &D_8017FCD4[i];
        if ( ray->unk_6 != 0 ) {
            ray->unk_6--;
            live++;
            setVector( &line->unk_4, 0, 0, 0 );
            setVector( &line->unk_10, 0, 0, 0 );
            line->unk_0.r = 0;
            line->unk_0.g = 0;
            line->unk_0.b = 0;
            line->unk_C.r = 0;
            line->unk_C.g = 0;
            line->unk_C.b = 0;
        } else if ( ray->unk_2 != 0 ) {
            len = ray->unk_2 - ray->unk_0;
            if ( len < 0 ) {
                len = 0;
            }
            line->unk_4.vx = centre.vx + rcos( ray->unk_4 ) * len / 4096;
            line->unk_4.vy = centre.vy + rsin( ray->unk_4 ) * len / 4096;
            line->unk_4.vz = 0;
            line->unk_10.vx = centre.vx + rcos( ray->unk_4 ) * ray->unk_2 / 4096;
            line->unk_10.vy = centre.vy + rsin( ray->unk_4 ) * ray->unk_2 / 4096;
            line->unk_10.vz = 0;
            line->unk_0.r = 0;
            line->unk_0.g = 0;
            line->unk_0.b = 0;
            line->unk_C.r = 0x60;
            line->unk_C.g = 0x60;
            line->unk_C.b = 0x60;
            ray->unk_2 -= 24;
            if ( ray->unk_2 < 0 ) {
                ray->unk_2 = 0;
            }
            ray->unk_4 = ( ray->unk_4 + 32 ) % 4096;
            live++;
        }
    }
    return live;
}

/*
================
func_8017CFD4

Command handler: step 0 turns the view (func_8017CD34 for command kind 9, else func_8017CD54),
sets up 64 ray lines (part kind 9) with random lengths, angles and start delays around the
target's model; step 1 redraws them, restarting each ray that ran out, until no effect is left,
then frees the parts and runs func_8004A4E4; step 2 waits for D_80104C88. As main's 74684
handler around func_80086620
================
*/
s32 func_8017CFD4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkUnit_80071C48     *target;
    UnkPartData_80078DB0 *lines;
    s32                  done;
    s32                  i;

    target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8007D564( ctx, unit );
        if ( unit->unk_128->unk_1 == 9 ) {
            func_8017CD34( ctx, unit, target );
            lines = func_80078DB0( 0, 64, 9, 2 )->unk_54;
        } else {
            func_8017CD54( ctx, unit, target );
            lines = func_80078DB0( 0, 64, 9, 1 )->unk_54;
        }
        for ( i = 0; i < 64; i++ ) {
            D_8017FCD4[i].unk_0 = rand() % 50 + 100;
            D_8017FCD4[i].unk_2 = 200;
            D_8017FCD4[i].unk_4 = rand() % 4096;
            D_8017FCD4[i].unk_6 = i + rand() % 10;
        }
        func_8017CD74( lines, 64, func_80071AAC( target ) );
        break;
    case 1:
        lines = D_800D2C44->unk_54;
        func_8017CD74( lines, 64, func_80071AAC( target ) );
        for ( i = 0; i < 64; i++ ) {
            if ( D_8017FCD4[i].unk_2 == 0 ) {
                D_8017FCD4[i].unk_0 = rand() % 50 + 100;
                D_8017FCD4[i].unk_2 = 200;
                D_8017FCD4[i].unk_4 = rand() % 4096;
                D_8017FCD4[i].unk_6 = 0;
            }
        }
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            func_80078D84();
            func_8004A4E4( ctx );
        }
        break;
    case 2:
        if ( D_80104C88.unk_0 == 0 ) {
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8017D368

Command callback: effects of kind 0x52 and 0x51 on target
================
*/
void func_8017D368( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C120( ctx, unit, target, 0x52, 0x40 );
    func_8017C488( ctx, unit, target, 0x51, func_80071AE8( target ) / 256, 0x3C );
}

/*
================
func_8017D3E8
================
*/
void func_8017D3E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A3060( ctx, unit, target );
}

/*
================
func_8017D408

Command callback: effect of kind 0xC on target, then effect 0x199: one entry of kind 0x47 at
its place, 4 frames left
================
*/
s32 func_8017D408( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[1];
    s32 i;
    s32 id;

    func_8017C120( ctx, unit, target, 0xC, 0x60 );
    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x47;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        entries[i].unk_4.unk_4 = 4;
    }
    id = func_800A1C6C( ctx, 0x199, 1, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = target;
    }
    return 0;
}

/*
================
func_8017D4FC

Command callback: when target has unk_C, effect 0x192 with four entries of kind 0x64; then 0x190
for 6 frames
================
*/
void func_8017D4FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( target->unk_C != 0 ) {
        func_8017C328( ctx, unit, target, 0x64, 4, func_80071AE8( target ) / 256 * 4, 0x18 );
    }
    func_8017C000( ctx, unit, target, 6 );
}

/*
================
func_8017D59C

Effect handler. Step 1: the record moves on and each entry's model shows (func_80078A7C, flags
0x1, 0x4, 0x8, model rec->unk_6, colour its frames unk_4) on a circle around its place: angle
i * 0x1000 / n (unk_1C.vy) at radius 0x32 (unk_1C.vz), func_800A1918, turned 0x400 - angle, at
height scale 0; the light fades to 0x40 over 16 frames, the colour goes to the last model's and
the camera looks at the record's unit. Steps 2 and 3: each model turns back by 0x80 a frame,
grows by 0x100 in height and brightens each lit colour channel by its unk_4 and shows that
colour; at step 2 an entry reaching 0x80 turns its step round, at step 3 one reaching 0 goes.
When no entry counts as left, step 2 moves on to 3, and step 3 ends the record and takes one
from D_800D3034; the last one sets the colours and view back
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D59C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    UnkEffectEntry_80087A74 burst;
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
                model->unk_1 |= 0x1;
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = 0x32;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy, entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = 0;
                model->unk_2 = rec->unk_6;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->unk_4.unk_4;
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

/*
================
func_8017DB0C

Effect handler: shows the obj of each entry in use; then, per entry, counts down its delay
unk_4.unk_4 while unk_4.unk_8 is set (and restarts it as a 16-frame move when it runs out),
or moves the obj until it ends. The record ends when no entry is left; it takes one from
D_800D3034
================
*/
void func_8017DB0C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017DD20

Effect handler. Step 1: the record moves on; each entry with a model turns it on
(func_80078A7C, flags 0x1 and 0x8) at scale (0, 0x1000, 0) in the grey unk_4.unk_4, and each
one with an object shows it (kind unk_1, 1) on a circle around its place, angle
i * 0x1000 / n (unk_1C.vy) at the first entry's radius (unk_1C.vz). Step 2, while the
record's timer runs or an entry's unk_4.unk_4 is set: each model turns by 0x40 and grows by
0x400 a frame in x and z up to the first entry's unk_8 * 64, fading by 4 a frame while
unk_4.unk_4 is set; each object's radius grows by 4 up to the first entry's unk_8
(func_800A1918), and once the timer has run out the objects go. The record ends when nothing
is left and takes one from D_800D3034 (the template of cdef06's func_8017CB60)
================
*/
void func_8017DD20( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017E128

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) on a
circle around its place: angle i * 0x1000 / n (unk_1C.vy) at the first entry's radius
(unk_1C.vz), func_800A1918; the light goes to 0x40 and the camera looks at the first entry's
place. Step 2: each entry whose object plays widens its radius by 4 a frame up to the first
entry's unk_8, then waits out its frames; then it rises by 0x600 a frame to its place, where its
object stops, and one entry picked at random shows func_800A1BB0's kind 0, unk_1 + 1 at its place
(while the record's timer unk_6 is not negative). The camera follows the first entry still
playing; the record ends when none is left, takes one from D_800D3034, is freed (func_800A189C)
and the colours and view go back. B2 holds for the unused 0x40 (cdef06 func_8017CB60's burst).
A byte twin of cdef06 func_8017C798 (and of cdef10 func_8017DD8C)
================
*/
void func_8017E128( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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

/*
================
func_8017E4F0

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (func_80078A7C, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's D_8012D3F0 size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames; the light D_8017FED4 starts
at 0x20 and the camera looks at the first entry's start (at height 0). Step 2: the models go
when the record's timer runs out; each object moves and shrinks with its frames left and goes
once its move ends; while something is left the light grows by one up to 0x80 and the camera
keeps looking, else the record ends, and once D_800D3034 runs out the colours go back
================
*/
void func_8017E4F0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                    obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy =
                        D_8012D3F0[rec - D_800D2CDC].unk_C << 12;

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
        D_8017FED4.r = D_8017FED4.g = D_8017FED4.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017FED4.r, D_8017FED4.g, D_8017FED4.b, 0, 0, 4 );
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
                    obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy =
                        D_8012D3F0[rec - D_800D2CDC].unk_C *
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
            if ( D_8017FED4.r < 0x80 ) {
                D_8017FED4.r++;
                D_8017FED4.g++;
                D_8017FED4.b++;
                func_80088870( ctx, D_8017FED4.r, D_8017FED4.g, D_8017FED4.b, 0, 0, 4 );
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

/*
================
func_8017EA80

Effect handler. Step 1: the record moves on and each entry's model shows (func_80078A7C, flag
0x1) at its place with no width or depth scale; the light D_8017FED8 starts at 0x20 and the
camera looks at the first entry's place. Step 2: each model grows by 0x100 in width and depth
until 0x1000. Step 3: waits while the record's target object still has its colour mode on
(unk_A54 0x20). Step 4: each model shrinks by 0x100 and goes at 0, while the light dims to
0x20; in steps 2 and 3 it brightens to 0x80. When nothing counts as left the record moves on;
after step 2 the target gets colour mode 4 (func_80088B88) unless it has no character, no
unk_C or its command is over (func_8004A45C), else step 3 is skipped; after step 4 the record
ends, takes one from D_800D3034 and sets the colours and view back
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017EA80( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    UnkEffectEntry_80087A74 burst;
    // R36: declared, unused; cdef07 func_8017D59C uses it at sp+0x60
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkUnit_80071C48        *target = D_8012D3F0[rec - D_800D2CDC].unk_4;
    UnkEffectEntry_80087A74 *entry;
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
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vz = 0;
            }
        }
        D_8017FED8.r = D_8017FED8.g = D_8017FED8.b = 0x20;
        func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017FED8.r, D_8017FED8.g, D_8017FED8.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
    case 3:
    case 4:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                if ( rec->unk_0 == 2 ) {
                    model->unk_4.unk_1C.vx += 0x100;
                    model->unk_4.unk_1C.vz += 0x100;
                    if ( model->unk_4.unk_1C.vx < 0x1000 ) {
                        live++;
                    }
                } else if ( rec->unk_0 == 3 ) {
                    if ( func_80071AAC( target )->unk_A54 & 0x20 ) {
                        live++;
                    }
                } else if ( rec->unk_0 == 4 ) {
                    model->unk_4.unk_1C.vx -= 0x100;
                    model->unk_4.unk_1C.vz -= 0x100;
                    if ( model->unk_4.unk_1C.vx <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( rec->unk_0 == 4 ) {
            if ( D_8017FED8.r > 0x20 ) {
                func_80088870( ctx, --D_8017FED8.r, --D_8017FED8.g, --D_8017FED8.b, 0, 0, 4 );
            }
        } else if ( D_8017FED8.r < 0x80 ) {
            func_80088870( ctx, ++D_8017FED8.r, ++D_8017FED8.g, ++D_8017FED8.b, 0, 0, 4 );
        }
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                if ( target->unk_4 && target->unk_C
                     && !func_8004A45C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0 ) ) {
                    func_80088B88( ctx, func_80071C04( target ), 4, func_80071BF8( target ) );
                } else {
                    rec->unk_0++;
                }
            }
            if ( ++rec->unk_0 >= 5 ) {
                rec->unk_0 = 0;
                D_800D3034--;
                func_800889E8( ctx, 0x20, 6 );
                func_80079FE4( ctx, 0x20 );
                func_800887AC( ctx, 0x20 );
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef07/nonmatchings/0", func_8017EFC8);

INCLUDE_ASM("asm/cdef07/nonmatchings/0", func_8017F510);
#ifdef NON_MATCHING
/*
================
func_8017F510

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4 and 0x8, colour slot i, grey 0x80) at its place with no width or
depth, at an angle i * 0x1000 / n and the first entry's unk_4.unk_1C.vz; the screen fades to
grey (func_80088728), the light goes to 0x2000 and 0x80 and the camera looks at the first
entry's start. Then every frame each entry turns by 0x40 on its circle (func_800A1918); step 2
widens each model by 0x100 up to 0x3000 while its radius grows by 4 up to the first entry's
unk_4.unk_8, step 3 waits out the record's unk_6 and then fades the colours back, step 4 fades
the models by 2 a frame and drops them. When no entry is left in a step, the next one starts;
after step 4 the record ends and takes one from D_800D3034
NON_MATCHING: one word: retail computes move as entry + 4 ($s5 = $s1 + 4); this spelling copies
the loop's &entry->unk_4 register. The frame is exact with the B3 view. EU (cdk) agrees with
move-> for every access and &entry->unk_4 as the two calls' first argument (EU differs only in
which of $s4/$s5 holds rec). Tried (2026-12-03): move set per step, one nested call, move as the
first argument; a permuter run (15 min) found no exact state
Lane 43 (cc1 -dL): in steps 2-4 move's giv (add 4, not replaceable) is combined with the giv of
the calls' &entry->unk_4 and copied from it; retail leaves move unreduced ($s1 + 4) while that
giv still carries the field addresses. move as the calls' argument (9 words; then nothing is
left to combine with), move set at the loop top, the step accesses through entry->unk_4:
unchanged
Lane 45: exact (US) with a second, dead `move = &entry->unk_4` in both for headers (move set
twice per loop, so not a giv); EU (cdk) gets worse (55 -> 66 words): a dead store, not taken
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017F510( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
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
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                move = &entry->unk_4;
                move->unk_1C.vy = angle;
                move->unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vz = 0;
                model->unk_2 = i;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                model->unk_1 |= 0x4 | 0x8;
            }
        }
        func_80088728( ctx, 0x20, 0x20, 0x20, 0x10, 0 );
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0x10, 0, 2 );
        func_80088870( ctx, 0x80, 0x80, 0x80, 0x10, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
    case 3:
    case 4:
        entry = rec->unk_8;
        if ( rec->unk_0 == 3 && rec->unk_6 != 0 ) {
            rec->unk_6--;
        }
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vy += 0x40;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_4.unk_1C.vx < 0x3000 ) {
                        model->unk_4.unk_1C.vx += 0x100;
                        model->unk_4.unk_1C.vz += 0x100;
                    }
                    move->unk_1C.vz += 4;
                    if ( move->unk_1C.vz < rec->unk_8[0].unk_4.unk_8 ) {
                        live++;
                    }
                } else if ( rec->unk_0 == 3 ) {
                    if ( rec->unk_6 != 0 ) {
                        live++;
                    } else {
                        func_800889E8( ctx, 0x40, 6 );
                        func_80079FE4( ctx, 0x40 );
                        func_800887AC( ctx, 0x40 );
                    }
                } else if ( rec->unk_0 == 4 ) {
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] -= 2;
                        model->unk_6C[1] -= 2;
                        model->unk_6C[2] -= 2;
                    }
                    if ( model->unk_6C[0] == 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
                func_800A1918( &entry->unk_4, move->unk_1C.vy, move->unk_1C.vz );
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
            }
        }
        if ( !live ) {
            if ( ++rec->unk_0 >= 5 ) {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}
#endif

/*
================
func_8017F978

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1 and 0x4, colour slot 1) at its place at scale 0, red unk_4.unk_4.
Steps 2 and 3: each model turns by -0x200 a frame and its red moves by unk_4.unk_4; in step 2
it grows by 0x80 a frame and a red of 0x80 turns the fade around; in step 3 the entry sinks by
0x2000 and its model narrows by 0x100 a frame, and a model whose red is 0 goes. When nothing is
left step 2 moves on to step 3, and step 3 ends the record and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017F978( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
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
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vz = 0;
                model->unk_6C[0] = entry->unk_4.unk_4;
                model->unk_1 |= 0x4;
                model->unk_2 = 1;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( rec->unk_0 != 2 ) {
                    entry->unk_4.unk_2C.vy -= 0x2000;
                }
                func_8006CF9C( move, &model->unk_4 );
                if ( rec->unk_0 == 2 ) {
                    model->unk_4.unk_1C.vy += 0x80;
                    model->unk_4.unk_1C.vx += 0x80;
                    model->unk_4.unk_1C.vz += 0x80;
                } else {
                    model->unk_4.unk_1C.vx -= 0x100;
                    model->unk_4.unk_1C.vz -= 0x100;
                }
                model->unk_4.unk_4.vy -= 0x200;
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] += move->unk_4;
                }
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_6C[0] == 0x80 ) {
                        move->unk_4 = -move->unk_4;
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
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}
