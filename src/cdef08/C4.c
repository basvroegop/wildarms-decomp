// C4.c -- BIN\CDEF.BIN entry 8, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef08/C4.h"
#include "cdef08/30AC.h"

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

/*
================
func_8017C1F0

Starts effect 0x1F4 from unit on target six times: one entry of kind 0x5E at target's place
plus its offset, at height 0, its unk_1C.vz target's func_80071B0C value / 256, D_800D2D30
pointed at that place; record i keeps both units and i (unk_10), its timer i * 4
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

/*
================
func_8017C6F4

Command handler: a closing frame of 16 line squares round the target's screen place. Step 0
shows the command (func_8007D564), sets the frame delays (D_8017F994: the first 0, the rest 1)
and plays sound 0x22. Steps 1-16 each, once its delay has run out, set up part k (4 lines,
kind 1): a square from (-150, -110)..(150, 110) about the screen centre towards the target's
screen place in 16 steps, its corners white and black in turn. Step 17 sets the delays again
(the first 8, the rest 0); steps 18-33 drop the parts one by one, and step 18 + k jumps to step
39 when func_8004A45C says the command is over. Steps 34-38 show the battle messages msg..msg + 4
(0x10, or 0x16 for a target with stats flag 0x8000) with the target's name, unk_1C, unk_C /
unk_10, unk_14 / unk_18 and its func_8006C510 rank, each once D_80104C88 is idle; step 39 frees
the parts, runs func_8004A4E4 and returns 1
================
*/
s32 func_8017C6F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkUnit_80071C48     *target;
    UnkObj_8008E14C      *obj;
    UnkPartData_80078DB0 *lines;
    UnkPart_80078DB0     *part;
    s32                  x[2];
    s32                  y[2];
    VECTOR               pos;
    s32                  group;
    s32                  slot;
    s32                  msg;
    s32                  done;
    s32                  i;

    group = unit->unk_128->unk_4;
    slot = unit->unk_128->unk_6;
    target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    obj = &D_800D2C3C[target->unk_1D0];
    pos.vx = obj->unk_54.xy.vx - 160;
    pos.vy = obj->unk_54.xy.vy - 120;
    pos.vz = 0;
    if ( target->unk_8->unk_88 & 0x8000 ) {
        msg = 0x16;
    } else {
        msg = 0x10;
    }
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8007D564( ctx, unit );
        D_8017F994[0] = 0;
        for ( i = 1; i < 16; i++ ) {
            D_8017F994[i] = 1;
        }
        func_800641E0( 0x22 );
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        i = unit->unk_18D - 1;
        if ( D_8017F994[i] ) {
            D_8017F994[i]--;
            break;
        }
        lines = func_80078DB0( i, 4, 1, 0 )->unk_54;
        x[0] = pos.vx + ( -150 - pos.vx ) * ( 15 - i ) / 16 - 8;
        y[0] = pos.vy + ( -110 - pos.vy ) * ( 15 - i ) / 16 - 8;
        x[1] = pos.vx + ( 150 - pos.vx ) * ( 15 - i ) / 16 + 8;
        y[1] = pos.vy + ( 110 - pos.vy ) * ( 15 - i ) / 16 + 8;
        lines->unk_4.vx = x[0];
        lines->unk_4.vy = y[0];
        lines->unk_4.vz = 0;
        lines->unk_10.vx = x[1];
        lines->unk_10.vy = y[0];
        lines->unk_10.vz = 0;
        lines->unk_0.r = 0xFF;
        lines->unk_0.g = 0xFF;
        lines->unk_0.b = 0xFF;
        lines->unk_C.r = 0;
        lines->unk_C.g = 0;
        lines->unk_C.b = 0;
        lines++;
        lines->unk_4.vx = x[1];
        lines->unk_4.vy = y[0];
        lines->unk_4.vz = 0;
        lines->unk_10.vx = x[1];
        lines->unk_10.vy = y[1];
        lines->unk_10.vz = 0;
        lines->unk_0.r = 0;
        lines->unk_0.g = 0;
        lines->unk_0.b = 0;
        lines->unk_C.r = 0xFF;
        lines->unk_C.g = 0xFF;
        lines->unk_C.b = 0xFF;
        lines++;
        lines->unk_4.vx = x[1];
        lines->unk_4.vy = y[1];
        lines->unk_4.vz = 0;
        lines->unk_10.vx = x[0];
        lines->unk_10.vy = y[1];
        lines->unk_10.vz = 0;
        lines->unk_0.r = 0xFF;
        lines->unk_0.g = 0xFF;
        lines->unk_0.b = 0xFF;
        lines->unk_C.r = 0;
        lines->unk_C.g = 0;
        lines->unk_C.b = 0;
        lines++;
        lines->unk_4.vx = x[0];
        lines->unk_4.vy = y[1];
        lines->unk_4.vz = 0;
        lines->unk_10.vx = x[0];
        lines->unk_10.vy = y[0];
        lines->unk_10.vz = 0;
        lines->unk_0.r = 0;
        lines->unk_0.g = 0;
        lines->unk_0.b = 0;
        lines->unk_C.r = 0xFF;
        lines->unk_C.g = 0xFF;
        lines->unk_C.b = 0xFF;
        unit->unk_18D++;
        break;
    case 17:
        unit->unk_18D++;
        D_8017F994[0] = 8;
        for ( i = 1; i < 16; i++ ) {
            D_8017F994[i] = 0;
        }
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
        i = unit->unk_18D - 18;
        if ( D_8017F994[i] ) {
            D_8017F994[i]--;
            break;
        }
        part = &D_800D2C44[i];
        part->unk_0 = 0;
        unit->unk_18D++;
        if ( func_8004A45C( ctx, unit ) ) {
            unit->unk_18D = 39;
        }
        break;
    case 34:
        func_8007D660( msg, group, slot, 0, 0, 1 );
        unit->unk_18D++;
        break;
    case 35:
        if ( D_80104C88.unk_0 == 0 ) {
            func_8007D660( msg + 1, 0, 0, target->unk_1C, 0, 1 );
            unit->unk_18D++;
        }
        break;
    case 36:
        if ( D_80104C88.unk_0 == 0 ) {
            func_8007D660( msg + 2, 0, 0, target->unk_C, target->unk_10, 1 );
            unit->unk_18D++;
        }
        break;
    case 37:
        if ( D_80104C88.unk_0 == 0 ) {
            func_8007D660( msg + 3, 0, 0, target->unk_14, target->unk_18, 1 );
            unit->unk_18D++;
        }
        break;
    case 38:
        if ( D_80104C88.unk_0 == 0 ) {
            func_8007D660( msg + 4, 0, 0, func_8006C510( target->unk_F1, 8 ) + 1, 0, 1 );
            unit->unk_18D++;
        }
        break;
    case 39:
        if ( D_80104C88.unk_0 == 0 ) {
            func_80078D84();
            done = 1;
            func_8004A4E4( ctx );
        }
        break;
    }
    return done;
}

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

