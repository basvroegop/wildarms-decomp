// 6C9EC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include <rand.h>
#include <memory.h>
#include <strings.h>
#include "main/main.h"

char D_800D2868[] = "MISS!";        /* .sdata; a named array while func_8007DB28 is asm */
s32 D_800D2870 = 0;
u8 D_800D2874 = 0;

s32 D_800D2A90;                     /* .sbss: this unit reaches them through $gp */
s32 D_800D2A94;
s16 D_800D2E68;                     /* .sbss common */

/*
================
func_8007D60C

Lays out the text in D_800DCA98 for the message box (the callers pass a second argument
that the body never reads)
================
*/
void func_8007D60C( UnkStruct_80114CD0 *box, s32 arg1 )
{
    box->unk_28 = func_800540F4( D_800DCA98, 0x100, 500, 31, 0, D_800D2558 | 0x340 );
}

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007D660);
#ifdef NON_MATCHING
/*
================
func_8007D660

Builds battle message id in D_800DCA98 for the message box D_80104C88 by the id's kind
(D_800C9420): the text alone, a character's or a group's name before it, names and arguments in
the message arguments of D_8010DFB8 (arg3, arg4 and by kind), or a name of D_80019E00 spliced in

NON_MATCHING: exact (US; gate 165 OK, rules clean) with two declarations in game_tables.h, a
header-lane request: char *D_8001D4E4[12] (retail indexes it as slot * 4 + arg3, one array, not
[3][4]) and char (*D_80019E00[])[8] (retail adds the + 8 of record arg3 + 1 as an offset:
D_80019E00[0][arg3 + 1][n] and [arg3 + 1], [arg3] in kind 16). The draft below keeps today's
types and spells those places as they allow
================
*/
// RULE-EXCEPTION: R25, a definition without a prototype (see 6C9EC.h): the callers pass six or
// seven arguments, and retail reads arg5 as a halfword
void func_8007D660( id, group, slot, arg3, arg4, arg5 )
    s32 id;
    s32 group;
    s32 slot;
    s32 arg3;
    s32 arg4;
    u16 arg5;
{
    UnkStruct_80114CD0 *box;
    UnkCtx_80071C48 *ctx;
    char            **names;
    s32             len;
    s32             n;

    box = &D_80104C88;
    names = D_800C75FC[slot];
    box->unk_0 = 1;
    box->unk_24 = 40;
    D_8010DFB8.unk_0[0].n = arg3;
    box->unk_2 = arg5;
    D_8010DFB8.unk_0[1].n = arg4;
    ctx = D_800D2DB8;
    switch ( D_800C9420[id] ) {
    case 0:
    case 2:
    case 3:
        strcpy( D_800DCA98, D_80019DAC[id] );
        func_8007D60C( box, id );
        break;
    case 1:
    case 9:
        if ( group == 4 ) {
            strcpy( D_800DCA98, D_80011ABC[slot] );
            if ( D_800C9420[id] == 1 && D_800D2E68 >= 2 ) {
                id++;
            }
            strcat( D_800DCA98, D_80019DAC[id] );
            func_8007D60C( box, id );
        } else {
            strcpy( D_800DCA98, D_8001A434[ctx->unk_64[group].unk_8] );
            strcat( D_800DCA98, D_80019DAC[id] );
            func_8007D60C( box, id );
        }
        break;
    case 4:
        D_8010DFB8.unk_0[0].str = D_80011C3C[slot]->unk_1;
        strcpy( D_800DCA98, D_80019DAC[id] );
        func_8007D60C( box, id );
        box->unk_3 = slot;
        box->unk_2 |= 0x4;
        break;
    case 5:
        strcpy( D_800DCA98, names[arg3] + 1 );
        strcat( D_800DCA98, D_80019DAC[id] );
        func_8007D60C( box, id );
        break;
    case 6:
        D_8010DFB8.unk_0[0].str = D_8001A434[ctx->unk_64[group].unk_8];
        D_8010DFB8.unk_0[1].str = D_80011ABC[slot];
        strcpy( D_800DCA98, D_8001BB48[arg3] + 1 );
        func_8007D60C( box, id );
        break;
    case 7:
        D_8010DFB8.unk_0[0].str = D_8001D4E4[slot][arg3];
        strcpy( D_800DCA98, D_80019DAC[id] );
        func_8007D60C( box, id );
        break;
    case 8:
        strcpy( D_800DCA98, D_80019DAC[id] );
        len = strlen( D_800DCA98 );
        for ( n = 7; n > 0; n-- ) {
            if ( D_80019E00[0][( arg3 + 1 ) * 8 + n] != ' ' ) {
                break;
            }
        }
        memcpy( &D_800DCA98[len], &D_80019E00[0][( arg3 + 1 ) * 8], n + 1 );
        strcpy( &D_800DCA98[len + n + 1], D_80019DAC[id + 1] );
        func_8007D60C( box, id );
        break;
    case 10:
        strcpy( D_800DCA98, D_8001D7F8[arg3] + 1 );
        func_8007D60C( box, id );
        break;
    case 16:
        strcpy( D_800DCA98, D_80019DAC[id] );
        memcpy( &D_800DCA98[10], &D_80019E00[0][arg3 * 8], 7 );
        D_800DCA98[17] = '\0';
        func_8007D60C( box, id );
        break;
    }
}
#endif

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
#ifdef NON_MATCHING
/*
================
func_8007DB28

Sets the sprites of number record num (obj is not read): "MISS!" in the 8 x 12 font for a
negative value, else the value's digits in the 16 x 16 font, centred by its length (> 10, > 100,
> 1000) and each a step further in unk_44

NON_MATCHING: register allocation only (161 of 164 words; unk_44 is s16 now): retail holds
num in $t1 and digits in $a1, one more t-register through the digit loop, so its mfhi goes to
$s0 (saved, frame 0x20; here 0x18). A 20-minute permuter run got from 1725 to 1190 only. When it
is C: miss's initializer is retail's first .sdata object (0x800D2868), so D_800D2868 goes and
D_800D2870 and D_800D2874 are defined after this function; D_8001E990 (left) and D_8001E9A0
leave INCLUDE_RODATA (both checked: the gate then lines up)
================
*/
void func_8007DB28( UnkNum_8007DDBC *num, UnkObj_8008E14C *obj, s32 value )
{
    u8 miss[6] = "MISS!";
    s32 left[4] = { 6, 12, 18, 24 };
    s32 digits;
    s32 count;
    s32 place;
    s32 x;
    s32 ch;
    s32 n;
    s32 i;

    if ( value < 0 ) {
        num->unk_50 = 0;
        for ( i = 0; i < 5; i++ ) {
            ch = miss[i];
            num->unk_8[i].unk_0 = ( ch % 32 ) * 8;
            num->unk_8[i].unk_2 = ( ch / 32 ) * 16;
            num->unk_8[i].unk_4 = 8;
            num->unk_8[i].unk_6 = 12;
            num->unk_30[i] = i * 8 - 20;
            num->unk_3A[i] = -6;
            num->unk_50++;
        }
        return;
    }
    if ( value > 1000 ) {
        digits = 3;
    } else if ( value > 100 ) {
        digits = 2;
    } else {
        digits = value > 10;
    }
    n = 0;
    count = 0;
    num->unk_50 = 0;
    x = -left[digits];
    for ( place = 1000; place >= 10; place /= 10, n++ ) {
        if ( value / place != 0 || count != 0 ) {
            num->unk_8[count].unk_0 = ( value / place ) * 16;
            num->unk_8[count].unk_2 = 0xC0;
            num->unk_8[count].unk_4 = 16;
            num->unk_8[count].unk_6 = 16;
            num->unk_30[count] = x;
            x += 12;
            num->unk_3A[count] = -8;
            num->unk_44[count] = -0x40 - n * 32;
            count++;
            value %= place;
            num->unk_50++;
        }
    }
    num->unk_8[count].unk_2 = 0xC0;
    num->unk_8[count].unk_4 = 16;
    num->unk_8[count].unk_6 = 16;
    num->unk_8[count].unk_0 = ( value % 10 ) * 16;
    num->unk_30[count] = x;
    num->unk_3A[count] = -8;
    num->unk_44[count] = -0x40 - n * 32;
    num->unk_50++;
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/6C9EC", func_8007DDBC);
#ifdef NON_MATCHING
/*
================
func_8007DDBC

Takes a free number record of the context (none: nothing) for kind: 0 the turn counter
(ctx->unk_8, one or two digits after a 64 x 16 word, at the settings' screen offset), 4..6 the
unk_154 of the unit of group and slot (kinds 4 and 5 without its sign) through func_8007DB28

NON_MATCHING: 21 words of register allocation in kind 0: retail holds the screen x in $a0 and
the 0xA0 in $a1 (here swapped), and so computes x + 0xC2 into $a0 before the three stores.
Tried: x as s16, its declaration first, an embedded assignment. The case 1..3 labels give
retail's jump table; the u16 casts are retail's andi 0xFFFF
================
*/
void func_8007DDBC( s32 kind, s32 group, s32 slot )
{
    UnkCtx_80071C48 *ctx;
    UnkNum_8007DDBC *num;
    s32 value;
    s32 id;
    s32 x;
    s32 y;
    s32 i;

    ctx = D_800D2DB8;
    for ( i = 0; i < 11; i++ ) {
        if ( ctx->unk_7120[i].unk_0 == 0 ) {
            break;
        }
    }
    if ( i == 11 ) {
        return;
    }
    num = &ctx->unk_7120[i];
    num->unk_0 = 1;
    num->unk_4 = kind;
    switch ( kind ) {
    case 0:
        num->unk_8[0].unk_2 = 0x80;
        num->unk_8[0].unk_0 = 0;
        num->unk_8[0].unk_4 = 0x40;
        num->unk_8[0].unk_6 = 16;
        y = D_80134268.unk_A + 0x70;
        num->unk_3A[2] = y;
        num->unk_3A[1] = y;
        num->unk_3A[0] = y;
        if ( (u16)( ctx->unk_8 / 10 ) ) {
            x = D_80134268.unk_8;
            num->unk_30[0] = x + 0x6E;
            num->unk_8[1].unk_0 = (u16)( ctx->unk_8 / 10 ) * 16;
            num->unk_8[1].unk_2 = 0xA0;
            num->unk_8[1].unk_4 = 16;
            num->unk_8[1].unk_6 = 16;
            num->unk_30[1] = x + 0xB2;
            num->unk_8[2].unk_0 = (u16)( ctx->unk_8 % 10 ) * 16;
            num->unk_8[2].unk_2 = 0xA0;
            num->unk_8[2].unk_4 = 16;
            num->unk_8[2].unk_6 = 16;
            num->unk_30[2] = x + 0xC2;
            num->unk_50 = 3;
        } else {
            x = D_80134268.unk_8;
            num->unk_30[0] = x + 0x76;
            num->unk_8[1].unk_0 = (u16)( ctx->unk_8 % 10 ) * 16;
            num->unk_8[1].unk_2 = 0xA0;
            num->unk_8[1].unk_4 = 16;
            num->unk_8[1].unk_6 = 16;
            num->unk_30[1] = x + 0xBA;
            num->unk_50 = 2;
        }
        num->unk_4E = 0x100;
        num->unk_54 = 32;
        break;
    case 1:
    case 2:
    case 3:
        break;
    case 4:
    case 5:
    case 6:
        value = ctx->unk_64[group].unk_1C[slot].unk_154;
        id = ctx->unk_64[group].unk_1C[slot].unk_1D0;
        if ( ( num->unk_4 == 4 || num->unk_4 == 5 ) && value < 0 ) {
            value = -value;
        }
        num->unk_58 = id;
        func_8007DB28( num, &D_800D2C3C[id], value );
        num->unk_54 = 32;
        num->unk_4E = 0;
        break;
    }
}
#endif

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
id's screen place, in the panel's coordinates (arg3 is not read: 7EDCC passes -1, 827E4 0)
================
*/
void func_8007E088( u_long *ot, unkPanel_t *panel, s32 id, s32 arg3 )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[id];
    func_80057ADC( ot, panel );
    func_80057310( obj->unk_54.xy.vx - D_80134268.unk_8 - panel->unk_8.x - 8,
                   obj->unk_54.xy.vy - D_80134268.unk_A - panel->unk_8.y - 32, 16, 16,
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

/*
================
func_8007E340

Whether character member (1 or 2) can pay for entry index (member 1: D_80133DD8.unk_3A4) or id
(member 2: func_80047EE4) from its unk_8, less what its pending command of kind 3 takes (as
func_8007E554); not while state bit 2 is set or with flags 0x30 in its unk_1. Member 0 gives
func_8009D8D8( index ). The ok flag is a u8: as an int, GCC computes the sign test in its
register instead of $v0

The unmasked func_8009D8D8 result is settled: the call is undeclared (8CCB8.h)
================
*/
s32 func_8007E340( s32 index, s32 id, s32 member )
{
    UnkCtx_80071C48 *ctx;
    u8 ok;
    s32 n;

    ctx = D_800D2DB8;
    switch ( member ) {
    case 0:
        // RULE-EXCEPTION: R25, undeclared: retail returns the u16 result unmasked (8CCB8.h)
        return func_8009D8D8( index );
    case 1:
        if ( func_800705D0( ctx->unk_25E8->unk_1C[member].unk_1D, 2 ) ) {
            return 0;
        }
        n = D_80133DD8.unk_14[member].unk_8;
        if ( D_800D2F08 == 2 && ( ctx->unk_25E8->unk_1C[member].unk_110[1].unk_0 & 0xF ) == 3 ) {
            n -= D_80133DD8.unk_3A4[ctx->unk_25E8->unk_1C[member].unk_110[1].unk_2].unk_1;
        }
        ok = 0;
        if ( !( D_80133DD8.unk_14[member].unk_1 & 0x30 ) ) {
            ok = n - D_80133DD8.unk_3A4[index].unk_1 >= 0;
        }
        return ok;
    case 2:
        if ( func_800705D0( ctx->unk_25E8->unk_1C[member].unk_1D, 2 ) ) {
            return 0;
        }
        n = D_80133DD8.unk_14[member].unk_8;
        if ( D_800D28BC != 0 && ( ctx->unk_25E8->unk_1C[member].unk_110[1].unk_0 & 0xF ) == 3 ) {
            n -= func_80047EE4( ctx->unk_25E8->unk_1C[member].unk_110[1].unk_1 )->unk_1;
        }
        ok = 0;
        if ( !( D_80133DD8.unk_14[member].unk_1 & 0x30 ) ) {
            ok = n - func_80047EE4( id )->unk_1 >= 0;
        }
        return ok;
    }
    // R36: no return for any other member; it falls off the end, as retail
}

/*
================
func_8007E554

The unk_8 of character 1 or 2 (id), less what the party member's pending command of kind 3
takes: for character 1 (with D_800D2F08 2) the unk_1 of its D_80133DD8.unk_3A4 entry, for
character 2 (with D_800D28BC set) that of func_80047EE4's entry
================
*/
s32 func_8007E554( s32 id )
{
    UnkCtx_80071C48 *ctx;
    s32 n;

    ctx = D_800D2DB8;
    switch ( id ) {
    case 1:
        n = D_80133DD8.unk_14[id].unk_8;
        if ( D_800D2F08 == 2 && ( ctx->unk_25E8->unk_1C[id].unk_110[1].unk_0 & 0xF ) == 3 ) {
            n -= D_80133DD8.unk_3A4[ctx->unk_25E8->unk_1C[id].unk_110[1].unk_2].unk_1;
        }
        break;
    case 2:
        n = D_80133DD8.unk_14[id].unk_8;
        if ( D_800D28BC != 0 && ( ctx->unk_25E8->unk_1C[id].unk_110[1].unk_0 & 0xF ) == 3 ) {
            n -= func_80047EE4( ctx->unk_25E8->unk_1C[id].unk_110[1].unk_1 )->unk_1;
        }
        break;
    }
    // BUG: n is not set for any other id (R36: retail returns whatever $s0 held)
    return n;
}

/*
================
func_8007E640

The count of entry list slot slot, less one for each command of kind 4 for its entry the party
members before the current one (D_800D2C58->unk_2) hold, when the entry is used up by use
(D_800139CC flag 0x1 of unk_2); character 1's second command counts too, also for the current
member with D_800D2F08 2

================
*/
s32 func_8007E640( s32 slot )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); one command, the type of cmd.
    // R36: declared, unused
    UnkCmd_8008EE10 spare;
    UnkCtx_80071C48 *ctx;
    UnkStruct_800139CC *entry;
    UnkCmd_8008EE10 *cmd;
    s32 chr;
    s32 id;
    s32 n;
    s32 i;

    id = D_8010E6C0[slot];
    n = D_80104E00[slot];
    ctx = D_800D2DB8;
    entry = func_8004702C( id );
    for ( i = 0; i < D_800D2C58->unk_2; i++ ) {
        chr = D_80134BD8.unk_0[i];
        cmd = ctx->unk_25E8->unk_1C[chr].unk_110;
        if ( ( cmd[0].unk_0 & 0xF ) == 4 && id == cmd[0].unk_1 ) {
            n -= entry->unk_2.half & 1;
        }
        if ( chr == 1 && ( cmd[1].unk_0 & 0xF ) == 4 && id == cmd[1].unk_1 ) {
            n -= entry->unk_2.half & 1;
        }
    }
    chr = D_80134BD8.unk_0[D_800D2C58->unk_2];
    if ( chr == 1 && D_800D2F08 == 2
         && ( ctx->unk_25E8->unk_1C[1].unk_110[1].unk_0 & 0xF ) == 4
         && id == ctx->unk_25E8->unk_1C[1].unk_110[1].unk_1 ) {
        n -= entry->unk_2.half & 1;
    }
    return n;
}

