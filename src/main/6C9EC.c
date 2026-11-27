// 6C9EC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

s32 D_800D2A90;                     /* .sbss: this unit reaches them through $gp */
s32 D_800D2A94;
s16 D_800D2E68;                     /* .sbss common */

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007D60C);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007D660);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007DAF4);

INCLUDE_RODATA("asm/main/nonmatchings/6C9EC", D_8001E990);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007DB28);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007DDBC);

/*
================
func_8007E064

func_8007DDBC for kind with group and slot 0
================
*/
void func_8007E064( s32 kind )
{
    func_8007DDBC( kind, 0, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E088);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E160);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E220);

/*
================
func_8007E2B0

By member (0..2): func_8009D888, func_8009E040 of id % 16, or func_80047F48 of id
================
*/
s32 func_8007E2B0( s32 id, s32 member )
{
    switch ( member ) {
    case 0:
        return func_8009D888( id );
    case 1:
        return func_8009E040( id % 16 );
    case 2:
        return func_80047F48( id );
    }
    // R36: no return for any other member; it falls off the end, as retail
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E340);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E554);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E640);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E7F4);

void func_8007E92C(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E934);

/*
================
func_8007E964

func_8006DE08( arg0, 4, ... ) for every party member, then the party group's unk_6 becomes 2
================
*/
void func_8007E964( s32 arg0 )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        func_8006DE08( arg0, 4, D_80134BD8.unk_0[i] );
    }
    ctx->unk_25E8->unk_6 = 2;
}

/*
================
func_8007E9F0

func_8006DE08( arg0, 4, ... ) for every party member; the party group's unk_6 becomes 0 and
func_800689A4( ctx, 2 ) runs
================
*/
void func_8007E9F0( s32 arg0 )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        func_8006DE08( arg0, 4, D_80134BD8.unk_0[i] );
    }
    ctx->unk_25E8->unk_6 = 0;
    func_800689A4( ctx, 2 );
}

/*
================
func_8007EA84

Gives the party member in slot a command of kind 1 (+ 0x10 with which 2) in its unk_110[0],
or with which 0 in unk_110[1]
================
*/
void func_8007EA84( unkWindow_t *win, s32 slot, s32 which )
{
    UnkCtx_80071C48 *ctx;
    s32 id;

    ctx = D_800D2DB8;
    id = D_80134BD8.unk_0[slot];
    if ( which ) {
        ctx->unk_25E8->unk_1C[id].unk_110[0].unk_0 = 1;
        ctx->unk_25E8->unk_1C[id].unk_110[0].unk_1 = 0;
        if ( which == 2 ) {
            ctx->unk_25E8->unk_1C[id].unk_110[0].unk_0 += 0x10;
        }
    } else {
        ctx->unk_25E8->unk_1C[id].unk_110[1].unk_0 = 1;
        ctx->unk_25E8->unk_1C[id].unk_110[1].unk_1 = 0;
    }
}

/*
================
func_8007EB3C

Gives the party member in slot a command of kind 2 (+ 0x10 with which 2) in its unk_110[0],
or with which 0 in unk_110[1]
================
*/
void func_8007EB3C( unkWindow_t *win, s32 slot, s32 which )
{
    UnkCtx_80071C48 *ctx;
    s32 id;

    ctx = D_800D2DB8;
    id = D_80134BD8.unk_0[slot];
    if ( which ) {
        ctx->unk_25E8->unk_1C[id].unk_110[0].unk_0 = 2;
        ctx->unk_25E8->unk_1C[id].unk_110[0].unk_1 = 0;
        if ( which == 2 ) {
            ctx->unk_25E8->unk_1C[id].unk_110[0].unk_0 += 0x10;
        }
    } else {
        ctx->unk_25E8->unk_1C[id].unk_110[1].unk_0 = 2;
        ctx->unk_25E8->unk_1C[id].unk_110[1].unk_1 = 0;
    }
}

/*
================
func_8007EBF4

Gives the party member in slot a command: kind 3 (+ 0x10 with kind 2) for id against target,
in its unk_110[1] with kind 0, else unk_110[0]
================
*/
void func_8007EBF4( unkWindow_t *win, s32 slot, s32 id, s32 target, s32 kind )
{
    UnkUnit_80071C48 *unit;
    s32 which;

    unit = &D_800D2DB8->unk_25E8->unk_1C[D_80134BD8.unk_0[slot]];
    which = kind == 0;
    unit->unk_110[which].unk_0 = 3;
    unit->unk_110[which].unk_1 = id;
    unit->unk_110[which].unk_2 = target;
    unit->unk_110[which].unk_3 = 0;
    if ( kind == 2 ) {
        unit->unk_110[which].unk_0 += 0x10;
    }
}

