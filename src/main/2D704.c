// 2D704.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define D_800D2CA0_AS_ARRAY     /* decision R: see 13CAC.h */
#define D_800D2E04_AS_FIELDS    /* decision N: see 472B0.h */
#include "common.h"
#include "main/main.h"
#include <rand.h>
#include <abs.h>

// BUG: 13CAC's RECT, declared here as a larger object of unknown size (decision R): this unit
// keeps its address in a register (func_80041AE8), which GCC 2.7 does only for an object that is
// not small data; 13CAC reaches the same RECT through $gp. US and EU exact with this view
extern RECT D_800D2CA0[];   // RULE-EXCEPTION: R2, decision R
// BUG: the loose field D_800D2E0A (unk_6 of the menu record D_800D2E04), not the record
// (decision N): func_80041AE8 stores it as a scalar of its own (EU orders that store so)
extern s16  D_800D2E0A;     // RULE-EXCEPTION: R2, decision N (see above)

// this unit's .sdata
s32 D_800D261C = 0;

s32 D_800D2DCC;                     /* .sbss commons: this unit reaches them through $gp */
s32 D_800D2CBC;
s32 D_800D2E20;
s32 D_800D2E4C;
s32 D_800D2F8C;
s32 D_800D305C;
s32 D_800D3060;
u16 D_800D3048;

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
    rec->unk_0.unk_1D = rec->unk_30.unk_0.unk_26;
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

/*
================
func_8003E4C0

Update handler: follows actor unk_7C when it has one (kind 20: 12 above it, and ends once the
actor's flag 0x2 is clear), places the draw area as func_80040140 does, and ends when
func_8002C0F8 says so; counts unk_18 while D_800D2CE0 is clear
================
*/
void func_8003E4C0( unk8012DEA8_t *rec )
{
    unk80120280_t       *layer;
    unkActorBody_t      *body;
    UnkActor_8003ADE8   *actor;
    s32                 y;
    s32                 z;
    s32                 scale;
    s16                 sx;
    s16                 sy;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30.unk_0;
    if ( rec->unk_7C >= 0 ) {
        actor = func_8003ADE8( rec->unk_7C );
        rec->unk_30.unk_0.unk_4 = actor->unk_3C.unk_4;
        z = actor->unk_3C.unk_8;
        if ( rec->unk_60 == 20 ) {
            z -= 12;
        }
        rec->unk_30.unk_0.unk_8 = z;
        if ( rec->unk_60 == 20 && !( actor->unk_3C.unk_0 & 0x2 ) ) {
            rec->unk_60 = 0;
        }
    }
    if ( D_800D2FB4 ) {
        sx = ( ( ( body->unk_4 - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
    } else {
        sx = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    }
    rec->unk_0.unk_26.vx = sx;
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale;
        }
    } else {
        sy = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * scale;
    }
    rec->unk_0.unk_26.vy = sy;
    if ( func_8002C0F8( &rec->unk_0, body->unk_C >> 5, -1, NULL ) ) {
        rec->unk_60 = 0;
    }
    if ( D_800D2CE0 == 0 ) {
        rec->unk_0.unk_18++;
    }
}

/*
================
func_8003E754

Init handler (D_800C7EA4): sets the record up by kind from random bits (an offset dx, dz of 0..15
and a frame k), moving its start unk_70, unk_74 around its direction or a random one, then
starts its animation id at entry arg2 with the kind's flags (frame k & 3 unless the direction
was cleared to -1)
================
*/
void func_8003E754( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    unkActorBody_t  *body;
    s32             r;
    s32             dx;
    s32             dz;
    s32             k;
    s32             flags;
    s32             angle;

    body = &rec->unk_30.unk_0;
    r = rand();
    flags = 0;
    dx = r & 0xF;
    dz = ( r >> 4 ) & 0xF;
    k = ( r >> 8 ) & 0xF;
    switch ( rec->unk_60 ) {
    case 2:
        rec->unk_70 += dx - 8;
        rec->unk_74 += dz - 8;
        body->unk_C -= ( ( k & 3 ) + 4 ) * 32;
        break;
    case 6:
        angle = ( body->unk_20 + ( ( D_800D261C & 1 ) ? -6 : 6 ) ) * 170;
        rec->unk_70 += rsin( angle ) * dx / 4096;
        rec->unk_74 -= rcos( angle ) * dz / 4096;
        rec->unk_68 = 0;
        break;
    case 7:
        angle = ( body->unk_20 + ( ( D_800D261C & 1 ) ? -9 : 9 ) ) * 170;
        rec->unk_70 += rsin( angle ) / 512;
        rec->unk_74 -= rcos( angle ) / 512;
        body->unk_20 = -1;
        break;
    case 8:
        angle = ( body->unk_20 + ( ( D_800D261C & 1 ) ? -6 : 6 ) ) * 170;
        rec->unk_70 += rsin( angle ) * dx / 4096;
        rec->unk_74 -= rcos( angle ) * dz / 4096;
        flags = 2;
        break;
    case 9:
        if ( VSYNC_EVERY( 0 ) ) {
            body->unk_20 = D_801322B8.unk_0 % 24;
        }
        angle = body->unk_20 * 170;
        rec->unk_70 -= rsin( angle ) / 512;
        rec->unk_74 += rcos( angle ) / 512;
        rec->unk_68 = 0;
        break;
    case 10:
        if ( VSYNC_EVERY( 0 ) ) {
            body->unk_20 = D_801322B8.unk_0 % 24;
        }
        angle = body->unk_20 * 170;
        rec->unk_70 -= rsin( angle ) / 1024;
        rec->unk_74 += rcos( angle ) / 1024;
        flags = 0x200;
        rec->unk_68 = -( ( rand() & 0x7F ) + 0x20 );
        body->unk_20 = -1;
        break;
    case 11:
        if ( VSYNC_EVERY( 0 ) ) {
            body->unk_20 = D_801322B8.unk_0 % 24;
        }
        angle = body->unk_20 * 170;
        rec->unk_70 -= rsin( angle ) / 1024;
        rec->unk_74 += rcos( angle ) / 1024;
        rec->unk_68 = ( rand() & 0x7F ) + 0x20;
        body->unk_20 = -1;
        flags = 0x200;
        body->unk_C = -rec->unk_68 * 32;
        break;
    }
    rec->unk_64 = ( body->unk_20 >= 0 ) ? k & 3 : 0;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, flags, 1 );
    rec->unk_0.unk_1D = body->unk_26;
}

/*
================
func_8003EC40

Update handler: kinds 6 and 10 fall by unk_68 (counted down each frame), kind 11 too until it
is back at -32 and ends; then circles round unk_70, unk_74 at half the radius unk_64 in its
direction, places the draw area as func_80040140 does, ends when func_8002C0F8 says so and
otherwise turns (unk_64 counts up) while it has a direction; counts unk_18 while D_800D2CE0 is
clear
================
*/
void func_8003EC40( unk8012DEA8_t *rec )
{
    unkActorAnim_t  *anim;
    unk80120280_t   *layer;
    unkActorBody_t  *body;
    s32             angle;
    s32             r;
    s32             y;
    s32             scale;
    s16             sx;
    s16             sy;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30.unk_0;
    anim = &rec->unk_0;
    switch ( rec->unk_60 ) {
    case 6:
    case 10:
        if ( D_800D2CE0 ) {
            rec->unk_68--;
            body->unk_C += rec->unk_68;
        }
        break;
    case 11:
        if ( D_800D2CE0 ) {
            rec->unk_68--;
            body->unk_C += rec->unk_68;
            if ( body->unk_C >= -32 ) {
                rec->unk_60 = 0;
                body->unk_C = -32;
            }
        }
        break;
    }
    angle = body->unk_20 * 170;
    r = rec->unk_64 >> 1;
    body->unk_4 = rec->unk_70 - rsin( angle ) * r / 4096;
    body->unk_8 = rec->unk_74 + rcos( angle ) * r / 4096;
    if ( D_800D2FB4 ) {
        sx = ( ( ( body->unk_4 - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
    } else {
        sx = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    }
    anim->unk_26.vx = sx;
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale;
        }
    } else {
        sy = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * scale;
    }
    anim->unk_26.vy = sy;
    if ( func_8002C0F8( anim, body->unk_C >> 5, -1, NULL ) ) {
        rec->unk_60 = 0;
    } else if ( D_800D2CE0 && body->unk_20 >= 0 ) {
        rec->unk_64++;
    }
    if ( D_800D2CE0 == 0 ) {
        anim->unk_18++;
    }
}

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
        rec->unk_30.unk_0.unk_1E = 0x18;
        rec->unk_30.unk_0.unk_1C = 0x18;
        rec->unk_30.unk_0.unk_C = 0;
        rec->unk_30.unk_0.unk_1A = 0;
        rec->unk_30.unk_0.unk_18 = 0;
        rec->unk_0.unk_1D = rec->unk_30.unk_0.unk_26;
        func_8002B6B4( &D_800E0590, 0x25A, 0x13, 0, 2, 0 );
    } else {
        rec->unk_60 = 0;
    }
}

