// 2D704.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

// this unit's .sdata
s32 D_800D261C = 0;

s32 D_800D2DCC;                     /* .sbss commons: this unit reaches them through $gp */
s32 D_800D2CBC;
s32 D_800D2E20;
s32 D_800D2E4C;
s32 D_800D2F8C;
s32 D_800D305C;
s32 D_800D3060;

/*
================
func_8003E324

Frees the D_8012DEA8 records (with keep > 0, not those of kinds 12, 13 and 15), clears
D_800D2F8C, D_800D2E20, D_800D2E4C and D_800D2DCC, sets D_800D2CBC and runs func_8004A9F8
================
*/
void func_8003E324( s32 keep )
{
    unk8012DEA8_t *rec;
    s32 i;

    D_800D2F8C = 0;
    for ( i = 0, rec = D_8012DEA8; i < 40; i++, rec++ ) {
        if ( keep <= 0 || ( rec->unk_60 != 12 && rec->unk_60 != 13 && rec->unk_60 != 15 ) ) {
            rec->unk_60 = 0;
        }
    }
    D_800D2E20 = 0;
    D_800D2E4C = 0;
    D_800D2DCC = 0;
    D_800D2CBC = 1;
    func_8004A9F8();
}

/*
================
func_8003E3A8

Record i of D_8012DEA8
================
*/
unk8012DEA8_t *func_8003E3A8( s32 i )
{
    return &D_8012DEA8[i];
}

/*
================
func_8003E3BC

Init handler (D_800C7EA4): starts the record's animation id at entry arg2 (flags 0x200 for
kind 20); a record tied to an actor (unk_7C) with actor flag 0x100000 runs the actor's script
of kind unk_4->unk_A (func_800500F4), unless D_8010E160 is clear and a script runs already
================
*/
void func_8003E3BC( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    UnkActor_8003ADE8 *actor;

    rec->unk_64 = 0;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, rec->unk_60 == 20 ? 0x200 : 0, 1 );
    rec->unk_0.unk_1D = rec->unk_30.unk_26;
    if ( rec->unk_7C >= 0 ) {
        actor = func_8003ADE8( rec->unk_7C );
        if ( D_8010E160 ) {
            if ( ( actor->unk_90 & 0x100000 ) && actor->unk_4->unk_A ) {
                func_800500F4( actor->unk_4->unk_A, 0x1E2, actor );
            }
        } else {
            if ( ( actor->unk_90 & 0x100000 ) && actor->unk_4->unk_A
                 && D_8012D108.unk_0 == NULL ) {
                func_800500F4( actor->unk_4->unk_A, 0x1E2, actor );
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_8003E4C0);

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_8003E754);

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_8003EC40);