/*
================
func_8007E7F4

Fills the entry list with the 21 entries 0xB5..0xC9, each counted in D_80104E00: the ones held
(unk_174 with a count in unk_274) and the ones in equipment slot 4 of a party member
================
*/
void func_8007E7F4( void )
{
    s32 i;
    s32 id;

    for ( i = 0; i < 21; i++ ) {
        D_8010E6C0[i] = i + 0xB5;
        D_80104E00[i] = 0;
    }
    for ( i = 0; i < 0x100; i++ ) {
        id = D_80133DD8.unk_174[i];
        if ( id >= 0xB5 && id < 0xCA && D_80133DD8.unk_274[i] ) {
            D_80104E00[id - 0xB5]++;
        }
    }
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80133DD8.unk_14[D_80134BD8.unk_0[i]].unk_24[4];
        if ( id >= 0xB5 && id < 0xCA ) {
            D_80104E00[id - 0xB5]++;
        }
    }
    D_800D2D5A = 21;
}

/*
================
func_8007E92C

Empty
================
*/
void func_8007E92C( void )
{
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

func_8006DE08( win, 4, ... ) for every party member, then the party group's unk_6 becomes 2
================
*/
void func_8007E964( unkWindow_t *win )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        func_8006DE08( win, 4, D_80134BD8.unk_0[i] );
    }
    ctx->unk_25E8->unk_6 = 2;
}

