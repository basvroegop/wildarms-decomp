// 1EEF4.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define D_800D2E04_AS_FIELDS    /* decision N: see 472B0.h */
#include "common.h"
#include <abs.h>
#include <libapi.h>
#include <rand.h>
#include "main/main.h"

// BUG: this unit was compiled against the loose field D_800D2E0A (the field unk_6 of the menu
// record D_800D2E04), not the record (decision N in AGENTS.md): func_80036AFC reads it as a
// scalar of its own (with the struct member: 164 words off and 8 bytes longer)
extern s16              D_800D2E0A;     // RULE-EXCEPTION: R2, decision N (see above)

u8  D_800D25EC = 0;
u8  D_800D25F0[4][2] = { { 1, 1 }, { 2, 2 }, { 4, 4 }, { 8, 8 } };
s16 D_800D25F8 = 0;
s16 D_800D25FA = 0;
s16 D_800D25FC = 0;

u8  D_800D2CAC[2];                  /* .sbss commons: this unit reaches them through $gp */
s32 D_800D2D08;
s16 D_800D2D0C;
s16 D_800D2D16;
u8  D_800D2D44;
s32 D_800D2FA0;
s32 D_800D3038;
unk800D2D38_t *D_800D2D38;
s16 D_800D2D4E;
s32 D_800D2F3C;
s16 D_800D2E68;                     /* .sbss common: this unit reaches it through $gp */
s16 D_800D2D4C;                     /* .sbss commons: this unit reaches them through $gp */
s32 D_800D2CE0;
s16 D_800D2D8C;
s16 D_800D2DC0;
s32 D_800D302C;
s32 D_800D3030;
s16 D_800D2FC0;                     /* .sbss common: this unit reaches it through $gp */

/*
================
func_8002FB14

Runs the map's exec (D_8012D108.unk_4C) with n: 0 resets (func_8002FAA8), n < 0 turns the
records with id -n off, n > 0 runs it and sets up again the animations it flagged
================
*/
void func_8002FB14( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    if ( D_8012D108.unk_4C != NULL ) {
        if ( n == 0 ) {
            func_8002FAA8();
        } else if ( n < 0 ) {
            for ( i = 0, rec = D_800D2D38; i < 32; i++, rec++ ) {
                if ( rec->unk_4 == ABS( n ) ) {
                    rec->unk_4 = -rec->unk_4;
                }
            }
        } else {
            Exec( D_8012D108.unk_4C, n, NULL );
            for ( rec = D_800D2D38, i = 0; i < 32; i++, rec++ ) {
                if ( rec->unk_0 != NULL && ( rec->unk_0->unk_16 & 0x1000 ) ) {
                    rec->unk_0->unk_16 &= ~0x1000;
                    func_8002B6B4( rec->unk_0, rec->unk_0->unk_10, rec->unk_0->unk_14,
                                   rec->unk_0->unk_16 & 1, rec->unk_0->unk_16, 0 );
                }
            }
        }
    }
}

/*
================
func_8002FC1C

Does what a map program asked for in the lead block's unk_60 (flags), then clears it: each of the
top 8 bits picks a setting, and the low 24 bits are its value (a sound id, or the system flags
to toggle)
================
*/
void func_8002FC1C( s32 flags )
{
    if ( flags & 0x1000000 ) {
        func_800641E0( flags & 0xFFFFFF );
    }
    if ( flags & 0x2000000 ) {
        func_80033134( &D_80133DD8, 0, 0, -1 );
    }
    if ( flags & 0x4000000 ) {
        D_800D2C50 ^= flags & 0xFFFFFF;
    }
    if ( flags & 0x8000000 ) {
        D_800D2C94 = 0;
    }
    if ( flags & 0x10000000 ) {
        D_800D2604 = flags & 0xFFFFFF;
        D_800D2608 = 0;
    }
    if ( flags & 0x40000000 ) {
        D_800D2614 = flags & 0xFFFFFF;
    }
    if ( flags & 0x20000000 ) {
        D_800D260C = flags & 0xFFFFFF;
        D_800D2610 = 0;
    }
    if ( flags & 0x80000000 ) {
        D_800D2618 = flags & 0xFFFFFF;
    }
    D_80011420.unk_60 = 0;
}

/*
================
func_8002FD50

Runs the map's exec (D_8012D108.unk_4C) with argc 0 and main()'s OTs as argv, on the
scratchpad stack, for each D_800D2D38 record in use, after filling in the lead block (the system
flags, buf, the actors, the rectangle the view is in, func_8002652C's result); then the setup
the program asked for (func_8002FC1C) and the record's animation. Not while D_800D2C50 has
0x40000100
================
*/
void func_8002FD50( u_long **ot, s32 buf )
{
    unk800D2D38_t   *rec;
    s32             i;

    if ( !( D_800D2C50 & 0x40000100 ) ) {
        D_800D2F04 = SetSp( 0x1F8003C0 );
        D_80011420.unk_10 = D_800D2C50;
        D_80011420.unk_14 = buf;
        D_80011420.unk_28 = D_800D2D1C;
        D_80011420.unk_30 = D_800D2FC0;
        D_80011420.unk_68 = func_8002652C();
        func_80021644( D_80133DD8.unk_410->unk_24->unk_4 );
        if ( D_8012D108.unk_4C != NULL ) {
            for ( rec = D_800D2D38, i = 0; i < 32; i++, rec++ ) {
                if ( rec->unk_4 == 0 ) {
                    continue;
                }
                D_80011420.unk_24 = rec;
                Exec( D_8012D108.unk_4C, 0, (char **)ot );
                if ( D_80011420.unk_60 != 0 ) {
                    func_8002FC1C( D_80011420.unk_60 );
                }
                if ( rec->unk_0 == NULL ) {
                    continue;
                }
                if ( rec->unk_0->unk_16 & 0x1000 ) {
                    rec->unk_0->unk_16 &= ~0x1000;
                    func_8002B6B4( rec->unk_0, rec->unk_0->unk_10, rec->unk_0->unk_14,
                                   rec->unk_0->unk_16 & 1, rec->unk_0->unk_16, 0 );
                }
                if ( D_800D2C50 & 0x20000004 ) {
                    rec->unk_0->unk_18++;
                }
                func_8002C0F8( rec->unk_0, 0, -1, NULL );
            }
        }
        SetSp( D_800D2F04 );
    }
}

/*
================
func_8002FF34
================
*/
s32 func_8002FF34( void )
{
    if ( D_800D2C4E & 0x22 ) {
        return func_80026520() & 0x20;
    }
    return 0;
}

/*
================
func_8002FF70

Puts the party leader on layer and the player on that layer pair's record
================
*/
void func_8002FF70( s16 layer )
{
    D_80133DD8.unk_408->unk_0.unk_26 = layer;
    D_80133DD8.unk_410->unk_24 = &D_80120280[layer / 2];
}

/*
================
func_8002FFBC
================
*/
s32 func_8002FFBC( s32 dir )
{
    return ( dir + D_80133DD8.unk_410->unk_24->unk_4->unk_0 ) % 24;
}

/*
================
func_8003000C
================
*/
void func_8003000C( void )
{
    D_800D2F58 = 0;
    D_800D2F5C = D_80134268.unk_4 * 3600 + D_80134268.unk_5 * 60;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80030058);
#ifdef NON_MATCHING
// NON_MATCHING (draft, 268 of 300 words differ): unkGame_t.unk_4 (s16) and D_800D3038 (defined
// here) are in, and so is u8 D_800D2CAC[2] (a .sbss common: [0] through $gp, [1] by symbol, as
// aspsx does for an offset into a common). Open: retail keeps four of the
// section pointers (levels, equip, arms, money) and its strength-reduced loop values on the
// stack (frame 0x90, here 0x80), and does not take D_80133DD8.unk_410's address as a base for
// the unk_0 store
/*
================
func_80030058

Starts a new game from resource -15: a table of eleven offsets from its start to the sections
that fill the game state (the entry lists, the money, the characters' levels, flags, equipment
and ARM bytes)
================
*/
void func_80030058( void )
{
    s32             *res;
    u8              *levels;
    u8              *have;
    u8              *equip;
    u8              *list0;
    u8              *list1;
    u8              *list2;
    u8              *arms;
    s32             *money;
    u8              *bytes;
    u8              *flags;
    u16             *entry;
    unkGame_t       *game;
    unkCharacter_t  *ch;
    s32             i;
    s32             j;
    s32             n;

    res = func_80025208( -15 );
    n = 0;
    levels = (u8 *)res + res[0];
    have = (u8 *)res + res[1];
    equip = (u8 *)res + res[2];
    list0 = (u8 *)res + res[3];
    list1 = (u8 *)res + res[4];
    list2 = (u8 *)res + res[5];
    arms = (u8 *)res + res[6];
    money = (s32 *)( (u8 *)res + res[7] );
    bytes = (u8 *)res + res[8];
    flags = (u8 *)res + res[9];
    entry = (u16 *)( (u8 *)res + res[10] );
    D_800D2CAC[0] = bytes[0];
    D_800D2CAC[1] = bytes[1];
    func_80080B90();
    D_800D2D34 = *entry;
    func_8003000C();
    D_80133DD8.unk_410 = &D_80132308;
    D_80133DD8.unk_40C = &D_8012F9F8;
    D_80133DD8.unk_0 = 0;
    D_80133DD8.unk_4 = 0;
    game = &D_80133DD8;
    D_80133DD8.unk_408 = &game->unk_E4[D_80133DD8.unk_8.unk_0[0]];

    for ( i = 0; i < 256; i++ ) {
        game->unk_174[n] = i;
        game->unk_274[n] = have[i];
        if ( have[i] ) {
            n++;
        }
    }
    for ( ; n < 256; n++ ) {
        game->unk_174[n] = 0;
        game->unk_274[n] = 0;
    }
    for ( i = 0; i < 8; i++ ) {
        game->unk_374[i].unk_0 = list0[i];
        game->unk_374[i].unk_1[0] = 0;
        game->unk_374[i].unk_1[1] = 0;
        game->unk_374[i].unk_1[2] = 0;
        game->unk_374[i].unk_4 = D_80015F2C[game->unk_374[i].unk_0].unk_1;
    }
    for ( i = 0; i < 16; i++ ) {
        game->unk_3A4[i].unk_0 = list1[i];
        game->unk_3A4[i].unk_1 = D_80016460[list1[i] & 0xF].unk_1;
    }
    for ( i = 0; i < 64; i++ ) {
        game->unk_3C4[i] = list2[i];
    }
    for ( i = 0; i < 3; i++ ) {
        game->unk_440[i].unk_0 = 0;
        game->unk_440[i].unk_1 = 0;
    }
    game->unk_404 = *money;
    for ( i = 0; i < 3; i++ ) {
        game->unk_434[i] = D_80011A94[i].unk_0;
        game->unk_E4[i].unk_0.unk_4 = D_80011A94[i].unk_2;
        game->unk_E4[i].unk_0.unk_8 = D_80011A94[i].unk_4;
        game->unk_E4[i].unk_0.unk_20 = D_80011A94[i].unk_6;
        game->unk_43A[i] = 0;
        ch = &game->unk_14[i];
        ch->unk_4 = ch->unk_6 = ch->unk_8 = ch->unk_A = ch->unk_C = ch->unk_E = ch->unk_10 =
            ch->unk_12 = ch->unk_20 = 0;
        ch->unk_1C = 2;
        ch->unk_1 = flags[i];
        ch->unk_2 = levels[i] - 1;
        for ( j = 0; j < levels[i]; j++ ) {
            func_800465D8( i, j );
        }
        for ( j = 0; j < 5; j++ ) {
            ch->unk_24[j] = -1;
            if ( equip[i * 5 + j] != 0xFF ) {
                func_80046EE0( ch, j, func_80046058( equip[i * 5 + j] ) );
            }
        }
        ch->unk_2E = 0;
        for ( j = 0; j < 4; j++ ) {
            ch->unk_2F[j] = arms[i * 4 + j];
        }
        ch->unk_0 = 0;
    }
    D_800D2F0C = 0;
    D_800D3038 = -1;
}
#endif

/*
================
func_8003050C
================
*/
s32 func_8003050C( s32 id )
{
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < D_800D2E68; i++ ) {
        if ( D_80133DD8.unk_8.unk_0[i] == id ) {
            n = i + 1;
            break;
        }
    }
    return n;
}

/*
================
func_80030568

Makes character id the party leader. When id is in the party it moves to the front and the
leader's place and animation pass to it; otherwise the party is formed again from id and the
characters with a D_80133DD8.unk_43A entry, and the leader starts where id's record stands
================
*/
void func_80030568( s32 id )
{
    s32 list[3];
    s32 layer;
    s32 a24;
    s32 a28;
    s32 a2C;
    s32 a2A;
    s32 i;

    if ( id == D_800D3038 ) {
        return;
    }
    if ( func_8003050C( id ) ) {
        D_800D3038 = id;
        func_80024024();
        if ( D_800D2E68 >= 2 ) {
            D_80133DD8.unk_43A[D_80133DD8.unk_8.unk_0[0]] = 1;
        }
        for ( i = 0; i < D_800D2E68; i++ ) {
            if ( D_80133DD8.unk_8.unk_0[i] == D_800D3038 ) {
                break;
            }
        }
        for ( ; i > 0; i-- ) {
            D_80133DD8.unk_8.unk_0[i] = D_80133DD8.unk_8.unk_0[i - 1];
        }
        D_80133DD8.unk_8.unk_0[i] = D_800D3038;
        if ( D_800D2E68 >= 2 ) {
            D_80133DD8.unk_43A[D_80133DD8.unk_8.unk_0[0]] = 2;
        }
        layer = D_80133DD8.unk_408->unk_0.unk_26;
        a24 = D_80133DD8.unk_408->unk_0.unk_24;
        a28 = D_80133DD8.unk_408->unk_28;
        a2C = D_80133DD8.unk_408->unk_2C;
        a2A = D_80133DD8.unk_408->unk_2A;
        D_80133DD8.unk_408 = &D_80133DD8.unk_E4[D_80133DD8.unk_8.unk_0[0]];
        func_8002FF70( layer );
        D_80133DD8.unk_408->unk_0.unk_24 = a24;
        D_80133DD8.unk_408->unk_28 = a28;
        D_80133DD8.unk_408->unk_2C = a2C;
        D_80133DD8.unk_408->unk_2A = a2A;
        func_8002B6B4( &D_80133DD8.unk_410->unk_28, 0x68, 0, 0, 8, 0 );
        return;
    }
    i = 0;
    if ( D_80133DD8.unk_43A[id] != 0 ) {
        D_800D2E68 = 1;
        list[0] = id;
        for ( i = 0; i < 3; i++ ) {
            if ( i != id && D_80133DD8.unk_43A[i] != 0 ) {
                list[D_800D2E68++] = i;
                D_80133DD8.unk_43A[i] = 1;
            }
        }
        for ( i = 0; i < D_800D2E68; i++ ) {
            D_80133DD8.unk_8.unk_0[i] = list[i];
        }
        D_80133DD8.unk_43A[id] = 2;
    } else {
        i = 1;
        D_80133DD8.unk_8.unk_0[0] = id;
        D_800D2E68 = 1;
    }
    for ( ; i < 3; i++ ) {
        D_80133DD8.unk_8.unk_0[i] = -1;
    }
    func_8003296C( &D_80133DD8 );
    D_80133DD8.unk_410->unk_4 = D_80133DD8.unk_410->unk_8 = 0;
    D_80133DD8.unk_470 = D_80133DD8.unk_E4[id].unk_0.unk_4;
    D_80133DD8.unk_474 = D_80133DD8.unk_E4[id].unk_0.unk_8;
    D_800D2F0C = 1;
    D_800D2C38 = -1;
    D_80133DD8.unk_478 = (s16)( D_80133DD8.unk_E4[id].unk_0.unk_20 / 3 );
    if ( D_80133DD8.unk_6 != D_80133DD8.unk_434[id] ) {
        D_80133DD8.unk_6 = D_80133DD8.unk_434[id];
        D_800D2DD0 = 3;
    } else {
        D_800D2DD0 = 1;
    }
    D_8010E150 = -1;
}

/*
================
func_80030964
================
*/
void func_80030964( s32 ch, s32 tool )
{
    unkCharacter_t *c;

    c = &D_80133DD8.unk_14[ch];
    if ( c->unk_0 != tool ) {
        c->unk_0 = tool;
    }
}

/*
================
func_800309A0
================
*/
void func_800309A0( s32 n )
{
    s32 i;

    if ( n >= 0 ) {
        D_80133DD8.unk_6 = n;
        for ( i = 0; i < D_800D2E68; i++ ) {
            D_80133DD8.unk_434[D_80133DD8.unk_8.unk_0[i]] = n;
        }
    } else {
        D_800D2D0C = ABS( n ) - 1;
    }
}