/*
================
func_8003EFF0

Init handler (D_800C7EA4): while fewer than 8 run (D_800D2E20), plays sound 10 and starts the
record's animation 0x25A at entry 2 with a 0x18 x 0x18 extent, and D_800E0590's at entry 0x13;
the record is freed otherwise
================
*/
void func_8003EFF0( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    if ( D_800D2E20 < 8 ) {
        func_800641C0( 10, D_800D2FD8 );
        rec->unk_64 = 0;
        D_800D2E20++;
        func_8002B6B4( &rec->unk_0, 0x25A, 2, 0, 0, 1 );
        rec->unk_30.unk_1E = 0x18;
        rec->unk_30.unk_1C = 0x18;
        rec->unk_30.unk_C = 0;
        rec->unk_30.unk_1A = 0;
        rec->unk_30.unk_18 = 0;
        rec->unk_0.unk_1D = rec->unk_30.unk_26;
        func_8002B6B4( &D_800E0590, 0x25A, 0x13, 0, 2, 0 );
    } else {
        rec->unk_60 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_8003F0B0);

/*
================
func_8003F4B8

Init handler (D_800C7EA4): starts the record's animation id at entry arg2 (mirrored at random)
and sets it up from random bits: unk_64 0..3, unk_68 64..88 (unk_78 192 less), frame 0 and
unk_18 0..63, a 4 x 4 extent and a direction 0..23; then D_800E0590's animation 0x13
================
*/
void func_8003F4B8( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    s32 r;

    r = rand();
    rec->unk_64 = ( r >> 10 ) & 3;
    func_8002B6B4( &rec->unk_0, id, arg2, r & 1, 0, 0 );
    rec->unk_68 = ( ( ( r >> 12 ) & 3 ) + 8 ) * 8;
    rec->unk_78 = rec->unk_68 - 0xC0;
    rec->unk_0.unk_1A = 0;
    rec->unk_0.unk_18 = ( r >> 14 ) & 0x3F;
    rec->unk_0.unk_1D = rec->unk_30.unk_26;
    r = rand();
    rec->unk_30.unk_1C = 4;
    rec->unk_30.unk_1E = 4;
    rec->unk_6C = 1;
    rec->unk_30.unk_18 = 0;
    rec->unk_30.unk_1A = 0;
    rec->unk_30.unk_20 = r % 24;
    func_8002B6B4( &D_800E0590, 0x25A, 0x13, 0, 2, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_8003F5D8);

/*
================
func_8003FA70

Init handler (D_800C7EA4): like func_8003F4B8 (unk_64 1..3 here), with a random direction and
the extent of the actor the record is tied to (unk_7C); starts its animation id at entry arg2
and D_800E0590's at entry 0x13
================
*/
void func_8003FA70( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    UnkActor_8003ADE8 *actor;
    unkActorBody_t *body;
    s32 r;

    r = rand();
    body = &rec->unk_30;
    rec->unk_64 = ( r >> 10 ) & 3;
    if ( rec->unk_64 == 0 ) {
        rec->unk_64 = 3;
    }
    rec->unk_68 = ( ( ( r >> 12 ) & 3 ) + 8 ) * 8;
    rec->unk_78 = rec->unk_68 - 0xC0;
    rec->unk_0.unk_1A = 0;
    rec->unk_0.unk_18 = ( r >> 14 ) & 0x3F;
    r = rand();
    rec->unk_6C = 1;
    body->unk_20 = r % 24;
    if ( rec->unk_7C >= 0 ) {
        actor = func_8003ADE8( rec->unk_7C );
    } else {
        actor = NULL;
    }
    // BUG: with no actor (unk_7C < 0) this reads through NULL (R36: as retail)
    body->unk_18 = actor->unk_3C.unk_18;
    body->unk_1A = actor->unk_3C.unk_1A;
    body->unk_1C = actor->unk_3C.unk_1C;
    body->unk_1E = actor->unk_3C.unk_1E;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, 0, 0 );
    rec->unk_0.unk_1D = body->unk_26;
    func_8002B6B4( &D_800E0590, 0x25A, 0x13, 0, 2, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_8003FBC8);

/*
================
func_80040018

Sets D_800D2DCC
================
*/
void func_80040018( s32 n )
{
    D_800D2DCC = n;
}

/*
================
func_80040024

D_800D2DCC
================
*/
s32 func_80040024( void )
{
    return D_800D2DCC;
}

/*
================
func_80040030

Init handler (D_800C7EA4): while fewer than 20 run (D_800D2E4C) and D_800D2DCC is set, moves
the record by its direction's D_800C7E14, D_800C7E2C offsets (on the side D_800D2CBC, which
flips each time), starts its animation id at the direction's D_800C7DE4 entry (one more on the
negative side) and colours it grey D_800D2DCC; the record is freed otherwise
================
*/
void func_80040030( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    if ( D_800D2E4C < 20 && D_800D2DCC != 0 ) {
        rec->unk_30.unk_4 += D_800C7E14[rec->unk_30.unk_20] * D_800D2CBC;
        rec->unk_30.unk_8 += D_800C7E2C[rec->unk_30.unk_20] * D_800D2CBC - 4;
        rec->unk_6C = 0x80;
        func_8002B6B4( &rec->unk_0, id, D_800C7DE4[rec->unk_30.unk_20] + ( D_800D2CBC < 1 ),
                       D_800C7DFC[rec->unk_30.unk_20], 10, 0 );
        rec->unk_0.unk_1E = rec->unk_0.unk_1F = rec->unk_0.unk_20 = D_800D2DCC;
        rec->unk_0.unk_1D = rec->unk_30.unk_26;
        D_800D2E4C++;
        D_800D2CBC = -D_800D2CBC;
    } else {
        rec->unk_60 = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80040140);
#ifdef NON_MATCHING
/*
================
func_80040140

Update handler: places the draw area like func_8004088C, but wrapped to the 0x1000 map with
D_800D2FB4 set and, with its flag 0x80, on a sine wave in y (period D_800D3058); with
D_800D2CE0 set unk_6C counts down and, once at or below unk_1E, the colour fades by one a frame
until the record ends below 2

NON_MATCHING: retail passes both products through a stack halfword (mflo $t0; sh $t0,
0x10($sp); lhu $t0, 0x10($sp)) before the store, frame 0x28; no spelling found gives it: s16
x and y, a (s16) cast, an s16 or u16 local for the product, an inline helper returning s16.
func_8003E4C0 has the same code (it also uses func_8002C0F8's result, now s32 in 13CAC.h)
================
*/
void func_80040140( unk8012DEA8_t *rec )
{
    unk80120280_t *layer;
    unkActorBody_t *body;
    s32 x;
    s32 y;
    s16 scale;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30;
    if ( D_800D2FB4 ) {
        x = ( body->unk_4 - layer->unk_C ) & 0xFFF;
    } else {
        x = body->unk_4 - layer->unk_C;
    }
    rec->unk_0.unk_26 = ( x - D_800D3064 / 2 ) * D_800D2C48;
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            rec->unk_0.unk_28 = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 )
                                * scale;
        } else {
            y = ( body->unk_8 - layer->unk_10 ) & 0xFFF;
            rec->unk_0.unk_28 = ( y - D_800D3066 / 2 ) * scale;
        }
    } else {
        y = body->unk_8 - layer->unk_10;
        rec->unk_0.unk_28 = ( y - D_800D3066 / 2 ) * scale;
    }
    func_8002C0F8( &rec->unk_0, 0, -1, NULL );
    if ( D_800D2CE0 != 0 && --rec->unk_6C <= rec->unk_0.unk_1E ) {
        rec->unk_0.unk_1E--;
        rec->unk_0.unk_1F--;
        rec->unk_0.unk_20--;
        if ( rec->unk_0.unk_1E < 2 ) {
            rec->unk_60 = 0;
            D_800D2E4C--;
        }
    }
}
#endif

