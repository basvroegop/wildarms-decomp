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

s16     D_800D2E68;                 /* .sbss common: this unit reaches it through $gp */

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

    target = &ctx->unk_64[group].unk_1C[slot];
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

    target = &ctx->unk_64[group].unk_1C[slot];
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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009DD08);
#ifdef NON_MATCHING
/*
================
func_8009DD08

Runs the D_800CA690 handler of the kind of party unit 0's command on its targets: the unit of
slot, or with slot -1 the command's slot; slot -1 there means every unit of the group, and group
-1 every unit of every group in use. Returns the last handler's result

NON_MATCHING: registers and loop bases: retail loads the command's kind, slot and group in
that order, keeps group and the party loop's counter in one register and bases that loop at
ctx + 0x1E00; this is 4 bytes longer. u8/s16 locals and three spellings of the party loop tried
================
*/
s32 func_8009DD08( UnkCtx_80071C48 *ctx, s32 slot, s32 n )
{
    UnkCmd_8008EE10     *cmd = ctx->unk_25E8->unk_1C[0].unk_128;
    s32                 kind = cmd->unk_1;
    s32                 i = cmd->unk_2;
    s32                 group = cmd->unk_4;
    UnkGroup_80071C48   *grp;
    s32                 g;
    s32                 j;
    s32                 result;

    if ( slot == -1 ) {
        slot = cmd->unk_6;
    }
    if ( group == 4 ) {
        if ( slot == -1 ) {
            for ( j = 0; j < D_800D2E68; j++ ) {
                result = D_800CA690[kind]( ctx, kind, i, 4, ctx->unk_64[4].unk_C[j], n );
            }
        } else {
            result = D_800CA690[kind]( ctx, kind, i, 4, slot, n );
        }
    } else if ( group == -1 ) {
        for ( g = 0; g < ctx->unk_50; g++ ) {
            group = ctx->unk_54[g];
            grp = &ctx->unk_64[group];
            for ( j = 0; j < grp->unk_A; j++ ) {
                result = D_800CA690[kind]( ctx, kind, i, group, grp->unk_C[j], n );
            }
        }
    } else if ( slot == -1 ) {
        grp = &ctx->unk_64[group];
        for ( j = 0; j < grp->unk_A; j++ ) {
            result = D_800CA690[kind]( ctx, kind, i, group, grp->unk_C[j], n );
        }
    } else {
        result = D_800CA690[kind]( ctx, kind, i, group, slot, n );
    }
    return result;
}
#endif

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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];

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
and 99 percent
================
*/
void func_8009E300( UnkCtx_80071C48 *ctx )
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];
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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009EBE8);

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
    return func_8009EEB8( id )->unk_2 & 0x1;
}

/*
================
func_8009EEF8
================
*/
s32 func_8009EEF8( s32 id )
{
    return func_8009EEB8( id )->unk_2 & 0x2;
}

/*
================
func_8009EF1C
================
*/
s32 func_8009EF1C( s32 id )
{
    return ( func_8009EEB8( id )->unk_2 >> 2 ) & 0x1F;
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];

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
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48 *target = &D_800D2DB8->unk_64[group].unk_1C[slot];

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
    UnkUnit_80071C48 *target = &D_800D2DB8->unk_64[group].unk_1C[slot];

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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F454);
#ifdef NON_MATCHING
/*
================
func_8009F454

With state bit 0xE set, lowers the target's value of that bit by id's D_8001CC84 amount (to
-100 at most) and shows the change

NON_MATCHING: register allocation only: retail gives ctx and old $s1, slot $s2 and group $s3;
this gives ctx and old $s3, group $s2 and slot $s1. All declaration orders tried
================
*/
s32 func_8009F454( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48     *ctx = D_800D2DB8;
    UnkUnit_80071C48    *target;
    s32                 old;

    if ( func_8009EF48( unit, id, group, slot, 0xE ) ) {
        target = &ctx->unk_64[group].unk_1C[slot];
        old = target->unk_5C[0xE];
        target->unk_5C[0xE] -= func_8009EEB8( id )->unk_0;
        if ( target->unk_5C[0xE] < -100 ) {
            target->unk_5C[0xE] = -100;
        }
        func_8007D660( 0x32, group, slot, old - target->unk_5C[0xE], 0, 0 );
    }
    return 1;
}
#endif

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
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];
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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009F76C);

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
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];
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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_8009FC08);
#ifdef NON_MATCHING
/*
================
func_8009FC08

The target's unk_154: its unk_C less its last digit (at least 1), or less 1 below 10

NON_MATCHING: register allocation only: retail keeps target in $a2 and cut in $a1,
this has them swapped (same instructions); local order, a ternary and a reused parameter tried

R36: falls off the end, like retail
================
*/
s32 func_8009FC08( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];
    s32                 value = target->unk_C;
    s32                 rem;
    s32                 cut;

    if ( value >= 10 ) {
        rem = value % 10;
        cut = 1;
        if ( rem != 0 ) {
            cut = rem;
        }
        target->unk_154 = value - cut;
    } else {
        target->unk_154 = value - 1;
    }
}
#endif

