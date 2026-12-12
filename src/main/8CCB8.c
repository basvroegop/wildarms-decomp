// 8CCB8.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <rand.h>

// .sdata
s16     D_800D28D8 = 1;
s16     D_800D28DA = 0;
RECT    D_800D28DC = { 8, 16, 160, 208 };
RECT    D_800D28E4 = { 168, 16, 144, 208 };
RECT    D_800D28EC = { 192, 36, 96, 48 };
RECT    D_800D28F4 = { 56, 80, 208, 80 };
RECT    D_800D28FC = { 8, 64, 304, 48 };
RECT    D_800D2904 = { 8, 120, 304, 48 };
RECT    D_800D290C = { 0, 0, 32, 32 };
RECT    D_800D2914 = { 16, 56, 288, 96 };
RECT    D_800D291C = { 16, 152, 288, 48 };
RECT    D_800D2924 = { 80, 72, 160, 64 };

s16     D_800D2E68;                 /* .sbss commons: this unit reaches them through $gp */
s16     D_800D2C84;
s16     D_800D2C40;
s16     D_800D2C4A;

// .sbss, in retail order (func_800A4794 and func_800A5AC4 reach D_800D2B20's bytes as $gp + 1
// and + 2, which aspsx does only in the unit's own section, never in a common)
static CVECTOR D_800D2B20;  // a colour, r = g = b (func_800A4794, func_800A5AC4)
// R36: declared, unused; nothing reads or writes these 4 bytes, and EU's .sbss has the same gap
// between the colour and the flag (gp + 0x9E4, make eucheck's counterparts of the users)
static s32     D_800D2B24;
static s16     D_800D2B28;  // set while func_800A6DE8 enters the menu below again

/*
================
func_8009D8D8

The unk_4 of slot i of character 0's list (D_80133DD8.unk_374)
================
*/
u16 func_8009D8D8( s32 i )
{
    return D_80133DD8.unk_374[i].unk_4;
}

/*
================
func_8009D8F8

Takes one from the count of the list slot the command of party unit 0 names
================
*/
u16 func_8009D8F8( UnkCtx_80071C48 *ctx )
{
    s32 i = ctx->unk_25E8->unk_1C[0].unk_128->unk_2;

    D_80133DD8.unk_374[i].unk_4--;
    return D_80133DD8.unk_374[i].unk_4;
}

/*
================
func_8009D950

Empty
================
*/
void func_8009D950( void )
{
}

/*
================
func_8009D958

Empty
================
*/
void func_8009D958( void )
{
}

/*
================
func_8009D960

func_8006C054 with chance raised by D_800CA688 of party unit 0's unk_DE[8]
================
*/
s32 func_8009D960( UnkCtx_80071C48 *ctx, s32 range, s32 chance )
{
    return func_8006C054( range, chance + D_800CA688[ctx->unk_25E8->unk_1C[0].unk_DE[8]] );
}

/*
================
func_8009D99C

One try of list slot i for party unit 0: by the chance of func_800AB988( i ) in 100 (always for
unk_F9 1 or 4), func_800AB91C( i ) * 10 plus 15 a level (unk_1C + 1), three times that for unk_F9
4, at most 0x7FFF; -1 when the try fails
================
*/
s32 func_8009D99C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 i )
{
    UnkUnit_80071C48    *unit;
    s32                 value;

    unit = &ctx->unk_25E8->unk_1C[0];
    // RULE-EXCEPTION: R25, both undeclared: retail uses their s16 results unextended (97C70.h)
    if ( func_8006C054( 100, func_800AB988( i ) ) || unit->unk_F9 == 1 || unit->unk_F9 == 4 ) {
        value = func_800AB91C( i ) * 10 + ( unit->unk_1C + 1 ) * 15;
        if ( unit->unk_F9 == 4 ) {
            value *= 3;
        }
        if ( value > 0x7FFF ) {
            value = 0x7FFF;
        }
    } else {
        value = -1;
    }
    return value;
}

/*
================
func_8009DA64

The target's unk_154: n tries of func_8009D99C on list slot i, less the target's unk_DE[5] (at
least 0); a failed try is kept, -1 with nothing done
================
*/
s32 func_8009DA64( UnkCtx_80071C48 *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n )
{
    UnkUnit_80071C48    *target;
    s32                 try = 0;
    s32                 total = 0;
    s32                 result = 0;
    s32                 value;

    target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    while ( try < n ) {
        value = func_8009D99C( ctx, target, i );
        if ( value < 0 ) {
            target->unk_154 = value;
        } else {
            total += value;
        }
        try++;
    }
    if ( total != 0 ) {
        value = total - target->unk_DE[5];
        if ( value < 0 ) {
            value = 0;
        }
    } else {
        value = -1;
    }
    target->unk_154 = value;
    return result;
}

/*
================
func_8009DB60

The target's unk_154: n tries of func_8009D99C on list slot i, each less the target's unk_DE[5]
and divided by 6; a failed try is kept, -1 with nothing done
================
*/
s32 func_8009DB60( UnkCtx_80071C48 *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n )
{
    UnkUnit_80071C48    *target;
    s32                 try = 0;
    s32                 total = 0;
    s32                 result = 0;
    s32                 value;

    target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    while ( try < n ) {
        value = func_8009D99C( ctx, target, i );
        if ( value < 0 ) {
            target->unk_154 = value;
        } else if ( value - target->unk_DE[5] >= 0 ) {
            total += ( value - target->unk_DE[5] ) / 6;
        }
        try++;
    }
    if ( total != 0 ) {
        target->unk_154 = total;
    } else {
        target->unk_154 = -1;
    }
    return result;
}

/*
================
func_8009DC80

Runs the D_800CA690 handler of kind D_800D2C58->unk_E[0] on the character in party slot
D_800D2C58->unk_4, or on -1 when the kind's target field has bit 3 (func_8009D888)
================
*/
// R36: falls off the end, as retail
s32 func_8009DC80( void )
{
    s32 kind;
    s32 target;

    kind = D_800D2C58->unk_E[0];
    if ( func_8009D888( kind ) & 8 ) {
        target = -1;
    } else {
        target = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_4];
    }
    if ( D_800CA690[kind] != NULL ) {
        D_800CA690[kind]( kind, target );
    }
}

/*
================
func_8009DD08

Runs the D_800CA690 handler of the kind of party unit 0's command on its targets: the unit of
slot, or with slot -1 the command's slot; slot -1 there means every unit of the group, and group
-1 every unit of every group in use (target: the slot in effect). Returns the last handler's
result
================
*/
s32 func_8009DD08( UnkCtx_80071C48 *ctx, s32 slot, s32 n )
{
    UnkCmd_8008EE10     *cmd;
    s32                 kind;
    s32                 i;
    s32                 group;
    UnkGroup_80071C48   *grp;
    s32                 g;
    s32                 k;
    s32                 j;
    s32                 result;
    s32                 target;

    cmd = ctx->unk_25E8->unk_1C[0].unk_128;
    kind = cmd->unk_1;
    i = cmd->unk_2;
    group = cmd->unk_4;
    target = ( slot == -1 ) ? cmd->unk_6 : slot;
    if ( group == 4 ) {
        if ( target == -1 ) {
            for ( g = 0; g < D_800D2E68; g++ ) {
                result = D_800CA690[kind]( ctx, kind, i, 4, ctx->unk_50.unk_14[group].unk_C[g], n );
            }
        } else {
            result = D_800CA690[kind]( ctx, kind, i, 4, target, n );
        }
    } else if ( group == -1 ) {
        for ( g = 0; g < ctx->unk_50.unk_0; g++ ) {
            k = ctx->unk_50.unk_4[g];
            grp = &ctx->unk_50.unk_14[k];
            for ( j = 0; j < grp->unk_A; j++ ) {
                result = D_800CA690[kind]( ctx, kind, i, k, grp->unk_C[j], n );
            }
        }
    } else if ( target == -1 ) {
        grp = &ctx->unk_50.unk_14[group];
        for ( j = 0; j < grp->unk_A; j++ ) {
            result = D_800CA690[kind]( ctx, kind, i, group, grp->unk_C[j], n );
        }
    } else {
        result = D_800CA690[kind]( ctx, kind, i, group, target, n );
    }
    return result;
}

/*
================
func_8009DFD8

The D_80016460 record of id's kind (its low four bits)
================
*/
UnkEntry_80016460 *func_8009DFD8( s32 id )
{
    return &D_80016460[id & 0xF];
}

/*
================
func_8009DFF8

Flag 0x1 or 0x2 of id's D_80016460 record, by D_800D2C50 bit 30
================
*/
s32 func_8009DFF8( s32 id )
{
    u16 flags = func_8009DFD8( id )->unk_4_0;

    return ( D_800D2C50 & 0x40000000 ) ? ( flags & 0x1 ) : ( flags & 0x2 );
}

/*
================
func_8009E040

The 5-bit target field of id's D_80016460 record
================
*/
s32 func_8009E040( s32 id )
{
    return func_8009DFD8( id )->unk_4_2;
}

/*
================
func_8009E06C

The chance class (unk_0) of id's D_80016460 record
================
*/
s32 func_8009E06C( s32 id )
{
    return func_8009DFD8( id )->unk_0;
}

/*
================
func_8009E090

The unk_8 of id's D_80016460 record
================
*/
s32 func_8009E090( s32 id )
{
    return func_8009DFD8( id )->unk_8;
}

/*
================
func_8009E0B4

1 when character 1 can pay for slot i of its list (D_80133DD8.unk_3A4): the entry's cost
against the character's unk_8
================
*/
s32 func_8009E0B4( s32 i )
{
    return D_80133DD8.unk_14[1].unk_8 - D_80133DD8.unk_3A4[i].unk_1 >= 0;
}

/*
================
func_8009E0E0

Character 1 pays for slot i of its list; 1 when it can still pay for it again
================
*/
s32 func_8009E0E0( UnkUnit_80071C48 *unit, s32 i )
{
    D_80133DD8.unk_14[1].unk_8 -= D_80133DD8.unk_3A4[i].unk_1;
    func_80070160( unit );
    return D_80133DD8.unk_14[1].unk_8 - D_80133DD8.unk_3A4[i].unk_1 >= 0;
}

/*
================
func_8009E154

Empty
================
*/
void func_8009E154( void )
{
}

/*
================
func_8009E15C

Empty
================
*/
void func_8009E15C( void )
{
}

/*
================
func_8009E164

func_8006C054 with chance raised by D_800CA6B0 of party unit 1's unk_DE[8]
================
*/
s32 func_8009E164( UnkCtx_80071C48 *ctx, s32 range, s32 chance )
{
    return func_8006C054( range, chance + D_800CA6B0[ctx->unk_25E8->unk_1C[1].unk_DE[8]] );
}

/*
================
func_8009E1A0

percent of twice party unit 1's unk_DE[4] less target's unk_DE[5], 0 when that is negative
================
*/
s32 func_8009E1A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 percent )
{
    s32 value = ctx->unk_25E8->unk_1C[1].unk_DE[4] * 2 - target->unk_DE[5];

    if ( value < 0 ) {
        return 0;
    }
    return value * percent / 100;
}

/*
================
func_8009E1F0

percent of twice party unit 1's unk_DE[4]
================
*/
s32 func_8009E1F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 percent )
{
    return ctx->unk_25E8->unk_1C[1].unk_DE[4] * ( percent << 1 ) / 100;
}

/*
================
func_8009E228

At id's D_80016460 chance, sets the target's state bit 4 with the record's count; the
target's unk_154 is func_8009E1A0 on the record's amount
================
*/
s32 func_8009E228( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    UnkEntry_80016460   *entry = &D_80016460[id];
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];

    if ( func_8006C054( 100, entry->unk_7 ) && !func_8007FEF0( target, 4 ) ) {
        func_80070600( target, target->unk_1D, 4 );
        target->unk_24[4] = entry->unk_6;
    }
    target->unk_154 = func_8009E1A0( ctx, target, entry->unk_2 );
    return 1;
}

/*
================
func_8009E300

D_800D28D8: party unit 1's unk_C as a share of its unk_10, 0 below a tenth, then 1..4 at 40, 70
and 99 percent. arg1 is never read (its only caller, func_8008B468, passes 0)
================
*/
void func_8009E300( UnkCtx_80071C48 *ctx, s32 arg1 )
{
    UnkUnit_80071C48 *unit = &ctx->unk_25E8->unk_1C[1];

    if ( unit->unk_C * 100 < unit->unk_10 * 10 ) {
        D_800D28D8 = 0;
    } else if ( unit->unk_C * 100 < unit->unk_10 * 40 ) {
        D_800D28D8 = 1;
    } else if ( unit->unk_C * 100 < unit->unk_10 * 70 ) {
        D_800D28D8 = 2;
    } else if ( unit->unk_C * 100 < unit->unk_10 * 99 ) {
        D_800D28D8 = 3;
    } else {
        D_800D28D8 = 4;
    }
}

/*
================
func_8009E3A4

At id's D_80016460 chance, the target's unk_154 is func_8009E1A0 on the record's amount: for id
6 its unk_6 unless the target is the one of D_800D3050 and D_800D303C, for id 15 the
D_800CA6B8 entry of D_800D28D8; -1 otherwise
================
*/
s32 func_8009E3A4( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    UnkEntry_80016460   *entry = &D_80016460[id];
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    s32                 amount;

    if ( func_8006C054( 100, entry->unk_7 ) ) {
        switch ( id ) {
        case 15:
            amount = D_800CA6B8[D_800D28D8];
            break;
        case 6:
            if ( D_800D3050 != group || D_800D303C != slot ) {
                amount = entry->unk_6;
                break;
            }
        default:
            amount = entry->unk_2;
            break;
        }
        target->unk_154 = func_8009E1A0( ctx, target, amount );
    } else {
        target->unk_154 = -1;
    }
    return 1;
}

/*
================
func_8009E4E0

Raises a target above 0 by id's D_80016460 percentage of its unk_10 (up to it) and shows the
gain
================
*/
s32 func_8009E4E0( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    UnkEntry_80016460   *entry = &D_80016460[id];
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    s32                 heal;
    s32                 old;

    func_800701DC( target, 8 );
    heal = target->unk_10 * entry->unk_2 / 100;
    old = target->unk_C;
    if ( old > 0 ) {
        target->unk_C = old + heal;
        if ( target->unk_C > target->unk_10 ) {
            target->unk_C = target->unk_10;
        }
        target->unk_154 = target->unk_C - old;
        func_8006D880( ctx, target->unk_0 );
    } else {
        target->unk_154 = 0;
    }
    func_8007DDBC( 5, group, slot );
    func_8007012C( target );
    return 1;
}