/*
================
func_80030A14

Sets up the field state: mode 0 for a new party (from the map's header when D_800D2DE0 is set),
then the characters' places; otherwise the player record, the leader's trail and the animations
================
*/
void func_80030A14( s32 mode )
{
    unkGame_t       *game;
    unk801341E8_t   *pl;
    unk80133EBC_t   *rec;
    s32             i;

    D_800D2D4E = D_800D2FB4 ? 0x100 : 0x200;
    D_800D2D16 = D_800D2FB4 ? 0x200 : 0x400;
    D_800D25EC = 0;
    game = &D_80133DD8;
    if ( mode == 0 ) {
        if ( D_800D2DE0 != 0 ) {
            D_800D2E68 = 0;
            for ( i = 0; i < 3; i++ ) {
                D_80133DD8.unk_8.unk_0[i] = D_8012D108.unk_28->unk_3[i];
                if ( D_80133DD8.unk_8.unk_0[i] >= 0 ) {
                    D_800D2E68++;
                }
            }
            if ( D_800D2E68 >= 2 ) {
                for ( i = 0; i < D_800D2E68; i++ ) {
                    D_80133DD8.unk_43A[D_80133DD8.unk_8.unk_0[i]] = i + 1;
                }
            }
            for ( i = 0; i < 3; i++ ) {
                D_80133DD8.unk_14[i].unk_1C = rand() % 3 + 1;
            }
        }
        for ( i = 0; i < 3; i++ ) {
            rec = &game->unk_E4[i];
            rec->unk_0.unk_0 = 0x807;
            if ( func_8003050C( i ) ) {
                rec->unk_0.unk_4 = game->unk_470;
                rec->unk_0.unk_8 = game->unk_474;
                rec->unk_0.unk_C = 0;
                rec->unk_0.unk_20 = game->unk_478 * 3;
            }
            rec->unk_0.unk_22 = -1;
            rec->unk_0.unk_1A = -4;
            rec->unk_0.unk_18 = 0;
            rec->unk_0.unk_1C = 16;
            rec->unk_0.unk_1E = 16;
            rec->unk_0.unk_14 = 0;
            rec->unk_0.unk_10 = 0;
            rec->unk_2C = 0;
            rec->unk_2A = 0;
            rec->unk_28 = 0;
            rec->unk_0.unk_26 = 0;
            rec->unk_0.unk_24 = D_800D2D4E;
        }
    } else {
        D_800D2E68 = 0;
        for ( i = 0; i < 3; i++ ) {
            if ( D_80133DD8.unk_8.unk_0[i] >= 0 ) {
                D_800D2E68++;
            }
        }
        pl = &D_80132308;
        game->unk_410 = pl;
        game->unk_40C = &D_8012F9F8;
        game->unk_408 = &game->unk_E4[game->unk_8.unk_0[0]];
        D_8012F9F8.unk_0 = NULL;
        D_8012F9F8.unk_4 = NULL;
        D_8012F9F8.unk_18 = 0;
        D_8012F9F8.unk_1A = 0x1000;
        D_8012F9F8.unk_1C = 0x1000;
        if ( D_800D2FB4 ) {
            game->unk_408->unk_0.unk_0 |= 0x40;
            D_8012F9F8.unk_C.unk_8 = D_8012F9F8.unk_C.unk_4 = 0xC00;
        } else {
            D_8012F9F8.unk_C.unk_8 = D_8012F9F8.unk_C.unk_4 = 0x1000;
        }
        pl->unk_0 = pl->unk_2 = game->unk_408->unk_0.unk_20;
        pl->unk_24 = D_80120280;
        pl->unk_58.unk_0 = pl->unk_58.unk_2 = pl->unk_58.unk_4 = pl->unk_60.unk_0
            = pl->unk_60.unk_2 = pl->unk_74.unk_0 = pl->unk_7C.half.unk_0
            = pl->unk_7C.half.unk_2 = pl->unk_E0 = pl->unk_E8
            = pl->unk_14A.unk_0 = 0;
        pl->unk_80[0].unk_2 = -1;
        pl->unk_14 = pl->unk_18 = pl->unk_1C = pl->unk_20
            = pl->unk_10 = pl->unk_12 = pl->unk_F0 = pl->unk_F2
            = pl->unk_F4 = pl->unk_F6 = pl->unk_F8
            = pl->unk_148 = 0;
        pl->unk_C = game->unk_408->unk_0.unk_4 >> 4;
        pl->unk_E = game->unk_408->unk_0.unk_8 >> 4;
        for ( i = 0; i < 16; i++ ) {
            D_8012DA28[i] = game->unk_408->unk_0.unk_4;
            D_8012DA68[i] = game->unk_408->unk_0.unk_8;
        }
        for ( i = 23; i >= 0; i-- ) {
            D_8012CCD8[i] = 0;
        }
        D_800D3038 = -1;
        func_80030568( game->unk_8.unk_0[0] );
        func_8002B6B4( &pl->unk_28, 0x68, 0, 0, 8, 0 );
        pl->unk_28.unk_1E = pl->unk_28.unk_1F = pl->unk_28.unk_20 = 0x80;
        func_8002B6B4( &D_800E1110, 0x25A, 0, 0, 0x10A, 0 );
        D_800E1110.unk_1E = D_800E1110.unk_1F = D_800E1110.unk_20 = 0x80;
        func_8002B6B4( &D_800E05C0, 0x25A, 0, 0, 0x10A, 0 );
        D_800E05C0.unk_1E = D_800E05C0.unk_1F = D_800E05C0.unk_20 = 0x80;
        D_800D302C = -1;
        D_800D3030 = -1;
    }
    D_800D2D8C = 0;
    D_800D2D4C = 0;
    D_800D2D44 = 0;
}

/*
================
func_80030ED8
================
*/
s32 func_80030ED8( void )
{
    return ( D_80133DD8.unk_408->unk_0.unk_0 & 0x81 ) == 1
           && D_80133DD8.unk_410->unk_7C.half.unk_0 == 0;
}

/*
================
func_80030F18
================
*/
void func_80030F18( void )
{
    s32 i;

    for ( i = 23; i >= 0; i-- ) {
        D_8012CCD8[i] = 0;
    }
}

/*
================
func_80030F3C
================
*/
void func_80030F3C( s32 skip, s32 n )
{
    s32 i;

    for ( i = 0; i < 24; i++ ) {
        if ( i != skip && D_8012CCD8[i] != 0 ) {
            D_8012CCD8[i] -= n;
            if ( D_8012CCD8[i] < 0 ) {
                D_8012CCD8[i] = 0;
            }
        }
    }
}

/*
================
func_80030F84
================
*/
s32 func_80030F84( s32 skip )
{
    s32 bits;
    s32 i;

    bits = 0;
    if ( !( D_800D2FB4 & 1 ) ) {
        for ( i = 0; i < 24; i++ ) {
            if ( i != skip ) {
                bits |= D_8012CCD8[i] / 2;
            }
        }
    }
    return bits;
}

/*
================
func_80030FE0
================
*/
s32 func_80030FE0( void )
{
    s32 bits;
    s32 i;

    bits = 0;
    for ( i = 0; i < 24; i++ ) {
        bits |= D_8012CCD8[i];
    }
    return bits;
}

/*
================
func_80031010

Steps the party leader's script (D_8012F9F8): each step is two bytes, a direction and its
frames; 0xFD flips the leader's flag 0x4, 0xF0 sets the player's unk_7E, 0xFE loops and 0xFF
ends it. Returns the step's low nibble
================
*/
s32 func_80031010( unkGame_t *game, s32 v )
{
    unk8012F9F8_t   *rec;
    unk80133EBC_t   *pos;
    s32             c;
    u8              step;

    rec = game->unk_40C;
    pos = game->unk_408;
    c = *rec->unk_4;
    if ( rec->unk_8 == 0 || --rec->unk_8 == 0 ) {
        rec->unk_4 += 2;
        while ( *rec->unk_4 == 0xFD ) {
            pos->unk_0.unk_0 ^= 0x4;
            rec->unk_4++;
        }
        if ( *rec->unk_4 == 0xF0 ) {
            game->unk_410->unk_7C.half.unk_2 = rec->unk_4[1];
            rec->unk_4 += 2;
        }
        if ( *rec->unk_4 == 0xFE ) {
            rec->unk_4 = rec->unk_0;
        }
        if ( *rec->unk_4 == 0xFF ) {
            if ( pos->unk_0.unk_22 >= 0 ) {
                pos->unk_0.unk_20 = game->unk_410->unk_0 = pos->unk_0.unk_22;
            }
            pos->unk_0.unk_0 |= 0x4;
        } else {
            rec->unk_8 = rec->unk_4[1];
            step = *rec->unk_4;
            c = step & 0xF;
            pos->unk_0.unk_22 = ( step & 0x80 ) ? ( ( step >> 4 ) & 7 ) * 3 : -1;
        }
    }
    return c;
}

/*
================
func_80031188

Turns the party leader towards the target place D_8011FB08: every 30 frames the D_800C7724
direction of func_8003C320 to it, kept in between; without a place (x or z 0) the leader loses
flags 0x1100 and keeps dir
================
*/
s32 func_80031188( unkGame_t *game, s32 dir )
{
    unk80133EBC_t *pos;

    pos = game->unk_408;
    if ( D_8011FB08.unk_8 == 0 || D_8011FB08.unk_A == 0 ) {
        D_8011FB08.unk_0 = 0;
    }
    if ( D_8011FB08.unk_0 != 0 ) {
        dir = D_8011FB08.unk_4;
    } else if ( D_8011FB08.unk_8 == 0 && D_8011FB08.unk_A == 0 ) {
        pos->unk_0.unk_0 &= ~0x1100;
    } else {
        dir = D_800C7724[func_8003C320( pos->unk_0.unk_4 - D_8011FB08.unk_C,
                                        pos->unk_0.unk_8 - D_8011FB08.unk_E )];
        D_8011FB08.unk_0 = 30;
        D_8011FB08.unk_4 = dir;
    }
    return dir;
}

/*
================
func_8003126C

1 while the player is busy
================
*/
s32 func_8003126C( void )
{
    unk801341E8_t   *pl;
    s32             busy;

    pl = D_80133DD8.unk_410;
    busy = 0;
    if ( pl->unk_58.unk_0 == 1 || pl->unk_74.unk_0 != 0
         || ( D_80133DD8.unk_408->unk_0.unk_0 & 0x80 ) || pl->unk_E0 != 0 || pl->unk_E8 != 0
         || pl->unk_7C.half.unk_0 != 0 || ( pl->unk_60.unk_2 != 0 && pl->unk_60.unk_2 != 3 )
         || pl->unk_F2 != 0 || pl->unk_F4 == 1 || pl->unk_F4 == 3 ) {
        busy = 1;
    }
    return busy;
}


/*
================
func_80031338
================
*/
void func_80031338( void )
{
    s32 used[4] = { 0, 0, 0, 0 };
    s32 i;
    s32 k;

    for ( i = 0; i < 4; i++ ) {
        k = rand() & 3;
        while ( used[k] ) {
            k = ( k + 1 ) & 3;
        }
        used[k] = 1;
        D_800D25F0[i][0] = D_800D25F0[k][1];
    }
}

/*
================
func_800313FC

One step of func_800374A0's chain: the player's input. Pad bit 0x80000 also sets the mouse.
Unless the player is busy, the pad turns the player per D_800D25F0's shuffled directions (the
second column while the leader is in flag 0x100, the message block is up or the leader lacks
character flag 8). Standing on an actor (unk_12) with mode unk_14E 0 or 2 snaps the leader onto
it once; mode 1 steps the view D_800D2D9C towards D_800C75E8's record D_800D2E2C (0x200000 and
0x80000 choose it) and, on its way up or down, mounts or leaves the actor. Then 0x200000 grabs
the lifted actor (unk_60) or lets it go
================
*/
s32 func_800313FC( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t       *pl;
    unk801341E8Lift_t   *lift;
    UnkActor_8003ADE8   *actor;
    s32                 alt;
    s16                 n;
    s32                 prev;
    s32                 moved;
    s32                 hits;
    s32                 z;
    s32                 dir;
    s32                 d;

    pl = game->unk_410;
    lift = &pl->unk_60;
    if ( !( D_800D2C50 & 0x60000004 ) && ( v & 0x80000 ) ) {
        SetMouse( 1, 0x138, 0x18 );
    }
    if ( func_8003126C() ) {
        return v;
    }
    if ( pl->unk_14A.unk_0 != 0 || D_800D2D44 != 0 ) {
        return 0;
    }
    alt = 0;
    if ( ( game->unk_408->unk_0.unk_0 & 0x100 ) || D_8010DFB8.unk_D4 != 0
         || !( D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[0]].unk_1 & 0x8 ) ) {
        alt = 1;
    }
    if ( pl->unk_12 <= 0 || pl->unk_14E != 1 ) {
        if ( v & D_800D25F0[0][alt] ) {
            *p = -1;
            if ( ( v & 0x4 ) && alt ) {
                pl->unk_0 = 21;
            } else if ( ( v & 0x8 ) && alt ) {
                pl->unk_0 = 3;
            } else {
                pl->unk_0 = 0;
            }
        }
        if ( v & D_800D25F0[1][alt] ) {
            *p = -1;
            pl->unk_0 = ( v & 0x4 ) && alt ? 15 : ( v & 0x8 ) && alt ? 9 : 12;
        }
        if ( v & D_800D25F0[2][alt] ) {
            *p = -1;
            pl->unk_0 = ( v & 0x1 ) && alt ? 21 : ( v & 0x2 ) && alt ? 15 : 18;
        }
        if ( v & D_800D25F0[3][alt] ) {
            *p = -1;
            pl->unk_0 = ( v & 0x1 ) && alt ? 3 : ( v & 0x2 ) && alt ? 9 : 6;
        }
    }
    if ( pl->unk_12 != 0 ) {
        if ( pl->unk_14E == 0 || pl->unk_14E == 2 ) {
            if ( D_800D25EC == 0 && !( D_800D2C50 & 0x2 ) ) {
                n = ABS( pl->unk_12 );
                actor = func_8003ADE8( n - 1 );
                game->unk_408->unk_0.unk_20 = actor->unk_3C.unk_22;
                func_8004CF78( actor->unk_3C.unk_4, actor->unk_3C.unk_8, -1 );
                D_800D25EC = 1;
                if ( pl->unk_14E == 2 ) {
                    game->unk_410->unk_0 = game->unk_408->unk_0.unk_20;
                    game->unk_408->unk_0.unk_24 = D_800D2D4E;
                }
                func_8003A998( pl->unk_14E );
            }
        } else if ( pl->unk_14E == 1 ) {
            prev = D_800D2D9C[2];
            moved = 0;
            if ( v & 0x200000 ) {
                if ( D_800D2E2C < game->unk_440[1].unk_1 + 1 ) {
                    D_800D2E2C++;
                    v &= ~0x200000;
                    if ( D_800D2E2C == 1 ) {
                        func_800641E0( 0x40003 );
                    }
                }
            }
            if ( v & 0x80000 ) {
                if ( D_800D2E2C > 0 ) {
                    D_800D2E2C--;
                    v &= ~0x80000;
                    if ( D_800D2E2C == 0 ) {
                        func_800641E0( 0x40004 );
                    }
                }
            }
            if ( D_800D2D9C[0] < D_800C75E8[D_800D2E2C][0] ) {
                moved = 1;
                D_800D2D9C[0] += 8;
            }
            if ( D_800D2D9C[0] > D_800C75E8[D_800D2E2C][0] ) {
                moved = 1;
                D_800D2D9C[0] -= 8;
            }
            if ( D_800D2D9C[1] < D_800C75E8[D_800D2E2C][1] ) {
                moved = 1;
                D_800D2D9C[1] += 1;
            }
            if ( D_800D2D9C[1] > D_800C75E8[D_800D2E2C][1] ) {
                moved = 1;
                D_800D2D9C[1] -= 1;
            }
            if ( D_800D2D9C[2] < D_800C75E8[D_800D2E2C][2] ) {
                moved = 1;
                D_800D2D9C[2] += 0x40;
            }
            if ( D_800D2D9C[2] > D_800C75E8[D_800D2E2C][2] ) {
                moved = 1;
                D_800D2D9C[2] -= 0x40;
            }
            if ( moved ) {
                n = ABS( pl->unk_12 );
                actor = func_8003ADE8( n - 1 );
                game->unk_408->unk_0.unk_C = D_800D2D9C[2] / 2;
                if ( D_800D2D9C[2] != 0 ) {
                    if ( prev == 0 ) {
                        game->unk_408->unk_0.unk_26 = 1;
                        game->unk_408->unk_0.unk_4 = actor->unk_3C.unk_4;
                        game->unk_408->unk_0.unk_8 = actor->unk_3C.unk_8;
                        func_8003B528( n - 1, 2 );
                        game->unk_408->unk_0.unk_20 = pl->unk_0 = actor->unk_3C.unk_22;
                        func_80030F18();
                        func_8004BB0C( 0x81 );
                        func_80026EF0( game->unk_410->unk_24 );
                        func_80026674( &D_8012CD38 );
                        func_80021644( &D_8012CD38 );
                        func_8002DC34( 0xFF, 0xFF, 0xFF, 0, 0, 0, 2, -12 );
                        func_80044F64();
                    } else if ( D_800D2D9C[2] == D_800C75E8[1][2]
                                && game->unk_440[pl->unk_14E].unk_1 != 0 ) {
                        func_80043024( game, 0, 0 );
                        if ( D_800D3048 == 0x3000 ) {
                            D_800D2E2C = 2;
                            D_800D2D9C[2] -= 0x40;
                        }
                    }
                } else {
                    hits = 0;
                    z = game->unk_408->unk_0.unk_8;
                    dir = pl->unk_0;
                    game->unk_408->unk_0.unk_8 = z + 8;
                    for ( d = 0; d < 24; d += 3 ) {
                        pl->unk_0 = d;
                        hits |= func_80043024( game, 0x800, 0 );
                    }
                    game->unk_408->unk_0.unk_8 = z;
                    pl->unk_0 = dir;
                    func_80043024( game, 0, 0 );
                    if ( ( hits & 0xFFF00000 ) || D_800D3048 == 0x1000 || func_800449B0( 0, 0 ) ) {
                        D_800D2E2C = 1;
                        func_800641E0( 0x40003 );
                        D_800D2D9C[2] -= 0x40;
                    } else {
                        game->unk_408->unk_0.unk_26 = 0;
                        func_8003B418( n - 1, 2 );
                        func_8003B5F0( n - 1, game->unk_408->unk_0.unk_4,
                                       game->unk_408->unk_0.unk_8, -1,
                                       game->unk_408->unk_0.unk_26, 0, -1 );
                        actor->unk_3C.unk_20 = actor->unk_3C.unk_22 = pl->unk_0;
                        func_80039E78( actor, 0 );
                        pl->unk_12 = 0;
                        game->unk_440[pl->unk_14E].unk_4 = actor->unk_3C.unk_4;
                        game->unk_440[pl->unk_14E].unk_8 = actor->unk_3C.unk_8;
                        game->unk_440[pl->unk_14E].unk_2 = actor->unk_3C.unk_22;
                        func_8004BB0C( 1 );
                        func_80026EF0( game->unk_410->unk_24 );
                        func_80026674( &D_8012CD38 );
                        func_80021644( &D_8012CD38 );
                        func_8002DC34( 0xFF, 0xFF, 0xFF, 0, 0, 0, 2, -12 );
                    }
                }
                func_80022D28();
                func_80026674( &D_8012CD38 );
                func_80026980( 60 );
            }
        }
    }
    if ( lift->unk_0 != 0 && ( v & 0x200000 ) ) {
        n = ABS( lift->unk_0 );
        actor = func_8003ADE8( n - 1 );
        if ( lift->unk_0 > 0 ) {
            lift->unk_6 = 0;
            lift->unk_2 = 1;
            // always 10 here; retail still reloads unk_6 after clearing it
            lift->unk_4 = lift->unk_6 ? 55 : 10;
            func_8002B6B4( &actor->unk_C, actor->unk_4->unk_6 / 100 + 400,
                           actor->unk_4->unk_6 % 100, 0, actor->unk_C.unk_16, 0 );
            if ( actor->unk_90 & 0x20000 ) {
                func_800500F4( actor->unk_4->unk_A, 0x1E8, actor );
            }
        } else {
            actor->unk_3C.unk_0 |= 0x2000;
            lift->unk_2 = 4;
            lift->unk_4 = 6;
        }
        v &= ~0x200000;
    }
    return v;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80031E64);
