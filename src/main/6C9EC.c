// 6C9EC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include <rand.h>
#include <memory.h>
#include "main/main.h"

char D_800D2868[] = "MISS!";        /* .sdata; a named array while func_8007DB28 is asm */
s32 D_800D2870 = 0;
u8 D_800D2874 = 0;

s32 D_800D2A90;                     /* .sbss: this unit reaches them through $gp */
s32 D_800D2A94;
s16 D_800D2E68;                     /* .sbss common */

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007D60C);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007D660);

/*
================
func_8007DAF4

The number of the context's unk_7120 records in use
================
*/
s32 func_8007DAF4( UnkCtx_80071C48 *ctx )
{
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < 11; i++ ) {
        if ( ctx->unk_7120[i].unk_0 ) {
            n++;
        }
    }
    return n;
}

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

/*
================
func_8007E088

Draws the 16 x 16 cursor sprite (one of four frames by the frame counter) above unit record
id's screen place, in the panel's coordinates
================
*/
void func_8007E088( u_long *ot, unkPanel_t *panel, s32 id )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[id];
    func_80057ADC( ot, panel );
    func_80057310( obj->unk_54 - D_80134268.unk_8 - panel->unk_8.x - 8,
                   obj->unk_56 - D_80134268.unk_A - panel->unk_8.y - 32, 16, 16,
                   ( ( D_801322B8.unk_0 * 4 ) & 0x30 ) + 0xA0, 0xA0, 0x3D0, 0x109 );
}

/*
================
func_8007E160

Lists every unit of the groups in ctx->unk_54 as a group (its place in unk_54) and a slot;
the four entries of each list start as 0xFF
================
*/
void func_8007E160( u8 *groups, u8 *slots, UnkCtx_80071C48 *ctx )
{
    s32 group;
    s32 i;
    s32 j;
    s32 n;

    for ( i = 0; i < 4; i++ ) {
        slots[i] = 0xFF;
        groups[i] = 0xFF;
    }
    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = ctx->unk_54[i];
        j = 0;
        while ( j < ctx->unk_64[group].unk_A ) {
            groups[n] = i;
            slots[n++] = j++;
        }
    }
}

/*
================
func_8007E220

By member (0..2): func_8009D840, func_8009DFF8 of id % 16, or func_80047F00 of id
================
*/
s32 func_8007E220( s32 id, s32 member )
{
    switch ( member ) {
    case 0:
        return func_8009D840( id );
    case 1:
        return func_8009DFF8( id % 16 );
    case 2:
        return func_80047F00( id );
    }
    // R36: no return for any other member; it falls off the end, as retail
}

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
#ifdef NON_MATCHING
/*
================
func_8007E554

The unk_8 of character 1 or 2 (id), less what the party member's pending command of kind 3
takes: for character 1 (with D_800D2F08 2) the unk_1 of its D_80133DD8.unk_3A4 entry, for
character 2 (with D_800D28BC set) that of func_80047EE4's entry

NON_MATCHING: case 1 only, register allocation (retail holds the 2 in $v1, D_800D2F08 in $v0
and the 3 in $a0, and fills the branch delay slot with the 3). Tried: nested ifs, a command
pointer local, % 16, an early return
================
*/
s32 func_8007E554( s32 id )
{
    UnkCtx_80071C48 *ctx;
    s32 n;

    ctx = D_800D2DB8;
    switch ( id ) {
    case 1:
        n = D_80133DD8.unk_14[1].unk_8;
        if ( D_800D2F08 == 2 && ( ctx->unk_25E8->unk_1C[1].unk_110[1].unk_0 & 0xF ) == 3 ) {
            n -= D_80133DD8.unk_3A4[ctx->unk_25E8->unk_1C[1].unk_110[1].unk_2].unk_1;
        }
        break;
    case 2:
        n = D_80133DD8.unk_14[2].unk_8;
        if ( D_800D28BC != 0 && ( ctx->unk_25E8->unk_1C[2].unk_110[1].unk_0 & 0xF ) == 3 ) {
            n -= func_80047EE4( ctx->unk_25E8->unk_1C[2].unk_110[1].unk_1 )->unk_1;
        }
        break;
    }
    // BUG: n is not set for any other id (R36: retail returns whatever $s0 held)
    return n;
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E640);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007E7F4);