/*
================
func_8009E614

An item handler: target's unk_154 is func_8009E1A0 of id's D_80016460 amount. Before that,
once per target (unit flag 0x4000), with the chance unk_80[3] of its unk_8 the party gets one
of entry unk_80[2] (func_80051568, when there is room): message 13; else message 0x3F (the
chance or the room failed) or 0x44 (taken before, or no chance)
================
*/
s32 func_8009E614( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    UnkEntry_80016460   *entry = &D_80016460[id];

    if ( !( target->unk_100 & 0x4000 ) && target->unk_8->unk_80[3] != 0 ) {
        if ( func_8006C054( 100, target->unk_8->unk_80[3] )
             && !func_80051568( target->unk_8->unk_80[2], 1 ) ) {
            func_8007D660( 13, 0, target->unk_8->unk_80[2], 0, 0, 0 );
            target->unk_100 |= 0x4000;
        } else {
            func_8007D660( 0x3F, 0, target->unk_8->unk_80[2], 0, 0, 0 );
        }
    } else {
        func_8007D660( 0x44, 0, target->unk_8->unk_80[2], 0, 0, 0 );
    }
    target->unk_154 = func_8009E1A0( ctx, target, entry->unk_2 );
    return 1;
}

/*
================
func_8009E754

The target's unk_154: half its unk_C (at least 1) at id's D_80016460 chance, unless its
unk_8 has flag 0x8000; -1 otherwise
================
*/
s32 func_8009E754( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    s32                 value;

    if ( func_8009E164( ctx, 100, D_80016460[id].unk_7 ) && !( target->unk_8->unk_88 & 0x8000 ) ) {
        value = target->unk_C / 2;
        if ( value <= 0 ) {
            value = 1;
        }
    } else {
        value = -1;
    }
    target->unk_154 = value;
    return 1;
}

/*
================
func_8009E814

At id's D_80016460 chance, sets the target's state bit 9 (its unk_154 its unk_C), unless its
unk_8 has flag 0x8000 or it has bit 0xB of unk_F5 or state bit 0x1E; -1 otherwise
================
*/
s32 func_8009E814( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    UnkEntry_80016460   *entry = &D_80016460[id];

    if ( !( target->unk_8->unk_88 & 0x8000 ) && func_8009E164( ctx, 100, entry->unk_7 )
         && !func_800705D0( target->unk_F5, 0xB ) && !func_800705D0( target->unk_1D, 0x1E ) ) {
        func_80070600( target, target->unk_1D, 9 );
        target->unk_154 = target->unk_C;
    } else {
        target->unk_154 = -1;
    }
    return 1;
}

/*
================
func_8009E908

Clears the target's state bit 3 (its unk_154 then func_8009E1F0 on id's amount), or sets it
at id's D_80016460 chance with a count of 0 or the record's unk_6; -1 otherwise
================
*/
s32 func_8009E908( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    UnkEntry_80016460   *entry = &D_80016460[id];

    if ( !( target->unk_8->unk_88 & 0x8000 ) ) {
        if ( !func_800705D0( target->unk_1D, 3 ) ) {
            if ( func_8009E164( ctx, 100, entry->unk_7 ) ) {
                func_80070600( target, target->unk_1D, 3 );
                target->unk_24[3] = ( rand() & 1 ) ? 0 : entry->unk_6;
                return 1;
            }
        } else {
            func_80070670( target, target->unk_1D, 3 );
            target->unk_154 = func_8009E1F0( ctx, target, entry->unk_2 );
            return 1;
        }
    }
    target->unk_154 = -1;
    return 1;
}

/*
================
func_8009EA30

The chance of D_80016460[7]: unk_7 on the first try (which resets the count), then unk_8 for up
to ten more; counts the hits
================
*/
s32 func_8009EA30( UnkCtx_80071C48 *ctx, s32 tries )
{
    s32 result = 0;

    if ( tries == 0 ) {
        D_800D28DA = 0;
        if ( func_8006C054( 100, D_80016460[7].unk_7 ) ) {
            D_800D28DA++;
            result = 1;
        }
    } else if ( D_800D28DA < 10 ) {
        if ( func_8009E164( ctx, 100, D_80016460[7].unk_8 ) ) {
            D_800D28DA++;
            result = 1;
        }
    }
    return result;
}

/*
================
func_8009EAB4

The target's unk_154: func_8009E1A0 on id's D_80016460 amount times the count of
func_8009EA30, or -1 with no hits
================
*/
s32 func_8009EAB4( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    UnkEntry_80016460   *entry = &D_80016460[id];

    if ( D_800D28DA != 0 ) {
        target->unk_154 = func_8009E1A0( ctx, target, entry->unk_2 * D_800D28DA );
    } else {
        target->unk_154 = -1;
    }
    return 1;
}

/*
================
func_8009EB60

Runs the D_800CA6C4 handler of id D_800D2C58->unk_E[1] on the character in party slot
D_800D2C58->unk_4, or on -1 when the id's target field has bit 3 (func_8009E040)
================
*/
// R36: falls off the end, as retail
s32 func_8009EB60( void )
{
    s32 id;
    s32 target;

    id = D_800D2C58->unk_E[1];
    if ( func_8009E040( id ) & 8 ) {
        target = -1;
    } else {
        target = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_4];
    }
    if ( D_800CA6C4[id] != NULL ) {
        D_800CA6C4[id]( id, target );
    }
}

/*
================
func_8009EBE8

Runs the D_800CA6C4 handler of the item id (its low four bits) of party unit 1's command on its
targets: the unit of the command's group and slot, every party member (slot -1 of group 4),
every unit of the groups in use (group -1) or of the group (slot -1); then updates every unit
(func_8007FA2C) and pays for the list slot (func_8009E0E0). Returns the last handler's result
================
*/
s32 func_8009EBE8( UnkCtx_80071C48 *ctx )
{
    UnkCmd_8008EE10     *cmd;
    s32                 id;
    s32                 i;
    UnkUnit_80071C48    *unit;
    s32                 group;
    s32                 slot;
    UnkGroup_80071C48   *grp;
    s32                 g;
    s32                 k;
    s32                 j;
    s32                 result;

    unit = &ctx->unk_25E8->unk_1C[1];
    cmd = unit->unk_128;
    id = cmd->unk_1 & 0xF;
    i = cmd->unk_2;
    group = cmd->unk_4;
    slot = cmd->unk_6;
    if ( group == 4 ) {
        if ( slot == -1 ) {
            for ( g = 0; g < D_800D2E68; g++ ) {
                result = D_800CA6C4[id]( ctx, id, i, 4, ctx->unk_50.unk_14[group].unk_C[g] );
            }
        } else {
            result = D_800CA6C4[id]( ctx, id, i, 4, slot );
        }
    } else if ( group == -1 ) {
        for ( g = 0; g < ctx->unk_50.unk_0; g++ ) {
            k = ctx->unk_50.unk_4[g];
            grp = &ctx->unk_50.unk_14[k];
            for ( j = 0; j < grp->unk_A; j++ ) {
                result = D_800CA6C4[id]( ctx, id, i, k, grp->unk_C[j] );
            }
        }
    } else if ( slot == -1 ) {
        grp = &ctx->unk_50.unk_14[group];
        for ( j = 0; j < grp->unk_A; j++ ) {
            result = D_800CA6C4[id]( ctx, id, i, group, grp->unk_C[j] );
        }
    } else {
        result = D_800CA6C4[id]( ctx, id, i, group, slot );
    }
    func_8007FA2C( 1 );
    func_8009E0E0( unit, i );
    return result;
}

/*
================
func_8009EEB8

The D_8001CC84 record of id
================
*/
UnkEntry_8001CC84 *func_8009EEB8( s32 id )
{
    return &D_8001CC84[id];
}

/*
================
func_8009EED4
================
*/
s32 func_8009EED4( s32 id )
{
    return func_8009EEB8( id )->unk_2_0 & 0x1;
}

/*
================
func_8009EEF8
================
*/
s32 func_8009EEF8( s32 id )
{
    return func_8009EEB8( id )->unk_2_0 & 0x2;
}

/*
================
func_8009EF1C
================
*/
s32 func_8009EF1C( s32 id )
{
    return func_8009EEB8( id )->unk_2_2;
}

/*
================
func_8009EF48

At id's D_8001CC84 chance, sets state bit of the unit of group and slot (bit 9 not on one with
state bit 0x1E or bit 0xB of unk_F5), with its count and side effects for bits 3, 4 and 8;
returns whether the bit is set
================
*/
s32 func_8009EF48( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot, s32 bit )
{
    UnkEntry_8001CC84   *entry = &D_8001CC84[id];
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];

    if ( bit == 9
         && ( func_800705D0( target->unk_1D, 0x1E ) || func_800705D0( target->unk_F5, 0xB ) ) ) {
        return 0;
    }
    if ( func_8006C054( 100, entry->unk_5 ) && !func_8007FEF0( target, bit ) ) {
        func_80070600( target, target->unk_1D, bit );
        switch ( bit ) {
        case 3:
            target->unk_24[3] = -6;
            func_8006DE08( 0, group, slot );
            func_8006DEA4( 0, group, slot );
            func_80070670( target, target->unk_1D, 0x2B );
            break;
        case 4:
            target->unk_24[4] = -4;
            if ( func_800705D0( target->unk_1D, 3 ) || func_800705D0( target->unk_1D, 8 ) ) {
                func_8006DE08( 0, group, slot );
                target->unk_10D = 0;
            } else {
                func_80083B1C( ctx, target->unk_110 );
                target->unk_10D = 0;
            }
            func_8006DEA4( 0, group, slot );
            break;
        case 8:
            target->unk_24[8] = -3;
            func_8006DE08( 0, group, slot );
            func_8006DEA4( 0, group, slot );
            func_80070670( target, target->unk_1D, 0x2B );
            func_8006DCA0( ctx, target->unk_1D0, -1, 1 );
            break;
        }
    }
    return func_800705D0( target->unk_1D, bit );
}

/*
================
func_8009F188

The target's unk_154: id's D_8001CC84 percentage of func_8006C180 on twice unit's unk_DE[4] less
the target's unk_DE[5]
================
*/
s32 func_8009F188( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];
    s32                 value;

    value = func_8006C180( unit->unk_DE[4] * 2 - target->unk_DE[5], 10, 0 );
    return target->unk_154 = value * func_8009EEB8( id )->unk_0 / 100;
}

/*
================
func_8009F244

The target's unk_154: id's D_8001CC84 percentage of func_8006C180 on twice unit's unk_DE[4]
================
*/
s32 func_8009F244( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];
    s32                 value;

    value = func_8006C180( unit->unk_DE[4] * 2, 10, 0 );
    return target->unk_154 = value * func_8009EEB8( id )->unk_0 / 100;
}

/*
================
func_8009F2F8

The target's unk_154: func_8006C180 on id's D_8001CC84 percentage of the target's unk_10
================
*/
s32 func_8009F2F8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48 *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];

    return target->unk_154 = func_8006C180( target->unk_10 * func_8009EEB8( id )->unk_0 / 100, 10, 0 );
}

/*
================
func_8009F398

The target's unk_154: func_8006C180 on unit's unk_DE[2] times id's D_8001CC84 value, less the
target's unk_DE[6]
================
*/
s32 func_8009F398( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48 *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];

    return target->unk_154 = func_8006C180( unit->unk_DE[2] * func_8009EEB8( id )->unk_0
                                            - target->unk_DE[6], 10, 0 );
}

/*
================
func_8009F430
================
*/
s32 func_8009F430( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    return func_8009EF48( unit, id, group, slot, 1 );
}

/*
================
func_8009F454

With state bit 0xE set, lowers the target's value of that bit by id's D_8001CC84 amount (to
-100 at most) and shows the change
================
*/
s32 func_8009F454( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkUnit_80071C48    *target;
    // RULE-EXCEPTION: R30, the test's result and then the old value: with a local of its own
    // for the result, slot and group trade $s1/$s2 against retail
    s32                 n;

    n = func_8009EF48( unit, id, group, slot, 0xE );
    if ( n ) {
        target = &ctx->unk_50.unk_14[group].unk_1C[slot];
        n = target->unk_5C[0xE];
        target->unk_5C[0xE] -= func_8009EEB8( id )->unk_0;
        if ( target->unk_5C[0xE] < -100 ) {
            target->unk_5C[0xE] = -100;
        }
        func_8007D660( 0x32, group, slot, n - target->unk_5C[0xE], 0, 0 );
    }
    return 1;
}

/*
================
func_8009F540
================
*/
s32 func_8009F540( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    return func_8009EF48( unit, id, group, slot, 3 );
}

/*
================
func_8009F564
================
*/
s32 func_8009F564( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    return func_8009EF48( unit, id, group, slot, 4 );
}

/*
================
func_8009F588
================
*/
s32 func_8009F588( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    return func_8009EF48( unit, id, group, slot, 0 );
}

/*
================
func_8009F5A8
================
*/
s32 func_8009F5A8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    return func_8009EF48( unit, id, group, slot, 2 );
}

/*
================
func_8009F5CC
================
*/
s32 func_8009F5CC( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    if ( func_8009EF48( unit, id, group, slot, 7 ) ) {
        func_8007D660( 0x45, group, slot, 0, 0, 0 );
    }
    return 1;
}

/*
================
func_8009F62C
================
*/
s32 func_8009F62C( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    return func_8009EF48( unit, id, group, slot, 6 );
}

/*
================
func_8009F650

Returns 1
================
*/
s32 func_8009F650( void )
{
    return 1;
}

/*
================
func_8009F658

Returns 1
================
*/
s32 func_8009F658( void )
{
    return 1;
}

/*
================
func_8009F660

unit takes id's D_8001CC84 percentage of the target's unk_10 into its unk_C, up to its
unk_10, and shows the gain
================
*/
s32 func_8009F660( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkEntry_8001CC84   *entry = &D_8001CC84[id];
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];
    s32                 old = unit->unk_C;
    s32                 gain = unit->unk_10 - old;
    s32                 take = target->unk_10 * entry->unk_0 / 100;

    if ( take < gain ) {
        gain = take;
    }
    unit->unk_C = old + gain;
    if ( unit->unk_C > unit->unk_10 ) {
        unit->unk_C = unit->unk_10;
    }
    unit->unk_154 = target->unk_154 = unit->unk_C - old;
    func_8007DDBC( 5, unit->unk_2, unit->unk_0 );
    unit->unk_154 = 0;
    func_8007012C( unit );
    return 1;
}