#ifdef NON_MATCHING
// NON_MATCHING: control flow. Retail picks the turn with three tests of |d| (== 12, > 12,
// < 12) and keeps two copies of the step down (0 -> 23, else store dir - 1, then that % 24);
// the step up is one store of (s16)( dir + 1 ) % 24. The spellings tried (gotos, ++dir/--dir
// on an s16 local, duplicated arms) leave 76..84 of 117 words different. Open
/*
================
func_80031E64

One step of func_800374A0's chain: turns the party leader one step a frame (every other or
fourth frame while slowed) toward the player's direction, the short way round
================
*/
s32 func_80031E64( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t   *pl;
    unk80133EBC_t   *pos;
    s32             turn;
    s32             d;

    pl = game->unk_410;
    if ( pl->unk_74.unk_0 != 0 || pl->unk_E0 != 0 ) {
        return v;
    }
    pos = game->unk_408;
    turn = 0;
    if ( pl->unk_0 != pos->unk_0.unk_20 ) {
        if ( D_800D2D9C[2] != 0 && pl->unk_12 != 0 ) {
            turn = ( ++D_800D2FA0 & 3 ) == 0;
        } else if ( pl->unk_58.unk_0 == 0 || !( ++D_800D2FA0 & 1 ) ) {
            turn = 1;
        }
    }
    if ( turn ) {
        d = pl->unk_0 - pos->unk_0.unk_20;
        if ( ABS( d ) == 12 || ( ABS( d ) > 12 ? d <= 0 : d > 0 ) ) {
            pos->unk_0.unk_20++;
            pos->unk_0.unk_20 %= 24;
        } else if ( pos->unk_0.unk_20 == 0 ) {
            pos->unk_0.unk_20 = 23;
        } else {
            pos->unk_0.unk_20--;
            pos->unk_0.unk_20 %= 24;
        }
    }
    if ( pos->unk_0.unk_20 != pl->unk_2 ) {
        pos->unk_0.unk_10 = 0;
        pos->unk_0.unk_14 = 0;
        pl->unk_2 = pos->unk_0.unk_20;
    }
    return v;
}
#endif

/*
================
func_8003203C
================
*/
s32 func_8003203C( void )
{
    return D_80133DD8.unk_410->unk_60.unk_2 >= 4;
}

/*
================
func_8003205C
================
*/
void func_8003205C( unkGame_t *game )
{
    if ( !( func_8003ADE8( game->unk_408->unk_28 - 1 )->unk_90 & 0x80000000 ) && D_800D304E == 0 ) {
        game->unk_410->unk_60.unk_0 = game->unk_408->unk_28;
        func_800641C0( 0x2B, D_800D2FD8 );
    }
}

/*
================
func_800320D4
================
*/
void func_800320D4( unkGame_t *game )
{
    unk801341E8_t *pl;
    UnkActor_8003ADE8 *actor;

    pl = game->unk_410;
    if ( pl->unk_60.unk_0 != 0 ) {
        actor = func_8003ADE8( ABS( pl->unk_60.unk_0 ) - 1 );
        pl->unk_60.unk_0 = 0;
        pl->unk_60.unk_2 = 0;
        D_80133DD8.unk_408->unk_28 = 0;
        actor->unk_64 = 0;
        actor->unk_3C.unk_0 &= ~0x8;
    }
}

/*
================
func_8003214C

The actor the player carries (unk_60, its id + 1, set by func_8003205C): 1 grabs it, 2 lifts it
to height 23 while the anim plays out, 4 waits, 5 throws it in the leader's direction until it
lands, 6 drops it. From state 2 on it moves with the player and its shadow D_800E05C0 is placed
under it on screen
================
*/
s32 func_8003214C( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8Lift_t   *lift;
    UnkActor_8003ADE8   *actor;
    unkActorAnim_t      *anim;
    unkActorAnimEntry_t *entry;
    s16                 id;
    s16                 hit;
    s32                 dir;
    s32                 angle;
    s32                 x;
    s32                 z;
    s32                 dx;
    s32                 dz;
    s32                 done;

    lift = &game->unk_410->unk_60;
    if ( D_800D2C50 & 0x60000004 ) {
        return v;
    }
    id = ABS( lift->unk_0 );
    if ( id == 0 ) {
        return v;
    }
    actor = func_8003ADE8( id - 1 );
    switch ( lift->unk_2 ) {
    case 1:
        actor->unk_3C.unk_0 |= 0x8;
        lift->unk_0 = -id;
        lift->unk_8 = ABS( game->unk_408->unk_0.unk_4 - actor->unk_3C.unk_4 );
        lift->unk_C = ABS( game->unk_408->unk_0.unk_8 - actor->unk_3C.unk_8 );
        lift->unk_10 = 0;
        lift->unk_4--;
        if ( lift->unk_4 == 0 ) {
            lift->unk_2 = 2;
        }
        break;
    case 2:
        STEP_DOWN( lift->unk_8, 0, 2 );
        STEP_UP( lift->unk_8, 0, 2 );
        STEP_DOWN( lift->unk_C, 0, 2 );
        STEP_UP( lift->unk_C, 0, 2 );
        STEP_UP( lift->unk_10, 23, 4 );
        if ( !( lift->unk_8 | lift->unk_C ) && lift->unk_10 == 23 ) {
            anim = &game->unk_410->unk_28;
            entry = &anim->unk_0[anim->unk_14];
            if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0 && anim->unk_1C == 1 )
                 || anim->unk_18 >= 0x7000 ) {
                lift->unk_2 = 3;
            }
        }
        break;
    case 4:
        lift->unk_4--;
        if ( lift->unk_4 == 0 ) {
            lift->unk_8 = 8;
            lift->unk_C = 8;
            lift->unk_2 = 5;
            D_800D25F8 = game->unk_408->unk_0.unk_20;
        }
        break;
    case 5:
        // x and z are set again below the switch; these values are never used. Retail keeps
        // both calls and a branch between them (the rounding of / 4096, removed later as dead):
        // without it the /3 constant lives in one block and takes $s0 from lift
        x = rsin( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) / 4096;
        z = rcos( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) / 4096;
        lift->unk_8 += 5;
        lift->unk_C += 5;
        STEP_DOWN( lift->unk_10, 0, lift->unk_4 >> 2 );
        lift->unk_4++;
        if ( lift->unk_10 == 0 ) {
            lift->unk_2 = 6;
        }
        break;
    case 6:
        if ( actor->unk_90 & 0x300000 ) {
            // BUG: x and z are set only below, after the switch
            hit = func_80039FEC( &actor->unk_3C, x - actor->unk_3C.unk_4, z - actor->unk_3C.unk_8,
                                 0 );
            if ( hit != 0 ) {
                D_8010DFB8.unk_0[14].n = func_8003ADE8( hit - 1 )->unk_4->unk_A;
            } else {
                D_8010DFB8.unk_0[14].n = 0;
            }
        }
        func_800320D4( game );
        func_800428E0( &actor->unk_3C, actor, actor->unk_4->unk_B );
        break;
    }
    if ( lift->unk_2 < 2 ) {
        return v;
    }
    if ( lift->unk_2 >= 5 ) {
        dir = D_800D25F8;
    } else {
        dir = game->unk_410->unk_0;
    }
    angle = dir / 3 << 9;
    x = game->unk_408->unk_0.unk_4 + rsin( angle ) * lift->unk_8 / 4096;
    z = game->unk_408->unk_0.unk_8 - rcos( angle ) * lift->unk_C / 4096;
    done = 0;
    if ( func_8003203C() ) {
        dx = x - actor->unk_3C.unk_4;
        dz = z - actor->unk_3C.unk_8;
        if ( !( game->unk_408->unk_0.unk_0 & 0x4 ) ) {
            dx = dz = 0;
        } else {
            func_80044360( &actor->unk_3C, &dx, &dz, 1 );
        }
        if ( dx != x - actor->unk_3C.unk_4 || dz != z - actor->unk_3C.unk_8 ) {
            D_8010DFB8.unk_0[14].n = 0;
            func_800320D4( game );
            func_800428E0( &actor->unk_3C, actor, actor->unk_4->unk_B );
            done = 1;
        } else {
            hit = func_80039FEC( &actor->unk_3C, dx, dz, 1 );
            if ( hit != 0 ) {
                if ( actor->unk_90 & 0x300000 ) {
                    D_8010DFB8.unk_0[14].n = func_8003ADE8( hit - 1 )->unk_4->unk_A;
                }
                func_800320D4( game );
                func_800428E0( &actor->unk_3C, actor, actor->unk_4->unk_B );
                done = 1;
            }
        }
    }
    if ( !done ) {
        actor->unk_3C.unk_4 = x;
        actor->unk_3C.unk_8 = z;
        actor->unk_3C.unk_C = -( lift->unk_10 << 5 );
        actor->unk_3C.unk_26 = game->unk_408->unk_0.unk_26;
        D_800E05C0.unk_26.vx = D_800D2FB4 ? ( ( ( actor->unk_3C.unk_4
                                                  - game->unk_410->unk_24->unk_C ) & 0xFFF )
                                                - D_800D3064 / 2 ) * D_800D2C48
                                            : ( actor->unk_3C.unk_4 - game->unk_410->unk_24->unk_C
                                                - D_800D3064 / 2 ) * D_800D2C48;
        D_800E05C0.unk_26.vy = ( D_800D2FB4
                                 ? ( D_800D2FB4 & 0x80
                                     ? -rsin( 0x400 - ( ( actor->unk_3C.unk_8
                                                          - game->unk_410->unk_24->unk_10 ) & 0xFFF )
                                                      * ( 0x400 / D_800D3058 ) / 16 )
                                           * D_800D3066 / 4096 + D_800D3066 / 2 - 24
                                     : ( ( actor->unk_3C.unk_8 - game->unk_410->unk_24->unk_10 )
                                         & 0xFFF ) - D_800D3066 / 2 )
                                 : actor->unk_3C.unk_8 - game->unk_410->unk_24->unk_10
                                   - D_800D3066 / 2 ) * D_800D2C4C;
    }
    return v;
}

/*
================
func_80032964
================
*/
void func_80032964( void )
{
}

/*
================
func_8003296C
================
*/
void func_8003296C( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_58.unk_0 != 0 ) {
        func_800641E0( 0x2000C );
        pl->unk_58.unk_0 = 0;
        pl->unk_58.unk_2 = 0;
        pl->unk_58.unk_4 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800329B8);
#ifdef NON_MATCHING
// NON_MATCHING (79 of 409 words; same size, calls and CFG): the dash is unk801341E8Dash_t
// (&pl->unk_58 in $s1, as retail). Left: retail computes &D_80117A38 once into $s0 for its store
// before func_80043024 and its load after; cc1 does that only for an object it does not see as
// small data (size > 8 or unknown). Byte-exact with D_80117A38 declared as such (tested: s32[3]
// with [0]), but the object is a lone 4-byte common between 0x1C-byte D_80117A18 and libcd's
// D_80117A3C, so that type would be the banned extern-array form (R6). Deferred
/*
================
func_800329B8

One step of func_800374A0's chain: the player's dash (unk_58). Held 0x10000000 starts it
(with 0x20000000) and builds its speed up to D_800D2D16; let go it slows by 0x20. On ground with
attribute 0x40000 (or the D_800D2FB4 debug walk) the per-direction counters D_8012CCD8 run
instead
================
*/
s32 func_800329B8( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t       *pl;
    unk80133EBC_t       *pos;
    unk801341E8Dash_t   *dash;
    s32                 dir;
    s32                 up;
    s32                 down;
    s32                 max;
    s32                 held;

    pl = game->unk_410;
    pos = game->unk_408;
    dash = &pl->unk_58;
    if ( pl->unk_74.unk_0 != 0 || pl->unk_E0 != 0 || pl->unk_E8 != 0 || pl->unk_60.unk_0 != 0
         || pl->unk_F2 != 0 ) {
        return v;
    }
    if ( ( D_800D2FB4 & 1 ) || ( pl->unk_14A.unk_0 != 0 && pl->unk_14A.unk_2 == 2 ) ) {
        D_80117A34 = 0;
        D_80117A38 = 0;
    } else {
        D_80117A38 = D_80117A34;
        D_80117A34 = func_80043024( game, 0, 0 ) & 0x40000;
        if ( D_80117A34 != D_80117A38 && D_80117A34 != 0 ) {
            func_80030F18();
            func_8003296C( game );
        }
    }
    if ( ( D_800D2FB4 != 0 && pl->unk_12 != 0 ) || D_80117A34 != 0 ) {
        dir = pl->unk_0;
        if ( D_80117A34 != 0 ) {
            up = 8;
            down = 8;
            max = 0x400;
        } else {
            down = 16;
            up = 16;
            max = 0x600;
        }
        if ( pl->unk_12 < 0 || D_80117A34 != 0 ) {
            if ( v & 0x1000000F ) {
                if ( D_8012CCD8[dir] < max && func_80030F84( dir ) == 0 ) {
                    D_8012CCD8[dir] += up;
                }
            } else if ( D_8012CCD8[dir] != 0 ) {
                D_8012CCD8[dir] -= down;
                if ( D_8012CCD8[dir] < 0 ) {
                    D_8012CCD8[dir] = 0;
                }
            }
        } else {
            D_8012CCD8[dir] -= down;
            if ( D_8012CCD8[dir] < 0 ) {
                D_8012CCD8[dir] = 0;
            }
        }
        if ( func_80030FE0() != 0 ) {
            *p = -1;
            if ( D_800D2FB4 & 1 ) {
                if ( D_800D2D9C[2] < D_800C75E8[1][2] ) {
                    if ( !( rand() & 7 ) ) {
                        pl->unk_10 = 2;
                    }
                } else if ( !( rand() & 3 ) ) {
                    pl->unk_10 = 4;
                }
            }
        }
        func_80030F3C( dir, down );
        return v;
    }
    held = v & 0x10000000;
    if ( dash->unk_0 < 2 && held ) {
        if ( dash->unk_0 == 0 ) {
            if ( dash->unk_2 == 0 && ( v & 0x20000000 ) ) {
                dash->unk_2 = 1;
            }
            if ( dash->unk_2 != 0 ) {
                pos->unk_0.unk_24 = 0;
                dash->unk_0 = 1;
                dash->unk_4 = D_800D2D16 / 2;
            } else {
                pos->unk_0.unk_24 = D_800D2D4E;
            }
        } else {
            dash->unk_6 = pl->unk_0;
            if ( dash->unk_4 < D_800D2D16 ) {
                dash->unk_4 += 16;
                if ( !( rand() & 7 ) ) {
                    pl->unk_10 = 1;
                }
            } else {
                dash->unk_2 = 3;
            }
            if ( dash->unk_2 >= 2 ) {
                *p = -1;
            }
        }
    } else {
        if ( dash->unk_0 != 0 ) {
            dash->unk_4 -= 32;
            if ( dash->unk_4 <= 0 ) {
                dash->unk_4 = 0;
                dash->unk_0 = 0;
                if ( held ) {
                    dash->unk_2 = 2;
                } else {
                    dash->unk_2 = 0;
                }
            } else {
                dash->unk_0 = 2;
                if ( !( rand() & 7 ) ) {
                    pl->unk_10 = 1;
                }
            }
            if ( dash->unk_2 >= 2 ) {
                v |= 0x10000000;
                *p = -1;
            } else if ( dash->unk_4 > D_800D2D16 / 2 ) {
                dash->unk_4 = D_800D2D16 / 2;
            }
        }
        if ( !( pos->unk_0.unk_0 & 0x100 ) && pos->unk_0.unk_24 < D_800D2D4E ) {
            if ( dash->unk_0 != 0 ) {
                pos->unk_0.unk_24 += 8;
            } else {
                pos->unk_0.unk_24 = D_800D2D4E;
            }
        }
    }
    if ( !( pos->unk_0.unk_0 & 0x100 )
         && ( ( pl->unk_18 & 0x80000 ) || ( pos->unk_2C & 0x40000000 ) ) ) {
        func_8003296C( game );
        if ( pos->unk_0.unk_24 < 0x100 ) {
            pos->unk_0.unk_24 += 8;
        } else {
            pos->unk_0.unk_24 = 0x100;
        }
    }
    if ( dash->unk_0 != 0 ) {
        if ( !( rand() & 0xF ) ) {
            pl->unk_10 = 1;
        }
        if ( pl->unk_14A.unk_0 == 0 && *p != 0 && dash->unk_4 >= D_800D2D16 / 2
             && VSYNC_EVERY( 7 ) ) {
            if ( ( ( pl->unk_18 >> 4 ) & 0x3F ) == 1 ) {
                if ( D_800D2614 != 0 ) {
                    func_800641C0( D_800D2614, D_800D2FD8 );
                }
            } else {
                func_800641C0( D_800D2604 ? D_800D2604 : 0x16, D_800D2FD8 );
            }
        }
    }
    return v;
}
#endif