void func_8007E92C(void) {
}

/*
================
func_8007E934

Copies the party list D_80134BD8 into group 4's unk_C
================
*/
void func_8007E934( void )
{
    memcpy( D_800D2DB8->unk_64[4].unk_C, &D_80134BD8, sizeof( D_80134BD8 ) );
}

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
#ifdef NON_MATCHING
/*
================
func_8007F1CC

Swaps the unk_150 of the party member in slot with that of the first member whose unk_150 is
value (func_8006C4FC)

NON_MATCHING: same instructions and control flow; register allocation only (retail keeps the
party pointer of the loop in the register its address was built in, GCC here copies it)
================
*/
void func_8007F1CC( s32 slot, s32 value )
{
    UnkCtx_80071C48 *ctx;
    UnkUnit_80071C48 *unit;
    s32 i;

    ctx = D_800D2DB8;
    unit = &ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[slot]];
    for ( i = 0; i < D_800D2E68; i++ ) {
        if ( value == ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]].unk_150 ) {
            func_8006C4FC( &unit->unk_150, &ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]].unk_150 );
            return;
        }
    }
}
#endif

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

/*
================
func_8007F4C0

For a unit with flag 0x2 in unk_100: the move's target becomes one of the eight of D_800C946C
at random, mirrored in vz for a unit with a unk_4 record
================
*/
void func_8007F4C0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkMove_8006C250 *move )
{
    if ( unit->unk_100 & 0x2 ) {
        move->unk_2C = D_800C946C[rand() % 8];
        if ( unit->unk_4 != NULL ) {
            move->unk_2C.vz = -move->unk_2C.vz;
        }
    }
}

/*
================
func_8007F588

Copies six stats of the unit's unk_8 record into unk_CC[2..7]; unk_CC[8] becomes 2
================
*/
void func_8007F588( UnkUnit_80071C48 *unit )
{
    unit->unk_CC[4] = unit->unk_8->unk_5E;
    unit->unk_CC[2] = unit->unk_8->unk_60;
    unit->unk_CC[5] = unit->unk_8->unk_62;
    unit->unk_CC[3] = unit->unk_8->unk_64;
    unit->unk_CC[7] = unit->unk_8->unk_66;
    unit->unk_CC[6] = unit->unk_8->unk_68;
    unit->unk_CC[8] = 2;
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F5E0);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007F710);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007FA2C);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007FBAC);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007FEF0);

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80080018);

/*
================
func_80080168

The unit's reaction to the elements of unk_10E[0], by unk_F1..unk_F4 (func_800808A8 of kinds
14, 13, 11, 12, with a white or green flash for unk_F1 and unk_F3); the result is 0x10 for none
or that of the last one met: 0x20, 8, 0 or -0x10
================
*/
s32 func_80080168( UnkUnit_80071C48 *unit )
{
    s32 n;

    n = 0x10;
    if ( unit->unk_10E[0] & unit->unk_F1 ) {
        func_8002DC34( 0xFF, 0xFF, 0xFF, 0, 0, 0, 1, -8 );
        func_800808A8( unit, 14 );
        n = 0x20;
    }
    if ( unit->unk_10E[0] & unit->unk_F2 ) {
        func_800808A8( unit, 13 );
        n = 8;
    }
    if ( unit->unk_10E[0] & unit->unk_F4 ) {
        func_800808A8( unit, 11 );
        n = 0;
    }
    if ( unit->unk_10E[0] & unit->unk_F3 ) {
        func_8002DC34( 0, 0xFF, 0, 0, 0, 0, 1, -8 );
        func_800808A8( unit, 12 );
        n = -0x10;
    }
    return n;
}