/*
================
func_8009F76C

Steals for unit: collects the inventory slots whose entry is one of the 16 kinds of
D_800CA704 and has a count left after the items the party's later commands (from ctx->unk_28
on) will use up; unless unit already holds one (unk_10C), takes one at random into unk_10B
(unk_10C 100) and message 0x41, else message 0x3F; then func_8009F188
================
*/
s32 func_8009F76C( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkStruct_800139CC  *rec;
    UnkUnit_80071C48    *member;
    s32                 n = 0;
    s32                 i;
    s32                 j;
    s32                 k;
    s32                 g;
    s32                 s;
    s32                 count;
    s32                 entry;
    s32                 msg;

    for ( i = 0; i < 0x100; i++ ) {
        count = D_80133DD8.unk_274[i];
        entry = D_80133DD8.unk_174[i];
        if ( count == 0 ) {
            continue;
        }
        for ( k = ctx->unk_28 + 1; k < ctx->unk_C; k++ ) {
            g = ctx->unk_10[k] >> 8;
            s = ctx->unk_10[k] & 0xFF;
            if ( g != 4 ) {
                continue;
            }
            rec = func_8004702C( entry );
            member = &ctx->unk_50.unk_14[g].unk_1C[s];
            if ( ( member->unk_110[0].unk_0 & 0xF ) == 4 && member->unk_110[0].unk_1 == entry ) {
                count -= rec->unk_2.half & 0x1;
            }
            if ( s == 1 && ( member->unk_110[1].unk_0 & 0xF ) == 4
                 && member->unk_110[1].unk_1 == entry ) {
                count -= rec->unk_2.half & 0x1;
            }
        }
        if ( count == 0 ) {
            continue;
        }
        for ( j = 0; j < 16; j++ ) {
            if ( D_80133DD8.unk_174[i] == D_800CA704[j] ) {
                D_8010E6C0[n++] = i;
            }
        }
    }
    if ( n != 0 && unit->unk_10C == 0 ) {
        i = rand() % n;
        unit->unk_10B = D_80133DD8.unk_174[D_8010E6C0[i]];
        unit->unk_10C = 100;
        D_80133DD8.unk_274[D_8010E6C0[i]]--;
        msg = 0x41;
    } else {
        msg = 0x3F;
    }
    // BUG: with nothing stolen i is still 256, past the slots: the message
    // names whatever entry D_8010E6C0[256] holds (message 0x3F presumably does not show it)
    // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
    func_8007D660( msg, 0, D_80133DD8.unk_174[D_8010E6C0[i]], 0, 0, 0 );
    return func_8009F188( unit, id, group, slot );
}

/*
================
func_8009FA58

Sets state bit 0x22 of unit, with a zero count
================
*/
s32 func_8009FA58( UnkUnit_80071C48 *unit )
{
    func_80070600( unit, unit->unk_1D, 0x22 );
    unit->unk_24[0x22] = 0;
    return 1;
}

/*
================
func_8009FA90

Takes half the damage of func_8009F188 from the money (D_80133DD8.unk_404), as much as there
is, to unit's unk_1D4; the target's unk_154 is halved
================
*/
s32 func_8009FA90( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];
    s32                 take;

    take = func_8009F188( unit, id, group, slot ) / 2;
    if ( take < 0 ) {
        take = 0;
    }
    if ( D_80133DD8.unk_404 - take < 0 ) {
        take = D_80133DD8.unk_404;
    }
    D_80133DD8.unk_404 -= take;
    target->unk_154 /= 2;
    func_8007D660( take != 0 ? 0x40 : 0x3F, group, slot, take, 0, 0 );
    unit->unk_1D4 += take;
    return 1;
}

/*
================
func_8009FBA0
================
*/
s32 func_8009FBA0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    func_8009EF48( unit, id, group, slot, 3 );
    return func_8009F244( unit, id, group, slot );
}

/*
================
func_8009FC08

The target's unk_154: its unk_C less its last digit (at least 1), or less 1 below 10

R36: falls off the end, like retail
================
*/
s32 func_8009FC08( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];
    s32                 value = target->unk_C;
    s32                 rem;
    s32                 cut;
    s32                 result;

    if ( value >= 10 ) {
        rem = value % 10;
        cut = 1;
        if ( rem != 0 ) {
            cut = rem;
        }
        result = value - cut;
    } else {
        result = value - 1;
    }
    target->unk_154 = result;
}

/*
================
func_8009FC98

Lowers the target's unk_14 by id's D_8001CC84 percentage of unit's unk_DE[4] (to 0 at most) and
shows the change
================
*/
s32 func_8009FC98( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];
    s32                 old = target->unk_14;

    target->unk_14 = old - unit->unk_DE[4] * D_8001CC84[id].unk_0 / 100;
    if ( target->unk_14 < 0 ) {
        target->unk_14 = 0;
    }
    target->unk_154 = target->unk_14 - old;
    func_8007DDBC( 4, group, slot );
    target->unk_154 = 0;
    func_800701A8( target );
    return 1;
}

/*
================
func_8009FD78
================
*/
s32 func_8009FD78( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    func_8009EF48( unit, id, group, slot, 4 );
    return func_8009F398( unit, id, group, slot );
}

/*
================
func_8009FDE0

func_8009EF48 with each bit of D_800CA714, at one chance in eight

R36: falls off the end, like retail
================
*/
s32 func_8009FDE0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    s32 i;

    for ( i = 0; i < 7; i++ ) {
        if ( !( rand() & 7 ) ) {
            func_8009EF48( unit, id, group, slot, D_800CA714[i] );
        }
    }
}

/*
================
func_8009FE80
================
*/
s32 func_8009FE80( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    func_8009EF48( unit, id, group, slot, 3 );
    return func_8009F398( unit, id, group, slot );
}

/*
================
func_8009FEE8
================
*/
s32 func_8009FEE8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48 *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];

    if ( func_8009EF48( unit, id, group, slot, 9 ) ) {
        target->unk_154 = target->unk_C;
    } else {
        target->unk_154 = -1;
    }
    return 1;
}

/*
================
func_8009FF68
================
*/
s32 func_8009FF68( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    if ( func_8009EF48( unit, id, group, slot, 7 ) ) {
        func_8007D660( 0x45, group, slot, 0, 0, 0 );
    }
    return func_8009F398( unit, id, group, slot );
}

/*
================
func_8009FFF0
================
*/
s32 func_8009FFF0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkUnit_80071C48    *target;

    if ( func_8009EF48( unit, id, group, slot, 9 ) ) {
        target = &ctx->unk_50.unk_14[group].unk_1C[slot];
        target->unk_154 = target->unk_C;
    } else {
        func_8009F398( unit, id, group, slot );
    }
    return 1;
}

/*
================
func_800A00AC
================
*/
s32 func_800A00AC( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkUnit_80071C48    *target;

    if ( func_8009EF48( unit, id, group, slot, 9 ) ) {
        target = &ctx->unk_50.unk_14[group].unk_1C[slot];
        target->unk_154 = target->unk_C;
    } else {
        func_8009F188( unit, id, group, slot );
    }
    return 1;
}

/*
================
func_800A0168
================
*/
s32 func_800A0168( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    func_8009EF48( unit, id, group, slot, 5 );
    return func_8009F188( unit, id, group, slot );
}

/*
================
func_800A01D0
================
*/
s32 func_800A01D0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    func_8009EF48( unit, id, group, slot, 3 );
    func_8009EF48( unit, id, group, slot, 4 );
    func_8009EF48( unit, id, group, slot, 2 );
    func_8009EF48( unit, id, group, slot, 1 );
    func_8009EF48( unit, id, group, slot, 7 );
    func_8009EF48( unit, id, group, slot, 0 );
    func_8009EF48( unit, id, group, slot, 6 );
    return func_8009F398( unit, id, group, slot );
}

/*
================
func_800A02DC

BUG: target is never set: retail stores through whatever the caller left in $s0 (the
function never computes the unit of group and slot, as func_8009F2F8 does)

R36: falls off the end, like retail
================
*/
s32 func_800A02DC( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48 *target;   // BUG: R36, used uninitialised

    target->unk_154 = func_8006C180( unit->unk_C * 3, 10, 0 );
}

/*
================
func_800A0318
================
*/
s32 func_800A0318( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    return func_8009F188( unit, id, group, slot );
}

/*
================
func_800A0338
================
*/
s32 func_800A0338( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    func_8009EF48( unit, id, group, slot, 8 );
    return func_8009F398( unit, id, group, slot );
}

/*
================
func_800A03A0
================
*/
s32 func_800A03A0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    func_8009EF48( unit, id, group, slot, 3 );
    func_8009EF48( unit, id, group, slot, 0 );
    func_8009EF48( unit, id, group, slot, 1 );
    func_8009EF48( unit, id, group, slot, 4 );
    return func_8009F188( unit, id, group, slot );
}

/*
================
func_800A0458
================
*/
s32 func_800A0458( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkUnit_80071C48    *target;

    if ( func_8009EF48( unit, id, group, slot, 9 ) ) {
        target = &ctx->unk_50.unk_14[group].unk_1C[slot];
        target->unk_154 = target->unk_C;
    } else {
        func_8009F188( unit, id, group, slot );
    }
    return 1;
}

/*
================
func_800A0514

Clears the fixed state bits of the unit of group and slot (func_80048FF8), starts func_8007D660
0x35 for it, then func_8009F398
================
*/
s32 func_800A0514( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    func_80048FF8( &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot] );
    func_8007D660( 0x35, group, slot, 0, 0, 0 );
    return func_8009F398( unit, id, group, slot );
}

/*
================
func_800A05C8

Sets the context's state bit 1, with a count of -10 and flag 0x20
================
*/
s32 func_800A05C8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48 *ctx = D_800D2DB8;

    func_80070600( NULL, ctx->unk_25EC.unk_0, 1 );
    ctx->unk_25EC.unk_2[1] = -10;
    ctx->unk_25EC.unk_12[1] |= 0x20;
    func_8007D660( 0x36, group, slot, 5, 0, 0 );
    return func_8009F398( unit, id, group, slot );
}

/*
================
func_800A0674

func_8009EF48 with each bit of D_800CA724, at one chance in eight; the target's unk_154 is
1..9

R36: falls off the end, like retail
================
*/
s32 func_800A0674( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkUnit_80071C48    *target;
    s32                 i;

    for ( i = 0; i < 4; i++ ) {
        if ( !( rand() & 7 ) ) {
            func_8009EF48( unit, id, group, slot, D_800CA724[i] );
        }
    }
    target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    target->unk_154 = rand() % 9 + 1;
}

/*
================
func_800A0788

Sets unit's state bit 0xB once (count -5, value raised by id's D_8001CC84 unk_5 to 100), then
bits 0xC, 0x10 and 0x18 as func_800A091C does
================
*/
s32 func_800A0788( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkEntry_8001CC84 *entry = &D_8001CC84[id];

    if ( !func_800705D0( unit->unk_1D, 0xB ) ) {
        func_80070600( unit, unit->unk_1D, 0xB );
        unit->unk_24[0xB] = -5;
        unit->unk_5C[0xB] += entry->unk_5;
        if ( unit->unk_5C[0xB] > 100 ) {
            unit->unk_5C[0xB] = 100;
        }
    }
    func_80070600( unit, unit->unk_1D, 0xC );
    unit->unk_5C[0xC] += entry->unk_5;
    if ( unit->unk_5C[0xC] > 10000 ) {
        unit->unk_5C[0xC] = 10000;
    }
    func_80070600( unit, unit->unk_1D, 0x10 );
    unit->unk_5C[0x10] += entry->unk_5;
    if ( unit->unk_5C[0x10] > 10000 ) {
        unit->unk_5C[0x10] = 10000;
    }
    func_80070600( unit, unit->unk_1D, 0x18 );
    unit->unk_5C[0x18] += entry->unk_5;
    if ( unit->unk_5C[0x18] > 100 ) {
        unit->unk_5C[0x18] = 100;
    }
    func_8007D660( 0x3B, group, slot, entry->unk_5, 0, 0 );
    return 1;
}

/*
================
func_800A091C

Sets unit's state bits 0xC, 0x10 and 0x18 and raises their values by id's D_8001CC84 unk_5
(to 10000, 10000 and 100)
================
*/
s32 func_800A091C( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkEntry_8001CC84 *entry = &D_8001CC84[id];

    func_80070600( unit, unit->unk_1D, 0xC );
    unit->unk_5C[0xC] += entry->unk_5;
    if ( unit->unk_5C[0xC] > 10000 ) {
        unit->unk_5C[0xC] = 10000;
    }
    func_80070600( unit, unit->unk_1D, 0x10 );
    unit->unk_5C[0x10] += entry->unk_5;
    if ( unit->unk_5C[0x10] > 10000 ) {
        unit->unk_5C[0x10] = 10000;
    }
    func_80070600( unit, unit->unk_1D, 0x18 );
    unit->unk_5C[0x18] += entry->unk_5;
    if ( unit->unk_5C[0x18] > 100 ) {
        unit->unk_5C[0x18] = 100;
    }
    func_8007D660( 0x3C, group, slot, entry->unk_5, 0, 0 );
    return 1;
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A0A54);
#ifdef NON_MATCHING
/*
================
func_800A0A54

Runs the D_800CA72C handler of the command's id of the acting unit on its targets: the unit of
the command's group and slot, every party member in the fight (slot -1 of group 4), every unit
of the groups in use (group -1) or of the group (slot -1); then updates every unit
(func_8007FA2C). Returns the last handler's result

NON_MATCHING: registers and one loop invariant: retail spills unit and keeps result in $fp
(this the other way round), and in the party loop hoists only D_800CA72C's base, where this
hoists &D_800CA72C[id] (US and EU both). Lane 64: grp = &ctx->unk_50.unk_14[4] inside the party loop
gives retail's ctx + 0x1E64 base after the entry test (EU 40 -> 11 words, US 51 -> 47); an inline
helper for the call, a target pointer and a grp set before the loop did not help
================
*/
s32 func_800A0A54( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48    *unit;
    s32                 id;
    s32                 group;
    s32                 slot;
    UnkGroup_80071C48   *grp;
    s32                 g;
    s32                 k;
    s32                 j;
    s32                 result;

    unit = &ctx->unk_50.unk_14[ctx->unk_2C].unk_1C[ctx->unk_30];
    id = unit->unk_128->unk_1;
    group = unit->unk_128->unk_4;
    slot = unit->unk_128->unk_6;
    if ( group == 4 ) {
        if ( slot == -1 ) {
            for ( g = 0; g < D_800D2E68; g++ ) {
                grp = &ctx->unk_50.unk_14[4];
                if ( grp->unk_1C[D_80134BD8.unk_0[g]].unk_C != 0 ) {
                    result = D_800CA72C[id]( unit, id, 4, D_80134BD8.unk_0[g] );
                }
            }
        } else {
            result = D_800CA72C[id]( unit, id, 4, slot );
        }
    } else if ( group == -1 ) {
        for ( g = 0; g < ctx->unk_50.unk_0; g++ ) {
            k = ctx->unk_50.unk_4[g];
            grp = &ctx->unk_50.unk_14[k];
            for ( j = 0; j < grp->unk_A; j++ ) {
                result = D_800CA72C[id]( unit, id, k, grp->unk_C[j] );
            }
        }
    } else if ( slot == -1 ) {
        grp = &ctx->unk_50.unk_14[group];
        for ( j = 0; j < grp->unk_A; j++ ) {
            result = D_800CA72C[id]( unit, id, group, grp->unk_C[j] );
        }
    } else {
        result = D_800CA72C[id]( unit, id, group, slot );
    }
    func_8007FA2C( 1 );
    return result;
}
#endif