/*
================
func_8007E9F0

func_8006DE08( win, 4, ... ) for every party member; the party group's unk_6 becomes 0 and
func_800689A4( ctx, 2 ) runs
================
*/
void func_8007E9F0( unkWindow_t *win )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        func_8006DE08( win, 4, D_80134BD8.unk_0[i] );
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

/*
================
func_8007ECD4

Gives the party member in slot a command of kind 4 for id against target and group: in
unk_110[0] (+ 0x10 with which 2) with which set, else in unk_110[1]; unk_110[0] has no slot
for group 4 or -1
================
*/
void func_8007ECD4( unkWindow_t *win, s32 slot, s32 id, s32 target, s32 which, s32 group )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    i = D_80134BD8.unk_0[slot];
    if ( which ) {
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_0 = 4;
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_1 = id;
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_2 = target;
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_4 = group;
        if ( which == 2 ) {
            ctx->unk_25E8->unk_1C[i].unk_110[0].unk_0 += 0x10;
        }
    } else {
        ctx->unk_25E8->unk_1C[i].unk_110[1].unk_0 = 4;
        ctx->unk_25E8->unk_1C[i].unk_110[1].unk_1 = id;
        ctx->unk_25E8->unk_1C[i].unk_110[1].unk_2 = target;
        ctx->unk_25E8->unk_1C[i].unk_110[1].unk_4 = group;
    }
    if ( group == 4 || group == -1 ) {
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_6 = -1;
    }
}

/*
================
func_8007EE0C

Gives the party member in slot a command of kind 5 for id: kind 0 or 1 in that unk_110 entry,
kind 2 as kind 0x15 and kind 3 as id + 0x15 in unk_110[0]; unk_110[0] then has no target
================
*/
void func_8007EE0C( unkWindow_t *win, s32 slot, s32 id, s32 kind )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    i = D_80134BD8.unk_0[slot];
    switch ( kind ) {
    case 0:
    case 1:
        ctx->unk_25E8->unk_1C[i].unk_110[kind].unk_0 = 5;
        ctx->unk_25E8->unk_1C[i].unk_110[kind].unk_1 = id;
        break;
    case 2:
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_0 = 0x15;
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_1 = id;
        break;
    case 3:
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_0 = 5;
        ctx->unk_25E8->unk_1C[i].unk_110[0].unk_1 = id + 0x15;
        break;
    }
    ctx->unk_25E8->unk_1C[i].unk_110[0].unk_4 = -1;
    ctx->unk_25E8->unk_1C[i].unk_110[0].unk_6 = -1;
}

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