/*
================
func_8003301C

Takes amount from unk_4 of every party member (not below 1) and holds the player for time
frames, with a flash
================
*/
void func_8003301C( unkGame_t *game, s32 amount, s32 time )
{
    unk801341E8_t   *pl;
    s32             i;

    pl = game->unk_410;
    func_800641C0( D_800D2618, D_800D2FD8 );
    pl->unk_148 = time;
    func_8002DC34( 0x60, 0, 0, 0, 0, 0, 1, -16 );
    for ( i = 0; i < D_800D2E68; i++ ) {
        if ( ( game->unk_14[game->unk_8.unk_0[i]].unk_4 -= amount ) <= 0 ) {
            game->unk_14[game->unk_8.unk_0[i]].unk_4 = 1;
        }
    }
}

/*
================
func_80033134

Knocks the player back (n > 0) or down (n < 0, also func_8003301C): turns the player to face
away from the party leader's direction and starts the knock (unk_74), with an optional screen shake
================
*/
void func_80033134( unkGame_t *game, s32 shakeX, s32 shakeY, s32 n )
{
    unk801341E8_t       *pl;
    unk801341E8Knock_t  *knock;

    pl = game->unk_410;
    knock = &pl->unk_74;
    if ( knock->unk_0 != 0 ) {
        return;
    }
    if ( pl->unk_148 != 0 && n < 0 ) {
        return;
    }
    if ( pl->unk_14A.unk_0 != 0 && pl->unk_14A.unk_2 != 2 ) {
        return;
    }
    if ( D_800D2D44 ) {
        return;
    }
    func_8003296C( game );
    if ( !D_800D2FB4 || pl->unk_12 == 0 ) {
        game->unk_408->unk_0.unk_24 = D_800D2FB4 ? 0x80 : 0x100;
        knock->unk_2 = pl->unk_0;
        pl->unk_0 = ( game->unk_408->unk_0.unk_20 + 12 ) % 24;
        knock->unk_4 = 32;
        knock->unk_0 = n;
        pl->unk_10 = 1;
        if ( !D_800D2FB4 ) {
            if ( shakeX ) {
                D_80120240.unk_1C.half.unk_0 = 31;
                D_80120240.unk_1C.half.unk_2 = 0;
            }
            if ( shakeY ) {
                D_80120240.unk_20.half.unk_0 = 31;
                D_80120240.unk_20.half.unk_2 = 0;
            }
        }
        if ( knock->unk_0 < 0 ) {
            func_8003301C( game, D_80011AB6, 90 );
        } else {
            func_800641C0( 6, D_800D2FD8 );
        }
    } else {
        pl->unk_10 = 1;
    }
}

/*
================
func_80033300
================
*/
void func_80033300( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_74.unk_0 != 0 ) {
        pl->unk_0 = pl->unk_74.unk_2;
        pl->unk_74.unk_0 = 0;
        pl->unk_10 = 1;
        game->unk_408->unk_0.unk_C = D_800D2D9C[2];
        D_800D2602 = 0;
        game->unk_408->unk_0.unk_24 = D_800D2D4E;
    }
}
/*
================
func_80033358
================
*/
s32 func_80033358( unkGame_t *game )
{
    if ( D_800D2C50 & 0x2 ) {
        return game->unk_410->unk_58.unk_0 != 0 && game->unk_410->unk_58.unk_2 >= 2;
    }
    return game->unk_410->unk_58.unk_0 != 0 && game->unk_410->unk_58.unk_2 >= 2
           && game->unk_410->unk_58.unk_4 >= D_800D2D16;
}

/*
================
func_800333DC

One step of func_800374A0's chain: while the knock (unk_74) runs, moves the party leader's unk_C
by its speed (falling by 2 a frame) and ends with func_80033300
================
*/
s32 func_800333DC( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_74.unk_0 != 0 ) {
        *p = -1;
        if ( pl->unk_74.unk_0 > 0 ) {
            if ( pl->unk_74.unk_0 == 1 ) {
                game->unk_408->unk_0.unk_C -= pl->unk_74.unk_4;
                if ( ( pl->unk_74.unk_4 -= 2 ) <= 0 ) {
                    pl->unk_74.unk_4 = 0;
                    pl->unk_74.unk_0++;
                }
                return v;
            }
        } else if ( pl->unk_74.unk_0 == -1 ) {
            game->unk_408->unk_0.unk_C -= pl->unk_74.unk_4;
            if ( ( pl->unk_74.unk_4 -= 2 ) <= 0 ) {
                pl->unk_74.unk_4 = 0;
                pl->unk_74.unk_0--;
            }
            return v;
        }
        game->unk_408->unk_0.unk_C += pl->unk_74.unk_4;
        pl->unk_74.unk_4 += 2;
        if ( game->unk_408->unk_0.unk_C >= D_800D2D9C[2] ) {
            func_80033300( game );
        }
    }
    return v;
}

/*
================
func_80033518
================
*/
void func_80033518( unkGame_t *game, s32 arg1, s32 arg2, s32 n )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_E0 == 0 && pl->unk_148 == 0 ) {
        func_8003296C( game );
        if ( !D_800D2FB4 ) {
            func_800641E0( 7 );
            game->unk_408->unk_0.unk_24 = 0x80;
            pl->unk_E0 = 1;
            pl->unk_E2 = n;
            pl->unk_E4 = 32;
            pl->unk_10 = 1;
        } else {
            pl->unk_10 = 1;
        }
    }
}

/*
================
func_800335C4
================
*/
void func_800335C4( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_E0 != 0 ) {
        pl->unk_E0 = 0;
        pl->unk_E2 = 0;
        game->unk_408->unk_0.unk_C = D_800D2D9C[2];
    }
}

/*
================
func_80033600

One step of func_800374A0's chain: the player's jump (unk_E0): 1 rises by unk_E4 (falling by
2), 2 falls back to D_800D2D9C[2], 3 drops faster and lands with a sound, 4 waits unk_E2 frames
before func_800335C4 ends it
================
*/
s32 func_80033600( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_E0 == 0 ) {
        return v;
    }
    switch ( pl->unk_E0 ) {
    case 1:
        *p = -1;
        game->unk_408->unk_0.unk_C -= pl->unk_E4;
        if ( ( pl->unk_E4 -= 2 ) <= 0 ) {
            pl->unk_E4 = 0;
            pl->unk_E0++;
        }
        break;
    case 2:
        *p = -1;
        game->unk_408->unk_0.unk_C += pl->unk_E4;
        pl->unk_E4 += 2;
        if ( game->unk_408->unk_0.unk_C >= D_800D2D9C[2] ) {
            game->unk_408->unk_0.unk_8
                += pl->unk_E2 - ( game->unk_408->unk_0.unk_C - D_800D2D9C[2] );
            game->unk_408->unk_0.unk_C -= pl->unk_E2 * 32;
            pl->unk_E0++;
        }
        break;
    case 3:
        *p = -1;
        game->unk_408->unk_0.unk_C += pl->unk_E4;
        pl->unk_E4 += 4;
        if ( game->unk_408->unk_0.unk_C >= D_800D2D9C[2] ) {
            func_800641E0( 0x16 );
            pl->unk_E2 = 30;
            game->unk_408->unk_0.unk_C = D_800D2D9C[2];
            game->unk_410->unk_10 = 1;
            pl->unk_E0++;
        }
        break;
    case 4:
        if ( --pl->unk_E2 == 0 ) {
            func_800335C4( game );
        }
        break;
    }
    return v;
}

/*
================
func_80033808
================
*/
void func_80033808( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_E8 == 0 && pl->unk_148 == 0 ) {
        func_8003296C( game );
        if ( !D_800D2FB4 ) {
            game->unk_408->unk_0.unk_24 = 0xAA;
            pl->unk_E8 = 1;
            pl->unk_EA = 0;
            pl->unk_EC = 32;
            pl->unk_10 = 1;
        } else {
            pl->unk_10 = 1;
        }
        func_800641E0( 0x16 );
    }
}

/*
================
func_800338AC
================
*/
void func_800338AC( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_E8 != 0 ) {
        pl->unk_E8 = 0;
        pl->unk_EA = 0;
        game->unk_408->unk_0.unk_C = D_800D2D9C[2];
    }
}

/*
================
func_800338E8

One step of func_800374A0's chain: the player's bounce (unk_E8): 1 rises by unk_EC (falling by
2), 2 falls back to D_800D2D9C[2], 3 drops faster and on landing bounces again lower (unk_EA
counts the bounces; the third ends it, func_800338AC), with sound 0x16
================
*/
s32 func_800338E8( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_E8 == 0 ) {
        return v;
    }
    switch ( pl->unk_E8 ) {
    case 1:
        *p = -1;
        game->unk_408->unk_0.unk_C -= pl->unk_EC;
        if ( ( pl->unk_EC -= 2 ) <= 0 ) {
            pl->unk_EC = 0;
            pl->unk_E8++;
        }
        break;
    case 2:
        *p = -1;
        game->unk_408->unk_0.unk_C += pl->unk_EC;
        pl->unk_EC += 2;
        if ( game->unk_408->unk_0.unk_C >= D_800D2D9C[2] ) {
            game->unk_408->unk_0.unk_C -= pl->unk_EA * 32;
            pl->unk_E8++;
        }
        break;
    case 3:
        *p = -1;
        game->unk_408->unk_0.unk_C += pl->unk_EC;
        pl->unk_EC += 4;
        if ( game->unk_408->unk_0.unk_C >= D_800D2D9C[2] ) {
            if ( ++pl->unk_EA >= 3 ) {
                func_800338AC( game );
            } else {
                pl->unk_EC = 32 - pl->unk_EA * 4;
                pl->unk_E8 = 1;
                game->unk_408->unk_0.unk_24 -= 32;
                if ( game->unk_408->unk_0.unk_24 < 0 ) {
                    game->unk_408->unk_0.unk_24 = 0;
                }
            }
            game->unk_410->unk_10 = 1;
            func_800641E0( 0x16 );
        }
        break;
    }
    return v;
}

/*
================
func_80033AF4
================
*/
void func_80033AF4( unkGame_t *game )
{
    if ( !( game->unk_408->unk_0.unk_0 & 0x80 ) ) {
        func_800641E0( 7 );
        game->unk_408->unk_0.unk_0 |= 0x80;
        game->unk_410->unk_F2 = 0;
        game->unk_410->unk_28.unk_16 &= ~0x4;
        if ( game->unk_410->unk_14A.unk_0 != 0 ) {
            game->unk_410->unk_14A.unk_0 = 0;
            func_8004A9F8();
            game->unk_408->unk_0.unk_0 |= 0x4;
        }
    }
}

/*
================
func_80033BB0
================
*/
void func_80033BB0( unkGame_t *game )
{
    unk80133EBC_t   *pos;
    unk8012F9F8_t   *rec;

    pos = game->unk_408;
    rec = game->unk_40C;
    if ( pos->unk_0.unk_0 & 0x80 ) {
        pos->unk_0.unk_0 &= ~0x80;
        rec->unk_18 = 0;
        rec->unk_1A = 0x1000;
        rec->unk_1C = 0x1000;
    }
}

/*
================
func_80033BEC

One step of func_800374A0's chain: while the party leader has flag 0x80, shrinks D_8012F9F8's
scale, turns the player by one step and moves the leader down every other VSync
================
*/
s32 func_80033BEC( unkGame_t *game, s32 v, s32 *p )
{
    unk8012F9F8_t *rec;

    rec = game->unk_40C;
    if ( !( game->unk_408->unk_0.unk_0 & 0x80 ) ) {
        return v;
    }
    rec->unk_1A -= 0x30;
    rec->unk_1C -= 0x30;
    game->unk_410->unk_0 = ( game->unk_410->unk_0 + 1 ) % 24;
    game->unk_408->unk_0.unk_8 += D_801322B8.unk_0 & 1;
    return v;
}

/*
================
func_80033C94
================
*/
void func_80033C94( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_7C.half.unk_0 == 0 ) {
        pl->unk_7C.half.unk_0 = 1;
        D_800D2D08 = 60;
        game->unk_408->unk_0.unk_C = D_800D2D9C[2] - 0x1700;
    }
}

/*
================
func_80033CD4
================
*/
void func_80033CD4( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_7C.half.unk_0 != 0 ) {
        pl->unk_7C.half.unk_0 = 0;
        game->unk_408->unk_0.unk_C = D_800D2D9C[2];
    }
}

/*
================
func_80033D0C

One step of func_800374A0's chain for the player's unk_7C: 1 raises the party leader's unk_C
and turns the player until it reaches D_800D2D9C[2], then shakes the screen; later the
countdown D_800D2D08 ends it (func_80033CD4)
================
*/
s32 func_80033D0C( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_7C.half.unk_0 != 0 ) {
        if ( pl->unk_7C.half.unk_0 == 1 ) {
            game->unk_408->unk_0.unk_C += 0x100;
            if ( game->unk_408->unk_0.unk_C >= D_800D2D9C[2] ) {
                func_800641E0( 8 );
                game->unk_408->unk_0.unk_C = D_800D2D9C[2];
                pl->unk_7C.half.unk_0 = 2;
                game->unk_410->unk_10 = 1;
                D_80120240.unk_20.half.unk_0 = 31;
                D_80120240.unk_20.half.unk_2 = 0;
            } else {
                game->unk_410->unk_0 = ( game->unk_410->unk_0 + 1 ) % 24;
            }
        } else if ( --D_800D2D08 == 0 ) {
            func_80033CD4( game );
        }
    }
    return v;
}

/*
================
func_80033E4C

Starts record i of the player's eight (unk_80): its kind by the pad bits of func_80026520
(0x2000 random, 0x1000 by the party leader), when it starts and how it drifts
================
*/
void func_80033E4C( unk801341E8Entry_t *e, s32 i )
{
    s32 pad;
    s32 n;

    pad = func_80026520();
    if ( pad & 0x2000 ) {
        e->unk_0[0] = rand() % 83 - 128;
    } else if ( pad & 0x1000 ) {
        switch ( D_80133DD8.unk_8.unk_0[0] ) {
        case 0:
            e->unk_0[0] = 0xD9;
            break;
        case 1:
            e->unk_0[0] = 0xD8;
            break;
        case 2:
            e->unk_0[0] = 0xD7;
            break;
        }
    } else {
        e->unk_0[0] = 0x7A;
    }
    e->unk_0[1] = 0;
    e->unk_2 = ( pad & 0x3000 ) ? i * 12 : i * 16;
    e->unk_4 = 0;
    e->unk_6 = 32;
    e->unk_8 = ( rand() & 7 ) - 3;
    n = ( rand() & 0xF ) + 8;
    e->unk_A = ( rand() & 1 ) ? n : -n;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033FA0);
#ifdef NON_MATCHING
// NON_MATCHING: same calls and CFG; retail keeps &pl->unk_7C.half.unk_2 (not pl) in $s2 and forms
// &pl->unk_80[i] from it (+ 2 + 12 * i). An entry pointer and the store in the switch tried.
// Lane 69: exact (US 42 words, gate 165 OK) with a record at +0x7E { s16 mode; entry[8] } in
// game_state.h and rec = &game->unk_410->unk_7E; patch /mnt/user/appdata/wildarms-wt/lane69-mode-record.patch
// (subsystem header: waits for a header lane)
/*
================
func_80033FA0

Sets the player's unk_7C.half.unk_2 to mode: 2 plays sound 0x32 unless character 1 leads the
party, 3 starts the eight records of unk_80 (func_80033E4C)
================
*/
void func_80033FA0( unkGame_t *game, s16 mode )
{
    unk801341E8_t   *pl;
    s32             i;

    pl = game->unk_410;
    pl->unk_7C.half.unk_2 = mode;
    switch ( mode ) {
    case 2:
        if ( D_80133DD8.unk_8.unk_0[0] != 1 ) {
            func_800641E0( 0x32 );
        }
        break;
    case 3:
        for ( i = 0; i < 8; i++ ) {
            func_80033E4C( &pl->unk_80[i], i );
        }
        break;
    }
}
#endif

/*
================
func_80034048
================
*/
void func_80034048( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_7C.half.unk_2 != 0 ) {
        pl->unk_7C.half.unk_2 = 0;
    }
}

/*
================
func_8003406C

One step of func_800374A0's chain that passes v on unchanged
================
*/
s32 func_8003406C( unkGame_t *game, s32 v, s32 *p )
{
    return v;
}

/*
================
func_80034074

Sets D_8012F9F8's place (unless -1) and speed; flag 0x40 of the party leader is set while mode
is -1
================
*/
void func_80034074( unkGame_t *game, s16 mode, s16 x, s16 z, s16 vx, s16 vz )
{
    unk8012F9F8Move_t *move;

    move = &game->unk_40C->unk_C;
    if ( mode == -1 ) {
        game->unk_408->unk_0.unk_0 |= 0x40;
    } else {
        game->unk_408->unk_0.unk_0 &= ~0x40;
    }
    if ( x != -1 ) {
        move->unk_4 = x;
    }
    if ( z != -1 ) {
        move->unk_8 = z;
    }
    move->unk_0 = vx;
    move->unk_2 = vz;
}

/*
================
func_80034104

One step of func_800374A0's chain: while the party leader has flag 0x40, moves D_8012F9F8's
place by its speed times the frame step, not below 0
================
*/
s32 func_80034104( unkGame_t *game, s32 v, s32 *p )
{
    unk8012F9F8_t *rec;

    rec = game->unk_40C;
    if ( game->unk_408->unk_0.unk_0 & 0x40 ) {
        rec->unk_C.unk_4 += rec->unk_C.unk_0 * D_800D300C;
        rec->unk_C.unk_8 += rec->unk_C.unk_2 * D_800D300C;
        if ( rec->unk_C.unk_4 < 0 ) {
            rec->unk_C.unk_4 = 0;
        }
        if ( rec->unk_C.unk_8 < 0 ) {
            rec->unk_C.unk_8 = 0;
        }
    }
    return v;
}

/*
================
func_80034194
================
*/
void func_80034194( unkActorBody_t *body, unkActorAnim_t *anim, s32 flag )
{
    if ( flag ) {
        body->unk_0 &= ~0x30;
        anim->unk_16 &= ~0x10;
        if ( !( body->unk_0 & 0x800 ) ) {
            anim->unk_16 &= ~0x8;
        }
    } else {
        body->unk_0 &= ~0x600;
        if ( !( body->unk_0 & 0x800 ) ) {
            anim->unk_16 &= ~0x8;
        }
    }
    anim->unk_1E = anim->unk_1F = anim->unk_20 = 0x80;
}