/*
================
func_8007EC70

Sets unk_3 of the party member's command unk_110[0] (with which) or unk_110[1] to id
================
*/
void func_8007EC70( unkWindow_t *win, s32 slot, s32 id, s32 which )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    i = D_80134BD8.unk_0[slot];
    if ( which ) {
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_3 = id;
    } else {
        ctx->unk_25E8->unk_1C[i].unk_110[1].unk_3 = id;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007ECD4);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007EE0C);

/*
================
func_8007EF14

Counts into the party unit id's unk_10D its commands of kind 2 (unk_110[0] by its low four
bits, unk_110[1] whole); with state bit 0x2B it is 1
================
*/
void func_8007EF14( UnkCtx_80071C48 *ctx, s32 id )
{
    UnkUnit_80071C48 *unit;

    unit = &ctx->unk_25E8->unk_1C[id];
    unit->unk_10D = 0;
    if ( func_800705D0( unit->unk_1D, 0x2B ) ) {
        unit->unk_10D++;
    } else {
        if ( ( unit->unk_110[0].unk_0 & 0xF ) == 2 ) {
            unit->unk_10D++;
        }
        if ( unit->unk_110[1].unk_0 == 2 ) {
            unit->unk_10D++;
        }
    }
}

/*
================
func_8007EFB0

func_8007EF14 for the character in party slot i (arg0 is not read)
================
*/
void func_8007EFB0( s32 arg0, s32 i )
{
    func_8007EF14( D_800D2DB8, D_80134BD8.unk_0[i] );
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007EFE8);

/*
================
func_8007F12C

Aims the party member's command (unk_110[1] with arg2, else unk_110[0]) at group 4: at every
member with window flag 0x400, else at the one of its second cursor (unk_24[1])
================
*/
void func_8007F12C( unkWindow_t *win, s32 slot, s32 arg2 )
{
    UnkCtx_80071C48 *ctx;
    s32 which;
    s32 id;

    id = D_80134BD8.unk_0[slot];
    which = arg2 != 0;
    ctx = D_800D2DB8;
    ctx->unk_25E8->unk_1C[id].unk_110[which].unk_4 = 4;
    if ( win->unk_1C & 0x400 ) {
        ctx->unk_25E8->unk_1C[id].unk_110[which].unk_6 = -1;
    } else {
        ctx->unk_25E8->unk_1C[id].unk_110[which].unk_6 = D_80134BD8.unk_0[win->unk_24[1]];
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F1CC);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F298);

/*
================
func_8007F378

From party slot slot on, down with dir < 0 or else up, the first slot whose member passes
func_800708E0 (group 4, kind 0); -1 for none or a slot out of range
================
*/
s32 func_8007F378( unkWindow_t *win, s32 slot, s32 dir )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    if ( slot >= 0 && slot < D_800D2E68 ) {
        i = slot;
        // RULE-EXCEPTION: R14, a for or while loop walks D_80134BD8 with a pointer; retail
        // indexes it each pass, which GCC 2.7 keeps only for a loop made with goto
    next:
        if ( func_800708E0( ctx, 4, D_80134BD8.unk_0[i], 0 ) ) {
            return i;
        }
        if ( dir < 0 ) {
            if ( --i >= 0 ) {
                goto next;
            }
        } else if ( ++i < D_800D2E68 ) {
            goto next;
        }
    }
    return -1;
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F42C);
#ifdef NON_MATCHING
/*
================
func_8007F42C

flags as the second byte of a state bit array (bits 8..15): the bits of D_800C9468 (11..14)
whose value in the unit is not negative are cleared (func_80070670); the flags left

NON_MATCHING: retail ends the loop at a register (the list pointer + 4); GCC here folds the
bound into the constant D_800C9468 + 4 (lui, addiu), one word more. Tried: an index, a
pointer, a pointer local
================
*/
u8 func_8007F42C( UnkUnit_80071C48 *unit, u8 flags )
{
    u8 bits[2];
    s32 i;

    bits[1] = flags;
    for ( i = 0; i < 4; i++ ) {
        if ( func_800705D0( bits, D_800C9468[i] ) && unit->unk_5C[D_800C9468[i]] >= 0 ) {
            func_80070670( unit, bits, D_800C9468[i] );
        }
    }
    return bits[1];
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F4C0);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F588);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F5E0);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F710);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007FA2C);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007FBAC);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007FEF0);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080018);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080168);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080284);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080364);

/*
================
func_8008046C

Scales *value by percent (100 + percent of it), kept within 0..max
================
*/
void func_8008046C( s16 *value, s16 percent, s32 max )
{
    s32 n;

    n = *value;
    n = n * ( percent + 100 ) / 100;
    if ( n > max ) {
        n = max;
    }
    if ( n < 0 ) {
        n = 0;
    }
    *value = n;
}