func_8007EF14 for the character in party slot i (win is not read)
================
*/
void func_8007EFB0( unkWindow_t *win, s32 i )
{
    func_8007EF14( D_800D2DB8, D_80134BD8.unk_0[i] );
}

/*
================
func_8007EFE8

Aims the party member's command (unk_110[1] with arg4, else unk_110[0]) by the window's second
cursor (unk_24[1]): at nothing with window flag 0x400, at every unit of the group it picks with
flag 0x800, else at the unit it picks in groups and slots (func_8007E160's lists)
================
*/
void func_8007EFE8( unkWindow_t *win, u8 *groups, u8 *slots, s32 slot, s32 arg4 )
{
    UnkCtx_80071C48 *ctx;
    s32 which;
    s32 group;
    s32 id;

    ctx = D_800D2DB8;
    id = D_80134BD8.unk_0[slot];
    which = arg4 != 0;
    if ( win->unk_1C & 0x400 ) {
        ctx->unk_25E8->unk_1C[id].unk_110[which].unk_4 = -1;
        ctx->unk_25E8->unk_1C[id].unk_110[which].unk_6 = -1;
    } else if ( win->unk_1C & 0x800 ) {
        group = ctx->unk_54[win->unk_24[1]];
        ctx->unk_25E8->unk_1C[id].unk_110[which].unk_4 = group;
        ctx->unk_25E8->unk_1C[id].unk_110[which].unk_6 = -1;
    } else {
        group = ctx->unk_54[groups[win->unk_24[1]]];
        ctx->unk_25E8->unk_1C[id].unk_110[which].unk_4 = group;
        ctx->unk_25E8->unk_1C[id].unk_110[which].unk_6 =
            ctx->unk_64[group].unk_C[slots[win->unk_24[1]]];
    }
}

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
Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8, u8;
func_8007E340 closed with a u8 flag): none closer than the base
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

/*
================
func_8007F298

Steps value by dir, wrapping within the party size, until it is the unk_150 of a party member
from slot on; value as it is when slot is the party size
================
*/
s32 func_8007F298( s32 slot, s32 value, s32 dir )
{
    UnkCtx_80071C48 *ctx;
    s32 used[3];
    s32 n;
    s32 i;

    ctx = D_800D2DB8;
    if ( slot == D_800D2E68 ) {
        return value;
    }
    n = 0;
    for ( i = slot; i < D_800D2E68; i++, n++ ) {
        used[n] = ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]].unk_150;
    }
    for ( ;; ) {
        value += dir;
        if ( value == D_800D2E68 ) {
            value = 0;
        } else if ( value < 0 ) {
            value = D_800D2E68 - 1;
        }
        for ( i = 0; i < n; i++ ) {
            if ( value == used[i] ) {
                return value;
            }
        }
    }
}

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
pointer, a pointer local, a pointer stepped with i. Byte-exact (2026-12-01) as soon as cc1
sees the object as larger than 8 bytes (not small data), and retail agrees: its 4 initialised
bytes lie in .data, where GCC -G8 would put a 4-byte array in .sdata. So 0x800C9468 is part of
a larger object (with D_800C946C, the tail of D_800C9420, or another); which is open (layout)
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

/*
================
func_8007F5E0

Sets up the unit's stats by mode: 0 fills unk_CC and unk_DE (a party unit from its character
through func_80046274 and D_801064C0[0], another from its unk_8 record), 1 does mode 0 and then
func_8007F710, 2 clears unk_DE
================
*/
void func_8007F5E0( UnkUnit_80071C48 *unit, s32 mode )
{
    s32 i;

    if ( unit->unk_4 != NULL ) {
        switch ( mode ) {
        case 0:
            func_8007F5E0( unit, 2 );
            func_80046274( unit->unk_4, -1, -1 );
            for ( i = 0; i < 9; i++ ) {
                unit->unk_DE[i] = unit->unk_CC[i] = D_801064C0[0][i];
            }
            break;
        case 2:
            memset( unit->unk_DE, 0, sizeof( unit->unk_DE ) );
            break;
        case 1:
            func_8007F5E0( unit, 0 );
            func_8007F710( unit );
            break;
        }
    } else {
        switch ( mode ) {
        case 0:
            func_8007F5E0( unit, 2 );
            func_8007F588( unit );
            for ( i = 0; i < 9; i++ ) {
                unit->unk_DE[i] = unit->unk_CC[i];
            }
            break;
        case 2:
            memset( unit->unk_DE, 0, sizeof( unit->unk_DE ) );
            break;
        case 1:
            func_8007F5E0( unit, 0 );
            func_8007F710( unit );
            break;
        }
    }
}

/*
================
func_8007F710

Applies the unit's state bits to the stats in use (unk_DE, by func_8008046C within 9990, 990
for [7]): the D_800C94EC bits by their values (character 1 with unk_F9 3 gets the D_800C9504
bonus even without the bit), bit 0x16 to [4], [2], [3], bit 0x18 adds to [7], bit 7 clears it,
bit 0x20 quarters [4], [5], [2], [3], [6], bits 0x22 and 0x2B add 100 percent; a command of
kind 2 adds 50 to [5], [6], [7]
================
*/
void func_8007F710( UnkUnit_80071C48 *unit )
{
    s32 n;
    s32 i;

    for ( i = 0; i < 5; i++ ) {
        if ( func_800705D0( unit->unk_1D, D_800C94EC[i] ) ) {
            n = unit->unk_5C[D_800C94EC[i]];
            if ( unit->unk_0 == 1 && unit->unk_F9 == 3 ) {
                n += D_800C9504[i];
            }
            func_8008046C( &unit->unk_DE[D_800C94F8[i]], n, 9990 );
        } else if ( unit->unk_0 == 1 && unit->unk_F9 == 3 ) {
            func_8008046C( &unit->unk_DE[D_800C94F8[i]], D_800C9504[i], 9990 );
        }
    }
    if ( func_800705D0( unit->unk_1D, 0x16 ) ) {
        func_8008046C( &unit->unk_DE[4], unit->unk_5C[0x16], 9990 );
        func_8008046C( &unit->unk_DE[2], unit->unk_5C[0x16], 9990 );
        func_8008046C( &unit->unk_DE[3], unit->unk_5C[0x16], 9990 );
    }
    if ( func_800705D0( unit->unk_1D, 0x18 ) ) {
        unit->unk_DE[7] += unit->unk_5C[0x18];
        if ( unit->unk_DE[7] > 990 ) {
            unit->unk_DE[7] = 990;
        }
    }
    if ( func_800705D0( unit->unk_1D, 7 ) ) {
        unit->unk_DE[7] = 0;
    }
    if ( func_800705D0( unit->unk_1D, 0x20 ) ) {
        unit->unk_DE[4] /= 4;
        unit->unk_DE[5] /= 4;
        unit->unk_DE[2] /= 4;
        unit->unk_DE[3] /= 4;
        unit->unk_DE[6] /= 4;
    }
    if ( func_800705D0( unit->unk_1D, 0x22 ) ) {
        func_8008046C( &unit->unk_DE[5], 100, 9990 );
    }
    if ( func_800705D0( unit->unk_1D, 0x2B ) ) {
        func_8008046C( &unit->unk_DE[5], 100, 9990 );
        func_8008046C( &unit->unk_DE[6], 100, 9990 );
        func_8008046C( &unit->unk_DE[7], 100, 990 );
        return;
    }
    // a loop over the first command alone (retail keeps it)
    for ( i = 0; i < 1; i++ ) {
        if ( ( unit->unk_110[i].unk_0 & 0xF ) == 2 ) {
            func_8008046C( &unit->unk_DE[5], 50, 9990 );
            func_8008046C( &unit->unk_DE[6], 50, 9990 );
            func_8008046C( &unit->unk_DE[7], 50, 990 );
        }
    }
}