/*
================
func_8003F0B0

Update handler: places the draw area as func_80040140 does; when func_8002C0F8 says the drop has
landed, the first time (body unk_0 0) starts animation entry 3 of 0x25A at height -0x100 with
sound 9 and sets up every actor func_8003A130 finds under it (its own animation, the splash of
func_800428E0), and the second time ends the record; until then D_800E0590 follows it. Counts
unk_18 while D_800D2CE0 is clear, with D_800D2C50 flag 0x2 before the landing, or while the
player runs action 9

The counter's increment stands in both arms of the last test: GCC 2.7 cross-jumps the two after
reload, but at allocation time anim has the two extra uses that put it ahead of body ($s2, $s3).
With one increment under an || chain the two registers swap
================
*/
void func_8003F0B0( unk8012DEA8_t *rec )
{
    unk80120280_t       *layer;
    unkActorAnim_t      *anim;
    unkActorBody_t      *body;
    UnkActor_8003ADE8   *actor;
    s32                 i;
    s32                 y;
    s32                 scale;
    s16                 sx;
    s16                 sy;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30.unk_0;
    anim = &rec->unk_0;
    if ( D_800D2FB4 ) {
        sx = ( ( ( body->unk_4 - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
    } else {
        sx = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    }
    anim->unk_26.vx = sx;
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale;
        }
    } else {
        sy = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * scale;
    }
    anim->unk_26.vy = sy;
    if ( func_8002C0F8( anim, body->unk_C >> 5, -1, NULL ) ) {
        if ( body->unk_0 == 0 ) {
            body->unk_0 = 1;
            func_8002B6B4( anim, 0x25A, 3, 0, 0, 1 );
            body->unk_C = -0x100;
            func_8002C0F8( anim, -8, -1, NULL );
            func_800641C0( 9, anim->unk_26.vx );
            i = 0;
            for ( ;; ) {
                i = func_8003A130( body, i );
                if ( i == 0 ) {
                    break;
                }
                actor = func_8003ADE8( i - 1 );
                func_8002B6B4( &actor->unk_C, actor->unk_4->unk_6 / 100 + 400,
                               actor->unk_4->unk_6 % 100, 0, actor->unk_C.unk_16, 0 );
                D_8010DFB8.unk_0[14].n = -1;
                func_800428E0( body, actor, actor->unk_4->unk_B );
            }
        } else {
            rec->unk_60 = 0;
            D_800D2E20--;
        }
    } else if ( body->unk_0 == 0 ) {
        D_800E0590.unk_26.vx = anim->unk_26.vx;
        D_800E0590.unk_26.vy = anim->unk_26.vy;
        D_800E0590.unk_26.vz = anim->unk_26.vz;
        func_8002C0F8( &D_800E0590, 0, -1, NULL );
    }
    if ( D_800D2CE0 == 0 ) {
        anim->unk_18++;
    } else if ( ( ( D_800D2C50 & 0x2 ) && body->unk_0 == 0 )
                || ( D_80133DD8.unk_410->unk_14A.unk_0 != 0
                     && D_80133DD8.unk_410->unk_14A.unk_2 == 9 ) ) {
        anim->unk_18++;
    }
}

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
    rec->unk_0.unk_1D = rec->unk_30.unk_0.unk_26;
    r = rand();
    rec->unk_30.unk_0.unk_1C = 4;
    rec->unk_30.unk_0.unk_1E = 4;
    rec->unk_6C = 1;
    rec->unk_30.unk_0.unk_18 = 0;
    rec->unk_30.unk_0.unk_1A = 0;
    rec->unk_30.unk_0.unk_20 = r % 24;
    func_8002B6B4( &D_800E0590, 0x25A, 0x13, 0, 2, 0 );
}

/*
================
func_8003F5D8

Update handler: circles round unk_70, unk_74 at half the radius unk_64 in the body's direction,
held back by func_80044360 (the circle stops growing while it is), places the draw area as
func_80040140 does, and on odd counts of unk_6C draws itself and D_800E0590 at its place. While
D_800D2CE0 is set it rises (body unk_0 0: by unk_68, slowing by 4), then falls back to the
ground (1, 2: speeding up by 4) and bounces with half the speed unk_78, shrinking the circle on
odd counts once bouncing; it ends when the bounce speed is 0
================
*/
void func_8003F5D8( unk8012DEA8_t *rec )
{
    unk80120280_t   *layer;
    unkActorBody_t  *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;
    s32             moved;
    s32             y;
    s32             scale;
    s16             sx;
    s16             sy;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30.unk_0;
    x = -( rsin( body->unk_20 * 170 ) * ( rec->unk_64 >> 1 ) ) / 4096;
    dx = x;
    z = rcos( body->unk_20 * 170 ) * ( rec->unk_64 >> 1 ) / 4096;
    dz = z;
    body->unk_4 = rec->unk_70;
    body->unk_8 = rec->unk_74;
    func_80044360( body, &dx, &dz, 2 );
    moved = 0;
    if ( x != dx || z != dz ) {
        moved = 1;
    }
    body->unk_4 = rec->unk_70 + dx;
    body->unk_8 = rec->unk_74 + dz;
    if ( D_800D2FB4 ) {
        sx = ( ( ( body->unk_4 - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
    } else {
        sx = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    }
    rec->unk_0.unk_26.vx = sx;
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale;
        }
    } else {
        sy = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * scale;
    }
    rec->unk_0.unk_26.vy = sy;
    if ( rec->unk_6C & 1 ) {
        func_8002C0F8( &rec->unk_0, body->unk_C >> 5, -1, NULL );
        D_800E0590.unk_26.vx = rec->unk_0.unk_26.vx;
        D_800E0590.unk_26.vy = rec->unk_0.unk_26.vy;
        D_800E0590.unk_26.vz = rec->unk_0.unk_26.vz;
        func_8002C0F8( &D_800E0590, 0, -1, NULL );
    }
    if ( D_800D2CE0 ) {
        if ( !moved ) {
            rec->unk_64++;
        }
        switch ( body->unk_0 ) {
        case 0:
            rec->unk_68 -= 4;
            body->unk_C -= rec->unk_68;
            if ( rec->unk_68 <= 0 ) {
                body->unk_0++;
            }
            break;
        case 2:
            rec->unk_6C++;
            if ( rec->unk_6C & 1 ) {
                rec->unk_64--;
            }
            // fall through
        case 1:
            rec->unk_68 += 4;
            body->unk_C += rec->unk_68;
            if ( body->unk_C >= 0 ) {
                body->unk_C = 0;
                rec->unk_78 /= 2;
                rec->unk_68 = rec->unk_78;
                if ( rec->unk_68 == 0 ) {
                    rec->unk_60 = 0;
                }
                body->unk_0 = 2;
            }
            break;
        }
    } else {
        rec->unk_0.unk_18++;
    }
}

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
    body = &rec->unk_30.unk_0;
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
#ifdef NON_MATCHING
/*
================
func_8003FBC8

Update handler: func_8003F5D8 without D_800E0590, drawn every frame

NON_MATCHING, MATCH-PENDING by review (2026-12-01): byte-exact only with the constant flag
below (draw = 1, tested right away), which is a fakematch (R17): the flag carries no meaning
and only steers the register. What it shows: retail's state switch compares with a 1 that
lives in $s2, a call-saved register, so in the original a value of 1 was live across the draw
call. Sibling func_8003F5D8 tests a real flag, rec->unk_6C & 1, at that spot, so the original
may have had a real condition there. Without the flag the 1 is loaded into $v0 at the compare
(3 of 276 words); a flag that is set and not tested is dropped
Lane 79 (2026-12-12): EU (cdk) is exact with the flag and 4 words off without it, so EU also
has a value of 1 live there; still held, no decision covers a constant flag and no meaningful
source for the 1 was found
================
*/
void func_8003FBC8( unk8012DEA8_t *rec )
{
    unk80120280_t   *layer;
    unkActorBody_t  *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;
    s32             moved;
    s32             draw;
    s32             y;
    s32             scale;
    s16             sx;
    s16             sy;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30.unk_0;
    x = -( rsin( body->unk_20 * 170 ) * ( rec->unk_64 >> 1 ) ) / 4096;
    dx = x;
    z = rcos( body->unk_20 * 170 ) * ( rec->unk_64 >> 1 ) / 4096;
    dz = z;
    body->unk_4 = rec->unk_70;
    body->unk_8 = rec->unk_74;
    func_80044360( body, &dx, &dz, 2 );
    moved = 0;
    if ( x != dx || z != dz ) {
        moved = 1;
    }
    body->unk_4 = rec->unk_70 + dx;
    body->unk_8 = rec->unk_74 + dz;
    if ( D_800D2FB4 ) {
        sx = ( ( ( body->unk_4 - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
    } else {
        sx = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    }
    rec->unk_0.unk_26.vx = sx;
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale;
        }
    } else {
        sy = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * scale;
    }
    rec->unk_0.unk_26.vy = sy;
    draw = 1;
    if ( draw ) {
        func_8002C0F8( &rec->unk_0, body->unk_C >> 5, -1, NULL );
    }
    if ( D_800D2CE0 ) {
        if ( !moved ) {
            rec->unk_64++;
        }
        switch ( body->unk_0 ) {
        case 0:
            rec->unk_68 -= 4;
            body->unk_C -= rec->unk_68;
            if ( rec->unk_68 <= 0 ) {
                body->unk_0++;
            }
            break;
        case 2:
            rec->unk_6C++;
            if ( rec->unk_6C & 1 ) {
                rec->unk_64--;
            }
            // fall through
        case 1:
            rec->unk_68 += 4;
            body->unk_C += rec->unk_68;
            if ( body->unk_C >= 0 ) {
                body->unk_C = 0;
                rec->unk_78 /= 2;
                rec->unk_68 = rec->unk_78;
                if ( rec->unk_68 == 0 ) {
                    rec->unk_60 = 0;
                }
                body->unk_0 = 2;
            }
            break;
        }
    } else {
        rec->unk_0.unk_18++;
    }
}
#endif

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
        rec->unk_30.unk_0.unk_4 += D_800C7E14[rec->unk_30.unk_0.unk_20] * D_800D2CBC;
        rec->unk_30.unk_0.unk_8 += D_800C7E2C[rec->unk_30.unk_0.unk_20] * D_800D2CBC - 4;
        rec->unk_6C = 0x80;
        func_8002B6B4( &rec->unk_0, id, D_800C7DE4[rec->unk_30.unk_0.unk_20] + ( D_800D2CBC < 1 ),
                       D_800C7DFC[rec->unk_30.unk_0.unk_20], 10, 0 );
        rec->unk_0.unk_1E = rec->unk_0.unk_1F = rec->unk_0.unk_20 = D_800D2DCC;
        rec->unk_0.unk_1D = rec->unk_30.unk_0.unk_26;
        D_800D2E4C++;
        D_800D2CBC = -D_800D2CBC;
    } else {
        rec->unk_60 = 0;
    }
}