/*
================
func_8004039C

Init handler: the body's unk_C -0x300, a random angle in its unk_18 and unk_1A, unk_64 160,
unk_6C 1, unk_68 0; sets up the animation of resource id
================
*/
void func_8004039C( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    rec->unk_30.unk_C = -0x300;
    rec->unk_30.unk_18 = rec->unk_30.unk_1A = rand() & 0xFFF;
    rec->unk_64 = 160;
    rec->unk_6C = 1;
    rec->unk_68 = 0;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, 0, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80040420);

/*
================
func_8004088C

Places anim's draw area (unk_26, unk_28) at body's place on layer, centred on the screen
(D_800D3064 x D_800D3066) and scaled by D_800D2C48, D_800D2C4C
================
*/
void func_8004088C( unkActorAnim_t *anim, unkActorBody_t *body, unk80120280_t *layer )
{
    anim->unk_26 = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    anim->unk_28 = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * D_800D2C4C;
}

/*
================
func_80040910

Init handler for func_800409CC: at the party leader's place (z doubled), unk_14 0, a life of 64
frames (unk_74), a random fall unk_10 (-3..4) and sway unk_70 (8..23 either way); sets up the
animation of resource id
================
*/
void func_80040910( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    unkActorBody_t *leader;
    s32 sway;

    leader = &D_80133DD8.unk_408->unk_0;
    rec->unk_30.unk_18 = leader->unk_4;
    rec->unk_30.unk_1A = leader->unk_8 * 2;
    rec->unk_30.unk_14 = 0;
    rec->unk_74 = 64;
    rec->unk_30.unk_10 = ( rand() & 7 ) - 3;
    sway = rand() & 0xF;
    sway += 8;
    if ( !( rand() & 1 ) ) {
        sway = -sway;
    }
    rec->unk_70 = sway;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, 0x200, 0 );
}