/*
================
func_8007FA2C

Runs func_8007F5E0 and func_80080284 with flag on every party unit (and func_8007054C) and on
every unit of the groups in ctx->unk_54

================
*/
void func_8007FA2C( s32 flag )
{
    UnkCtx_80071C48 *ctx;
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48 *unit;
    s32 id;             // the unit's index in its group's unk_1C, in both loops
    s32 i;
    s32 j;

    ctx = D_800D2DB8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        unit = &ctx->unk_25E8->unk_1C[id];
        func_8007F5E0( unit, flag );
        func_80080284( unit, flag );
        func_8007054C( unit, flag );
    }
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = &ctx->unk_64[ctx->unk_54[i]];
        for ( j = 0; j < group->unk_A; j++ ) {
            id = group->unk_C[j];
            unit = &group->unk_1C[id];
            func_8007F5E0( unit, flag );
            func_80080284( unit, flag );
        }
    }
}

/*
================
func_8007FBAC

The party's state effects at a turn's end: state bit 0x16 (not with bit 1) and bit 9 of unk_F5
each restore a tenth of the character's unk_6 (bit 0x16's value grows by 10, to 10000); bit
0x10 of unk_F5 raises unk_14 by one up to unk_18; state bit 0 takes 10 percent (not below 1)
with the screen flash. Each change is shown (func_8007DDBC); the battle's state value 5 is
cleared without its bit
================
*/
void func_8007FBAC( void )
{
    UnkCtx_80071C48 *ctx;
    UnkUnit_80071C48 *unit;
    s32 before;
    s32 gain;
    s32 id;
    s32 i;

    ctx = D_800D2DB8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        gain = 0;
        id = D_80134BD8.unk_0[i];
        unit = &ctx->unk_25E8->unk_1C[id];
        if ( func_800705D0( unit->unk_1D, 0x16 ) ) {
            if ( !func_800705D0( unit->unk_1D, 1 ) ) {
                before = unit->unk_C;
                unit->unk_4->unk_4 += unit->unk_4->unk_6 / 10;
                if ( unit->unk_4->unk_4 > unit->unk_4->unk_6 ) {
                    unit->unk_4->unk_4 = unit->unk_4->unk_6;
                }
                func_800700E4( unit );
                gain = unit->unk_C - before;
            }
            unit->unk_5C[0x16] += 10;
            if ( unit->unk_5C[0x16] > 10000 ) {
                unit->unk_5C[0x16] = 10000;
            }
        }
        if ( unit->unk_C != 0 ) {
            if ( func_800705D0( unit->unk_F5, 9 ) && !func_800705D0( unit->unk_1D, 1 ) ) {
                before = unit->unk_C;
                unit->unk_4->unk_4 += unit->unk_4->unk_6 / 10;
                if ( unit->unk_4->unk_4 > unit->unk_4->unk_6 ) {
                    unit->unk_4->unk_4 = unit->unk_4->unk_6;
                }
                func_800700E4( unit );
                gain += unit->unk_C - before;
            }
            if ( gain != 0 ) {
                unit->unk_154 = gain;
                func_8007DDBC( 5, 4, id );
                unit->unk_154 = 0;
            }
            if ( func_800705D0( unit->unk_F5, 0x10 ) && unit->unk_14 < unit->unk_18 ) {
                unit->unk_14++;
                func_800701A8( unit );
                unit->unk_154 = 1;
                func_8007DDBC( 5, 4, id );
                unit->unk_154 = 0;
            }
        }
        if ( func_800705D0( unit->unk_1D, 0 ) ) {
            before = unit->unk_C;
            func_8008046C( &unit->unk_4->unk_4, -10, unit->unk_4->unk_6 );
            if ( unit->unk_4->unk_4 <= 0 ) {
                unit->unk_4->unk_4 = 1;
            }
            func_800700E4( unit );
            unit->unk_154 = before - unit->unk_C;
            if ( unit->unk_154 != 0 ) {
                func_8002DC34( 0x60, 0, 0, 0, 0, 0, 1, -16 );
                func_8007DDBC( 4, 4, id );
                unit->unk_154 = 0;
            }
        }
    }
    if ( !func_800705D0( ctx->unk_25EC.unk_0, 5 ) ) {
        ctx->unk_25EC.unk_12[5] = 0;
    }
}

/*
================
func_8007FEF0

Whether the unit is closed to mode (0..9): any mode with state bit 0x1F; with bit 8 of unk_F5
modes 2, 3, 4, 8 and 9; else mode's own bit of unk_F5 for modes below 8, bit 0x1A for 8 and
bit 0xB for 9
================
*/
s32 func_8007FEF0( UnkUnit_80071C48 *unit, s32 mode )
{
    if ( func_800705D0( unit->unk_1D, 0x1F ) ) {
        if ( mode == 0 || mode == 1 || mode == 2 || mode == 3 || mode == 4 || mode == 5
             || mode == 6 || mode == 7 || mode == 8 || mode == 9 ) {
            return 1;
        }
    }
    if ( func_800705D0( unit->unk_F5, 8 ) ) {
        if ( mode == 8 || mode == 3 || mode == 4 || mode == 2 || mode == 9 ) {
            return 1;
        }
    }
    if ( mode < 8 && func_800705D0( unit->unk_F5, mode ) ) {
        return 1;
    }
    if ( mode == 8 && func_800705D0( unit->unk_F5, 0x1A ) ) {
        return 1;
    }
    if ( mode == 9 && func_800705D0( unit->unk_F5, 0xB ) ) {
        return 1;
    }
    return 0;
}