/*
================
func_800A0D2C

The D_8001DA30 entry of id
================
*/
UnkEntry_8001DA30 *func_800A0D2C( s32 id )
{
    return &D_8001DA30[id];
}

/*
================
func_800A0D48

func_8009EF48 by id's D_8001DA30 chance
================
*/
s32 func_800A0D48( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot, s32 bit )
{
    UnkEntry_8001DA30   *entry = func_800A0D2C( id );
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];

    if ( bit == 9
         && ( func_800705D0( target->unk_1D, 0x1E ) || func_800705D0( target->unk_F5, 0xB ) ) ) {
        return 0;
    }
    if ( func_8006C054( 100, entry->unk_4 ) && !func_8007FEF0( target, bit ) ) {
        func_80070600( target, target->unk_1D, bit );
    }
    return func_800705D0( target->unk_1D, bit );
}

/*
================
func_800A0E40

The target's unk_154: func_8006C180 on unit's unk_DE[2] times id's D_8001DA30 value, at most 9999
================
*/
s32 func_800A0E40( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];
    s32                 value;

    value = func_8006C180( unit->unk_DE[2] * func_800A0D2C( id )->unk_0, 10, 0 );
    if ( value >= 10000 ) {
        value = 9999;
    }
    target->unk_154 = value;
    return value;
}

/*
================
func_800A0EE8
================
*/
s32 func_800A0EE8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48 *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];

    target->unk_154 = -1;
    if ( !( target->unk_8->unk_88 & 0x8000 ) && func_800A0D48( target, id, group, slot, 9 ) ) {
        target->unk_154 = target->unk_C;
    }
    return 1;
}

/*
================
func_800A0F88

Raises the target's state value 0xC by id's D_8001DA30 amount (to 999) and shows the change;
then state bit 0x2E (ids below 21) or 0x2F, with a count of -4, the other cleared
================
*/
s32 func_800A0F88( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkEntry_8001DA30   *entry = func_800A0D2C( id );
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_50.unk_14[group].unk_1C[slot];
    s32                 old;

    func_80070600( target, target->unk_1D, 0xC );
    old = target->unk_5C[0xC];
    target->unk_5C[0xC] += entry->unk_0;
    if ( target->unk_5C[0xC] >= 1000 ) {
        target->unk_5C[0xC] = 999;
    }
    func_8007D660( 0x2C, group, slot, target->unk_5C[0xC] - old, 0, 0 );
    func_80070670( target, target->unk_1D, 0x2E );
    target->unk_24[0x2E] = 0;
    func_80070670( target, target->unk_1D, 0x2F );
    target->unk_24[0x2F] = 0;
    if ( id < 21 ) {
        func_80070600( target, target->unk_1D, 0x2E );
        target->unk_24[0x2E] = -4;
    } else {
        func_80070600( target, target->unk_1D, 0x2F );
        target->unk_24[0x2F] = -4;
    }
    return 1;
}

/*
================
func_800A10E8

Heals the target by id's D_8001DA30 amount times unit's unk_DE[2] (nothing with state bit 9,
which ids from 21 clear first) and sets its state bit 0x1F with a count of -3
================
*/
s32 func_800A10E8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkEntry_8001DA30   *entry = func_800A0D2C( id );
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkUnit_80071C48    *target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    s32                 heal;
    s32                 old;

    func_800701DC( target, 8 );
    if ( id >= 21 ) {
        func_80070670( target, target->unk_1D, 9 );
    }
    heal = entry->unk_0 * unit->unk_DE[2];
    if ( func_800705D0( target->unk_1D, 9 ) ) {
        heal = 0;
    }
    old = target->unk_C;
    target->unk_C = old + heal;
    if ( target->unk_C > target->unk_10 ) {
        target->unk_C = target->unk_10;
    }
    target->unk_154 = target->unk_C - old;
    func_8007DDBC( 5, group, slot );
    target->unk_154 = 0;
    func_8007012C( target );
    if ( target->unk_4 != NULL ) {
        func_8006D880( ctx, target->unk_0 );
    }
    func_80070600( target, target->unk_1D, 0x1F );
    target->unk_24[0x1F] = -3;
    return 1;
}

/*
================
func_800A1264

Heals the target by id's D_8001DA30 amount times unit's unk_DE[2]; ids from 21 first give every
unit of the groups in use the share func_8006C180 takes of that amount (at most 9999), and heal
by their sum over D_800D2E68 instead. Units whose record has flag 0x10 in unk_87 take state bit
9 instead. Nothing with state bit 9 or 1
================
*/
s32 func_800A1264( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkEntry_8001DA30   *entry;
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkGroup_80071C48   *grp;
    UnkUnit_80071C48    *target;    // RULE-EXCEPTION: R30, also each unit of the loop: retail
                                    // keeps both in $s0 (one pseudo; a second local gives other
                                    // registers in 173 of 177 words)
    s32                 i;
    s32                 j;
    s32                 value;
    s32                 sum;
    s32                 heal;
    s32                 old;

    entry = func_800A0D2C( id );
    if ( id >= 21 ) {
        for ( i = 0, sum = 0; i < ctx->unk_50.unk_0; i++ ) {
            grp = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[i]];
            for ( j = 0; j < grp->unk_A; j++ ) {
                target = &grp->unk_1C[grp->unk_C[j]];
                if ( target->unk_8->unk_87 & 0x10 ) {
                    target->unk_154 = target->unk_C;
                    func_80070600( target, target->unk_1D, 9 );
                } else {
                    value = unit->unk_DE[2] * entry->unk_0;
                    if ( value >= 10000 ) {
                        value = 9999;
                    }
                    target->unk_154 = value;
                    sum += func_8006C180( value, 10, 0 );
                }
            }
        }
    }
    if ( id < 21 ) {
        heal = entry->unk_0 * unit->unk_DE[2];
    } else {
        heal = sum / D_800D2E68;
    }
    target = &ctx->unk_50.unk_14[group].unk_1C[slot];
    if ( func_800705D0( target->unk_1D, 9 ) ) {
        heal = 0;
    }
    if ( func_800705D0( target->unk_1D, 1 ) ) {
        heal = 0;
    }
    old = target->unk_C;
    target->unk_C = old + heal;
    if ( target->unk_C > target->unk_10 ) {
        target->unk_C = target->unk_10;
    }
    target->unk_154 = target->unk_C - old;
    func_8007DDBC( 5, group, slot );
    target->unk_154 = 0;
    func_8007012C( target );
    if ( target->unk_4 != NULL ) {
        func_8006D880( ctx, target->unk_0 );
    }
    return 1;
}

/*
================
func_800A152C

Runs the D_800CAA84 handler of the acting unit's command id (mod 21) with the id: on every party
member in the fight (with an unk_C, or any for id 0x25) when id's D_8001DA30 entry has unk_9 set,
else on every unit of the groups in use; then updates every unit (func_8007FA2C). Returns the
last handler's result
================
*/
s32 func_800A152C( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48    *unit = &ctx->unk_50.unk_14[ctx->unk_2C].unk_1C[ctx->unk_30];
    UnkGroup_80071C48   *grp;
    UnkUnit_80071C48    *target;
    s32                 id = (u8)( unit->unk_128->unk_1 % 21 );    // as 712B4's func_80084A88
    s32                 group;
    s32                 i;
    s32                 j;
    s32                 result;     // BUG: unset when no handler runs (retail returns its stack
                                    // slot as is); the callers ignore it

    if ( func_800A0D2C( unit->unk_128->unk_1 )->unk_9 ) {
        for ( i = 0; i < D_800D2E68; i++ ) {
            target = &ctx->unk_50.unk_14[4].unk_1C[D_80134BD8.unk_0[i]];
            if ( target->unk_C != 0 || unit->unk_128->unk_1 == 0x25 ) {
                result = D_800CAA84[id]( unit, unit->unk_128->unk_1, 4, D_80134BD8.unk_0[i] );
            }
        }
    } else {
        for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
            group = ctx->unk_50.unk_4[i];
            grp = &ctx->unk_50.unk_14[group];
            for ( j = 0; j < grp->unk_A; j++ ) {
                result = D_800CAA84[id]( unit, unit->unk_128->unk_1, group, grp->unk_C[j] );
            }
        }
    }
    func_8007FA2C( 1 );
    return result;
}

/*
================
func_800A1778

The D_800D2C54 model (flag 0x2) or the D_800D2C60 object an effect entry names
================
*/
s32 func_800A1778( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC **model,
                   UnkObj_800A17F0 **obj )
{
    s32 isModel;

    if ( entry->unk_0 & 0x2 ) {
        isModel = 1;
        *model = &D_800D2C54[entry->unk_2];
        *obj = NULL;
    } else {
        *model = NULL;
        isModel = 0;
        *obj = &D_800D2C60[entry->unk_2];
    }
    return isModel;
}

/*
================
func_800A17F0

Sets up obj for an effect entry
================
*/
void func_800A17F0( UnkEffectEntry_80087A74 *entry, UnkObj_800A17F0 *obj, s32 arg2, s32 arg3 )
{
    obj->unk_50.unk_18 = arg2;
    obj->unk_50.unk_1A = -1;
    obj->unk_50.unk_16 = arg3;
    if ( entry->unk_0 & 0x4 ) {
        obj->unk_50.unk_14 = entry->unk_3 + 1;
    } else {
        obj->unk_50.unk_14 = 2;
    }
    if ( entry->unk_0 & 0x8 ) {
        obj->unk_0 |= 0x2;
    }
    if ( entry->unk_0 & 0x10 ) {
        obj->unk_0 |= 0x4;
    }
    if ( entry->unk_0 & 0x20 ) {
        obj->unk_0 |= 0x8;
    }
}

/*
================
func_800A189C

Frees the D_800D2C60 objects of an effect's entries in use
================
*/
void func_800A189C( UnkEffect_800877E8 *effect )
{
    UnkEffectEntry_80087A74 *entry = effect->unk_8;
    s32                     i;

    for ( i = 0; i < effect->unk_4; i++, entry++ ) {
        if ( entry->unk_0 & 0x1 ) {
            entry->unk_0 &= ~0x1;
            D_800D2C60[entry->unk_2].unk_0 = 0;
        }
    }
}

/*
================
func_800A1918

The x and z of the move's current point: its start plus a radius r at angle, in 24.8
================
*/
UnkMove_8006C250 *func_800A1918( UnkMove_8006C250 *move, s32 angle, s32 r )
{
    move->unk_2C.vx = move->unk_C.vx + ( ( rcos( angle ) * r / 4096 ) << 8 );
    move->unk_2C.vz = move->unk_C.vz + ( ( rsin( angle ) * r / 4096 ) << 8 );
    return move;
}

/*
================
func_800A19B0

The same in x and y, z kept
================
*/
UnkMove_8006C250 *func_800A19B0( UnkMove_8006C250 *move, s32 angle, s32 r )
{
    move->unk_2C.vx = move->unk_C.vx + ( ( rcos( angle ) * r / 4096 ) << 8 );
    move->unk_2C.vy = move->unk_C.vy + ( ( rsin( angle ) * r / 4096 ) << 8 );
    move->unk_2C.vz = move->unk_C.vz;
    return move;
}

/*
================
func_800A1A50

The angle from (x0, y0) to (x1, y1), by catan (the form of 5BA18's func_8006C6A0)
================
*/
s32 func_800A1A50( s32 x0, s32 y0, s32 x1, s32 y1 )
{
    s32 dx;
    s32 dy;

    dx = x1 - x0;
    dy = y1 - y0;
    if ( dx == 0 ) {
        return 0;
    }
    if ( dy == 0 ) {
        return dx > 0 ? 0x400 : -0x400;
    }
    if ( dy < 0 ) {
        dy = -dy;
        return catan( ( dy << 12 ) / dx ) & 0xFFF;
    }
    return catan( ( dx << 12 ) / dy ) & 0xFFF;
}

/*
================
func_800A1B10

The quadratic Bezier of p0, p1 and p2 at t (0..512)
================
*/
s32 func_800A1B10( s32 p0, s32 p1, s32 p2, s32 t )
{
    s32 u = 512 - t;
    s32 a;
    s32 b;
    s32 c;

    a = u * u * p0 / 0x40000;
    b = u * ( t << 1 ) * p1 / 0x40000;
    c = t * t * p2 / 0x40000;
    return a + b + c;
}

/*
================
func_800A1BB0

Starts a one-entry effect of kind 100 at pos, its timer set to time
================
*/
void func_800A1BB0( UnkCtx_80071C48 *ctx, u8 arg1, s32 arg2, VECTOR pos, s32 time )
{
    UnkEffectEntry_80087A74 entry;
    s32                     i;

    entry.unk_0 = arg1;
    entry.unk_1 = arg2;
    entry.unk_4.unk_C = pos;
    i = func_800A1C6C( ctx, 100, 1, &entry );
    if ( i >= 0 ) {
        D_800D2CDC[i].unk_6 = time;
    }
}

/*
================
func_800A1C3C

func_80080F64 on target's group and slot (unk_2, unk_0), with the unit it comes from
================
*/
void func_800A1C3C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, UnkUnit_80071C48 *unit )
{
    func_80080F64( ctx, target->unk_2, target->unk_0, unit );
}

/*
================
func_800A1C6C

Starts an effect of kind with the n entries: takes the first free one of the 32 effect records
(D_800D2CDC), copies the entries in (marked in use, each with its place from func_8006DB40, its
move starting where it starts) and resets their models or objects (func_800A1778); returns the
record's index, or -1 when none is free or func_8006DB40 has no place
================
*/
s32 func_800A1C6C( UnkCtx_80071C48 *ctx, s32 kind, s32 n, UnkEffectEntry_80087A74 *entries )
{
    UnkEffect_800877E8      *rec = D_800D2CDC;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     j;

    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_0 != 0 ) {
            continue;
        }
        rec->unk_2 = kind;
        rec->unk_4 = n;
        for ( j = 0, entry = rec->unk_8; j < rec->unk_4; j++, entry++, entries++ ) {
            entry->unk_0 = entries->unk_0 | 0x1;
            entry->unk_1 = entries->unk_1;
            entry->unk_3 = entries->unk_3;
            if ( j != 0 ) {
                if ( ( entry->unk_2 = func_8006DB40( ctx, rec->unk_8[j - 1].unk_2 + 1, rec, j ) )
                     == 0xFF ) {
                    return -1;
                }
            } else {
                if ( ( entry->unk_2 = func_8006DB40( ctx, 0, rec, 0 ) ) == 0xFF ) {
                    return -1;
                }
            }
            entry->unk_4 = entries->unk_4;
            entry->unk_4.unk_2C = entry->unk_4.unk_C;
        }
        for ( j = 0, entry = rec->unk_8; j < rec->unk_4; j++, entry++ ) {
            if ( func_800A1778( entry, &model, &obj ) ) {
                model->unk_0 = 1;
                model->unk_1 &= ~0x1;
                model->unk_1 &= ~0x4;
                func_80026674( &model->unk_4 );
            } else {
                obj->unk_0 = 1;
                obj->unk_50.unk_16 = 0;
                obj->unk_50.unk_20.vy = 0x1000;
                obj->unk_50.unk_20.vx = 0x1000;
            }
        }
        rec->unk_0 = 1;
        D_800D3034++;
        return i;
    }
    return -1;
}