/*
================
func_800409CC

Update handler: the body's place from unk_18 + unk_14 / 64 and unk_1A / 2 - unk_10 / 32, on the
leader's layer, drawn at height unk_C / 32. With D_800D2CE0 set, unk_14 grows by unk_74, which
counts down to the end of the record; meanwhile unk_1A falls and unk_10 sways by unk_70, which
turns round at 0 to a random 8..23 the other way
================
*/
void func_800409CC( unk8012DEA8_t *rec )
{
    unk80120280_t *layer = D_80133DD8.unk_410->unk_24;

    rec->unk_30.unk_4 = rec->unk_30.unk_18 + ( rec->unk_30.unk_14 >> 6 );
    rec->unk_30.unk_8 = ( rec->unk_30.unk_1A >> 1 ) - ( rec->unk_30.unk_10 >> 5 );
    rec->unk_30.unk_26 = D_80133DD8.unk_408->unk_0.unk_26;
    func_8004088C( &rec->unk_0, &rec->unk_30, layer );
    rec->unk_0.unk_1D = rec->unk_30.unk_26;
    func_8002C0F8( &rec->unk_0, rec->unk_30.unk_C >> 5, -1, NULL );
    if ( D_800D2CE0 != 0 ) {
        rec->unk_30.unk_14 += rec->unk_74;
        if ( --rec->unk_74 == 0 ) {
            rec->unk_60 = 0;
        } else {
            rec->unk_30.unk_1A--;
            rec->unk_30.unk_10 += rec->unk_70;
            if ( rec->unk_70 > 0 ) {
                if ( --rec->unk_70 == 0 ) {
                    rec->unk_70 = -( ( rand() & 0xF ) + 8 );
                }
            } else {
                if ( ++rec->unk_70 == 0 ) {
                    rec->unk_70 = ( rand() & 0xF ) + 8;
                }
            }
        }
    }
}

/*
================
func_80040B0C

Init handler: the body's unk_18, unk_1A from the party leader's place, unk_6C from
D_800D2F26; sets up the animation of resource id
================
*/
void func_80040B0C( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    unkActorBody_t *leader;

    leader = &D_80133DD8.unk_408->unk_0;
    rec->unk_30.unk_18 = leader->unk_4;
    rec->unk_30.unk_1A = leader->unk_8;
    rec->unk_6C = D_800D2F26;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, 0, 0 );
}

