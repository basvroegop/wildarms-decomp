// 7EDCC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

// This unit's .sbss, reached through $gp
s16 D_800D2AE8;     // cursor column in the 3x3 grids of func_80090810
s16 D_800D2AEC;     // cursor row
s32 D_800D2AF0;
s32 D_800D2AF4;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;
UnkStruct_800D2E04 D_800D2DF4;

/*
================
func_8008F9EC

Command handler: starts func_8017C65C on the party, then waits for D_800D3034
================
*/
s32 func_8008F9EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8017C65C( ctx, &ctx->unk_25E8->unk_1C[0] );
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008FA74

Command handler: one of two effects at random; the first counts ctx->unk_25EC.unk_12[5] up
================
*/
s32 func_8008FA74( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( rand() & 1 ) {
            func_8007D660( 32, 0, 0, 0, 0, 0 );
            func_800641E0( 5 );
            ctx->unk_25EC.unk_12[5]++;
        } else {
            func_8007D660( 33, 0, 0, 0, 0, 0 );
            func_800641E0( 3 );
        }
        break;
    case 1:
        if ( D_80104C88.unk_0 == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008FB5C

Command handler: one effect, then waits for D_80104C88
================
*/
s32 func_8008FB5C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8007D660( 34, 0, 0, 0, 0, 0 );
        func_800641E0( 5 );
        break;
    case 1:
        if ( D_80104C88.unk_0 == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008FBF4

Command handler: runs func_8017C5FC on the target party member, then waits for D_800D3034
================
*/
s32 func_8008FBF4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8017C5FC( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6],
                       unit->unk_128->unk_1 - 0x42 );
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008FCA4

Command handler: waits for D_80104C88
================
*/
s32 func_8008FCA4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32 ret;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        break;
    case 1:
        if ( D_80104C88.unk_0 == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
func_8008FCF8

Command handler: runs the D_800C9FCC handler of the command, for all targets when the unit is
character 2 with unk_F9 set
================
*/
s32 func_8008FCF8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        func_800641E0( 0x180000 );
    }
    if ( unit->unk_F9 == 1 && unit->unk_0 == 2 ) {
        return D_800C9FCC[unit->unk_128->unk_1]( ctx, unit, obj, 1 );
    }
    return D_800C9FCC[unit->unk_128->unk_1]( ctx, unit, obj, 0 );
}

/*
================
func_8008FDC0

Command handler: runs the battle overlay handler of the command
================
*/
s32 func_8008FDC0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    u8 index;

    if ( unit->unk_18D == 0 ) {
        func_800641E0( 0x180000 );
    }
    index = unit->unk_128->unk_1 % 21;
    return D_800CA2A0[index]( ctx, unit, obj );
}

/*
================
func_8008FE78

Starts an effect of kind for the unit in its effect slot slot, with n entries placed at the unit
(mode 0: unk_168, 1: unk_178 raised 0x1400, 2: unk_168 raised by 0x1000 and the unit's
height); when the slot already holds one, moves its entries to the unit instead. Returns the
slot's effect, NULL when none could start
================
*/
UnkEffect_800877E8 *func_8008FE78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 slot, s32 n,
                                   s32 flags, s32 arg5, s32 arg6, s32 kind, s32 mode )
{
    UnkEffectEntry_80087A74 entries[2];
    VECTOR                  pos;
    UnkEffect_800877E8      *rec;
    s32                     idx;
    s32                     i;

    flags &= ~0x8;
    if ( unit->unk_130[slot] == NULL ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].unk_0 = flags;
            entries[i].unk_1 = arg5;
            entries[i].unk_3 = arg6;
            if ( mode == 0 ) {
                func_800719E8( &entries[i].unk_4.unk_C, unit, 0 );
            } else if ( mode == 1 ) {
                func_8007197C( &entries[i].unk_4.unk_C, unit, -0x1400 );
            } else {
                func_800719E8( &entries[i].unk_4.unk_C, unit, 0 );
                entries[i].unk_4.unk_C.vy -= 0x1000 + func_80071AF4( unit );
            }
            entries[i].unk_4.unk_4 = ( i << 11 ) + ( slot << 8 );
            entries[i].unk_4.unk_0 = 20;
            entries[i].unk_4.unk_8 = 0x60;
        }
        idx = func_800877E8( ctx, kind, n, entries );
        if ( idx >= 0 ) {
            rec = &ctx->unk_711C[idx];
            rec->unk_6 = 0x7D00;
            rec->unk_408 = unit;
        } else {
            rec = NULL;
        }
    } else {
        rec = unit->unk_130[slot];
        for ( i = 0; i < n; i++ ) {
            func_8007197C( &pos, unit, 0 );
            rec->unk_8[i].unk_4.unk_2C.vx = pos.vx;
            rec->unk_8[i].unk_4.unk_2C.vz = pos.vz;
        }
    }
    return rec;
}

/*
================
func_80090054

Ends the effect in the unit's effect slot slot (its timer to 1); returns NULL for the slot
================
*/
UnkEffect_800877E8 *func_80090054( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 slot )
{
    if ( unit->unk_130[slot] != NULL ) {
        unit->unk_130[slot]->unk_6 = 1;
    }
    return NULL;
}