/*
================
func_80080284

By mode: 0 clears unk_F0..unk_F4 and runs func_80080018, 1 runs mode 0 and func_80080364, 7
gives func_80080168's result; 0 otherwise. The same for units with and without a unk_4 record
================
*/
s32 func_80080284( UnkUnit_80071C48 *unit, s32 mode )
{
    s32 result;

    result = 0;
    // the two branches are the same in retail too (its code jumps from one into the other)
    if ( unit->unk_4 != NULL ) {
        switch ( mode ) {
        case 0:
            unit->unk_F4 = 0;
            unit->unk_F3 = 0;
            unit->unk_F2 = 0;
            unit->unk_F1 = 0;
            unit->unk_F0 = 0;
            func_80080018( unit );
            break;
        case 1:
            func_80080284( unit, 0 );
            func_80080364( unit );
            break;
        case 7:
            result = func_80080168( unit );
            break;
        }
    } else {
        switch ( mode ) {
        case 0:
            unit->unk_F4 = 0;
            unit->unk_F3 = 0;
            unit->unk_F2 = 0;
            unit->unk_F1 = 0;
            unit->unk_F0 = 0;
            func_80080018( unit );
            break;
        case 1:
            func_80080284( unit, 0 );
            func_80080364( unit );
            break;
        case 7:
            result = func_80080168( unit );
            break;
        }
    }
    return result;
}

/*
================
func_80080364

Sets the unit's unk_F0..unk_F4 from its state bits: 0x14 makes unk_F0 2, 0x15 makes it 4,
0x2A clears all five; for a unit with a unk_4 record, the battle's state bit 1 adds the low
byte of its value to unk_F2, and bits 0x2E and 0x2F set unk_F2 and unk_F4 to 0xFF
================
*/
s32 func_80080364( UnkUnit_80071C48 *unit )
{
    UnkCtx_80071C48 *ctx;
    u8 *bits;

    ctx = D_800D2DB8;
    bits = ctx->unk_25EC.unk_0;
    if ( func_800705D0( unit->unk_1D, 0x14 ) ) {
        unit->unk_F0 = 2;
    }
    if ( func_800705D0( unit->unk_1D, 0x15 ) ) {
        unit->unk_F0 = 4;
    }
    if ( func_800705D0( unit->unk_1D, 0x2A ) ) {
        unit->unk_F4 = 0;
        unit->unk_F3 = 0;
        unit->unk_F2 = 0;
        unit->unk_F1 = 0;
        unit->unk_F0 = 0;
    }
    if ( unit->unk_4 != NULL ) {
        if ( func_800705D0( bits, 1 ) ) {
            unit->unk_F2 |= ctx->unk_25EC.unk_12[1];
        }
        if ( func_800705D0( unit->unk_1D, 0x2E ) ) {
            unit->unk_F2 = 0xFF;
        }
        if ( func_800705D0( unit->unk_1D, 0x2F ) ) {
            unit->unk_F4 = 0xFF;
        }
    }
    // R36: no return; it falls off the end, as retail (which keeps $v0 live to the exit)
}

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

/*
================
func_80080554

Runs func_80080720 for each state bit of the D_800C952C list (ended by a negative one) that the
state record has
================
*/
void func_80080554( UnkState_80080554 *state )
{
    s32 i;

    for ( i = 0; D_800C952C[i] >= 0; i++ ) {
        if ( func_800705D0( state->unk_0, D_800C952C[i] ) ) {
            func_80080720( state, D_800C952C[i] );
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_800805CC);

/*
================
func_80080720

Steps state bit bit's counter: a negative one turns into its complement; else the bit ends at
a chance of D_800C9530[counter] in 0x200 (bit, counter and value cleared), or the counter
counts down
================
*/
void func_80080720( UnkState_80080554 *state, s32 bit )
{
    s32 n;

    n = state->unk_2[bit];
    if ( n < 0 ) {
        state->unk_2[bit] = ~n;
    } else if ( func_8006C054( 0x200, D_800C9530[n] ) ) {
        func_80070670( NULL, state->unk_0, bit );
        state->unk_2[bit] = 0;
        state->unk_12[bit] = 0;
    } else {
        state->unk_2[bit]--;
    }
}

/*
================
func_800807C4

func_80081074 of 4 on the battle context, then the steps of its state bits (func_80080554)
================
*/
void func_800807C4( void )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    func_80081074( ctx, 4 );
    func_80080554( &ctx->unk_25EC );
}

/*
================
func_80080800

Clears the unit's state bit 0x12 with its counter and value and the record's flag 0x2, then
func_8007F5E0 of mode 1 and func_8006D7B4
================
*/
void func_80080800( UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    func_80070670( unit, unit->unk_1D, 0x12 );
    unit->unk_24[0x12] = 0;
    unit->unk_5C[0x12] = 0;
    obj->unk_A54 &= ~0x2;
    func_8007F5E0( unit, 1 );
    func_8006D7B4( D_800D2DB8, unit );
}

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

/*
================
func_800808A8

func_800808E0 of kind 4, with D_800D2870 from D_8001D7CC[arg1]
================
*/
void func_800808A8( UnkUnit_80071C48 *unit, s32 arg1 )
{
    D_800D2870 = D_8001D7CC[arg1];
    func_800808E0( unit, 4 );
}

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

/*
================
func_800817D4

Uses up the D_800173E4 entry of the unit's command (entry 0x36 instead, once, with state bit
0x29): for unit kind 4 through func_80047FC4 and func_80070160, unless it is a kind-2 unit with
unk_F9 1; otherwise by taking its unk_1 off the unit's unk_14 (not below 0)
================
*/
void func_800817D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEntry_800173E4 *entry;
    s32 id;

    id = unit->unk_128->unk_1;
    if ( func_800705D0( unit->unk_1D, 0x29 ) ) {
        id = 0x36;
        func_80070670( unit, unit->unk_1D, 0x29 );
    }
    entry = &D_800173E4[id];
    if ( unit->unk_2 == 4 ) {
        if ( unit->unk_F9 != 1 || unit->unk_0 != 2 ) {
            func_80047FC4( entry );
            func_80070160( unit );
        }
    } else {
        unit->unk_14 -= entry->unk_1;
        if ( unit->unk_14 < 0 ) {
            unit->unk_14 = 0;
        }
    }
}