/*
================
func_80040B5C

Update handler: the body at the leader's place unk_6C frames ago (D_8012DA28, D_8012DA68) on
the leader's layer, with the player's animation (unk_10, unk_14, and unk_16 | 0x18); the record
ends when the player's unk_14A.unk_0 is 0
================
*/
void func_80040B5C( unk8012DEA8_t *rec )
{
    unk80120280_t *layer = D_80133DD8.unk_410->unk_24;

    rec->unk_30.unk_4 = D_8012DA28[14 - rec->unk_6C];
    rec->unk_30.unk_8 = D_8012DA68[14 - rec->unk_6C];
    rec->unk_30.unk_26 = D_80133DD8.unk_408->unk_0.unk_26;
    func_8004088C( &rec->unk_0, &rec->unk_30, layer );
    rec->unk_0.unk_1D = rec->unk_30.unk_26;
    rec->unk_0.unk_10 = D_80133DD8.unk_410->unk_28.unk_10;
    rec->unk_0.unk_14 = D_80133DD8.unk_410->unk_28.unk_14;
    rec->unk_0.unk_16 = D_80133DD8.unk_410->unk_28.unk_16 | 0x18;
    func_8002C0F8( &rec->unk_0, rec->unk_30.unk_C >> 5, -1, NULL );
    if ( D_80133DD8.unk_410->unk_14A.unk_0 == 0 ) {
        rec->unk_60 = 0;
    }
}

/*
================
func_80040C64

Init handler (D_800C7EA4): a 12 x 12 extent raised by 4, unk_24 3, unk_6C from D_800D2F38;
starts its animation id at its direction's D_800C7E44 entry less 5, and D_800E0590's at entry
0x13; with unk_6C clear, fills the 16 entries of the trail (D_8012DAC0, D_8012DB38,
D_8012D880, D_8012D828) with its place, direction and animation entry
================
*/
void func_80040C64( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    unkActorBody_t *body;
    s32 i;

    body = &rec->unk_30;
    body->unk_24 = 3;
    body->unk_1A = -4;
    rec->unk_68 = 0;
    body->unk_10 = 0;
    body->unk_14 = 0;
    body->unk_18 = 0;
    body->unk_1C = 12;
    body->unk_1E = 12;
    rec->unk_6C = D_800D2F38;
    func_8002B6B4( &rec->unk_0, id, D_800C7E44[body->unk_20] - 5,
                   D_800C7E5C[body->unk_20], 0, 0 );
    rec->unk_0.unk_1D = body->unk_26;
    func_8002B6B4( &D_800E0590, 0x25A, 0x13, 0, 2, 0 );
    if ( rec->unk_6C == 0 ) {
        for ( i = 0; i < 16; i++ ) {
            D_8012DAC0[i] = body->unk_4;
            D_8012DB38[i] = body->unk_8;
            D_8012D880[i] = body->unk_20;
            D_8012D828[i] = rec->unk_0.unk_14;
        }
    }
    rec->unk_7C = 15;
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80040D98);

/*
================
func_800419D8

Init handler (D_800C7EA4): a 4 x 4 extent raised by 4, unk_6C from D_800D2F2E, the start place
kept in unk_70, unk_74; starts its animation id at its direction's D_800C7E74, D_800C7E8C
entries (or at entry arg2 with flags 0x20 when unk_6C is set), and clears D_800D305C,
D_800D3060 and the rect D_800D2CA0 with D_800D2F18 set
================
*/
void func_800419D8( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    unkActorBody_t *body;

    body = &rec->unk_30;
    body->unk_24 = 5;
    body->unk_1A = -4;
    body->unk_1C = 4;
    body->unk_1E = 4;
    rec->unk_6C = D_800D2F2E;
    rec->unk_68 = 0;
    rec->unk_64 = 0;
    body->unk_10 = 0;
    body->unk_14 = 0;
    body->unk_18 = 0;
    rec->unk_70 = body->unk_4;
    rec->unk_74 = body->unk_8;
    if ( rec->unk_6C == 0 ) {
        func_8002B6B4( &rec->unk_0, id, D_800C7E74[body->unk_20], D_800C7E8C[body->unk_20], 0, 0 );
    } else {
        func_8002B6B4( &rec->unk_0, id, arg2, 0, 0x20, 0 );
    }
    rec->unk_0.unk_1D = body->unk_26;
    D_800D2F18 = 1;
    D_800D305C = 0;
    D_800D3060 = 0;
    D_800D2CA0.h = 0;
    D_800D2CA0.w = 0;
    D_800D2CA0.y = 0;
    D_800D2CA0.x = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80041AE8);