/*
================
func_80080018

Ors into the unit's unk_F0..unk_F4 the status masks of a party unit's equipment (byte[1] of
unk_2 and unk_4..unk_7 of each D_800139CC entry), or else of its unk_8 record (unk_59)
================
*/
void func_80080018( UnkUnit_80071C48 *unit )
{
    s32 id;
    s32 i;

    if ( unit->unk_4 != NULL ) {
        for ( i = 0; i < 5; i++ ) {
            id = unit->unk_4->unk_24[i];
            if ( id >= 0 ) {
                unit->unk_F0 |= D_800139CC[id].unk_2.byte[1];
                unit->unk_F1 |= D_800139CC[id].unk_4;
                unit->unk_F2 |= D_800139CC[id].unk_5;
                unit->unk_F3 |= D_800139CC[id].unk_6;
                unit->unk_F4 |= D_800139CC[id].unk_7;
            }
        }
    } else {
        // the loop of the equipment case, kept around one record: each pass ors the same bytes
        for ( i = 0; i < 5; i++ ) {
            unit->unk_F0 |= unit->unk_8->unk_59[0];
            unit->unk_F1 |= unit->unk_8->unk_59[1];
            unit->unk_F2 |= unit->unk_8->unk_59[2];
            unit->unk_F3 |= unit->unk_8->unk_59[3];
            unit->unk_F4 |= unit->unk_8->unk_59[4];
        }
    }
}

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

/*
================
func_800805CC

func_80080720 for one of the unit's state bits: counter 100 keeps it; a negative counter turns
into its complement; else the bit ends at a chance of D_800C9530[counter] in 0x200 (counter and
value cleared, func_8006D7B4 for a party unit; bit 0x19 also resets the model's scale to
unk_1D2, half of it in y with state bit 0x20), or the counter counts down
================
*/
void func_800805CC( UnkUnit_80071C48 *unit, s32 bit )
{
    UnkObj_8008E14C *obj;
    s32 n;

    n = unit->unk_24[bit];
    if ( n == 100 ) {
        return;
    }
    if ( n < 0 ) {
        unit->unk_24[bit] = ~n;
    } else if ( func_8006C054( 0x200, D_800C9530[n] ) ) {
        func_80070670( unit, unit->unk_1D, bit );
        unit->unk_24[bit] = 0;
        unit->unk_5C[bit] = 0;
        if ( unit->unk_4 != NULL ) {
            func_8006D7B4( D_800D2DB8, unit );
        }
        if ( bit == 0x19 ) {
            obj = &D_800D2C3C[unit->unk_1D0];
            obj->unk_0.unk_1C.vx = obj->unk_0.unk_1C.vy = obj->unk_0.unk_1C.vz = unit->unk_1D2;
            if ( func_800705D0( unit->unk_1D, 0x20 ) ) {
                obj->unk_0.unk_1C.vy = unit->unk_1D2 / 2;
            }
        }
    } else {
        unit->unk_24[bit]--;
    }
}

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

/*
================
func_800808E0

The unit's gauge unk_FC (0..100) and its level unk_FA (0..4, one per 25) by kind: 0 starts it
from the party slot's D_80133DD8.unk_414 entry, 99 from 0, 2 clears unk_F9 and unk_FB, 3 takes
unk_FB off it (a unit without unk_8 record), 5 sets the level (and returns the gauge), 4 adds
D_800D2870 (double for a command of kind 2 or bit 0xA of unk_F5) to a party unit that is not
out (state bits 9 and 0xF) and returns it; a new level runs func_8007171C, level 4 also
state bit 0x12's test, counter 8 and func_80088680
================
*/
s32 func_800808E0( UnkUnit_80071C48 *unit, s32 kind )
{
    UnkCtx_80071C48 *ctx;
    s32 n;
    s32 level;

    n = 0;
    ctx = D_800D2DB8;
    switch ( kind ) {
    case 0:
        unit->unk_FC = D_80133DD8.unk_414[unit->unk_0].unk_1;
        func_800808E0( unit, 2 );
        func_800808E0( unit, 5 );
        break;
    case 2:
        unit->unk_F9 = 0;
        unit->unk_FB = 0;
        break;
    case 5:
        n = unit->unk_FC;
        unit->unk_FA = 0;
        if ( n >= 25 ) {
            unit->unk_FA = 1;
        }
        if ( n >= 50 ) {
            unit->unk_FA++;
        }
        if ( n >= 75 ) {
            unit->unk_FA++;
        }
        if ( n >= 100 ) {
            unit->unk_FA++;
        }
        break;
    case 3:
        if ( unit->unk_8 == NULL ) {
            unit->unk_FC -= unit->unk_FB;
            unit->unk_FB = 0;
            func_800808E0( unit, 5 );
        }
        break;
    case 4:
        if ( unit->unk_2 != 4 ) {
            break;
        }
        if ( func_800705D0( unit->unk_1D, 9 ) && func_800705D0( unit->unk_1D, 0xF ) ) {
            break;
        }
        n = D_800D2870;
        if ( unit->unk_128->unk_0 == 2 || func_800705D0( unit->unk_F5, 0xA ) ) {
            n *= 2;
        }
        unit->unk_FC += n;
        if ( unit->unk_FC > 100 ) {
            unit->unk_FC = 100;
        }
        if ( unit->unk_FC < 0 ) {
            unit->unk_FC = 0;
        }
        level = unit->unk_FA;
        func_800808E0( unit, 5 );
        if ( level < unit->unk_FA ) {
            func_8007171C( unit->unk_0, 1 );
            if ( unit->unk_FA == 4 ) {
                // the test's result is dropped (as retail; setting the bit would be
                // func_80070600)
                func_800705D0( unit->unk_1D, 0x12 );
                func_800701DC( unit, 8 );
                unit->unk_4->unk_1 = 0;
                func_80088680( ctx, unit );
                func_8006D7B4( ctx, unit );
            }
        }
        break;
    case 99:
        unit->unk_FC = 0;
        func_800808E0( unit, 2 );
        func_800808E0( unit, 5 );
        break;
    }
    return n;
}

/*
================
func_80080B90

Sets every party slot's D_80133DD8.unk_414 entry to the two bytes of D_800D2CAC
================
*/
void func_80080B90( void )
{
    s32 i;

    for ( i = 0; i < 3; i++ ) {
        D_80133DD8.unk_414[i].unk_0 = D_800D2CAC[0];
        D_80133DD8.unk_414[i].unk_1 = D_800D2CAC[1];
    }
}

/*
================
func_80080BD4

Puts the unit in handler 5 (step 0), unless it is in handler 8 or has state bit 9 (or, with
flag 0x2, state bit 0x11 or bit 0xE of unk_F5); it targets D_800D2A90, D_800D2A94 with flag
0x4, else the context's group and unit. Flag 0x1 counts unk_152 up, clears unk_154 and unk_100
flag 0x8, which it sets without; flag 0x8 sets unk_100 flag 0x100, which it clears without
================
*/
s32 func_80080BD4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 flags )
{
    if ( unit->unk_18E != 8 && !func_800705D0( unit->unk_1D, 9 ) ) {
        if ( !( flags & 0x2 )
             || ( !func_800705D0( unit->unk_1D, 0x11 ) && !func_800705D0( unit->unk_F5, 0xE ) ) ) {
            unit->unk_18E = 5;
            unit->unk_18D = 0;
            if ( flags & 0x4 ) {
                unit->unk_12C = D_800D2A90;
                unit->unk_12E = D_800D2A94;
            } else {
                unit->unk_12C = ctx->unk_2C;
                unit->unk_12E = ctx->unk_30;
            }
            if ( flags & 0x1 ) {
                unit->unk_152++;
                unit->unk_154 = 0;
                unit->unk_100 &= ~0x8;
            } else {
                unit->unk_100 |= 0x8;
            }
            if ( flags & 0x8 ) {
                unit->unk_100 |= 0x100;
            } else {
                unit->unk_100 &= ~0x100;
            }
        }
    }
    // R36: no return value; it falls off the end, as retail (an implicit int definition)
}