/*
================
func_8009FC98

Lowers the target's unk_14 by id's D_8001CC84 percentage of unit's unk_DE[4] (to 0 at most) and
shows the change
================
*/
s32 func_8009FC98( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48 *target = &D_800D2DB8->unk_64[group].unk_1C[slot];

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
        target = &ctx->unk_64[group].unk_1C[slot];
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
        target = &ctx->unk_64[group].unk_1C[slot];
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
        target = &ctx->unk_64[group].unk_1C[slot];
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
    func_80048FF8( &D_800D2DB8->unk_64[group].unk_1C[slot] );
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
    target = &ctx->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];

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
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48 *target = &D_800D2DB8->unk_64[group].unk_1C[slot];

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
    UnkUnit_80071C48    *target = &D_800D2DB8->unk_64[group].unk_1C[slot];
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
    UnkUnit_80071C48    *target = &ctx->unk_64[group].unk_1C[slot];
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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1264);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A152C);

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
void func_800A17F0( UnkEffectEntry_80087A74 *entry, UnkObj_800A17F0 *obj, s16 arg2, u8 arg3 )
{
    obj->unk_68 = arg2;
    obj->unk_6A = -1;
    obj->unk_66 = arg3;
    if ( entry->unk_0 & 0x4 ) {
        obj->unk_64 = entry->unk_3 + 1;
    } else {
        obj->unk_64 = 2;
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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1A50);
#ifdef NON_MATCHING
/*
================
func_800A1A50

The angle from (x0, y0) to (x1, y1), by catan

NON_MATCHING: register allocation only: retail computes dx and dy in place ($a2, $a3) and t
in $a0; this puts dx in $a0 and t in $v0. In-place parameters, local order and returns tried
================
*/
s32 func_800A1A50( s32 x0, s32 y0, s32 x1, s32 y1 )
{
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
    s32 t;

    if ( dx == 0 ) {
        return 0;
    }
    if ( dy == 0 ) {
        return dx > 0 ? 0x400 : -0x400;
    }
    if ( dy >= 0 ) {
        t = ( dx << 12 ) / dy;
    } else {
        dy = -dy;
        t = ( dy << 12 ) / dx;
    }
    return catan( t ) & 0xFFF;
}
#endif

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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1C6C);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A1F24);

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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A25B0);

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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A2C5C);
#ifdef NON_MATCHING
/*
================
func_800A2C5C

Starts a one-entry effect of kind 0x67 at unit's top

NON_MATCHING: retail's frame is 0x40 bytes larger (0xA0, not 0x60) with
nothing stored there: room for a second UnkEffectEntry_80087A74 that is never used. Otherwise exact
(an unused-stack-area case, AGENTS.md Uitgestelde besluiten). The slot lies above entry, so it is
a local declared after it, a temporary or an inlined helper's frame. Tried, all flat: the
assignment tested in the if (i = ...), the entry set up by an inline helper (by pointer and as
the whole call), the effect record through an inline accessor, *func_80071A8C copied whole. An
inline helper returning the entry by value or taking it by value gives a 0x40 temporary, but
with a copy loop retail does not have
================
*/
s32 func_800A2C5C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 id )
{
    UnkEffectEntry_80087A74 entry;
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
#endif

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
                if ( rec->unk_6 <= 0 || !obj->unk_66 ) {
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

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A385C);
#ifdef NON_MATCHING
/*
================
func_800A385C

Places an entry at pos, moved by a random step of up to 31 << 8 per axis times spread; its
second point is a further step of 4 (or 0/1 by spread) times that

NON_MATCHING: schedule: retail finishes each step (negating it in a delay slot) before the two
multiplies; this compiles the multiply by spread into both arms of the sign test (0x18 bytes
longer). A ternary, if/else and the step in place of rand's result tried
================
*/
void func_800A385C( UnkEffectEntry_80087A74 *entry, VECTOR pos, s32 far, s32 spread )
{
    s32 scale = 4;
    s32 r;
    s32 d;

    if ( far == 0 ) {
        scale = spread != 0;
    }
    r = rand();
    d = ( r & 0x1F ) << 8;
    if ( !( r & 0x20 ) ) {
        d = -d;
    }
    entry->unk_4.unk_C.vx = entry->unk_4.unk_2C.vx = pos.vx + d * spread;
    entry->unk_4.unk_1C.vx = entry->unk_4.unk_2C.vx + d * scale;
    r = rand();
    d = ( r & 0x1F ) << 8;
    if ( !( r & 0x20 ) ) {
        d = -d;
    }
    entry->unk_4.unk_C.vy = entry->unk_4.unk_2C.vy = pos.vy + d * spread;
    entry->unk_4.unk_1C.vy = entry->unk_4.unk_2C.vy + d * scale;
    r = rand();
    d = ( r & 0x1F ) << 8;
    if ( !( r & 0x20 ) ) {
        d = -d;
    }
    entry->unk_4.unk_C.vz = entry->unk_4.unk_2C.vz = pos.vz + d * spread;
    entry->unk_4.unk_1C.vz = entry->unk_4.unk_2C.vz + d * scale;
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A39A4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A3FEC);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A43C8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A4794);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A4AA8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A4EB4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A52C4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A5730);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A5AC4);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A5EAC);

/*
================
func_800A6510

Word i of the buffer func_80025208 keeps for -3
================
*/
s32 func_800A6510( s32 i )
{
    s32 *table = func_80025208( -3 );

    return table[i];
}

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A6548);

INCLUDE_RODATA("asm/main/nonmatchings/8CCB8", D_8001EFC0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A67B0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A6DE8);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A6FB0);

INCLUDE_ASM("asm/main/nonmatchings/8CCB8", func_800A7128);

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