/*
================
func_800818B8

The byte of the unit's unk_8 record for its command's unk_2
================
*/
s32 func_800818B8( UnkUnit_80071C48 *unit )
{
    s32 slot;

    slot = unit->unk_128->unk_2;
    return unit->unk_8->unk_8[slot];
}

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
#ifdef NON_MATCHING
/*
================
func_80081C1C

With state bit 0x17 (cleared here), the target answers: its command becomes a kind-3 command
in unk_120 with the acting unit's entry against the acting group and slot, its amount split
into unk_2 (hundreds) and unk_3; the target's handler 1 starts and it gets flag 0x40

NON_MATCHING: needs UnkUnit_80071C48.unk_120 as a UnkCmd_8008EE10 (btl_local.h, now u8[8]);
with that type it compiles 0x10 bytes short of retail, not yet compared further
================
*/
void func_80081C1C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    s32 n;

    if ( func_800705D0( target->unk_1D, 0x17 ) ) {
        target->unk_128 = &target->unk_120;
        target->unk_120.unk_0 = 3;
        target->unk_128->unk_1 = unit->unk_128->unk_1;
        target->unk_128->unk_4 = ctx->unk_2C;
        target->unk_128->unk_6 = ctx->unk_30;
        n = func_80081D3C( ctx, unit, 0 );
        target->unk_128->unk_2 = n / 100;
        target->unk_128->unk_3 = n % 100;
        target->unk_18D = 0;
        target->unk_18E = 1;
        target->unk_100 |= 0x40;
        func_80070670( target, target->unk_1D, 0x17 );
    }
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081D3C);
#ifdef NON_MATCHING
/*
================
func_80081D3C

The acting unit's amount against target: with flag, a unit with flag 0x40 gives its command's
unk_2 * 100 + unk_3 (and marks the target 0x80), and one with 0x400 marks the target 0x800;
otherwise its unk_E2 times the unk_4 of its command's D_800173E4 entry

NON_MATCHING (exact once UnkEntry_800173E4.unk_4 is u16 in game_tables.h: retail reads it with
lhu; tested, the gate stays OK)
================
*/
s32 func_80081D3C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 flag )
{
    UnkUnit_80071C48 *unit;

    unit = &ctx->unk_64[ctx->unk_2C].unk_1C[ctx->unk_30];
    if ( flag ) {
        if ( unit->unk_100 & 0x40 ) {
            target->unk_100 |= 0x80;
            return unit->unk_128->unk_2 * 100 + unit->unk_128->unk_3;
        }
        if ( unit->unk_100 & 0x400 ) {
            target->unk_100 |= 0x800;
        }
    }
    return unit->unk_E2 * D_800173E4[unit->unk_128->unk_1].unk_4;
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_80081E2C);