/*
================
func_8017D1D8

Command driver (the template of 7762C's func_8008BC8C for one group): step 0 starts
func_8017D090 on each live target of the command's group (or its one slot) and lists each
target func_800705D0 finds with bit 23 in D_80104458 (func_800A3060, once per unit). Step 1,
once D_800D3034 is down, runs func_8017D18C on the targets not listed. Step 2, once
D_800D3034 is down again, runs func_8004A4E4, then func_80081C1C on a listed pair or, for a
target with bit 25, sets its model's scale from its unk_1D2 and unk_104 (half the height with
bit 32); returns 1 when done
================
*/
s32 func_8017D1D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkUnit_80071C48    *target;
    UnkObj_8008E14C     *view;
    s32                 ret;
    s32                 group;
    s32                 j;
    s32                 n;
    s32                 slot;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8008BC58();
        func_8007D5B8( ctx, unit );
        if ( unit->unk_128->unk_6 < 0 ) {
            group = unit->unk_128->unk_4;
            n = 0;
            for ( j = 0; j < ctx->unk_50.unk_14[group].unk_A; j++, n++ ) {
                slot = ctx->unk_50.unk_14[group].unk_C[j];
                    target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[slot];
                if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                    func_800A3060( ctx, unit, target );
                    D_80104458[n].unk_0 = unit;
                    D_80104458[n].unk_4 = target;
                    target->unk_100 |= 0x40;
                }
                if ( target->unk_C != 0 ) {
                    func_8017D090( ctx, unit, target );
                }
            }
        } else {
            target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
            if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                func_800A3060( ctx, unit, target );
                D_80104458[0].unk_0 = unit;
                D_80104458[0].unk_4 = target;
                target->unk_100 |= 0x40;
            }
            func_8017D090( ctx, unit, target );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D++;
            if ( unit->unk_128->unk_6 < 0 ) {
                group = unit->unk_128->unk_4;
                n = 0;
                for ( j = 0; j < ctx->unk_50.unk_14[group].unk_A; j++, n++ ) {
                    slot = ctx->unk_50.unk_14[group].unk_C[j];
                    target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[slot];
                    if ( D_80104458[n].unk_4 == NULL ) {
                        func_8017D18C( ctx, unit, target );
                    }
                }
            } else {
                target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
                if ( D_80104458[0].unk_4 == NULL ) {
                    func_8017D18C( ctx, unit, target );
                }
            }
        }
        break;
    case 2:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_8004A4E4( ctx );
            if ( unit->unk_128->unk_6 < 0 ) {
                group = unit->unk_128->unk_4;
                n = 0;
                // BUG: n never moves on (steps 0 and 1 count it with j), so every target asks
                // about the first listed pair (R36: with n++ retail's constant index is lost)
                for ( j = 0; j < ctx->unk_50.unk_14[group].unk_A; j++ ) {
                    slot = ctx->unk_50.unk_14[group].unk_C[j];
                    target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[slot];
                    if ( D_80104458[n].unk_4 != NULL ) {
                        func_80081C1C( ctx, D_80104458[n].unk_0, D_80104458[n].unk_4 );
                    } else if ( func_800705D0( target->unk_1D, 25 ) ) {
                        // the full scale in 48ths, less one 48th per 10 of unk_104 (retail
                        // truncates the step to s16 and the count to u16)
                        view = &D_800D2C3C[target->unk_1D0];
                        view->unk_0.unk_1C.vx = view->unk_0.unk_1C.vy = view->unk_0.unk_1C.vz =
                            (s16)( target->unk_1D2 / 48 ) *
                            ( ( 48 - (u16)( target->unk_104 / 10 ) ) * 48 ) / 48;
                        if ( func_800705D0( target->unk_1D, 32 ) ) {
                            view->unk_0.unk_1C.vy =
                                (s16)( target->unk_1D2 / 48 ) *
                                ( ( 48 - (u16)( target->unk_104 / 10 ) ) * 48 ) / 96;
                        }
                    }
                }
            } else {
                target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
                if ( D_80104458[0].unk_4 != NULL ) {
                    func_80081C1C( ctx, D_80104458[0].unk_0, D_80104458[0].unk_4 );
                } else if ( func_800705D0( target->unk_1D, 25 ) ) {
                    view = &D_800D2C3C[target->unk_1D0];
                    view->unk_0.unk_1C.vx = view->unk_0.unk_1C.vy = view->unk_0.unk_1C.vz =
                        (s16)( target->unk_1D2 / 48 ) *
                        ( ( 48 - (u16)( target->unk_104 / 10 ) ) * 48 ) / 48;
                    if ( func_800705D0( target->unk_1D, 32 ) ) {
                        view->unk_0.unk_1C.vy =
                            (s16)( target->unk_1D2 / 48 ) *
                            ( ( 48 - (u16)( target->unk_104 / 10 ) ) * 48 ) / 96;
                    }
                }
            }
            ret = 1;
        }
        break;
    }
    return ret;
}