#ifdef NON_MATCHING
// NON_MATCHING: retail's frame is 0x80 bytes larger (0xB8), unread, between the outgoing
// arguments and the saved registers: exactly two UnkEffectEntry_80087A74, the entries array that
// func_8008FE78 fills. With that one unused declaration (below) the function is exact; without
// it the frame is 0x38. No sister function with a used local of that type in that slot, so this
// stays open under decision B2 (deferred list: unused stack areas without a sister)
/*
================
func_8009007C

Keeps the unit's state effects in step with its state bits (2-6, 8 and 0x19, in effect slots
2-6, 0 and 1): starts or moves the effect of each bit that is set, ends the others; all end
while the unit's record has flag 0x1 clear
================
*/
void func_8009007C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entries[2];     // unused: see the NON_MATCHING note
    s32 shown;

    shown = D_800D2C3C[unit->unk_1D0].unk_A54 & 0x1;
    if ( shown && func_800705D0( unit->unk_1D, 2 ) ) {
        unit->unk_130[2] = func_8008FE78( ctx, unit, 2, 1, 0xC, 0x4F, 0, 0, 2 );
    } else {
        unit->unk_130[2] = func_80090054( ctx, unit, 2 );
    }
    if ( shown && func_800705D0( unit->unk_1D, 3 ) ) {
        unit->unk_130[3] = func_8008FE78( ctx, unit, 3, 1, 0xC, 0xD, 0, 0, 2 );
    } else {
        unit->unk_130[3] = func_80090054( ctx, unit, 3 );
    }
    if ( shown && func_800705D0( unit->unk_1D, 4 ) ) {
        unit->unk_130[4] = func_8008FE78( ctx, unit, 4, 2, 0xC, 0xE, 0, 3, 1 );
    } else {
        unit->unk_130[4] = func_80090054( ctx, unit, 4 );
    }
    if ( shown && func_800705D0( unit->unk_1D, 5 ) ) {
        unit->unk_130[5] = func_8008FE78( ctx, unit, 5, 1, 0x8, 0xF, 0, 1, 1 );
    } else {
        unit->unk_130[5] = func_80090054( ctx, unit, 5 );
    }
    if ( shown && func_800705D0( unit->unk_1D, 6 ) ) {
        unit->unk_130[6] = func_8008FE78( ctx, unit, 6, 1, 0xC, 0x10, 0, 3, 2 );
    } else {
        unit->unk_130[6] = func_80090054( ctx, unit, 6 );
    }
    if ( shown && func_800705D0( unit->unk_1D, 8 ) ) {
        unit->unk_130[0] = func_8008FE78( ctx, unit, 0, 1, 0x8, 0x11, 0, 1, 1 );
    } else {
        unit->unk_130[0] = func_80090054( ctx, unit, 0 );
    }
    if ( shown && func_800705D0( unit->unk_1D, 0x19 ) ) {
        unit->unk_130[1] = func_8008FE78( ctx, unit, 1, 1, 0x2, 0x5C, 0x10, 4, 0 );
    } else {
        unit->unk_130[1] = func_80090054( ctx, unit, 1 );
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/7EDCC", func_8009007C);
#endif

/*
================
func_800903C0

Runs func_8009007C on every party member and every unit of the groups in unk_54, when
D_800D2C50 bit 30 is set, D_800D301C is -1 and the battle state is 6 or later
================
*/
void func_800903C0( u_long **ot, s32 buf )
{
    UnkCtx_80071C48 *ctx;
    UnkGroup_80071C48 *group;
    s32 i;
    s32 j;

    ctx = D_800D2DB8;
    if ( ( D_800D2C50 & 0x40000000 ) && D_800D301C == -1 && ctx->unk_2 >= 6 ) {
        for ( i = 0; i < D_800D2E68; i++ ) {
            func_8009007C( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]] );
        }
        for ( i = 0; i < ctx->unk_50; i++ ) {
            group = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < group->unk_A; j++ ) {
                func_8009007C( ctx, &group->unk_1C[group->unk_C[j]] );
            }
        }
    }
}

/*
================
func_80090540

Plays D_800D2DF4.unk_6 (low byte) with func_800641E0, unless it is -1
================
*/
void func_80090540( void )
{
    if ( D_800D2DF4.unk_6 != -1 ) {
        func_800641E0( ( D_800D2DF4.unk_6 & 0xFF ) | 0x80000 );
        func_800641E0( 0x180000 );
    }
}

/*
================
func_80090584

x of window index's placement in D_800CA3A8
================
*/
s32 func_80090584( s32 index )
{
    return D_800CA3A8[index].unk_0.x;
}

/*
================
func_8009059C

Shows (on) or hides a sprite: flags 0x3801
================
*/
void func_8009059C( UnkSprite_8012F4A8 *sprite, s32 on )
{
    if ( on != 0 ) {
        sprite->unk_10 |= 0x3801;
    } else {
        sprite->unk_10 &= ~0x3801;
        func_80055998( sprite, 16, 16 );
    }
    if ( sprite->unk_10 & 0x1 ) {
        func_800559A4( sprite, 128, 0 );
        func_800559A4( sprite, 128, 1 );
    }
}

/*
================
func_80090624

Shows or hides the first (group 1) or the last (group 2) five sprites of D_8012F390
================
*/
void func_80090624( s32 group, s32 on )
{
    s32 i;

    switch ( group ) {
    case 1:
        for ( i = 0; i < 5; i++ ) {
            func_8009059C( &D_8012F390[i], on );
        }
        break;
    case 2:
        for ( i = 5; i < 10; i++ ) {
            func_8009059C( &D_8012F390[i], on );
        }
        break;
    }
}

/*
================
func_800906C8

Closes the battle menus by the bits of flags: 0x1 resets the menu record and closes the open
windows, 0x2 hides both sprite groups, 0x4 restores the party saved in D_800DD2D8. win is unused
================
*/
void func_800906C8( unkWindow_t *win, s32 flags )
{
    s32 i;
    unkWindow_t *open;

    if ( flags & 0x1 ) {
        D_800D2C6C->unk_0 = 0;
        D_800D2C50 &= ~0x8000005;
        for ( i = 0; i < D_800D2660; i++ ) {
            open = D_8012F978[D_8012FA18[i]];
            if ( open->unk_1C & 0x80000000 ) {
                open->unk_1C &= 0x3FFFFFFF;
                open->unk_18( 2, open );
            }
        }
    }
    if ( flags & 0x2 ) {
        func_80090624( 1, 0 );
        func_80090624( 2, 0 );
    }
    if ( flags & 0x4 ) {
        func_8007E934();
        D_80133DD8.unk_8 = D_800DD2D8;
    }
}