/*
================
func_80034214
================
*/
void func_80034214( unkActorBody_t *body, unkActorAnim_t *anim, s32 mode, s32 flag, u8 r, u8 g,
                    u8 b )
{
    switch ( mode ) {
    case 0:
        if ( flag ) {
            body->unk_0 = ( body->unk_0 & ~0x20 ) | 0x10;
        } else {
            body->unk_0 = ( body->unk_0 & ~0x200 ) | 0x400;
        }
        break;
    case 1:
        if ( flag ) {
            body->unk_0 = ( body->unk_0 | 0x20 ) & ~0x10;
        } else {
            body->unk_0 = ( body->unk_0 | 0x200 ) & ~0x400;
        }
        break;
    case -1:
        if ( flag ) {
            body->unk_0 |= 0x800;
            anim->unk_16 |= 0x18;
        } else {
            body->unk_0 |= 0x800;
            anim->unk_16 |= 0x8;
        }
        anim->unk_1E = r;
        anim->unk_1F = g;
        anim->unk_20 = b;
        break;
    case -2:
        func_80034194( body, anim, flag );
        break;
    }
}

/*
================
func_80034330

Whether the colour fade of func_80034214 is over: with flags 0x410 when the colour is down to
0, with 0x220 when it is back at 0x80; 1 without flag 0x1
================
*/
s32 func_80034330( unkActorBody_t *body, unkActorAnim_t *anim )
{
    s32 done;

    done = 0;
    if ( !( body->unk_0 & 0x1 ) ) {
        return 1;
    }
    if ( body->unk_0 & 0x410 ) {
        if ( anim->unk_1E == 0 && anim->unk_1F == 0 && anim->unk_20 == 0 ) {
            done = 1;
        }
    } else if ( body->unk_0 & 0x220 ) {
        if ( anim->unk_1E == 0x80 && anim->unk_1F == 0x80 && anim->unk_20 == 0x80 ) {
            done = 1;
        }
    } else {
        done = 1;
    }
    return done;
}

/*
================
func_800343C8
================
*/
void func_800343C8( unkActorBody_t *body, unkActorAnim_t *anim )
{
    if ( body->unk_0 & 0x410 ) {
        if ( body->unk_0 & 0x10 ) {
            anim->unk_16 |= 0x18;
        } else {
            anim->unk_16 |= 0x8;
        }
        if ( !( D_800D2C50 & 0x20000004 ) ) {
            if ( anim->unk_1E != 0 ) {
                anim->unk_1E -= 4;
            }
            if ( anim->unk_1F != 0 ) {
                anim->unk_1F -= 4;
            }
            if ( anim->unk_20 != 0 ) {
                anim->unk_20 -= 4;
            }
        }
    } else if ( body->unk_0 & 0x220 ) {
        if ( body->unk_0 & 0x20 ) {
            anim->unk_16 |= 0x18;
        } else {
            anim->unk_16 |= 0x8;
        }
        if ( !( D_800D2C50 & 0x20000004 ) ) {
            if ( anim->unk_1E < 0x80 ) {
                anim->unk_1E += 4;
            }
            if ( anim->unk_1F < 0x80 ) {
                anim->unk_1F += 4;
            }
            if ( anim->unk_20 < 0x80 ) {
                anim->unk_20 += 4;
            }
        }
    } else {
        anim->unk_16 &= ~0x10;
        if ( !( body->unk_0 & 0x800 ) ) {
            anim->unk_16 &= ~0x8;
        }
    }
}

/*
================
func_80034530

func_80034214 on the party leader's body and the player's animation
================
*/
void func_80034530( unkGame_t *game, s32 mode, s32 flag, u8 r, u8 g, u8 b )
{
    unk80133EBC_t *pos;

    pos = game->unk_408;
    func_80034214( &pos->unk_0, &game->unk_410->unk_28, mode, flag, r, g, b );
}

/*
================
func_80034584

func_80034330 on the party leader's body and the player's animation
================
*/
s32 func_80034584( unkGame_t *game )
{
    return func_80034330( &game->unk_408->unk_0, &game->unk_410->unk_28 );
}

/*
================
func_800345AC

One step of func_800374A0's chain: func_800343C8 on the party leader's body and the player's
animation
================
*/
s32 func_800345AC( unkGame_t *game, s32 v, s32 *p )
{
    func_800343C8( &game->unk_408->unk_0, &game->unk_410->unk_28 );
    return v;
}

/*
================
func_800345E4

One step of func_800374A0's chain: on the player's unk_18 bits 16-17 (1..3) and while nothing
else holds the player, func_8003301C by 10, 100 or 500 for 20 frames
================
*/
s32 func_800345E4( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t   *pl;
    s32             n;

    pl = game->unk_410;
    if ( pl->unk_148 == 0 ) {
        if ( func_8002FF34() ) {
            return v;
        }
        n = ( pl->unk_18 >> 16 ) & 3;
        if ( n == 0 || pl->unk_74.unk_0 != 0 || ( game->unk_408->unk_0.unk_0 & 0x80 ) ) {
            return v;
        }
        if ( pl->unk_14A.unk_0 == 0
             || ( pl->unk_14A.unk_2 != 2 && ( pl->unk_14A.unk_2 != 6 || D_800D2F18 != 2 ) ) ) {
            func_8003301C( game, D_80011AB0[n - 1], 20 );
        }
    }
    return v;
}

/*
================
func_800346DC

One step of func_800374A0's chain: the direction in the player's unk_18 bits 13-15 (1..4)
pushes the screen offsets D_800D25FA/D_800D25FC by 4 and starts the sound D_800D260C; with no
direction it stops the sound
================
*/
s32 func_800346DC( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t   *pl;
    s32             dir;

    pl = game->unk_410;
    if ( func_8002FF34() ) {
        return v;
    }
    dir = ( pl->unk_18 >> 13 ) & 7;
    if ( dir != 0 && pl->unk_74.unk_0 == 0 && ( pl->unk_E0 == 0 || pl->unk_E0 >= 4 )
         && ( pl->unk_14A.unk_0 == 0 || pl->unk_14A.unk_2 != 2 ) ) {
        switch ( dir ) {
        case 1:
            D_800D25FA = 0;
            D_800D25FC = -4;
            break;
        case 2:
            D_800D25FA = 4;
            D_800D25FC = 0;
            break;
        case 3:
            D_800D25FA = 0;
            D_800D25FC = 4;
            break;
        case 4:
            D_800D25FA = -4;
            D_800D25FC = 0;
            break;
        }
        *p = 0;
        if ( VSYNC_EVERY( 3 ) ) {
            pl->unk_10 = 1;
        }
        if ( D_800D2610 == 0 && D_800D260C != 0 ) {
            func_800641E0( D_800D260C );
            D_800D2610 = 1;
        }
    } else if ( dir == 0 ) {
        if ( D_800D2610 != 0 && D_800D260C != 0 ) {
            func_800641E0( D_800D260C | 0x20000 );
            D_800D2610 = 0;
        }
    }
    return v;
}

/*
================
func_80034898
================
*/
void func_80034898( unkGame_t *game )
{
    unk801341E8_t *pl;

    func_8003296C( game );
    func_80033300( game );
    func_80033BB0( game );
    func_80033CD4( game );
    func_80034048( game );
    func_800335C4( game );
    pl = game->unk_410;
    if ( pl->unk_14A.unk_0 != 0 && pl->unk_14A.unk_2 == 2 ) {
        pl->unk_14A.unk_0 = 0;
    }
}

/*
================
func_80034914
================
*/
void func_80034914( unkGame_t *game )
{
    unk801341E8_t *pl;

    pl = game->unk_410;
    if ( pl->unk_12 == 0 && pl->unk_F2 == 0 ) {
        pl->unk_F4 = 0;
        pl->unk_F0 = 0;
        func_80040018( 0 );
        pl->unk_F2 = 1;
        pl->unk_28.unk_21 = 1;
        pl->unk_28.unk_22 = 0;
        pl->unk_28.unk_24 = 2;
        pl->unk_28.unk_16 |= 0x4;
        func_8003296C( game );
    }
}

/*
================
func_800349A4

One step of func_800374A0's chain: the player's unk_F2 runs a map change in five states. 1 counts
the anim's unk_22 up to 48 while D_800E1110 fades down, then fades the screen out (state 2); 3
puts the party at the new place once the fade is done; 5 counts unk_22 back down and fades
D_800E1110 up
================
*/
s32 func_800349A4( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t   *pl;
    s32             id;
    s32             x;
    s32             z;

    pl = game->unk_410;
    if ( pl->unk_F2 == 0 ) {
        return v;
    }
    switch ( pl->unk_F2 ) {
    case 1:
        pl->unk_28.unk_22++;
        if ( pl->unk_28.unk_22 >= 48 ) {
            pl->unk_F2 = 2;
            func_8002DB64( 0 );
        }
        if ( D_800E1110.unk_1E >= 5 ) {
            D_800E1110.unk_1E -= 2;
        }
        if ( D_800E1110.unk_1F >= 5 ) {
            D_800E1110.unk_1F -= 2;
        }
        if ( D_800E1110.unk_20 >= 5 ) {
            D_800E1110.unk_20 -= 2;
        }
        // every frame: func_800346DC's rate test (mask 3) with a mask of 0
        if ( VSYNC_EVERY( 0 ) ) {
            pl->unk_10 = 16;
        }
        break;
    case 2:
        if ( func_8002DCCC() == 0 ) {
            if ( D_800D2FB4 == 0 ) {
                func_800502E0( 2 );
            }
            pl->unk_F2 = 3;
        }
        break;
    case 3:
        if ( D_800D2C50 & 0x2 ) {
            break;
        }
        if ( D_800D2FB4 != 0 ) {
            func_8004CF78( D_800186CC[D_800D2D0C].unk_2, D_800186CC[D_800D2D0C].unk_4, 12 );
            if ( D_800D2FB4 & 1 ) {
                x = D_800186CC[D_800D2D0C].unk_6;
                z = D_800186CC[D_800D2D0C].unk_8;
                if ( D_80133DD8.unk_440[0].unk_0 != 0 ) {
                    D_80133DD8.unk_440[0].unk_4 = x;
                    D_80133DD8.unk_440[0].unk_8 = z;
                }
                id = func_8003A7D8( 0 );
                if ( id > 0 ) {
                    func_8003B5F0( id - 1, x, z, -1, -1, -1, -1 );
                }
                x = D_800186CC[D_800D2D0C].unk_A;
                z = D_800186CC[D_800D2D0C].unk_C;
                if ( D_80133DD8.unk_440[1].unk_0 != 0 ) {
                    D_80133DD8.unk_440[1].unk_4 = x;
                    D_80133DD8.unk_440[1].unk_8 = z;
                }
                id = func_8003A7D8( 1 );
                if ( id > 0 ) {
                    func_8003B5F0( id - 1, x, z, -1, -1, -1, -1 );
                }
            }
        } else {
            game->unk_470 = game->unk_464;
            game->unk_474 = game->unk_468;
            game->unk_478 = game->unk_46C;
            func_8004CF78( game->unk_470, game->unk_474, game->unk_478 );
        }
        func_8004D000( 0 );
        if ( D_800D2FB4 == 0 ) {
            func_800502E0( 9 );
        }
        pl->unk_F2 = 4;
        func_8002DB64( 1 );
        break;
    case 4:
        if ( func_8002DCCC() == 0 ) {
            pl->unk_F2 = 5;
        }
        if ( VSYNC_EVERY( 0 ) ) {
            pl->unk_10 = 32;
        }
        break;
    case 5:
        pl->unk_28.unk_22--;
        if ( pl->unk_28.unk_22 <= 0 ) {
            pl->unk_F2 = 0;
            pl->unk_0 = 12;
            pl->unk_28.unk_16 &= ~0x4;
        }
        if ( D_800E1110.unk_1E < 0x80 ) {
            D_800E1110.unk_1E += 2;
        }
        if ( D_800E1110.unk_1F < 0x80 ) {
            D_800E1110.unk_1F += 2;
        }
        if ( D_800E1110.unk_20 < 0x80 ) {
            D_800E1110.unk_20 += 2;
        }
        if ( VSYNC_EVERY( 0 ) ) {
            pl->unk_10 = 32;
        }
        break;
    }
    return v;
}

/*
================
func_80034DAC
================
*/
void func_80034DAC( unkGame_t *game )
{
    unk801341E8_t   *pl;
    s32             i;

    pl = game->unk_410;
    if ( pl->unk_12 == 0 && pl->unk_F4 == 0 ) {
        for ( i = 0; i < 24; i++ ) {
            D_80104CC0[i] = 0;
            D_80106460[i] = 0;
        }
        pl->unk_F4 = 1;
        pl->unk_F0 = 1800;
        pl->unk_28.unk_21 = 1;
        pl->unk_28.unk_22 = 0;
        pl->unk_28.unk_24 = 6;
        pl->unk_28.unk_16 |= 0x4;
    }
}

/*
================
func_80034E3C

One step of func_800374A0's chain: while unk_F4 runs (and the player is free), 1 counts the
anim's unk_22 up to 48 while the colour of D_800E1110 fades down, 2 waits unk_F0
frames, 3 counts unk_22 back down and fades the colour up to 0x80, then ends
================
*/
s32 func_80034E3C( unkGame_t *game, s32 v, s32 *p )
{
    if ( game->unk_410->unk_F4 == 0 ) {
        return v;
    }
    if ( game->unk_410->unk_F8 != 0 || game->unk_410->unk_F2 != 0
         || ( game->unk_408->unk_0.unk_0 & 0x80 ) ) {
        return v;
    }
    func_80040018( 0x80 );
    game->unk_410->unk_28.unk_16 |= 0x4;
    switch ( game->unk_410->unk_F4 ) {
    case 1:
        if ( ++game->unk_410->unk_28.unk_22 >= 48 ) {
            game->unk_410->unk_F4 = 2;
        }
        if ( D_800E1110.unk_1E >= 5 ) {
            D_800E1110.unk_1E -= 2;
        }
        if ( D_800E1110.unk_1F >= 5 ) {
            D_800E1110.unk_1F -= 2;
        }
        if ( D_800E1110.unk_20 >= 5 ) {
            D_800E1110.unk_20 -= 2;
        }
        break;
    case 2:
        if ( !( D_800D2C50 & 0x2 ) && --game->unk_410->unk_F0 <= 0 ) {
            game->unk_410->unk_F4 = 3;
        }
        break;
    case 3:
        if ( --game->unk_410->unk_28.unk_22 <= 0 ) {
            game->unk_410->unk_F4 = 0;
            game->unk_410->unk_28.unk_16 &= ~0x4;
            func_80040018( 0 );
        }
        if ( D_800E1110.unk_1E < 0x80 ) {
            D_800E1110.unk_1E += 2;
        }
        if ( D_800E1110.unk_1F < 0x80 ) {
            D_800E1110.unk_1F += 2;
        }
        if ( D_800E1110.unk_20 < 0x80 ) {
            D_800E1110.unk_20 += 2;
        }
        break;
    }
    return v;
}

/*
================
func_800350A8
================
*/
void func_800350A8( unkGame_t *game, s32 n )
{
    if ( n > 0 ) {
        if ( game->unk_410->unk_F6 == 0 ) {
            game->unk_410->unk_F6 = n;
        } else if ( game->unk_410->unk_F6 > 0 ) {
            game->unk_410->unk_F6 = 2;
            game->unk_410->unk_F0 = 1800;
        }
    } else {
        if ( game->unk_410->unk_F6 == 0 ) {
            game->unk_410->unk_F6 = n;
        } else if ( game->unk_410->unk_F6 > 0 ) {
            game->unk_410->unk_F6 = -2;
        }
    }
}