/*
================
func_8017DA18

Effect handler. Step 1 waits out the record's timer unk_6, then moves on; each entry's model
turns on (func_80078A7C, flag 0x1) at turn 0x400, 0x1000, 0x1000 and starts a random point
(-10..9 times 0xA00 in x and z) that arcs to the record target's place (plus its offset): the
arc's peak height (move unk_0) is 0x12C00 above the target's height, and func_800A1BB0's kind 0,
0x67 shows at the start. Step 2 moves each model along the arc (func_800A1B10 per axis, the time
unk_4 counting up by 0x10), spinning it by 0x3C a frame (the other way for a party target); at
0x200 it plays sound 6, runs func_800A1C3C and func_800A2194's hit on the target and is dropped.
The record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017DA18( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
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
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_4.unk_4.vx = 0x400;
                model->unk_4.unk_4.vy = 0x1000;
                model->unk_4.unk_4.vz = 0x1000;
                move->unk_C.vx = ( rand() % 20 - 10 ) * 0xA00;
                move->unk_C.vz = ( rand() % 20 - 10 ) * 0xA00;
                move->unk_C.vy = 0;
                move->unk_2C = move->unk_C;
                func_8006CF9C( move, &model->unk_4 );
                move->unk_1C = func_80071A8C( D_8012D3F0[rec - D_800D2CDC].unk_4 )->unk_2C;
                func_8006CEF4( &move->unk_1C,
                               func_80071A94( D_8012D3F0[rec - D_800D2CDC].unk_4 ) );
                move->unk_0 = move->unk_1C.vy -
                              func_80071AF4( D_8012D3F0[rec - D_800D2CDC].unk_4 ) - 0x12C00;
                move->unk_4 = 0;
                func_800A1BB0( ctx, 0, 0x67, move->unk_2C, 0x7D00 );
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_2C.vx = func_800A1B10( move->unk_C.vx / 256, move->unk_C.vx / 256,
                                                 move->unk_1C.vx / 256, move->unk_4 ) << 8;
                move->unk_2C.vy = func_800A1B10( move->unk_C.vy / 256, move->unk_0 / 256,
                                                 move->unk_1C.vy / 256, move->unk_4 ) << 8;
                move->unk_2C.vz = func_800A1B10( move->unk_C.vz / 256, move->unk_C.vz / 256,
                                                 move->unk_1C.vz / 256, move->unk_4 ) << 8;
                func_8006CF9C( move, &model->unk_4 );
                if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                    model->unk_4.unk_4.vx += 0x3C;
                } else {
                    model->unk_4.unk_4.vx -= 0x3C;
                }
                if ( move->unk_4 < 0x200 ) {
                    live++;
                } else {
                    func_800641E0( 6 );
                    func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                                   D_8012D3F0[rec - D_800D2CDC].unk_0 );
                    func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 1, 1,
                                   0x50, 0x50 );
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
                move->unk_4 += 0x10;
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
func_8017E008

Every eighth frame of the record's first entry, shows func_800A1BB0's kind 0, the record's
unk_6, at the entry's place
================
*/
void func_8017E008( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *entry )
{
    // (func_8017C634 builds func_800A1BB0's place in it; this function takes entry's instead)
    // R36: declared, unused; cdef08 func_8017C634 uses it at sp+0x20
    UnkEffectEntry_80087A74 spot;

    if ( !( rec->unk_8[0].unk_4.unk_0 & 7 ) ) {
        func_800A1BB0( ctx, 0, rec->unk_6, entry->unk_4.unk_2C, 0x7D00 );
    }
}