/*
================
func_80090810

Moves the cursor (D_800D2AE8, D_800D2AEC) over a 3x3 grid by the pad bits (0x4000 up, 0x8000
down, 0x10000 left, 0x20000 right) and returns the entry under it, of the second grid when alt
is set. An empty corner (-1) pulls the cursor back to the middle row or column it came from
================
*/
s32 func_80090810( s32 pad, s32 alt )
{
    s16 grid[3][3] = {
        { -1, 1, -1 },
        { 3, 0, 4 },
        { -1, 2, -1 }
    };
    s16 altGrid[3][3] = {
        { -1, 7, -1 },
        { 8, 5, 9 },
        { -1, 6, -1 }
    };
    s16 col;
    s16 row;

    col = D_800D2AE8;
    row = D_800D2AEC;
    if ( pad & 0x4000 ) {
        D_800D2AEC = row - 1;
    } else if ( pad & 0x8000 ) {
        D_800D2AEC = row + 1;
    } else if ( pad & 0x10000 ) {
        D_800D2AE8 = col - 1;
    } else if ( pad & 0x20000 ) {
        D_800D2AE8 = col + 1;
    }
    if ( D_800D2AE8 < 0 ) {
        D_800D2AE8 = 0;
    }
    if ( D_800D2AE8 > 2 ) {
        D_800D2AE8 = 2;
    }
    if ( D_800D2AEC < 0 ) {
        D_800D2AEC = 0;
    }
    if ( D_800D2AEC > 2 ) {
        D_800D2AEC = 2;
    }
    if ( alt ) {
        if ( altGrid[D_800D2AEC][D_800D2AE8] == -1 ) {
            if ( row == 1 ) {
                D_800D2AE8 = 1;
            }
            if ( col == 1 ) {
                D_800D2AEC = 1;
            }
        }
        return altGrid[D_800D2AEC][D_800D2AE8];
    }
    if ( grid[D_800D2AEC][D_800D2AE8] == -1 ) {
        if ( row == 1 ) {
            D_800D2AE8 = 1;
        }
        if ( col == 1 ) {
            D_800D2AEC = 1;
        }
    }
    return grid[D_800D2AEC][D_800D2AE8];
}

/*
================
func_80090A9C

Sets up the D_8012F390 sprites and the D_8012F550 windows of the battle menus from their tables
================
*/
void func_80090A9C( void )
{
    s32 i;

    D_800D2C6C = &D_800D2DF4;
    D_800D2DF4.unk_0 = 0;
    D_800D2DF4.unk_2 = 0;
    D_800D2DF4.unk_4 = 0;
    func_800585CC( &D_80117698 );
    for ( i = 0; i < 10; i++ ) {
        func_80055A04( &D_8012F390[i], &D_800DCCE8[i], D_800CA2F4[i].unk_0, D_800CA2F4[i].unk_8 );
        D_8012F390[i].unk_14 = D_800CA2F4[i].unk_10;
        D_8012F390[i].unk_15 = D_800CA2F4[i].unk_11;
    }
    for ( i = 0; i < 11; i++ ) {
        func_80056510( &D_8012F550[i], D_800CA3A8[i].unk_C, &D_800CA3A8[i].unk_0,
                       D_800CA3A8[i].unk_8 | 0x8 );
    }
}