/*
================
func_800A1F24

Runs the handler of each effect record in the list D_8012D7C0 (up to 32, -1 ends) by its kind:
100..110 this unit's D_800CAAF8, from 200 on the battle overlay's table of its hundred, from
1500 D_800CAB24; kinds below 100 are 7762C's (func_800885C8)
================
*/
// R36: falls off the end, as retail ($v0 is live at the exit), like 7762C's func_800885C8
s32 func_800A1F24( UnkCtx_80071C48 *ctx )
{
    UnkEffect_800877E8  *rec;
    s32                 i;

    for ( i = 0; i < 32; i++ ) {
        if ( D_8012D7C0[i] == -1 ) {
            break;
        }
        rec = &D_800D2CDC[D_8012D7C0[i]];
        if ( rec->unk_2 >= 1500 ) {
            D_800CAB24[rec->unk_2 - 1500]( ctx, rec );
        } else if ( rec->unk_2 >= 1400 ) {
            D_80180CCC[rec->unk_2 - 1400]( ctx, rec );
        } else if ( rec->unk_2 >= 1300 ) {
            D_80182440[rec->unk_2 - 1300]( ctx, rec );
        } else if ( rec->unk_2 >= 1200 ) {
            D_8017DCE0[rec->unk_2 - 1200]( ctx, rec );
        } else if ( rec->unk_2 >= 1100 ) {
            D_80180B10[rec->unk_2 - 1100]( ctx, rec );
        } else if ( rec->unk_2 >= 1000 ) {
            D_80180B60[rec->unk_2 - 1000]( ctx, rec );
        } else if ( rec->unk_2 >= 900 ) {
            D_80180538[rec->unk_2 - 900]( ctx, rec );
        } else if ( rec->unk_2 >= 800 ) {
            D_80181474[rec->unk_2 - 800]( ctx, rec );
        } else if ( rec->unk_2 >= 700 ) {
            D_8017D708[rec->unk_2 - 700]( ctx, rec );
        } else if ( rec->unk_2 >= 600 ) {
            D_8017F6EC[rec->unk_2 - 600]( ctx, rec );
        } else if ( rec->unk_2 >= 500 ) {
            D_8017F974[rec->unk_2 - 500]( ctx, rec );
        } else if ( rec->unk_2 >= 400 ) {
            D_8017FCAC[rec->unk_2 - 400]( ctx, rec );
        } else if ( rec->unk_2 >= 300 ) {
            D_8017CA88[rec->unk_2 - 300]( ctx, rec );
        } else if ( rec->unk_2 >= 200 ) {
            D_8017DE40[rec->unk_2 - 200]( ctx, rec );
        } else if ( rec->unk_2 >= 100 ) {
            D_800CAAF8[rec->unk_2 - 100]( ctx, rec );
        }
    }
}

/*
================
func_800A2194

Starts count effects of kind 0x65, n entries each at unit (arg5 on every fourth below kind 16,
arg6 on the rest), four frames apart
================
*/
s32 func_800A2194( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5, s32 arg6 )
{
    UnkEffectEntry_80087A74 entries[16];
    s32                     i;
    s32                     phase;
    s32                     k;
    UnkEffect_800877E8      *effect;

    for ( i = 0; i < n; i++ ) {
        phase = i;
        if ( arg2 < 16 ) {
            phase = i & 3;
        }
        entries[i].unk_0 = 0;
        entries[i].unk_1 = phase == 0 ? arg5 : arg6;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        k = func_800A1C6C( ctx, 0x65, n, entries );
        if ( k >= 0 ) {
            effect = &D_800D2CDC[k];
            effect->unk_6 = i * 4;
            D_8012D3F0[k].unk_0 = unit;
            D_8012D3F0[k].unk_8 = arg2;
        }
    }
    return 0;
}

/*
================
func_800A2310

Starts count effects of kind 0x65 at unit, the first with n entries and each later one with
one less, five frames apart
================
*/
s32 func_800A2310( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5 )
{
    UnkEffectEntry_80087A74 entries[16];
    s32                     i;
    s32                     k;
    UnkEffect_800877E8      *effect;

    for ( i = 0; i < n; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = arg5;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        k = func_800A1C6C( ctx, 0x65, n - i, entries );
        if ( k >= 0 ) {
            effect = &D_800D2CDC[k];
            effect->unk_6 = i * 5;
            D_8012D3F0[k].unk_0 = unit;
            D_8012D3F0[k].unk_8 = arg2;
        }
    }
    return 0;
}

/*
================
func_800A2470

Starts count effects of kind 0x66, n entries each at unit, five frames apart
================
*/
s32 func_800A2470( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 count, s32 n )
{
    UnkEffectEntry_80087A74 entries[10];
    s32                     i;
    s32                     k;
    UnkEffect_800877E8      *effect;

    for ( i = 0; i < n; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_4 = arg2;
    }
    for ( i = 0; i < count; i++ ) {
        k = func_800A1C6C( ctx, 0x66, n, entries );
        if ( k >= 0 ) {
            effect = &D_800D2CDC[k];
            effect->unk_6 = i * 5;
        }
    }
    return 0;
}

/*
================
func_800A25B0

Starts count effects of kind 0x65, n entries each, scattered at random around unit's start
position plus slot 3 of the battle file's first group (by the size of the unit's
func_80071B0C, and up by its func_80071AF4 over 4); entries alternate arg6 and arg5. With one
started, sound 9 (func_800641E0)
================
*/
s32 func_800A25B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5, s32 arg6 )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkFileSlot_800D2FB0    *slot = &D_800D2FB0->unk_2C[0].unk_8C[3];
    s32                     size;
    s32                     depth;
    s32                     i;
    s32                     k;
    UnkEffect_800877E8      *effect;
    s32                     sound = -1;

    size = func_80071B0C( func_80071B00( unit ) );
    depth = func_80071AF4( unit ) / 4;
    for ( i = 0; i < n; i++ ) {
        entries[i].unk_0 = 0;
        if ( i & 1 ) {
            entries[i].unk_1 = arg5;
        } else {
            entries[i].unk_1 = arg6;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_C.vx = ( unit->unk_158.vx + slot->unk_4 ) << 8;
        entries[i].unk_4.unk_C.vy = ( unit->unk_158.vy + slot->unk_8 ) << 8;
        entries[i].unk_4.unk_C.vz = ( unit->unk_158.vz + slot->unk_C ) << 8;
        entries[i].unk_4.unk_C.vx += rand() % size - size / 2;
        entries[i].unk_4.unk_C.vz += rand() % size - size / 2;
        entries[i].unk_4.unk_C.vy -= rand() % depth;
    }
    for ( i = 0; i < count; i++ ) {
        k = func_800A1C6C( ctx, 0x65, n, entries );
        if ( k >= 0 ) {
            effect = &D_800D2CDC[k];
            effect->unk_6 = i * 4;
            D_8012D3F0[k].unk_0 = unit;
            D_8012D3F0[k].unk_8 = arg2;
            sound = 9;
        }
    }
    if ( sound >= 0 ) {
        func_800641E0( 9 );     // the constant: retail loads 9 here, not sound
    }
    return 0;
}

/*
================
func_800A287C
================
*/
void func_800A287C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800641E0( 9 );
    func_800A2194( ctx, unit, 0, 2, 7, 0x51, 0x50 );
}

/*
================
func_800A28E0
================
*/
void func_800A28E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800641E0( 0x34 );
    func_800A2194( ctx, unit, 1, 2, 7, 0x6B, 0x24 );
    func_800A2310( ctx, unit, 1, 1, 10, 0x50 );
}

/*
================
func_800A2968
================
*/
void func_800A2968( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800641E0( 0x34 );
    func_800A2194( ctx, unit, 2, 2, 7, 0x52, 0x27 );
    func_800A2310( ctx, unit, 2, 2, 7, 0x50 );
}

/*
================
func_800A29F4

Starts a one-entry effect of kind 100 above unit, for 30 frames

R36: falls off the end, like retail
================
*/
s32 func_800A29F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entry;
    s32                     i;
    UnkEffect_800877E8      *effect;

    entry.unk_0 = 0;
    entry.unk_1 = 0x12;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_C.vy -= 0x1800 + func_80071AF4( unit );
    i = func_800A1C6C( ctx, 100, 1, &entry );
    if ( i >= 0 ) {
        effect = &D_800D2CDC[i];
        effect->unk_6 = 30;
    }
}

/*
================
func_800A2ACC

Starts a one-entry effect of kind 0x68 at unit
================
*/
s32 func_800A2ACC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 time )
{
    UnkEffectEntry_80087A74 entry;
    s32                     i;
    UnkEffect_800877E8      *effect;

    entry.unk_0 = 4;
    entry.unk_1 = arg2;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_4 = 0;
    i = func_800A1C6C( ctx, 0x68, 1, &entry );
    if ( i >= 0 ) {
        effect = &D_800D2CDC[i];
        effect->unk_6 = time;
        effect->unk_8[0].unk_4.unk_1C.vz = func_80071B0C( func_80071B00( unit ) ) / 256;
    }
    return 0;
}

/*
================
func_800A2BBC
================
*/
void func_800A2BBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800641E0( 0x27 );
    func_800A2ACC( ctx, unit, 0x48, 0x49 );
}

/*
================
func_800A2C08
================
*/
void func_800A2C08( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800641E0( 0x27 );
    func_800A2ACC( ctx, unit, 0x4A, 0x4B );
}

/*
================
func_800A2C54

Empty
================
*/
void func_800A2C54( void )
{
}

/*
================
func_800A2C5C

Starts a one-entry effect of kind 0x67 at unit's top
================
*/
s32 func_800A2C5C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 id )
{
    UnkEffectEntry_80087A74 entry;
    // decision B2: cdef06 func_8017C000 is the same template (entries at the unit's top, then
    // the record's timer and func_80071AE8 / 256)
    // R36: declared, unused; cdef06 func_8017C000 uses its entries[1] at sp+0x50
    UnkEffectEntry_80087A74 next;
    s32                     i;
    UnkEffect_800877E8      *effect;

    func_800641E0( 0x31 );
    entry.unk_0 = 4;
    entry.unk_1 = 0x3B;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_C.vy -= func_80071AF4( unit );
    entry.unk_4.unk_4 = 0;
    i = func_800A1C6C( ctx, 0x67, 1, &entry );
    if ( i >= 0 ) {
        effect = &D_800D2CDC[i];
        effect->unk_6 = 60;
        effect->unk_8[0].unk_4.unk_1C.vz = func_80071AE8( unit ) / 256;
    }
    return 0;
}

/*
================
func_800A2D5C
================
*/
void func_800A2D5C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800A2194( ctx, unit, 0x11, 1, 8, 10, 60 );
}

/*
================
func_800A2D98

func_800A2470 with the D_800CAAD8 entry of the lowest bit set in bits

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 func_800A2D98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, u8 bits )
{
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        if ( ( bits >> i ) & 1 ) {
            break;
        }
    }
    if ( i < 8 ) {
        func_800A2470( ctx, unit, D_800CAAD8[i], 2, 10 );
    }
}

/*
================
func_800A2E04
================
*/
void func_800A2E04( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800A2194( ctx, unit, 0x11, 1, 10, 11, 60 );
    func_800A2310( ctx, unit, 0x12, 1, 10, 0x50 );
}

/*
================
func_800A2E80

Starts a one-entry effect of kind 100 at unit, for 0x7D00 frames

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 func_800A2E80( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entry;
    s32                     i;
    UnkEffect_800877E8      *effect;

    entry.unk_0 = 8;
    entry.unk_1 = 12;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    i = func_800A1C6C( ctx, 100, 1, &entry );
    if ( i >= 0 ) {
        effect = &D_800D2CDC[i];
        effect->unk_6 = 0x7D00;
    }
}

/*
================
func_800A2F24

Starts an effect of kind 0x69 with 16 entries at target, the first nearer
================
*/
s32 func_800A2F24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    s32                     i;
    UnkEffect_800877E8      *effect;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = i == 0 ? 0x55 : 0x56;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        entries[i].unk_4.unk_C.vz += i == 0 ? 0x8000 : 0xA000;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
    }
    i = func_800A1C6C( ctx, 0x69, 16, entries );
    if ( i >= 0 ) {
        effect = &D_800D2CDC[i];
        effect->unk_6 = 16;
        D_8012D3F0[i].unk_0 = target;
    }
    return 0;
}

/*
================
func_800A3060

Starts a three-entry effect of kind 0x6B at target: its centre, above and below
================
*/
s32 func_800A3060( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[3];
    s32                     i;

    for ( i = 0; i < 3; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = i != 0 ? 0x40 : 0x41;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        switch ( i ) {
        case 1:
            entries[1].unk_4.unk_C.vy -= 0x2800;
            break;
        case 2:
            entries[2].unk_4.unk_C.vy += 0x2800;
            break;
        }
    }
    func_800A1C6C( ctx, 0x6B, 3, entries );
    return 0;
}