/*
================
func_8017E06C

Effect handler; the first entry's unk_0 counts the frames (func_8017E008). Step 1: the record
moves on and each entry shows its object (kind unk_1, 1) at the centre of a circle, a turn split
evenly between the entries from a random start (unk_1C.vy, func_800A1918); the light D_8017F9D4
starts at 0x20. Step 2: each radius grows by 5 a frame up to the first entry's unk_4; then the
record moves on. Step 3: the circle turns by 0x10 a frame while each entry sinks by 0x500 to
-0x12C00; the record ends when every entry is there, takes one from D_800D3034, is freed and the
colours go back. Steps 1 and 3 point the camera at the first entry's place
================
*/
void func_8017E06C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    rec->unk_8[0].unk_4.unk_0++;
    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        rec->unk_0++;
        step = 0x1000 / rec->unk_4;
        angle = rand() & 0xFFF;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = 0;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vz += 5;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
                func_8017E008( ctx, rec, entry );
                if ( move->unk_1C.vz < rec->unk_8[0].unk_4.unk_4 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0++;
        }
        break;
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vy += 0x10;
                move->unk_2C.vy -= 0x500;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
                func_8017E008( ctx, rec, entry );
                if ( move->unk_2C.vy > -0x12C00 ) {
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
            return;
        }
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    }
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E45C);
#ifdef NON_MATCHING
/*
================
func_8017E45C

Effect handler; plays sound 9 every 24 frames. Step 1: the record moves on and each entry
shows its object (kind unk_1, 1) at the centre of a circle, angle i * 0x1000 / n (unk_1C.vy,
func_800A1918). Step 2: each entry waits out its frames, then its radius grows by 10 a frame
up to the first entry's unk_4, when it gets a random 16..30 frame wait; once every radius is
out the record moves on. Step 3: each entry waits again, then rises by 0xA00 a frame and goes
once its height is no longer below 0; the record ends when none is left, takes one from
D_800D3034 and is freed (func_800A189C)
NON_MATCHING: registers and frame only (lane 10: step 2's tests through entry->unk_4 and the
place call on &entry->unk_4 give retail's loop pointer &entry->unk_4.unk_8 and CFG). Retail
gives rec $s5, i $s4 and the angle step / live count $s3, and its frame is 8 bytes smaller
(0x50: three dead-pseudo slots, this build four); this build rec $s4, i $s3, step $s5. Tried:
one local for step and live, the sound test as == 0
Lane 12: the permuter's only exact state (frame included) adds a never-read `live = 0;` in
case 1 before `angle = 0;` (steering, not taken); live = 0 once before the switch, live shared
with step (R30) or with angle: worse. The extra slot is not the switch index's: matched sibling
E06C keeps all four dead pseudos (three loop entry tests and the switch index)
Lane 43: priorities (cc1 -dg) i 0.65, rec 0.57, live 0.43; retail needs live > i > rec (two more
references to live would do). move in step 1 (as cdef08 F2B8): unchanged; move for every step-2
access: worse (77 words, EU 49)
Lane 67: i per case block and move->unk_1C.vz += 10 (EU's code adds through move): EU 19 -> 8
words (left: case 1's i / angle / step rotate), US 55 -> 57. Retail's rec ($s5) comes after
three case locals in global-alloc's order; here rec (#18) still precedes them all
================
*/
void func_8017E45C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     angle;
    s32                     step;
    s32                     live;

    if ( !( rec->unk_6 % 24 ) ) {
        func_800641E0( 9 );
    }
    rec->unk_6++;
    switch ( rec->unk_0 ) {
    case 1: {
        s32 i;

        entry = rec->unk_8;
        rec->unk_0++;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = 0;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        break;
    }
    case 2: {
        s32 i;

        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( entry->unk_4.unk_0 != 0 ) {
                    entry->unk_4.unk_0--;
                } else {
                    move->unk_1C.vz += 10;
                }
                func_8006CF9C( func_800A1918( &entry->unk_4, move->unk_1C.vy,
                                              move->unk_1C.vz ),
                               &obj->unk_4 );
                if ( move->unk_1C.vz < rec->unk_8[0].unk_4.unk_4 ) {
                    live++;
                } else {
                    move->unk_1C.vz = rec->unk_8[0].unk_4.unk_4;
                    entry->unk_4.unk_8 = rand() % 8 * 2 + 16;
                }
            }
        }
        if ( !live ) {
            rec->unk_0++;
        }
        break;
    }
    case 3: {
        s32 i;

        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( move->unk_8 != 0 ) {
                    move->unk_8--;
                } else {
                    move->unk_2C.vy += 0xA00;
                    func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                                   &obj->unk_4 );
                }
                if ( move->unk_2C.vy < 0 ) {
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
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
}
#endif