/*
================
func_80080D0C

func_80080BD4 with kind for the unit of group and slot: every unit of the group with slot -1,
every unit of the groups in ctx->unk_54 with group -1
================
*/
void func_80080D0C( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 kind )
{
    UnkGroup_80071C48 *grp;
    s32 i;
    s32 j;

    if ( group == -1 ) {
        for ( i = 0; i < ctx->unk_50; i++ ) {
            grp = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < grp->unk_A; j++ ) {
                func_80080BD4( ctx, &grp->unk_1C[grp->unk_C[j]], kind );
            }
        }
    } else if ( slot == -1 ) {
        grp = &ctx->unk_64[group];
        for ( j = 0; j < grp->unk_A; j++ ) {
            func_80080BD4( ctx, &grp->unk_1C[grp->unk_C[j]], kind );
        }
    } else {
        func_80080BD4( ctx, &ctx->unk_64[group].unk_1C[slot], kind );
    }
}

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

func_80080D0C of kind 12, with other's group and slot (unk_2, unk_0) as the place it reads
(D_800D2A90, D_800D2A94: the unit's unk_12C, unk_12E, func_80080BD4)
================
*/
void func_80080F64( UnkCtx_80071C48 *ctx, s32 group, s32 slot, UnkUnit_80071C48 *other )
{
    s32 a;
    s32 b;

    a = other->unk_2;
    b = other->unk_0;
    D_800D2A90 = a;
    D_800D2A94 = b;
    func_80080D0C( ctx, group, slot, 12 );
}

/*
================
func_80080F94

Takes the unk_154 of the unit of group and slot (when not negative) off unit's unk_C, not below
0; at 0 the unit gets state bit 9 and func_800808E0 kind 99, its model loses flag 0x2 and
func_8006D7B4 runs: 1, else 0
================
*/
s32 func_80080F94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot )
{
    UnkUnit_80071C48 *src;
    s32 damage;
    s32 left;

    src = &ctx->unk_64[group].unk_1C[slot];
    damage = src->unk_154;
    if ( damage >= 0 ) {
        left = unit->unk_C - damage;
        unit->unk_C = left;
        if ( left <= 0 ) {
            unit->unk_C = 0;
        }
        func_8007012C( unit );
    }
    if ( damage < 0 || left > 0 ) {
        return 0;
    }
    func_80070600( unit, unit->unk_1D, 9 );
    func_800808E0( unit, 99 );
    unit->unk_10D = 0;
    func_80071AAC( unit )->unk_A54 &= ~0x2;
    func_8006D7B4( ctx, unit );
    return 1;
}

/*
================
func_80081074

Runs step mode over every unit: the party first (group 4, in party order), then the units of the
groups in use. Returns what some modes count (1: the handlers in use, 5: the units with state
bit 8 or 3, 6: the party's moves still running, 8: the moves of the others, 14: the units with
stat flag 0x8000)
================
*/
s32 func_80081074( UnkCtx_80071C48 *ctx, s32 mode )
{
    UnkObj_8008E14C *obj;
    UnkUnit_80071C48 *unit;
    UnkGroup_80071C48 *grp;
    s32 handler;
    s32 group;
    s32 count;
    s32 slot;
    s32 i;
    s32 j;
    s32 n;

    count = 0;
    for ( i = 0; i < D_800D2E68; i++ ) {
        slot = D_80134BD8.unk_0[i];
        unit = &ctx->unk_25E8->unk_1C[slot];
        ctx->unk_30 = slot;
        obj = &D_800D2C3C[unit->unk_1D0];
        switch ( mode ) {
        case 0:
            handler = unit->unk_18E;
            func_800852A4( handler, ctx, unit );
            if ( handler != unit->unk_18E && unit->unk_18D == 0 && unit->unk_18E == 0
                 && unit->unk_F9 == 4 && unit->unk_128 == &unit->unk_110[1] ) {
                D_800D2874 = slot + 1;
            }
            break;
        case 1:
            count += unit->unk_18E;
            break;
        case 2:
            func_8006DE08( 0, 4, slot );
            break;
        case 3:
            func_8006DEA4( 0, 4, slot );
            break;
        case 10:
            unit->unk_100 &= 0x4000;
            break;
        case 4:
            func_800804C4( ctx, unit );
            break;
        case 6:
            count = func_8006C250( &unit->unk_194 );
            break;
        case 7:
            unit->unk_100 |= 0x200;
            if ( func_8006F734( unit ) ) {
                func_80026770( &obj->unk_0, 0, 0x800, 0 );
                func_8006DCA0( ctx, unit->unk_1D0, 0, 4 );
            } else {
                func_8006DCA0( ctx, unit->unk_1D0, 4, 4 );
            }
            break;
        case 9:
            if ( func_8006F734( unit ) ) {
                func_80026770( &obj->unk_0, 0, 0x800, 0 );
            }
            break;
        case 11:
            obj->unk_A38.unk_C &= ~0x8;
            break;
        case 12:
            if ( func_8006F734( unit ) && unit->unk_4->unk_2E != 0 && !( unit->unk_100 & 0x200 ) ) {
                func_800995E0( ctx, unit );
            }
            break;
        case 13:
            if ( func_8006F734( unit ) ) {
                unit->unk_100 &= ~0x200;
            } else {
                unit->unk_100 |= 0x200;
            }
            break;
        case 14:
            break;
        }
    }
    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = ctx->unk_54[i];
        grp = &ctx->unk_64[group];
        ctx->unk_2C = group;
        for ( j = 0; j < grp->unk_A; j++, n++ ) {
            slot = grp->unk_C[j];
            unit = &grp->unk_1C[slot];
            ctx->unk_30 = slot;
            obj = &D_800D2C3C[unit->unk_1D0];
            switch ( mode ) {
            case 0:
                func_80087778( unit->unk_18E, ctx, unit );
                break;
            case 1:
                count += unit->unk_18E;
                break;
            case 2:
                func_8006DE08( 0, group, slot );
                break;
            case 3:
                func_8006DEA4( 0, group, slot );
                break;
            case 10:
                unit->unk_100 &= 0x4000;
                break;
            case 4:
                func_800804C4( ctx, unit );
                break;
            case 5:
                if ( func_800705D0( unit->unk_1D, 8 ) || func_800705D0( unit->unk_1D, 3 ) ) {
                    count++;
                }
                break;
            case 7:
                func_8006CF68( &unit->unk_194, &unit->unk_158 );
                unit->unk_194.unk_C = unit->unk_194.unk_1C;
                unit->unk_194.unk_C.vz += 0x64000;
                unit->unk_194.unk_2C = unit->unk_194.unk_C;
                unit->unk_194.unk_4 = -( n + 1 ) * 6;
                unit->unk_194.unk_0 = 16;
                unit->unk_194.unk_8 = 0;
            case 8:
                if ( unit->unk_194.unk_4 >= 0 ) {
                    count += func_8006C250( &unit->unk_194 );
                } else {
                    if ( ++unit->unk_194.unk_4 == 0 ) {
                        unit->unk_194.unk_4 = unit->unk_194.unk_0;
                    }
                    count++;
                }
                break;
            case 11:
                obj->unk_A38.unk_C &= ~0x8;
                break;
            case 14:
                if ( unit->unk_8->unk_88 & 0x8000 ) {
                    count++;
                }
                break;
            }
        }
    }
    return count;
}