/*
================
func_80042230

Init handler: keeps where the body starts in unk_70, unk_74; random unk_64 (0..255), unk_6C
(an angle) and body unk_24 (2..9); sets up the animation of resource id and counts the record
in D_800D2F1E
================
*/
void func_80042230( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    rec->unk_70 = rec->unk_30.unk_4;
    rec->unk_74 = rec->unk_30.unk_8;
    rec->unk_64 = rand() & 0xFF;
    rec->unk_6C = rand() & 0xFFF;
    rec->unk_30.unk_24 = ( rand() & 7 ) + 2;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, 0x200, 0 );
    D_800D2F1E++;
}

/*
================
func_800422DC

Update handler (D_800C7EA4): while D_800D2CE0 is set, places the record at distance unk_64 in
direction unk_6C from its start (unk_70, unk_74), the distance shrinking by unk_24 a frame;
draws it on the map's layer, and frees it (counting D_800D2F1E down) at distance 0
================
*/
void func_800422DC( unk8012DEA8_t *rec )
{
    unk80120280_t *layer;
    unkActorBody_t *body;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30;
    if ( D_800D2CE0 ) {
        body->unk_4 = rec->unk_70 + rsin( rec->unk_6C ) * rec->unk_64 / 4096;
        body->unk_8 = rec->unk_74 + rcos( rec->unk_6C ) * rec->unk_64 / 4096;
        rec->unk_64 -= body->unk_24;
    }
    func_8004088C( &rec->unk_0, body, layer );
    rec->unk_0.unk_1D = body->unk_26;
    func_8002C0F8( &rec->unk_0, body->unk_C >> 5, -1, NULL );
    if ( rec->unk_64 <= 0 ) {
        rec->unk_60 = 0;
        D_800D2F1E--;
    }
}

/*
================
func_80042400

Init handler (D_800C7EA4): keeps the start place in unk_70, unk_74 and aims from there at the
party leader (unk_6C the direction, unk_68 the distance, both in 1/32 units), starting at
distance 0; starts its animation id at entry arg2 with flags 0x200 and sets D_800D2F24
================
*/
void func_80042400( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    s32 dx;
    s32 dz;

    rec->unk_70 = rec->unk_30.unk_4;
    rec->unk_74 = rec->unk_30.unk_8;
    dx = ( rec->unk_70 - D_80133DD8.unk_408->unk_0.unk_4 ) << 5;
    dz = ( rec->unk_74 - D_80133DD8.unk_408->unk_0.unk_8 ) << 5;
    rec->unk_6C = ratan2( dx, dz );
    rec->unk_64 = 0;
    rec->unk_68 = SquareRoot0( dx * dx + dz * dz );
    rec->unk_78 = 0;
    rec->unk_30.unk_4 = rec->unk_70 + rsin( rec->unk_6C ) * rec->unk_64 / 4096;
    rec->unk_30.unk_8 = rec->unk_74 + rcos( rec->unk_6C ) * rec->unk_64 / 4096;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, 0x200, 0 );
    rec->unk_7C = 0;
    D_800D2F24 = 1;
}

/*
================
func_80042550

Update handler (D_800C7EA4) for func_80042400's records: while D_800D2CE0 is set, spirals out
from the start (the distance grows by unk_68 / 64 a frame, the direction turns 0x20); draws it
on the map's layer and frees it after 60 frames, clearing D_800D2F24
================
*/
void func_80042550( unk8012DEA8_t *rec )
{
    unk80120280_t *layer;
    unkActorBody_t *body;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30;
    if ( D_800D2CE0 ) {
        body->unk_4 = rec->unk_70 + rsin( rec->unk_6C ) * rec->unk_64 / 4096;
        body->unk_8 = rec->unk_74 + rcos( rec->unk_6C ) * rec->unk_64 / 4096;
        rec->unk_78 += rec->unk_68;
        rec->unk_64 += rec->unk_78 >> 6;
        rec->unk_6C += 0x20;
        rec->unk_7C++;
        rec->unk_78 &= 0x3F;
    }
    func_8004088C( &rec->unk_0, body, layer );
    rec->unk_0.unk_1D = body->unk_26;
    func_8002C0F8( &rec->unk_0, body->unk_C >> 5, -1, NULL );
    if ( rec->unk_7C > 60 ) {
        rec->unk_60 = 0;
        D_800D2F24 = 0;
    }
}