/*
================
func_8017E82C

Effect handler, as cdef01 func_8017F90C but the models face half a turn more when the record
target is a party unit, and when nothing is left func_8017CDA4 runs from the unit on the target
before the record ends
================
*/
void func_8017E82C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    model->unk_1 |= 0x4;
                    model->unk_2 = 6;
                    func_8006CF9C( move, &model->unk_4 );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                           entry->unk_4.unk_1C.vz, entry->unk_4.unk_1C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_1C.vy,
                                                           entry->unk_4.unk_1C.vz );
                    model->unk_4.unk_1C.vy = 0;
                    entry->unk_4.unk_0 = 16;
                    entry->unk_4.unk_4 = 16;
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    entry->unk_4.unk_0 = 16;
                    entry->unk_4.unk_4 = 16;
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        func_80079FDC( ctx );
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    prev = move->unk_2C;
                    func_8006C250( move );
                    next = move->unk_2C;
                    move->unk_2C = prev;
                    func_8006CF9C( move, &model->unk_4 );
                    prev = move->unk_1C;
                    move->unk_1C = next;
                    dy = move->unk_C.vy - move->unk_2C.vy;
                    dxz = func_8006CFF4( move );
                    dist = SquareRoot0( dy * dy + dxz * dxz );
                    model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                    move->unk_1C = prev;
                    if ( move->unk_4 <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( !( move->unk_4 & 3 ) ) {
                        func_800A1BB0( ctx, 0, 0x69, move->unk_2C, 0x7D00 );
                    }
                    if ( move->unk_4 > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            func_8017CDA4( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0,
                           D_8012D3F0[rec - D_800D2CDC].unk_4 );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
            return;
        }
        break;
    default:
        return;
    }
    func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
}

/*
================
func_8017EDDC

Effect handler. Step 1: each model entry, on its first frame (16 frames left), shows its model,
scales it by the record's D_8012D3F0 word unk_C (in 1/60 steps, a quarter of it kept as the
entry's shrink step) and runs func_8006DCA0 on the record unit's func_80071C04; it places the
model, and when the delay runs out moves the record on with 4 frames left. Step 2: each model
shrinks by its step until its frames run out, then is dropped; the record ends when no entry
is left, and takes one from D_800D3034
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
                // RULE-EXCEPTION: R30, scale is also the shrink step here: retail keeps both in
                // one register (a second local moves the index and scale of step 1)
                scale = entry->unk_4.unk_8;
                model->unk_4.unk_1C.vx -= scale;
                model->unk_4.unk_1C.vy -= scale;
                model->unk_4.unk_1C.vz -= scale;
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