/*
================
func_80040140

Update handler: places the draw area like func_8004088C, but wrapped to the 0x1000 map with
D_800D2FB4 set and, with its flag 0x80, on a sine wave in y (period D_800D3058); with
D_800D2CE0 set unk_6C counts down and, once at or below unk_1E, the colour fades by one a frame
until the record ends below 2

Each arm computes the whole product, as in 281D4's func_8003BC4C: GCC 2.7 cross-jumps the two
arms' common tail (the halving, the scale load, the multiply), which gives retail's registers
and schedule. The fade is written with -= 1 (x-- gives another store order)
================
*/
void func_80040140( unk8012DEA8_t *rec )
{
    unk80120280_t *layer;
    unkActorBody_t *body;
    s32 y;
    s32 scale;
    s16 sx;
    s16 sy;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30.unk_0;
    if ( D_800D2FB4 ) {
        sx = ( ( ( body->unk_4 - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
    } else {
        sx = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    }
    rec->unk_0.unk_26.vx = sx;
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale;
        }
    } else {
        sy = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * scale;
    }
    rec->unk_0.unk_26.vy = sy;
    func_8002C0F8( &rec->unk_0, 0, -1, NULL );
    if ( D_800D2CE0 != 0 && --rec->unk_6C <= rec->unk_0.unk_1E ) {
        rec->unk_0.unk_1E -= 1;
        rec->unk_0.unk_1F -= 1;
        rec->unk_0.unk_20 -= 1;
        if ( rec->unk_0.unk_1E < 2 ) {
            rec->unk_60 = 0;
            D_800D2E4C--;
        }
    }
}

/*
================
func_8004039C

Init handler: the body's unk_C -0x300, a random angle in its unk_18 and unk_1A, unk_64 160,
unk_6C 1, unk_68 0; sets up the animation of resource id
================
*/
void func_8004039C( unk8012DEA8_t *rec, s32 id, s32 arg2 )
{
    rec->unk_30.unk_0.unk_C = -0x300;
    rec->unk_30.unk_0.unk_18 = rec->unk_30.unk_0.unk_1A = rand() & 0xFFF;
    rec->unk_64 = 160;
    rec->unk_6C = 1;
    rec->unk_68 = 0;
    func_8002B6B4( &rec->unk_0, id, arg2, 0, 0, 0 );
}

/*
================
func_80040420

Update handler: circles at radius unk_64 round the leader's place unk_68 frames back (D_8012DA28,
D_8012DA68), on the leader's layer, and places the draw area as func_80040140 does, drawn while
the leader has flag 0x1. While D_800D2CE0 is set it turns its angles by 0x40 and falls one
place further back every eighth frame (at most 15) while the leader is not at the place before
its own, else comes one place nearer (at least 1); while the player's unk_F0 is positive or
unk_F6 negative the circle shrinks to 8 (16 with D_800D2FB4 clear), then counts unk_F0 down
while unk_F6 is positive; otherwise it grows and ends past 160, clearing unk_F6
================
*/
void func_80040420( unk8012DEA8_t *rec )
{
    unk80120280_t   *layer;
    unkActorBody_t  *body;
    s32             y;
    s32             scale;
    s16             sx;
    s16             sy;

    layer = D_80133DD8.unk_410->unk_24;
    body = &rec->unk_30.unk_0;
    rec->unk_70 = D_8012DA28[rec->unk_68];
    rec->unk_74 = D_8012DA68[rec->unk_68];
    body->unk_4 = rec->unk_70 - rsin( body->unk_18 ) * rec->unk_64 / 4096;
    body->unk_8 = rec->unk_74 + rcos( body->unk_1A ) * rec->unk_64 / 4096;
    body->unk_26 = D_80133DD8.unk_408->unk_0.unk_26;
    if ( D_800D2FB4 ) {
        sx = ( ( ( body->unk_4 - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2 ) * D_800D2C48;
    } else {
        sx = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    }
    rec->unk_0.unk_26.vx = sx;
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2 ) * scale;
        }
    } else {
        sy = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * scale;
    }
    rec->unk_0.unk_26.vy = sy;
    rec->unk_0.unk_1D = body->unk_26;
    if ( D_80133DD8.unk_408->unk_0.unk_0 & 0x1 ) {
        func_8002C0F8( &rec->unk_0, body->unk_C >> 5, -1, NULL );
    }
    if ( D_800D2CE0 ) {
        body->unk_18 = ( body->unk_18 + 0x40 ) & 0xFFF;
        body->unk_1A = ( body->unk_1A + 0x40 ) & 0xFFF;
        if ( D_8012DA28[rec->unk_68 - 1] != D_80133DD8.unk_408->unk_0.unk_4
             || D_8012DA68[rec->unk_68 - 1] != D_80133DD8.unk_408->unk_0.unk_8 ) {
            if ( VSYNC_EVERY( 7 ) && rec->unk_68 < 15 ) {
                rec->unk_68++;
            }
        } else if ( rec->unk_68 >= 2 ) {
            rec->unk_68--;
        }
        if ( D_80133DD8.unk_410->unk_F0 > 0 || D_80133DD8.unk_410->unk_F6 < 0 ) {
            if ( rec->unk_64 > ( D_800D2FB4 ? 8 : 16 ) ) {
                rec->unk_64--;
            } else if ( D_80133DD8.unk_410->unk_F6 > 0 ) {
                D_80133DD8.unk_410->unk_F0--;
            }
        } else {
            rec->unk_64++;
            if ( rec->unk_64 > 160 ) {
                rec->unk_60 = 0;
                D_80133DD8.unk_410->unk_F6 = 0;
            }
        }
    } else {
        rec->unk_0.unk_18++;
    }
}