/*
================
func_800426A0

Fills a free record of D_8012DEA8 as kind, from arg3..arg8, and runs the kind's init handler
with arg1, arg2; D_800D2F8C counts the records made, modulo 40. The record's index, or -1 when
none is free
================
*/
s32 func_800426A0( s32 kind, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8 )
{
    unk8012DEA8_t *rec;
    s32 i;

    for ( rec = D_8012DEA8, i = 0; i < 40; i++, rec++ ) {
        if ( rec->unk_60 == 0 ) {
            rec->unk_60 = kind;
            rec->unk_30.unk_0 = 0;
            rec->unk_30.unk_4 = rec->unk_70 = arg3;
            rec->unk_30.unk_8 = rec->unk_74 = arg4;
            rec->unk_30.unk_C = rec->unk_78 = arg5;
            rec->unk_30.unk_20 = arg6;
            rec->unk_30.unk_26 = arg7;
            rec->unk_0.unk_26 = rec->unk_0.unk_28 = rec->unk_0.unk_2A = 0;
            rec->unk_7C = arg8;
            D_800C7EA4[rec->unk_60].unk_0( rec, arg1, arg2 );
            D_800D2F8C = ( D_800D2F8C + 1 ) % 40;
            break;
        }
    }
    if ( i < 40 ) {
        return i;
    }
    return -1;
}

/*
================
func_800427B8

Each frame: counts D_800D2DCC down (with D_800D2CE0 set, on odd VSyncs), runs the update
handler of every used record of D_8012DEA8 and counts the frame in D_800D261C
================
*/
void func_800427B8( void )
{
    unk8012DEA8_t *rec;
    s32 i;

    if ( D_800D2CE0 != 0 && D_800D2DCC != 0 && ( D_801322B8.unk_0 & 1 ) ) {
        D_800D2DCC--;
    }
    for ( rec = D_8012DEA8, i = 0; i < 40; i++, rec++ ) {
        if ( rec->unk_60 != 0 ) {
            D_800C7EA4[rec->unk_60].unk_4( rec );
        }
    }
    D_800D261C++;
}

/*
================
func_80042870

How many records of D_8012DEA8 are of kind
================
*/
s32 func_80042870( s32 kind )
{
    unk8012DEA8_t *rec;
    s32 n;
    s32 i;

    rec = D_8012DEA8;
    n = 0;
    for ( i = 0; i < 40; i++, rec++ ) {
        if ( rec->unk_60 == kind ) {
            n++;
        }
    }
    return n;
}