/*
================
func_80090C0C

Runs the battle command menu for one frame (the battle twin of 472B0's func_80058A98). States
(D_800D2C6C->unk_0): 0 waits for the party's turn (ctx->unk_38 bit 2) and opens the first ring,
1 picks one of its commands (sprites 0-4: Fight, Equip, Unit, Auto Battle, Run; captions
D_8001B000), 2 runs the window of that command, 3 picks a command of the second ring (sprites
5-9: Attack, Force, Skill, Item, Defend) for the party member in D_800D2C58->unk_2, 4 runs the
window of that command and moves on to the next member. The pad bits 0x1..0x8 hold a direction,
0x200000 selects, 0x80000 goes back, 0x10 shows the caption. noRun is 1 when the battle cannot
be run from (D_800D2C50 bit 1, "Can't run from this battle!"), 2 when every party member is out
(state bits 3, 8 or 9, "Unable to run!!!")
================
*/
void func_80090C0C( s32 pad )
{
    UnkCtx_80071C48 *ctx;
    unkWindow_t *win;
    unkWindow_t *other;
    u8 *bits;
    s32 noRun;
    s32 i;
    s32 j;
    s32 id;
    s32 ret;
    s32 handled;
    s32 depth;

    ctx = D_800D2DB8;
    if ( !( D_800D2C50 & 0x40000000 ) ) {
        return;
    }
    D_800D2C6C = &D_800D2DF4;
    D_800D2C58 = &D_80117698;
    noRun = 0;
    if ( D_800D2C50 & 0x2 ) {
        noRun = 1;
    } else {
        // RULE-EXCEPTION: R30, j counts here and holds a window index in the window loops:
        // retail keeps both in one saved register ($s1, which the index alone, live across no
        // call, would not get); a separate count local reallocates the whole function
        j = 0;
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80134BD8.unk_0[i];
            bits = ctx->unk_25E8->unk_1C[id].unk_1D;
            if ( func_800705D0( bits, 3 ) || func_800705D0( bits, 8 )
                 || func_800705D0( bits, 9 ) ) {
                j++;
            }
        }
        if ( j == D_800D2E68 ) {
            noRun = 2;
        }
    }

    switch ( D_800D2C6C->unk_0 ) {
    case 0:
        if ( ctx->unk_38 & 0x4 ) {
            D_800DD2D8 = D_80133DD8.unk_8;
            D_80133DD8.unk_8 = D_80134BD8;
            func_8007E934();
            func_8006C638( 2 );
            if ( D_80134268.unk_2 != 0 ) {
                if ( D_800D2C58->unk_2 < 0 ) {
                    D_800D2C58->unk_2 = 0;
                }
                if ( D_800D2C58->unk_2 >= D_800D2E68 ) {
                    D_800D2C58->unk_2 = D_800D2E68 - 1;
                }
            } else {
                func_800585CC( D_800D2C58 );
            }
            func_80057208();
            D_800D2C50 |= 0x4;
            func_80090624( 1, 1 );
            func_80090624( 2, 0 );
            D_800D2C6C->unk_0 = 1;
            D_800D2C6C->unk_2 = D_800D2C58->unk_0;
            D_800D2AEC = 1;
            D_800D2AE8 = 1;
            D_800D2C6C->unk_4 = 0;
            win = &D_8012F550[0];
            win->unk_1C = 0x80000000;
            win->unk_18( 1, win );
            win = &D_8012F550[8];
            win->unk_1C = 0x80000000;
            win->unk_18( 1, win );
        }
        break;

    case 1:
        D_800D2C50 &= ~0x8000000;
        D_800D2C58->unk_0 = D_800D2C6C->unk_2;
        // RULE-EXCEPTION: R30, i keeps the previous command until the loop below: retail holds
        // it in the loop counter's register ($s3); a separate local (any declaration order, s16
        // as well) gets $s0
        i = D_800D2C6C->unk_2;
        if ( ctx->unk_752C & 0xF ) {
            func_800641E0( 0 );
        }
        if ( D_80134268.unk_6 != 0 ) {
            D_800D2C6C->unk_2 = func_80090810( pad, 0 );
        } else if ( pad & 0x1 ) {
            D_800D2C6C->unk_2 = 1;
        } else if ( pad & 0x2 ) {
            D_800D2C6C->unk_2 = 2;
        } else if ( pad & 0x4 ) {
            D_800D2C6C->unk_2 = 3;
        } else if ( pad & 0x8 ) {
            D_800D2C6C->unk_2 = 4;
        } else {
            D_800D2C6C->unk_2 = 0;
        }
        if ( i != D_800D2C6C->unk_2 ) {
            D_800D2C6C->unk_4 = 0;
        }
        if ( D_800D2C6C->unk_2 == 4 && noRun ) {
            D_800D2C64->unk_0 = 0;
        }
        D_800D2C6C->unk_4 = ( D_800D2C6C->unk_4 + D_800D300C ) & 0x1F;
        for ( i = 0; i < 5; i++ ) {
            if ( i == D_800D2C6C->unk_2 ) {
                D_8012F390[i].unk_10 |= 0x4000;
                if ( D_800D2C6C->unk_4 < 0x10 ) {
                    func_800559A4( &D_8012F390[i], 0xFF, 0 );
                    func_80055998( &D_8012F390[i], D_800D300C + 0x12, D_800D300C + 0x12 );
                }
            } else {
                func_800559A4( &D_8012F390[i], 0x70, 0 );
            }
        }
        if ( pad & 0x200000 ) {
            if ( D_8012F390[D_800D2C6C->unk_2].unk_14 == 99 ) {
                func_80057208();
                if ( noRun ) {
                    func_800641E0( 3 );
                    break;
                }
                func_800641E0( 1 );
                // BUG: win is not set on this path (nor in the other calls of state 1 and 3
                // that pass it before assigning it); none of the callees reads it
                func_8007E964( win );
                func_800906C8( win, 7 );
                break;
            }
            func_80057208();
            func_800641E0( 1 );
            if ( D_8012F390[D_800D2C6C->unk_2].unk_14 == 50 ) {
                func_8007E9F0( win );
                func_80090624( 1, 0 );
                func_80090624( 2, 1 );
                D_800D2AEC = 1;
                D_800D2AE8 = 1;
                D_800D2C6C->unk_0 = 3;
                D_800D2C6C->unk_2 = 5;
                D_800D2C6C->unk_4 = 0;
                D_800D2C58->unk_2 = func_8007F378( win, 0, 1 );
                if ( D_800D2C58->unk_2 == -1 ) {
                    func_80081074( ctx, 2 );
                    func_80081074( ctx, 3 );
                    func_800906C8( win, 7 );
                } else {
                    win = &D_8012F550[7];
                    win->unk_1C = 0xC0000000;
                    win->unk_18( 1, win );
                    func_8006DE08( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                    func_8006DEA4( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                }
                D_800D2F08 = 0;
                break;
            }
            D_800D2C6C->unk_0 = 2;
            D_800D2C50 |= 0x8000000;
            func_80090624( 1, 0 );
            switch ( D_8012F390[D_800D2C6C->unk_2].unk_14 ) {
            case 4:
            case 6:
                win = &D_8012F550[0];
                break;
            case 9:
                win = &D_8012F550[9];
                break;
            }
            win->unk_28 = D_8012F390[D_800D2C6C->unk_2].unk_14;
            win->unk_1C = 0xC0000100;
            win->unk_18( 1, win );
        } else {
            if ( pad & 0x40000 ) {
                D_800D2C64->unk_0 = 0;
            }
            if ( D_800D2C64->unk_0 >= 0 ) {
                if ( pad & 0x10 ) {
                    func_8005715C( D_8001B000[D_8012F390[D_800D2C6C->unk_2].unk_15],
                                   D_800D2C58->unk_0 != D_800D2C6C->unk_2
                                       || D_800D2C64->unk_0 == 0,
                                   24, 190, 272, 32, 8 );
                } else if ( D_800D2C6C->unk_2 == 4 && noRun ) {
                    func_8005715C( D_80019DAC[noRun == 1 ? 28 : 6], 1, 24, 190, 272, 32, 8 );
                } else {
                    func_80057208();
                }
            }
        }
        break;

    case 2:
        handled = 0;
        for ( i = 0; i < D_800D2660; i++ ) {
            j = D_8012FA18[i];
            win = D_8012F978[j];
            if ( !( win->unk_1C & 0x40000000 ) ) {
                continue;
            }
            ret = win->unk_18( 3, win );
            if ( ret & 0x30000 ) {
                win->unk_1C &= ~0x40000000;
                if ( ret & 0x20000 ) {
                    win->unk_18( 2, win );
                }
                if ( D_800D2F60 > 0 ) {
                    D_800D2F60--;
                    other = D_801044F8[D_800D2F60];
                    other->unk_1C = 0xC0000000;
                }
            }
            if ( ret & 0x100000 ) {
                other = win;
                for ( ;; ) {
                    other->unk_1C &= ~0x40000000;
                    other->unk_18( 2, other );
                    if ( --D_800D2F60 < 0 ) {
                        break;
                    }
                    other = D_801044F8[D_800D2F60];
                }
                D_800D2F60 = 0;
            }
            if ( ret & 0x200000 ) {
                func_80057208();
                func_800906C8( other, 3 );
                D_800D2F60 = 0;
            }
            if ( ret & 0x40000 ) {
                if ( D_800D2F60 + 1 < D_800D2660 ) {
                    other = &D_8012F550[ret & 0xFF];
                    depth = D_800D2F60++;
                    win->unk_1C &= ~0x40000000;
                    D_801044F8[depth] = win;
                    other->unk_28 = win->unk_28;
                    other->unk_1C = ( ret & 0x8F00 ) | 0xC0000000;
                    other->unk_18( 1, other );
                }
            }
            handled++;
            break;
        }
        if ( handled == 0 ) {
            D_800D2C6C->unk_0 = 1;
            func_80090624( 1, 1 );
        }
        break;

    case 3:
        D_800D2C50 &= ~0x8000000;
        D_800D2C58->unk_0 = D_800D2C6C->unk_2;
        id = D_80134BD8.unk_0[D_800D2C58->unk_2];
        i = D_800D2C6C->unk_2;      // the previous command, as in state 1
        if ( ctx->unk_752C & 0xF ) {
            func_800641E0( 0 );
        }
        if ( D_80134268.unk_6 != 0 ) {
            D_800D2C6C->unk_2 = func_80090810( pad, 1 );
        } else if ( pad & 0x1 ) {
            D_800D2C6C->unk_2 = 7;
        } else if ( pad & 0x2 ) {
            D_800D2C6C->unk_2 = 6;
        } else if ( pad & 0x4 ) {
            D_800D2C6C->unk_2 = 8;
        } else if ( pad & 0x8 ) {
            D_800D2C6C->unk_2 = 9;
        } else {
            D_800D2C6C->unk_2 = 5;
        }
        if ( i != D_800D2C6C->unk_2 ) {
            D_800D2C6C->unk_4 = 0;
        }
        if ( D_800D2C6C->unk_2 == 6 && ctx->unk_25E8->unk_1C[id].unk_FB ) {
            D_800D2C64->unk_0 = 0;
        }
        D_800D2C6C->unk_4 = ( D_800D2C6C->unk_4 + D_800D300C ) & 0x1F;
        for ( i = 5; i < 10; i++ ) {
            if ( i == D_800D2C6C->unk_2 ) {
                D_8012F390[i].unk_10 |= 0x4000;
                if ( D_800D2C6C->unk_4 < 0x10 ) {
                    func_800559A4( &D_8012F390[i], 0xFF, 0 );
                    func_80055998( &D_8012F390[i], D_800D300C + 0x12, D_800D300C + 0x12 );
                }
            } else {
                func_800559A4( &D_8012F390[i], 0x70, 0 );
            }
        }
        if ( pad & 0x200000 ) {
            if ( D_8012F390[D_800D2C6C->unk_2].unk_14 == 61 ) {
                func_800641E0( 1 );
                switch ( D_800D2F08 ) {
                case 0:
                    func_8007EB3C( win, D_800D2C58->unk_2, 1 );
                    break;
                case 1:
                    func_8007EB3C( win, D_800D2C58->unk_2, 0 );
                    D_800D2F08 = 2;
                    break;
                case 2:
                    func_8007EB3C( win, D_800D2C58->unk_2, 2 );
                    D_800D2F08 = 0;
                    break;
                }
                func_80057208();
                win = &D_8012F550[7];
                D_800D2F60 = 0;
                win->unk_1C &= 0x3FFFFFFF;
                win->unk_18( 3, win );
                win->unk_18( 2, win );
                if ( func_8007F378( win, D_800D2C58->unk_2 + 1, 1 ) == -1 && D_800D2F08 == 0 ) {
                    func_8007EFB0( win, D_800D2C58->unk_2 );
                    func_800906C8( win, 7 );
                    break;
                }
                func_80090624( 2, 1 );
                D_800D2AEC = 1;
                D_800D2AE8 = 1;
                D_800D2C6C->unk_0 = 3;
                D_800D2C6C->unk_4 = 0;
                if ( D_800D2F08 == 0 ) {
                    func_8007EFB0( win, D_800D2C58->unk_2 );
                    D_800D2C58->unk_2 = func_8007F378( win, D_800D2C58->unk_2 + 1, 1 );
                    func_8006DE08( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                    func_8006DEA4( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                } else {
                    func_8006DDBC( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2], 0 );
                }
                win = &D_8012F550[7];
                win->unk_1C = 0xC0000000;
                win->unk_18( 1, win );
            } else if ( D_800D2C6C->unk_2 == 6 && ctx->unk_25E8->unk_1C[id].unk_FB ) {
                func_800641E0( 3 );
                break;
            } else {
                func_800641E0( 1 );
                func_80057208();
                D_800D2C6C->unk_0 = 4;
                D_800D2C50 |= 0x8000000;
                func_80090624( 2, 0 );
                switch ( D_8012F390[D_800D2C6C->unk_2].unk_14 ) {
                case 1:
                    win = &D_8012F550[1];
                    break;
                case 3:
                    win = &D_8012F550[3];
                    break;
                case 10:
                    win = &D_8012F550[10];
                    break;
                case 60:
                    win = &D_8012F550[8];
                    break;
                }
                win->unk_28 = D_8012F390[D_800D2C6C->unk_2].unk_14;
                win->unk_1C = 0xC0000200;
                win->unk_18( 1, win );
                win = &D_8012F550[7];
                win->unk_1C &= ~0x40000000;
                win->unk_18( 3, win );
                break;
            }
        }
        if ( pad & 0x80000 ) {
            func_80057208();
            if ( ctx->unk_25E8->unk_1C[id].unk_FB && D_800D2F08 != 2 ) {
                func_8006DE08( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                func_8006DEA4( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                D_800D2F08 = 0;
            } else if ( func_8007F378( win, D_800D2C58->unk_2 - 1, -1 ) == -1 && D_800D2F08 == 0 ) {
                func_800641E0( 2 );
                func_80090624( 1, 1 );
                func_80090624( 2, 0 );
                win = &D_8012F550[7];
                D_800D2AEC = 1;
                D_800D2AE8 = 1;
                D_800D2C6C->unk_0 = 1;
                D_800D2C6C->unk_2 = 0;
                D_800D2C6C->unk_4 = 0;
                win->unk_1C &= 0x3FFFFFFF;
                win->unk_18( 3, win );
                win->unk_18( 2, win );
                break;
            } else {
                func_80090624( 2, 1 );
                win = &D_8012F550[7];
                D_800D2AEC = 1;
                D_800D2AE8 = 1;
                D_800D2C6C->unk_0 = 3;
                D_800D2C6C->unk_4 = 0;
                win->unk_1C &= 0x3FFFFFFF;
                win->unk_18( 3, win );
                win->unk_18( 2, win );
                if ( D_800D2F08 != 0 ) {
                    func_8006DDBC( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2], 1 );
                    D_800D2F08 = 1;
                } else {
                    D_800D2C58->unk_2 = func_8007F378( win, D_800D2C58->unk_2 - 1, -1 );
                    func_8006DE08( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                    func_8006DEA4( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                }
                win = &D_8012F550[7];
                win->unk_1C = 0xC0000000;
                win->unk_18( 1, win );
                break;
            }
        }
        if ( pad & 0x40000 ) {
            D_800D2C64->unk_0 = 0;
        }
        if ( D_800D2C64->unk_0 >= 0 ) {
            if ( pad & 0x10 ) {
                func_8005715C( D_8001B000[D_8012F390[D_800D2C6C->unk_2].unk_15],
                               D_800D2C58->unk_0 != D_800D2C6C->unk_2 || D_800D2C64->unk_0 == 0,
                               24, 190, 272, 32, 8 );
            } else if ( D_800D2C6C->unk_2 == 6 && ctx->unk_25E8->unk_1C[id].unk_FB ) {
                func_8005715C( D_8001D5F4, 1, 24, 190, 272, 32, 8 );
            } else {
                func_80057208();
            }
        }
        // fall through
    case 4:
        D_800D2F28 = 0;
        handled = 0;
        for ( i = 0; i < D_800D2660; i++ ) {
            j = D_8012FA18[i];
            win = D_8012F978[j];
            if ( !( win->unk_1C & 0x40000000 ) ) {
                continue;
            }
            ret = win->unk_18( 3, win );
            if ( ret & 0x30000 ) {
                win->unk_1C &= ~0x40000000;
                if ( ret & 0x20000 ) {
                    win->unk_18( 2, win );
                }
                if ( D_800D2F60 > 0 ) {
                    D_800D2F60--;
                    other = D_801044F8[D_800D2F60];
                    other->unk_1C = 0xC0000000;
                    other->unk_1C |= ret & 0x1000;
                }
            }
            if ( ret & 0x100000 ) {
                other = win;
                for ( ;; ) {
                    other->unk_1C &= ~0x40000000;
                    other->unk_18( 2, other );
                    if ( --D_800D2F60 < 0 ) {
                        break;
                    }
                    other = D_801044F8[D_800D2F60];
                }
                D_800D2F60 = 0;
            }
            if ( ret & 0x200000 ) {
                func_80057208();
                D_800D2C50 &= ~0x8000000;
                for ( i = 0; i < D_800D2660; i++ ) {
                    j = D_8012FA18[i];
                    other = D_8012F978[j];
                    if ( other->unk_1C & 0x80000000 ) {
                        other->unk_1C &= 0x3FFFFFFF;
                        other->unk_18( 2, other );
                    }
                }
                D_800D2F60 = 0;
            }
            if ( ret & 0x40000 ) {
                if ( D_800D2F60 + 1 < D_800D2660 ) {
                    other = &D_8012F550[ret & 0xFF];
                    depth = D_800D2F60++;
                    win->unk_1C &= ~0x40000000;
                    D_801044F8[depth] = win;
                    other->unk_28 = win->unk_28;
                    other->unk_1C = ( ret & 0x9F00 ) | 0xC0000000;
                    other->unk_18( 1, other );
                }
            }
            if ( ret & 0x80000 ) {
                switch ( win->unk_28 ) {
                case 0:
                case 10:
                    break;
                case 60:
                    switch ( D_800D2F08 ) {
                    case 0:
                        func_8007EA84( win, D_800D2C58->unk_2, 1 );
                        break;
                    case 1:
                        func_8007EA84( win, D_800D2C58->unk_2, 0 );
                        D_800D2F08 = 2;
                        break;
                    case 2:
                        func_8007EA84( win, D_800D2C58->unk_2, 2 );
                        D_800D2F08 = 0;
                        break;
                    }
                    break;
                case 1:
                    if ( D_800D2F08 == 1 ) {
                        D_800D2F08 = 2;
                    } else {
                        D_800D2F08 = 0;
                    }
                    break;
                case 3:
                    if ( D_800D2F08 == 1 ) {
                        D_800D2F08 = 2;
                    } else {
                        D_800D2F08 = 0;
                    }
                    break;
                }
                if ( func_8007F378( win, D_800D2C58->unk_2 + 1, 1 ) == -1 && D_800D2F08 == 0 ) {
                    func_8007EFB0( win, D_800D2C58->unk_2 );
                    func_800906C8( win, 7 );
                } else {
                    func_80090624( 2, 1 );
                    win = &D_8012F550[0];
                    win->unk_1C = 0x80000000;
                    win->unk_18( 1, win );
                    win = &D_8012F550[8];
                    win->unk_1C = 0x80000000;
                    win->unk_18( 1, win );
                    D_800D2AEC = 1;
                    D_800D2AE8 = 1;
                    D_800D2C6C->unk_0 = 3;
                    D_800D2C6C->unk_4 = 0;
                    if ( D_800D2F08 == 0 ) {
                        func_8007EFB0( win, D_800D2C58->unk_2 );
                        D_800D2C58->unk_2 = func_8007F378( win, D_800D2C58->unk_2 + 1, 1 );
                        func_8006DE08( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                        func_8006DEA4( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2] );
                    } else {
                        func_8006DDBC( win, 4, D_80134BD8.unk_0[D_800D2C58->unk_2], 0 );
                    }
                    win = &D_8012F550[7];
                    win->unk_1C = 0xC0000000;
                    win->unk_18( 1, win );
                }
            }
            handled++;
            break;
        }
        if ( handled == 0 ) {
            func_80090624( 2, 1 );
            D_800D2C6C->unk_0 = 3;
            D_800D2C6C->unk_4 = 0;
            win = &D_8012F550[7];
            win->unk_1C = 0xC0000000;
            win->unk_18( 1, win );
        }
        break;
    }
}

/*
================
func_80092928

Window handler 1 (open)
================
*/
void func_80092928( unkWindow_t *win )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    win->unk_20 = 0;
    if ( win->unk_1C & 0x100 ) {
        win->unk_20 = 800;
        win->unk_22 = 0;
        win->unk_24[0] = D_800D2C58->unk_2;
    }
    if ( win->unk_1C & 0x200 ) {
        win->unk_20 = 802;
        win->unk_22 = 0;
        win->unk_24[1] = 0;
    }
    if ( !( win->unk_1C & 0x800 ) ) {
        D_800D2AF4 = D_800D2AF0 = func_8006E36C();
    } else {
        D_800D2AF4 = 4;
        D_800D2AF0 = ctx->unk_50;
    }
    func_8007E160( D_800D2AF8, D_800D2B00, ctx );
    func_80057DEC( win, D_800D2AF0_panels, 0 );
}

/*
================
func_80092A10

Window handler 2 (release): releases the window (no panels)
================
*/
void func_80092A10( unkWindow_t *win )
{
    func_80057E68( win, D_800D2AF0_panels, 0 );
}

/*
================
func_80092A38

Window handler 3 (update): modes 800/801 pick a party slot, 802/803 a second one (as 827E4's
func_800934A8, with this window's D_800D2AF0 x D_800D2AF4 grid and func_8007EFE8)
================
*/
s32 func_80092A38( unkWindow_t *win )
{
    UnkCtx_80071C48 *ctx;
    s32 id;
    s32 result;

    D_800D2F28 = 1;
    id = D_80134BD8.unk_0[D_800D2C58->unk_2];
    ctx = D_800D2DB8;
    D_800D2C50 |= 0x02000000;
    result = 0;
    switch ( win->unk_20 ) {
    case 800:
        D_800D2C58->unk_2 = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2AF0, D_800D2AF4, 1, 0 ) ) {
        case 1:
            D_800D2F28 = 0;
            D_800D2C50 &= ~0x02000000;
            switch ( win->unk_28 ) {
            case 3:
                result = 0x40003;
                break;
            case 4:
                result = 0x40004;
                break;
            case 6:
                result = 0x40006;
                break;
            case 7:
                result = 0x40007;
                break;
            default:
                result = 0x80000;
                break;
            }
            if ( result != 0 ) {
                win->unk_20 = 801;
            }
            break;
        case 2:
            D_800D2F28 = 0;
            win->unk_20 = 0;
            D_800D2C50 &= ~0x02000000;
            result = 0x10000;
            break;
        case 3:
            break;
        }
        break;
    case 801:
        win->unk_20 = 800;
        break;
    case 802:
        D_800D2C58->unk_4 = win->unk_24[1];
        switch ( func_80057FF0( win, D_800D2AF0, D_800D2AF4, 1, 1 ) ) {
        case 1:
            D_800D2F28 = 0;
            win->unk_20 = 803;
            D_800D2C50 &= ~0x02000000;
            result = 0x280000;
            switch ( win->unk_28 ) {
            case 10:
                if ( id == 2 && ctx->unk_25E8->unk_1C[2].unk_F9 == 4 && !( win->unk_1C & 0x1000 ) ) {
                    result = 0x41203;
                    func_8007EFE8( win, D_800D2AF8, D_800D2B00, D_800D2C58->unk_2, 1 );
                } else {
                    func_8007EFE8( win, D_800D2AF8, D_800D2B00, D_800D2C58->unk_2, 0 );
                }
                break;
            case 3:
            case 60:
                if ( D_800D2F08 == 1 ) {
                    func_8007EFE8( win, D_800D2AF8, D_800D2B00, D_800D2C58->unk_2, 1 );
                } else {
                    func_8007EFE8( win, D_800D2AF8, D_800D2B00, D_800D2C58->unk_2, 0 );
                }
                break;
            }
            break;
        case 2:
            result = 0x10000;
            D_800D2F28 = 0;
            D_800D2C50 &= ~0x02000000;
            D_800D2C58->unk_4 = -1;
            win->unk_20 = 0;
            if ( win->unk_28 == 10 && ( win->unk_1C & 0x1000 ) ) {
                win->unk_20 = 803;
                result = 0x11000;
            }
            break;
        case 3:
            break;
        }
        break;
    case 803:
        win->unk_20 = 802;
        break;
    }
    return result;
}

// interim: the .sdata literal of func_80092E0C, named while it is still asm (its C will use it
// as a string literal)
char D_800D289C[] = "%1d";

#ifdef NON_MATCHING
// NON_MATCHING: the frame only (30 words, all sp offsets). Needs, to compile: 7EDCC's .sdata in
// the dot form ("%1d"). Retail's frame is 8 bytes larger (0x80): ot is spilled at sp+0x20, and
// sp+0x18..0x1F is never touched. Something allocated before reload's spill slots takes those 8
// bytes (a declared aggregate or an expression temporary); a tested assignment for the cursor
// (count = D_800D2C58->unk_2) gives 57 words. With one g for every group index and one s for
// every slot index (both spilled and reloaded into $a2, as in retail) every instruction but the
// frame offsets matches. No sister handler has a used 8-byte local there (827E4's func_80093834,
// func_8009488C: frame 0x78), so decision B2 does not apply
/*
================
func_80092E0C

Window handler 4 (draw): the groups' names and sizes, the cursor box of modes 800-802 and the
cursor sprites over the units it points at
================
*/
s32 func_80092E0C( unkWindow_t *win, u_long *ot )
{
    UnkCtx_80071C48 *ctx;
    unkPanel_t *panel;
    UnkGroup_80071C48 *group;
    s32 n;
    s32 count;
    s32 g;
    s32 s;
    s32 i;
    s32 j;

    panel = &win->unk_0;
    ctx = D_800D2DB8;
    n = ctx->unk_50;
    if ( panel->unk_0 != 3 ) {
        return;
    }
    func_80057ADC( ot, panel );
    if ( !( win->unk_1C & 0x40000000 ) && D_800D2C58->unk_2 >= 0 ) {
        win->unk_24[0] = D_800D2C58->unk_2;
    }
    for ( i = 0; i < ctx->unk_50; i++ ) {
        g = ctx->unk_54[i];
        group = &ctx->unk_64[g];
        D_800D2554.unk_0 = -8;
        func_80057704( 10, i * 12 + 9, D_800D2558, 0, D_8001A434[group->unk_8] );
        D_800D2554.unk_0 = 8;
        func_80057704( 94, i * 12 + 9, D_800D2558, 0, "%1d", group->unk_A );
    }
    func_80057424( 0x3C0, 0x100 );
    if ( win->unk_20 != 0 ) {
        if ( win->unk_20 == 800 ) {
            if ( win->unk_1C & 0x400 ) {
                func_800574CC( 8, 9, 96, n * 12, 2 );
            } else {
                func_800574CC( 8, win->unk_24[0] * 21 + 9, 96, 12, 2 );
            }
        }
        if ( win->unk_20 == 801 ) {
            func_800574CC( 8, win->unk_24[0] * 12 + 9, 96, 12, 9000 );
        }
        if ( win->unk_20 == 802 ) {
            if ( win->unk_1C & 0x400 ) {
                func_800574CC( 8, 9, 96, n * 12, 2 );
            } else if ( win->unk_1C & 0x800 ) {
                func_800574CC( 8, win->unk_24[1] * 12 + 9, 96, 12, 2 );
            } else {
                func_800574CC( 8, D_800D2AF8[win->unk_24[1]] * 12 + 9, 96, 12, 2 );
            }
        }
    }
    if ( win->unk_20 != 0 ) {
        if ( win->unk_20 == 800 ) {
            if ( win->unk_1C & 0x400 ) {
                for ( i = 0; i < n; i++ ) {
                    g = ctx->unk_54[i];
                    func_8007E088( ot, panel, ctx->unk_64[g].unk_1C[0].unk_1D0, -1 );
                }
            } else {
                g = ctx->unk_54[win->unk_24[0]];
                func_8007E088( ot, panel, ctx->unk_64[g].unk_1C[0].unk_1D0, -1 );
            }
        }
        if ( win->unk_20 == 801 ) {
            func_8007E088( ot, panel, win->unk_24[0], -1 );
        }
        if ( win->unk_20 == 802 ) {
            if ( win->unk_1C & 0x400 ) {
                for ( i = 0; i < n; i++ ) {
                    g = ctx->unk_54[i];
                    count = ctx->unk_64[g].unk_A;
                    for ( j = 0; j < count; j++ ) {
                        s = ctx->unk_64[g].unk_C[j];
                        func_8007E088( ot, panel, ctx->unk_64[g].unk_1C[s].unk_1D0, -1 );
                    }
                }
            } else if ( win->unk_1C & 0x800 ) {
                i = win->unk_24[1];
                g = ctx->unk_54[i];
                count = ctx->unk_64[g].unk_A;
                for ( j = 0; j < count; j++ ) {
                    s = ctx->unk_64[g].unk_C[j];
                    func_8007E088( ot, panel, ctx->unk_64[g].unk_1C[s].unk_1D0, -1 );
                }
            } else {
                g = ctx->unk_54[D_800D2AF8[win->unk_24[1]]];
                s = ctx->unk_64[g].unk_C[D_800D2B00[win->unk_24[1]]];
                func_8007E088( ot, panel, ctx->unk_64[g].unk_1C[s].unk_1D0, -1 );
            }
        }
        func_80057424( 0x380, 0x100 );
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/7EDCC", func_80092E0C);
#endif

/*
================
func_800933A8

Window message dispatcher: runs handler msg of D_800CA458 (no panels, no rects)
================
*/
void func_800933A8( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800CA458[msg]( win, arg2, arg3, D_800D2AF0_panels, D_800CA458_rects, 0, 8 );
}