/*
================
func_80081634

Whether the unit's move against the target of its unk_12C, unk_12E succeeds: never with unk_100
flag 0x1, when func_800708E0 (kind 1) refuses the unit, or against a target whose command is
not 1 or 0xFF or that has unk_100 flag 0x4. Else at a chance in 100 of (unk_DE[3] + the unk_1C
difference) / 10, D_800C9544[unk_DE[8]], state bit 0x1C's value and D_8001D7EA[unk_FA], times
1.5 for a command of kind 2
================
*/
s32 func_80081634( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkUnit_80071C48 *target;
    s32 chance;

    if ( unit->unk_100 & 0x1 ) {
        return 0;
    }
    if ( !func_800708E0( ctx, unit->unk_2, unit->unk_0, 1 ) ) {
        return 0;
    }
    target = &ctx->unk_64[unit->unk_12C].unk_1C[unit->unk_12E];
    if ( target->unk_128->unk_0 != 1 && target->unk_128->unk_0 != 0xFF ) {
        return 0;
    }
    if ( target->unk_100 & 0x4 ) {
        return 0;
    }
    chance = ( unit->unk_DE[3] + ( unit->unk_1C - target->unk_1C ) ) / 10;
    chance += D_800C9544[unit->unk_DE[8]];
    if ( func_800705D0( unit->unk_1D, 0x1C ) ) {
        chance += unit->unk_5C[0x1C];
    }
    chance += D_8001D7EA[unit->unk_FA];
    if ( ( unit->unk_128->unk_0 & 0xF ) == 2 ) {
        chance = chance * 150 / 100;
    }
    return func_8006C054( 100, chance ) != 0;
}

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

/*
================
func_800818DC

The frame list of the unit's unk_8 record for its command slot's kind (func_800818B8): kinds
1 and 3..5 the lists 0..3, NULL for the others
================
*/
u8 *func_800818DC( UnkUnit_80071C48 *unit )
{
    s32 kind = func_800818B8( unit );
    s32 lists[16] = { -1, 0, -1, 1, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

    switch ( lists[kind] ) {
    case 0:
        return unit->unk_8->unk_2C[0];
    case 1:
        return unit->unk_8->unk_2C[1];
    case 2:
        return unit->unk_8->unk_2C[2];
    case 3:
        return unit->unk_8->unk_2C[3];
    case -1:
        return NULL;
    }
}

/*
================
func_800819B4

A 2-bit field of the unit's unk_8 record's byte at 0x8B, by its command slot's kind
(func_800818B8): bits 0-1 for kinds 1 and 99, 2-3 for 3, 4-5 for 4, 6-7 for 5; 0 for others
================
*/
s32 func_800819B4( UnkUnit_80071C48 *unit )
{
    switch ( func_800818B8( unit ) ) {
    case 1:
    case 99:
        return unit->unk_8->unk_8B & 3;
    case 3:
        return ( unit->unk_8->unk_8B >> 2 ) & 3;
    case 4:
        return ( unit->unk_8->unk_8B >> 4 ) & 3;
    case 5:
        return unit->unk_8->unk_8B >> 6;
    }
    return 0;
}

/*
================
func_80081A90

func_800819B4's 2-bit field for the unit's command slot kind (0 for other kinds), or 3 when
the command's D_8001CC84 record has target kind bits 0, 1 or 3 (bits 0, 1, 3 of unk_2_2)
================
*/
s32 func_80081A90( UnkUnit_80071C48 *unit )
{
    s32 n;

    switch ( func_800818B8( unit ) ) {
    case 1:
    case 99:
        n = unit->unk_8->unk_8B & 3;
        break;
    case 3:
        n = ( unit->unk_8->unk_8B >> 2 ) & 3;
        break;
    case 4:
        n = ( unit->unk_8->unk_8B >> 4 ) & 3;
        break;
    case 5:
        n = unit->unk_8->unk_8B >> 6;
        break;
    default:
        n = 0;
        break;
    }
    if ( D_8001CC84[unit->unk_128->unk_1].unk_2_2 & 0xB ) {
        n = 3;
    }
    return n;
}

/*
================
func_80081BA0

0 when func_800818B8 gives 3..5; else by the 2-bit field of func_800819B4: 1 for 0, 2 for 1 or
2, 0 for 3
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
    case 3:
        return 0;
    }
    return 0;
}

/*
================
func_80081C1C

With state bit 0x17 (cleared here), the target answers: its command becomes a kind-3 command
in unk_120 with the acting unit's entry against the acting group and slot, its amount split
into unk_2 (hundreds) and unk_3; the target's handler 1 starts and it gets flag 0x40. Returns
whether the target answered (the callers in 7762C drop it)
================
*/
s32 func_80081C1C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    s32 n;
    s32 answered;

    answered = 0;
    if ( func_800705D0( target->unk_1D, 0x17 ) ) {
        target->unk_128 = &target->unk_120;
        target->unk_120.unk_0 = 3;
        target->unk_128->unk_1 = unit->unk_128->unk_1;
        target->unk_128->unk_4 = ctx->unk_2C;
        target->unk_128->unk_6 = ctx->unk_30;
        n = func_80081D3C( ctx, unit, 0 );
        answered = 1;
        target->unk_128->unk_2 = n / 100;
        target->unk_128->unk_3 = n % 100;
        target->unk_18D = 0;
        target->unk_18E = 1;
        target->unk_100 |= 0x40;
        func_80070670( target, target->unk_1D, 0x17 );
    }
    return answered;
}

/*
================
func_80081D3C

The acting unit's amount against target: with flag, a unit with flag 0x40 gives its command's
unk_2 * 100 + unk_3 (and marks the target 0x80), and one with 0x400 marks the target 0x800;
otherwise its unk_DE[2] times the unk_4 of its command's D_800173E4 entry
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
    return unit->unk_DE[2] * D_800173E4[unit->unk_128->unk_1].unk_4;
}

/*
================
func_80081E2C

With state bit 0x11 or bit 0xE of unk_F5, the unit acts: func_800A2F24 on itself for bit 0x11,
then func_800891F4 on its model; 1 when it acted, else 0
================
*/
s32 func_80081E2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 done;

    done = 0;
    if ( func_800705D0( unit->unk_1D, 0x11 ) || func_800705D0( unit->unk_F5, 0xE ) ) {
        if ( func_800705D0( unit->unk_1D, 0x11 ) ) {
            func_800A2F24( ctx, unit, unit );
        }
        func_800891F4( func_80071AAC( unit ) );
        done = 1;
    }
    return done;
}