/*
================
func_800428A8

Frees the records of D_8012DEA8 of kind
================
*/
void func_800428A8( s32 kind )
{
    s32 i;

    for ( i = 0; i < 40; i++ ) {
        if ( D_8012DEA8[i].unk_60 == kind ) {
            D_8012DEA8[i].unk_60 = 0;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_800428E0);

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80042D68);

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80043024);

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_800434BC);
#ifdef NON_MATCHING
/*
================
func_800434BC

The word of the layer's unk_28 for the tile under the centre of the actor's extent (as
func_80043668), in the row half of its layer (unk_26 % 2; row 0 while D_800D2FB4 is set)

NON_MATCHING: 2 words, the last address: retail adds unk_28 and the scaled index into the
register of unk_28 (addu $v1, $v1, $v0), GCC here into the index's. Tried: the sum as a local,
its terms swapped, pointer arithmetic. The body pointer needs the ternary for row (an if keeps
GCC from holding actor + 0x3C in a register)
================
*/
s32 func_800434BC( UnkActor_8003ADE8 *actor )
{
    unkActorBody_t *body;
    unk80120280_t *layer;
    s32 row;
    s32 x;
    s32 z;

    body = &actor->unk_3C;
    row = D_800D2FB4 ? 0 : body->unk_26;
    x = body->unk_4 + body->unk_18;
    layer = actor->unk_0;
    z = body->unk_8 + body->unk_1A;
    x = x < 0 ? layer->unk_8 * 16 + x % ( layer->unk_8 * 16 ) : x;
    z = z < 0 ? layer->unk_A * 16 + z % ( layer->unk_A * 16 ) : z;
    return layer->unk_28[( layer->unk_20[( ( z + layer->unk_42 ) >> 4 ) % layer->unk_A * layer->unk_8
                                         + ( ( x + layer->unk_40 ) >> 4 ) % layer->unk_8] & 0xFFF )
                         + layer->unk_1C * ( row % 2 )];
}
#endif

/*
================
func_80043668

The tile under the centre of the actor's extent: the low 12 bits of its layer's map entry,
with a place left of or above the map wrapped around it
================
*/
s32 func_80043668( UnkActor_8003ADE8 *actor )
{
    unk80120280_t *layer;
    s32 x;
    s32 z;

    x = actor->unk_3C.unk_4 + actor->unk_3C.unk_18;
    layer = actor->unk_0;
    z = actor->unk_3C.unk_8 + actor->unk_3C.unk_1A;
    x = x < 0 ? layer->unk_8 * 16 + x % ( layer->unk_8 * 16 ) : x;
    z = z < 0 ? layer->unk_A * 16 + z % ( layer->unk_A * 16 ) : z;
    return layer->unk_20[( ( z + layer->unk_42 ) >> 4 ) % layer->unk_A * layer->unk_8
                         + ( ( x + layer->unk_40 ) >> 4 ) % layer->unk_8] & 0xFFF;
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_800437C0);

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80043E34);

INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80044360);

/*
================
func_800449B0

Whether an actor (body flag 0x2 and one of 0x30001) overlaps the party leader's extent moved
by dx, dz; the leader's extent counts double while the player record's unk_12 is set and its
unk_14E is 1
================
*/
s32 func_800449B0( s32 dx, s32 dz )
{
    unk80133EBC_t *leader;
    UnkActor_8003ADE8 *actor;
    s32 found;
    s32 x;
    s32 z;
    s32 w;
    s32 d;
    s32 ax;
    s32 az;
    s32 i;
    s32 hw;
    s32 hd;
    s32 n;

    leader = D_80133DD8.unk_408;
    x = leader->unk_0.unk_4 + leader->unk_0.unk_18 + dx;
    z = leader->unk_0.unk_8 + leader->unk_0.unk_1A + dz;
    n = D_800D2D1C;
    found = 0;
    if ( D_80133DD8.unk_410->unk_12 && D_80133DD8.unk_410->unk_14E == 1 ) {
        w = leader->unk_0.unk_1C * 2;
        d = leader->unk_0.unk_1E * 2;
    } else {
        w = leader->unk_0.unk_1C;
        d = leader->unk_0.unk_1E;
    }
    actor = D_80120350;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( ( actor->unk_3C.unk_0 & 0x2 ) && ( actor->unk_3C.unk_0 & 0x30001 ) ) {
            ax = x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 );
            if ( ax < 0 ) {
                ax = ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) - x;
            }
            az = z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A );
            if ( az < 0 ) {
                az = ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) - z;
            }
            hw = ( w + actor->unk_3C.unk_1C ) / 2;
            hd = ( d + actor->unk_3C.unk_1E ) / 2;
            if ( ax < hw && az < hd ) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