/*
================
func_8004088C

Places anim's draw area (unk_26.vx, unk_26.vy) at body's place on layer, centred on the screen
(D_800D3064 x D_800D3066) and scaled by D_800D2C48, D_800D2C4C
================
*/
void func_8004088C( unkActorAnim_t *anim, unkActorBody_t *body, unk80120280_t *layer )
{
    anim->unk_26.vx = ( body->unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
    anim->unk_26.vy = ( body->unk_8 - layer->unk_10 - D_800D3066 / 2 ) * D_800D2C4C;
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
    rec->unk_30.unk_0.unk_18 = leader->unk_4;
    rec->unk_30.unk_0.unk_1A = leader->unk_8 * 2;
    rec->unk_30.unk_0.unk_14 = 0;
    rec->unk_74 = 64;
    rec->unk_30.unk_0.unk_10 = ( rand() & 7 ) - 3;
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

    rec->unk_30.unk_0.unk_4 = rec->unk_30.unk_0.unk_18 + ( rec->unk_30.unk_0.unk_14 >> 6 );
    rec->unk_30.unk_0.unk_8 = ( rec->unk_30.unk_0.unk_1A >> 1 ) - ( rec->unk_30.unk_0.unk_10 >> 5 );
    rec->unk_30.unk_0.unk_26 = D_80133DD8.unk_408->unk_0.unk_26;
    func_8004088C( &rec->unk_0, &rec->unk_30.unk_0, layer );
    rec->unk_0.unk_1D = rec->unk_30.unk_0.unk_26;
    func_8002C0F8( &rec->unk_0, rec->unk_30.unk_0.unk_C >> 5, -1, NULL );
    if ( D_800D2CE0 != 0 ) {
        rec->unk_30.unk_0.unk_14 += rec->unk_74;
        if ( --rec->unk_74 == 0 ) {
            rec->unk_60 = 0;
        } else {
            rec->unk_30.unk_0.unk_1A--;
            rec->unk_30.unk_0.unk_10 += rec->unk_70;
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
    rec->unk_30.unk_0.unk_18 = leader->unk_4;
    rec->unk_30.unk_0.unk_1A = leader->unk_8;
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

    rec->unk_30.unk_0.unk_4 = D_8012DA28[14 - rec->unk_6C];
    rec->unk_30.unk_0.unk_8 = D_8012DA68[14 - rec->unk_6C];
    rec->unk_30.unk_0.unk_26 = D_80133DD8.unk_408->unk_0.unk_26;
    func_8004088C( &rec->unk_0, &rec->unk_30.unk_0, layer );
    rec->unk_0.unk_1D = rec->unk_30.unk_0.unk_26;
    rec->unk_0.unk_10 = D_80133DD8.unk_410->unk_28.unk_10;
    rec->unk_0.unk_14 = D_80133DD8.unk_410->unk_28.unk_14;
    rec->unk_0.unk_16 = D_80133DD8.unk_410->unk_28.unk_16 | 0x18;
    func_8002C0F8( &rec->unk_0, rec->unk_30.unk_0.unk_C >> 5, -1, NULL );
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

    body = &rec->unk_30.unk_0;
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

/*
================
func_80040D98

Update handler of the pushed block and the blocks that follow it in a train (unk_6C, their place
in it; func_80040C64 sets them up). The first (unk_6C 0) steps by state unk_68 while D_800D2CE0
is set: 0 slides by its speed unk_24 in its direction, the remainder in unk_10 and unk_14,
stops at an actor it hits (unk_58; with flag 0x80004000 the actor's script id goes to
D_8010DFB8 slot 12 and it plays sound 0x1E1, with flag 0x8000000 the block snaps onto it, sound
0x1E5 with flag 0x40000; both go to state 3 with sound 0x1E7), at a wall (func_80044360) or at
the screen edge, and then turns to circle the leader at its distance; 1 closes in on the leader
by unk_24 a frame until 2, which sits on the leader for unk_7C frames and ends the record; 3
waits for the script (D_8012D108) and goes on to 1 with sounds 0x1E6 and 0x1E7. A turn starts
the animation of its direction less 5 (10 after a hit). The others take their place, direction
and animation from the trail, four entries apart. The first shifts the trail by one each frame
and puts its own place at the end; all draw while on screen (the others only while they move)
================
*/
void func_80040D98( unk8012DEA8_t *rec )
{
    unk80120280_t       *layer;
    unk80133EBC_t       *place;
    UnkActor_8003ADE8   *actor;
    s32                 draw;
    s32                 moved;
    s32                 step;
    s32                 x;
    s32                 z;
    s32                 dx;
    s32                 dz;
    s32                 sx;
    s32                 sy;
    s32                 r;
    s32                 i;
    s32                 hit;
    s32                 sound;

    draw = 1;
    moved = 0;
    layer = D_80133DD8.unk_410->unk_24;
    place = &rec->unk_30;
    if ( rec->unk_6C == 0 ) {
        step = 0;
        switch ( rec->unk_68 ) {
        case 0:
            if ( D_800D2CE0 ) {
                place->unk_0.unk_10 += ( rsin( place->unk_0.unk_20 / 3 << 9 ) << 4 )
                                     * place->unk_0.unk_24 / 4096;
                place->unk_0.unk_14 += ( rcos( place->unk_0.unk_20 / 3 << 9 ) << 4 )
                                     * place->unk_0.unk_24 / 4096;
                dx = place->unk_0.unk_10 / 16;
                x = dx;
                dz = -place->unk_0.unk_14 / 16;
                z = dz;
                place->unk_0.unk_10 %= 16;
                place->unk_0.unk_14 %= 16;
                if ( D_80133DD8.unk_410->unk_F2 == 0 ) {
                    hit = func_80044BF4( &place->unk_0, 0x88000000, &dx, &dz );
                    if ( hit > 0 ) {
                        place->unk_28 = hit;
                        actor = func_8003ADE8( hit - 1 );
                        if ( actor->unk_90 & 0x80004000 ) {
                            if ( ( actor->unk_90 & 0x4000 ) || actor->unk_4->unk_C != -1 ) {
                                if ( D_800D2C50 & 0x2 ) {
                                    moved = 1;
                                } else {
                                    D_8010DFB8.unk_0[12].n = actor->unk_4->unk_C;
                                    sound = 0x1E1;
                                    func_800500F4( actor->unk_4->unk_A, sound, actor );
                                    moved = 3;
                                    func_80050DC0( 0x1E7 );
                                    rec->unk_68 = 3;
                                }
                            }
                        } else if ( actor->unk_90 & 0x8000000 ) {
                            if ( D_800D2C50 & 0x2 ) {
                                moved = 1;
                            } else {
                                place->unk_0.unk_4 = actor->unk_3C.unk_4;
                                place->unk_0.unk_8 = actor->unk_3C.unk_8;
                                sound = -1;
                                if ( actor->unk_90 & 0x40000 ) {
                                    sound = 0x1E5;
                                }
                                func_800500F4( actor->unk_4->unk_A, sound, actor );
                                moved = 3;
                                func_80050DC0( 0x1E7 );
                                rec->unk_68 = 3;
                            }
                        } else {
                            moved = 1;
                        }
                    }
                } else {
                    moved = 1;
                }
                if ( rec->unk_68 == 0 ) {
                    func_80044360( &place->unk_0, &dx, &dz, 2 );
                    if ( x != dx || z != dz ) {
                        moved = 1;
                        if ( ABS( dx ) >= 9 ) {
                            dx = 0;
                        }
                        if ( ABS( dz ) >= 9 ) {
                            dz = 0;
                        }
                    } else {
                        place->unk_0.unk_4 += x;
                        place->unk_0.unk_8 += z;
                    }
                    sx = ( place->unk_0.unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
                    sy = ( place->unk_0.unk_8 - layer->unk_10 - D_800D3066 / 2 ) * D_800D2C4C;
                    if ( sx <= -D_800D3064 / 2 || sx >= D_800D3064 / 2
                         || sy <= -D_800D3066 / 2 || sy >= D_800D3066 / 2 ) {
                        moved = 1;
                    }
                }
                if ( moved ) {
                    rec->unk_68 = moved;
                    dx = place->unk_0.unk_4 + dx - D_80133DD8.unk_408->unk_0.unk_4;
                    dz = place->unk_0.unk_8 + dz - D_80133DD8.unk_408->unk_0.unk_8;
                    rec->unk_64 = ratan2( -dx, dz );
                    rec->unk_78 = SquareRoot0( dx * dx + dz * dz );
                    place->unk_0.unk_4 = D_80133DD8.unk_408->unk_0.unk_4
                                  - rsin( rec->unk_64 ) * rec->unk_78 / 4096;
                    place->unk_0.unk_8 = D_80133DD8.unk_408->unk_0.unk_8
                                  + rcos( rec->unk_64 ) * rec->unk_78 / 4096;
                    rec->unk_64 = ( rec->unk_64 + 0x1000 ) % 0x1000;
                    if ( rec->unk_64 * 3 / 512 != place->unk_0.unk_20 ) {
                        place->unk_0.unk_20 = rec->unk_64 * 3 / 512;
                        step = 5;
                        if ( moved == 3 ) {
                            step = 10;
                        }
                    }
                }
            }
            break;
        case 1:
            if ( D_800D2CE0 ) {
                rec->unk_78 -= place->unk_0.unk_24;
                if ( rec->unk_78 > 0 ) {
                    dx = place->unk_0.unk_4 - D_80133DD8.unk_408->unk_0.unk_4;
                    dz = place->unk_0.unk_8 - D_80133DD8.unk_408->unk_0.unk_8;
                    rec->unk_64 = ratan2( -dx, dz );
                    r = SquareRoot0( dx * dx + dz * dz );
                    if ( r < rec->unk_78 ) {
                        rec->unk_78 = r - place->unk_0.unk_24;
                    }
                    place->unk_0.unk_4 = D_80133DD8.unk_408->unk_0.unk_4
                                  - rsin( rec->unk_64 ) * rec->unk_78 / 4096;
                    place->unk_0.unk_8 = D_80133DD8.unk_408->unk_0.unk_8
                                  + rcos( rec->unk_64 ) * rec->unk_78 / 4096;
                    rec->unk_64 = ( rec->unk_64 + 0x1000 ) % 0x1000;
                    if ( rec->unk_64 * 3 / 512 != place->unk_0.unk_20 ) {
                        place->unk_0.unk_20 = rec->unk_64 * 3 / 512;
                        step = 5;
                    }
                } else {
                    rec->unk_68 = 2;
                }
            }
            break;
        case 2:
            if ( D_800D2CE0 ) {
                place->unk_0.unk_4 = D_80133DD8.unk_408->unk_0.unk_4;
                place->unk_0.unk_8 = D_80133DD8.unk_408->unk_0.unk_8;
                if ( rec->unk_7C != 0 ) {
                    rec->unk_7C--;
                } else {
                    rec->unk_60 = 0;
                }
            }
            draw = 0;
            break;
        case 3:
            if ( D_8012D108.unk_0 == NULL ) {
                step = 5;
                rec->unk_68 = 1;
                actor = func_8003ADE8( place->unk_28 - 1 );
                if ( ( actor->unk_90 & 0x8000000 )
                     && ( ( actor->unk_90 & 0x40000 ) && D_8012D108.unk_0 == NULL ) ) {
                    func_800500F4( actor->unk_4->unk_A, 0x1E6, actor );
                    func_80050DC0( 0x1E7 );
                }
            }
            break;
        }
        if ( step != 0 ) {
            func_8002B6B4( &rec->unk_0, rec->unk_0.unk_10, D_800C7E44[place->unk_0.unk_20] - step,
                           D_800C7E5C[place->unk_0.unk_20], 0, 0 );
        }
    } else if ( D_8012DAC0[15 - rec->unk_6C * 4] == 0 ) {
        rec->unk_60 = 0;
        draw = 0;
    } else if ( D_800D2CE0 ) {
        place->unk_0.unk_4 = D_8012DAC0[15 - rec->unk_6C * 4];
        place->unk_0.unk_8 = D_8012DB38[15 - rec->unk_6C * 4];
        if ( rec->unk_0.unk_14 != D_8012D828[15 - rec->unk_6C * 4]
             || place->unk_0.unk_20 != D_8012D880[15 - rec->unk_6C * 4] ) {
            place->unk_0.unk_20 = D_8012D880[15 - rec->unk_6C * 4];
            func_8002B6B4( &rec->unk_0, rec->unk_0.unk_10, D_8012D828[15 - rec->unk_6C * 4],
                           D_800C7E5C[place->unk_0.unk_20], 0, 0 );
        }
        rec->unk_0.unk_16 |= 0x18;
    }
    if ( D_800D2CE0 && rec->unk_6C == 0 ) {
        for ( i = 0; i < rec->unk_7C; i++ ) {
            D_8012DAC0[i] = D_8012DAC0[i + 1];
            D_8012DB38[i] = D_8012DB38[i + 1];
            D_8012D880[i] = D_8012D880[i + 1];
            D_8012D828[i] = D_8012D828[i + 1];
        }
        if ( rec->unk_68 == 2 ) {
            D_8012DAC0[i] = 0;
            D_8012DB38[i] = 0;
            D_8012D880[i] = 0;
            D_8012D828[i] = 0;
        } else {
            D_8012DAC0[i] = place->unk_0.unk_4;
            D_8012DB38[i] = place->unk_0.unk_8;
            D_8012D880[i] = place->unk_0.unk_20;
            D_8012D828[i] = rec->unk_0.unk_14;
        }
    }
    if ( draw ) {
        func_8004088C( &rec->unk_0, &place->unk_0, layer );
        if ( rec->unk_0.unk_26.vx > D_800D2FE0 && rec->unk_0.unk_26.vx < D_800D2FE2
             && rec->unk_0.unk_26.vy > D_800D2FE4 && rec->unk_0.unk_26.vy < D_800D2FE8 ) {
            if ( rec->unk_6C == 0 ) {
                func_8002C0F8( &rec->unk_0, place->unk_0.unk_C >> 5, -1, NULL );
                if ( rec->unk_68 == 3 ) {
                    D_800E0590.unk_26.vx = rec->unk_0.unk_26.vx;
                    D_800E0590.unk_26.vy = rec->unk_0.unk_26.vy;
                    D_800E0590.unk_26.vz = rec->unk_0.unk_26.vz;
                    func_8002C0F8( &D_800E0590, 0, -1, NULL );
                }
            } else if ( place->unk_0.unk_4 != D_8012DAC0[rec->unk_7C]
                        || place->unk_0.unk_8 != D_8012DB38[rec->unk_7C] ) {
                func_8002C0F8( &rec->unk_0, place->unk_0.unk_C >> 5, -1, NULL );
            }
        }
    }
}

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

    body = &rec->unk_30.unk_0;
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
    D_800D2CA0[0].h = 0;
    D_800D2CA0[0].w = 0;
    D_800D2CA0[0].y = 0;
    D_800D2CA0[0].x = 0;
}

/*
================
func_80041AE8

Update handler of a block on the D_800D2F18 slide (the record that leads, unk_6C 0, and the ones
that follow it). While D_800D2CE0 is set: the leader swings out by its speed unk_24 in its
direction for 30 frames (unk_68 0), back again until unk_64 is 0 (1, then it ends), or waits for
D_800D2F18 3 (2). While it runs it moves by whole tiles of the swing, the remainder kept in
unk_10 and unk_14: an actor with flag 0x2000000 that it hits starts the slide (state 2, sound
0x10), flag 0x4000000 sound 0x1E7; blocked it returns (a splash and sound 0x29), else it
carries the slide offset D_800D305C, D_800D3060; off screen it returns. The followers copy the
slide: D_800D2F18 1 starts the RECT D_800D2CA0 from 0, 0 towards the offset, 2 steps its x and
y by the swing until they reach it (then 3, and ends the record), 0 ends it. Drawn while on
screen

The followers' step of D_800D2CA0 (case 2's else) reaches its x through the address in a
register (lui/addiu, then 0($v1)) and stores x, h, D_800D2DFC, y, w, D_800D2E0A in that order:
GCC does that only for an object that is not small data, so this unit saw D_800D2CA0 as a larger
object (decision R, declaration at the top). Case 0 comes first in the switch (retail cross-jumps
its end into case 2's)
================
*/
void func_80041AE8( unk8012DEA8_t *rec )
{
    unk80120280_t       *layer;
    unk80133EBC_t       *place;
    UnkActor_8003ADE8   *actor;
    s32                 moved;
    s32                 vx;
    s32                 vz;
    s32                 x;
    s32                 z;
    s32                 dx;
    s32                 dz;
    s32                 sx;
    s32                 sy;
    s32                 hit;

    moved = 0;
    layer = D_80133DD8.unk_410->unk_24;
    place = &rec->unk_30;
    if ( D_800D2CE0 ) {
        vx = ( rsin( place->unk_0.unk_20 / 3 << 9 ) << 4 ) * place->unk_0.unk_24 / 4096;
        vz = ( rcos( place->unk_0.unk_20 / 3 << 9 ) << 4 ) * place->unk_0.unk_24 / 4096;
        if ( rec->unk_6C == 0 ) {
            switch ( rec->unk_68 ) {
            case 0:
                place->unk_0.unk_10 += vx;
                place->unk_0.unk_14 += vz;
                rec->unk_64++;
                if ( rec->unk_64 > 30 ) {
                    rec->unk_68 = 1;
                }
                break;
            case 1:
                place->unk_0.unk_10 -= vx;
                place->unk_0.unk_14 -= vz;
                rec->unk_64--;
                if ( rec->unk_64 <= 0 ) {
                    rec->unk_60 = 0;
                }
                break;
            case 2:
                if ( D_800D2F18 == 3 ) {
                    rec->unk_60 = 0;
                }
                break;
            }
            if ( rec->unk_60 != 0 ) {
                dx = place->unk_0.unk_10 / 16;
                x = dx;
                dz = -place->unk_0.unk_14 / 16;
                z = dz;
                place->unk_0.unk_10 %= 16;
                place->unk_0.unk_14 %= 16;
                if ( rec->unk_68 == 0 ) {
                    hit = func_80044BF4( &place->unk_0, 0, &dx, &dz );
                    if ( hit > 0 ) {
                        place->unk_28 = hit;
                        actor = func_8003ADE8( hit - 1 );
                        if ( actor->unk_90 & 0x2000000 ) {
                            moved = 1;
                            rec->unk_68 = 2;
                            D_800D2F18 = 2;
                            func_800641C0( 0x10, place->unk_0.unk_4 - layer->unk_C
                                                 - D_800D3064 / 2 );
                        }
                        if ( ( actor->unk_90 & 0x4000000 ) && D_8012D108.unk_0 == NULL ) {
                            func_800500F4( actor->unk_4->unk_A, 0x1E7, actor );
                        }
                    }
                    func_80044360( &place->unk_0, &dx, &dz, 2 );
                }
                if ( D_800D2F18 < 2 ) {
                    if ( x != dx || z != dz ) {
                        moved = 1;
                        rec->unk_68 = 1;
                    } else {
                        D_800D305C += x;
                        place->unk_0.unk_4 = rec->unk_70 + D_800D305C;
                        D_800D3060 += z;
                        place->unk_0.unk_8 = rec->unk_74 + D_800D3060;
                    }
                }
                if ( moved ) {
                    func_800426A0( 1, 0x25A, 0x24, place->unk_0.unk_4, place->unk_0.unk_8,
                                   place->unk_0.unk_C, -1, place->unk_0.unk_26, -1 );
                    func_800641C0( 0x29, place->unk_0.unk_4 - layer->unk_C - D_800D3064 / 2 );
                }
                sx = ( place->unk_0.unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
                sy = ( place->unk_0.unk_8 - layer->unk_10 - D_800D3066 / 2 ) * D_800D2C4C;
                if ( sx <= -D_800D3064 / 2 || sx >= D_800D3064 / 2
                     || sy <= -D_800D3066 / 2 || sy >= D_800D3066 / 2 + 16 ) {
                    rec->unk_68 = 1;
                }
            } else {
                D_800D2F18 = 0;
            }
        } else {
            switch ( D_800D2F18 ) {
            case 0:
                rec->unk_60 = 0;
                break;
            case 1:
                place->unk_0.unk_4 = rec->unk_70;
                place->unk_0.unk_8 = rec->unk_74;
                D_800D2CA0[0].x = 0;
                D_800D2CA0[0].y = 0;
                D_800D2CA0[0].w = D_800D305C;
                D_800D2CA0[0].h = D_800D3060;
                break;
            case 2:
                place->unk_0.unk_10 += vx;
                place->unk_0.unk_14 += vz;
                dx = place->unk_0.unk_10 / 16;
                dz = -place->unk_0.unk_14 / 16;
                place->unk_0.unk_10 %= 16;
                place->unk_0.unk_14 %= 16;
                if ( D_800D2CA0[0].x == D_800D2CA0[0].w && D_800D2CA0[0].y == D_800D2CA0[0].h ) {
                    D_800D2F18 = 3;
                    rec->unk_60 = 0;
                } else {
                    D_800D2CA0[0].x += dx;
                    D_800D2CA0[0].y += dz;
                    D_800D2CA0[0].w = D_800D305C;
                    D_800D2CA0[0].h = D_800D3060;
                    D_800D2DFC = dx;
                    D_800D2E0A = dz;
                }
                break;
            }
        }
    }
    if ( rec->unk_60 != 0 ) {
        func_8004088C( &rec->unk_0, &place->unk_0, layer );
        if ( rec->unk_0.unk_26.vx > D_800D2FE0 && rec->unk_0.unk_26.vx < D_800D2FE2
             && rec->unk_0.unk_26.vy > D_800D2FE4 && rec->unk_0.unk_26.vy < D_800D2FE8 ) {
            func_8002C0F8( &rec->unk_0, place->unk_0.unk_C >> 5, -1, NULL );
        }
    }
}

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
    rec->unk_70 = rec->unk_30.unk_0.unk_4;
    rec->unk_74 = rec->unk_30.unk_0.unk_8;
    rec->unk_64 = rand() & 0xFF;
    rec->unk_6C = rand() & 0xFFF;
    rec->unk_30.unk_0.unk_24 = ( rand() & 7 ) + 2;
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
    body = &rec->unk_30.unk_0;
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

    rec->unk_70 = rec->unk_30.unk_0.unk_4;
    rec->unk_74 = rec->unk_30.unk_0.unk_8;
    dx = ( rec->unk_70 - D_80133DD8.unk_408->unk_0.unk_4 ) << 5;
    dz = ( rec->unk_74 - D_80133DD8.unk_408->unk_0.unk_8 ) << 5;
    rec->unk_6C = ratan2( dx, dz );
    rec->unk_64 = 0;
    rec->unk_68 = SquareRoot0( dx * dx + dz * dz );
    rec->unk_78 = 0;
    rec->unk_30.unk_0.unk_4 = rec->unk_70 + rsin( rec->unk_6C ) * rec->unk_64 / 4096;
    rec->unk_30.unk_0.unk_8 = rec->unk_74 + rcos( rec->unk_6C ) * rec->unk_64 / 4096;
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
    body = &rec->unk_30.unk_0;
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
            rec->unk_30.unk_0.unk_0 = 0;
            rec->unk_30.unk_0.unk_4 = rec->unk_70 = arg3;
            rec->unk_30.unk_0.unk_8 = rec->unk_74 = arg4;
            rec->unk_30.unk_0.unk_C = rec->unk_78 = arg5;
            rec->unk_30.unk_0.unk_20 = arg6;
            rec->unk_30.unk_0.unk_26 = arg7;
            rec->unk_0.unk_26.vx = rec->unk_0.unk_26.vy = rec->unk_0.unk_26.vz = 0;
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

/*
================
func_800428E0

What the ground of kind does to an actor's body (body is actor's unk_3C): 1 and 3 six
D_8012DEA8 records of kind 4 at it (3 on layer 1), 2 six at the offsets D_800C7F54/D_800C7F5C,
4 func_8003B964 (fall 1) when its definition has a falling entry, 5 and 99 keep the body's flag
0x2 (99 also starts the actor's script); then a record of kind 1 for the actor, the sound
D_800D2E24 (or 44) at its screen x, and func_8003B964 (fall 0) when it has no falling entry
================
*/
void func_800428E0( unkActorBody_t *body, UnkActor_8003ADE8 *actor, s32 kind )
{
    s32 frames;
    s32 id;
    s32 height;
    s32 sound;
    s32 x;
    s32 z;
    s32 res;
    s32 entry;
    s32 i;

    sound = 0;
    x = actor->unk_3C.unk_4;
    z = actor->unk_3C.unk_8;
    res = actor->unk_C.unk_10;
    entry = actor->unk_C.unk_14 + 1;
    actor->unk_3C.unk_0 &= ~0x2;
    id = actor - func_8003ADE8( 0 );
    frames = 0;
    switch ( kind ) {
    case 1:
        frames = 5;
        height = 16;
        sound = 44;
        for ( i = 0; i < 6; i++ ) {
            func_800426A0( 4, res, entry + i % 2, x, z, body->unk_C - 0x300, -1, body->unk_26, -1 );
        }
        break;
    case 2:
        frames = 6;
        height = 24;
        sound = 44;
        for ( i = 0; i < 6; i++ ) {
            func_800426A0( 4, res, entry + i, x + D_800C7F54[i], z, body->unk_C + ( D_800C7F5C[i] << 5 ),
                           -1, body->unk_26, -1 );
        }
        break;
    case 3:
        frames = 6;
        height = 16;
        sound = 44;
        for ( i = 0; i < 6; i++ ) {
            func_800426A0( 4, res, entry + i % 2, x, z, body->unk_C - 0x300, -1, 1, -1 );
        }
        break;
    case 4:
        if ( actor->unk_4->unk_C < 0 && !( actor->unk_90 & 0x80000000 ) ) {
            func_8003B964( actor, x, z, actor->unk_3C.unk_C, body->unk_26, 1 );
        }
        break;
    case 5:
        frames = 6;
        height = 24;
        actor->unk_3C.unk_0 |= 0x2;
        break;
    case 99:
        if ( ( actor->unk_90 & 0x100000 ) && actor->unk_4->unk_A != 0 && D_8012D108.unk_0 == NULL ) {
            func_800500F4( actor->unk_4->unk_A, 0x1E2, actor );
        }
        actor->unk_3C.unk_0 |= 0x2;
        break;
    }
    if ( frames != 0 ) {
        func_800426A0( 1, 0x25A, frames, x, z, body->unk_C - ( height << 5 ), -1, body->unk_26, id );
    }
    if ( D_800D2E24 >= 0 ) {
        func_800641C0( D_800D2E24, actor->unk_3C.unk_4 - actor->unk_0->unk_C - D_800D3064 / 2 );
        D_800D2E24 = -1;
    } else if ( sound != 0 ) {
        func_800641C0( sound, actor->unk_3C.unk_4 - actor->unk_0->unk_C - D_800D3064 / 2 );
    }
    if ( actor->unk_4->unk_C >= 0 && !( actor->unk_90 & 0x80000000 ) ) {
        func_8003B964( actor, x, z, actor->unk_3C.unk_C - 0x200, body->unk_26, 0 );
    }
}

/*
================
func_80042D68

The 3-bit attribute of the quarter tile at body's place moved by dx, dz (its layer's row half
unk_26 % 2; 5 counts as 0 and 6 as 7). For the leader with D_800D2FB4 set, mode unk_14E 0 of
D_801341E8 maps it through D_800C7F64, and tiles of kind 0x7000 (and 0x5000 in mode 2, 0x1000
outside unk_12) count as 0
================
*/
s32 func_80042D68( unkActorBody_t *body, s32 dx, s32 dz )
{
    unk80120280_t   *layer;
    u_long          *attr;
    s32             x;
    s32             z;
    s32             kind;
    u16             tile;
    s32             bits;       // the tile's bits 12-14

    x = body->unk_4 + body->unk_18 + dx;
    z = body->unk_8 + body->unk_1A + dz;
    layer = &D_80120280[body->unk_26 / 2];
    x = x < 0 ? layer->unk_8 * 16 + x % ( layer->unk_8 * 16 ) : x;
    z = z < 0 ? layer->unk_A * 16 + z % ( layer->unk_A * 16 ) : z;
    tile = layer->unk_20[( ( z + layer->unk_42 ) >> 4 ) % layer->unk_A * layer->unk_8
                         + ( ( x + layer->unk_40 ) >> 4 ) % layer->unk_8];
    attr = &layer->unk_28[( tile & 0xFFF ) + layer->unk_1C * (s16)( body->unk_26 % 2 )];
    if ( x & 8 ) {
        if ( z & 8 ) {
            kind = ( *attr >> 29 ) & 7;
        } else {
            kind = ( *attr >> 23 ) & 7;
        }
    } else {
        if ( z & 8 ) {
            kind = ( *attr >> 26 ) & 7;
        } else {
            kind = ( *attr >> 20 ) & 7;
        }
    }
    if ( kind == 5 ) {
        kind = 0;
    }
    if ( kind == 6 ) {
        kind = 7;
    }
    if ( D_800D2FB4 && body == &D_80133DD8.unk_408->unk_0 ) {
        bits = tile & 0x7000;
        if ( D_80133DD8.unk_410->unk_12 ) {
            if ( D_80133DD8.unk_410->unk_14E == 0 ) {
                kind = D_800C7F64[kind];
            }
            if ( D_80133DD8.unk_410->unk_14E == 2 && ( bits == 0x5000 || bits == 0x7000 ) ) {
                kind = 0;
            }
        } else if ( bits == 0x1000 || bits == 0x7000 ) {
            kind = 0;
        }
    }
    return kind;
}

/*
================
func_80043024

Unless system flag 0x20000000 or 0x40000000 is set, the attribute word of the tile ahead of the
leader: mask units in its direction (the tile under it with mask 0, which with flag also stores
the tile, its kind bits and the word in the player record, the word before in unk_1C). The kind
bits go to D_800D3048 and the word's low half to D_800D304A

The map row as its own local tz (as func_80043E34's tile coordinates): with the row inline in
the index the wrapped z sits in the wrong temporary
================
*/
s32 func_80043024( unkGame_t *game, s32 mask, s32 flag )
{
    unkActorBody_t  *body;
    unk80120280_t   *layer;
    s32             row;
    s32             dx;
    s32             dz;
    s32             x;
    s32             z;
    s32             tz;
    u32             tile;
    u32             *attr;

    if ( !( D_800D2C50 & 0x60000000 ) ) {
        body = &game->unk_408->unk_0;
        row = D_800D2FB4 ? 0 : body->unk_26;
        layer = game->unk_410->unk_24;
        if ( mask ) {
            dx = ( rsin( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) * mask >> 8 ) / 4096;
            dz = -( rcos( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) * mask >> 8 ) / 4096;
            x = body->unk_4 + body->unk_18 + dx;
            z = body->unk_8 + body->unk_1A - 4 + dz;
            x = x < 0 ? layer->unk_8 * 16 + x % ( layer->unk_8 * 16 ) : x;
            z = z < 0 ? layer->unk_A * 16 + z % ( layer->unk_A * 16 ) : z;
            tz = ( z + layer->unk_42 ) >> 4;
            tile = layer->unk_20[tz % layer->unk_A * layer->unk_8
                                 + ( ( x + layer->unk_40 ) >> 4 ) % layer->unk_8];
            attr = &layer->unk_28[( tile & 0xFFF ) + layer->unk_1C * ( row % 2 )];
        } else {
            x = body->unk_4 + body->unk_18;
            z = body->unk_8 + body->unk_1A - 4;
            x = x < 0 ? layer->unk_8 * 16 + x % ( layer->unk_8 * 16 ) : x;
            z = z < 0 ? layer->unk_A * 16 + z % ( layer->unk_A * 16 ) : z;
            tz = ( z + layer->unk_42 ) >> 4;
            tile = layer->unk_20[tz % layer->unk_A * layer->unk_8
                                 + ( ( x + layer->unk_40 ) >> 4 ) % layer->unk_8];
            attr = &layer->unk_28[( tile & 0xFFF ) + layer->unk_1C * ( row % 2 )];
            if ( flag ) {
                game->unk_410->unk_20 = tile & 0xFFF;
                game->unk_410->unk_14 = tile & 0x7000;
                game->unk_410->unk_1C = game->unk_410->unk_18;
                game->unk_410->unk_18 = *attr;
            }
        }
        D_800D3048 = tile & 0x7000;
        D_800D304A = *attr;
        return *attr;
    }
    // R36: falls off the end as retail does, which leaves the flags D_800D2C50 & 0x60000000 in $v0
}

/*
================
func_800434BC

The word of the layer's unk_28 for the tile under the centre of the actor's extent (as
func_80043668), in the row half of its layer (unk_26 % 2; row 0 while D_800D2FB4 is set)

The body pointer needs the ternary for row (an if keeps GCC from holding actor + 0x3C in a
register); the map entry and the word's address are locals, as in func_80042D68
================
*/
s32 func_800434BC( UnkActor_8003ADE8 *actor )
{
    unkActorBody_t *body;
    unk80120280_t *layer;
    s32 row;
    s32 x;
    s32 z;
    u16 tile;
    u32 *attr;

    body = &actor->unk_3C;
    row = D_800D2FB4 ? 0 : body->unk_26;
    x = body->unk_4 + body->unk_18;
    layer = actor->unk_0;
    z = body->unk_8 + body->unk_1A;
    x = x < 0 ? layer->unk_8 * 16 + x % ( layer->unk_8 * 16 ) : x;
    z = z < 0 ? layer->unk_A * 16 + z % ( layer->unk_A * 16 ) : z;
    tile = layer->unk_20[( ( z + layer->unk_42 ) >> 4 ) % layer->unk_A * layer->unk_8
                         + ( ( x + layer->unk_40 ) >> 4 ) % layer->unk_8];
    attr = &layer->unk_28[( tile & 0xFFF ) + layer->unk_1C * ( row % 2 )];
    return *attr;
}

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

/*
================
func_800437C0

Fills D_80134B58 with the quarter-tile attributes (3 bits each) of the 3 x 3 tiles around the
place x, z of body's layer, wrapped around the map. For the party leader on a wrapped map
(D_800D2FB4), the player record's mode then clears the quarters of other tiles: with unk_12 clear
those of kinds 1 and 7; else by unk_14E 0 maps them through D_800C7F64, 1 (once D_800D2D9C[2] has
reached D_800C75E8[1][2]) clears all but kind 3, 2 those of kinds 5 and 7
================
*/
void func_800437C0( unkActorBody_t *body, s32 x, s32 z )
{
    unk80120280_t   *layer;
    unk801341E8_t   *pl;
    s32             row;
    s32             tx;
    s32             tz;
    s32             cx;
    s32             cz;
    s32             i;
    s32             j;
    u16             tile;
    u32             *attr;
    u16             kind;

    row = D_800D2FB4 ? 0 : body->unk_26;
    layer = &D_80120280[row / 2];
    tz = ( z + layer->unk_42 ) / 16 - 1;
    tx = ( x + layer->unk_40 ) / 16 - 1;
    if ( tz < 0 ) {
        tz = layer->unk_A + tz % layer->unk_A;
    }
    if ( tx < 0 ) {
        tx = layer->unk_8 + tx % layer->unk_8;
    }
    for ( cz = tz, i = 0; i < 3; i++ ) {
        for ( cx = tx, j = 0; j < 3; j++ ) {
            tile = layer->unk_20[cz * layer->unk_8 + cx];
            attr = &layer->unk_28[( tile & 0xFFF ) + layer->unk_1C * ( row % 2 )];
            D_80134B58[i * 2][j * 2] = ( *attr >> 20 ) & 7;
            D_80134B58[i * 2][j * 2 + 1] = ( *attr >> 23 ) & 7;
            D_80134B58[i * 2 + 1][j * 2] = ( *attr >> 26 ) & 7;
            D_80134B58[i * 2 + 1][j * 2 + 1] = *attr >> 29;
            cx++;
            cx %= layer->unk_8;
        }
        cz++;
        cz %= layer->unk_A;
    }
    if ( D_800D2FB4 && body == &D_80133DD8.unk_408->unk_0 ) {
        pl = D_80133DD8.unk_410;
        if ( pl->unk_12 ) {
            switch ( pl->unk_14E ) {
            case 0:
                for ( i = 0; i < 6; i++ ) {
                    for ( j = 0; j < 6; j++ ) {
                        D_80134B58[i][j] = D_800C7F64[D_80134B58[i][j]];
                    }
                }
                break;
            case 1:
                if ( D_800D2D9C[2] < D_800C75E8[1][2] ) {
                    break;
                }
                for ( cz = tz, i = 0; i < 3; i++ ) {
                    for ( cx = tx, j = 0; j < 3; j++ ) {
                        kind = layer->unk_20[cz * layer->unk_8 + cx] & 0x7000;
                        if ( kind != 0x3000 ) {
                            D_80134B58[i * 2][j * 2] = D_80134B58[i * 2][j * 2 + 1]
                                = D_80134B58[i * 2 + 1][j * 2]
                                = D_80134B58[i * 2 + 1][j * 2 + 1] = 0;
                        }
                        cx++;
            cx %= layer->unk_8;
                    }
                    cz++;
        cz %= layer->unk_A;
                }
                break;
            case 2:
                for ( cz = tz, i = 0; i < 3; i++ ) {
                    for ( cx = tx, j = 0; j < 3; j++ ) {
                        kind = layer->unk_20[cz * layer->unk_8 + cx] & 0x7000;
                        if ( kind == 0x5000 || kind == 0x7000 ) {
                            D_80134B58[i * 2][j * 2] = D_80134B58[i * 2][j * 2 + 1]
                                = D_80134B58[i * 2 + 1][j * 2]
                                = D_80134B58[i * 2 + 1][j * 2 + 1] = 0;
                        }
                        cx++;
            cx %= layer->unk_8;
                    }
                    cz++;
        cz %= layer->unk_A;
                }
                break;
            }
        } else {
            for ( cz = tz, i = 0; i < 3; i++ ) {
                for ( cx = tx, j = 0; j < 3; j++ ) {
                    kind = layer->unk_20[cz * layer->unk_8 + cx] & 0x7000;
                    if ( kind == 0x1000 || kind == 0x7000 ) {
                        D_80134B58[i * 2][j * 2] = D_80134B58[i * 2][j * 2 + 1]
                            = D_80134B58[i * 2 + 1][j * 2]
                            = D_80134B58[i * 2 + 1][j * 2 + 1] = 0;
                    }
                    cx++;
            cx %= layer->unk_8;
                }
                cz++;
        cz %= layer->unk_A;
            }
        }
    }
}

#ifdef NON_MATCHING
// NON_MATCHING (160 of 330 words; up to the inner loop exact): the distances. Retail computes
// d = ( x - 4 ) - px in place (x - ( px + 4 ) gives that order, ABS of it folds differently) and
// takes |d| two-armed with a copy (bltz, copy; j, ddx = d; ddx = -copy); an if/else on d >= 0
// gets that order, but jump.c turns it into ddx = d; if ( d < 0 ) ddx = -d. With the two arms
// the switch's reload and retest of the quarter appear (the extended block ends at the join).
// Tried (lane 22): ABS( d ), d < 0 ? -d : d, if/else on d < 0, libmath's _ABS form (all fold or
// convert to one arm), five associations of the distance; also the SDK ABS( x - ( px + 4 ) ).
// The doubled range test (<= then <) is retail's (four slt/branch pairs)
/*
================
func_80043E34

Whether body, moved by *dx, *dz, runs into a slope: walks the 6 x 6 quarter attributes
func_800437C0 sets up around the place (z 8 further) and, for a quarter of kind 1..4 that the
extent overlaps, picks the new direction by the larger of the two steps (99 for an even
diagonal); -1 for none or no step
================
*/
s32 func_80043E34( unkActorBody_t *body, s32 *dx, s32 *dz )
{
    unk80120280_t   *layer;
    s32             ret;
    s32             adx;
    s32             adz;
    s32             row;
    s32             x;
    s32             z;
    s32             w;
    s32             h;
    s32             tx;
    s32             tz;
    s32             px;
    s32             pz;
    s32             i;
    s32             j;
    s32             d;
    s32             ddx;
    s32             ddz;
    s32             hw;
    s32             hd;

    ret = -1;
    if ( ( *dx | *dz ) == 0 ) {
        return -1;
    }
    adx = ABS( *dx );
    adz = ABS( *dz );
    row = D_800D2FB4 ? 0 : body->unk_26;
    x = body->unk_4 + body->unk_18 + *dx;
    z = body->unk_8 + body->unk_1A + *dz + 8;
    layer = &D_80120280[row / 2];
    w = layer->unk_8 * 16;
    h = layer->unk_A * 16;
    x = x < 0 ? w + x % w : x;
    z = z < 0 ? h + z % h : z;
    func_800437C0( body, x, z );
    tz = z / 16 - 1;
    tx = x / 16 - 1;
    if ( tz < 0 ) {
        tz = layer->unk_A + tz % layer->unk_A;
    }
    if ( tx < 0 ) {
        tx = layer->unk_8 + tx % layer->unk_8;
    }
    pz = tz * 16;
    for ( i = 0; i < 6; i++ ) {
        px = tx * 16;
        for ( j = 0; j < 6; j++ ) {
            if ( D_80134B58[i][j] < 5 ) {
                d = x - ( px + 4 );
                if ( d >= 0 ) {
                    ddx = d;
                } else {
                    ddx = -d;
                }
                d = z - ( pz + 12 );
                if ( d >= 0 ) {
                    ddz = d;
                } else {
                    ddz = -d;
                }
                hw = ( body->unk_1C + 8 ) / 2;
                hd = ( body->unk_1E + 8 ) / 2;
                if ( ddx <= hw && ddz <= hd )
                if ( ddx < hw && ddz < hd ) {
                    switch ( D_80134B58[i][j] ) {
                    case 0:
                        break;
                    case 1:
                        if ( adx == adz ) {
                            if ( *dx > 0 && *dz > 0 ) {
                                ret = 99;
                            }
                        } else if ( adz < adx ) {
                            if ( *dx > 0 ) {
                                ret = 3;
                            }
                        } else if ( *dz > 0 ) {
                            ret = 15;
                        }
                        break;
                    case 2:
                        if ( adx == adz ) {
                            if ( *dx < 0 && *dz > 0 ) {
                                ret = 99;
                            }
                        } else if ( adz < adx ) {
                            if ( *dx < 0 ) {
                                ret = 21;
                            }
                        } else if ( *dz > 0 ) {
                            ret = 9;
                        }
                        break;
                    case 3:
                        if ( adx == adz ) {
                            if ( *dx > 0 && *dz < 0 ) {
                                ret = 99;
                            }
                        } else if ( adz < adx ) {
                            if ( *dx > 0 ) {
                                ret = 9;
                            }
                        } else if ( *dz < 0 ) {
                            ret = 21;
                        }
                        break;
                    case 4:
                        if ( adx == adz ) {
                            if ( *dx < 0 && *dz < 0 ) {
                                ret = 99;
                            }
                        } else if ( adz < adx ) {
                            if ( *dx < 0 ) {
                                ret = 15;
                            }
                        } else if ( *dz < 0 ) {
                            ret = 3;
                        }
                        break;
                    }
                }
            }
            px += 8;
            px %= w;
        }
        pz += 8;
        pz %= h;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80043E34);
#endif

#ifdef NON_MATCHING
// NON_MATCHING (main-lane 15, 2026-12-02): the probe origin as its own local (cx = x - 4,
// cz = z - 12) is exact against EU under cdk (make eucheck); US 17 words, one decision: cse1 makes
// adx the canonical register of ddx's value (adx = cx - px; ddx = adx), retail keeps ddx
// (subu into $a3, adx a copy). cse's make_regs_eqv swaps when the copy lives longer and beyond the
// cse block; cdk swaps too (EU has adx first), so the US source differs in something that moves
// 2.7.2's cse block bounds. Tried with cx: the abs as if/else, >= 0 (2 words in US but 15 in EU),
// copy-then-negate, assignment in the test, 0 > ddx; the two extent tests as one condition or as
// a continue: all 17. Earlier notes (one-statement and two-statement ddx, no cx):
// NON_MATCHING: 11 words, the registers of the distance ( x - 4 ) - px: retail takes x - 4 in a
// temporary ($v0) and the difference in $a3, here the difference reuses x - 4's register. In one
// statement GCC reassociates the sum to x - ( px + 4 ) (five spellings tried); the two
// statements below give retail's order. The rest (loops, the abs, the tests) is exact.
// Sweep (2026-12-01), with the constant association of CDSTG part 9 in mind (permuter scores,
// base 75): x - 4 - px 140, x - px - 4 515, -px + x - 4 515, x + ( -4 - px ) 110, ( x - 4 ) + -px
// 140; with abs(): ddx = x - 4 - px; adx = abs( ddx ); 60 (retail's registers, but still
// x - ( px + 4 ) and the negation in place), the two statements with abs() 530. The ternary,
// if/else and >= 0 forms of the abs are no closer. Open
// Lane 81: with cx, abs() / ABS() (and abs( cx - px ), abs( ddx = cx - px )) leave US 2 words off:
// ABS_EXPR copies first and negates the copy in place (subu $a1, $zero, $a1), retail negates ddx
// into adx (negu $a1, $a3), the ternary's arm; EU under cdk is 15 off with them. Not it either:
// the declaration order of ddx/adx/ddz/adz or cx/cz, adx = ddx = cx - px with an in-place negation
/*
================
func_80044360

Moves body's step *dx, *dz out of the quarter tiles it would run into (func_800437C0 sets them
up around the new place): for the party leader those of kind 5 or more (kind 5 with the player
record's unk_60 clear only counts D_800D304E), for others any but 0 and 6 (with body flag 0x8)
or 5 and more. Mode 0x1 stops the step at the first; 0x2 and 0x4 lengthen the probe by 2 for
some directions. The leader is also kept inside D_800D2E88. 1 when the step ends up 0
================
*/
s32 func_80044360( unkActorBody_t *body, s32 *dx, s32 *dz, s32 mode )
{
    unk80120280_t   *layer;
    s32             blocked;
    s32             row;
    s32             off;
    s32             x;
    s32             z;
    s32             w;
    s32             h;
    s32             hw;
    s32             hd;
    s32             tx;
    s32             tz;
    s32             px;
    s32             pz;
    s32             cx;
    s32             cz;
    s32             ddx;
    s32             ddz;
    s32             adx;
    s32             adz;
    s32             i;
    s32             j;

    blocked = 0;
    if ( ( *dx | *dz ) == 0 ) {
        return 0;
    }
    row = D_800D2FB4 ? 0 : body->unk_26;
    off = 8;
    x = body->unk_4 + body->unk_18 + *dx;
    layer = &D_80120280[row / 2];
    z = body->unk_8 + body->unk_1A + *dz + 8;
    w = layer->unk_8 * 16;
    h = layer->unk_A * 16;
    hw = ( body->unk_1C + 8 ) / 2;
    hd = ( body->unk_1E + 8 ) / 2;
    if ( body != &D_80133DD8.unk_408->unk_0 ) {
        if ( mode & 0x2 ) {
            if ( body->unk_20 == 12 ) {
                z = body->unk_8 + body->unk_1A + *dz + 10;
            }
        } else if ( mode & 0x4 ) {
            if ( body->unk_20 != 0 ) {
                z = body->unk_8 + body->unk_1A + *dz + 10;
                off = 10;
            }
        }
    }
    x = x < 0 ? w + x % w : x;
    z = z < 0 ? h + z % h : z;
    if ( body == &D_80133DD8.unk_408->unk_0 ) {
        D_800D304E = 0;
        if ( x < D_800D2E88[0] || x >= D_800D2E88[2] || z < D_800D2E88[1] || z >= D_800D2E88[3] ) {
            return blocked;
        }
    }
    func_800437C0( body, x, z );
    tz = z / 16 - 1;
    tx = x / 16 - 1;
    if ( tz < 0 ) {
        tz = layer->unk_A + tz % layer->unk_A;
    }
    if ( tx < 0 ) {
        tx = layer->unk_8 + tx % layer->unk_8;
    }
    for ( pz = tz * 16, i = 0; i < 6; i++, pz = ( pz + 8 ) % h ) {
        for ( px = tx * 16, j = 0; j < 6; j++, px = ( px + 8 ) % w ) {
            if ( body == &D_80133DD8.unk_408->unk_0 ) {
                if ( D_80134B58[i][j] < 5 ) {
                    continue;
                }
            } else {
                if ( D_80134B58[i][j] == 6 || D_80134B58[i][j] == 0 ) {
                    continue;
                }
                if ( !( body->unk_0 & 0x8 ) && D_80134B58[i][j] < 5 ) {
                    continue;
                }
            }
            cx = x - 4;
            ddx = cx - px;
            adx = ddx < 0 ? -ddx : ddx;
            cz = z - 12;
            ddz = cz - pz;
            adz = ddz < 0 ? -ddz : ddz;
            if ( adx <= hw && adz <= hd )
            if ( adx < hw && adz < hd ) {
                if ( body == &D_80133DD8.unk_408->unk_0 && D_80133DD8.unk_410->unk_60.unk_0 == 0
                     && D_80134B58[i][j] == 5 ) {
                    D_800D304E++;
                    continue;
                }
                if ( mode & 0x1 ) {
                    *dx = *dz = 0;
                    break;
                }
                if ( adz < adx ) {
                    if ( ddx < 0 ) {
                        *dx -= hw - adx;
                    } else {
                        *dx += hw - adx;
                    }
                } else if ( adx < adz ) {
                    if ( ddz < 0 ) {
                        *dz -= hd - adz;
                    } else {
                        *dz += hd - adz;
                    }
                }
                x = body->unk_4 + body->unk_18 + *dx;
                z = body->unk_8 + body->unk_1A + *dz + off;
                x = x < 0 ? layer->unk_8 * 16 + x % ( layer->unk_8 * 16 ) : x;
                z = z < 0 ? layer->unk_A * 16 + z % ( layer->unk_A * 16 ) : z;
            }
        }
    }
    if ( ( *dx | *dz ) == 0 ) {
        blocked = 1;
    }
    return blocked;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/2D704", func_80044360);
#endif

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