/*
================
func_800A3170

Starts two effects of kind 0x6A: one entry high above, then five

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 func_800A3170( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffectEntry_80087A74 entries[5];
    s32                     i;
    s32                     k;
    UnkEffect_800877E8      *effect;

    entry.unk_0 = 2;
    entry.unk_1 = 0x52;
    entry.unk_4.unk_C.vz = 0;
    entry.unk_4.unk_C.vx = 0;
    entry.unk_4.unk_C.vy = -0x20000;
    k = func_800A1C6C( ctx, 0x6A, 1, &entry );
    if ( k >= 0 ) {
        effect = &D_800D2CDC[k];
        effect->unk_6 = 60;
    }
    for ( i = 0; i < 5; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = i + 0x43;
        entries[i].unk_3 = 0;
        entries[i].unk_4.unk_C.vz = 0;
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = entry.unk_4.unk_C.vy;
        entries[i].unk_4.unk_4 = rand() & 3;
    }
    k = func_800A1C6C( ctx, 0x6A, 5, entries );
    if ( k >= 0 ) {
        effect = &D_800D2CDC[k];
        effect->unk_6 = 60;
        effect->unk_8[0].unk_4.unk_1C.vz = 0x30;
    }
}

/*
================
func_800A32A4

Starts a one-entry effect of kind 0x6D from unit to target, at ground level

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 func_800A32A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32                     i;
    UnkEffect_800877E8      *effect;

    entry.unk_0 = 4;
    entry.unk_1 = 0x68;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    entry.unk_4.unk_C.vy = 0;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    entry.unk_4.unk_1C.vy = 0;
    i = func_800A1C6C( ctx, 0x6D, 1, &entry );
    if ( i >= 0 ) {
        effect = &D_800D2CDC[i];
        effect->unk_6 = 0;
        D_8012D3F0[i].unk_0 = unit;
        D_8012D3F0[i].unk_4 = target;
    }
}

/*
================
func_800A33B0

Starts a one-entry effect of kind 0x6C above target, for 12 frames, from unit
================
*/
s32 func_800A33B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32                     i;
    UnkEffect_800877E8      *effect;

    entry.unk_0 = 2;
    entry.unk_1 = 0x42;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy -= 0x1400;
    i = func_800A1C6C( ctx, 0x6C, 1, &entry );
    if ( i >= 0 ) {
        effect = &D_800D2CDC[i];
        effect->unk_6 = 12;
        D_8012D3F0[i].unk_0 = unit;
        D_8012D3F0[i].unk_4 = target;
    }
    return 0;
}

/*
================
func_800A34B0
================
*/
void func_800A34B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800641E0( 9 );
    func_800A2194( ctx, unit, 0, 1, 16, 0x8D, 0x84 );
}

/*
================
func_800A3514

Starts a one-entry effect of kind 0x6E from unit to target, at ground level

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 func_800A3514( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32                     i;
    UnkEffect_800877E8      *effect;

    entry.unk_0 = 4;
    entry.unk_1 = 0x68;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    entry.unk_4.unk_C.vy = 0;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    entry.unk_4.unk_1C.vy = 0;
    i = func_800A1C6C( ctx, 0x6E, 1, &entry );
    if ( i >= 0 ) {
        effect = &D_800D2CDC[i];
        effect->unk_6 = 0;
        D_8012D3F0[i].unk_0 = unit;
        D_8012D3F0[i].unk_4 = target;
    }
}

/*
================
func_800A3620

The handler of the effects of kind 100: on its first step it shows each entry in use; then it
counts the timer down and frees the entries whose objects are done, ending the effect when none
is left
================
*/
void func_800A3620( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
            } else {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
            }
        }
    } else {
        live = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                if ( model->unk_0 ) {
                    if ( rec->unk_6 <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            } else if ( obj->unk_0 ) {
                if ( rec->unk_6 <= 0 || !obj->unk_50.unk_16 ) {
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
                } else {
                    live++;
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
func_800A385C

Places an entry at pos, moved by a random step of up to 31 << 8 per axis times spread; its
second point is a further step of 4 (or 0/1 by spread) times that
================
*/
void func_800A385C( UnkEffectEntry_80087A74 *entry, VECTOR pos, s32 far, s32 spread )
{
    s32 scale = 4;
    s32 r;
    s32 m;
    s32 d;

    if ( far == 0 ) {
        scale = spread != 0;
    }
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->unk_4.unk_C.vx = entry->unk_4.unk_2C.vx = pos.vx + d * spread;
    entry->unk_4.unk_1C.vx = entry->unk_4.unk_2C.vx + d * scale;
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->unk_4.unk_C.vy = entry->unk_4.unk_2C.vy = pos.vy + d * spread;
    entry->unk_4.unk_1C.vy = entry->unk_4.unk_2C.vy + d * scale;
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->unk_4.unk_C.vz = entry->unk_4.unk_2C.vz = pos.vz + d * spread;
    entry->unk_4.unk_1C.vz = entry->unk_4.unk_2C.vz + d * scale;
}

/*
================
func_800A39A4

The handler of the effects of kind 101: after the timer, on its first step it shows each entry
around the first entry's start (func_800A385C; by fours when the record's D_8012D3F0 word
unk_8 is below 16), the models at three times their size with a random frame, each starting
one frame after the one before; with unk_8 2 the unit's object takes func_800892C4. Then it turns
the models (the faster the less time is left), shrinks them and moves the entries, freeing the
done ones; below 16 it also shrinks the unit's object back
================
*/
void func_800A39A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkObj_8008E14C         *unitObj;
    VECTOR                  pos;
    s32                     arg;
    s32                     phase;
    s32                     done;
    s32                     i;
    s32                     live;
    s32                     frame;

    arg = D_8012D3F0[rec - D_800D2CDC].unk_8;
    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        pos = rec->unk_8[0].unk_4.unk_C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            phase = i;
            if ( arg < 16 ) {
                phase = i & 3;
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 &= ~0x1;
                model->unk_1 |= 0x4;
                frame = rand() % 7;
                model->unk_2 = frame;
                model->unk_4.unk_1C.vz = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vx = 0x3000;
                func_800A385C( entry, pos, i, arg < 16 );
                entry->unk_4.unk_8 = i + 1;
                entry->unk_4.unk_0 = 20;
                entry->unk_4.unk_4 = 20;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                rec->unk_6 = 20;
            } else {
                func_800A17F0( entry, obj, entry->unk_1, 0 );
                func_800A385C( entry, pos, phase, arg < 16 );
                entry->unk_4.unk_8 = i + 1;
                entry->unk_4.unk_4 = entry->unk_4.unk_0 = phase ? 16 : 8;
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
            }
        }
        if ( arg == 2 ) {
            // RULE-EXCEPTION: R25, a callee without a parameter list (5BA18.h)
            func_800892C4( func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_0 ) );
        }
        return;
    }
    live = 0;
    entry = rec->unk_8;
    for ( i = 0; i < rec->unk_4; i++, entry++ ) {
        if ( !( entry->unk_0 & 0x1 ) ) {
            continue;
        }
        if ( func_800A1778( entry, &model, &obj ) ) {
            model->unk_4.unk_4.vx += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
            model->unk_4.unk_4.vy += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
            model->unk_4.unk_4.vz += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
            if ( model->unk_4.unk_1C.vx != 0 ) {
                model->unk_4.unk_1C.vx -= 0x200;
                model->unk_4.unk_1C.vy -= 0x200;
                model->unk_4.unk_1C.vz -= 0x200;
            }
            if ( entry->unk_4.unk_8 != 0 ) {
                if ( --entry->unk_4.unk_8 == 0 ) {
                    model->unk_1 |= 0x1;
                }
                live++;
            } else {
                done = func_8006C250( &entry->unk_4 );
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( model->unk_0 ) {
                    if ( done ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                }
            }
        } else if ( entry->unk_4.unk_8 != 0 ) {
            if ( --entry->unk_4.unk_8 == 0 ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
            }
            live++;
        } else {
            func_8006C250( &entry->unk_4 );
            func_8006CF9C( &entry->unk_4, &obj->unk_4 );
            if ( obj->unk_0 ) {
                if ( !obj->unk_50.unk_16 ) {
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
                } else {
                    live++;
                }
            }
        }
    }
    if ( arg < 16 ) {
        // RULE-EXCEPTION: R25, a callee without a parameter list (5BA18.h)
        unitObj = func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_0 );
        if ( unitObj->unk_0.unk_1C.vx > 0 ) {
            live++;
            if ( ( unitObj->unk_0.unk_1C.vy -= 0x80 ) <= 0 ) {
                unitObj->unk_0.unk_1C.vy = 0;
                unitObj->unk_0.unk_1C.vx -= 0x100;
                if ( ( unitObj->unk_0.unk_1C.vz -= 0x100 ) <= 0 ) {
                    live--;
                    unitObj->unk_0.unk_1C.vz = 0;
                    unitObj->unk_0.unk_1C.vx = 0;
                }
            }
        }
    }
    if ( !live ) {
        rec->unk_0 = 0;
        D_800D3034--;
    }
}

/*
================
func_800A3FEC

The handler of the effects of kind 102: after the timer, on its first step it shows each entry's
model at three times its size, turned at random, and places it around the first entry's end
(func_800A385C), each 20 frames long; then it turns the models a little more each frame (the
faster the less time is left), shrinks them and moves them, freeing them at the end
================
*/
void func_800A3FEC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        pos = rec->unk_8[0].unk_4.unk_2C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( !func_800A1778( entry, &model, &obj ) ) {
                continue;
            }
            func_80078A7C( entry->unk_2, entry->unk_1 );
            model->unk_1 |= 0x1;
            if ( entry->unk_4.unk_4 >= 0 ) {
                model->unk_1 |= 0x4;
                model->unk_2 = entry->unk_4.unk_4;
            }
            model->unk_4.unk_1C.vz = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vx = 0x3000;
            model->unk_4.unk_4.vx = model->unk_4.unk_4.vy = model->unk_4.unk_4.vz = rand() & 0xFFF;
            func_800A385C( entry, pos, i, 1 );
            entry->unk_4.unk_0 = 20;
            entry->unk_4.unk_4 = 20;
            func_8006CF9C( &entry->unk_4, &model->unk_4 );
            rec->unk_6 = 20;
        }
        return;
    }
    live = 0;
    if ( rec->unk_6 < 0x7D00 ) {
        rec->unk_6--;
    }
    entry = rec->unk_8;
    for ( i = 0; i < rec->unk_4; i++, entry++ ) {
        if ( !( entry->unk_0 & 0x1 ) ) {
            continue;
        }
        if ( !func_800A1778( entry, &model, &obj ) ) {
            continue;
        }
        model->unk_4.unk_4.vx += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
        model->unk_4.unk_4.vy += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
        model->unk_4.unk_4.vz += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
        model->unk_4.unk_1C.vx -= 0x266;
        model->unk_4.unk_1C.vy -= 0x266;
        model->unk_4.unk_1C.vz -= 0x266;
        func_8006C250( &entry->unk_4 );
        func_8006CF9C( &entry->unk_4, &model->unk_4 );
        if ( model->unk_0 ) {
            if ( rec->unk_6 <= 0 ) {
                entry->unk_0 &= ~0x1;
                model->unk_0 = 0;
            } else {
                live++;
            }
        }
    }
    if ( !live ) {
        rec->unk_0 = 0;
        D_800D3034--;
    }
}

/*
================
func_800A43C8

The handler of the effects of kind 103: from timer 60 down it waits, then shows the entries
32 frames long, the models stretched in y and the objects on a circle around the first entry
(func_800A1918), evenly spaced; then it spins the models, and the objects circle inwards and
rise, with a trail of func_800A1BB0, freeing them at the centre

The unused 0x40 bytes at sp+0x20 are a declared entry (decision B2: its twin func_800A4EB4
fills one at sp+0x10, the same slot among its locals)
================
*/
void func_800A43C8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; func_800A4EB4 uses it at sp+0x10, the same slot among its locals
    UnkEffectEntry_80087A74 spawn;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     step;
    s32                     angle;
    s32                     i;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 60 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_4.unk_1C.vy = 0x800;
                move = &entry->unk_4;
                move->unk_1C.vy = 0;
                move->unk_0 = 32;
                move->unk_4 = 32;
                move->unk_C.vx = move->unk_2C.vx;
                move->unk_1C.vx = move->unk_2C.vx;
                move->unk_C.vy = move->unk_2C.vy;
                move->unk_C.vz = move->unk_2C.vz;
                move->unk_1C.vz = move->unk_2C.vz;
                func_8006CF9C( move, &model->unk_4 );
                rec->unk_6 = 32;
            } else {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                move->unk_1C.vy = angle;
                move->unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        return;
    }
    rand();
    live = 0;
    entry = rec->unk_8;
    for ( i = 0; i < rec->unk_4; i++, entry++ ) {
        if ( !( entry->unk_0 & 0x1 ) ) {
            continue;
        }
        if ( func_800A1778( entry, &model, &obj ) ) {
            rec->unk_6--;
            func_8006C250( &entry->unk_4 );
            model->unk_4.unk_4.vy += 0x100;
            func_8006CF9C( &entry->unk_4, &model->unk_4 );
            if ( model->unk_0 ) {
                if ( rec->unk_6 <= 0 ) {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                } else {
                    live++;
                }
            }
        } else {
            obj = &D_800D2C60[entry->unk_2];
            if ( obj->unk_50.unk_16 && obj->unk_0 ) {
                move = &entry->unk_4;
                move->unk_2C.vy -= 0x100;
                move->unk_1C.vy += 0x100;
                move->unk_1C.vz -= 2;
                if ( move->unk_1C.vz > 0 ) {
                    live++;
                    func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                                   &obj->unk_4 );
                    func_800A1BB0( ctx, 0, rec->unk_6, move->unk_2C, 0x7D00 );
                } else {
                    move->unk_1C.vz = 0;
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
                }
            }
        }
    }
    if ( !live ) {
        rec->unk_0 = 0;
        D_800D3034--;
        func_800A189C( rec );
    }
}

/*
================
func_800A4794

Effect handler: step 1 shows the entries' objects (kind unk_1, 1) on a circle around the first
entry (func_800A1918), evenly spaced from a quarter turn, and sets the colours; later steps turn
each shown object further round, with a trail of func_800A1BB0 (kind unk_6), until it has gone
once round; when none is left the record ends, takes one from D_800D3034, is freed
(func_800A189C) and the colours go back. While the record runs, the camera looks at the first
entry's place
================
*/
void func_800A4794( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; func_800A4EB4 uses it at sp+0x10, the same slot among its locals
    UnkEffectEntry_80087A74 spawn;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     step;
    s32                     angle;
    s32                     i;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0x400;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                move->unk_1C.vy = angle;
                move->unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        D_800D2B20.r = D_800D2B20.g = D_800D2B20.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_800D2B20.r, D_800D2B20.g, D_800D2B20.b, 0, 0, 4 );
        func_80079FDC( ctx );
    } else {
        rand();
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                obj = &D_800D2C60[entry->unk_2];
                if ( obj->unk_50.unk_16 ) {
                    move = &entry->unk_4;
                    move->unk_1C.vy += 0x100;
                    if ( move->unk_1C.vy < 0x1400 ) {
                        live++;
                        func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                                       &obj->unk_4 );
                        func_800A1BB0( ctx, 0, rec->unk_6, move->unk_2C, 0x7D00 );
                    }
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
    }
    func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
}