/*
================
func_800804C4

Runs func_800805CC for each state bit of the D_800C9510 list (ended by a negative one) the unit
has, then func_8006D7B4
================
*/
void func_800804C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 i;

    for ( i = 0; D_800C9510[i] >= 0; i++ ) {
        if ( func_800705D0( unit->unk_1D, D_800C9510[i] ) ) {
            func_800805CC( unit, D_800C9510[i] );
        }
    }
    func_8006D7B4( ctx, unit );
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080554);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800805CC);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080720);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800807C4);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080800);

/*
================
func_8008086C

Clears the unit's state bit 8 with its counter and value
================
*/
void func_8008086C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_80070670( unit, unit->unk_1D, 8 );
    unit->unk_24[8] = 0;
    unit->unk_5C[8] = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800808A8);
#ifdef NON_MATCHING
/*
================
func_800808A8

func_800808E0 of kind 4, with D_800D2870 from D_8001D7CC[arg1]

NON_MATCHING (exact once this unit's .sdata is in C): retail reaches D_800D2870 through $gp,
so the unit must define its .sdata ("MISS!", D_800D2870, D_800D2874). In C that section is
0xD bytes and 712B4's one-byte .sdata (alignment 2 from our assembler) then lands at
0x800D2876 instead of 0x800D2878: retail's sections were word-aligned
================
*/
void func_800808A8( UnkUnit_80071C48 *unit, s32 arg1 )
{
    D_800D2870 = D_8001D7CC[arg1];
    func_800808E0( unit, 4 );
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800808E0);

/*
================
func_80080B90

Sets every party slot's D_80133DD8.unk_414 entry to D_800D2CAC, D_800D2CAD
================
*/
void func_80080B90( void )
{
    s32 i;

    for ( i = 0; i < 3; i++ ) {
        D_80133DD8.unk_414[i].unk_0 = D_800D2CAC;
        D_80133DD8.unk_414[i].unk_1 = D_800D2CAD;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080BD4);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080D0C);

/*
================
func_80080EC4

func_80080D0C of kind 11
================
*/
void func_80080EC4( UnkCtx_80071C48 *ctx, s32 group, s32 slot )
{
    func_80080D0C( ctx, group, slot, 11 );
}

/*
================
func_80080EE4

func_80080D0C of kind 3
================
*/
void func_80080EE4( UnkCtx_80071C48 *ctx, s32 group, s32 slot )
{
    func_80080D0C( ctx, group, slot, 3 );
}

/*
================
func_80080F04

func_80080D0C of kind 9
================
*/
void func_80080F04( UnkCtx_80071C48 *ctx, s32 group, s32 slot )
{
    func_80080D0C( ctx, group, slot, 9 );
}

/*
================
func_80080F24

func_80080D0C of kind 1
================
*/
void func_80080F24( UnkCtx_80071C48 *ctx, s32 group, s32 slot )
{
    func_80080D0C( ctx, group, slot, 1 );
}

/*
================
func_80080F44

func_80080D0C of kind 8
================
*/
void func_80080F44( UnkCtx_80071C48 *ctx, s32 group, s32 slot )
{
    func_80080D0C( ctx, group, slot, 8 );
}

/*
================
func_80080F64

func_80080D0C of kind 12, with pos[1], pos[0] as the place it reads (D_800D2A90, D_800D2A94:
the unit's unk_12C, unk_12E, func_80080BD4)
================
*/
void func_80080F64( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s16 *pos )
{
    s32 a;
    s32 b;

    a = pos[1];
    b = pos[0];
    D_800D2A90 = a;
    D_800D2A94 = b;
    func_80080D0C( ctx, group, slot, 12 );
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080F94);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081074);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081634);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800817D4);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800818B8);

INCLUDE_RODATA("asm/main/nonmatchings/6C9EC", D_8001E9A0);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800818DC);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800819B4);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081A90);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081BA0);
#ifdef NON_MATCHING
/*
================
func_80081BA0

0 when func_800818B8 gives 3..5; else by func_800819B4: 1 for 0, 2 for 1 or 2, 0 otherwise

NON_MATCHING: the first switch is exact. For the second, retail keeps a compare tree (< 3,
> 0, != 0) with each result loaded in a jump's delay slot; GCC here turns cases 1, 2 against
the default into 2 * (n < 3). Tried: a result variable, default first or last, an if chain
================
*/
s32 func_80081BA0( UnkUnit_80071C48 *unit )
{
    switch ( func_800818B8( unit ) ) {
    case 3:
    case 4:
    case 5:
        return 0;
    }
    switch ( func_800819B4( unit ) ) {
    case 0:
        return 1;
    case 1:
    case 2:
        return 2;
    }
    return 0;
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081C1C);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081D3C);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081E2C);