/*
================
func_80035120
================
*/
void func_80035120( unkGame_t *game )
{
    if ( game->unk_410->unk_F6 < 0 ) {
        game->unk_410->unk_F6 = 2;
        game->unk_410->unk_F0 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80035150);
#ifdef NON_MATCHING
// NON_MATCHING: the test. Retail tests 0, then -1, then < 0, then 1; this switch gives 0, -1, 1.
// Byte-exact but not credible: if ( f != 0 && ( f == -1 || ( f >= 0 && f == 1 ) ) ) with f
// re-read for the store; perhaps a macro around the test
// Lane 69: retail's 0, -1, < 0, 1 is not GCC's case tree for { -1, 1 } or { -1, 0, 1 } (case 0 as
// break or return, with or without the n == 0 test, extra case 2/-2): those give 0, > 0, -1, 1
/*
================
func_80035150

One step of func_800374A0's chain: a pending unk_F6 of 1 or -1 (func_800350A8) becomes 2 or -2,
for 1800 frames, and sets unk_10 to 0x40
================
*/
s32 func_80035150( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t   *pl;
    s32             n;

    pl = game->unk_410;
    n = pl->unk_F6;
    if ( n == 0 ) {
        return v;
    }
    switch ( n ) {
    case -1:
    case 1:
        pl->unk_F6 = n * 2;
        game->unk_410->unk_F0 = 1800;
        game->unk_410->unk_10 = 0x40;
        break;
    }
    return v;
}
#endif

/*
================
func_800351B0
================
*/
void func_800351B0( unkGame_t *game, s32 n )
{
    unk801341E8_t   *pl;
    s32             i;

    pl = game->unk_410;
    if ( pl->unk_12 == 0 && pl->unk_F8 == 0 ) {
        for ( i = 0; i < 24; i++ ) {
            D_80104CC0[i] = 0;
            D_80106460[i] = 0;
        }
        pl->unk_F8 = n + 1;
        pl->unk_28.unk_21 = -3;
        pl->unk_28.unk_22 = 0;
        pl->unk_28.unk_24 = 6;
        pl->unk_28.unk_16 |= 0x204;
    }
}

/*
================
func_80035238

One step of func_800374A0's chain: the player's flash of 24 (func_800351B0 starts it with
unk_F8). State 1 lights one cell at random every 16 frames and brightens the lit ones until all
24 are lit, then state 2 holds them for unk_F0 frames, state 3 dims them back and ends; the
actor's colour of D_800E1110 drops meanwhile and comes back. unk_F8 above 100 runs the states
to the end in one frame
================
*/
s32 func_80035238( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t   *pl = game->unk_410;
    s32             n;      // RULE-EXCEPTION: R30, also the random first cell of state 1:
                            // retail keeps both in $a3 (one pseudo; a second local takes $a2,
                            // 6 words)
    s32             i;

    if ( pl->unk_F8 == 0 ) {
        return v;
    }
    switch ( pl->unk_F8 & 3 ) {
    case 1:
        for ( ;; ) {
            if ( ( ++pl->unk_28.unk_22 >> 4 ) & 1 ) {
                n = rand() % 24;
                for ( i = 0; i < 24; i++ ) {
                    if ( D_80106460[( n + i ) % 24] == 0 ) {
                        D_80104CC0[( n + i ) % 24] = 8;
                        break;
                    }
                }
            }
            n = 0;
            for ( i = 0; i < 24; i++ ) {
                if ( D_80104CC0[i] != 0 ) {
                    n++;
                    D_80106460[i] -= D_80104CC0[i]++ / 8;
                }
            }
            if ( n >= 24 ) {
                D_800D2F3C = pl->unk_F0;
                pl->unk_F0 = 120;
                pl->unk_F8++;
            }
            if ( D_800E1110.unk_1E >= 5 ) {
                D_800E1110.unk_1E -= 2;
            }
            if ( D_800E1110.unk_1F >= 5 ) {
                D_800E1110.unk_1F -= 2;
            }
            if ( D_800E1110.unk_20 >= 5 ) {
                D_800E1110.unk_20 -= 2;
            }
            if ( pl->unk_F8 > 100 ) {
                if ( n < 24 ) {
                    continue;
                }
            } else if ( VSYNC_EVERY( 7 ) ) {
                pl->unk_10 = 0x80;
            }
            break;
        }
        if ( pl->unk_F8 < 100 ) {
            break;
        }
        // fall through
    case 2:
        for ( ;; ) {
            if ( --pl->unk_F0 <= 0 ) {
                pl->unk_F8++;
            } else {
                for ( i = 0; i < 24; i++ ) {
                    D_80106460[i] -= D_80104CC0[i]++ / 8;
                }
            }
            if ( pl->unk_F8 > 100 ) {
                if ( --pl->unk_F0 <= 0 ) {
                    break;
                }
                continue;
            } else if ( VSYNC_EVERY( 7 ) ) {
                pl->unk_10 = 0x80;
            }
            break;
        }
        break;
    case 3:
        n = 0;
        for ( i = 0; i < 24; i++ ) {
            if ( D_80106460[i] == 0 ) {
                n++;
            } else {
                D_80106460[i] += D_80104CC0[i]-- / 8;
                if ( D_80106460[i] > 0 ) {
                    D_80106460[i] = 0;
                }
            }
        }
        if ( n >= 24 ) {
            pl->unk_F8 = 0;
            pl->unk_28.unk_16 &= ~0x204;
            if ( pl->unk_F4 != 0 ) {
                pl->unk_F0 = D_800D2F3C;
                pl->unk_F4 = 1;
                pl->unk_28.unk_21 = 1;
                pl->unk_28.unk_22 = 0;
                pl->unk_28.unk_24 = 6;
                pl->unk_28.unk_16 |= 0x4;
            }
        }
        if ( D_800E1110.unk_1E < 0x80 ) {
            D_800E1110.unk_1E += 2;
        }
        if ( D_800E1110.unk_1F < 0x80 ) {
            D_800E1110.unk_1F += 2;
        }
        if ( D_800E1110.unk_20 < 0x80 ) {
            D_800E1110.unk_20 += 2;
        }
        if ( VSYNC_EVERY( 7 ) ) {
            pl->unk_10 = 0x100;
        }
        break;
    }
    return v;
}

/*
================
func_800356FC

Checks the party leader's step dx, dz for the frame and then takes it: on attribute 0x1C00 ground
(func_80043024) facing a straight direction it counts unk_E2 and at 31 calls func_80033518, a blocked
step shakes the screen (func_80033134); a follower (unk_12) is set down beside the leader when the
ground on both sides of it is 0x6000 (unk_14E 0) or with pad bit 0x80000 when it is not 0x3000,
0x4000 or 0x5000 (unk_14E 2). Then the leader moves and the other party members get its place
================
*/
#ifdef NON_MATCHING
// MATCH-PENDING draft (906 of 950 words, one instruction short; the calls, branches and the frame
// with hit[4] at sp+0x20 agree, spills aside). The wall is the one of 33EE8's func_80047928:
// retail forms &D_800D3048 in $s0 after the first probe of each pair ("lui/addiu $s0" at 0x4D0,
// 0x534, 0x9B4, 0xA20, 0xA9C, 0xB08) and reads both probes through it, which costs a saved
// register, so x goes to $fp, z to the stack and moved to $s7 (here x $s6, z $s7, moved on the
// stack). GCC 2.7 reads the symbol each time. Tried: a pointer local (function-wide and scoped to
// one pair): propagated away. In a small scratch function a pointer local does give retail's
// shape ("jal; la $16; lhu 0($16)"), so the source likely held the address in a variable or a
// helper; which one is open.
// BUG: moved is read uninitialized when the first test fails (retail never writes $s7 on that path).
void func_800356FC( unkGame_t *game, s32 v, s32 dir, s32 *dx, s32 *dz, s32 walk )
{
    unk80133EBC_t       *rec;
    unk801341E8_t       *pl;
    UnkActor_8003ADE8   *actor;
    s32                 hit[4];
    s32                 ground;
    s32                 moved;
    s32                 x;
    s32                 z;
    s32                 px;
    s32                 pz;
    s32                 mx;
    s32                 mz;
    s32                 n;
    s32                 i;

    x = *dx;
    z = *dz;
    rec = game->unk_408;
    pl = game->unk_410;
    if ( func_8002FF34() == 0 ) {
        if ( D_800D2D9C[2] >= D_800C75E8[1][2] && ( rec->unk_0.unk_0 & 0x4 ) && pl->unk_E0 == 0 ) {
            moved = func_80044360( &rec->unk_0, dx, dz, 0 );
            if ( moved ) {
                D_8012CCD8[pl->unk_0] = 0;
                if ( func_80033358( game ) ) {
                    ground = func_80043024( game, 0xC00, 0 );
                    if ( ( ground & 0x1C00 ) && pl->unk_0 % 6 == 0 ) {
                        func_80033518( game, x, z, ( ground >> 6 ) & 0x70 );
                    } else {
                        func_80033134( game, x, z, 1 );
                    }
                }
            } else if ( pl->unk_0 % 6 == 0 && func_80033358( game ) ) {
                if ( ( x != 0 && *dx == 0 ) || ( z != 0 && *dz == 0 ) ) {
                    func_80033134( game, x, z, 1 );
                }
            }
            if ( pl->unk_12 != 0 && pl->unk_14E == 1 ) {
                if ( ABS( x ) >= 4 || ABS( z ) >= 4 ) {
                    if ( *dx != x || *dz != z ) {
                        *dx = *dz = 0;
                        moved = 1;
                        D_8012CCD8[pl->unk_0] = 0;
                    }
                } else if ( *dx * x < 0 || *dz * z < 0 ) {
                    D_8012CCD8[pl->unk_0] = 0;
                }
            }
        }
        if ( pl->unk_74.unk_0 == 0 && ( func_80043024( game, 0x800, 0 ) & 0x80000 )
             && func_80033358( game ) ) {
            func_80033134( game, x, z, 1 );
        }
        if ( ( rec->unk_0.unk_0 & 0x4 ) && pl->unk_E0 == 0 ) {
            if ( moved ) {
                ground = func_80043024( game, 0xC00, 0 );
            }
            if ( moved && ( ground & 0x1C00 ) && pl->unk_0 % 6 == 0 ) {
                pl->unk_E2++;
                if ( pl->unk_E2 >= 31 ) {
                    func_80033518( game, x, z, ( ground >> 6 ) & 0x70 );
                }
            } else {
                pl->unk_E2 = 0;
            }
        }
        if ( pl->unk_12 != 0 && pl->unk_14E == 0 && D_800D25EC != 0 && pl->unk_0 % 3 == 0 ) {
            px = game->unk_408->unk_0.unk_4;
            pz = game->unk_408->unk_0.unk_8;
            if ( pl->unk_0 == 0 || pl->unk_0 == 12 ) {
                game->unk_408->unk_0.unk_4 = px + 7;
                func_80043024( game, 0xC00, 0 );
                hit[0] = D_800D3048;
                game->unk_408->unk_0.unk_4 = px - 7;
                func_80043024( game, 0xC00, 0 );
                hit[1] = D_800D3048;
                mx = 0;
                mz = pl->unk_0 == 0 ? -16 : 16;
            } else {
                game->unk_408->unk_0.unk_8 = pz + 7;
                func_80043024( game, 0xC00, 0 );
                hit[0] = D_800D3048;
                game->unk_408->unk_0.unk_8 = pz - 7;
                func_80043024( game, 0xC00, 0 );
                hit[1] = D_800D3048;
                mx = pl->unk_0 == 18 ? -16 : 16;
                mz = 0;
            }
            game->unk_408->unk_0.unk_4 = px;
            game->unk_408->unk_0.unk_8 = pz;
            func_80043024( game, 0xC00, 0 );
            if ( hit[0] == 0x5000 || hit[1] == 0x5000 ) {
                *dx = x = *dz = z = 0;
            }
            if ( hit[0] == hit[1] && hit[0] == 0x6000 && func_800449B0( mx, mz ) == 0 && moved
                 && game->unk_408->unk_0.unk_20 == pl->unk_0 && pl->unk_0 % 6 == 0 ) {
                D_800D25EC = 0;
                n = ABS( pl->unk_12 ) - 1;
                actor = func_8003ADE8( n );
                func_8003B418( n, 2 );
                func_8003B5F0( n, game->unk_408->unk_0.unk_4, game->unk_408->unk_0.unk_8, -1,
                               game->unk_408->unk_0.unk_26, 0, -1 );
                actor->unk_3C.unk_20 = actor->unk_3C.unk_22 = pl->unk_0;
                func_80039E78( actor, 0 );
                pl->unk_12 = 0;
                game->unk_440[pl->unk_14E].unk_4 = actor->unk_3C.unk_4;
                game->unk_440[pl->unk_14E].unk_8 = actor->unk_3C.unk_8;
                game->unk_440[pl->unk_14E].unk_2 = actor->unk_3C.unk_22;
                func_800502E0( ABS( pl->unk_0 ) % 24 / 6 + 3 );
            }
        }
        if ( !( rec->unk_0.unk_0 & 0x100 ) ) {
            if ( func_80044BF4( &rec->unk_0, 0, dx, dz ) && func_80033358( game ) ) {
                func_80033134( game, x, z, 1 );
            }
            if ( func_800452BC( game, dir, *dx, *dz, walk ) && func_80033358( game ) ) {
                func_80033134( game, x, z, 1 );
                if ( pl->unk_14A.unk_2 == 2 ) {
                    if ( pl->unk_14A.unk_0 == -2 ) {
                        func_8004AA24( game->unk_408 );
                    }
                } else if ( rec->unk_28 != 0 ) {
                    actor = func_8003ADE8( rec->unk_28 - 1 );
                    if ( actor->unk_90 & 0x400000 ) {
                        actor->unk_64 = 1;
                        func_800500F4( actor->unk_4->unk_A, 0x1EA, actor );
                    }
                }
            }
        }
    }
    if ( pl->unk_12 != 0 && pl->unk_14E == 2 && D_800D25EC != 0 && D_800D2C50 == 0
         && ( v & 0x80000 ) ) {
        func_80043024( game, 0, 0 );
        hit[0] = D_800D3048;
        if ( hit[0] != 0x5000 && hit[0] != 0x3000 && hit[0] != 0x4000 && pl->unk_0 % 6 == 0 ) {
            px = game->unk_408->unk_0.unk_4;
            pz = game->unk_408->unk_0.unk_8;
            if ( pl->unk_0 == 0 || pl->unk_0 == 12 ) {
                game->unk_408->unk_0.unk_8 = pl->unk_0 == 0 ? pz - 8 : pz + 8;
                game->unk_408->unk_0.unk_4 = px + 7;
                func_80043024( game, 0, 0 );
                hit[0] = D_800D3048;
                game->unk_408->unk_0.unk_4 = px - 7;
                func_80043024( game, 0, 0 );
                hit[1] = D_800D3048;
                game->unk_408->unk_0.unk_8 = pl->unk_0 == 0 ? pz - 24 : pz + 28;
                game->unk_408->unk_0.unk_4 = px + 7;
                func_80043024( game, 0, 0 );
                hit[2] = D_800D3048;
                game->unk_408->unk_0.unk_4 = px - 7;
                func_80043024( game, 0, 0 );
                hit[3] = D_800D3048;
                mx = 0;
                mz = pl->unk_0 == 0 ? -16 : 16;
            } else {
                game->unk_408->unk_0.unk_4 = pl->unk_0 == 18 ? px - 8 : px + 8;
                game->unk_408->unk_0.unk_8 = pz + 7;
                func_80043024( game, 0, 0 );
                hit[0] = D_800D3048;
                game->unk_408->unk_0.unk_8 = pz - 7;
                func_80043024( game, 0, 0 );
                hit[1] = D_800D3048;
                game->unk_408->unk_0.unk_4 = pl->unk_0 == 18 ? px - 25 : px + 25;
                game->unk_408->unk_0.unk_8 = pz + 7;
                func_80043024( game, 0, 0 );
                hit[2] = D_800D3048;
                game->unk_408->unk_0.unk_8 = pz - 7;
                func_80043024( game, 0, 0 );
                hit[3] = D_800D3048;
                mx = pl->unk_0 == 18 ? -16 : 16;
                mz = 0;
            }
            game->unk_408->unk_0.unk_4 = px;
            game->unk_408->unk_0.unk_8 = pz;
            func_80043024( game, 0xC00, 0 );
            if ( hit[0] != 0x5000 && hit[0] != 0x3000 && hit[0] != 0x4000
                 && hit[1] != 0x5000 && hit[1] != 0x3000 && hit[1] != 0x4000
                 && hit[2] != 0x5000 && hit[2] != 0x3000 && hit[2] != 0x4000
                 && hit[3] != 0x5000 && hit[3] != 0x3000 && hit[3] != 0x4000
                 && func_800449B0( mx, mz ) == 0 && game->unk_408->unk_0.unk_20 == pl->unk_0 ) {
                D_800D25EC = 0;
                n = ABS( pl->unk_12 ) - 1;
                actor = func_8003ADE8( n );
                func_8003B418( n, 2 );
                func_8003B5F0( n, game->unk_408->unk_0.unk_4, game->unk_408->unk_0.unk_8, -1,
                               game->unk_408->unk_0.unk_26, 0, -1 );
                actor->unk_3C.unk_20 = actor->unk_3C.unk_22 = pl->unk_0;
                func_80039E78( actor, 0 );
                pl->unk_12 = 0;
                game->unk_440[pl->unk_14E].unk_4 = actor->unk_3C.unk_4;
                game->unk_440[pl->unk_14E].unk_8 = actor->unk_3C.unk_8;
                game->unk_440[pl->unk_14E].unk_2 = actor->unk_3C.unk_22;
                func_800502E0( ABS( game->unk_410->unk_0 ) % 24 / 6 + 3 );
                D_800D2604 = 0;
            }
        }
    }
    if ( rec->unk_28 != 0 && ( rec->unk_2C & 3 ) != 1 && pl->unk_74.unk_0 != 0 ) {
        func_8003ADE8( rec->unk_28 - 1 )->unk_64 = 0;
        rec->unk_28 = 0;
        rec->unk_2A = 0;
    }
    x = rec->unk_0.unk_4 + *dx;
    z = rec->unk_0.unk_8 + *dz;
    if ( D_800D2FB4 == 0 ) {
        rec->unk_0.unk_4 = x;
        rec->unk_0.unk_8 = z;
    } else {
        rec->unk_0.unk_4 = x & 0xFFF;
        rec->unk_0.unk_8 = z & 0xFFF;
    }
    for ( i = 1; i < D_800D2E68; i++ ) {
        game->unk_E4[game->unk_8.unk_0[i]].unk_0.unk_0 = rec->unk_0.unk_0;
        game->unk_E4[game->unk_8.unk_0[i]].unk_0.unk_4 = rec->unk_0.unk_4;
        game->unk_E4[game->unk_8.unk_0[i]].unk_0.unk_8 = rec->unk_0.unk_8;
        game->unk_E4[game->unk_8.unk_0[i]].unk_0.unk_C = rec->unk_0.unk_C;
        game->unk_E4[game->unk_8.unk_0[i]].unk_0.unk_20 = rec->unk_0.unk_20;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800356FC);
#endif

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800365D8);
#ifdef NON_MATCHING
// Register wall (9 words): x + mx gets $a1 and the screen width $a0 where retail has them the
// other way round; everything else matches. The permuter's exact states (52, all alike) split the
// right-edge clamp into "x = D_800D2E88[2]; x -= D_800D3064;" while the z clamp stays one
// statement: a temp-split (decomp-code-rules section F), so not taken. The control family's
// exact states (46) instead wrap one statement near the x clamp in "do { } while (0)" -- the
// section F pointer to a macro; which macro is open.
// Sweep 2 (2026-12-02): the x clamp's third test split like the z clamp's (D_8012D108.unk_1C first,
// then the direction test, each with x = nx): worse (670 against 55); x + mx at its uses and the
// edge test as D_800D2E88[2] - D_800D3064 < nx: worse. Permuter control 5 minutes: 16 exact states,
// each either the split right-edge clamp or a do { } while ( 0 ) around one x = nx (the clamp's
// third arm or the unk_1C arm of the D_800D2FB4 branch): x needs one more weighted reference, as in
// 33EE8 func_8004A45C (closed by an assignment in two arms); no such natural arm found here yet
// Lane perm-19 (decl and temps, 30 min each): 13 exact states, all the same right-edge split
// (x = D_800D2E88[2]; x -= D_800D3064; or x = D_800D3064; x = D_800D2E88[2] - x;) or
// nx = x; nx += mx; -- nothing new
// Lane 69: the clamp arms' statement order, D_800D2E88[2] < nx + w, nx > D_800D2E88[2] - w, z/x
// order in the unk_1C arm: none closer (US-only residue; EU stays exact with the base)
/*
================
func_800365D8
================
*/
void func_800365D8( unkGame_t *game, s32 *dx, s32 *dz )
{
    unk80120280_t *rec;
    s32 mx;
    s32 mz;
    s32 x;
    s32 z;
    s32 nx;
    s32 nz;
    s32 shift;
    s32 mask;
    s32 i;

    if ( D_8012D108.unk_1C != 0 ) {
        D_8012D108.unk_1C--;
        D_8012D108.unk_60 += D_8012D108.unk_14;
        D_8012D108.unk_64 += D_8012D108.unk_18;
        mx = D_8012D108.unk_60 / 16;
        mz = D_8012D108.unk_64 / 16;
    } else {
        mx = *dx;
        mz = *dz;
        D_8012D108.unk_14 = 0;
        D_8012D108.unk_18 = 0;
        D_8012D108.unk_60 = 0;
        D_8012D108.unk_64 = 0;
    }
    rec = game->unk_410->unk_24;
    x = rec->unk_C;
    z = rec->unk_10;
    nx = x + mx;
    nz = z + mz;
    if ( D_800D2FB4 == 0 ) {
        if ( nx < D_800D2E88[0] ) {
            mx = 0;
            x = D_800D2E88[0];
        } else if ( nx + D_800D3064 > D_800D2E88[2] ) {
            mx = 0;
            x = D_800D2E88[2] - D_800D3064;
        } else if ( D_8012D108.unk_1C != 0 || ( game->unk_410->unk_28.unk_26.vx < 0 && mx < 0 )
                    || ( game->unk_410->unk_28.unk_26.vx > 0 && mx > 0 ) ) {
            x = nx;
        } else {
            mx = 0;
        }
        if ( nz < D_800D2E88[1] ) {
            mz = 0;
            z = D_800D2E88[1];
        } else if ( nz + D_800D3066 > D_800D2E88[3] ) {
            mz = 0;
            z = D_800D2E88[3] - D_800D3066;
        } else if ( D_8012D108.unk_1C != 0 ) {
            z = nz;
        } else if ( ( game->unk_410->unk_28.unk_26.vy < 16 && mz < 0 )
                    || ( game->unk_410->unk_28.unk_26.vy > 16 && mz > 0 ) ) {
            z = nz;
        } else {
            mz = 0;
        }
    } else if ( D_8012D108.unk_1C != 0 ) {
        x = nx;
        z = nz;
    } else {
        if ( ( game->unk_410->unk_28.unk_26.vx < 0 && *dx < 0 )
             || ( game->unk_410->unk_28.unk_26.vx > 0 && *dx > 0 ) ) {
            x = nx;
        } else {
            mx = 0;
        }
        if ( D_800D2FB4 & 0x80 ) {
            if ( ( game->unk_410->unk_28.unk_26.vy < 48 && mz < 0 )
                 || ( game->unk_410->unk_28.unk_26.vy > 48 && mz > 0 ) ) {
                z = nz;
            } else {
                mz = 0;
            }
        } else if ( ( game->unk_410->unk_28.unk_26.vy < 16 && mz < 0 )
                    || ( game->unk_410->unk_28.unk_26.vy > 16 && mz > 0 ) ) {
            z = nz;
        } else {
            mz = 0;
        }
    }

    rec = D_80120280;
    for ( i = 0; i < 2; i++, rec++ ) {
        if ( !( rec->unk_0 & 0x80000000 ) ) {
            continue;
        }
        if ( rec == game->unk_410->unk_24 ) {
            if ( x != rec->unk_C || z != rec->unk_10 ) {
                rec->unk_C = x;
                rec->unk_10 = z;
                func_80026980( 12 );
            }
            continue;
        }
        rec->unk_56 += mx * 16;
        rec->unk_58 += mz * 16;
        if ( rec->unk_5A != 0 ) {
            rec->unk_56 += rec->unk_5A;
        }
        if ( rec->unk_5C != 0 ) {
            rec->unk_58 += rec->unk_5C;
        }
        shift = ABS( rec->unk_4F );
        if ( rec->unk_4F > 0 ) {
            rec->unk_C += ( rec->unk_56 << shift ) >> 4;
            rec->unk_10 += ( rec->unk_58 << shift ) >> 4;
            rec->unk_56 &= 0xF;
            rec->unk_58 &= 0xF;
        } else if ( rec->unk_4F < 0 ) {
            rec->unk_C += ( rec->unk_56 >> shift ) >> 4;
            rec->unk_10 += ( rec->unk_58 >> shift ) >> 4;
            mask = ( 16 << shift ) - 1;
            rec->unk_56 &= mask;
            rec->unk_58 &= mask;
        } else {
            rec->unk_C = x;
            rec->unk_10 = z;
        }
        if ( rec->unk_5A != 0 || rec->unk_5C != 0 ) {
            func_80026980( 12 );
        }
    }
    *dx = mx;
    *dz = mz;
    if ( D_80120240.unk_1C.half.unk_0 | D_80120240.unk_20.half.unk_0 ) {
        func_80026980( 0x30 );
    }
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80036AFC);
#ifdef NON_MATCHING
// NON_MATCHING (46 of 617 words, with the loose D_800D2E0A of decision N): only pl and x trade
// $s4/$s5. Cause (cc1 -dl, global-alloc priority floor_log2(refs) * refs / live length): pl has
// 26 refs over 456 insns (0.228), x 21 over 355 (0.237), so x is allocated first; retail needs one
// more weighted ref on pl or one less on x. Lane 46: the permuter (decl, temps; 15 min each)
// gets there only with fake code (a do { } while ( 0 ) round the three calls after the move, or
// the dash block duplicated under a test). Lane N: the call to func_800356FC in both arms of the
// D_800D2DFC test (31 refs) puts pl in $s4, but the calls no longer share &pl->unk_4/&pl->unk_8 in
// $s1/$s0 (129 words). Also tried: declaration orders, tx/tz order, the stores to pos/pl chained
// (also as one expression), pos before pl, x/z loaded inside the walk test, x/z folded into tx/tz,
// dir by if/else, the slope move as two statements
// Lane near-55 (make why) confirms: x 21/355 (2366) before pl 26/456 (2280); no new spelling
/*
================
func_80036AFC

Moves the party leader for the frame: by the D_8012CCD8 counters on attribute 0x40000 ground
(or the debug walk), else by its speed in its direction (plus the dash) and the screen push
D_800D25FA/D_800D25FC; down a slope (func_80043E34) it slides, and walking into a wall it
side-steps round a corner. Then the step goes to func_800356FC and func_800365D8, and with flag
0x1000 the leader stops on the D_8011FB08 place
================
*/
s32 func_80036AFC( unkGame_t *game, s32 v, s32 walk )
{
    unk801341E8_t   *pl;
    unk80133EBC_t   *pos;
    s32             x;
    s32             z;
    s32             i;
    s32             slope;
    s32             dir;
    s32             side;
    s32             tx;
    s32             tz;
    s32             hit[4];
    s32             dx;
    s32             dz;

    pl = game->unk_410;
    pos = game->unk_408;
    if ( D_800D2C50 & 0x40000000 ) {
        return v;
    }
    x = pos->unk_0.unk_10;
    z = pos->unk_0.unk_14;
    if ( walk != 0 || D_800D25FA != 0 || D_800D25FC != 0 ) {
        if ( ( pl->unk_12 != 0 && pl->unk_14E == 1 ) || D_80117A34 != 0 ) {
            for ( i = 0; i < 24; i++ ) {
                if ( D_8012CCD8[i] != 0 ) {
                    x += rsin( i / 3 << 9 ) * D_8012CCD8[i] >> 8;
                    z += rcos( i / 3 << 9 ) * D_8012CCD8[i] >> 8;
                }
            }
        } else {
            if ( walk != 0 ) {
                x += rsin( (s16)( pl->unk_0 / 3 ) << 9 ) * pos->unk_0.unk_24 >> 8;
                z += rcos( (s16)( pl->unk_0 / 3 ) << 9 ) * pos->unk_0.unk_24 >> 8;
                if ( pl->unk_58.unk_4 > 0 ) {
                    x += rsin( (s16)( pl->unk_58.unk_6 / 3 ) << 9 ) * pl->unk_58.unk_4 >> 8;
                    z += rcos( (s16)( pl->unk_58.unk_6 / 3 ) << 9 ) * pl->unk_58.unk_4 >> 8;
                }
            }
            x += D_800D25FA << 12;
            z -= D_800D25FC << 12;
            tx = x / 4096;
            tz = -z / 4096;
            if ( !func_8002FF34() ) {
                if ( D_800D2D9C[2] == 0 && ( pos->unk_0.unk_0 & 0x4 ) && pl->unk_E0 == 0
                     && ( slope = func_80043E34( &pos->unk_0, &tx, &tz ) ) >= 0 ) {
                    if ( slope == 99 ) {
                        if ( func_80033358( game ) ) {
                            func_80033134( game, 1, 1, 1 );
                        }
                        x = pos->unk_0.unk_10;
                        z = pos->unk_0.unk_14;
                    } else {
                        dir = slope;
                        if ( pl->unk_0 != pl->unk_58.unk_6 ) {
                            dir = pl->unk_58.unk_6;
                        }
                        x = pos->unk_0.unk_10 + ( rsin( slope / 3 << 9 ) * pos->unk_0.unk_24 >> 8 );
                        z = pos->unk_0.unk_14 + ( rcos( slope / 3 << 9 ) * pos->unk_0.unk_24 >> 8 );
                        if ( pl->unk_58.unk_4 > 0 ) {
                            x += rsin( dir / 3 << 9 ) * pl->unk_58.unk_4 >> 8;
                            z += rcos( dir / 3 << 9 ) * pl->unk_58.unk_4 >> 8;
                        }
                    }
                } else if ( walk != 0 ) {
                    if ( pl->unk_0 == 0 ) {
                        tz -= 8;
                        hit[0] = func_80042D68( &pos->unk_0, tx - 7, tz );
                        hit[1] = func_80042D68( &pos->unk_0, tx, tz );
                        hit[2] = func_80042D68( &pos->unk_0, tx + 7, tz );
                    } else if ( pl->unk_0 == 12 ) {
                        tz += 8;
                        hit[0] = func_80042D68( &pos->unk_0, tx - 7, tz );
                        hit[1] = func_80042D68( &pos->unk_0, tx, tz );
                        hit[2] = func_80042D68( &pos->unk_0, tx + 7, tz );
                    } else if ( pl->unk_0 == 6 ) {
                        tx += 8;
                        hit[0] = func_80042D68( &pos->unk_0, tx, tz - 7 );
                        hit[1] = func_80042D68( &pos->unk_0, tx, tz );
                        hit[2] = func_80042D68( &pos->unk_0, tx, tz + 7 );
                    } else if ( pl->unk_0 == 18 ) {
                        tx -= 8;
                        hit[0] = func_80042D68( &pos->unk_0, tx, tz - 7 );
                        hit[1] = func_80042D68( &pos->unk_0, tx, tz );
                        hit[2] = func_80042D68( &pos->unk_0, tx, tz + 7 );
                    }
                    hit[3] = hit[0] | hit[1] | hit[2];
                    if ( hit[3] == 7 && !( D_800D2C50 & 0x2 ) && ( pos->unk_0.unk_0 & 0x4 ) ) {
                        side = -1;
                        if ( pl->unk_0 == 0 || pl->unk_0 == 12 ) {
                            if ( func_80042D68( &pos->unk_0, tx - 8, tz ) == 0 ) {
                                if ( ( ( pos->unk_0.unk_4 & 7 ) >= 1 && ( pos->unk_0.unk_4 & 7 ) <= 6 )
                                     || func_80042D68( &pos->unk_0, tx - 1, tz ) == 0 ) {
                                    side = 18;
                                }
                            } else if ( func_80042D68( &pos->unk_0, tx + 8, tz ) == 0 ) {
                                if ( ( ( pos->unk_0.unk_4 & 7 ) >= 1 && ( pos->unk_0.unk_4 & 7 ) <= 6 )
                                     || func_80042D68( &pos->unk_0, tx, tz ) == 0 ) {
                                    side = 6;
                                }
                            }
                        } else if ( pl->unk_0 == 6 || pl->unk_0 == 18 ) {
                            if ( func_80042D68( &pos->unk_0, tx, tz - 8 ) == 0 ) {
                                if ( ( ( pos->unk_0.unk_8 & 7 ) >= 1 && ( pos->unk_0.unk_8 & 7 ) <= 6 )
                                     || func_80042D68( &pos->unk_0, tx, tz - 1 ) == 0 ) {
                                    side = 0;
                                }
                            } else if ( func_80042D68( &pos->unk_0, tx, tz + 8 ) == 0 ) {
                                if ( ( ( pos->unk_0.unk_8 & 7 ) >= 1 && ( pos->unk_0.unk_8 & 7 ) <= 6 )
                                     || func_80042D68( &pos->unk_0, tx, tz ) == 0 ) {
                                    side = 12;
                                }
                            }
                        }
                        if ( side >= 0 ) {
                            x = pos->unk_0.unk_10 + ( rsin( side / 3 << 9 ) * 512 >> 8 );
                            z = pos->unk_0.unk_14 + ( rcos( side / 3 << 9 ) * 512 >> 8 );
                        }
                    }
                }
            }
        }
        pos->unk_0.unk_10 = x;
        pl->unk_4 = x / 4096;
        pos->unk_0.unk_14 = z;
        pl->unk_8 = -z / 4096;
        pos->unk_0.unk_10 %= 4096;
        pos->unk_0.unk_14 %= 4096;
    }
    if ( pos->unk_0.unk_0 & 0x1000 ) {
        if ( D_8011FB08.unk_8 != 0 ) {
            dx = pos->unk_0.unk_4 - D_8011FB08.unk_8;
        }
        if ( D_8011FB08.unk_A != 0 ) {
            dz = pos->unk_0.unk_8 - D_8011FB08.unk_A;
        }
    }
    if ( pl->unk_14A.unk_2 == 6 && D_800D2F18 == 2 && !( D_800D2C50 & 0x60000006 ) ) {
        pl->unk_4 = D_800D2DFC;
        pl->unk_8 = D_800D2E0A;
    }
    func_800356FC( game, v, pl->unk_0, &pl->unk_4, &pl->unk_8, walk );
    func_800659B0();
    func_80046908();
    func_800365D8( game, &pl->unk_4, &pl->unk_8 );
    if ( pos->unk_0.unk_0 & 0x1000 ) {
        if ( D_8011FB08.unk_8 != 0 ) {
            if ( dx * ( pos->unk_0.unk_4 - D_8011FB08.unk_8 ) <= 0 ) {
                pos->unk_0.unk_4 = D_8011FB08.unk_8;
                D_8011FB08.unk_8 = 0;
            }
        } else {
            pos->unk_0.unk_4 = D_8011FB08.unk_C;
        }
        if ( D_8011FB08.unk_A != 0 ) {
            if ( dz * ( pos->unk_0.unk_8 - D_8011FB08.unk_A ) <= 0 ) {
                pos->unk_0.unk_8 = D_8011FB08.unk_A;
                D_8011FB08.unk_A = 0;
            }
        } else {
            pos->unk_0.unk_8 = D_8011FB08.unk_E;
        }
    }
    return v;
}
#endif

/*
================
func_800374A0

The player's frame on the field, v the pad. Keeps the field music playing (0x40002, or the
player's unk_14E on an actor), and does nothing more while system flag 0x20000000 holds the
view (D_801136AC entry 13). Otherwise clears the frame's step and, with flag 0x4, takes it
from func_800365D8; else runs the turn (a scripted leader through func_80031188 or
func_80031010), the ground under the leader, the input and the chain of steps, the walk
(func_80036AFC) and the carried actor, decides whether the windows may show (D_800D2D8C, after
30 frames), and starts the records of the player's unk_10 flags. Then places the player's
animation and D_800E1110 on the screen as func_80040140 does, marks the leader inside the
D_8012D288 windows, adds the script's push D_8012D108.unk_60 to the step and keeps the last 16
places of the leader

What the bytes fix: D_800E1110 is placed through a pointer (its stores are absolute and the
+ 5 reads the word back; with the global named there GCC keeps its address in a register and
forwards the value); each placement has its own scale and row (shared ones change the
schedule and the registers), as have the party test and the window tests; kind is set to -1
inside the unk_10 block (before it, the leader's height loads after its direction); and the
chain passes &walk to every step, also to those that read two arguments
================
*/
s32 func_800374A0( s32 v )
{
    unkGame_t       *game;
    unkActorBody_t  *body;
    unk8012F9F8_t   *move;
    unk801341E8_t   *pl;
    unkCharacter_t  *ch;
    unkActorAnim_t  *anim;
    s32             walk;
    s32             n;
    s32             found;
    s32             flags;
    s32             i;
    s32             id;
    s32             kind;
    s32             res;
    s32             entry;
    s32             x;
    s32             z;
    s32             y;
    s32             dir;
    s32             layer;
    s32             div;
    s32             scale;
    s32             scale1;
    s32             scale2;
    s32             row;
    s32             row1;
    s32             row2;
    s16             sx;
    s16             sy;
    s32             wx;
    s32             wz;

    game = &D_80133DD8;
    body = &D_80133DD8.unk_408->unk_0;
    move = D_80133DD8.unk_40C;
    pl = D_80133DD8.unk_410;
    anim = &D_800E1110;
    walk = 0;
    if ( !( D_800D2C50 & 0x40000000 ) && D_80133DD8.unk_6 == 0 && D_800D2D18 == 0x40FFF ) {
        n = 2;
        if ( pl->unk_12 ) {
            n = pl->unk_14E;
        }
        id = n | 0x40000;
        if ( id != func_80063090() ) {
            func_80063B00( id );
        }
    }
    if ( ( D_800D2C50 & 0x20000000 ) && D_801136AC[D_800D2C84] == 13 ) {
        return v;
    }
    pl->unk_4 = pl->unk_8 = 0;
    D_800D25FA = D_800D25FC = 0;
    if ( D_800D2C50 & 0x4 ) {
        func_800365D8( game, &pl->unk_4, &pl->unk_8 );
    } else {
        if ( !( D_800D2C50 & 0x40000000 ) ) {
            found = 0;
            for ( i = 0; i < D_800D2E68; i++ ) {
                found |= D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[i]].unk_1 & 0x2;
            }
            if ( found ) {
                func_800350A8( &D_80133DD8, -1 );
            } else {
                func_80035120( &D_80133DD8 );
            }
        }
        if ( body->unk_0 & 0x100 ) {
            if ( body->unk_0 & 0x1000 ) {
                v = func_80031188( game, v );
            } else {
                v = func_80031010( game, v );
            }
        } else {
            if ( body->unk_22 >= 0 ) {
                body->unk_20 = game->unk_410->unk_0 = body->unk_22;
            }
            body->unk_22 = -1;
        }
        func_80043024( game, 0, 1 );
        if ( ( pl->unk_24->unk_24[pl->unk_20].unk_6 & 0x6000 ) == 0x6000 ) {
            pl->unk_28.unk_16 |= 0x800;
        } else {
            pl->unk_28.unk_16 &= ~0x800;
        }
        if ( D_800D2C50 == 0 || ( body->unk_0 & 0x100 ) ) {
            v = func_800313FC( game, v, &walk );
            if ( ( body->unk_0 & 0x1100 ) == 0x100 && *move->unk_4 == 0xFF ) {
                body->unk_0 &= ~0x100;
                if ( D_800D2FB4 ) {
                    body->unk_24 = pl->unk_12 ? D_800D2D4E * 2 : D_800D2D4E;
                }
            }
        }
        if ( !( D_800D2C50 & 0x60000004 ) ) {
            if ( D_800D2C50 & 0x2 ) {
                v = 0;
            }
            ch = &game->unk_14[game->unk_8.unk_0[0]];
            if ( D_800D2D44 ) {
                func_8004AA90( game, ch->unk_2F[ch->unk_0] );
                v = 0;
                walk = 0;
            }
            if ( ( v & 0x100000 ) && pl->unk_E0 == 0
                 && ( D_80117A34 == 0 || func_80030FE0() == 0 ) && D_8010DFB8.unk_D4 == 0 ) {
                func_800335C4( game );
                v = 0;
                walk = 0;
                D_800D2D44 = 1;
            }
            v = func_80031E64( game, v, &walk );
            v = func_8004AB98( game, v, &walk );
            v = func_800329B8( game, v, &walk );
            v = func_800333DC( game, v, &walk );
            v = func_80033600( game, v, &walk );
            v = func_800338E8( game, v, &walk );
            v = func_80033BEC( game, v, &walk );
            v = func_80033D0C( game, v, &walk );
            v = func_8003406C( game, v, &walk );
            v = func_80034104( game, v, &walk );
            v = func_800345AC( game, v, &walk );
            v = func_800345E4( game, v, &walk );
            v = func_800346DC( game, v, &walk );
            v = func_800349A4( game, v, &walk );
            v = func_80034E3C( game, v, &walk );
            v = func_80035150( game, v, &walk );
            v = func_80035238( game, v, &walk );
        }
        if ( !( D_800D2C50 & 0x40000004 ) ) {
            func_80038DF4( game, v, walk );
        }
        v = func_80036AFC( game, v, walk );
        v = func_8003214C( game, v, &walk );
        func_80044F88( body );
        D_800D2D8C = D_8012D108.unk_28->unk_9 && walk == 0 && pl->unk_58.unk_0 == 0
                     && pl->unk_14A.unk_0 == 0 && D_8012D0B0.unk_0 == 0
                     && !( D_800D2C50 & 0x40000006 );
        if ( ( D_800D2C50 & 0x2 ) && D_800D2DC0 ) {
            D_800D2D8C = 1;
        }
        if ( ( D_800D2C50 & 0x20000000 ) && D_801136AC[D_800D2C84] == 13 ) {
            D_800D2D8C = 0;
        }
        if ( D_800D2D8C ) {
            if ( D_800D2D4C ) {
                D_800D2D8C = 0;
                if ( !( D_800D2C50 & 0x60000004 ) ) {
                    D_800D2D4C--;
                    if ( D_800D2D4C == 0 && ( D_80120280[1].unk_0 & 0x30000 ) ) {
                        func_8002A488( &D_80120280[1] );
                    }
                }
            }
        } else {
            D_800D2D4C = 30;
        }
        if ( !( D_800D2C50 & 0x60000004 ) ) {
            if ( ( D_80133DD8.unk_408->unk_0.unk_0 & 0x1 ) && pl->unk_74.unk_0 == 0
                 && !( D_80133DD8.unk_408->unk_0.unk_0 & 0x80 ) && func_80040024()
                 && VSYNC_EVERY( 7 ) ) {
                func_800426A0( 5, 0x25A, ( ( D_801322B8.unk_0 & 0xF ) >> 3 ) + 7, body->unk_4,
                               body->unk_8, body->unk_C, body->unk_20, body->unk_26, -1 );
            }
            if ( pl->unk_10 ) {
                kind = -1;
                flags = pl->unk_10;
                x = body->unk_4;
                z = body->unk_8;
                y = body->unk_C;
                dir = body->unk_20;
                layer = body->unk_26;
                if ( flags & 0x1 ) {
                    kind = 2;
                    res = 0x25A;
                    entry = 1;
                    if ( pl->unk_74.unk_0 ) {
                        dir = -1;
                    }
                }
                if ( flags & 0x2 ) {
                    kind = 8;
                    res = 0x190;
                    entry = 0x56;
                }
                if ( flags & 0x4 ) {
                    res = 0x190;
                    layer = 0;
                    y = 0;
                    if ( pl->unk_14 == 0x4000 || pl->unk_14 == 0x5000 ) {
                        kind = 7;
                        entry = 0x58;
                    } else {
                        kind = 6;
                        entry = 0x57;
                    }
                }
                if ( flags & 0x8 ) {
                    res = 0x190;
                    layer = 0;
                    y = 0;
                    if ( pl->unk_14 == 0x4000 || pl->unk_14 == 0x5000 ) {
                        kind = 9;
                        entry = 0x58;
                    } else {
                        kind = 9;
                        entry = 0x57;
                    }
                }
                if ( flags & 0x10 ) {
                    kind = 10;
                    res = 0x25A;
                    entry = 0x2E;
                }
                if ( flags & 0x20 ) {
                    kind = 11;
                    res = 0x25A;
                    entry = 0x2E;
                }
                if ( ( flags & 0x40 ) && func_80042870( 12 ) == 0 ) {
                    kind = 12;
                    res = 0x25A;
                    entry = 0x11;
                }
                if ( flags & 0x80 ) {
                    kind = 10;
                    res = 0x25A;
                    entry = 0x2E;
                }
                if ( flags & 0x100 ) {
                    kind = 11;
                    res = 0x25A;
                    entry = 0x2E;
                }
                if ( kind >= 0 ) {
                    func_800426A0( kind, res, entry, x, z, y, dir, layer, -1 );
                }
            }
        }
    }
    if ( pl->unk_28.unk_16 & 0x2 ) {
        if ( D_800D2FB4 ) {
            sx = ( ( ( body->unk_4 - pl->unk_24->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
        } else {
            sx = ( body->unk_4 - pl->unk_24->unk_C - D_800D3064 / 2 ) * D_800D2C48;
        }
        pl->unk_28.unk_26.vx = sx;
        scale = D_800D2C4C;
        if ( D_800D2FB4 ) {
            if ( D_800D2FB4 & 0x80 ) {
                row = ( ( body->unk_8 - pl->unk_24->unk_10 ) & 0xFFF )
                      * ( 0x400 / D_800D3058 ) / 16;
                sy = ( -rsin( 0x400 - row ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
            } else {
                sy = ( ( ( body->unk_8 - pl->unk_24->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale;
            }
        } else {
            sy = ( body->unk_8 - pl->unk_24->unk_10 - D_800D3066 / 2 ) * scale;
        }
        pl->unk_28.unk_26.vy = sy;
    } else {
        // R36: times and divided by the same scale, as retail (one load, mult, then div)
        div = D_800D2C48;
        if ( D_800D2FB4 ) {
            pl->unk_28.unk_26.vx = ( ( ( body->unk_4 - pl->unk_24->unk_C ) & 0xFFF )
                                     - D_800D3064 / 2 ) * div / div;
        } else {
            pl->unk_28.unk_26.vx = ( body->unk_4 - pl->unk_24->unk_C - D_800D3064 / 2 ) * div / div;
        }
        scale1 = D_800D2C4C;
        if ( D_800D2FB4 ) {
            if ( D_800D2FB4 & 0x80 ) {
                row1 = ( ( body->unk_8 - pl->unk_24->unk_10 ) & 0xFFF )
                       * ( 0x400 / D_800D3058 ) / 16;
                sy = ( -rsin( 0x400 - row1 ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale1;
            } else {
                sy = ( ( ( body->unk_8 - pl->unk_24->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale1;
            }
        } else {
            sy = ( body->unk_8 - pl->unk_24->unk_10 - D_800D3066 / 2 ) * scale1;
        }
        pl->unk_28.unk_26.vy = sy;
    }
    if ( D_800D2FB4 ) {
        sx = ( ( ( body->unk_4 - pl->unk_24->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
    } else {
        sx = ( body->unk_4 - pl->unk_24->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    }
    anim->unk_26.vx = sx;
    scale2 = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            row2 = ( ( body->unk_8 - pl->unk_24->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - row2 ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale2;
        } else {
            sy = ( ( ( body->unk_8 - pl->unk_24->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale2;
        }
    } else {
        sy = ( body->unk_8 - pl->unk_24->unk_10 - D_800D3066 / 2 ) * scale2;
    }
    anim->unk_26.vy = sy;
    if ( D_800D2EE8 ) {
        D_800E1110.unk_26.vy += 5;
    }
    body->unk_0 &= ~0x30000;
    pl->unk_28.unk_16 &= 0x3FFF;
    D_800E1110.unk_16 &= 0x3FFF;
    if ( D_800D2D8C ) {
        if ( D_80120280[1].unk_0 & 0x10000 ) {
            wx = body->unk_4 - D_8012D288[0].unk_0 * 16 + D_8012D288[0].unk_8 - D_800D3064 / 2;
            wz = body->unk_8 - D_8012D288[0].unk_2 * 16 - 8 + D_8012D288[0].unk_A - D_800D3066 / 2;
            if ( D_800D2FE6 < wx && wx < D_800D2FF0 && D_800D2FF2 < wz && wz < D_800D2FFA ) {
                body->unk_0 |= 0x10000;
                pl->unk_28.unk_16 |= 0x4000;
                D_800E1110.unk_16 |= 0x4000;
            }
        }
        if ( D_80120280[1].unk_0 & 0x20000 ) {
            wx = body->unk_4 - D_8012D288[1].unk_0 * 16 + D_8012D288[1].unk_8 - D_800D3064 / 2;
            wz = body->unk_8 - D_8012D288[1].unk_2 * 16 - 8 + D_8012D288[1].unk_A - D_800D3066 / 2;
            if ( D_800D2FF8 < wx && wx < D_800D2FFC && D_800D2FFE < wz && wz < D_800D3008 ) {
                body->unk_0 |= 0x20000;
                pl->unk_28.unk_16 |= 0x8000;
                D_800E1110.unk_16 |= 0x8000;
            }
        }
    }
    pl->unk_4 += D_8012D108.unk_60 / 16;
    pl->unk_8 += D_8012D108.unk_64 / 16;
    if ( D_8012D108.unk_1C ) {
        D_8012D108.unk_60 %= 16;
        D_8012D108.unk_64 %= 16;
    }
    if ( !( D_800D2C50 & 0x60000004 ) ) {
        for ( i = 0; i < 15; i++ ) {
            D_8012DA28[i] = D_8012DA28[i + 1];
            D_8012DA68[i] = D_8012DA68[i + 1];
        }
        D_8012DA28[i] = body->unk_4;
        D_8012DA68[i] = body->unk_8;
    }
    return v;
}

/*
================
func_80038778
================
*/
s32 func_80038778( s32 v )
{
    s32 ret;

    D_800D2F04 = SetSp( 0x1F8003C0 );
    ret = func_800374A0( v );
    SetSp( D_800D2F04 );
    return ret;
}

/*
================
func_800387CC

The field's frame: the view, the records (func_800427B8), then the player's animation (scaled by
D_8012F9F8 while the leader has flag 0x80 or 0x40) and the two .bss animations D_800E1110 and
D_800E05C0; with leader flags 0x10000 and 0x20000 the D_8012D288 windows follow the leader
================
*/
// guess: ot and buf unused: the body reads neither, and func_80038D70 passes them
void func_800387CC( u_long **ot, s32 buf )
{
    unkGame_t       *game;
    unk801341E8_t   *pl;
    s32             draw;
    s32             y;
    // R36: declared, unused; EU (cdk) keeps the same 0x50 (make eucheck: mixed, EU's part)
    unk8012CD38_t   view;

    game = &D_80133DD8;
    func_8002175C( &D_8012CD38 );
    D_800D2CE0 = ( D_800D2C50 & 0x60000104 ) == 0;
    func_800427B8();
    pl = game->unk_410;
    func_80021644( &D_8012CD38 );
    if ( !( game->unk_408->unk_0.unk_0 & 1 ) ) {
        return;
    }
    if ( D_800D2C50 & 0x20000004 ) {
        pl->unk_28.unk_18++;
    }
    pl->unk_28.unk_1D = D_800E05C0.unk_1D = game->unk_408->unk_0.unk_26;
    D_800E1110.unk_1D = pl->unk_12 == 0 ? game->unk_408->unk_0.unk_26 : 0;
    draw = !( pl->unk_28.unk_16 & 0x4 ) || pl->unk_28.unk_22 < 0xC0;
    if ( draw && pl->unk_148 != 0 && !( D_800D2C50 & 0x60000004 ) ) {
        pl->unk_148--;
        if ( !( D_80120240.unk_1C.half.unk_0 | D_80120240.unk_20.half.unk_0 )
             && ( pl->unk_148 & 1 ) ) {
            draw = 0;
        }
    }
    if ( game->unk_408->unk_0.unk_0 & 0x10000 ) {
        D_8012D288[0].unk_C = D_8012D288[0].unk_8
                              + ( game->unk_408->unk_0.unk_4 - D_8012D288[0].unk_0 * 16 )
                              - D_800D3064 / 2;
        D_8012D288[0].unk_E = game->unk_408->unk_0.unk_8 - D_8012D288[0].unk_2 * 16 - 8
                              + D_8012D288[0].unk_A - D_800D3066 / 2;
    }
    if ( game->unk_408->unk_0.unk_0 & 0x20000 ) {
        D_8012D288[1].unk_C = D_8012D288[1].unk_8
                              + ( game->unk_408->unk_0.unk_4 - D_8012D288[1].unk_0 * 16 )
                              - D_800D3064 / 2;
        D_8012D288[1].unk_E = game->unk_408->unk_0.unk_8 - D_8012D288[1].unk_2 * 16 - 8
                              + D_8012D288[1].unk_A - D_800D3066 / 2;
    }
    if ( draw ) {
        y = game->unk_408->unk_0.unk_C >> 5;
        if ( game->unk_408->unk_0.unk_0 & 0x80 ) {
            pl->unk_FC = *pl->unk_24->unk_4;
            pl->unk_FC.unk_1C.vx = game->unk_40C->unk_1A;
            pl->unk_FC.unk_1C.vy = game->unk_40C->unk_1C;
            func_8002C0F8( &pl->unk_28, y, game->unk_40C->unk_18 ? 0x1FA : 0x1F8,
                           &pl->unk_FC );
        } else if ( game->unk_408->unk_0.unk_0 & 0x40 ) {
            pl->unk_FC = *pl->unk_24->unk_4;
            pl->unk_FC.unk_1C.vx = game->unk_40C->unk_C.unk_4;
            pl->unk_FC.unk_1C.vy = game->unk_40C->unk_C.unk_8;
            func_8002C0F8( &pl->unk_28, y, -1, &pl->unk_FC );
        } else {
            func_8002C0F8( &pl->unk_28, y, -1, pl->unk_24->unk_4 );
        }
    }
    if ( ( pl->unk_12 == 0 && !( game->unk_408->unk_0.unk_0 & 0x80 )
           && ( pl->unk_E0 == 0 || pl->unk_E0 == 3 || pl->unk_E0 == 4 )
           && !( pl->unk_18 & 0x80000 ) )
         || ( pl->unk_12 != 0 && pl->unk_14E == 1 ) ) {
        if ( game->unk_408->unk_0.unk_0 & 0x40 ) {
            func_8002C0F8( &D_800E1110, 0, -1, &pl->unk_FC );
        } else {
            func_8002C0F8( &D_800E1110, 0, -1, pl->unk_24->unk_4 );
        }
    }
    if ( pl->unk_60.unk_0 != 0 && pl->unk_60.unk_2 >= 2
         && !( game->unk_408->unk_0.unk_0 & 0x80 ) ) {
        func_8002C0F8( &D_800E05C0, 0, -1, pl->unk_24->unk_4 );
    }
}

/*
================
func_80038D70

Unless system flag 0x40000000 or 0x100 is set: func_800387CC on the scratchpad stack, then
func_80066BBC into main()'s OTs ot of buffer buf
================
*/
void func_80038D70( u_long **ot, s32 buf )
{
    if ( !( D_800D2C50 & 0x40000100 ) ) {
        D_800D2F04 = SetSp( 0x1F8003C0 );
        func_800387CC( ot, buf );
        SetSp( D_800D2F04 );
        func_80066BBC( ot, buf );
    }
}