/*
================
func_800A4AA8

Effect handler: shows the model of each entry in use, turned half a turn about y, in the record's
colour: the first at its place on the ground, the others hidden and scattered at random around
it (x -0x40..0x3F, y up to 0x3F higher, z 0..0x7F, in << 9 units) with a delay of their index and
4..11 << 10 frames. Then each model waits out its delay and shows; all but the first fall by
unk_4.unk_4 a frame; the colours fade by the record's step unk_6: up to 0x80 (step 2), then,
with the step negated, down to 0 (step 3), when the record ends and takes one from D_800D3034.
The template of cdgd06 func_8017D0B4
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_800A4AA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
                move = &entry->unk_4;
                if ( i != 0 ) {
                    model->unk_1 &= ~0x1;
                    move->unk_2C.vx += ( ( rand() & 0x7F ) - 0x40 ) << 9;
                    move->unk_2C.vy -= ( rand() & 0x3F ) << 9;
                    move->unk_2C.vz += ( rand() & 0x7F ) << 9;
                    move->unk_4 = ( ( rand() & 7 ) + 4 ) << 10;
                    move->unk_0 = i;
                } else {
                    model->unk_1 |= 0x1;
                    move->unk_2C.vy = 0;
                    move->unk_0 = 0;
                }
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_4.vy += 0x800;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
                model->unk_1 |= 0x8;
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
                if ( move->unk_0 != 0 ) {
                    if ( --move->unk_0 == 0 ) {
                        model->unk_1 |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        move->unk_2C.vz -= move->unk_4;
                        func_8006CF9C( move, &model->unk_4 );
                    }
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->unk_6;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->unk_6;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->unk_6;
                    }
                    model->unk_1 |= 0x8;
                    if ( rec->unk_0 == 2 ) {
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->unk_0 == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                        } else {
                            live++;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
                rec->unk_6 *= -1;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}

/*
================
func_800A4EB4

Effect handler (byte twin of cdef11 func_8017CA8C). Step 1: the record moves on; an entry with
a model shows it (func_80078A7C, flag 0x1) at its place, one with an object shows it (kind
unk_1, 0) on a circle around its place at angle i * 0x1000 / n - 0xA66 and the first entry's
radius (func_800A19B0). Step 2: the timer counts down (below 0x7D00); each entry falls by 0x4000
a frame down to height -0x1400. Once it is down, a model shakes by up to 7 units on each axis and
an object plays (unk_50.unk_16). When the timer runs out each model is dropped and leaves effect
0x64 (one entry of kind 0x42 at its place), each object is dropped; until then the objects
move round their circle, their scale flickering between 0x2000 and 0x1000 every two frames. The
record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_800A4EB4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 spawn;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     ground;
    s32                     x;
    s32                     y;
    s32                     z;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    move = &entry->unk_4;
                    func_8006CF9C( move, &model->unk_4 );
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 0 );
                    move = &entry->unk_4;
                    move->unk_1C.vy = angle - 0xA66;
                    move->unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                    func_8006CF9C( func_800A19B0( move, move->unk_1C.vy, move->unk_1C.vz ),
                                   &obj->unk_4 );
                }
            }
        }
    } else {
        live = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            // RULE-EXCEPTION: R30, one local for the ground height and the "still falling" test:
            // retail keeps -0x1400 in $s3, stores it, and clears that register on landing; a
            // separate flag puts 0 / 1 there and the height in another register
            ground = -0x1400;
            move = &entry->unk_4;
            if ( move->unk_C.vy >= ground ) {
                move->unk_C.vy = ground;
                ground = 0;
            } else {
                move->unk_C.vy += 0x4000;
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                if ( !model->unk_0 ) {
                    continue;
                }
                if ( rec->unk_6 <= 0 ) {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                    spawn.unk_0 = 0;
                    spawn.unk_1 = 0x42;
                    spawn.unk_4.unk_C = move->unk_2C;
                    func_800A1C6C( ctx, 0x64, 1, &spawn );
                } else {
                    x = move->unk_C.vx;
                    if ( !ground ) {
                        x += ( rand() & 7 ) << 8;
                    }
                    move->unk_2C.vx = x;
                    y = move->unk_C.vy;
                    if ( !ground ) {
                        y += ( rand() & 7 ) << 8;
                    }
                    move->unk_2C.vy = y;
                    z = move->unk_C.vz;
                    if ( !ground ) {
                        z += ( rand() & 7 ) << 8;
                    }
                    move->unk_2C.vz = z;
                    func_8006CF9C( move, &model->unk_4 );
                    live++;
                }
            } else {
                if ( !ground ) {
                    obj->unk_50.unk_16 = 1;
                }
                if ( !obj->unk_0 ) {
                    continue;
                }
                if ( rec->unk_6 <= 0 ) {
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
                } else {
                    func_8006CF9C( func_800A19B0( move, move->unk_1C.vy, move->unk_1C.vz ),
                                   &obj->unk_4 );
                    move->unk_4++;
                    if ( move->unk_4 & 2 ) {
                        obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy = 0x2000;
                    } else {
                        obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy = 0x1000;
                    }
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A52C4);
#ifdef NON_MATCHING
/*
================
func_800A52C4

The handler of the effects of kind 108: step 1 sets up each entry's model, step 2 shows them
flat and bright (the third one turned), step 3 turns the second and third ones opposite ways and
grows them to full height, step 4 (after the timer 60) shrinks the first one back and fades the
others out, ending the effect when none is left

NON_MATCHING: the frame only (0x98, retail 0x90): the area above the locals holds five 8-byte
slots for dead pseudos where retail has four (the twin func_800A4EB4 has the same layout as
retail: entry at sp+0x10, model, obj, four slots). Code otherwise exact. The five (cc1 -dl/-dg):
the four copied loop entry tests (combine folds i = 0 into blez and leaves a USE of the slt
pseudo) and the shift pair of the switch, whose HImode copy case 1's rec->unk_0++ reuses
(without that ++ the frame is 0x90). Tried: loop header forms, while, rec->unk_4 > i, a local
for the switch value, s32 cast; the permuter (default, decl, --stack-diffs) found nothing.
Lane perm-19 (default and decl, --stack-diffs, 30 min each): the only exact states put a dead
live = 0 in case 1 or case 2 and start that loop at i = live (fake: live is unused there).
Clue: the extra slot is case 1's or case 2's folded i = 0 entry test, not the switch. Not it:
i = live = 0 or i = live in case 3/4 (frame unchanged), one live = 0 before the switch (code
changes)
Lane 81 (cc1 -dc/-dg): the four loop slots are USEs that combine's distribute_notes puts after
each case label (the REG_DEAD of the folded slt pseudo finds no home before the label); the fifth
is the switch's dead ashift pseudo (kept because case 1's ++ reuses the HImode copy). Not it:
i = 0 as its own statement before the loop (case 1 or 2, as func_800A5EAC), ++ forms, the order
of entry/++ or of live/unk_6--
================
*/
void func_800A52C4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 spawn;      // R36: declared, unused; func_800A4EB4 uses it at sp+0x10
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_1 |= 0x1;
                model->unk_4.unk_1C.vy = 0;
                if ( i == 2 ) {
                    model->unk_4.unk_4.vx = 0x800;
                }
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                model->unk_1 |= 0x8;
            }
        }
        rec->unk_0++;
        break;
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                switch ( i ) {
                case 1:
                    model->unk_4.unk_4.vy -= 0x40;
                    break;
                case 2:
                    model->unk_4.unk_4.vy += 0x40;
                    break;
                }
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vy += 0x80;
                if ( model->unk_4.unk_1C.vy < 0x1000 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_6 = 60;
            rec->unk_0++;
        }
        break;
    case 4:
        entry = rec->unk_8;
        live = 0;
        rec->unk_6--;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) || !func_800A1778( entry, &model, &obj ) ) {
                continue;
            }
            switch ( i ) {
            case 1:
                model->unk_4.unk_4.vy -= 0x40;
                break;
            case 2:
                model->unk_4.unk_4.vy += 0x40;
                break;
            }
            func_8006CF9C( &entry->unk_4, &model->unk_4 );
            if ( !model->unk_0 ) {
                continue;
            }
            if ( i == 0 ) {
                model->unk_4.unk_1C.vy -= 0x80;
                if ( model->unk_4.unk_1C.vy > 0 ) {
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            } else {
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] -= 8;
                }
                if ( model->unk_6C[1] ) {
                    model->unk_6C[1] -= 8;
                }
                if ( model->unk_6C[2] ) {
                    model->unk_6C[2] -= 8;
                }
                model->unk_1 |= 0x8;
                if ( model->unk_6C[0] ) {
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

/*
================
func_800A5730

Effect handler: shows the model of each entry in use (func_80078A7C, flags 0x1, 0x4 and 0x8,
colour slot 2) at its place at scale (0x1800, 0x1000, 0x1800), turned half a turn about y, in
the record's colour; then fades the colours by the record's step unk_6: up to 0x80 (step 2),
then, with the step negated, down to 0 (step 3), when the record ends, takes one from
D_800D3034 and, without a unit of its own, hits the record's target (func_800A2470)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_800A5730( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
                move = &entry->unk_4;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vz = 0x1800;
                model->unk_4.unk_1C.vy = 0x1000;
                model->unk_4.unk_4.vy += 0x800;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
                model->unk_2 = 2;
                model->unk_1 |= 0x4 | 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                // R36: dead here, left from the template (func_800A4AA8's steps 2 and 3 start
                // the same way); as a second set of move it keeps &entry->unk_4 out of a loop
                // register of its own in step 1 (US and EU exact only with it)
                move = &entry->unk_4;
                if ( model->unk_6C[0] != 0 ) {
                    model->unk_6C[0] += rec->unk_6;
                }
                if ( model->unk_6C[1] != 0 ) {
                    model->unk_6C[1] += rec->unk_6;
                }
                if ( model->unk_6C[2] != 0 ) {
                    model->unk_6C[2] += rec->unk_6;
                }
                model->unk_1 |= 0x8;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_6C[0] >= 0x80 ) {
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                    } else {
                        live++;
                    }
                } else if ( rec->unk_0 == 3 ) {
                    if ( model->unk_6C[0] == 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
                rec->unk_6 *= -1;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
                if ( D_8012D3F0[rec - D_800D2CDC].unk_0 == NULL ) {
                    func_800A2470( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 2, 2, 10 );
                }
            }
        }
        break;
    }
}

/*
================
func_800A5AC4

Effect handler, as cdef05's func_8017E8B0: plays sound 0xF every third frame. Step 1: the
record moves on and each entry with an object shows it (kind unk_1, 1) as a 32-frame move; the
colour D_800D2B20 starts at 0x20. Step 2: each object steps and places its move, shows
func_800A1BB0's kind 0, 0x67 at its place every other frame, and when its frames run out plays
sound 9 and hits the record's target (func_800A2194, func_800A1C3C); when none is left the
record ends, takes one from D_800D3034, is freed (func_800A189C) and the colours go back. After
either step, while the record runs, the camera looks at the first entry's place
================
*/
void func_800A5AC4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; cdgd13 func_8017D444 uses it at sp+0x20
    VECTOR                  pos;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    if ( rec->unk_6 % 3 == 0 ) {
        func_800641E0( 0xF );
    }
    rec->unk_6++;
    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( move, &obj->unk_4 );
                move->unk_4 = 26;
                move->unk_0 = 32;
            }
        }
        D_800D2B20.r = D_800D2B20.g = D_800D2B20.b = 0x20;
        func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_800D2B20.r, D_800D2B20.g, D_800D2B20.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C250( move );
                func_8006CF9C( move, &obj->unk_4 );
                if ( !( move->unk_4 & 1 ) ) {
                    func_800A1BB0( ctx, 0, 0x67, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    live++;
                } else {
                    func_800641E0( 9 );
                    func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 3, 4, 0x68, 0x68 );
                    func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                                   D_8012D3F0[rec - D_800D2CDC].unk_0 );
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
            func_800887AC( ctx, 0x20 );
            return;
        }
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A5EAC);
#ifdef NON_MATCHING
/*
================
func_800A5EAC

Effect handler that fades the target unit's two CLUT rows (D_800C8DEC's place, down by the
unit's unk_0) through the buffer at 0x8017C000 (rows 0 and 1 saved, rows 2 and 3 the work
rows). Step 1 saves the rows (StoreImage). Step 2 moves each colour's r, g and b by the timer
(unk_6, +2 a frame) toward 0x1F minus itself until 0x20, with func_800A25B0 every 8. Step 3
fades the complement to black by half the timer (+1 a frame); past 0x3D the record ends, takes
one from D_800D3034, fades the screen (func_8002DC34) and clears the unit's scale. The
template of cdef05 func_8018087C

NON_MATCHING (114 words; 131 before lane 50): the pixels read through *src and written through
*dst++ / *src++, as the template, make case 2 register-only, but retail keeps i and forms the
saved row as buf + (i << 9) at each row (giv not reduced; ours reduces it, combined with
LoadImage's buf[i + 2]), with the loop test as beqz exit / j top. Case 3: retail has three zero
registers (r's first test against b's, its second against a third) and clamps r's first
clause to a literal 0 (bgez); tr = tg = tb = 0 in any order gives two registers and no literal.
Earlier tries: row pointers, src[j]/dst[j], buf[i][j], LoadImage of dst (all worse)
================
*/
void func_800A5EAC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkArea_80069CE0 area;
    UnkArea_80069CE0 *pa;
    RECT             rect;
    UnkUnit_80071C48 *unit;
    UnkObj_8008E14C  *obj;
    u16              (*buf)[0x100] = (u16 (*)[0x100])0x8017C000;
    u16              *src;
    u16              *dst;
    s32              i;
    s32              j;
    s32              r;
    s32              g;
    s32              b;
    s32              tr;
    s32              tg;
    s32              tb;

    area = D_800C8DEC;
    pa = &area;
    DrawSync( 0 );
    unit = D_8012D3F0[rec - D_800D2CDC].unk_4;
    pa->unk_6 += unit->unk_0;
    switch ( rec->unk_0 ) {
    case 1:
        i = 0;
        rec->unk_0++;
        rec->unk_6 = 0;
        for ( ; i < 2; i++ ) {
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            StoreImage( &rect, (u_long *)buf[i] );
            DrawSync( 0 );
            pa->unk_6 += 2;
        }
        break;
    case 2:
        if ( !( rec->unk_6 & 7 ) ) {
            func_800A25B0( ctx, unit, 0x10, 1, 8, 0x84, 0x84 );
        }
        rec->unk_6 += 2;
        if ( rec->unk_6 > 0x20 ) {
            rec->unk_6 = 0;
            rec->unk_0++;
            break;
        }
        for ( i = 0; i < 2; i++ ) {
            src = buf[i];
            dst = buf[i + 2];
            for ( j = 0; j < 0x100; j++ ) {
                r = *src & 0x1F;
                g = ( *src >> 5 ) & 0x1F;
                b = ( *src >> 10 ) & 0x1F;
                tr = 0x1F - r;
                tg = 0x1F - g;
                tb = 0x1F - b;
                if ( tr < r ) {
                    r -= rec->unk_6;
                    if ( r < tr ) {
                        r = tr;
                    }
                }
                if ( r < tr ) {
                    r += rec->unk_6;
                    if ( r > tr ) {
                        r = tr;
                    }
                }
                if ( tg < g ) {
                    g -= rec->unk_6;
                    if ( g < tg ) {
                        g = tg;
                    }
                }
                if ( g < tg ) {
                    g += rec->unk_6;
                    if ( g > tg ) {
                        g = tg;
                    }
                }
                if ( tb < b ) {
                    b -= rec->unk_6;
                    if ( b < tb ) {
                        b = tb;
                    }
                }
                if ( b < tb ) {
                    b += rec->unk_6;
                    if ( b > tb ) {
                        b = tb;
                    }
                }
                *dst++ = r | ( g << 5 ) | ( b << 10 ) | ( *src++ & 0x8000 );
            }
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            LoadImage( &rect, (u_long *)buf[i + 2] );
            DrawSync( 0 );
            pa->unk_6 += 2;
        }
        break;
    case 3:
        if ( !( rec->unk_6 & 7 ) ) {
            func_800A25B0( ctx, unit, 0x10, 1, 8, 0x84, 0x87 );
        }
        rec->unk_6++;
        if ( ( rec->unk_6 >> 1 ) > 0x1E ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_8002DC34( 0x64, 0x64, 0x64, 0, 0, 0, 1, -1 );
            obj = func_80071AAC( unit );
            obj->unk_0.unk_1C.vx = obj->unk_0.unk_1C.vy = obj->unk_0.unk_1C.vz = 0;
            break;
        }
        tr = tg = tb = 0;
        for ( i = 0; i < 2; i++ ) {
            src = buf[i];
            dst = buf[i + 2];
            for ( j = 0; j < 0x100; j++ ) {
                r = 0x1F - ( *src & 0x1F );
                g = 0x1F - ( ( *src >> 5 ) & 0x1F );
                b = 0x1F - ( ( *src >> 10 ) & 0x1F );
                if ( tr < r ) {
                    r -= rec->unk_6 >> 1;
                    if ( r < tr ) {
                        r = tr;
                    }
                }
                if ( r < tr ) {
                    r += rec->unk_6 >> 1;
                    if ( r > tr ) {
                        r = tr;
                    }
                }
                if ( tg < g ) {
                    g -= rec->unk_6 >> 1;
                    if ( g < tg ) {
                        g = tg;
                    }
                }
                if ( g < tg ) {
                    g += rec->unk_6 >> 1;
                    if ( g > tg ) {
                        g = tg;
                    }
                }
                if ( tb < b ) {
                    b -= rec->unk_6 >> 1;
                    if ( b < tb ) {
                        b = tb;
                    }
                }
                if ( b < tb ) {
                    b += rec->unk_6 >> 1;
                    if ( b > tb ) {
                        b = tb;
                    }
                }
                *dst++ = r | ( g << 5 ) | ( b << 10 );
                src++;
            }
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            LoadImage( &rect, (u_long *)buf[i + 2] );
            DrawSync( 0 );
            pa->unk_6 += 2;
        }
        break;
    }
}
#endif

/*
================
func_800A6510

Entry i of the buffer func_80025208 keeps for -3: a table of the menus' images, LZSS data
(func_80064958) or raw (LoadImage)
================
*/
void *func_800A6510( s32 i )
{
    void **table = func_80025208( -3 );

    return table[i];
}

/*
================
func_800A6548

Sets up the menu block: its panels (func_8005529C) and those of 966F8 and 97C70, the file and
card of the load and save menus, the colour square D_8011FAA8 and the outlines D_80113630 of
both frames; the menu stack starts empty
================
*/
void func_800A6548( void )
{
    POLY_G4     *poly;
    s32         i;
    s32         j;

    func_8005529C( &D_800E0560, 0, &D_800D28F4, 0 );
    func_8005529C( &D_80104420, 0, &D_800D28FC, 0 );
    func_8005529C( &D_80104440, 0, &D_800D2904, 0 );
    func_8005529C( &D_8012F2A8, 0, &D_800D290C, 1 );
    func_800A792C();
    func_800A8890();
    func_8005529C( &D_8012DB20, 0, &D_800D28DC, 0xA );
    func_8005529C( &D_8012DB78, 0, &D_800D28E4, 0xA );
    func_8005529C( &D_8012DB90, 0, &D_800D28EC, 0x400A );
    func_8005529C( &D_800DFE48, 0, &D_800D2914, 8 );
    func_8005529C( &D_800DFE60, 0, &D_800D291C, 8 );
    func_8005529C( &D_800DFE80, 0, &D_800D2924, 8 );
    for ( i = 0; i < 3; i++ ) {
        func_8005529C( &D_80114DF0[i], 0, &D_800CAC6C[i], 8 );
    }
    D_800D2C40 = 0;
    D_800D2C4A = 0;
    for ( i = 0; i < 2; i++ ) {
        poly = &D_8011FAA8[i];
        SetPolyG4( poly );
        setRGB0( poly, 0xFF, 0xFF, 0xFF );
        setRGB1( poly, 0, 0, 0xFF );
        setRGB2( poly, 0, 0xFF, 0 );
        setRGB3( poly, 0xFF, 0, 0 );
        for ( j = 0; j < 2; j++ ) {
            setLineF5( &D_80113630[i][j] );
        }
    }
    func_800AEC44();
    D_800D2C84 = 0;
    D_800D2B28 = 0;
}

INCLUDE_RODATA("asm/main/nonmatchings/8CCB8", D_8001EFC0);

/*
================
func_800A67B0

Enters menu id: unless D_800D2B28 is set (the menu below is entered again, func_800A6DE8),
pushes it on the menu stack with arg1. Then runs the menu's own entry function, most after the
menu screen is set up: the screen faded (func_80024950, func_80026838) and the menu's images of
func_800A6510 loaded to VRAM
================
*/
void func_800A67B0( s16 id, u8 arg1, u8 arg2 )
{
    RECT rect;

    D_800D2C50 |= 0x28000000;
    if ( D_800D2B28 == 0 ) {
        D_801136AC[D_800D2C84 + 1] = id;
        D_800DD454[D_800D2C84 + 1] = arg1;
        D_800D2C84++;
    }
    D_800D2B28 = 0;
    switch ( D_801136AC[D_800D2C84] ) {
    case 1:
        func_80024950( 0x20000000, 0 );
        func_80026838( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        func_80064958( &rect, func_800A6510( 1 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, func_800A6510( 0 ) );
        DrawSync( 0 );
        func_801B20A0();
        break;
    case 2:
        func_80024950( 0x20000000, 0 );
        func_80026838( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        func_80064958( &rect, func_800A6510( 3 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, func_800A6510( 2 ) );
        DrawSync( 0 );
        func_80024C40( 0x20000000 );
        func_800A7D28( arg1, arg2 );
        break;
    case 3:
        func_80026838( 1 );
        func_800A9ED4();
        break;
    case 4:
        func_80026838( 1 );
        func_800AB288();
        break;
    case 5:
        D_800D2C50 |= 0x200;
        func_80024950( 0x20000000, 0 );
        func_80026838( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        func_80064958( &rect, func_800A6510( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, func_800A6510( 4 ) );
        setRECT( &rect, 0x190, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, func_800A6510( 6 ) );
        DrawSync( 0 );
        func_80022948( 0, 0, 0 );
        func_801BB6D8();
        break;
    case 6:
        D_800D2C50 |= 0x200;
        func_80024950( 0x20000000, 0 );
        func_80026838( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        func_80064958( &rect, func_800A6510( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, func_800A6510( 4 ) );
        DrawSync( 0 );
        func_80022948( 0, 0, 0 );
        func_801BD84C();
        break;
    case 7:
        func_80026838( 1 );
        func_800AC0B8();
        break;
    case 8:
        func_80026838( 1 );
        func_800AD6F8( arg1 );
        break;
    case 9:
        func_80024950( 0x20000000, 0 );
        func_80026838( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        func_80064958( &rect, func_800A6510( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, func_800A6510( 4 ) );
        DrawSync( 0 );
        setRECT( &rect, 0x180, 0x138, 0x4, 0x30 );
        if ( D_800D2C86 == 0 ) {
            LoadImage( &rect, func_800A6510( 7 ) );
        } else {
            LoadImage( &rect, func_800A6510( 9 ) );
        }
        DrawSync( 0 );
        setRECT( &rect, 0x180, 0x168, 0x10, 0x1 );
        if ( D_800D2C86 == 0 ) {
            LoadImage( &rect, func_800A6510( 8 ) );
        } else {
            LoadImage( &rect, func_800A6510( 10 ) );
        }
        DrawSync( 0 );
        func_801B6BCC( arg1 );
        break;
    case 10:
        func_80026838( 1 );
        func_800AE788();
        break;
    case 11:
        func_80026838( 1 );
        func_800AEFD8();
        break;
    case 12:
        func_80024950( 0x20000000, arg1 + 1 );
        func_80026838( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x20, 0x80 );
        func_80064958( &rect, func_800A6510( 1 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x1 );
        LoadImage( &rect, func_800A6510( 0 ) );
        DrawSync( 0 );
        func_80024C40( 0x20000000 );
        func_80022948( 0, 0, 0 );
        func_800AF89C( arg1 );
        break;
    case 13:
        D_800D2C50 |= 0x200;
        func_80026838( 0x10 );
        func_80022948( 0, 0, 0 );
        func_800AFFAC();
        break;
    case 14:
        func_80026838( 1 );
        func_800B04FC();
        break;
    }
}

/*
================
func_800A6DE8

Leaves the menu on top of the menu stack: its own leave function, with the screen colour put
back (func_800268DC) for menus 5, 6, 12 and 13; then pops it, and either clears the menu flags
of D_800D2C50 when the stack is empty or enters the menu below again (func_800A67B0, with
D_800D2B28 set); the buttons read are cleared
================
*/
void func_800A6DE8( void )
{
    switch ( D_801136AC[D_800D2C84] ) {
    case 1:
        func_801B2204();
        break;
    case 2:
        func_800A7FA0();
        break;
    case 3:
        func_800A9F74();
        break;
    case 4:
        func_800AB368();
        break;
    case 5:
        func_801BBA3C();
        func_800268DC( -1, -1, -1 );
        break;
    case 6:
        func_801BDB18();
        func_800268DC( -1, -1, -1 );
        break;
    case 7:
        func_800AC268();
        break;
    case 8:
        func_800AD900();
        break;
    case 9:
        func_801B6EAC();
        break;
    case 10:
        func_800AE92C();
        break;
    case 11:
        func_800AF0CC();
        break;
    case 12:
        func_800AF9A0();
        func_800268DC( -1, -1, -1 );
        break;
    case 13:
        func_800B00A0();
        func_800268DC( -1, -1, -1 );
        break;
    case 14:
        func_800B058C();
        break;
    }
    if ( --D_800D2C84 == 0 ) {
        D_800D2C50 &= ~0x28000200;
        func_80026838( 1 );
    } else {
        D_800D2B28 = 1;
        func_800A67B0( D_801136AC[D_800D2C84], D_800DD454[D_800D2C84], 0 );
    }
    D_800D3018 = 0;
    D_800D2FF4 = 0;
}

/*
================
func_800A6FB0

The pad step of the menu on top of the menu stack, while D_800D2C50 bit 29 (a menu is open) is
set: each menu's own pad function gets pad; after the UT0.OVR menus (1, 5, 6, 9) bit 29 is set
again if they cleared it (func_80024C40). Returns pad
================
*/
s32 func_800A6FB0( s32 pad )
{
    if ( !( D_800D2C50 & 0x20000000 ) ) {
        return pad;
    }
    switch ( D_801136AC[D_800D2C84] ) {
    case 1:
        func_801B2B50( pad );
        if ( !( D_800D2C50 & 0x20000000 ) ) {
            func_80024C40( 0x20000000 );
        }
        return pad;
    case 2:
        func_800A8224( pad );
        return pad;
    case 3:
        func_800A9FBC( pad );
        return pad;
    case 4:
        func_800AB3B0( pad );
        return pad;
    case 5:
        func_801BCEAC( pad );
        if ( !( D_800D2C50 & 0x20000000 ) ) {
            func_80024C40( 0x20000000 );
        }
        return pad;
    case 6:
        func_801BDB78( pad );
        if ( !( D_800D2C50 & 0x20000000 ) ) {
            func_80024C40( 0x20000000 );
        }
        return pad;
    case 7:
        func_800AC2B0( pad );
        return pad;
    case 8:
        func_800AE180( pad );
        return pad;
    case 9:
        func_801B6F28( pad );
        if ( !( D_800D2C50 & 0x20000000 ) ) {
            func_80024C40( 0x20000000 );
        }
        return pad;
    case 10:
        func_800AE974( pad );
        return pad;
    case 11:
        func_800AF0F4( pad );
        return pad;
    case 12:
        func_800AF9C8( pad );
        return pad;
    case 13:
        func_800B00C0( pad );
        return pad;
    case 14:
        func_800B05B4( pad );
        return pad;
    }
    return pad;
}

/*
================
func_800A7128

Draws the menu on top of the menu stack, while D_800D2C50 bit 29 is set: each menu's own draw
function into main()'s OT 4 (ot[4] + 1 for menus 1, 5, 6, 9 and 11, else ot[4] + 2) with buf
================
*/
void func_800A7128( u_long **ot, s32 buf )
{
    u_long  *menuOt;
    s32     id = D_801136AC[D_800D2C84];

    menuOt = ot[4] + ( ( id == 11 || id == 1 || id == 5 || id == 6 || id == 9 ) ? 1 : 2 );
    if ( !( D_800D2C50 & 0x20000000 ) ) {
        return;
    }
    switch ( D_801136AC[D_800D2C84] ) {
    case 1:
        func_801B0AD4( menuOt, buf );
        break;
    case 2:
        func_800A7998( menuOt, buf );
        break;
    case 3:
        func_800A8D44( menuOt, buf );
        break;
    case 4:
        func_800AAB04( menuOt, buf );
        break;
    case 5:
        func_801BB41C( menuOt, buf );
        break;
    case 6:
        func_801BD438( menuOt, buf );
        break;
    case 7:
        func_800ABA94( menuOt, buf );
        break;
    case 8:
        func_800AD4A4( menuOt, buf );
        break;
    case 9:
        func_801B5A48( menuOt, buf );
        break;
    case 10:
        func_800AE594( menuOt, buf );
        break;
    case 11:
        func_800AEC78( menuOt, buf );
        break;
    case 12:
        func_800AF580( menuOt, buf );
        break;
    case 13:
        func_800AF9F4( menuOt, buf );
        break;
    case 14:
        func_800B02A0( menuOt );
        break;
    }
}

/*
================
func_800A72C0

With D_800D2C50 bit 29 set, adds D_800D292C's text at (12, 16)
================
*/
void *func_800A72C0( u_long *ot, void *prim )
{
    if ( !( D_800D2C50 & 0x20000000 ) ) {
        return prim;
    }
    return func_800647A0( 12, 16, ot, prim, "" );
}
