// 33EE8.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define D_800D2E0C_AS_FIELDS    /* decision N: see 472B0.h */
#define D_800D3048_AS_ARRAY     /* decision R: see 33EE8.h */
#include "common.h"
#include "main/main.h"

// BUG: this unit was compiled against a loose byte at D_800D2E0C + 6 (the low byte of the record's
// sound field unk_6), not the record (decision N in AGENTS.md): retail reads and writes it with
// lbu/sb, which no access to the s16 member gives
extern u8               D_800D2E12;     // RULE-EXCEPTION: R2, decision N (see above)
// BUG: 2D704's ground value, declared here as a larger object of unknown size (decision R): this
// unit keeps its address in a register over the probes (func_80047928), which GCC 2.7 does only
// for an object that is not small data; 2D704 reaches the same u16 through $gp. US and EU exact
// with this view
extern u16              D_800D3048[];   // RULE-EXCEPTION: R2, decision R
#include <abs.h>
#include <memory.h>
#include <rand.h>

// this unit's .sdata
s32 D_800D2620 = 0;
s32 D_800D2624 = 0;
s16 D_800D2628 = 0;
s16 D_800D262A = 0;
s16 D_800D262C = 0;
s32 D_800D2630 = -1;
s32 D_800D2634 = -1;
s32 D_800D2638 = 0;
s32 D_800D263C = -1;
s32 D_800D2640 = 0;

s16 D_800D2E54;                     /* .sbss common: this unit reaches it through $gp */
s16 D_800D2E68;
s32 D_800D2E24;
s16 D_800D2F18;
s16 D_800D2F1A;
s16 D_800D2F1C;
s16 D_800D2F1E;
s16 D_800D2F24;
s16 D_800D2F26;
s16 D_800D2F2C;
s16 D_800D2F2E;
s16 D_800D2F34;
s16 D_800D2F36;
s16 D_800D2F38;
s16 D_800D2F6C;
s16 D_800D2F6E;
s16 D_800D2FC0;
s16 D_800D2F80;
s16 D_800D2E40;
u8 D_800D2D3C;
RECT *D_800D2F90;
s32 D_800D2F0C;
s32 D_800D2C8C;
s32 D_800D2C90;
s32 D_800D2CC0;
s32 D_800D2CC8;
s32 D_800D3040;
s32 D_800D3054;
s32 D_800D2F9C;
s32 D_800D2FB8;
s16 D_800D2D50;
unk800D2D38_t *D_800D2D38;
u8 *D_800D2C80;
u8 *D_800D2C74;

/*
================
func_80044B08

Stops the move *dx, *dz of body (sets both to 0) when it would end inside the party leader's
extent on the same layer
================
*/
void func_80044B08( unkActorBody_t *body, s32 *dx, s32 *dz )
{
    s32 x;
    s32 z;
    s32 distX;
    s32 distZ;
    s32 w;
    s32 d;
    unkActorBody_t *leader;

    x = body->unk_4 + body->unk_18 + *dx;
    z = body->unk_8 + body->unk_1A + *dz;
    leader = &D_80133DD8.unk_408->unk_0;
    if ( body->unk_26 == leader->unk_26 ) {
        distX = x - ( leader->unk_4 + leader->unk_18 );
        if ( distX < 0 ) {
            distX = leader->unk_4 + leader->unk_18 - x;
        }
        distZ = z - ( leader->unk_8 + leader->unk_1A );
        if ( distZ < 0 ) {
            distZ = leader->unk_8 + leader->unk_1A - z;
        }
        w = ( body->unk_1C + leader->unk_1C ) / 2;
        d = ( body->unk_1E + leader->unk_1E ) / 2;
        if ( distX <= w && distZ <= d ) {
            if ( distX < w && distZ < d ) {
                *dx = 0;
                *dz = 0;
            }
        }
    }
}

/*
================
func_80044BF4

Moves body by *dx, *dz against the other actors (flag 2, one of 0x30001, none of 0x40000188,
and 0x2000 too without mask, kind on in D_8012D108.unk_40, the same layer). The player's body
slides along an actor it would end inside (none with actor flag 1, nor with 0x1000 while
D_800D2C50 bit 1 is set); any other body stops at the first one, which gets flag 0x10000000
as body does. *dx, *dz get the move left; 1 + the actor that stopped it, -1 when the player
was stopped, else 0
================
*/
s32 func_80044BF4( unkActorBody_t *body, s32 mask, s32 *dx, s32 *dz )
{
    UnkActor_8003ADE8 *actor;
    unkActorBody_t *other;
    s32 result;
    s32 stopped;
    s32 moveX;
    s32 moveZ;
    s32 baseX;
    s32 baseZ;
    s32 x;
    s32 z;
    s32 n;
    s32 isPlayer;
    s32 layer;
    s32 w;
    s32 d;
    u16 *kinds;
    u32 flags;
    u32 actorFlags;
    s32 distX;
    s32 distZ;
    s32 absX;
    s32 absZ;
    s32 halfW;
    s32 halfD;
    s32 overX;
    s32 overZ;
    s32 push;
    s32 i;

    body->unk_0 |= 0x10000000;
    result = 0;
    stopped = 0;
    if ( !( *dx | *dz ) ) {
        return 0;
    }
    moveX = *dx;
    moveZ = *dz;
    baseX = body->unk_4 + body->unk_18;
    baseZ = body->unk_8 + body->unk_1A;
    n = D_800D2D1C;
    isPlayer = body == &D_80133DD8.unk_408->unk_0;
    layer = body->unk_26;
    w = body->unk_1C;
    d = body->unk_1E;
    kinds = D_8012D108.unk_40;
    x = baseX + moveX;
    z = baseZ + moveZ;
    for ( actor = D_80120350, i = 0; i < n; i++, actor++ ) {
        if ( !( moveX | moveZ ) ) {
            break;
        }
        other = &actor->unk_3C;
        if ( body == other || layer != other->unk_26 ) {
            continue;
        }
        flags = other->unk_0;
        if ( !( flags & 2 ) || !( flags & 0x30001 )
             || ( flags & ( mask ? 0x40000188 : 0x40002188 ) ) || !kinds[actor->unk_4->unk_A] ) {
            continue;
        }
        actorFlags = actor->unk_90;
        if ( isPlayer ) {
            if ( ( actorFlags & 0x1000 ) && ( D_800D2C50 & 2 ) ) {
                continue;
            }
        } else if ( ( actorFlags & 1 ) && !( actorFlags & mask ) ) {
            continue;
        }
        distX = x - ( other->unk_4 + other->unk_18 );
        absX = distX < 0 ? -distX : distX;
        distZ = z - ( other->unk_8 + other->unk_1A );
        absZ = distZ < 0 ? -distZ : distZ;
        halfW = ( w + other->unk_1C ) / 2;
        halfD = ( d + other->unk_1E ) / 2;
        if ( absX <= halfW && absZ <= halfD && absX < halfW && absZ < halfD ) {
            if ( isPlayer ) {
                if ( actorFlags & 1 ) {
                    continue;
                }
                overX = absX - halfW;
                overZ = absZ - halfD;
                if ( overZ < overX ) {
                    push = halfW - absX;
                    if ( distX < 0 ) {
                        moveX -= push;
                    } else {
                        moveX += push;
                    }
                } else if ( overX < overZ ) {
                    push = halfD - absZ;
                    if ( distZ < 0 ) {
                        moveZ -= push;
                    } else {
                        moveZ += push;
                    }
                } else {
                    moveZ = 0;
                    moveX = 0;
                }
                x = baseX + moveX;
                z = baseZ + moveZ;
            } else {
                moveX = 0;
                moveZ = 0;
                stopped = 1;
                other->unk_0 |= 0x10000000;
                break;
            }
        }
    }
    if ( !( moveX | moveZ ) ) {
        result = stopped ? i + 1 : -1;
    }
    *dx = moveX;
    *dz = moveZ;
    return result;
}

/*
================
func_80044F64

Sets D_800D2EE8 (subtracted from the view's translation z) to 32
================
*/
void func_80044F64( void )
{
    D_800D2EE8 = 32;
}

/*
================
func_80044F78

Clears D_800D2EE8
================
*/
void func_80044F78( void )
{
    D_800D2EE8 = 0;
}

/*
================
func_80044F88

While D_800D2FB4 is set: finds the nearest actor with body flag 2 and actor flag 0x800 within
96 of body (with flag 1; not those whose definition's unk_C is negative while the player
holds a character in mode 2), and keeps in D_800D2EBE 1 + the one body stands inside (0 for
none). Unless the player holds one in mode 1, D_800D2EE8 moves by 2 towards three times how
much nearer than 96 it is (0 without one), with Fld_RedrawLayers( 60 ) on each step
================
*/
void func_80044F88( unkActorBody_t *body )
{
    UnkActor_8003ADE8 *actor;
    s32 best;
    s32 inside;
    s32 n;
    s32 near;
    s32 x;
    s32 z;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 i;

    if ( D_800D2FB4 == 0 ) {
        return;
    }
    best = 96;
    inside = 0;
    n = D_800D2D1C;
    near = 0;
    D_800D2624 = 0;
    x = body->unk_4 + body->unk_18;
    z = body->unk_8 + body->unk_1A;
    if ( D_800D2E2C == 0 && ( body->unk_0 & 1 ) ) {
        for ( i = 0, actor = D_80120350; i < n; i++, actor++ ) {
            if ( !( actor->unk_3C.unk_0 & 2 ) || !( actor->unk_90 & 0x800 ) ) {
                continue;
            }
            if ( D_80133DD8.unk_410->unk_12 != 0 && D_80133DD8.unk_410->unk_14E == 2
                 && actor->unk_4->unk_C < 0 ) {
                continue;
            }
            dx = x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 );
            dz = z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A );
            dist = SquareRoot0( dx * dx + dz * dz );
            if ( dist < best ) {
                near++;
                if ( ABS( dx ) <= actor->unk_3C.unk_1C / 2 && ABS( dz ) <= actor->unk_3C.unk_1E / 2 ) {
                    inside = i + 1;
                }
                best = dist;
            }
        }
        if ( inside != 0 ) {
            if ( inside != ABS( D_800D2EBE ) ) {
                D_800D2EBE = inside;
            }
        } else {
            D_800D2EBE = 0;
        }
    }
    if ( D_80133DD8.unk_410->unk_12 != 0 && D_80133DD8.unk_410->unk_14E == 1 ) {
        return;
    }
    if ( near != 0 ) {
        D_800D2624 = ( 96 - best ) * 3;
        if ( D_800D2EE8 < D_800D2624 ) {
            D_800D2EE8 += 2;
            if ( D_800D2EE8 > D_800D2624 ) {
                D_800D2EE8 = D_800D2624;
            }
            Fld_RedrawLayers( 60 );
        } else if ( D_800D2EE8 > D_800D2624 ) {
            D_800D2EE8 -= 2;
            if ( D_800D2EE8 < 0 ) {
                D_800D2EE8 = 0;
            }
            Fld_RedrawLayers( 60 );
        }
    } else {
        if ( D_800D2EE8 != 0 ) {
            D_800D2EE8 -= 2;
            if ( D_800D2EE8 < 0 ) {
                D_800D2EE8 = 0;
            }
            Fld_RedrawLayers( 60 );
        }
        D_800D2EBE = 0;
    }
}

/*
================
func_800452BC

Tests the leader's record against the actors on its layer. Actors with flag 9 in unk_90 block
where they overlap the leader; the others only when the player faces dir (a multiple of 6) and
the step (dx, dz) along dir would overlap them, the nearest one counting. The last actor hit
goes to the record's unk_28/unk_2C, the earlier one's unk_64 is cleared. With push set, a
pushable actor (flag 2) that the leader keeps walking into for 20 frames is moved
(func_8003CB6C). Returns 1 when the actor hit does not have flag 1
================
*/
s32 func_800452BC( unkGame_t *game, s32 dir, s32 dx, s32 dz, s32 push )
{
    unk80133EBC_t *self;
    UnkActor_8003ADE8 *actor;
    s32 result;
    s32 facing;
    s32 layer;
    s32 w;
    s32 d;
    s32 angle;
    s32 x;
    s32 z;
    s32 nx;
    s32 nz;
    s32 distX;
    s32 distZ;
    s32 halfW;
    s32 halfD;
    s32 best;
    s32 hit;
    s32 found;
    s32 hitFlags;
    s32 flags;
    s32 i;

    result = 0;
    self = game->unk_408;
    facing = game->unk_410->unk_0;
    layer = self->unk_0.unk_26;
    w = self->unk_0.unk_1C;
    d = self->unk_0.unk_1E;
    if ( D_800D2C50 & 2 ) {
        return 0;
    }
    angle = ( dir / 3 ) << 9;
    dx += rsin( angle ) / 4096;
    dz += -rcos( angle ) / 4096;
    best = 0x7FFFFFFF;
    found = 0;
    hitFlags = 0;
    actor = &D_80120350[D_800D2D1C - 1];
    i = D_800D2D1C - 1;
    x = self->unk_0.unk_4 + self->unk_0.unk_18;
    z = self->unk_0.unk_8 + self->unk_0.unk_1A;
    nx = x + dx;
    nz = z + dz;
    for ( ; i >= 0; i--, actor-- ) {
        flags = actor->unk_3C.unk_0;
        if ( layer != actor->unk_3C.unk_26 || !( flags & 2 ) || !( flags & 0x30001 )
             || ( flags & 0x60000188 ) ) {
            continue;
        }
        if ( actor->unk_90 & 9 ) {
            distX = x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 );
            if ( distX < 0 ) {
                distX = ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) - x;
            }
            distZ = z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A );
            if ( distZ < 0 ) {
                distZ = ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) - z;
            }
            if ( actor->unk_90 & 8 ) {
                halfW = ( w + actor->unk_3C.unk_1C ) / 2;
                halfD = ( d + actor->unk_3C.unk_1E ) / 2;
            } else {
                halfW = actor->unk_3C.unk_1C / 2;
                halfD = actor->unk_3C.unk_1E / 2;
            }
            hit = halfW >= distX && halfD >= distZ;
        } else {
            if ( facing != dir || facing % 6 != 0 ) {
                continue;
            }
            distX = nx - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 );
            if ( distX < 0 ) {
                distX = ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) - nx;
            }
            distZ = nz - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A );
            if ( distZ < 0 ) {
                distZ = ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) - nz;
            }
            halfW = ( w + actor->unk_3C.unk_1C ) / 2;
            halfD = ( d + actor->unk_3C.unk_1E ) / 2;
            if ( ( ( dz != 0 && distX < halfW && halfD >= distZ )
                   || ( dx != 0 && halfW >= distX && distZ < halfD ) )
                 && distX + distZ < best ) {
                best = distX + distZ;
                hit = -1;
            } else {
                hit = 0;
            }
        }
        if ( hit ) {
            if ( found != 0 ) {
                D_80120350[found - 1].unk_64 = 0;
            }
            hitFlags = actor->unk_90;
            found = i + 1;
            if ( ( hitFlags & 2 ) && game->unk_410->unk_74.unk_0 == 0
                 && game->unk_410->unk_E8 == 0 ) {
                hitFlags |= 0x40000000;
                if ( push != 0 && ( ( dz != 0 && distX < halfW / 2 && halfD >= distZ )
                                    || ( dx != 0 && halfW >= distX && distZ < halfD / 2 ) ) ) {
                    if ( ++D_800D2620 >= 20 ) {
                        D_800D2620 = 20;
                        if ( !( actor->unk_90 & 0x40000000 ) ) {
                            func_8003CB6C( actor, ( hitFlags & 0x1000000 ) ? -1 : 8 );
                        }
                    }
                    break;
                }
                D_800D2620 = 0;
            }
        } else {
            actor->unk_64 = 0;
        }
    }
    if ( found != 0 ) {
        if ( D_8012D108.unk_40[D_80120350[found - 1].unk_4->unk_A] != 0 ) {
            self->unk_28 = found;
        }
        self->unk_2C = hitFlags;
        result = !( hitFlags & 1 );
    } else {
        self->unk_28 = 0;
        self->unk_2C = 0;
        D_800D2620 = 0;
    }
    return result;
}

/*
================
func_800457C8

1 + the actor standing at body's place (same layer, same x and z), or 0. Only visible actors
(flag 2, one of 0x30001, none of 0x60000188) whose kind is on in D_8012D108.unk_40 count
================
*/
s32 func_800457C8( unkActorBody_t *body )
{
    UnkActor_8003ADE8 *actor;
    unkActorBody_t *other;
    s32 layer;
    s32 x;
    s32 z;
    s32 n;
    u16 *kinds;
    s32 flags;
    s32 found;
    s32 i;

    actor = D_80120350;
    i = 0;
    layer = body->unk_26;
    x = body->unk_4;
    z = body->unk_8;
    n = D_800D2D1C;
    kinds = D_8012D108.unk_40;
    found = 0;
    for ( ; i < n; i++, actor++ ) {
        other = &actor->unk_3C;
        flags = other->unk_0;
        if ( body != other && layer == other->unk_26 && ( flags & 2 ) && ( flags & 0x30001 )
             && !( flags & 0x60000188 ) && kinds[actor->unk_4->unk_A] && x == other->unk_4
             && z == other->unk_8 ) {
            found = i + 1;
            break;
        }
    }
    return found;
}

/*
================
func_800458BC

Sets the list length D_800D2D5A to 6 (slot is not read)
================
*/
void func_800458BC( s32 slot )
{
    D_800D2D5A = 6;
}

/*
================
func_800458D0

Draws the name of the character in party slot slot, coloured by its state
================
*/
void func_800458D0( s32 slot )
{
    s32 id;

    id = D_80133DD8.unk_8.unk_0[slot];
    Menu_DrawText( D_80011ABC[id], 0, 500, 12, 0, func_80045FEC( &D_80133DD8.unk_14[id] ) | 0x300 );
}

/*
================
func_80045954

Fills the list the item windows show with the list of the character in party slot: character
0's eight unk_374 records, character 1's sixteen unk_3A4 records or character 2's 64 unk_3C4
entries (counts from D_800173E4), then 0xFF up to 64; moves win's cursor and first row back
into it. R36: an implicit-int definition that falls off its end (no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: 4A38C's func_8005C130 schedules its
// func_8005C05C call and the scale stores only as GCC does when a later callee returns a value
// (exact in US and EU only then). guess: this callee (decision T); func_8005C054 or
// Menu_OpenWindow as s32 gives the same bytes everywhere. Chosen because it builds the list and
// its count D_800D2D5A, which its callers read, the most likely of the three to have returned one
s32 func_80045954( menuWindow_t *win, s32 slot )
{
    s32 i;

    D_800D2D5A = 0;
    switch ( D_80133DD8.unk_8.unk_0[slot] ) {
    case 0:
        for ( i = 0; i < 8; i++ ) {
            D_8010E6C0[i] = D_80133DD8.unk_374[i].unk_0;
            D_80104E00[i] = D_80133DD8.unk_374[i].unk_4;
            D_800D2D5A++;
        }
        break;
    case 1:
        for ( i = 0; i < 16; i++ ) {
            D_8010E6C0[i] = D_80133DD8.unk_3A4[i].unk_0;
            D_80104E00[i] = D_80133DD8.unk_3A4[i].unk_1;
            D_800D2D5A++;
        }
        break;
    case 2:
        for ( i = 0; i < 64; i++ ) {
            D_8010E6C0[i] = D_80133DD8.unk_3C4[i];
            D_80104E00[i] = D_800173E4[D_80133DD8.unk_3C4[i]].unk_1;
            D_800D2D5A++;
        }
        break;
    }
    // BUG: i is not set for any other character id
    for ( ; i < 64; i++ ) {
        D_8010E6C0[i] = 0xFF;
    }
    while ( D_800D2D5A <= win->cursor[0] ) {
        win->cursor[0]--;
        if ( win->top != 0 ) {
            win->top--;
        }
    }
}

/*
================
func_80045B58

Copies the entry list D_80133DD8.unk_174 and its counts into the list the item windows show;
win is not read
================
*/
void func_80045B58( menuWindow_t *win )
{
    s32 i;

    D_800D2D5A = 0;
    for ( i = 0; i < 0x100; i++ ) {
        D_8010E6C0[i] = D_80133DD8.unk_174[i];
        D_80104E00[i] = D_80133DD8.unk_274[i];
        D_800D2D5A++;
    }
}

/*
================
func_80045BC0

Fills the list the item windows show with the entries of D_80133DD8.unk_174 that character ch
can put in slot (func_80046178), plus one empty row, and moves win's cursor and first row
back into it
================
*/
void func_80045BC0( menuWindow_t *win, s32 ch, s32 slot )
{
    s32 i;

    D_800D2D5A = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( D_80133DD8.unk_274[i] != 0 && func_80046178( ch, slot, i ) ) {
            D_8010E6C0[D_800D2D5A] = i;
            D_80104E00[D_800D2D5A] = D_80133DD8.unk_274[i];
            D_800D2D5A++;
        }
    }
    for ( i = D_800D2D5A; i < 0x100; i++ ) {
        D_80104E00[i] = 0;
    }
    if ( D_800D2D5A < 0x100 ) {
        D_800D2D5A++;
    }
    while ( D_800D2D5A <= win->cursor[0] ) {
        win->cursor[0]--;
        if ( win->top != 0 ) {
            win->top--;
        }
    }
}

/*
================
func_80045D3C

Copies the entries of D_80133DD8.unk_174 that are held (count not 0) and their counts into the
list the item windows show
================
*/
void func_80045D3C( void )
{
    s32 i;

    D_800D2D5A = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( D_80133DD8.unk_274[i] != 0 ) {
            D_8010E6C0[D_800D2D5A] = D_80133DD8.unk_174[i];
            D_80104E00[D_800D2D5A] = D_80133DD8.unk_274[i];
            D_800D2D5A++;
        }
    }
}

/*
================
func_80045DC8

Copies the item windows' list back into D_80133DD8.unk_174 and its counts, clearing the counts
past its end
================
*/
void func_80045DC8( void )
{
    s32 i;

    for ( i = 0; i < D_800D2D5A; i++ ) {
        D_80133DD8.unk_174[i] = D_8010E6C0[i];
        D_80133DD8.unk_274[i] = D_80104E00[i];
    }
    for ( i = D_800D2D5A; i < 0x100; i++ ) {
        D_80133DD8.unk_274[i] = 0;
        D_80104E00[i] = 0;
    }
}

/*
================
func_80045E74

Sorts the item windows' list (and its counts) by the entries' unk_1F
================
*/
void func_80045E74( void )
{
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    s32 n;
    s32 m;

    for ( i = 0; i < D_800D2D5A - 1; i++ ) {
        for ( j = i + 1; j < D_800D2D5A; j++ ) {
            a = D_8010E6C0[i];
            b = D_8010E6C0[j];
            if ( D_800139CC[a].unk_1F > D_800139CC[b].unk_1F ) {
                D_8010E6C0[i] = b;
                D_8010E6C0[j] = a;
                n = D_80104E00[i];
                m = D_80104E00[j];
                D_80104E00[i] = m;
                D_80104E00[j] = n;
            }
        }
    }
}

/*
================
func_80045F84

n, but 3 for 2 while script variable 19 is 0
================
*/
s32 func_80045F84( s32 n )
{
    if ( n == 2 && D_8010DFB8.unk_0[19].n == 0 ) {
        n = 3;
    }
    return n;
}

/*
================
func_80045FB0

Text colour of a value out of max: 2 at or below a tenth of max or when status is set, else 0
================
*/
s32 func_80045FB0( s32 value, s32 max, s32 status )
{
    if ( value <= max / 10 ) {
        return 2;
    }
    return ( status != 0 ) << 1;
}

/*
================
func_80045FEC

Text colour for ch: 3, or D_800D2558 when its unk_2E is 0
================
*/
s32 func_80045FEC( unkCharacter_t *ch )
{
    s32 colour;

    colour = 3;
    if ( ch->unk_2E == 0 ) {
        colour = D_800D2558;
    }
    return colour;
}

/*
================
func_8004600C

Text colour of value out of max: 6 at 0, 5 at max, 2 at or below a tenth of max, else the
text colour
================
*/
s32 func_8004600C( s32 value, s32 max )
{
    if ( value == 0 ) {
        return 6;
    }
    if ( value == max ) {
        return 5;
    }
    if ( value > max / 10 ) {
        return D_800D2558;
    }
    return 2;
}

/*
================
func_80046058

The slot of entry id in D_80133DD8.unk_174, or the first free one (-1 for none)
================
*/
s32 func_80046058( s32 id )
{
    s32 slot;
    s32 i;
    s32 free;

    for ( i = 0, free = -1; i < 0x100; i++ ) {
        if ( D_80133DD8.unk_274[i] == 0 ) {
            if ( free < 0 ) {
                free = i;
            }
        } else if ( id == D_80133DD8.unk_174[i] ) {
            slot = i;
            break;
        }
    }
    if ( i == 0x100 ) {
        slot = free;
    }
    return slot;
}

/*
================
func_800460CC

How many of entry id the list D_80133DD8.unk_174 holds (its unk_274), 0 when none
================
*/
s32 func_800460CC( s32 id )
{
    s32 n;
    s32 i;

    n = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( D_80133DD8.unk_274[i] != 0 && id == D_80133DD8.unk_174[i] ) {
            n = D_80133DD8.unk_274[i];
            break;
        }
    }
    return n;
}

/*
================
func_80046124

How many equipment slots of the three characters hold entry id
================
*/
s32 func_80046124( s32 id )
{
    s32 n;
    s32 i;
    s32 j;

    n = 0;
    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < 5; j++ ) {
            if ( id == D_80133DD8.unk_14[i].unk_24[j] ) {
                n++;
            }
        }
    }
    return n;
}

/*
================
func_80046178

Whether the entry in list slot i of D_80133DD8.unk_174 is for character ch (its unk_0_0 bit)
and slot slot (unk_1 bit 4 - slot)
================
*/
s32 func_80046178( s32 ch, s32 slot, s32 i )
{
    s32 id;
    s32 result;

    id = D_80133DD8.unk_174[i];
    result = 0;
    if ( ( D_800139CC[id].unk_0_0 >> ch ) & 1 ) {
        result = ( D_800139CC[id].unk_1 & ( 0x10 >> slot ) ) != 0;
    }
    return result;
}

/*
================
func_800461DC

Stat i that entry id adds to rec: its unk_8[i], or with unk_1 bit 0 set that percentage of
rec's own stat (at least 1; 0 when the percentage is 0)
================
*/
s32 func_800461DC( UnkStruct_800A8950 *rec, s32 i, s32 id )
{
    UnkStruct_800139CC *e;
    s32 n;
    s32 result;

    e = &D_800139CC[id];
    if ( e->unk_1 & 1 ) {
        if ( e->unk_8[i] != 0 ) {
            n = rec->unk_C[i] * e->unk_8[i] / 100;
            result = 1;
            if ( n != 0 ) {
                result = n;
            }
        } else {
            result = 0;
        }
    } else {
        result = e->unk_8[i];
    }
    return result;
}

/*
================
func_80046274

Sums ch's nine stats with what its equipment adds into D_801064C0: row 0 as equipped, row 1
with the list entry of item window slot list in equipment slot slot (none when its count is
0); the derived stats 4..7 add half or a tenth of 0..3, 7 is kept within 0..99, 8 within 0..4,
the others below 1000. The twin of 97C70's func_800A8950
================
*/
void func_80046274( unkCharacter_t *ch, s32 slot, s32 list )
{
    s32 i;
    s32 j;
    s32 k;

    // ch is read as the UnkStruct_800A8950 func_800461DC takes: the same offsets, and whether
    // they are one type is the open R1 question of game_state.h
    for ( i = 0; i < 9; i++ ) {
        D_801064C0[0][i] = D_801064C0[1][i] = 0;
    }
    for ( j = 0; j < 5; j++ ) {
        for ( i = 0; i < 9; i++ ) {
            if ( ch->unk_24[j] >= 0 ) {
                D_801064C0[0][i] += func_800461DC( (UnkStruct_800A8950 *)ch, i, ch->unk_24[j] );
            }
            if ( slot == j ) {
                if ( D_80104E00[list] ) {
                    D_801064C0[1][i] += func_800461DC( (UnkStruct_800A8950 *)ch, i,
                                                       D_80133DD8.unk_174[D_8010E6C0[list]] );
                }
            } else if ( ch->unk_24[j] >= 0 ) {
                D_801064C0[1][i] += func_800461DC( (UnkStruct_800A8950 *)ch, i, ch->unk_24[j] );
            }
        }
    }
    for ( i = 0; i < 9; i++ ) {
        for ( k = 0; k < 2; k++ ) {
            switch ( i ) {
            case 4:
                D_801064C0[k][i] += D_801064C0[k][0];
                break;
            case 5:
                D_801064C0[k][i] += D_801064C0[k][1] / 2;
                break;
            case 6:
                D_801064C0[k][i] += D_801064C0[k][2] / 2;
                break;
            case 7:
                D_801064C0[k][i] += D_801064C0[k][3] / 10;
                break;
            default:
                D_801064C0[k][i] += ( (UnkStruct_800A8950 *)ch )->unk_C[i];
                break;
            }
            switch ( i ) {
            case 8:
                if ( D_801064C0[k][i] < 0 ) {
                    D_801064C0[k][i] = 0;
                }
                if ( D_801064C0[k][i] >= 5 ) {
                    D_801064C0[k][i] = 4;
                }
                break;
            case 7:
                if ( D_801064C0[k][i] < 0 ) {
                    D_801064C0[k][i] = 0;
                }
                if ( D_801064C0[k][i] >= 100 ) {
                    D_801064C0[k][i] = 99;
                }
                break;
            default:
                if ( D_801064C0[k][i] >= 1000 ) {
                    D_801064C0[k][i] = 999;
                }
                break;
            }
        }
    }
}

/*
================
func_800465D8

Raises character id's stats by its level record: unk_4..unk_12 grow by the record's fields,
unk_14..unk_1A follow from them (unk_C, half of unk_E and unk_10, a tenth of unk_12), and
unk_1C moves by a random step of D_800C7F6C, kept within 0..4
================
*/
void func_800465D8( s32 id, s32 level )
{
    unkCharacter_t *ch;
    unkLevel_t *levels;
    s32 row;

    ch = &D_80133DD8.unk_14[id];
    levels = D_800187A4[id];
    ch->unk_4 += levels[level].unk_4_0;
    ch->unk_6 += levels[level].unk_4_0;
    ch->unk_8 += levels[level].unk_4_8;
    ch->unk_A += levels[level].unk_4_8;
    ch->unk_C += levels[level].unk_4_16;
    ch->unk_E += levels[level].unk_4_20;
    ch->unk_10 += levels[level].unk_4_24;
    ch->unk_12 += levels[level].unk_4_28;
    ch->unk_14 = ch->unk_C;
    ch->unk_16 = ch->unk_E / 2;
    ch->unk_18 = ch->unk_10 / 2;
    ch->unk_1A = ch->unk_12 / 10;
    row = ch->unk_1C == 4 ? 0 : ch->unk_1C == 0 ? 1 : 2;
    ch->unk_1C += D_800C7F6C[row][rand() & 0xF];
    if ( ch->unk_1C > 4 ) {
        ch->unk_1C = 4;
    }
    if ( ch->unk_1C < 0 ) {
        ch->unk_1C = 0;
    }
}

/*
================
func_800467C4

Adds exp to character id's unk_20 (at most 9999999) and raises its level while it reaches the
next level's unk_0, up to D_800D2D50 (func_800641E0 sound 5, func_800465D8 each); then
recomputes its stats for the entry in its slot 1. How many levels it gained
================
*/
s32 func_800467C4( s32 id, s32 exp )
{
    unkCharacter_t *ch;
    unkLevel_t *levels;
    s32 n;

    ch = &D_80133DD8.unk_14[id];
    ch->unk_20 += exp;
    n = 0;
    if ( ch->unk_20 > 9999999 ) {
        ch->unk_20 = 9999999;
    }
    levels = D_800187A4[id];
    while ( ch->unk_2 < D_800D2D50 && ch->unk_20 >= levels[ch->unk_2 + 1].unk_0 ) {
        func_800641E0( 5 );
        n++;
        ch->unk_2++;
        func_800465D8( id, ch->unk_2 );
    }
    if ( ch->unk_24[1] >= 0 ) {
        func_80046CE8( ch, ch->unk_24[1], 0 );
        func_80046BFC( ch, ch->unk_24[1] );
    }
    return n;
}

/*
================
func_800468F8

Clears D_800D2628 and D_800D262A
================
*/
void func_800468F8( void )
{
    D_800D262A = 0;
    D_800D2628 = 0;
}

/*
================
func_80046908

Per frame of walking: adds the player's step to the distance D_800D2628, D_800D262A; each 32 of
it is a step (D_800D262C counts four). Each step a party member may lose its flags 8 (1 in 8)
and 0x10 (1 in 16), gains 1 of unk_4 up to unk_6 or, each fourth step, of unk_8 up to unk_A by
its equipment (D_800139CC flags), and with flag 0x80 loses D_80011AB0[0] of unk_4 (to 1) with
a screen flash
================
*/
void func_80046908( void )
{
    unkGame_t *game = &D_80133DD8;
    unk801341E8_t *player = D_80133DD8.unk_410;
    unkCharacter_t *ch;
    s32 dz;
    s32 dx;
    s32 i;

    if ( D_800D2C50 & 2 ) {
        func_800468F8();
        D_800D262C = 0;
    } else {
        dx = abs( player->unk_4 );
        dz = abs( player->unk_8 );
        if ( dx | dz ) {
            D_800D2628 += dx;
            D_800D262A += dz;
            if ( ( D_800D2628 + D_800D262A ) / 32 != 0 ) {
                D_800D262C++;
                if ( D_8010DFB8.unk_D4 == 0 ) {
                    for ( i = 0; i < D_800D2E68; i++ ) {
                        ch = &game->unk_14[game->unk_8.unk_0[i]];
                        if ( ( ch->unk_1 & 8 ) && !( rand() & 7 ) ) {
                            ch->unk_1 &= ~8;
                        }
                        if ( ( ch->unk_1 & 0x10 ) && !( rand() & 0xF ) ) {
                            ch->unk_1 &= ~0x10;
                        }
                        if ( ( D_800139CC[ch->unk_24[1]].unk_20[1] & 0x40 )
                             && ch->unk_4 < ch->unk_6 ) {
                            ch->unk_4++;
                        }
                        if ( ( D_800139CC[ch->unk_24[1]].unk_20[2] & 0x80 ) && D_800D262C >= 4
                             && ch->unk_8 < ch->unk_A ) {
                            ch->unk_8++;
                        }
                        if ( ch->unk_1 & 0x80 ) {
                            ch->unk_4 -= D_80011AB0[0];
                            if ( ch->unk_4 <= 0 ) {
                                ch->unk_4 = 1;
                            }
                            if ( !func_8002DCCC() ) {
                                func_8002DC34( 0x60, 0, 0, 0, 0, 0, 1, -16 );
                            }
                        }
                    }
                }
                func_800468F8();
                if ( D_800D262C >= 4 ) {
                    D_800D262C = 0;
                }
            }
        }
    }
}

/*
================
func_80046BFC

Raises ch's unk_6 (unk_20[2] flags 0x60) and unk_A (flags 0x18) by the percentage of entry id,
at most 9999
================
*/
void func_80046BFC( unkCharacter_t *ch, s32 id )
{
    UnkStruct_800139CC *e;
    u8 flags;

    e = &D_800139CC[id];
    flags = e->unk_20[2];
    if ( flags & 0x60 ) {
        ch->unk_6 += ch->unk_6 * e->unk_1C.byte[0] / 100;
        if ( ch->unk_6 > 9999 ) {
            ch->unk_6 = 9999;
        }
    }
    if ( flags & 0x18 ) {
        ch->unk_A += ch->unk_A * e->unk_1C.byte[0] / 100;
        if ( ch->unk_A > 9999 ) {
            ch->unk_A = 9999;
        }
    }
}

/*
================
func_80046CE8

Recomputes ch's unk_6 (unk_20[2] flags 0x60 of entry id) and unk_A (flags 0x18) from its level
records up to its level; with clamp, unk_4 and unk_8 are cut down to them. Each column is
walked with a byte pointer from the member's address, stepping one record at a time
================
*/
void func_80046CE8( unkCharacter_t *ch, s32 id, s32 clamp )
{
    u8 flags;
    unkLevel_t *levels;
    s16 *stat;
    u8 *gain;
    s32 i;

    levels = D_800187A4[ch - D_80133DD8.unk_14];
    flags = D_800139CC[id].unk_20[2];
    if ( flags & 0x60 ) {
        stat = &ch->unk_4;
        ch->unk_6 = 0;
        for ( gain = &levels->unk_4_0, i = 0; i <= ch->unk_2; i++, gain += sizeof( unkLevel_t ) ) {
            stat[1] += *gain;
        }
        if ( clamp && stat[1] < stat[0] ) {
            stat[0] = stat[1];
        }
    }
    if ( flags & 0x18 ) {
        stat = &ch->unk_8;
        ch->unk_A = 0;
        for ( gain = &levels->unk_4_8, i = 0; i <= ch->unk_2; i++, gain += sizeof( unkLevel_t ) ) {
            stat[1] += *gain;
        }
        if ( clamp && stat[1] < stat[0] ) {
            stat[0] = stat[1];
        }
    }
}

/*
================
func_80046E1C

With D_800D2C50 bit 30 set: copies ch's unk_4..unk_A to unk_C..unk_18 of the party unit that
ch belongs to
================
*/
void func_80046E1C( unkCharacter_t *ch )
{
    UnkCtx_80071C48 *ctx;
    s32 i;
    s32 id;

    if ( D_800D2C50 & 0x40000000 ) {
        ctx = D_800D2DB8;
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80134BD8.unk_0[i];
            if ( ctx->unk_25E8->unk_1C[id].unk_4 == ch ) {
                ctx->unk_25E8->unk_1C[id].unk_C = ch->unk_4;
                ctx->unk_25E8->unk_1C[id].unk_10 = ch->unk_6;
                ctx->unk_25E8->unk_1C[id].unk_14 = ch->unk_8;
                ctx->unk_25E8->unk_1C[id].unk_18 = ch->unk_A;
                break;
            }
        }
    }
}

/*
================
func_80046EE0

Equips ch's slot from list slot list (D_80133DD8.unk_174/unk_274; -1 or an empty list slot
empties it): what the slot held goes back to the list first. Slot 1 recomputes the stats and
updates the battle unit
================
*/
void func_80046EE0( unkCharacter_t *ch, s32 slot, s32 list )
{
    s32 i;

    if ( ch->unk_24[slot] >= 0 ) {
        i = func_80046058( ch->unk_24[slot] );
        D_80133DD8.unk_174[i] = ch->unk_24[slot];
        D_80133DD8.unk_274[i]++;
        if ( slot == 1 ) {
            func_80046CE8( ch, D_80133DD8.unk_174[i], 1 );
            func_80046E1C( ch );
        }
    }
    if ( list >= 0 && D_80133DD8.unk_274[list] != 0 ) {
        ch->unk_24[slot] = D_80133DD8.unk_174[list];
        D_80133DD8.unk_274[list]--;
        if ( slot == 1 ) {
            func_80046BFC( ch, D_80133DD8.unk_174[list] );
            func_80046E1C( ch );
        }
    } else {
        ch->unk_24[slot] = -1;
    }
}

/*
================
func_8004702C

The D_800139CC record of id
================
*/
UnkStruct_800139CC *func_8004702C( s32 id )
{
    return &D_800139CC[id];
}

/*
================
func_80047048

Flag bit 1 (bit 2 when D_800D2C50 bit 30 is clear) of entry id's D_800139CC record
================
*/
s32 func_80047048( s32 id )
{
    u32 flags;

    flags = func_8004702C( id )->unk_2.half >> 1;
    if ( D_800D2C50 & 0x40000000 ) {
        return flags & 1;
    }
    return flags & 2;
}

/*
================
func_80047090

The 5-bit field at bit 3 of entry id's D_800139CC flags
================
*/
s32 func_80047090( s32 id )
{
    return ( func_8004702C( id )->unk_2.half >> 3 ) & 0x1F;
}

/*
================
func_800470BC

Takes one of the current list slot (D_800D2C58->unk_C) when rec's flag bit 0 is set; returns
how many are left
================
*/
s32 func_800470BC( UnkStruct_800139CC *rec )
{
    D_80133DD8.unk_274[D_800D2C58->unk_C] -= rec->unk_2.half & 1;
    return D_80133DD8.unk_274[D_800D2C58->unk_C];
}

/*
================
func_80047114

D_800C7F9C handler, a healing entry used on character target (all three when target < 0):
takes the states its masks clear off (ids 0x48..0x4F: the bits of unk_20[0], unk_20[1] are
cleared instead), then heals unk_4 by unk_8[0] (0xFFFF: three times the unit's unk_DE[1],
clearing state bit 9) and unk_8 by unk_8[1], up to unk_6 and unk_A. In battle the party units
follow and show it (not while state bit 9, or 1 for unk_4, is set); elsewhere ids 0..2 skip a
character with flag 0x40. Then the entry is used up (2 once none are left) and the item list
redone; 0 when nothing changed. oldHp/oldMp: invented names (guess: unk_4/unk_8 are HP and MP)
================
*/
s32 func_80047114( s32 id, s32 mode, s32 target )
{
    UnkCtx_80071C48 *ctx;
    UnkStruct_800139CC *e;
    UnkUnit_80071C48 *unit;
    unkCharacter_t *ch;
    s32 result;
    s32 first;
    s32 end;
    s32 n;
    s32 oldHp;
    s32 oldMp;
    s32 i;

    ctx = D_800D2DB8;
    e = func_8004702C( id );
    first = target;
    if ( first < 0 ) {
        first = 0;
    }
    end = target < 0 ? 3 : target + 1;
    if ( D_800D2C50 & 0x40000000 ) {
        result = 1;
        for ( i = first; i < end; i++ ) {
            unit = &ctx->unk_25E8->unk_1C[i];
            if ( id >= 0x48 && id < 0x50 ) {
                unit->unk_4->unk_1 &= ~e->unk_20[0];
                unit->unk_1D[0] &= ~e->unk_20[0];
                unit->unk_1D[1] &= ~e->unk_20[1];
            } else {
                unit->unk_4->unk_1 &= e->unk_2.byte[1];
                unit->unk_1D[0] &= e->unk_2.byte[1];
                unit->unk_1D[1] &= e->unk_4;
            }
            oldHp = unit->unk_4->unk_4;
            if ( e->unk_8[0] != 0 ) {
                if ( e->unk_8[0] == 0xFFFF ) {
                    n = unit->unk_DE[1] * 3;
                    func_80070670( unit, unit->unk_1D, 9 );
                } else {
                    n = e->unk_8[0];
                }
                if ( func_800705D0( unit->unk_1D, 9 ) ) {
                    n = 0;
                }
                if ( func_800705D0( unit->unk_1D, 1 ) ) {
                    n = 0;
                }
                if ( ( unit->unk_4->unk_4 += n ) > unit->unk_4->unk_6 ) {
                    unit->unk_4->unk_4 = unit->unk_4->unk_6;
                }
                func_800700E4( unit );
                ctx->unk_25E8->unk_1C[i].unk_154 = unit->unk_4->unk_4 - oldHp;
                func_8007DDBC( 5, 4, i );
            }
            oldMp = unit->unk_4->unk_8;
            if ( e->unk_8[1] != 0 ) {
                n = e->unk_8[1];
                if ( func_800705D0( unit->unk_1D, 9 ) ) {
                    n = 0;
                }
                if ( ( unit->unk_4->unk_8 += n ) > unit->unk_4->unk_A ) {
                    unit->unk_4->unk_8 = unit->unk_4->unk_A;
                }
                func_80070160( unit );
                if ( e->unk_8[0] == 0 ) {
                    ctx->unk_25E8->unk_1C[i].unk_154 = unit->unk_4->unk_8 - oldMp;
                    func_8007DDBC( 5, 4, i );
                }
            }
            func_8006D880( ctx, i );
        }
    } else {
        result = 0;
        for ( i = first; i < end; i++ ) {
            ch = &D_80133DD8.unk_14[i];
            if ( ch->unk_1 & ~e->unk_2.byte[1] ) {
                ch->unk_1 &= e->unk_2.byte[1];
                result = 1;
            }
            if ( ( id == 0 || id == 1 || id == 2 ) && ( ch->unk_1 & 0x40 ) ) {
                continue;
            }
            if ( e->unk_8[0] != 0 && ch->unk_4 < ch->unk_6 ) {
                ch->unk_4 += e->unk_8[0];
                result = 1;
                if ( ch->unk_4 > ch->unk_6 ) {
                    ch->unk_4 = ch->unk_6;
                }
            }
            if ( e->unk_8[1] != 0 && ch->unk_8 < ch->unk_A ) {
                ch->unk_8 += e->unk_8[1];
                result = 1;
                if ( ch->unk_8 > ch->unk_A ) {
                    ch->unk_8 = ch->unk_A;
                }
            }
        }
    }
    if ( result != 0 ) {
        if ( !func_800470BC( e ) ) {
            result = 2;
        }
        func_80045B58( NULL );
    }
    return result;
}

/*
================
func_800475B8

D_800C7F9C handler: adds entry id's stats to character target (unk_8[0..3] to unk_C..unk_12,
unk_8[8] to unk_1C, which stops at 4), and derives unk_14..unk_1A from them; uses up the entry
then (2 once none are left). 0 when unk_1C was already full
================
*/
s32 func_800475B8( s32 id, s32 mode, s32 target )
{
    unkCharacter_t *ch;
    UnkStruct_800139CC *rec;
    s32 result;

    ch = &D_80133DD8.unk_14[target];
    rec = func_8004702C( id );
    ch->unk_C += rec->unk_8[0];
    ch->unk_E += rec->unk_8[1];
    ch->unk_10 += rec->unk_8[2];
    ch->unk_12 += rec->unk_8[3];
    ch->unk_14 = ch->unk_C;
    ch->unk_16 = ch->unk_E / 2;
    ch->unk_18 = ch->unk_10 / 2;
    ch->unk_1A = ch->unk_12 / 10;
    ch->unk_1C += rec->unk_8[8];
    result = 1;
    if ( ch->unk_1C > 4 ) {
        ch->unk_1C = 4;
        result = 0;
    }
    if ( result != 0 ) {
        if ( func_800470BC( rec ) == 0 ) {
            result = 2;
        }
        func_80045B58( NULL );
    }
    return result;
}

/*
================
func_80047718

D_800C7F9C handler: func_800ABA18 for the menu's choice (unk_E[0], or unk_1A[0] when
D_800D2C50 bit 30 is clear); when that succeeds, uses up the entry and returns 2 once none are
left
================
*/
s32 func_80047718( s32 id, s32 mode, s32 target )
{
    UnkStruct_800139CC *rec;
    s32 result;

    rec = func_8004702C( id );
    if ( D_800D2C50 & 0x40000000 ) {
        result = func_800ABA18( D_800D2C58->unk_E[0] );
    } else {
        result = func_800ABA18( D_800D2C58->unk_1A[0] );
    }
    if ( result != 0 && func_800470BC( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
func_800477B4

D_800C7F9C handler: takes one from the unk_1 of character 1's list record chosen in the menu
(unk_E[1], or unk_1A[1] when D_800D2C50 bit 30 is clear; low four bits) while more than one is
left; then uses up the entry, 2 once none are left. 0 when nothing was taken
================
*/
s32 func_800477B4( s32 id, s32 mode, s32 target )
{
    UnkStruct_800139CC *rec;
    unkList1_t *e;
    s32 slot;
    s32 result;

    rec = func_8004702C( id );
    if ( D_800D2C50 & 0x40000000 ) {
        slot = D_800D2C58->unk_E[1];
    } else {
        slot = D_800D2C58->unk_1A[1];
    }
    e = &D_80133DD8.unk_3A4[slot & 0xF];
    result = 0;
    if ( e->unk_1 > 1 ) {
        e->unk_1--;
        result = 1;
    }
    if ( result != 0 && func_800470BC( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
func_80047874
================
*/
s32 func_80047874( s32 arg0, s32 arg1, s32 arg2 )
{
    func_800A67B0( 12, ( D_800D2FB4 & WORLD_MAP_MASK ) - 1, 0 );
    return 1;
}

/*
================
func_800478AC

D_800C7F9C handler: in battle (D_800D2C50 bit 30) caps the battle's state value 5 at 3 and
sets its state bit 5 once it gets there; elsewhere starts script 7 or 8 at random; 1
================
*/
s32 func_800478AC( void )
{
    UnkCtx_80071C48 *ctx;
    u8 *bits;

    ctx = D_800D2DB8;
    if ( D_800D2C50 & 0x40000000 ) {
        bits = ctx->unk_25EC.unk_0;
        if ( ctx->unk_25EC.unk_12[5] >= 3 ) {
            ctx->unk_25EC.unk_12[5] = 3;
            func_80070600( NULL, bits, 5 );
        }
    } else {
        func_800502E0( ( rand() & 1 ) + 7 );
    }
    return 1;
}

/*
================
func_80047928

D_800C7F9C handler: probes the ground (func_80043024) at four points in front of the party
leader (x +- 7, z - 8 and z - 24); flag 0x1ED is cleared when one is ground 0x1000, 0x3000 or
0x4000 or an actor stands 16 ahead, else set. Flag 0x1EE follows flag 1 of the func_8003A7D8
actor of kind 2, if there is one; then starts the map's script 1; 1

================
*/
s32 func_80047928( void )
{
    unkGame_t *game;
    unk80133EBC_t *leader;
    s32 ground[4];
    s32 x;
    s32 z;
    s32 right;
    s32 left;
    s32 n;

    game = &D_80133DD8;
    leader = D_80133DD8.unk_408;
    z = leader->unk_0.unk_8;
    x = leader->unk_0.unk_4;
    right = x + 7;
    leader->unk_0.unk_8 = z - 8;
    leader->unk_0.unk_4 = right;
    func_80043024( game, 0, 0 );
    left = x - 7;
    ground[0] = D_800D3048[0];
    leader->unk_0.unk_4 = left;
    func_80043024( game, 0, 0 );
    ground[1] = D_800D3048[0];
    leader->unk_0.unk_8 = z - 24;
    leader->unk_0.unk_4 = right;
    func_80043024( game, 0, 0 );
    ground[2] = D_800D3048[0];
    leader->unk_0.unk_4 = left;
    func_80043024( game, 0, 0 );
    ground[3] = D_800D3048[0];
    leader->unk_0.unk_4 = x;
    leader->unk_0.unk_8 = z;
    if ( ground[0] == 0x1000 || ground[0] == 0x3000 || ground[0] == 0x4000
         || ground[1] == 0x1000 || ground[1] == 0x3000 || ground[1] == 0x4000
         || ground[2] == 0x1000 || ground[2] == 0x3000 || ground[2] == 0x4000
         || ground[3] == 0x1000 || ground[3] == 0x3000 || ground[3] == 0x4000
         || func_800449B0( 0, -16 ) ) {
        func_80050E04( 0x1ED );
    } else {
        func_80050DC0( 0x1ED );
    }
    n = func_8003A7D8( 2 );
    if ( n != 0 ) {
        if ( Fld_GetActor( n - 1 )->unk_3C.unk_0 & 1 ) {
            func_80050DC0( 0x1EE );
        } else {
            func_80050E04( 0x1EE );
        }
    }
    func_80050354( 1 );
    return 1;
}

/*
================
func_80047B24

D_800C7F9C handler: sets the battle's state bit 6, then uses up the entry; 1, or 2 when none
are left
================
*/
s32 func_80047B24( s32 id, s32 arg1, s32 arg2 )
{
    UnkStruct_800139CC *rec;
    s32 result;

    rec = func_8004702C( id );
    result = 1;
    func_80070600( NULL, D_800D2DB8->unk_25EC.unk_0, 6 );
    if ( func_800470BC( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
func_80047B88

D_800C7F9C handler: when the battle's current party unit has unk_F9 1 and unk_0 2, its command
becomes kind 3 with the entry's unk_1E (func_8006F100) and func_8007D660 effect 0x26 shows it,
else effect 0x25; uses up the entry; how many are left
================
*/
s32 func_80047B88( s32 id, s32 mode, s32 target )
{
    UnkStruct_800139CC *rec;
    UnkCtx_80071C48 *ctx;
    UnkUnit_80071C48 *unit;

    rec = func_8004702C( id );
    ctx = D_800D2DB8;
    unit = &ctx->unk_25E8->unk_1C[ctx->unk_30];
    if ( unit->unk_F9 == 1 && unit->unk_0 == 2 ) {
        unit->unk_128->unk_0 = 3;
        unit->unk_128->unk_1 = rec->unk_1E;
        func_8006F100( ctx, unit, 3 );
        // RULE-EXCEPTION: R25, seven arguments here and six below, in one function (6C9EC.h)
        func_8007D660( 0x26, 0, ctx->unk_30, unit->unk_128->unk_1, 0, 0, 0 );
    } else {
        func_8007D660( 0x25, 0, 0, 0, 0, 0 );
    }
    return func_800470BC( rec );
}

/*
================
func_80047C88

D_800C7F9C handler: when the battle's current party unit has unk_F9 1 and unk_0 2, clears its
state bit 0 and runs func_8007FA2C( 1 ). Looks entry id up first (func_8004702C) and drops it
================
*/
s32 func_80047C88( s32 id )
{
    UnkCtx_80071C48 *ctx;
    UnkUnit_80071C48 *unit;

    func_8004702C( id );
    ctx = D_800D2DB8;
    unit = &ctx->unk_25E8->unk_1C[ctx->unk_30];
    if ( unit->unk_F9 == 1 && unit->unk_0 == 2 ) {
        func_80070670( unit, unit->unk_1D, 0 );
        func_8007FA2C( 1 );
    }
    // R36: no return; it falls off the end with $v0 live, as retail (a K&R implicit int)
}

/*
================
func_80047D0C

D_800C7F9C handler: starts func_8007D660 effect 0x25 and uses up the entry; how many are left
================
*/
s32 func_80047D0C( s32 id, s32 mode, s32 target )
{
    UnkStruct_800139CC *rec;

    rec = func_8004702C( id );
    func_8007D660( 0x25, 0, 0, 0, 0, 0 );
    return func_800470BC( rec );
}

/*
================
func_80047D58

Uses the entry of the current list slot (D_800D2C58->unk_C): runs its D_800C7F9C handler in
mode 4, on the character in party slot D_800D2C58->unk_4 unless the entry's flags have bit 3
(target -1); 0 when the slot is empty, -1 when the entry has no handler
================
*/
s32 func_80047D58( void )
{
    s32 id;
    s32 target;

    if ( D_80133DD8.unk_274[D_800D2C58->unk_C] == 0 ) {
        return 0;
    }
    id = D_800D2C58->unk_8;
    if ( func_80047090( id ) & 8 ) {
        target = -1;
    } else {
        target = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_4];
    }
    if ( D_800C7F9C[id] == NULL ) {
        return -1;
    }
    return D_800C7F9C[id]( id, 4, target );
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80047E08);
#ifdef NON_MATCHING
/*
================
func_80047E08

Uses the entry of unit's command from battle: runs its D_800C7F9C handler with the command's
list slot and character in the menu state, which is restored after; ctx is not read

NON_MATCHING: only the frame: retail reserves 0x20 more bytes below the saved registers
that nothing reads or writes (an unused stack area, AGENTS.md deferred decisions). make eucheck:
source (EU the same 0x20), but no type of the function or its family fills 0x20 as one type or
an array of one (the D_800C7F9C handlers declare only s32 ground[4]), so decision Q does not apply
================
*/
s32 func_80047E08( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 id;
    s32 group;
    s32 slot;
    s32 savedSlot;
    s32 savedChar;
    s32 result;

    id = unit->unk_128->unk_1;
    group = unit->unk_128->unk_4;
    slot = unit->unk_128->unk_6;
    savedSlot = D_800D2C58->unk_C;
    D_800D2C58->unk_C = unit->unk_128->unk_2;
    savedChar = D_800D2C58->unk_E[0];
    D_800D2C58->unk_E[0] = unit->unk_128->unk_3;
    if ( group == -3 ) {
        result = D_800C7F9C[id]( id, -3, 0 );
    } else if ( group == 4 ) {
        result = D_800C7F9C[id]( id, 4, slot );
    } else {
        result = D_800C7F9C[id]( id, group, slot );
    }
    D_800D2C58->unk_C = savedSlot;
    D_800D2C58->unk_E[0] = savedChar;
    return result;
}
#endif

/*
================
func_80047EE4

The D_800173E4 entry of id
================
*/
UnkEntry_800173E4 *func_80047EE4( s32 id )
{
    return &D_800173E4[id];
}

/*
================
func_80047F00

Bit 0 (bit 1 when D_800D2C50 bit 30 is clear) of the D_800173E4 entry of id
================
*/
s32 func_80047F00( s32 id )
{
    u32 flags;

    flags = func_80047EE4( id )->unk_6_0;
    if ( !( D_800D2C50 & 0x40000000 ) ) {
        return flags & 2;
    }
    return flags & 1;
}

/*
================
func_80047F48

The 5-bit field at bit 2 of the D_800173E4 entry of id
================
*/
s32 func_80047F48( s32 id )
{
    return func_80047EE4( id )->unk_6_2;
}

/*
================
func_80047F74

1 when character 2 can pay the cost of the D_800173E4 entry of id from its unk_8 (never while
its flags 0x30 are set)
================
*/
s32 func_80047F74( s32 id )
{
    s32 ok;

    ok = 0;
    if ( !( D_80133DD8.unk_14[2].unk_1 & 0x30 ) ) {
        ok = D_80133DD8.unk_14[2].unk_8 - func_80047EE4( id )->unk_1 >= 0;
    }
    return ok;
}

/*
================
func_80047FC4

Takes the cost of entry e (its unk_1) from character 2's unk_8; 1 while enough is left for
another
================
*/
s32 func_80047FC4( UnkEntry_800173E4 *e )
{
    D_80133DD8.unk_14[2].unk_8 -= e->unk_1;
    return D_80133DD8.unk_14[2].unk_8 - e->unk_1 >= 0;
}

/*
================
func_80047FFC

Adds n to unit->unk_C, at most up to unit->unk_10 and at most 9999; returns what was added
================
*/
s32 func_80047FFC( UnkUnit_80071C48 *unit, s32 n )
{
    if ( unit->unk_C + n > unit->unk_10 ) {
        n = unit->unk_10 - unit->unk_C;
    }
    if ( n >= 10000 ) {
        n = 9999;
    }
    unit->unk_C += n;
    return n;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80048038);
#ifdef NON_MATCHING
/*
================
func_80048038

D_800C839C handler, a healing entry: takes the states the entry's masks clear off unit (in
battle) or off the characters from slot (all three when slot < 0). In battle the unit heals by
unk_8[0] times the acting unit's unk_DE[2] (ids 0x24, 0x25, 0x57: fully; not while its state
bit 9 or 1 is set; 0x27, 0x58 do not heal) and its slot is updated; 1. Elsewhere each
character heals unk_4 by unk_8[0] times character 2's stat 2 (0x25, 0x57: fully; 5, 0x25,
0x26, 0x57 skip a character with flag 0x40), then the entry is paid (func_80047FC4); 0 when
nothing changed, 2 once the entry runs out

NON_MATCHING: registers only (call set, CFG and frame match). Retail keeps the heal amount
and the result in one register, as one variable (an R30 case, as in 97C70); with that, slot and
its clamped copy first sit in s6 and s3 where GCC gives s3 and s6, and the loop's temporaries
shift by one register. Tried: the declaration order, the amount as a ternary or inverted if.
e = ... before first = slot gives retail's prologue (slot s6, first s3: slot stays CSE's canonical
copy), but i loses its a3 preference (26 words)
Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8, u8;
func_8007E340 closed with a u8 flag): none closer than the base
Lane 101 (2026-12-17): result = 1 after the clamp instead of before it leaves US at 23 words and
brings EU (cdk) from 33 to 25; US and EU now show the same residue (make why: source spelling):
the slot/first prologue swap and the loop shift (retail: ch a2, ch->unk_4 a1; ours: ch a1). Tried
without effect: first = slot < 0 ? 0 : slot (before or after e), if ( slot < 0 ) first = 0,
if ( ( first = slot ) < 0 ), first/end in one if/else or with defaults and if ( slot >= 0 ) (both
much worse), end as if/else, a separate amount local (R30 split: 63 words), a pointer loop
(69), ch = D_80133DD8.unk_14 + i, the compare and clamp operands swapped, -( unk_4 - unk_6 ).
US keeps 8 unread frame bytes (artefact; EU 0). Open
================
*/
s32 func_80048038( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkEntry_800173E4 *e;
    UnkCtx_80071C48 *ctx;
    UnkUnit_80071C48 *actor;
    unkCharacter_t *ch;
    s32 first;
    s32 end;
    s32 result;
    s32 i;

    first = slot;
    e = &D_800173E4[id];
    if ( first < 0 ) {
        first = 0;
    }
    end = slot < 0 ? 3 : slot + 1;
    result = 0;
    if ( D_800D2C50 & 0x40000000 ) {
        if ( unit->unk_4 != NULL ) {
            unit->unk_4->unk_1 &= e->unk_7;
        }
        unit->unk_1D[0] &= e->unk_7;
        unit->unk_1D[1] &= e->unk_8[2];
        ctx = D_800D2DB8;
        actor = &ctx->unk_50.unk_14[ctx->unk_2C].unk_1C[ctx->unk_30];
        if ( id == 0x24 || id == 0x25 || id == 0x57 ) {
            result = unit->unk_10 - unit->unk_C;
        } else {
            result = e->unk_8[0] * actor->unk_DE[2];
        }
        if ( func_800705D0( unit->unk_1D, 9 ) ) {
            result = 0;
        }
        if ( func_800705D0( unit->unk_1D, 1 ) ) {
            result = 0;
        }
        if ( id != 0x27 && id != 0x58 ) {
            unit->unk_154 = func_80047FFC( unit, result );
            func_8007DDBC( 5, group, slot );
            func_8007012C( unit );
        }
        if ( unit->unk_4 != NULL ) {
            func_8006D880( ctx, unit->unk_0 );
        } else {
            func_8006D7B4( ctx, unit );
        }
        result = 1;
    } else {
        func_80046274( &D_80133DD8.unk_14[2], -1, -1 );
        for ( i = first; i < end; i++ ) {
            ch = &D_80133DD8.unk_14[i];
            if ( ch->unk_1 & ~e->unk_7 ) {
                ch->unk_1 &= e->unk_7;
                result = 1;
            }
            if ( ( id == 5 || id == 0x25 || id == 0x26 || id == 0x57 ) && ( ch->unk_1 & 0x40 ) ) {
                continue;
            }
            if ( e->unk_4 != 0 && ch->unk_4 < ch->unk_6 ) {
                if ( id == 0x25 || id == 0x57 ) {
                    result = ch->unk_6 - ch->unk_4;
                } else {
                    result = e->unk_8[0] * D_801064C0[0][2];
                }
                ch->unk_4 += result;
                if ( ch->unk_4 > ch->unk_6 ) {
                    ch->unk_4 = ch->unk_6;
                }
                result = 1;
            }
        }
        if ( result != 0 && !func_80047FC4( e ) ) {
            result = 2;
        }
    }
    return result;
}
#endif

/*
================
func_800483A0

D_800C839C handler: func_800350A8 on the game state, then pays the D_800173E4 entry of id
(func_80047FC4); 1
================
*/
s32 func_800483A0( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    func_800350A8( &D_80133DD8, 1 );
    func_80047FC4( e );
    return 1;
}

/*
================
func_800483F4

D_800C839C handler: func_80034914 on the game state, then pays the D_800173E4 entry of id
(func_80047FC4); 1
================
*/
s32 func_800483F4( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    func_80034914( &D_80133DD8 );
    func_80047FC4( e );
    return 1;
}

/*
================
func_80048444

D_800C839C handler: func_80034DAC on the game state, then pays the D_800173E4 entry of id
(func_80047FC4); 1
================
*/
s32 func_80048444( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    func_80034DAC( &D_80133DD8 );
    func_80047FC4( e );
    return 1;
}

/*
================
func_80048494

D_800C839C handler: sets state bit 12 of unit and raises its value by the D_800173E4 entry of
id, to 1000 at most; func_8007D660 effect 0x2C shows the rise; 1
================
*/
s32 func_80048494( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 12 );
    old = unit->unk_5C[12];
    unit->unk_5C[12] += e->unk_4;
    if ( unit->unk_5C[12] > 1000 ) {
        unit->unk_5C[12] = 1000;
    }
    func_8007D660( 0x2C, arg2, arg3, unit->unk_5C[12] - old, 0, 0 );
    return 1;
}

/*
================
func_8004854C

D_800C839C handler: sets state bit 16 of unit and raises its value by the D_800173E4 entry of
id, to 1000 at most; func_8007D660 effect 0x2B shows the rise; 1
================
*/
s32 func_8004854C( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 16 );
    old = unit->unk_5C[16];
    unit->unk_5C[16] += e->unk_4;
    if ( unit->unk_5C[16] > 1000 ) {
        unit->unk_5C[16] = 1000;
    }
    func_8007D660( 0x2B, arg2, arg3, unit->unk_5C[16] - old, 0, 0 );
    return 1;
}

/*
================
func_80048604

D_800C839C handler: sets state bit 17 of unit, its counter from the D_800173E4 entry of id; 1
================
*/
s32 func_80048604( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 17 );
    unit->unk_24[17] = e->unk_8[0];
    return 1;
}

/*
================
func_80048660

D_800C839C handler: sets state bit 18 of the unit (func_80070600); 1
================
*/
s32 func_80048660( UnkUnit_80071C48 *unit )
{
    func_80070600( unit, unit->unk_1D, 18 );
    return 1;
}

/*
================
func_80048684

D_800C839C handler: clears state bit 9 of the unit and heals it by three times its stat
unk_DE[1], up to unk_10; shows the amount healed (func_8007DDBC kind 5 at group, slot); 1
================
*/
s32 func_80048684( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48 *ctx;
    s32 old;

    ctx = D_800D2DB8;
    func_80070670( unit, unit->unk_1D, 9 );
    old = unit->unk_C;
    unit->unk_C += unit->unk_DE[1] * 3;
    if ( unit->unk_C > unit->unk_10 ) {
        unit->unk_C = unit->unk_10;
    }
    unit->unk_154 = unit->unk_C - old;
    func_8007DDBC( 5, group, slot );
    func_8007012C( unit );
    if ( unit->unk_4 != NULL ) {
        func_8006D880( ctx, unit->unk_0 );
    }
    return 1;
}

/*
================
func_8004874C

D_800C839C handler: sets the battle's state bit 0 and clears state bit 8 of every unit of
group 4; 1
================
*/
s32 func_8004874C( UnkUnit_80071C48 *unit, s32 id )
{
    UnkCtx_80071C48 *ctx;
    UnkUnit_80071C48 *u;
    s32 i;

    ctx = D_800D2DB8;
    func_80070600( NULL, ctx->unk_25EC.unk_0, 0 );
    for ( i = 0; i < ctx->unk_50.unk_14[4].unk_A; i++ ) {
        u = &ctx->unk_50.unk_14[4].unk_1C[ctx->unk_50.unk_14[4].unk_C[i]];
        func_80070670( u, u->unk_1D, 8 );
    }
    return 1;
}

/*
================
func_800487F0

D_800C839C handler: sets one of the battle's flag bits 1..7 (value 1 of the battle's state
record): the one of the status mask of the unit's entry (D_800139CC unk_2.byte[1]) when the
current unit has a definition and that bit is still clear, else a random clear one;
func_8007D660 effect 0x36 shows it; 1
================
*/
s32 func_800487F0( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkCtx_80071C48 *ctx;
    UnkUnit_80071C48 *cur;
    UnkState_80080554 *state;
    s32 i;      // RULE-EXCEPTION: R30, the entry, then the loop counter: retail keeps both in a1
    u16 flags;
    s32 n;

    ctx = D_800D2DB8;
    n = 0;
    cur = &ctx->unk_50.unk_14[ctx->unk_2C].unk_1C[ctx->unk_30];
    state = &ctx->unk_25EC;
    if ( cur->unk_4 != NULL ) {
        i = unit->unk_4->unk_24[1];
        if ( i >= 0 ) {
            n = D_800139CC[i].unk_2.byte[1];
        }
    }
    if ( n == 0 || ( state->unk_12[1] & n ) ) {
        n = rand() % 7;
        flags = state->unk_12[1];
        for ( i = 0; i < 7; i++ ) {
            if ( !( ( flags >> ( n + 1 ) ) & 1 ) ) {
                break;
            }
            n = ( n + 1 ) % 7;
        }
        state->unk_12[1] = flags | ( 1 << ( n + 1 ) );
    } else {
        state->unk_12[1] |= n;
        // RULE-EXCEPTION: R30, retail turns the mask into its bit number in the same register
        for ( i = 0; i < 7; i++ ) {
            if ( ( n >> ( i + 1 ) ) & 1 ) {
                n = i;
                break;
            }
        }
    }
    func_8007D660( 0x36, arg2, arg3, n + 1, 0, 0 );
    return 1;
}

/*
================
func_800489BC

D_800C839C handler: clears state bit 21 of unit, sets bit 20, and starts func_8007D660 effect
0x2E; 1
================
*/
s32 func_800489BC( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    func_80070670( unit, unit->unk_1D, 21 );
    func_80070600( unit, unit->unk_1D, 20 );
    func_8007D660( 0x2E, arg2, arg3, 0, 0, 0 );
    return 1;
}

/*
================
func_80048A40

D_800C839C handler: clears state bit 20 of unit, sets bit 21, and starts func_8007D660 effect
0x2D; 1
================
*/
s32 func_80048A40( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    func_80070670( unit, unit->unk_1D, 20 );
    func_80070600( unit, unit->unk_1D, 21 );
    func_8007D660( 0x2D, arg2, arg3, 0, 0, 0 );
    return 1;
}

/*
================
func_80048AC4

D_800C839C handler: sets state bit 22 of unit and raises its value by the D_800173E4 entry of
id, to 10000 at most; func_8007D660 effect 0x2F shows the rise; 1
================
*/
s32 func_80048AC4( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 22 );
    old = unit->unk_5C[22];
    unit->unk_5C[22] += e->unk_4;
    if ( unit->unk_5C[22] > 10000 ) {
        unit->unk_5C[22] = 10000;
    }
    func_8007D660( 0x2F, arg2, arg3, unit->unk_5C[22] - old, 0, 0 );
    return 1;
}

/*
================
func_80048B7C

D_800C839C handler: sets state bit 23 of unit, its counter from the D_800173E4 entry of id; 1
================
*/
s32 func_80048B7C( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 23 );
    unit->unk_24[23] = e->unk_8[0];
    return 1;
}

/*
================
func_80048BD8

D_800C839C handler: sets state bit 24 of unit and raises its value by the D_800173E4 entry of
id, to 100 at most; func_8007D660 effect 0x31 shows the rise; 1
================
*/
s32 func_80048BD8( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 24 );
    old = unit->unk_5C[24];
    unit->unk_5C[24] += e->unk_4;
    if ( unit->unk_5C[24] > 100 ) {
        unit->unk_5C[24] = 100;
    }
    func_8007D660( 0x31, arg2, arg3, unit->unk_5C[24] - old, 0, 0 );
    return 1;
}

/*
================
func_80048C90

D_800C839C handler: sets state bit 14 of unit and raises its value by the D_800173E4 entry of
id, to 1000 at most; func_8007D660 effect 0x30 shows the rise; 1
================
*/
s32 func_80048C90( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 14 );
    old = unit->unk_5C[14];
    unit->unk_5C[14] += e->unk_4;
    if ( unit->unk_5C[14] > 1000 ) {
        unit->unk_5C[14] = 1000;
    }
    func_8007D660( 0x30, arg2, arg3, unit->unk_5C[14] - old, 0, 0 );
    return 1;
}

/*
================
func_80048D48

D_800C839C handler: by the chance in the D_800173E4 entry of id, sets state bit 12 of unit and
lowers its value by the entry's amount, to -100 at least; func_8007D660 effect 0x33 shows the
drop; 1
================
*/
s32 func_80048D48( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    if ( func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 12 );
        old = unit->unk_5C[12];
        unit->unk_5C[12] -= e->unk_4;
        if ( unit->unk_5C[12] < -100 ) {
            unit->unk_5C[12] = -100;
        }
        func_8007D660( 0x33, arg2, arg3, old - unit->unk_5C[12], 0, 0 );
    }
    return 1;
}

/*
================
func_80048E14

D_800C839C handler: by the chance in the D_800173E4 entry of id, sets state bit 14 of unit and
lowers its value by the entry's amount, to -100 at least; func_8007D660 effect 0x32 shows the
drop; 1
================
*/
s32 func_80048E14( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    if ( func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 14 );
        old = unit->unk_5C[14];
        unit->unk_5C[14] -= e->unk_4;
        if ( unit->unk_5C[14] < -100 ) {
            unit->unk_5C[14] = -100;
        }
        func_8007D660( 0x32, arg2, arg3, old - unit->unk_5C[14], 0, 0 );
    }
    return 1;
}

/*
================
func_80048EE0

D_800C839C handler: unless the unit's stats have flag 0x8000 or func_8007FEF0 refuses mode 8,
sets its state bit 8 by the chance in the D_800173E4 entry of id, with the entry's counter, as
func_80049EFC does for mode 8; 1
================
*/
s32 func_80048EE0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48 *ctx;
    UnkEntry_800173E4 *e;

    ctx = D_800D2DB8;
    e = &D_800173E4[id];
    if ( !( unit->unk_8->unk_88 & 0x8000 ) && !func_8007FEF0( unit, 8 )
         && func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 8 );
        unit->unk_24[8] = e->unk_8[0];
        func_8006DE08( 0, group, slot );
        func_8006DEA4( 0, group, slot );
        func_80070670( unit, unit->unk_1D, 0x2B );
        func_8006DCA0( ctx, unit->unk_1D0, -1, 1 );
    }
    return 1;
}

/*
================
func_80048FF0

Returns 1
================
*/
s32 func_80048FF0( void )
{
    return 1;
}

/*
================
func_80048FF8

Clears a fixed set of unit's state bits: 11..14, 16, 24 and 28 only while their value is not
negative, 17, 22, 23, 30, 31, 46, 47 with their counter, 40 with its value, 18 with its
model record (func_80080800); and the battle's state bit 1
================
*/
void func_80048FF8( UnkUnit_80071C48 *unit )
{
    UnkState_80080554 *state;

    state = &D_800D2DB8->unk_25EC;
    if ( func_800705D0( unit->unk_1D, 12 ) && unit->unk_5C[12] >= 0 ) {
        func_80070670( unit, unit->unk_1D, 12 );
    }
    if ( func_800705D0( unit->unk_1D, 16 ) && unit->unk_5C[16] >= 0 ) {
        func_80070670( unit, unit->unk_1D, 16 );
    }
    if ( func_800705D0( unit->unk_1D, 11 ) && unit->unk_5C[11] >= 0 ) {
        func_80070670( unit, unit->unk_1D, 11 );
    }
    if ( func_800705D0( unit->unk_1D, 14 ) && unit->unk_5C[14] >= 0 ) {
        func_80070670( unit, unit->unk_1D, 14 );
    }
    if ( func_800705D0( unit->unk_1D, 24 ) && unit->unk_5C[24] >= 0 ) {
        func_80070670( unit, unit->unk_1D, 24 );
    }
    if ( func_800705D0( unit->unk_1D, 13 ) && unit->unk_5C[13] >= 0 ) {
        func_80070670( unit, unit->unk_1D, 13 );
    }
    // BUG: clears bit 13 again where the counter is bit 17's
    if ( func_800705D0( unit->unk_1D, 17 ) ) {
        unit->unk_24[17] = 0;
        func_80070670( unit, unit->unk_1D, 13 );
    }
    if ( func_800705D0( unit->unk_1D, 20 ) ) {
        func_80070670( unit, unit->unk_1D, 20 );
    }
    if ( func_800705D0( unit->unk_1D, 21 ) ) {
        func_80070670( unit, unit->unk_1D, 21 );
    }
    if ( func_800705D0( unit->unk_1D, 22 ) ) {
        unit->unk_24[22] = 0;
        func_80070670( unit, unit->unk_1D, 22 );
    }
    if ( func_800705D0( unit->unk_1D, 23 ) ) {
        unit->unk_24[23] = 0;
        func_80070670( unit, unit->unk_1D, 23 );
    }
    if ( func_800705D0( unit->unk_1D, 26 ) ) {
        func_80070670( unit, unit->unk_1D, 26 );
    }
    if ( func_800705D0( unit->unk_1D, 30 ) ) {
        unit->unk_24[30] = 0;
        func_80070670( unit, unit->unk_1D, 30 );
    }
    if ( func_800705D0( unit->unk_1D, 28 ) && unit->unk_5C[28] >= 0 ) {
        func_80070670( unit, unit->unk_1D, 28 );
    }
    if ( func_800705D0( unit->unk_1D, 29 ) ) {
        func_80070670( unit, unit->unk_1D, 29 );
    }
    if ( func_800705D0( unit->unk_1D, 31 ) ) {
        unit->unk_24[31] = 0;
        func_80070670( unit, unit->unk_1D, 31 );
    }
    if ( func_800705D0( unit->unk_1D, 40 ) ) {
        unit->unk_5C[40] = 0;
        func_80070670( unit, unit->unk_1D, 40 );
    }
    if ( func_800705D0( unit->unk_1D, 18 ) ) {
        func_80070670( unit, unit->unk_1D, 18 );
        func_80080800( unit, &D_800D2C3C[unit->unk_1D0] );
    }
    if ( func_800705D0( state->unk_0, 1 ) ) {
        func_80070670( NULL, state->unk_0, 1 );
    }
    if ( func_800705D0( unit->unk_1D, 46 ) ) {
        unit->unk_24[46] = 0;
        func_80070670( unit, unit->unk_1D, 46 );
    }
    if ( func_800705D0( unit->unk_1D, 47 ) ) {
        unit->unk_24[47] = 0;
        func_80070670( unit, unit->unk_1D, 47 );
    }
}

/*
================
func_800493C4

D_800C839C handler: by the D_800173E4 chance of id, clears a set of the unit's states
(func_80048FF8) and starts func_8007D660 effect 0x35; 1
================
*/
s32 func_800493C4( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    if ( func_8006C054( 100, D_800173E4[id].unk_8[1] ) ) {
        func_80048FF8( unit );
        func_8007D660( 0x35, group, slot, 0, 0, 0 );
        func_8006D7B4( ctx, unit );
    }
    return 1;
}

/*
================
func_8004946C

D_800C839C handler: unless the unit's stats have flag 0x8000 or its unk_F5 bit 25 is set, sets
its state bit 25 by the chance in the D_800173E4 entry of id, with the entry's counter; 1
================
*/
s32 func_8004946C( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    if ( !( unit->unk_8->unk_88 & 0x8000 ) && !func_800705D0( unit->unk_F5, 25 )
         && func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 25 );
        unit->unk_24[25] = e->unk_8[0];
    }
    return 1;
}

/*
================
func_80049508

D_800C839C handler: unless func_8007FEF0 refuses mode 7, sets state bit 7 of unit by the
chance in the D_800173E4 entry of id, then func_8006D880 for its slot when it has a definition
and func_8007D660 effect 0x45; 1
================
*/
s32 func_80049508( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkCtx_80071C48 *ctx;
    UnkEntry_800173E4 *e;

    ctx = D_800D2DB8;
    e = &D_800173E4[id];
    if ( !func_8007FEF0( unit, 7 ) && func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 7 );
        if ( unit->unk_4 != NULL ) {
            func_8006D880( ctx, unit->unk_0 );
        }
        func_8007D660( 0x45, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
func_800495E0

D_800C839C handler: unless the unit's stats have flag 0x8000 or func_8007FEF0 refuses mode 4,
sets its state bit 4 by the chance in the D_800173E4 entry of id, with the entry's counter, as
func_80049EFC does for mode 4; 1
================
*/
s32 func_800495E0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48 *ctx;
    UnkEntry_800173E4 *e;

    ctx = D_800D2DB8;
    e = &D_800173E4[id];
    if ( !( unit->unk_8->unk_88 & 0x8000 ) && !func_8007FEF0( unit, 4 )
         && func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 4 );
        unit->unk_24[4] = e->unk_8[0];
        if ( func_800705D0( unit->unk_1D, 3 ) || func_800705D0( unit->unk_1D, 8 ) ) {
            func_8006DE08( 0, unit->unk_2, unit->unk_0 );
        } else {
            func_80083B1C( ctx, unit->unk_110 );
        }
        unit->unk_10D = 0;
        func_8006DEA4( 0, group, slot );
    }
    return 1;
}

/*
================
func_80049704

D_800C839C handler: unless the unit's stats have flag 0x8000 or func_8007FEF0 refuses mode 2,
sets its state bit 2 by the chance in the D_800173E4 entry of id and starts func_8007D660
effect 0x34; 1
================
*/
s32 func_80049704( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    if ( !( unit->unk_8->unk_88 & 0x8000 ) && !func_8007FEF0( unit, 2 )
         && func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 2 );
        func_8007D660( 0x34, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
func_800497C8

D_800C839C handler: sets state bit 26 of the unit (func_80070600); 1
================
*/
s32 func_800497C8( UnkUnit_80071C48 *unit )
{
    func_80070600( unit, unit->unk_1D, 26 );
    return 1;
}

/*
================
func_800497EC

D_800C839C handler: unless state bit 11 of unit is set, sets it, raises its value by the
D_800173E4 entry of id (to 100 at most), takes its counter from the entry and starts
func_8007D660 effect 0x39; 1
================
*/
s32 func_800497EC( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    if ( !func_800705D0( unit->unk_1D, 11 ) ) {
        func_80070600( unit, unit->unk_1D, 11 );
        unit->unk_5C[11] += e->unk_4;
        if ( unit->unk_5C[11] > 100 ) {
            unit->unk_5C[11] = 100;
        }
        unit->unk_24[11] = e->unk_8[0];
        func_8007D660( 0x39, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
func_800498CC

D_800C839C handler: sets state bit 28 of unit and raises its value by the D_800173E4 entry of
id, to 100 at most; func_8007D660 effect 0x3A shows the rise; 1
================
*/
s32 func_800498CC( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 28 );
    old = unit->unk_5C[28];
    unit->unk_5C[28] += e->unk_4;
    if ( unit->unk_5C[28] > 100 ) {
        unit->unk_5C[28] = 100;
    }
    func_8007D660( 0x3A, arg2, arg3, unit->unk_5C[28] - old, 0, 0 );
    return 1;
}

/*
================
func_80049984

D_800C839C handler: sets the battle's state bit 2, its counter from the D_800173E4 entry of id; 1
================
*/
s32 func_80049984( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;
    UnkCtx_80071C48 *ctx;

    e = &D_800173E4[id];
    ctx = D_800D2DB8;
    func_80070600( NULL, ctx->unk_25EC.unk_0, 2 );
    ctx->unk_25EC.unk_2[2] = e->unk_8[0];
    return 1;
}

/*
================
func_800499E8

D_800C839C handler: sets state bit 29 of the unit (func_80070600); 1
================
*/
s32 func_800499E8( UnkUnit_80071C48 *unit )
{
    func_80070600( unit, unit->unk_1D, 29 );
    return 1;
}

/*
================
func_80049A0C

D_800C839C handler: sets state bit 30 of unit, its counter from the D_800173E4 entry of id; 1
================
*/
s32 func_80049A0C( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 30 );
    unit->unk_24[30] = e->unk_8[0];
    return 1;
}

/*
================
func_80049A68

D_800C839C handler: sets state bit 31 of unit, its counter from the D_800173E4 entry of id; 1
================
*/
s32 func_80049A68( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    func_80070600( unit, unit->unk_1D, 31 );
    unit->unk_24[31] = e->unk_8[0];
    return 1;
}

/*
================
func_80049AC4

Sets state bit 0x28 of unit, with unit->unk_10 as its value
================
*/
s32 func_80049AC4( UnkUnit_80071C48 *unit )
{
    func_80070600( unit, unit->unk_1D, 0x28 );
    unit->unk_5C[0x28] = unit->unk_10;
    return 1;
}

/*
================
func_80049B00

D_800C839C handler: unless the unit's stats have flag 0x8000, sets its state bit 42 and starts
func_8007D660 effect 0x3E; 1
================
*/
s32 func_80049B00( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    if ( !( unit->unk_8->unk_88 & 0x8000 ) ) {
        func_80070600( unit, unit->unk_1D, 42 );
        func_8007D660( 0x3E, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
func_80049B70

D_800C839C handler: gives unit a share of what the acting unit lacks of its unk_10 (half of it
over group's unit count, plus 1, at most unit->unk_C), kept in both units' unk_154; 1
================
*/
s32 func_80049B70( UnkUnit_80071C48 *unit, s32 id, s32 group )
{
    UnkCtx_80071C48 *ctx;
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *actor;
    s32 lack;
    s32 n;
    s32 share;

    ctx = D_800D2DB8;
    grp = &ctx->unk_50.unk_14[group];
    actor = &ctx->unk_50.unk_14[ctx->unk_2C].unk_1C[ctx->unk_30];
    lack = actor->unk_10 - actor->unk_C;
    n = lack / 2 / grp->unk_A + 1;
    share = unit->unk_C;
    if ( n < share ) {
        share = n;
    }
    if ( actor->unk_C + actor->unk_154 + share > actor->unk_10 ) {
        share = lack - actor->unk_154;
    }
    unit->unk_154 = share;
    actor->unk_154 += share;
    return 1;
}

/*
================
func_80049C64

D_800C839C handler: unless the unit's stats have flag 0x8000, its unk_F5 bit 24 or its state
bit 32 is set, sets state bit 32 by the chance in the D_800173E4 entry of id and quarters its
unk_14 and unk_C (unk_C at least 1); 1
================
*/
s32 func_80049C64( UnkUnit_80071C48 *unit, s32 id )
{
    UnkEntry_800173E4 *e;

    e = &D_800173E4[id];
    if ( !( unit->unk_8->unk_88 & 0x8000 ) && !func_800705D0( unit->unk_F5, 24 )
         && !func_800705D0( unit->unk_1D, 32 ) && func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 32 );
        unit->unk_14 /= 4;
        unit->unk_C /= 4;
        if ( unit->unk_C <= 0 ) {
            unit->unk_C = 1;
        }
    }
    return 1;
}

/*
================
func_80049D50

D_800C839C handler: takes from unit's unk_14 a random share (10..30 over group's unit count,
plus 1, at most unit->unk_14) for the acting unit, up to what it lacks of its unk_18; 1
================
*/
s32 func_80049D50( UnkUnit_80071C48 *unit, s32 id, s32 group )
{
    UnkCtx_80071C48 *ctx;
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *actor;
    s32 n;
    s32 share;

    ctx = D_800D2DB8;
    grp = &ctx->unk_50.unk_14[group];
    actor = &ctx->unk_50.unk_14[ctx->unk_2C].unk_1C[ctx->unk_30];
    n = ( rand() % 21 + 10 ) / grp->unk_A + 1;
    share = unit->unk_14;
    if ( n < share ) {
        share = n;
    }
    if ( actor->unk_14 + actor->unk_154 + share > actor->unk_18 ) {
        share = actor->unk_18 - actor->unk_14 - actor->unk_154;
    }
    unit->unk_154 = share;
    func_8007DDBC( 4, unit->unk_2, unit->unk_0 );
    unit->unk_14 -= unit->unk_154;
    func_800701A8( unit );
    unit->unk_154 = 0;
    actor->unk_154 += share;
    return 1;
}

/*
================
func_80049EBC

D_800C83xx handler: the unit's unk_154 from func_80081D3C with flag 1; 1
================
*/
s32 func_80049EBC( UnkUnit_80071C48 *unit )
{
    unit->unk_154 = func_80081D3C( D_800D2DB8, unit, 1 );
    return 1;
}

/*
================
func_80049EFC

Sets state bit mode of unit by the chance in the D_800173E4 entry of id (unless func_8007FEF0
refuses it), with the follow-up of modes 3, 4 and 8; mode 9 fails while unit has state bit 30
or its unk_F5 bit 11. Returns whether the bit is set
================
*/
s32 func_80049EFC( UnkUnit_80071C48 *unit, s32 id, s32 mode )
{
    UnkEntry_800173E4 *e;
    UnkCtx_80071C48 *ctx;
    u8 *bits;

    e = &D_800173E4[id];
    ctx = D_800D2DB8;
    if ( mode == 9 && ( func_800705D0( unit->unk_1D, 30 ) || func_800705D0( unit->unk_F5, 11 ) ) ) {
        return 0;
    }
    if ( func_8006C054( 100, e->unk_8[1] ) && !func_8007FEF0( unit, mode ) ) {
        bits = unit->unk_1D;
        func_80070600( unit, bits, mode );
        switch ( mode ) {
        case 3:
            unit->unk_24[3] = -6;
            func_8006DE08( 0, unit->unk_2, unit->unk_0 );
            func_8006DEA4( 0, unit->unk_2, unit->unk_0 );
            func_80070670( unit, bits, 0x2B );
            break;
        case 4:
            unit->unk_24[4] = -4;
            if ( func_800705D0( bits, 3 ) || func_800705D0( bits, 8 ) ) {
                func_8006DE08( 0, unit->unk_2, unit->unk_0 );
            } else {
                func_80083B1C( ctx, unit->unk_110 );
            }
            unit->unk_10D = 0;
            func_8006DEA4( 0, unit->unk_2, unit->unk_0 );
            break;
        case 8:
            unit->unk_24[8] = -3;
            func_8006DE08( 0, unit->unk_2, unit->unk_0 );
            func_8006DEA4( 0, unit->unk_2, unit->unk_0 );
            func_80070670( unit, bits, 0x2B );
            func_8006DCA0( ctx, unit->unk_1D0, -1, 1 );
            break;
        }
    }
    return func_800705D0( unit->unk_1D, mode );
}

/*
================
func_8004A0F4

D_800C839C handler: func_80049EFC with mode 0, then func_8006D880 for the unit's slot when it has
a definition; 1
================
*/
s32 func_8004A0F4( UnkUnit_80071C48 *unit, s32 id )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    func_80049EFC( unit, id, 0 );
    if ( unit->unk_4 != NULL ) {
        func_8006D880( ctx, unit->unk_0 );
    }
    return 1;
}

/*
================
func_8004A150

D_800C839C handler: func_80049EFC with mode 3
================
*/
s32 func_8004A150( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 3 );
}

/*
================
func_8004A170

D_800C839C handler: func_80049EFC with mode 8
================
*/
s32 func_8004A170( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 8 );
}

/*
================
func_8004A190

D_800C839C handler: func_80049EFC with mode 4
================
*/
s32 func_8004A190( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 4 );
}

/*
================
func_8004A1B0

D_800C839C handler: func_80049EFC with mode 5
================
*/
s32 func_8004A1B0( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 5 );
}

/*
================
func_8004A1D0

D_800C839C handler: func_80049EFC with mode 1, then func_8006D880 for the unit's slot when it has
a definition; 1
================
*/
s32 func_8004A1D0( UnkUnit_80071C48 *unit, s32 id )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    func_80049EFC( unit, id, 1 );
    if ( unit->unk_4 != NULL ) {
        func_8006D880( ctx, unit->unk_0 );
    }
    return 1;
}

/*
================
func_8004A22C

D_800C839C handler: func_80049EFC with mode 2
================
*/
s32 func_8004A22C( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 2 );
}

/*
================
func_8004A24C

D_800C839C handler: func_80049EFC with mode 6
================
*/
s32 func_8004A24C( UnkUnit_80071C48 *unit, s32 id )
{
    return func_80049EFC( unit, id, 6 );
}

/*
================
func_8004A26C

D_800C839C handler: by the chance in the D_800173E4 entry of id, sets state bit 14 of unit and
lowers its value by the entry's amount, to -100 at least; func_8007D660 effect 0x32 shows the
drop; 1
================
*/
s32 func_8004A26C( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    if ( func_8006C054( 100, e->unk_8[1] ) ) {
        func_80070600( unit, unit->unk_1D, 14 );
        old = unit->unk_5C[14];
        unit->unk_5C[14] -= e->unk_4;
        if ( unit->unk_5C[14] < -100 ) {
            unit->unk_5C[14] = -100;
        }
        func_8007D660( 0x32, arg2, arg3, old - unit->unk_5C[14], 0, 0 );
    }
    return 1;
}

/*
================
func_8004A338

D_800C839C handler: when func_80049EFC sets state bit 9 of unit, func_80080EC4 shows it and
unk_154 takes the unit's unk_C, else -1
================
*/
void func_8004A338( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    if ( func_80049EFC( unit, id, 9 ) ) {
        func_80080EC4( ctx, group, slot );
        unit->unk_154 = unit->unk_C;
    } else {
        unit->unk_154 = -1;
    }
}

/*
================
func_8004A3B4

Uses entry D_800D2C58->unk_E[2] from the menu with its D_800C839C handler (no unit, mode 4) on
the character in party slot D_800D2C58->unk_4 unless the entry's flags have bit 3 (target
-1); 0 when func_80047F74 refuses it, -1 when the entry has no handler
================
*/
s32 func_8004A3B4( void )
{
    s32 id;
    s32 target;

    id = D_800D2C58->unk_E[2];
    if ( !func_80047F74( id ) ) {
        return 0;
    }
    if ( func_80047F48( id ) & 8 ) {
        target = -1;
    } else {
        target = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_4];
    }
    if ( D_800C839C[id] == NULL ) {
        return -1;
    }
    return D_800C839C[id]( NULL, id, 4, target );
}

/*
================
func_8004A45C

1 while the battle's state bit 2 is set, except for unit 2 with unk_F9 at 1 in group 4: any unit
of another group counts, and in group 4 every other one
================
*/
s32 func_8004A45C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 result;

    result = 0;
    if ( func_800705D0( ctx->unk_25EC.unk_0, 2 ) ) {
        if ( ctx->unk_2C != 4 ) {
            result = 1;
        } else if ( unit->unk_F9 != 1 || unit->unk_0 != 2 ) {
            result = 1;
        }
    }
    return result;
}

/*
================
func_8004A4E4

Runs the acting unit's entry command (its unk_128) through the D_800C839C handlers: ids 6, 7
and 0x29 once, on the acting unit; the others on the target (group unk_4, slot unk_6), or on
every unit of the target groups when the slot is negative (every group in ctx->unk_50.unk_4 when the
group is too). A target must be alive (unk_C) unless the id is 4, 0x24 or 0x47; a target
with flag 0x40 only shows the effect when func_80081ED4 lets it through, which otherwise gives
func_8004A964 instead of the handler. Ids 0x33 and 0x3C then show what the acting unit gained.
Nothing while func_8004A45C holds the battle (1); else the last handler's result
================
*/
s32 func_8004A4E4( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48 *actor;
    UnkUnit_80071C48 *unit;
    s32 result;
    s32 group;
    s32 slot;
    s32 first;
    s32 end;
    s32 i;
    s32 k;
    s32 id;

    actor = &ctx->unk_50.unk_14[ctx->unk_2C].unk_1C[ctx->unk_30];
    id = actor->unk_128->unk_1;
    if ( func_8004A45C( ctx, actor ) ) {
        return 1;
    }
    if ( id == 0x33 || id == 0x3C ) {
        actor->unk_154 = 0;
    }
    if ( id == 6 || id == 7 || id == 0x29 ) {
        result = D_800C839C[id]( actor, id, actor->unk_128->unk_4, actor->unk_128->unk_6 );
    } else {
        if ( actor->unk_128->unk_6 < 0 ) {
            if ( actor->unk_128->unk_4 < 0 ) {
                first = 0;
                end = ctx->unk_50.unk_0;
            } else {
                first = actor->unk_128->unk_4;
                end = first + 1;
            }
            for ( k = first; k < end; k++ ) {
                group = actor->unk_128->unk_4 < 0 ? ctx->unk_50.unk_4[k] : actor->unk_128->unk_4;
                for ( i = 0; i < ctx->unk_50.unk_14[group].unk_A; i++ ) {
                    slot = ctx->unk_50.unk_14[group].unk_C[i];
                    unit = &ctx->unk_50.unk_14[group].unk_1C[slot];
                    if ( unit->unk_C != 0 || id == 4 || id == 0x24 || id == 0x47 ) {
                        if ( !( unit->unk_100 & 0x40 ) ) {
                            if ( func_80081ED4( ctx, group, slot, id ) ) {
                                result = func_8004A964( unit, id, group, slot );
                            } else {
                                result = D_800C839C[id]( unit, id, group, slot );
                            }
                        } else if ( func_80081ED4( ctx, group, slot, id ) ) {
                            func_80089394( func_80071AAC( unit ) );
                        }
                    }
                }
            }
        } else {
            slot = actor->unk_128->unk_6;
            group = actor->unk_128->unk_4;
            unit = &ctx->unk_50.unk_14[group].unk_1C[slot];
            if ( unit->unk_C != 0 || id == 4 || id == 0x24 || id == 0x47 ) {
                if ( !( unit->unk_100 & 0x40 ) ) {
                    if ( func_80081ED4( ctx, group, slot, id ) ) {
                        result = func_8004A964( unit, id, group, slot );
                    } else {
                        result = D_800C839C[id]( unit, id, group, slot );
                    }
                } else if ( func_80081ED4( ctx, group, slot, id ) ) {
                    func_80089394( func_80071AAC( unit ) );
                }
            }
        }
        if ( id == 0x33 ) {
            func_8007DDBC( 5, actor->unk_2, actor->unk_0 );
            actor->unk_C += actor->unk_154;
            actor->unk_154 = 0;
            func_8007012C( actor );
            if ( actor->unk_4 != NULL ) {
                func_8006D880( ctx, actor->unk_0 );
            }
        }
        if ( id == 0x3C ) {
            func_8007DDBC( 5, actor->unk_2, actor->unk_0 );
            actor->unk_14 += actor->unk_154;
            actor->unk_154 = 0;
            func_800701A8( actor );
        }
    }
    func_8007FA2C( 1 );
    // BUG: result is unset when no handler ran; every caller drops it
    return result;
}

/*
================
func_8004A964

D_800C839C handler: raises unit's unk_14 by the D_800173E4 entry of id, to its unk_18 at most;
func_8007DDBC kind 5 shows the rise (unk_154 for the call), then func_800701A8 and
func_80089394 on its D_800D2C3C record; 1
================
*/
s32 func_8004A964( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 )
{
    UnkEntry_800173E4 *e;
    s32 old;

    e = &D_800173E4[id];
    old = unit->unk_14;
    unit->unk_14 += e->unk_1;
    if ( unit->unk_14 > unit->unk_18 ) {
        unit->unk_14 = unit->unk_18;
    }
    unit->unk_154 = unit->unk_14 - old;
    func_8007DDBC( 5, arg2, arg3 );
    unit->unk_154 = 0;
    func_800701A8( unit );
    func_80089394( func_80071AAC( unit ) );
    return 1;
}

/*
================
func_8004A9F8

Clears D_800D2F1E..D_800D2F6E
================
*/
void func_8004A9F8( void )
{
    D_800D2F26 = 0;
    D_800D2F38 = 0;
    D_800D2F2E = 0;
    D_800D2F24 = 0;
    D_800D2F2C = 0;
    D_800D2F34 = 0;
    D_800D2F6C = 0;
    D_800D2F6E = 0;
    D_800D2F1E = 0;
}

/*
================
func_8004AA24

When the actor rec touches has flag 0x80000: sets its unk_64 and calls func_800500F4 with its
kind and 0x1E7; 1 when it did
================
*/
s32 func_8004AA24( unk80133EBC_t *rec )
{
    UnkActor_8003ADE8 *actor;
    s32 result;

    result = 0;
    if ( rec->unk_28 != 0 ) {
        actor = Fld_GetActor( rec->unk_28 - 1 );
        if ( actor->unk_90 & 0x80000 ) {
            result = 1;
            actor->unk_64 = 1;
            func_800500F4( actor->unk_4->unk_A, 0x1E7, actor );
        }
    }
    return result;
}

/*
================
func_8004AA90

Starts the player's action unk_14A with kind when nothing else holds the player: no menu
(D_800D2FB4, D_800D2C38), kind not 0xFF, the player idle (no action, func_8003126C, unk_58,
unk_60, the leader's flag 0x80, unk_18 0x8E000) and, for kind 4, no D_8012DEA8 record of kind
0x10; otherwise clears D_800D2D44
================
*/
void func_8004AA90( unkGame_t *game, s32 kind )
{
    unk801341E8_t *player;

    player = game->unk_410;
    if ( D_800D2FB4 == 0 && D_800D2C38 == 0 && kind != 0xFF && player->unk_14A.unk_0 == 0
         && !func_8003126C() && player->unk_58.unk_0 == 0 && player->unk_60.unk_0 == 0
         && !( game->unk_408->unk_0.unk_0 & 0x80 ) && !( player->unk_18 & 0x8E000 )
         && ( player->unk_14A.unk_2 != 4 || !func_80042870( 0x10 ) ) ) {
        player->unk_14A.unk_0 = 1;
        player->unk_14A.unk_2 = kind;
        return;
    }
    D_800D2D44 = 0;
}

/*
================
Fld_ActorDefFlagOff

Whether def's flag unk_0 is clear, or def has none (invented name, R7). Retail materialises the
result (1 on the branch, the call's == 0 after it) before func_8004AB98 tests it, as an inlined
return value is; an || in the test itself branches instead
================
*/
static inline s32 Fld_ActorDefFlagOff( UnkActorDef_800588A4 *def )
{
    if ( def->unk_0 < 0 ) {
        return 1;
    }
    return !func_80050E4C( def->unk_0 );
}

/*
================
func_8004AB98

One step of Fld_RunPlayer's chain: runs the player's action unk_14A (func_8004AA90 starts it)
by its kind, with its sound (kind + 10). State 1 starts the action; -1 and -2 run it; on 1 or 3
afterwards it ends, starting the script of the actor the leader touches when the kind asks for
it (func_8004AA24), and 1 then goes on to 2, which waits for the player's animation to end
(kind 7 then takes the map's exit, func_800657C8). Kind 2 also holds the player and the party
(flags | 0x30000000). D_800D2D44 is cleared once the action is over
================
*/
s32 func_8004AB98( unkGame_t *game, s32 v, s32 *p )
{
    unk801341E8_t       *pl;
    unk80133EBC_t       *leader;
    unk801341E8Act_t    *act;
    UnkActor_8003ADE8   *actor;
    unkActorAnim_t      *anim;
    unkActorAnimEntry_t *entry;
    s32                 x;
    s32                 z;
    s32                 i;
    s32                 n;
    u8                  c;
    s32                 touched;

    touched = 0;
    pl = game->unk_410;
    leader = game->unk_408;
    act = &pl->unk_14A;
    if ( act->unk_0 == 0 ) {
        return v;
    }
    D_8010DFB8.unk_0[13].n = act->unk_2;
    switch ( act->unk_2 ) {
    case 0:
        Fld_SpawnEffect( 3, 0x25A, 2, leader->unk_0.unk_4, leader->unk_0.unk_8, leader->unk_0.unk_C,
                       pl->unk_74.unk_0 != 0 ? -1 : leader->unk_0.unk_20, leader->unk_0.unk_26,
                       -1 );
        act->unk_0 = 0;
        break;
    case 1:
        if ( act->unk_0 == 1 ) {
            func_800641E0( act->unk_2 + 10 );
            x = game->unk_408->unk_0.unk_4;
            z = game->unk_408->unk_0.unk_8;
            for ( i = 0; i < 20; i++ ) {
                Fld_SpawnEffect( 0x13, 0x25A, 0x2E, x + D_800C8554[i], z + D_800C857C[i],
                               leader->unk_0.unk_C, -1, leader->unk_0.unk_26, -1 );
            }
            act->unk_0 = -1;
        } else if ( D_800D2F24 == 0 ) {
            actor = Fld_GetActor( 0 );
            for ( i = 0; i < D_800D2D1C; i++, actor++ ) {
                if ( ( actor->unk_3C.unk_0 & 2 ) && actor->unk_4->unk_C != -1
                     && actor->unk_3C.unk_4 >= D_800D2E88[0] && actor->unk_3C.unk_4 < D_800D2E88[2]
                     && actor->unk_3C.unk_8 >= D_800D2E88[1] && actor->unk_3C.unk_8 < D_800D2E88[3]
                     && Fld_ActorDefFlagOff( actor->unk_4 ) ) {
                    if ( actor->unk_3C.unk_0 & 1 ) {
                        // BUG: z is not set on this path (retail passes whatever $s2 holds)
                        n = Fld_SpawnEffect( 0x14, 0x25A, 0x23,
                                           actor->unk_3C.unk_8 + actor->unk_3C.unk_1A, z,
                                           actor->unk_3C.unk_C, -1, actor->unk_3C.unk_26, i );
                        if ( n >= 0 ) {
                            func_8003E3A8( n )->unk_0.unk_1C = 3;
                        }
                    }
                    func_800641E0( 0x28 );
                }
            }
            act->unk_0 = 0;
        }
        break;
    case 2:
        v |= 0x30000000;
        switch ( act->unk_0 ) {
        case 1:
            func_800641E0( act->unk_2 + 10 );
            act->unk_0 = -1;
            break;
        case -1:
        case -2:
            if ( pl->unk_58.unk_0 == 0 ) {
                act->unk_0 = 0;
            } else if ( act->unk_0 == -1 ) {
                x = game->unk_408->unk_0.unk_4;
                z = game->unk_408->unk_0.unk_8;
                for ( i = 0; i < 6; i++ ) {
                    D_800D2F26 = i;
                    if ( pl->unk_F4 == 2 ) {
                        break;
                    }
                    n = Fld_SpawnEffect( 0xF, 0x6A, 8, x, z, leader->unk_0.unk_C,
                                       leader->unk_0.unk_20, leader->unk_0.unk_26, -1 );
                    if ( n < 0 ) {
                        break;
                    }
                    anim = &func_8003E3A8( n )->unk_0;
                    anim->unk_1E = anim->unk_1F = anim->unk_20 = 0x40 - i * 8;
                    anim->unk_1C = 0;
                }
                act->unk_0 = -2;
            }
            break;
        }
        break;
    case 3:
        if ( act->unk_0 == 1 ) {
            act->unk_0 = -1;
            D_800D2F2C = 0;
            D_800D2F1A = leader->unk_28;
        } else if ( act->unk_0 == -1 ) {
            if ( ++D_800D2F2C == 16 ) {
                func_800641C0( act->unk_2 + 10, D_800D2FD8 );
                x = game->unk_408->unk_0.unk_4 + rsin( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) / 512;
                z = game->unk_408->unk_0.unk_8 - rcos( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) / 512;
                if ( leader->unk_28 != 0 ) {
                    actor = Fld_GetActor( leader->unk_28 - 1 );
                    Fld_SpawnEffect( 1, 0x25A, 0x24, x, z, leader->unk_0.unk_C - 0x200, -1,
                                   leader->unk_0.unk_26, -1 );
                    if ( actor->unk_3C.unk_0 & 0x2000 ) {
                        touched = 0;
                    } else {
                        touched = 1;
                    }
                } else {
                    D_80120240.shakeY.half.step = 0x1F;
                    D_80120240.shakeY.half.start = 0;
                    for ( i = 0; i < 8; i++ ) {
                        Fld_SpawnEffect( 0x15, 0x25A, 0x2B, x, z, leader->unk_0.unk_C, -1,
                                       leader->unk_0.unk_26, -1 );
                    }
                    touched = 0;
                }
                act->unk_0 = 1;
            }
        }
        break;
    case 4:
        if ( act->unk_0 == 1 ) {
            func_800641C0( act->unk_2 + 10, D_800D2FD8 );
            x = game->unk_408->unk_0.unk_4
                + rsin( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) * 12 / 4096;
            z = game->unk_408->unk_0.unk_8
                - rcos( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) * 12 / 4096;
            for ( i = 0; i < 4; ) {
                D_800D2F38 = i;
                n = Fld_SpawnEffect( 0x10, 0x25A, 0, x, z, 0, game->unk_410->unk_0,
                                   leader->unk_0.unk_26, -1 );
                if ( n < 0 ) {
                    break;
                }
                anim = &func_8003E3A8( n )->unk_0;
                c = 0x80 - i * 32;
                i++;
                anim->unk_1E = anim->unk_1F = anim->unk_20 = c;
            }
        }
        break;
    case 5:
        if ( act->unk_0 == 1 ) {
            D_800D2F34 = 0;
            act->unk_0 = -1;
        } else if ( act->unk_0 == -1 ) {
            if ( ++D_800D2F34 == 1 ) {
                func_800641C0( act->unk_2 + 10, D_800D2FD8 );
                x = game->unk_408->unk_0.unk_4
                    + rsin( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) * 12 / 4096;
                z = game->unk_408->unk_0.unk_8
                    - rcos( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) * 12 / 4096;
                Fld_SpawnEffect( 1, 0x25A, 0x25, x, z, leader->unk_0.unk_C - 0x300, -1,
                               leader->unk_0.unk_26, -1 );
                touched = 1;
                act->unk_0 = 1;
            }
        }
        break;
    case 6:
        if ( act->unk_0 == 1 ) {
            func_800641C0( act->unk_2 + 10, D_800D2FD8 );
            game->unk_408->unk_0.unk_0 &= ~4;
            x = game->unk_408->unk_0.unk_4 + rsin( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) / 1024;
            z = game->unk_408->unk_0.unk_8 - rcos( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) / 1024;
            for ( i = 0; i < 2; i++ ) {
                D_800D2F2E = i;
                if ( Fld_SpawnEffect( 0x11, 0x25A, 0x2B, x, z, leader->unk_0.unk_C - 0x180,
                                    game->unk_410->unk_0, leader->unk_0.unk_26, -1 ) < 0 ) {
                    break;
                }
            }
            act->unk_0 = -1;
        } else if ( act->unk_0 == -1 && D_800D2F18 == 0 ) {
            game->unk_408->unk_0.unk_0 |= 4;
            act->unk_0 = 0;
        }
        break;
    case 7:
        if ( act->unk_0 == 1 ) {
            func_800641C0( 0x11, D_800D2FD8 );
        } else if ( ( D_801322B8.unk_0 & 0xF ) == 0xF ) {
            act->unk_0 = 2;
            x = game->unk_408->unk_0.unk_4;
            z = game->unk_408->unk_0.unk_8;
            func_8003E3A8( Fld_SpawnEffect( 0xE, 0x25A, ( rand() & 1 ) | 0x2C, x, z,
                                          leader->unk_0.unk_C - 0x200, -1, leader->unk_0.unk_26,
                                          -1 ) )->unk_0.unk_1C = 0;
        }
        break;
    case 8:
        if ( act->unk_0 == 1 ) {
            func_800641E0( act->unk_2 + 10 );
            D_800D2F36 = 60;
            act->unk_0 = -1;
        } else if ( act->unk_0 == -1 ) {
            if ( --D_800D2F36 == 0 ) {
                act->unk_0 = -2;
            } else {
                x = game->unk_408->unk_0.unk_4;
                z = game->unk_408->unk_0.unk_8;
                Fld_SpawnEffect( 0x12, 0x25A, 0x2E, x - 8, z, leader->unk_0.unk_C - 0x2C0, -1,
                               leader->unk_0.unk_26, -1 );
            }
        } else if ( act->unk_0 == -2 ) {
            if ( D_800D2F1E == 0 ) {
                touched = 1;
                func_800641E0( ( act->unk_2 + 10 ) | 0x20000 );
                act->unk_0 = 3;
            }
        }
        break;
    case 9:
        if ( act->unk_0 == 1 ) {
            func_800641E0( act->unk_2 + 10 );
            D_800D2F1C = 60;
            act->unk_0 = -1;
        } else if ( act->unk_0 == -1 ) {
            if ( --D_800D2F1C == 0 ) {
                func_800502E0( 1 );
                act->unk_0 = -2;
            }
        } else if ( act->unk_0 == -2 ) {
            if ( D_8012D0B0.unk_0 == 2 ) {
                act->unk_0 = 0;
            }
        }
        break;
    case 10:
        if ( act->unk_0 == 1 ) {
            D_800D2F6C = 0;
            act->unk_0 = -1;
        } else if ( act->unk_0 == -1 ) {
            func_800641C0( act->unk_2 + 10, D_800D2FD8 );
            x = game->unk_408->unk_0.unk_4
                + rsin( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) * 12 / 4096;
            z = game->unk_408->unk_0.unk_8
                - rcos( (s16)( game->unk_410->unk_0 / 3 ) << 9 ) * 12 / 4096;
            anim = &func_8003E3A8( Fld_SpawnEffect( 1, 0x25A, 0x2F, x, z - 4, leader->unk_0.unk_C,
                                                  -1, leader->unk_0.unk_26, -1 ) )->unk_0;
            touched = 1;
            anim->unk_16 |= 2;
            act->unk_0 = 1;
        }
        break;
    case 11:
        if ( act->unk_0 == 1 ) {
            D_800D2F6E = 0;
            act->unk_0 = -1;
        } else if ( act->unk_0 == -1 ) {
            if ( ++D_800D2F6E == 20 ) {
                func_800641C0( act->unk_2 + 10, D_800D2FD8 );
                act->unk_0 = 1;
                touched = 1;
                if ( leader->unk_28 != 0 ) {
                    actor = Fld_GetActor( leader->unk_28 - 1 );
                    if ( actor->unk_90 & 0x80000 ) {
                        Fld_SpawnEffect( 1, 0x25A, 0x30, actor->unk_3C.unk_4, actor->unk_3C.unk_8 + 2,
                                       0, -1, leader->unk_0.unk_26, -1 );
                    }
                }
            }
        }
        break;
    }
    switch ( act->unk_0 ) {
    case 1:
    case 3:
        if ( touched ) {
            func_8004AA24( leader );
        }
        act->unk_0 = act->unk_0 == 1 ? 2 : 0;
        break;
    case 2:
        anim = &game->unk_410->unk_28;
        entry = &anim->unk_0[anim->unk_14];
        if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0 && anim->unk_1C == 1 )
             || anim->unk_18 >= 0x7000 ) {
            act->unk_0 = 0;
            if ( act->unk_2 == 7 ) {
                func_800641C0( 0x20011, D_800D2FD8 );
                switch ( func_800657C8() ) {
                case 0:
                    break;
                case 2:
                    func_80050354( 2 );
                    break;
                default:
                    func_800656DC( -1, -1, 0, 0, 1 );
                    break;
                }
            }
        }
        break;
    }
    if ( act->unk_0 == 0 ) {
        D_800D2D44 = 0;
    }
    return v;
}

/*
================
Fld_SetViewSize

Sets the field view from the world map mode (D_800D2FB4): WORLDF_FLYING selects the large view
(FLD_VIEW_COLS_LARGE x FLD_VIEW_ROWS_LARGE tiles at x scale 2, projection distance 0x80) instead
of FLD_VIEW_COLS x FLD_VIEW_ROWS (0x200); the view's size in tiles and pixels, the grid's columns
and rows and the period of the flight view's sine curve (D_800D3058)

The scale and the distance are named locals, as w and h are; storing them directly flips the
branch. Reviewed 2026-12-12: meaningful values, not steering temps (US and EU exact)
================
*/
void Fld_SetViewSize( s32 flags )
{
    s32 large;
    s32 scale;
    s32 w;
    s32 h;
    s32 dist;

    D_800D2FB4 = flags;
    large = flags & WORLDF_FLYING;
    scale = large ? 2 : 1;
    D_800D2C48 = scale;
    D_800D2C4C = 1;
    w = large ? FLD_VIEW_COLS_LARGE : FLD_VIEW_COLS;
    D_800D3052 = w;
    h = large ? FLD_VIEW_ROWS_LARGE : FLD_VIEW_ROWS;
    D_800D2C6A = w + 1;
    D_800D2C72 = h + 1;
    D_800D2C70 = w + 2;
    D_800D2C78 = h + 2;
    D_800D3064 = w * FLD_TILE;
    D_800D3058 = h;
    D_800D3066 = h * FLD_TILE;
    dist = large ? 0x80 : 0x200;
    D_800D3068 = dist;
}

/*
================
func_8004BBC4

Resets D_800D2630..D_800D2640
================
*/
void func_8004BBC4( void )
{
    D_800D2630 = -1;
    D_800D2634 = -1;
    D_800D2638 = 0;
    D_800D263C = -1;
    D_800D2640 = 0;
}

/*
================
func_8004BBE4

Takes the map data (func_80025208 buffer -4): its pointer table at +0x40 gives D_8012D108's
map record pointers, D_800D2D38, D_800D2C80 and D_800D2C74; then unk_24 becomes the buffer's
64K base. The exec header (a buffer -4 too) only when the map's unk_2 is set
================
*/
void func_8004BBE4( void )
{
    D_8012D108.unk_24 = (void **)func_80025208( -4 ) + 16;
    D_8012D108.unk_28 = D_8012D108.unk_24[0];
    D_8012D108.unk_2C = D_8012D108.unk_24[1];
    D_8012D108.unk_30 = D_8012D108.unk_24[2];
    D_8012D108.unk_34 = D_8012D108.unk_24[3];
    D_8012D108.unk_38 = D_8012D108.unk_24[4];
    D_8012D108.unk_3C = D_8012D108.unk_24[5];
    D_8012D108.unk_40 = D_8012D108.unk_24[6];
    D_8012D108.unk_44 = D_8012D108.unk_24[7];
    D_8012D108.unk_50 = D_8012D108.unk_24[8];
    D_8012D108.unk_6C = D_8012D108.unk_24[9];
    D_8012D108.unk_68 = D_8012D108.unk_24[10];
    D_8012D108.unk_74.unk_0 = D_8012D108.unk_24[11];
    D_8012D108.unk_7C = D_8012D108.unk_24[12];
    D_8012D108.unk_70 = D_8012D108.unk_24[13];
    D_8012D108.unk_48 = D_8012D108.unk_24[14];
    D_800D2D38 = D_8012D108.unk_24[15];
    D_800D2C80 = D_8012D108.unk_24[16];
    D_800D2C74 = D_8012D108.unk_24[17];
    D_8012D108.unk_24 = (void **)( (u32)func_80025208( -4 ) & 0xFFFF0000 );
    if ( D_8012D108.unk_28->unk_2 != 0 ) {
        D_8012D108.unk_4C = func_80025208( -4 );
        D_8012D108.unk_4C->s_addr = 0;
    } else {
        D_8012D108.unk_4C = NULL;
    }
    D_800D2E9C = 0;
}

/*
================
func_8004BD4C

Starts the map: loads its data (func_8004BBE4), takes the leader's place from the map header
unless D_800D2F0C keeps the old one, clears the script state, the timer and the waiting
starts, sets D_800D2D9C from D_800C75E8[0], clears the flags and script variables when
D_800D2DE0 asks for it, sets flag 0x1EB and resets the screen record D_80120340
================
*/
void func_8004BD4C( void )
{
    func_8004BBE4();
    if ( D_800D2F0C == 0 ) {
        D_80133DD8.unk_470 = D_8012D108.unk_28->unk_A;
        D_80133DD8.unk_474 = D_8012D108.unk_28->unk_C;
        D_80133DD8.unk_478 = D_8012D108.unk_28->unk_E;
    }
    D_8012D108.unk_14 = 0;
    D_8012D108.unk_18 = 0;
    D_8012D108.unk_1C = 0;
    D_8012D108.unk_54 = 0;
    D_8012D108.unk_5C = 0;
    D_8012D108.unk_58 = 0;
    D_800D2E2C = 0;
    Fld_SetViewSize( D_8012D108.unk_28->unk_0 );
    Fld_SetCullBounds();
    D_800D2D9C[0] = D_800C75E8[D_800D2E2C][0];
    D_800D2D9C[1] = D_800C75E8[D_800D2E2C][1];
    D_800D2D9C[2] = D_800C75E8[D_800D2E2C][2];
    D_800D2EE8 = 0;
    D_800D2EBE = 0;
    D_800D2F80 = 0;
    D_800D2D98 = 0;
    D_800D2E54 = 0;
    D_800D2E40 = 0;
    D_800D2E12 = 0;
    D_800D2E24 = -1;
    D_8012D108.unk_0 = NULL;
    D_8012D108.unk_C = 0;
    D_8012D108.unk_10 = 0;
    if ( D_800D2DE0 != 0 ) {
        memset( D_80104570, 0, sizeof( D_80104570 ) );
        // 0x200 bytes, as func_800A73A0 copies over the block (more than unk8010DFB8_t)
        memset( &D_8010DFB8, 0, 0x200 );
        D_8010E150 = -1;
        D_800D2F0C = 0;
    }
    func_80050DC0( 0x1EB );
    func_8004BBC4();
    D_800D2618 = 0x37;
    D_800D2604 = 0;
    D_800D2614 = 0;
    D_8010E158 = 0;
    D_8010E15C = 0;
    D_8010E160 = 0;
    D_80120340.unk_0 = 0;
    D_80120340.unk_2 = 0;
    D_800D2D3C = 2;
    D_80120340.unk_4 = D_80120340.unk_6 = D_80134268.screenW;
    D_80120340.unk_8 = D_80120340.unk_A = D_80134268.screenH;
}

/*
================
func_8004BF6C

Sets up the script's text box: D_8012CC18 with the panel rects of D_800C85A4, its colour
D_800D2558 | 0x300, and the panel D_80117A18 at rect 4
================
*/
void func_8004BF6C( void )
{
    D_8012D108.unk_4 = &D_8012CC18;
    D_800D2F90 = D_800C85A4;
    D_800D2FB8 = 0;
    D_800D2F9C = D_800D2558 | 0x300;
    Menu_AddPanel( &D_80117A18, 0, &D_800C85A4[4], PANELF_INSTANT );
}

/*
================
func_8004BFCC

Moves the script cursor past the text at it, which ends on 0, 0xFE, 0xFF or 0xFD (Shift-JIS
lead bytes take their second byte along); 1 when the text holds a 0x1B
================
*/
s32 func_8004BFCC( void )
{
    s32 found;
    u8 c;

    found = 0;
    while ( *D_8012D108.unk_0 != 0 && *D_8012D108.unk_0 != 0xFE && *D_8012D108.unk_0 != 0xFF
            && ( c = *D_8012D108.unk_0 ) != 0xFD ) {
        if ( c == 0x1B ) {
            found = 1;
        }
        if ( ( c >= 0x81 && c <= 0x9F ) || ( c >= 0xE0 && c <= 0xFC ) ) {
            D_8012D108.unk_0++;
        }
        D_8012D108.unk_0++;
    }
    D_8012D108.unk_0++;
    return found;
}

/*
================
func_8004C0BC

Moves the script cursor past the next 0xFE or 0xFF byte
================
*/
void func_8004C0BC( void )
{
    while ( *D_8012D108.unk_0 != 0xFE && *D_8012D108.unk_0 != 0xFF ) {
        D_8012D108.unk_0++;
    }
    D_8012D108.unk_0++;
}

/*
================
func_8004C140

D_8012D108.unk_20
================
*/
s32 func_8004C140( void )
{
    return D_8012D108.unk_20;
}

/*
================
func_8004C150

Script command, return: back to the caller on the call stack, if there is one (-2). Else the
script ends: the actor the leader touches is released, the leader's place is kept in
D_80133DD8.unk_470..unk_478 (when D_800D2F0C asks for it), and the first waiting script start
goes on (func_800500F4); with none, flag 0x1FE is cleared; -1
================
*/
s32 func_8004C150( void )
{
    UnkActor_8003ADE8 *actor;
    s32 kind;
    s32 flag;
    s32 result;
    s32 i;

    if ( D_8012D108.unk_C != 0 ) {
        D_8012D108.unk_0 = D_8012D060[--D_8012D108.unk_C];
        result = -2;
    } else {
        if ( D_800D2C4F != 0 ) {
            func_80024F48();
        }
        D_8012D108.unk_0 = NULL;
        D_800D2C50 &= ~2;
        if ( D_80133DD8.unk_408->unk_28 != 0 ) {
            Fld_GetActor( D_80133DD8.unk_408->unk_28 - 1 )->unk_64 = 0;
        }
        if ( D_800D2C38 == 0 && D_800D2F0C != 0 ) {
            D_80133DD8.unk_470 = D_80133DD8.unk_408->unk_0.unk_4;
            D_80133DD8.unk_474 = D_80133DD8.unk_408->unk_0.unk_8;
            D_8010E150 = D_800D2634;
            D_80133DD8.unk_478 = (s16)( D_80133DD8.unk_410->unk_0 / 3 );
        }
        if ( D_800D2F80 != 0 ) {
            kind = D_801176E8[0];
            flag = D_801176D8[0];
            actor = D_8011FB18[0];
            for ( i = 0; i < D_800D2F80 - 1; i++ ) {
                D_801176E8[i] = D_801176E8[i + 1];
                D_801176D8[i] = D_801176D8[i + 1];
                D_8011FB18[i] = D_8011FB18[i + 1];
            }
            D_800D2F80--;
            func_800500F4( kind, flag, actor );
        } else {
            func_80050E04( 0x1FE );
        }
        result = -1;
    }
    return result;
}

/*
================
func_8004C34C

Script command: calls the script at the 16-bit offset after the opcode (0xFFFE: the script of
the current rectangle D_800D2FC0), returning after the offset; the call stack D_8012D060 keeps
at most 10
================
*/
s32 func_8004C34C( void )
{
    if ( D_8012D108.unk_C >= 10 ) {
        D_8012D108.unk_C--;
    }
    D_8012D060[D_8012D108.unk_C++] = D_8012D108.unk_0 + 2;
    if ( ( D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) ) == 0xFFFE ) {
        D_8012D108.unk_0 =
            func_80050BD4( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_44[D_800D2FC0] );
    } else {
        D_8012D108.unk_0 = func_80050C14( D_8012D108.unk_0 );
    }
    return -2;
}

/*
================
func_8004C41C

Script command: ends the script
================
*/
s32 func_8004C41C( void )
{
    D_8012D108.unk_0 = NULL;
    D_8012D108.unk_C = 0;
    D_8012D108.unk_10 = 0;
    D_800D2C50 &= ~2;
    return -1;
}

/*
================
func_8004C454

Script command: places the text box by the byte after it: 0 the first rect of D_800C85A4 (the
second while the player's draw offset unk_28.unk_28 is 19 or more), 1 and 2 that rect, 3 the
third, with the 16-bit flags and its x, y, w, h after it. A new height clears the text box's
lines; then the box's panel is set to the rect (flags | 0x30 while it is in state 3, else 0x20)
================
*/
s32 func_8004C454( void )
{
    RECT *rect;
    s16 h;

    h = D_800D2F90->h;
    switch ( *D_8012D108.unk_0++ ) {
    case 0:
        D_800D2FB8 = 0;
        D_800D2F90 = D_80133DD8.unk_410->unk_28.unk_26.vy >= 19 ? &D_800C85A4[1] : &D_800C85A4[0];
        break;
    case 1:
    case 2:
        D_800D2FB8 = 0;
        D_800D2F90 = &D_800C85A4[D_8012D108.unk_0[-1] - 1];
        break;
    case 3:
        D_800D2FB8 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        rect = &D_800C85A4[D_8012D108.unk_0[-1] - 1];
        D_800D2F90 = rect;
        rect->x = D_8012D108.unk_0[2] | ( D_8012D108.unk_0[3] << 8 );
        rect->y = D_8012D108.unk_0[4] | ( D_8012D108.unk_0[5] << 8 );
        rect->w = D_8012D108.unk_0[6] | ( D_8012D108.unk_0[7] << 8 );
        rect->h = D_8012D108.unk_0[8] | ( D_8012D108.unk_0[9] << 8 );
        D_8012D108.unk_0 += 10;
        break;
    }
    if ( D_800D2F90->h != h ) {
        D_8012CC18.lineCount = 0;
    }
    if ( D_8012D108.unk_4->panel.state == PANEL_OPEN ) {
        Menu_OpenPanel( &D_8012D108.unk_4->panel, D_800D2F90, D_800D2FB8 | 0x30 );
    } else {
        Menu_OpenPanel( &D_8012D108.unk_4->panel, D_800D2F90, D_800D2FB8 | 0x20 );
    }
    return -1;
}

/*
================
func_8004C660

Script commands 4 and 5: opens the panel of the script's text box (state 5 next), then waits
for it to close and closes the box (-1, done)
================
*/
s32 func_8004C660( s32 op )
{
    if ( op == 5 ) {
        if ( Menu_IsPanelClosed( &D_8012D108.unk_4->panel ) ) {
            Menu_CloseTextBox( D_8012D108.unk_4 );
            op = -1;
        }
    } else {
        Menu_ClosePanel( &D_8012D108.unk_4->panel );
        op = 5;
    }
    return op;
}

/*
================
func_8004C6DC

Script command, the text with a choice: op 7 goes on while the text box shows it. The box's
unk_9E picks the stage: at 2 and 3 the choice panel (the text box's unk_20, D_800C85A4[3]
widened to the lines func_8005403C draws, and the money panel while D_8010E154 is set) opens
with unk_B0 at unk_9E - 1, then up and down (0x4000, 0x8000) move unk_B0 between 1 and 2 and
0x200000 picks it (D_800D2D98 = unk_B0 - 1; 0x80000 cancels with 2); at 4 the panels close and
the command ends (-2). Else the text starts: 7, or -2 when it is the last
================
*/
s32 func_8004C6DC( s32 op )
{
    s32 pad;
    s32 sound;

    if ( op == 7 ) {
        switch ( D_8012D108.unk_4->unk_9E ) {
        case 1:
            // retail tests this stage as a case of its own
            break;
        case 2:
        case 3:
            if ( D_8012CC18.unk_B0 == 0 ) {
                D_8012CC18.unk_B2 = func_8005403C( D_800D2F9C );
                D_8012CC18.unk_B2 = ( D_8012CC18.unk_B2 / 16 + ( ( D_8012CC18.unk_B2 % 16 ) != 0 ) ) * 16;
                D_800C85A4[3].w = D_8012CC18.unk_B2 + 16;
                Menu_OpenPanel( &D_8012CC18.unk_20, &D_800C85A4[3], 0 );
                if ( D_8010E154 != 0 ) {
                    Menu_OpenPanel( &D_80117A18, &D_800C85A4[6], PANELF_INSTANT );
                }
                D_8012CC18.unk_B0 = D_8012D108.unk_4->unk_9E - 1;
                func_800641E0( 24 );
                break;
            }
            sound = -1;
            pad = func_80026520();
            if ( ( pad & 0x4000 ) && D_8012CC18.unk_B0 == 2 ) {
                D_8012CC18.unk_B0 = 1;
                sound = 0;
            } else if ( ( pad & 0x8000 ) && D_8012CC18.unk_B0 == 1 ) {
                D_8012CC18.unk_B0 = 2;
                sound = 0;
            }
            if ( pad & 0x200000 ) {
                sound = 1;
                D_800D2D98 = D_8012CC18.unk_B0 - 1;
            }
            if ( pad & 0x80000 ) {
                D_800D2D98 = 2;
                sound = 2;
            }
            if ( sound >= 0 ) {
                func_800641E0( sound );
                if ( sound != 0 ) {
                    func_800526B0( D_8012D108.unk_4 );
                }
            }
            break;
        case 4:
            switch ( D_8012CC18.unk_B0 ) {
            case 0:
                op = -2;
                break;
            case 1:
            case 2:
                Menu_ClosePanel( &D_8012CC18.unk_20 );
                if ( D_8010E154 != 0 ) {
                    Menu_ClosePanel( &D_80117A18 );
                }
                D_8012CC18.unk_B0 = 3;
                break;
            case 3:
                if ( Menu_IsPanelClosed( &D_8012CC18.unk_20 ) ) {
                    D_8012CC18.unk_B0 = 4;
                    op = -2;
                }
                break;
            }
            break;
        }
    } else {
        Menu_OpenTextBox( D_8012D108.unk_4, (char *)D_8012D108.unk_0, D_800D2F90, D_800D2F9C );
        op = 7;
        if ( func_8004BFCC() ) {
            op = -2;
        }
    }
    return op;
}

/*
================
func_8004C9E0

Script command: evaluates an assignment into D_800D2D98
================
*/
s32 func_8004C9E0( void )
{
    D_800D2D98 = func_80052128( &D_8012D108.unk_0, 1 );
    return -2;
}

/*
================
func_8004CA10

Script command: jumps to the 16-bit offset after it
================
*/
s32 func_8004CA10( void )
{
    D_8012D108.unk_0 = func_80050C4C( D_8012D108.unk_0, -1 );
    return -2;
}

/*
================
func_8004CA4C

Script command: jumps to the 16-bit offset after it, leaving one level of D_8012D108.unk_10
================
*/
s32 func_8004CA4C( void )
{
    D_8012D108.unk_0 = func_80050C4C( D_8012D108.unk_0, -1 );
    if ( D_8012D108.unk_10 != 0 ) {
        D_8012D108.unk_10--;
    }
    return -2;
}

/*
================
func_8004CAA4

Script command: if; evaluates the expression after it and jumps to the 16-bit offset after
that when it is 0
================
*/
s32 func_8004CAA4( void )
{
    s32 value;

    value = func_80052128( &D_8012D108.unk_0, 0 );
    D_8012D108.unk_0 = func_80050C4C( D_8012D108.unk_0, value == 0 );
    return -2;
}

/*
================
func_8004CAEC

Script command: a loop while the condition after the opcode holds. The first pass pushes the
loop's start and end on the loop stack (at most 20); when the condition fails, the script goes
on after the loop and the level is popped
================
*/
s32 func_8004CAEC( void )
{
    u8 *start;
    s32 cond;

    start = D_8012D108.unk_0;
    cond = func_80052128( &D_8012D108.unk_0, 0 );
    if ( D_8012D108.unk_10 == 0 || start - 1 != D_8012D108.unk_80[D_8012D108.unk_10 - 1].unk_0 ) {
        if ( D_8012D108.unk_10 >= 20 ) {
            D_8012D108.unk_10--;
        }
        D_8012D108.unk_80[D_8012D108.unk_10].unk_0 = start - 1;
        D_8012D108.unk_80[D_8012D108.unk_10].unk_4 = func_80050C14( D_8012D108.unk_0 );
        D_8012D108.unk_10++;
    }
    D_8012D108.unk_0 = func_80050C4C( D_8012D108.unk_0, cond == 0 );
    if ( cond == 0 && D_8012D108.unk_10 != 0 ) {
        D_8012D108.unk_10--;
    }
    return -2;
}

/*
================
func_8004CBFC

Makes area (of D_8012D108.unk_30) the current one: its tile rectangle in D_800D2C8C, D_800D2C90
and D_800D3054 x D_800D3040, where it is placed in D_800D2CC0, D_800D2CC8. Nothing for area < 0
================
*/
void func_8004CBFC( s32 area )
{
    UnkArea_8012D138 *rec;

    if ( area >= 0 ) {
        rec = &D_8012D108.unk_30[area];
        D_800D2CC0 = rec->unk_8;
        D_800D2CC8 = rec->unk_A;
        D_800D2C8C = rec->unk_0;
        D_800D2C90 = rec->unk_2;
        D_800D3054 = rec->unk_4 - rec->unk_0 + 1;
        D_800D3040 = rec->unk_6 - rec->unk_2 + 1;
    }
}

/*
================
func_8004CC68

Copies the layer's tiles of the current area's rectangle (n < 0), or of where it is placed, row
by row into D_800D2540
================
*/
void func_8004CC68( s32 n )
{
    u16             *buf;
    fldLayer_t   *layer;
    s32             x;
    s32             y;
    s32             i;

    buf = (u16 *)D_800D2540;
    layer = D_80133DD8.unk_410->unk_24;
    for ( y = 0; y < D_800D3040; y++ ) {
        for ( x = 0; x < D_800D3054; x++ ) {
            if ( n < 0 ) {
                i = ( y + D_800D2C90 ) * layer->cols + ( x + D_800D2C8C );
            } else {
                i = ( y + D_800D2CC8 ) * layer->cols + ( x + D_800D2CC0 );
            }
            *buf++ = layer->cells[i];
        }
    }
}

/*
================
func_8004CD30

Puts the tiles func_8004CC68 saved in D_800D2540 back where area is placed, without their bit
15; nothing for area < 0
================
*/
void func_8004CD30( s32 area )
{
    u16             *buf;
    fldLayer_t   *layer;
    s32             x;
    s32             y;

    if ( area >= 0 ) {
        buf = (u16 *)D_800D2540;
        layer = D_80133DD8.unk_410->unk_24;
        for ( y = 0; y < D_800D3040; y++ ) {
            for ( x = 0; x < D_800D3054; x++ ) {
                layer->cells[( y + D_800D2CC8 ) * layer->cols + ( x + D_800D2CC0 )] =
                    *buf++ & 0x7FFF;
            }
        }
    }
}

/*
================
func_8004CDD0

Copies the layer's tiles of the current area's rectangle to where it is placed (n is not read)
================
*/
void func_8004CDD0( s32 n )
{
    fldLayer_t   *layer;
    s32             x;
    s32             y;
    s32             from;
    s32             to;

    layer = D_80133DD8.unk_410->unk_24;
    for ( y = 0; y < D_800D3040; y++ ) {
        for ( x = 0; x < D_800D3054; x++ ) {
            from = ( y + D_800D2C90 ) * layer->cols + ( x + D_800D2C8C );
            to = ( y + D_800D2CC8 ) * layer->cols + ( x + D_800D2CC0 );
            layer->cells[to] = layer->cells[from];
        }
    }
}

/*
================
func_8004CE8C

Moves to the area D_800D2634: with none (< 0) the current one D_800D2630 is put back first
(func_8004CD30, func_8003B11C); then the pending func_8003B1B0 of D_800D263C, if any
================
*/
void func_8004CE8C( void )
{
    if ( D_800D2634 < 0 ) {
        func_8004CD30( D_800D2630 );
        func_8003B11C( D_800D2630 );
    }
    D_800D2630 = D_800D2634;
    func_8004CBFC( D_800D2630 );
    if ( D_800D263C >= 0 ) {
        func_8003B1B0( D_800D263C );
        D_800D263C = -1;
    }
}

/*
================
func_8004CEF8

Per frame: counts D_800D2638 down by 8 (not while D_800D2C50 has 0x60000004); at the end it runs
func_8004CE8C, and func_8004BBC4 with D_800D2640 set. Then Fld_RedrawLayers( 15 )
================
*/
void func_8004CEF8( void )
{
    if ( D_800D2638 != 0 && !( D_800D2C50 & 0x60000004 ) ) {
        D_800D2638 -= 8;
        if ( D_800D2638 <= 0 ) {
            D_800D2638 = 0;
            func_8004CE8C();
            if ( D_800D2640 != 0 ) {
                func_8004BBC4();
            }
        }
    }
    Fld_RedrawLayers( 15 );
}

/*
================
func_8004CF6C

D_800D2630
================
*/
s32 func_8004CF6C( void )
{
    return D_800D2630;
}

/*
================
func_8004CF78

Puts every party member at x, z, facing dir unless dir is -1 (also the player record's
direction)
================
*/
void func_8004CF78( s32 x, s32 z, s32 dir )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = &D_80133DD8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = game->unk_8.unk_0[i];
        game->unk_E4[id].unk_0.unk_4 = x;
        game->unk_E4[id].unk_0.unk_8 = z;
        if ( dir != -1 ) {
            game->unk_E4[id].unk_0.unk_20 = dir * 3;
        }
    }
    if ( dir != -1 ) {
        game->unk_410->unk_0 = dir * 3;
    }
}

/*
================
func_8004D000

Moves to the leader's rectangle (Fld_EnterRect) and sets the two layer records up for it; each
party member's place loses the second part's offset of the layer (and moves for op 0xFB and
0xFA)
================
*/
void func_8004D000( s32 op )
{
    unkGame_t *game = &D_80133DD8;
    fldLayer_t *rec;
    s32 id;
    s32 i;

    rec = D_80120280;
    D_800D2FC0 = Fld_EnterRect( D_80133DD8.unk_408->unk_0.unk_4, D_80133DD8.unk_408->unk_0.unk_8 );
    for ( i = 0; i < 2; i++, rec++ ) {
        Fld_SetupLayer( rec, i, D_800D2FC0 );
    }
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = game->unk_8.unk_0[i];
        game->unk_E4[id].unk_0.unk_4 -= D_80133DD8.unk_410->unk_24->srcX;
        game->unk_E4[id].unk_0.unk_8 -= D_80133DD8.unk_410->unk_24->srcY;
        if ( op == 0xFB ) {
            game->unk_E4[id].unk_0.unk_4 -= 16;
        }
        if ( op == 0xFA ) {
            game->unk_E4[id].unk_0.unk_4 += 16;
            game->unk_E4[id].unk_0.unk_8 -= 8;
        }
    }
    for ( rec = D_80120280, i = 0; i < 2; i++, rec++ ) {
        Fld_PlaceLayer( rec );
    }
}

/*
================
func_8004D174

Script command, go to a place: kind, x, z (16-bit; 0xFFFE keeps the leader's, from the place
kept in D_80133DD8.unk_470) and a direction byte (-2 keeps the leader's). Kinds below 0x80
change the map (func_800309A0); the others place the party on this map (func_8004CF78),
taking the kept area back when the place is the leader's. 0xFD and 0xFE then enter the area
in the byte after it, 0xFC marks the area in the byte after it; 0 for x and z only does that
================
*/
s32 func_8004D174( void )
{
    unkGame_t *game;
    s32 kept;
    s32 redraw;
    s32 x;
    s32 z;
    s32 dir;
    s32 kind;

    kept = 0;
    game = &D_80133DD8;
    dir = (s8)D_8012D108.unk_0[5];
    kind = D_8012D108.unk_0[0];
    x = D_8012D108.unk_0[1] | ( D_8012D108.unk_0[2] << 8 );
    z = D_8012D108.unk_0[3] | ( D_8012D108.unk_0[4] << 8 );
    D_8012D108.unk_0 += 6;
    if ( x == 0xFFFE ) {
        kept = 1;
        x = D_80133DD8.unk_470 + D_80133DD8.unk_410->unk_24->srcX;
    }
    if ( z == 0xFFFE ) {
        kept = 1;
        z = D_80133DD8.unk_474 + D_80133DD8.unk_410->unk_24->srcY;
    }
    if ( dir == -2 ) {
        dir = D_80133DD8.unk_478;
        kept = 1;
    }
    if ( x | z ) {
        if ( kind < 0x80 || kind == 0xFF || kind == 0xFA || kind == 0xFB ) {
            D_800D2F0C = 1;
        }
        if ( kind < 0x80 ) {
            D_800D2E9C = 1;
            D_8012D108.unk_1C = -1;
            game->unk_470 = x;
            game->unk_474 = z;
            game->unk_478 = dir;
            D_8010E150 = -1;
            func_800309A0( kind );
            D_800D2C38 = -1;
            D_800D2DD0 = 3;
        } else {
            D_800D2D3C = 2;
            redraw = 1;
            if ( kept ) {
                if ( D_8010E150 >= 0 ) {
                    if ( D_800D2630 >= 0 ) {
                        func_8004CD30( D_800D2630 );
                        func_8003B11C( D_800D2630 );
                        func_8003B1B0( D_800D263C );
                        func_8003CFCC();
                        D_800D263C = -1;
                    } else {
                        func_8003CFCC();
                    }
                    D_800D2638 = 1;
                    D_800D2634 = D_8010E150;
                    redraw = 0;
                    func_8004CBFC( D_800D2634 );
                    func_8004CC68( D_800D2634 );
                    func_8003AEB4( D_800D2634, 1 );
                    func_8004CDD0( D_800D2634 );
                } else if ( D_800D2630 >= 0 ) {
                    D_800D2638 = 0x80;
                    D_800D2634 = -1;
                    func_8003B11C( D_800D2630 );
                }
            }
            if ( kept && D_80133DD8.unk_410->unk_60.unk_0 != 0 ) {
                D_80133DD8.unk_410->unk_60.unk_0 = 0;
            }
            func_8003E324( 1 );
            func_8004CF78( x, z, dir );
            func_8004D000( kind );
            if ( redraw ) {
                func_8003CFCC();
            }
        }
    }
    if ( game->unk_408->unk_28 != 0 ) {
        Fld_GetActor( game->unk_408->unk_28 - 1 )->unk_64 = 0;
    }
    if ( kind == 0xFD || kind == 0xFE ) {
        if ( D_800D2638 != 0 ) {
            func_8004CE8C();
        }
        D_800D2638 = ( x | z ) ? 1 : 0x80;
        D_800D2634 = (s8)*D_8012D108.unk_0++;
        func_8004CBFC( D_800D2634 );
        if ( D_800D2634 < 0 ) {
            func_8003B11C( D_800D2630 );
        } else {
            if ( kind == 0xFD ) {
                D_800D2640 = 1;
            }
            if ( D_800D2630 < 0 ) {
                func_8004CC68( D_800D2634 );
                func_8003AEB4( D_800D2634, 1 );
                func_8004CDD0( D_800D2634 );
            } else {
                func_8003E324( 1 );
                func_8003B11C( D_800D2630 );
                func_8003AEB4( D_800D2634, 1 );
                func_8004CDD0( D_800D2634 );
                func_8004CBFC( D_800D2630 );
            }
        }
    }
    if ( kind == 0xFC ) {
        D_800D2634 = (s8)*D_8012D108.unk_0++;
        func_8004CBFC( D_800D2634 );
        func_8003AEB4( D_800D2634, 0 );
        func_8004CDD0( D_800D2634 );
        D_800D2634 = -1;
    }
    Fld_RedrawLayers( 15 );
    return -2;
}

/*
================
func_8004D5E0

With arg0 set, clears D_800D2E54 and returns -2; else 0
================
*/
s32 func_8004D5E0( s32 arg0 )
{
    if ( arg0 != 0 ) {
        D_800D2E54 = 0;
        return -2;
    }
    return 0;
}

/*
================
func_8004D5FC

Script command, wait (D_800D2E54 holds what for): first the 16-bit kind after it, with an
actor id (as func_8004F394 reads it, 0 none) for kinds -4, -7, -13 and -14 (D_800D2E40); then
each frame until the wait is over (-2, or -1 for none): -1 the screen fade (func_8002DCCC) and
-2 the leader's actor (unless its flag 0x100 is set) move on to 1; -3..-18 wait for a script
counter, an actor's animation or move, the party, the tiles, the leader, the screen, the
target place, D_800D2E12 or the sound; a positive kind counts frames down
================
*/
s32 func_8004D5FC( s32 op )
{
    s16 id;
    s32 result;
    s32 timed;

    if ( D_800D2E54 != 0 ) {
        if ( D_800D2E54 == -1 ) {
            if ( !func_8002DCCC() ) {
                D_800D2E54 = 1;
            }
            result = op;
        } else if ( D_800D2E54 == -2 ) {
            if ( !( D_80133DD8.unk_408->unk_0.unk_0 & 0x100 ) && !func_8003B7B4( -1 ) ) {
                D_800D2E54 = 1;
            }
            result = op;
        } else {
            timed = 0;
            if ( D_800D2E54 == -3 ) {
                result = D_8012D108.unk_1C == 0;
            } else if ( D_800D2E54 == -4 ) {
                result = func_8003B3A0( D_800D2E40 );
            } else if ( D_800D2E54 == -6 ) {
                result = D_800D2638 == 0;
            } else if ( D_800D2E54 == -7 || D_800D2E54 == -14 ) {
                if ( D_800D2E40 != 0 ) {
                    result = func_8003B8A0( D_800D2E40 );
                } else {
                    result = func_80034584( &D_80133DD8 );
                }
            } else if ( D_800D2E54 == -8 ) {
                result = func_8002F328() == 0;
            } else if ( D_800D2E54 == -9 ) {
                result = !( D_80133DD8.unk_408->unk_0.unk_0 & 0x100 );
            } else if ( D_800D2E54 == -13 ) {
                result = func_8003B7B4( D_800D2E40 ) == 0;
            } else if ( D_800D2E54 == -15 ) {
                result = D_80120340.unk_0 != 1;
            } else if ( D_800D2E54 == -16 ) {
                result = ( D_8011FB08.unk_8 | D_8011FB08.unk_A ) == 0;
            } else if ( D_800D2E54 == -17 ) {
                result = D_800D2E12 == 0;
            } else if ( D_800D2E54 == -18 ) {
                result = func_80063550() >= 4;
            } else {
                D_800D2E54 -= D_800D300C;
                timed = 1;
                if ( D_800D2E54 <= 0 ) {
                    D_800D2E54 = 0;
                    result = -1;
                } else {
                    result = op;
                }
            }
            if ( !timed ) {
                if ( result ) {
                    D_800D2E54 = 0;
                    result = -2;
                } else {
                    result = op;
                }
            }
        }
    } else {
        D_800D2E54 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        if ( D_800D2E54 == -4 || D_800D2E54 == -7 || D_800D2E54 == -14 || D_800D2E54 == -13 ) {
            id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            if ( id == 0 ) {
                D_800D2E40 = 0;
            } else if ( id == -1 ) {
                D_800D2E40 = func_8004C140();
            } else {
                if ( id < 0 ) {
                    id = ( &D_8010DFB8.unk_0[20] )[id].n;
                }
                D_800D2E40 = func_8003AE04( id, 2 );
            }
        }
        if ( D_800D2E54 == 0 ) {
            result = -1;
        } else {
            result = op;
        }
    }
    return result;
}

/*
================
func_8004D968

Script command op (0xF or 0x10) on the 16-bit id after it: 1000 frees the D_8012DEA8 records
of kind 0x10; 0 sets (0xF) or clears (0x10) the leader's flag 1; else the actor (-1
func_8004C140's, a negative id a script variable, else the func_8003AE04 actor of that kind,
-id when there is none) gets func_8003B418 (0xF) or func_8003B528 (0x10)
================
*/
s32 func_8004D968( s32 op )
{
    s16 id;
    s16 index;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( id == 1000 ) {
        func_800428A8( 0x10 );
        return -2;
    }
    if ( id == 0 ) {
        if ( op == 0xF ) {
            D_80133DD8.unk_408->unk_0.unk_0 |= 1;
        } else if ( op == 0x10 ) {
            D_80133DD8.unk_408->unk_0.unk_0 &= ~1;
        }
        return -2;
    }
    if ( id == -1 ) {
        index = func_8004C140();
    } else {
        if ( id < 0 ) {
            id = ( &D_8010DFB8.unk_0[20] )[id].n;
        }
        if ( op == 0xF ) {
            index = func_8003AE04( id, 0 );
        } else if ( op == 0x10 ) {
            index = func_8003AE04( id, 2 );
        }
        if ( index < 0 ) {
            index = -id;
        }
    }
    if ( op == 0xF ) {
        func_8003B418( index, 2 );
    } else if ( op == 0x10 ) {
        func_8003B528( index, 0xF0000102 );
    }
    return -2;
}

/*
================
func_8004DB04

Script command, place actors: a 16-bit id, x, z, a direction and a layer byte, a 16-bit value
and a state byte, each kept unless -1. Id 0 places every party member (their D_80133DD8.unk_E4
records; the layer also picks the player's D_80120280 record, x and z are taken relative to
it); else the actors of kind id (-1 func_8004C140's, a negative one a script variable) start
there (Fld_PlaceActor). x, z -2 are the leader's (z -3 16 nearer), -4 the actor of kind 2's
while D_800D2FB4 bit 0 is set
================
*/
s32 func_8004DB04( void )
{
    UnkActor_8003ADE8 *actor;
    s16 id;
    s16 x;
    s16 z;
    s16 dir;
    s16 layer;
    s16 n;
    s16 state;
    s16 index;
    s32 c;
    s32 i;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    z = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    dir = (s8)*D_8012D108.unk_0++;
    layer = (s8)*D_8012D108.unk_0++;
    n = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    state = (s8)*D_8012D108.unk_0++;
    if ( id == 0 ) {
        for ( i = 0; i < D_800D2E68; i++ ) {
            c = D_80133DD8.unk_8.unk_0[i];
            if ( layer != -1 ) {
                D_80133DD8.unk_E4[c].unk_0.unk_26 = layer;
                D_80133DD8.unk_410->unk_24 = &D_80120280[layer / 2];
            }
            if ( n != -1 ) {
                D_80133DD8.unk_E4[c].unk_0.unk_24 = n;
            }
            if ( x != -1 ) {
                D_80133DD8.unk_E4[c].unk_0.unk_4 = x - D_80133DD8.unk_410->unk_24->srcX;
            }
            if ( z != -1 ) {
                D_80133DD8.unk_E4[c].unk_0.unk_8 = z - D_80133DD8.unk_410->unk_24->srcY;
            }
            if ( dir != -1 ) {
                D_80133DD8.unk_E4[c].unk_0.unk_20 = D_80133DD8.unk_410->unk_0 = dir * 3 % 24;
            }
        }
        return -2;
    }
    if ( D_800D2FB4 & 1 ) {
        c = func_8003A7D8( 2 );
        if ( c != 0 ) {
            actor = Fld_GetActor( c - 1 );
            if ( x == -4 ) {
                x = actor->unk_3C.unk_4;
            }
            if ( z == -4 ) {
                z = actor->unk_3C.unk_8;
            }
        }
    }
    if ( x == -2 ) {
        x = D_80133DD8.unk_408->unk_0.unk_4;
    }
    if ( z == -2 ) {
        z = D_80133DD8.unk_408->unk_0.unk_8;
    }
    if ( z == -3 ) {
        z = D_80133DD8.unk_408->unk_0.unk_8 - 16;
    }
    if ( id == -1 ) {
        index = func_8004C140();
        Fld_PlaceActor( index, x, z, dir, layer, n, state );
        return -2;
    }
    if ( id < 0 ) {
        id = ( &D_8010DFB8.unk_0[20] )[id].n;
    }
    actor = Fld_GetActor( 0 );
    for ( i = 0; i < D_800D2D1C; i++, actor++ ) {
        if ( actor->unk_4->unk_A == id ) {
            Fld_PlaceActor( i, x, z, dir, layer, n, state );
        }
    }
    return -2;
}

/*
================
func_8004DFDC

Script command: the 16-bit id after it, a 16-bit animation and a byte n. Id 0 is the party,
for which the animation picks an action of 1EEF4 (0..8; 5, 7 and 8 take n); else the actor
(-1 func_8004C140's, a negative id a script variable, else the func_8003AE04 actor of that
kind with mask 2) starts the animation (-1 and -2: its definition's unk_4 and unk_6) with n,
unless its flag 0x80000000 is set
================
*/
s32 func_8004DFDC( void )
{
    s16 id;
    s16 index;
    s16 anim;
    u8 n;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    anim = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    n = *D_8012D108.unk_0++;
    if ( id == 0 ) {
        if ( anim == 0 ) {
            func_80034898( &D_80133DD8 );
        }
        if ( anim == 1 ) {
            func_80033134( &D_80133DD8, 0, 0, 1 );
        }
        if ( anim == 2 ) {
            func_80033AF4( &D_80133DD8 );
        }
        if ( anim == 3 ) {
            func_80033C94( &D_80133DD8 );
        }
        if ( anim == 4 ) {
            func_80033134( &D_80133DD8, 0, 0, -1 );
        }
        if ( anim == 5 ) {
            func_80033FA0( &D_80133DD8, n );
        }
        if ( anim == 6 ) {
            func_80033808( &D_80133DD8 );
        }
        if ( anim == 7 ) {
            func_800351B0( &D_80133DD8, n );
        }
        if ( anim == 8 ) {
            func_80033518( &D_80133DD8, 0, 0, n * 16 );
        }
        return -2;
    }
    if ( id == -1 ) {
        index = func_8004C140();
    } else {
        if ( id < 0 ) {
            id = ( &D_8010DFB8.unk_0[20] )[id].n;
        }
        index = func_8003AE04( id, 2 );
    }
    if ( !( Fld_GetActor( index )->unk_90 & 0x80000000 ) ) {
        if ( anim == -1 ) {
            anim = Fld_GetActor( index )->unk_4->unk_4;
        } else if ( anim == -2 ) {
            anim = Fld_GetActor( index )->unk_4->unk_6;
        }
        func_8003B330( index, anim, n );
    }
    return -2;
}

/*
================
func_8004E264

Script command: gives the byte script after the 16-bit id to an actor (-1 func_8004C140's, a
negative id a script variable, else the func_8003AE04 actor of that kind with mask 2), or for
id 0 to the leader through D_8012F9F8: leading 0xFD bytes toggle the leader's flag 4, an 0xF0
pair sets the player's unk_7E.unk_0, and the first step's frames and direction are taken
================
*/
s32 func_8004E264( void )
{
    unk80133EBC_t *leader;
    unk8012F9F8_t *walk;
    unk801341E8_t *player;
    s16 id;
    s16 index;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( id == 0 ) {
        leader = D_80133DD8.unk_408;
        walk = D_80133DD8.unk_40C;
        player = D_80133DD8.unk_410;
        leader->unk_0.unk_0 = ( leader->unk_0.unk_0 & ~4 ) | 0x100;
        walk->unk_0 = walk->unk_4 = D_8012D108.unk_0;
        while ( *walk->unk_4 == 0xFD ) {
            leader->unk_0.unk_0 ^= 4;
            walk->unk_4++;
        }
        if ( walk->unk_4[0] == 0xF0 ) {
            player->unk_7E.unk_0 = walk->unk_4[1];
            walk->unk_4 += 2;
        }
        walk->unk_8 = walk->unk_4[1];
        if ( walk->unk_4[0] & 0x80 ) {
            leader->unk_0.unk_22 = ( ( walk->unk_4[0] >> 4 ) & 7 ) * 3;
        } else {
            leader->unk_0.unk_22 = -1;
        }
    } else {
        if ( id == -1 ) {
            index = func_8004C140();
        } else {
            if ( id < 0 ) {
                id = ( &D_8010DFB8.unk_0[20] )[id].n;
            }
            index = func_8003AE04( id, 2 );
        }
        func_8003B770( index, D_8012D108.unk_0 );
    }
    func_8004C0BC();
    return -2;
}

/*
================
func_8004E418

Script command, screen effects, by the signed sub-op byte after it: 0 and 1 a fade
(func_8002DB64), -1 a colour fade from eight bytes (func_8002DC34), -3 three 16-bit values to
D_8012D108.unk_14..unk_1C, -5 the x and y shake on or off, -10 the view's move and -11 its turn
(three signed bytes; all 0 resets the view), -12 the colour fade D_8011FB28 (a target colour,
16-bit frames and a byte; 0 frames sets it at once), -15 the D_80120340 record
================
*/
s32 func_8004E418( void )
{
    s16 op;
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    s32 fromR;
    s32 fromG;
    s32 fromB;
    s32 toR;
    s32 toG;
    s32 toB;
    s32 arg6;
    s32 arg7;
    s32 n;
    s32 m;

    op = (s8)*D_8012D108.unk_0++;
    switch ( op ) {
    case 0:
    case 1:
        func_8002DB64( op );
        break;
    case -1:
        fromR = *D_8012D108.unk_0++;
        fromG = *D_8012D108.unk_0++;
        fromB = *D_8012D108.unk_0++;
        toR = *D_8012D108.unk_0++;
        toG = *D_8012D108.unk_0++;
        toB = *D_8012D108.unk_0++;
        arg6 = *D_8012D108.unk_0++;
        arg7 = *D_8012D108.unk_0++;
        func_8002DC34( fromR, fromG, fromB, toR, toG, toB, arg6, arg7 );
        break;
    case -3:
        D_8012D108.unk_14 = (s16)( D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) );
        D_8012D108.unk_0 += 2;
        D_8012D108.unk_18 = (s16)( D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) );
        D_8012D108.unk_0 += 2;
        D_8012D108.unk_1C = (s16)( D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) );
        D_8012D108.unk_0 += 2;
        D_8012D108.unk_60 = 0;
        D_8012D108.unk_64 = 0;
        break;
    case -5:
        x = *D_8012D108.unk_0++;
        y = *D_8012D108.unk_0++;
        if ( x != 0 ) {
            D_80120240.shakeX.half.start = 3;
        } else {
            D_80120240.shakeX.half.start = 0;
            D_80120240.shakeX.half.step = 1;
        }
        if ( y != 0 ) {
            D_80120240.shakeY.half.start = 3;
        } else {
            D_80120240.shakeY.half.start = 0;
            D_80120240.shakeY.half.step = 1;
        }
        Fld_RedrawLayers( 48 );
        break;
    case -10:
        x = (s8)*D_8012D108.unk_0++;
        y = (s8)*D_8012D108.unk_0++;
        z = (s8)*D_8012D108.unk_0++;
        if ( x != 0 ) {
            D_80120240.move.vx = x;
        } else {
            D_80120240.move.vx = 0;
        }
        if ( y != 0 ) {
            D_80120240.move.vy = y;
        } else {
            D_80120240.move.vy = 0;
        }
        if ( z != 0 ) {
            D_80120240.move.vz = z;
        } else {
            D_80120240.move.vz = 0;
        }
        if ( D_80120240.move.vx == 0 && D_80120240.move.vy == 0 && D_80120240.move.vz == 0 ) {
            Gfx_ResetViewMove( &D_8012CD38 );
            Fld_RedrawLayers( 60 );
        }
        break;
    case -11:
        x = (s8)*D_8012D108.unk_0++;
        y = (s8)*D_8012D108.unk_0++;
        z = (s8)*D_8012D108.unk_0++;
        if ( x != 0 ) {
            D_80120240.turn.vx = x;
        } else {
            D_80120240.turn.vx = 0;
        }
        if ( y != 0 ) {
            D_80120240.turn.vy = y;
        } else {
            D_80120240.turn.vy = 0;
        }
        if ( z != 0 ) {
            D_80120240.turn.vz = z;
        } else {
            D_80120240.turn.vz = 0;
        }
        if ( D_80120240.turn.vx == 0 && D_80120240.turn.vy == 0 && D_80120240.turn.vz == 0 ) {
            Gfx_ResetViewTurn( &D_8012CD38 );
            Fld_RedrawLayers( 60 );
        }
        break;
    case -12:
        D_8011FB28.unk_8 = r = *D_8012D108.unk_0++;
        D_8011FB28.unk_C = g = *D_8012D108.unk_0++;
        D_8011FB28.unk_10 = b = *D_8012D108.unk_0++;
        D_8011FB28.unk_2 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        D_8011FB28.unk_4 = *D_8012D108.unk_0++;
        if ( D_8011FB28.unk_2 != 0 ) {
            D_8011FB28.unk_0 = 1;
        } else {
            D_8011FB28.unk_0 = 0;
            D_8011FB28.unk_6 = r;
            D_8011FB28.unk_A = g;
            D_8011FB28.unk_E = b;
            Fld_RedrawLayers( 3 );
        }
        break;
    case -15:
        D_80120340.unk_6 = n = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        D_80120340.unk_A = m = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        D_80120340.unk_2 = (s8)*D_8012D108.unk_0++;
        if ( D_80120340.unk_2 > 0 ) {
            D_80120340.unk_0 = 1;
        } else if ( D_80120340.unk_2 < 0 ) {
            D_80120340.unk_0 = 0;
        } else {
            D_80120340.unk_0 = 2;
            D_80120340.unk_4 = n;
            D_80120340.unk_8 = m;
        }
        break;
    }
    return -2;
}

/*
================
func_8004E9F0

Script command: func_800656DC with the signed byte, the 16-bit value, the byte and the 24-bit
value after it, unless D_800D2638 is set or func_8004CF6C has one; D_800D2D98 tells whether it
ran
================
*/
s32 func_8004E9F0( void )
{
    s16 kind;
    s32 a;
    s32 b;
    s32 c;

    kind = (s8)*D_8012D108.unk_0++;
    a = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    b = *D_8012D108.unk_0++;
    c = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) | ( D_8012D108.unk_0[2] << 16 );
    D_8012D108.unk_0 += 3;
    if ( D_800D2638 == 0 && func_8004CF6C() < 0 ) {
        func_800656DC( kind, a, b, c, 0 );
        D_800D2D98 = 1;
    } else {
        D_800D2D98 = 0;
    }
    return -1;
}

/*
================
func_8004EAF0

Script command: opens menu kind (the signed byte after it; D_800D2E12 is set instead when it
is negative). Kinds 8 and 9 take a byte, 2 a byte and a script variable, 3 an entry list ended
by 0xFF (into D_8010E6C0, one each). Kinds 1 and 9 go to func_80025130, the others to
func_800A67B0
================
*/
s32 func_8004EAF0( void )
{
    s16 kind;
    u8 a;
    u8 b;
    u8 id;
    s32 i;

    a = 0;
    kind = (s8)*D_8012D108.unk_0++;
    D_800D2E5C = kind;
    b = 0;
    if ( kind < 0 ) {
        D_800D2E12 = 1;
        return -1;
    }
    switch ( kind ) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
        break;
    case 8:
    case 9:
        a = *D_8012D108.unk_0++;
        break;
    case 2:
        a = *D_8012D108.unk_0++;
        b = D_8010DFB8.unk_0[*D_8012D108.unk_0++].n;
        break;
    case 3:
        D_800D2D5A = 0;
        for ( i = 0; ( id = *D_8012D108.unk_0++ ) != 0xFF; i++ ) {
            D_8010E6C0[i] = id;
            D_80104E00[i] = 1;
            D_800D2D5A++;
        }
        D_80104E00[i] = 0;
        break;
    }
    if ( D_800D2E5C == 1 || D_800D2E5C == 9 ) {
        func_80025130( D_800D2E5C, a, b );
    } else {
        func_800A67B0( D_800D2E5C, a, b );
    }
    return -1;
}

/*
================
func_8004ECB0

Script command: func_8002FB14 with the signed byte after it, unless 0
================
*/
s32 func_8004ECB0( void )
{
    s32 n;

    n = (s8)*D_8012D108.unk_0++;
    if ( n != 0 ) {
        func_8002FB14( n );
    }
    return -2;
}

/*
================
func_8004ECF8

Script command: calls the code at the 32-bit address after it, with the actor count in the lead
block (unk_28) and the address in its unk_0; the result goes to D_800D2D98. Then the setup the
called code asked for in the lead block's unk_60 (func_8002FC1C)
================
*/
s32 func_8004ECF8( void )
{
    u32 addr;

    D_80011420.unk_28 = D_800D2D1C;
    addr = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) | ( D_8012D108.unk_0[2] << 16 )
         | ( D_8012D108.unk_0[3] << 24 );
    D_8012D108.unk_0 += 4;
    D_80011420.unk_0 = addr;
    D_800D2D98 = ( (s32 (*)( void ))addr )();
    if ( D_80011420.unk_60 != 0 ) {
        func_8002FC1C( D_80011420.unk_60 );
    }
    return -2;
}

/*
================
func_8004ED94

Script command op (0x19 sets the flag): the 16-bit id after it and a signed mode byte, which
-1 follows with three colour bytes. Id 0 is the party (func_80034530), -1 func_8004C140's
actor, a negative one a script variable, else the func_8003AE04 actor of that kind with mask 2
(func_8003B83C)
================
*/
s32 func_8004ED94( s32 op )
{
    s16 id;
    s16 index;
    s16 mode;
    u8 r;
    u8 g;
    u8 b;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    mode = (s8)*D_8012D108.unk_0++;
    // r, g and b are left unset for the other modes, which do not read them
    if ( mode == -1 ) {
        r = *D_8012D108.unk_0++;
        g = *D_8012D108.unk_0++;
        b = *D_8012D108.unk_0++;
    }
    if ( id == 0 ) {
        func_80034530( &D_80133DD8, mode, op == 0x19, r, g, b );
        return -2;
    }
    if ( id == -1 ) {
        index = func_8004C140();
    } else {
        if ( id < 0 ) {
            id = ( &D_8010DFB8.unk_0[20] )[id].n;
        }
        index = func_8003AE04( id, 2 );
    }
    func_8003B83C( index, mode, op == 0x19, r, g, b );
    return -2;
}

/*
================
func_8004EEE8

Script command, by the byte after it: 0xFF copies map tiles (pairs of 16-bit destination and
source tiles for func_8002F130, ended by 0xFFFF); 0xFE loads images (16-bit resource ids past
206, ended by 0xFFFF, each with the rect of its plain pixels and the rect of the LZSS data that
follows them); else it is a state for func_8002F2F4 with each byte after it, ended by 0xFF
================
*/
s32 func_8004EEE8( void )
{
    RECT rect;
    u16 *image;
    s32 src;
    // RULE-EXCEPTION: R30, one id for the destination tile, the image and the animated tile:
    // retail holds all three in $a0 and copies the tile to $a1 for func_8002F130; a local of its
    // own is built in $a1 directly
    s32 id;
    s32 mode;

    mode = *D_8012D108.unk_0++;
    if ( mode == 0xFF ) {
        while ( 1 ) {
            id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            if ( id == 0xFFFF ) {
                break;
            }
            src = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            // RULE-EXCEPTION: R25, no parameter list in scope: id and src go unextended (1E30C.h)
            func_8002F130( D_80133DD8.unk_410->unk_24, id, src );
        }
    } else if ( mode == 0xFE ) {
        while ( 1 ) {
            id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            if ( id == 0xFFFF ) {
                break;
            }
            image = func_80025208( id + 206 );
            rect.x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.y = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.w = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.h = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            LoadImage( &rect, (u_long *)image );
            image += rect.w * rect.h;
            rect.x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.y = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.w = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.h = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            func_80064958( &rect, (u8 *)image );
        }
    } else {
        while ( ( id = *D_8012D108.unk_0++ ) != 0xFF ) {
            func_8002F2F4( id, mode );
        }
    }
    return -2;
}

/*
================
func_8004F1B0

Script command: the 16-bit id after it, a signed mode byte and four 16-bit values (a place x, z
unless -1, and a speed); id 0 sets them on the party (func_80034074), -1 on func_8004C140's
actor, a negative one names a script variable, else the func_8003AE04 actor of that kind with
mask 2 (func_8003B8DC)
================
*/
s32 func_8004F1B0( void )
{
    s16 id;
    s16 index;
    s16 mode;
    s16 x;
    s16 z;
    s16 vx;
    s16 vz;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    mode = (s8)*D_8012D108.unk_0++;
    x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    z = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    vx = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    vz = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( id == 0 ) {
        func_80034074( &D_80133DD8, mode, x, z, vx, vz );
        return -2;
    }
    if ( id == -1 ) {
        index = func_8004C140();
    } else {
        if ( id < 0 ) {
            id = ( &D_8010DFB8.unk_0[20] )[id].n;
        }
        index = func_8003AE04( id, 2 );
    }
    func_8003B8DC( index, mode, x, z, vx, vz );
    return -2;
}

/*
================
func_8004F394

Script command: func_800428E0 of the given kind (the byte) on an actor: the 16-bit id after the
command, -1 for func_8004C140's actor, a negative one for a script variable; then the
func_8003AE04 actor of that kind with mask 2. Nothing for id 0
================
*/
s32 func_8004F394( void )
{
    UnkActor_8003ADE8 *actor;
    s16 id;
    s16 index;
    u8 kind;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    kind = *D_8012D108.unk_0++;
    if ( id != 0 ) {
        if ( id == -1 ) {
            index = func_8004C140();
        } else {
            if ( id < 0 ) {
                // counted back from the end of the 20 variables; retail folds the 20 into the
                // base address, which unk_0[id + 20] does not give
                id = ( &D_8010DFB8.unk_0[20] )[id].n;
            }
            index = func_8003AE04( id, 2 );
        }
        actor = Fld_GetActor( index );
        func_800428E0( &actor->unk_3C, actor, kind );
    }
    return -2;
}

/*
================
func_8004F458

Script command: the 16-bit id, x and z after it. Sets flags 0x1100 on the leader (id 0) or on
an actor (-1 func_8004C140's, a negative id a script variable, else the func_8003AE04 actor of
that kind with mask 2), which also gets state 2; x and z (-1: the actor's, -2: the leader's)
go to the target place D_8011FB08, whose timer is cleared.
Each arm stores the target place itself: one store sequence after the if leaves the five stores
and the return value in one block, where sched1 puts v0 = -2 first; per arm, jump2 merges the
two identical tails after sched1 (US and EU exact)
================
*/
s32 func_8004F458( void )
{
    UnkActor_8003ADE8 *actor;
    s16 id;
    s16 index;
    s16 x;
    s16 z;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    z = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( id == 0 ) {
        D_80133DD8.unk_408->unk_0.unk_0 |= 0x1100;
        D_8011FB08.unk_C = x;
        D_8011FB08.unk_8 = x;
        D_8011FB08.unk_E = z;
        D_8011FB08.unk_A = z;
        D_8011FB08.unk_0 = 0;
    } else {
        if ( id == -1 ) {
            index = func_8004C140();
        } else {
            if ( id < 0 ) {
                id = ( &D_8010DFB8.unk_0[20] )[id].n;
            }
            index = func_8003AE04( id, 2 );
        }
        actor = Fld_GetActor( index );
        actor->unk_8C = 2;
        actor->unk_3C.unk_0 |= 0x1100;
        if ( x == -1 ) {
            x = actor->unk_3C.unk_4;
        }
        if ( z == -1 ) {
            z = actor->unk_3C.unk_8;
        }
        if ( x == -2 ) {
            x = D_80133DD8.unk_408->unk_0.unk_4;
        }
        if ( z == -2 ) {
            z = D_80133DD8.unk_408->unk_0.unk_8;
        }
        D_8011FB08.unk_C = x;
        D_8011FB08.unk_8 = x;
        D_8011FB08.unk_E = z;
        D_8011FB08.unk_A = z;
        D_8011FB08.unk_0 = 0;
    }
    return -2;
}

/*
================
func_8004F618

Script command on the second layer's windows (D_8012D288, bits 16 and 17 of D_80120280[1]):
a mode byte and a 16-bit value. Mode 1 or 2 opens window mode - 1 at the place and size after
it (-1, -2 close it); the layer is drawn with them while one is open (D_800D2DC0). Mode 0
opens the next free window on the actor of that kind, when the map allows it (unk_9)
================
*/
s32 func_8004F618( void )
{
    UnkActor_8003ADE8 *actor;
    unk8012D288_t *win;
    s16 id;
    s16 mode;
    s32 i;

    mode = (s8)*D_8012D108.unk_0++;
    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( mode != 0 ) {
        win = &D_8012D288[ABS( mode ) - 1];
        win->unk_0 = id;
        win->unk_2 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        win->unk_4 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        win->unk_6 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        win->unk_8 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        win->unk_A = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        if ( mode == 1 ) {
            D_80120280[1].flags |= LAYERF_WINDOW0;
        }
        if ( mode == -1 ) {
            D_80120280[1].flags &= ~LAYERF_WINDOW0;
        }
        if ( mode == 2 ) {
            D_80120280[1].flags |= LAYERF_WINDOW1;
        }
        if ( mode == -2 ) {
            D_80120280[1].flags &= ~LAYERF_WINDOW1;
        }
        if ( D_80120280[1].flags & LAYERF_WINDOWS ) {
            D_80120280[1].flags |= LAYERF_DRAWN;
        } else {
            D_80120280[1].flags &= ~LAYERF_DRAWN;
        }
        if ( D_80120280[1].flags & LAYERF_WINDOWS ) {
            D_800D2DC0 = 1;
            Fld_RedrawWindows( &D_80120280[1] );
        } else {
            D_800D2DC0 = 0;
        }
    } else {
        if ( D_8012D108.unk_28->unk_9 != 0 ) {
            actor = Fld_GetActor( func_8003AE04( id, 0 ) );
            i = ( D_80120280[1].flags >> 16 ) & 1;
            win = &D_8012D288[i];
            win->unk_0 = actor->unk_3C.unk_4 / 16 - win->unk_4 / 2;
            win->unk_2 = actor->unk_3C.unk_8 / 16 - win->unk_6 / 2;
            D_80120280[1].flags |= LAYERF_DRAWN;
            switch ( i ) {
            case 0:
                D_80120280[1].flags |= LAYERF_WINDOW0;
                actor->unk_3C.unk_0 |= 0x40000;
                break;
            case 1:
                D_80120280[1].flags |= LAYERF_WINDOW1;
                actor->unk_3C.unk_0 |= 0x80000;
                break;
            }
        }
        if ( D_80120280[1].flags & LAYERF_WINDOWS ) {
            Fld_RedrawWindows( &D_80120280[1] );
        }
    }
    return -2;
}

/*
================
func_8004F9D8

Script command: starts the on-screen timer D_8012D108.unk_58 (frames) at the minutes and
seconds after it, towards the minutes and seconds after those (unk_5C), counting up (unk_54
1, to the end of that second) or down (-1); the fifth value hides the tenths. Equal times
close the timer's panel
================
*/
s32 func_8004F9D8( void )
{
    s16 minutes;
    s16 seconds;
    s16 endMinutes;
    s16 endSeconds;
    s16 noTenths;
    s32 start;
    s32 end;

    minutes = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    seconds = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    endMinutes = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    endSeconds = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    noTenths = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    start = minutes * 3600 + seconds * 60;
    end = endMinutes * 3600 + endSeconds * 60;
    D_8012D108.unk_58 = start;
    D_8012D108.unk_5C = end;
    D_8012D108.unk_56 = noTenths;
    if ( start == end ) {
        D_8012D108.unk_54 = 0;
        Menu_ClosePanel( &D_80117A18 );
    } else {
        if ( start < end ) {
            D_8012D108.unk_54 = 1;
            D_8012D108.unk_5C = end + 59;
        }
        if ( D_8012D108.unk_5C < start ) {
            D_8012D108.unk_54 = -1;
            // BUG (decision V): retail reloads unk_5C and stores it back unchanged here (lw, sw);
            // the statement that compiled to it is unknown (the up branch adds 59 to the end).
            // Not setVector or another SDK macro: retail stores only this one word, not the
            // words around it. EU (cdk) is exact with this line and 15 words off without it,
            // and `= end` is 3 words off in US and 9 in EU (lane 77): the original had a
            // statement here that stores unk_5C unchanged; its spelling is open
            // RULE-EXCEPTION: R17, decision V: EU proves a statement here; its spelling is open
            D_8012D108.unk_5C = D_8012D108.unk_5C;
        }
        if ( noTenths ) {
            Menu_OpenPanel( &D_80117A18, &D_800C85A4[4], PANELF_INSTANT );
        } else {
            Menu_OpenPanel( &D_80117A18, &D_800C85A4[5], PANELF_INSTANT );
        }
    }
    return -2;
}

/*
================
func_8004FBC4

Script command: the 24-bit id after it: with bit 23 set, kept (without that bit) in
D_800D2E24; with bit 12, func_80062B40 with its low 12 bits; else played with func_800641E0
================
*/
s32 func_8004FBC4( void )
{
    s32 id;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) | ( D_8012D108.unk_0[2] << 16 );
    D_8012D108.unk_0 += 3;
    if ( id & 0x800000 ) {
        id &= ~0x800000;
        D_800D2E24 = id;
    } else if ( id & 0x1000 ) {
        func_80062B40( 3, id & 0xFFF );
    } else {
        func_800641E0( id );
    }
    return -2;
}

/*
================
func_8004FC5C

Script command: func_80063B00 with the 24-bit id after it, which also goes to D_800D2D18 when
none of its bits 0xF3F000 are set
================
*/
s32 func_8004FC5C( void )
{
    s32 id;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) | ( D_8012D108.unk_0[2] << 16 );
    D_8012D108.unk_0 += 3;
    func_80063B00( id );
    if ( !( id & 0xF3F000 ) ) {
        D_800D2D18 = id;
    }
    return -2;
}

/*
================
func_8004FCD8

Script command on character c's place record D_80133DD8.unk_440[c] (the signed bytes after it:
c, then a state): a state of 0 or more takes a byte, x, z (16-bit; -2 the leader's, z -3 the
leader's - 16) and a direction byte, each kept unless -1, and places the character
(func_8003A850, while D_800D2FB4 is set); the player lets go of the character first. State -2
stops the actor of c, any other negative one makes the player take hold of it
================
*/
s32 func_8004FCD8( void )
{
    UnkActor_8003ADE8 *actor;
    UnkStruct_80134218 *rec;
    s16 c;
    s16 state;
    s16 b;
    s16 x;
    s16 z;
    s16 dir;

    c = (s8)*D_8012D108.unk_0++;
    state = (s8)*D_8012D108.unk_0++;
    if ( state >= 0 ) {
        b = (s8)*D_8012D108.unk_0++;
        x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        z = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        dir = (s8)*D_8012D108.unk_0++;
        if ( x == -2 ) {
            x = D_80133DD8.unk_408->unk_0.unk_4;
        }
        if ( z == -2 ) {
            z = D_80133DD8.unk_408->unk_0.unk_8;
        }
        if ( z == -3 ) {
            z = D_80133DD8.unk_408->unk_0.unk_8 - 16;
        }
        rec = &D_80133DD8.unk_440[c];
        rec->unk_0 = state;
        if ( D_80133DD8.unk_410->unk_12 == c ) {
            D_80133DD8.unk_410->unk_12 = 0;
            D_800D25EC = 0;
        }
        if ( state != 0 ) {
            if ( b != -1 ) {
                rec->unk_1 = b;
            }
            if ( x != -1 ) {
                rec->unk_4 = x;
            }
            if ( z != -1 ) {
                rec->unk_8 = z;
            }
            if ( dir != -1 ) {
                rec->unk_2 = dir * 3;
            }
            if ( D_800D2FB4 != 0 ) {
                func_8003A850( c );
            }
        }
        return -2;
    }
    if ( state == -2 ) {
        func_8003B528( func_8003A7D8( c ) - 1, 2 );
        return -2;
    }
    D_80133DD8.unk_410->unk_12 = func_8003A7D8( c );
    actor = Fld_GetActor( D_80133DD8.unk_410->unk_12 - 1 );
    D_80133DD8.unk_410->unk_14E = actor->unk_4->unk_6;
    func_8003B528( D_80133DD8.unk_410->unk_12 - 1, 2 );
    func_8004CF78( actor->unk_3C.unk_4, actor->unk_3C.unk_8, actor->unk_3C.unk_22 );
    func_8004D000( 0 );
    D_80133DD8.unk_408->unk_0.unk_24 = c != 2 ? D_800D2D4E * 2 : D_800D2D4E;
    D_800D25EC = 1;
    return -2;
}

/*
================
func_8004FFDC

Script command: sets setting byte 6 and D_800D2CAB, then runs func_80024F48
================
*/
void func_8004FFDC( void )
{
    D_800D2544->unk_6 = 1;
    D_800D2CAB = 1;
    func_80024F48();
}

/*
================
func_80050014

Script command: the two 16-bit values and the signed byte after it go to D_80133DD8.unk_464,
unk_468 and unk_46C
================
*/
s32 func_80050014( void )
{
    D_80133DD8.unk_464 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    D_80133DD8.unk_468 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    D_80133DD8.unk_46C = (s8)*D_8012D108.unk_0++;
    return -2;
}

void func_80050084(void) {
}

/*
================
func_8005008C

func_80021D14 (back to main's setjmp)
================
*/
void func_8005008C( void )
{
    func_80021D14();
}

/*
================
func_800500AC

Script command: func_8002F5D0 with the two bytes after it
================
*/
s32 func_800500AC( void )
{
    s32 i;
    s32 set;

    i = *D_8012D108.unk_0++;
    set = *D_8012D108.unk_0++;
    func_8002F5D0( i, set );
    return -2;
}

/*
================
func_800500F4

Starts the map's script for actor kind kind, as actor (-1 for none), after clearing flags
0x1E0..0x1EA (not 0x1E3) and setting flag (unless negative). While a script runs the start
waits in D_801176E8 (four at most); nothing while D_800D2C38 is set or the player's action is
of kind 9
================
*/
void func_800500F4( s32 kind, s32 flag, UnkActor_8003ADE8 *actor )
{
    if ( D_800D2C38 != 0 ) {
        return;
    }
    if ( D_80133DD8.unk_410->unk_14A.unk_0 != 0 && D_80133DD8.unk_410->unk_14A.unk_2 == 9 ) {
        return;
    }
    D_800D2D44 = 0;
    if ( D_8012D108.unk_0 != NULL ) {
        if ( D_800D2F80 < 4 ) {
            D_801176E8[D_800D2F80] = kind;
            D_801176D8[D_800D2F80] = flag;
            D_8011FB18[D_800D2F80] = actor;
            D_800D2F80++;
        }
        return;
    }
    D_800D2DC0 = 0;
    D_800D2C50 |= 2;
    func_80050E04( 0x1E0 );
    func_80050E04( 0x1E1 );
    func_80050E04( 0x1E2 );
    func_80050E04( 0x1E4 );
    func_80050E04( 0x1E5 );
    func_80050E04( 0x1E6 );
    func_80050E04( 0x1E7 );
    func_80050E04( 0x1E8 );
    func_80050E04( 0x1E9 );
    func_80050E04( 0x1EA );
    if ( flag >= 0 ) {
        func_80050DC0( flag );
    }
    D_8012D108.unk_0 = func_80050BD4( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_40[kind] );
    D_8012D108.unk_8 = -1;
    if ( actor == (UnkActor_8003ADE8 *)-1 ) {
        D_8012D108.unk_20 = -1;
    } else {
        D_8012D108.unk_20 = actor - Fld_GetActor( 0 );
    }
    D_800D2F0C = 0;
}

/*
================
func_800502E0

Starts script i of D_80019B08 (not while D_800D2C38 is set): no command pending, D_800D2C50
bit 1 set, and its number in D_8010DFB8.unk_CC
================
*/
void func_800502E0( s32 i )
{
    u8 *script;

    if ( D_800D2C38 == 0 ) {
        script = D_80019B08[i];
        D_8012D108.unk_8 = -1;
        D_800D2DC0 = 0;
        D_8012D108.unk_20 = -1;
        D_800D2F0C = 0;
        D_8010DFB8.unk_CC = i;
        D_800D2C50 |= 2;
        D_8012D108.unk_0 = script;
    }
}

/*
================
func_80050354

Starts the map's script i (D_8012D108.unk_50), unless a script runs or the map has none
================
*/
void func_80050354( s32 i )
{
    if ( D_8012D108.unk_50 != NULL && D_8012D108.unk_0 == NULL ) {
        D_800D2DC0 = 0;
        D_800D2C50 |= 2;
        D_8012D108.unk_0 = func_80050BD4( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_50[i] );
        D_8012D108.unk_8 = -1;
        D_8012D108.unk_20 = -1;
        D_800D2F0C = 0;
    }
}

/*
================
func_800503F0

Starts the map's script D_8012D108.unk_56, if it has one
================
*/
void func_800503F0( void )
{
    if ( D_8012D108.unk_56 != 0 ) {
        D_800D2DC0 = 0;
        D_800D2C50 |= 2;
        D_8012D108.unk_0 = func_80050BD4( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_56 );
        D_8012D108.unk_8 = -1;
        D_8012D108.unk_20 = -1;
        D_800D2F0C = 0;
    }
}

/*
================
func_80050464

The map's part of a frame, given the pad word. Counts the script timer D_8012D108.unk_58 up
(a tick sound every 60 frames, func_800503F0 at its end); handles the actor the leader touches
(its script starts with func_800500F4: 0x1E5 for flag 0x40000, 0x1E1 for 0x80004000, else
0x1E0; flag 4 is a way out, func_8003205C) and the one it stopped touching (0x1E6); then runs
the script commands while D_800D2C50 has flag 2. Returns pad, without 0x20340000 once the
script has ended
================
*/
s32 func_80050464( s32 pad )
{
    UnkActor_8003ADE8 *actor;
    unk801341E8_t *pl;
    unkGame_t *game;
    s32 ok;
    s32 touch;
    s32 bits;
    s32 kind;
    s32 flag;
    s32 op;
    s32 i;

    touch = 0;
    D_80133DD8.unk_410->unk_10 = 0;
    if ( !( D_800D2C50 & 0x60000006 ) ) {
        if ( D_8012D108.unk_54 != 0
             && ( D_80133DD8.unk_410->unk_14A.unk_0 == 0 || D_80133DD8.unk_410->unk_14A.unk_2 != 9 )
             && D_80133DD8.unk_410->unk_F2 == 0 && !( D_80133DD8.unk_408->unk_0.unk_0 & 0x80 )
             && D_8012D108.unk_58 >= 0 && D_8012D108.unk_58 <= 215998 ) {
            D_8012D108.unk_58 += D_8012D108.unk_54;
            if ( D_8012D108.unk_58 % 60 == 0 && D_8010E15C != 0 ) {
                func_800641E0( D_8010E15C | 0x40000 );
            }
            if ( D_8012D108.unk_58 == D_8012D108.unk_5C ) {
                D_8012D108.unk_54 = 0;
                func_800503F0();
            }
        }
        game = &D_80133DD8;
        pl = D_80133DD8.unk_410;
        if ( D_80133DD8.unk_408->unk_28 != 0 ) {
            actor = Fld_GetActor( D_80133DD8.unk_408->unk_28 - 1 );
            ok = 1;
            if ( pl->unk_12 != 0 && pl->unk_14E == 2 && D_800D25EC != 0
                 && ( !( actor->unk_90 & 0x800 ) || actor->unk_4->unk_C < 0 ) ) {
                ok = 0;
            }
            // the test for a new actor under flag 0x10000 is written in both branches: retail
            // jumps from the first into the one copy GCC keeps (cross-jumping)
            if ( ( pad & 0x200000 ) && pl->unk_F2 == 0 && pl->unk_F8 == 0 && pl->unk_14A.unk_0 == 0
                 && pl->unk_74.unk_0 == 0 && pl->unk_E0 == 0 && pl->unk_E8 == 0
                 && pl->unk_60.unk_0 == 0 && func_80042870( 0x10 ) == 0 && ok ) {
                if ( !( game->unk_408->unk_2C & 0x10000 ) ) {
                    touch = 1;
                    func_8003296C( &D_80133DD8 );
                } else if ( game->unk_408->unk_2A == 0
                            || actor->unk_4->unk_A
                                   != Fld_GetActor( game->unk_408->unk_2A - 1 )->unk_4->unk_A ) {
                    touch = 1;
                }
            } else if ( pl->unk_F2 == 0 && pl->unk_F8 == 0 && ( game->unk_408->unk_2C & 0x10000 ) ) {
                if ( game->unk_408->unk_2A == 0
                     || actor->unk_4->unk_A
                            != Fld_GetActor( game->unk_408->unk_2A - 1 )->unk_4->unk_A ) {
                    touch = 1;
                }
            }
            if ( touch ) {
                bits = game->unk_408->unk_2C;
                if ( bits & 4 ) {
                    if ( pl->unk_60.unk_0 == 0 ) {
                        func_8003205C( game );
                        game->unk_408->unk_0.unk_24 = D_800D2D4E;
                    }
                } else {
                    kind = actor->unk_4->unk_A;
                    if ( kind != 0 ) {
                        // BUG: flag stays unset when unk_C is negative without flag 0x4000
                        if ( bits & 0x40000 ) {
                            D_8010DFB8.unk_0[15].n = -1;
                            flag = 0x1E5;
                        } else if ( bits & 0x80004000 ) {
                            if ( actor->unk_4->unk_C >= 0 || ( bits & 0x4000 ) ) {
                                D_8010DFB8.unk_0[12].n = actor->unk_4->unk_C;
                                flag = 0x1E1;
                            }
                        } else {
                            flag = 0x1E0;
                            if ( !( bits & 0x10001 ) ) {
                                for ( i = 0; i < D_800D2E68; i++ ) {
                                    D_80133DD8.unk_E4[D_80133DD8.unk_8.unk_0[i]].unk_0.unk_24 =
                                        D_800D2D4E;
                                }
                            }
                        }
                        if ( D_8012D108.unk_40[kind] >= 2 ) {
                            actor->unk_64 = 1;
                            func_800500F4( kind, flag, actor );
                        }
                        game->unk_408->unk_2A = game->unk_408->unk_28;
                    } else if ( D_800D2FB4 != 0 && pl->unk_12 == 0 ) {
                        pl->unk_12 = game->unk_408->unk_28;
                        pl->unk_14E = Fld_GetActor( pl->unk_12 - 1 )->unk_4->unk_6;
                        if ( pl->unk_14E == 2 ) {
                            D_800D2604 = 0x40002;
                        }
                        if ( pl->unk_14E == 0 || pl->unk_14E == 2 ) {
                            func_800502E0( abs( pl->unk_0 ) % 24 / 6 + 3 );
                        }
                        pl->unk_F4 = 0;
                        pl->unk_28.unk_16 &= ~4;
                        func_80040018( 0 );
                        D_800E1110.unk_1E = D_800E1110.unk_1F = D_800E1110.unk_20 = 0x80;
                    }
                }
            }
        } else {
            if ( D_80133DD8.unk_408->unk_2A != 0 ) {
                D_80133DD8.unk_408->unk_28 = D_80133DD8.unk_408->unk_2A;
                actor = Fld_GetActor( D_80133DD8.unk_408->unk_2A - 1 );
                if ( actor->unk_90 & 0x40000 ) {
                    kind = actor->unk_4->unk_A;
                    D_8010DFB8.unk_0[15].n = -1;
                    func_800500F4( kind, 0x1E6, actor );
                }
            }
            game->unk_408->unk_2A = 0;
        }
    }
    if ( ( D_800D2C50 & 0x60000004 ) && D_8010DFB8.unk_D8 == 0 ) {
        return pad;
    }
    if ( D_800D2C50 & 2 ) {
        do {
            op = D_8012D108.unk_8;
            if ( op < 0 ) {
                if ( D_8012D108.unk_10 != 0
                     && D_8012D108.unk_0 == D_8012D108.unk_80[D_8012D108.unk_10 - 1].unk_4 ) {
                    D_8012D108.unk_0 = D_8012D108.unk_80[D_8012D108.unk_10 - 1].unk_0;
                }
                op = *D_8012D108.unk_0++;
            }
            D_8012D108.unk_8 = D_800C85DC[op]( op, pad );
        } while ( D_8012D108.unk_8 == -2 );
        if ( !( D_800D2C50 & 2 ) ) {
            pad &= 0xDFCBFFFF;
        }
    }
    return pad;
}

/*
================
func_80050BD4

p, moved up 64 KiB when it lies below the buffer of resource -4
================
*/
u8 *func_80050BD4( u8 *p )
{
    if ( p < (u8 *)func_80025208( -4 ) ) {
        p += 0x10000;
    }
    return p;
}

/*
================
func_80050C14

The map data at the 16-bit offset at p (low byte first)
================
*/
u8 *func_80050C14( u8 *p )
{
    return func_80050BD4( (u8 *)D_8012D108.unk_24 + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
func_80050C4C

Past the 16-bit offset at p when cond is 0, else its target
================
*/
u8 *func_80050C4C( u8 *p, s32 cond )
{
    if ( cond != 0 ) {
        return func_80050C14( p );
    }
    return p + 2;
}

/*
================
func_80050C78

Evaluates the script expression at *cursor: runs the operator its first byte names
(D_800C8680), which reads its operands past it
================
*/
s32 func_80050C78( u8 **cursor )
{
    return D_800C8680[*( *cursor )++]( cursor, 0 );
}

/*
================
func_80050CC4

Script operand: a 16-bit signed constant (low byte first)
================
*/
s32 func_80050CC4( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s16)( p[0] | ( p[1] << 8 ) );
}

/*
================
func_80050CF0

Script variable D_800D2D98: set from the next expression when set > 0
================
*/
s32 func_80050CF0( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        D_800D2D98 = func_80050C78( cursor );
    }
    return D_800D2D98;
}

/*
================
func_80050D24

Script operand: a random number
================
*/
s32 func_80050D24( u8 **cursor, s32 set )
{
    return rand();
}

/*
================
func_80050D44

Script operand: a variable of D_8010DFB8 (a negative number n is variable n + 20); with set > 0
it first takes the value of the expression after it
================
*/
s32 func_80050D44( u8 **cursor, s32 set )
{
    s32 i;

    i = func_80050C78( cursor );
    if ( i < 0 ) {
        i += 20;
    }
    if ( set > 0 ) {
        D_8010DFB8.unk_0[i].n = func_80050C78( cursor );
    }
    return D_8010DFB8.unk_0[i].n;
}

/*
================
func_80050DC0

Sets flag i of D_80104570
================
*/
void func_80050DC0( s32 i )
{
    D_80104570[i / 32] |= 1 << ( i % 32 );
}

/*
================
func_80050E04

Clears flag i of D_80104570
================
*/
void func_80050E04( s32 i )
{
    D_80104570[i / 32] &= ~( 1 << ( i % 32 ) );
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050E4C);
#ifdef NON_MATCHING
/*
================
func_80050E4C

Flag i of D_80104570: -1 when set, else 0

NON_MATCHING (exact, parked): byte-exact only with the single-use locals word and bit, which
keep GCC from folding the test into (word >> r) & 1; its siblings func_80050DC0 and
func_80050E04 match only without them. A temp that steers codegen (Section F), so open
Sweep 2 (2026-12-02): an if with return -1 / return 0, a ?:, the plain -( ( ... ) != 0 ), and a word
or a bit local alone all fold into the shift (850..1190 against 0); only both locals keep the and
Reviewed 2026-12-12: still parked; EU@cdk is 1 word off with these locals (counterpart ratio 0.70)
Lane 79: the EU counterpart is right (neighbours map 1:1, DC0/E04/E90 exact; the 0.70 is cdk's
branch for the != 0). EU's one word: it sets up D_80104570's address before the sll; the same with
?:, a bit = *word & mask local or D_80104570 + i / 32 (an if/return: EU 19 words), so still parked
Lane 106: word = D_80104570 then word += i / 32 (US 8, EU 7), word as a value local (US 3, EU 5),
bit declared first, u32 bit: none better than EU 1 word, so still parked
================
*/
s32 func_80050E4C( s32 i )
{
    s32 *word;
    s32 bit;

    word = &D_80104570[i / 32];
    bit = 1 << ( i % 32 );
    return -( ( *word & bit ) != 0 );
}
#endif

/*
================
func_80050E90

Script variable: flag n of D_80104570 (-1 and -2: the current actor's two flag ids), set or
cleared from the next expression when set > 0; flags from 0x500 on read as 0
================
*/
s32 func_80050E90( u8 **cursor, s32 set )
{
    s32 n;
    s32 value;

    n = func_80050C78( cursor );
    if ( n == -1 ) {
        n = Fld_GetActor( func_8004C140() )->unk_4->unk_0;
    } else if ( n == -2 ) {
        n = Fld_GetActor( func_8004C140() )->unk_4->unk_2;
    }
    if ( set > 0 ) {
        value = func_80050C78( cursor );
    }
    if ( (u32)n < 0x500 ) {
        if ( set > 0 ) {
            if ( value != 0 ) {
                func_80050DC0( n );
            } else {
                func_80050E04( n );
            }
        }
        return func_80050E4C( n );
    }
    return 0;
}

/*
================
func_80050F88

Script operand: the address of the map data at a 16-bit offset
================
*/
s32 func_80050F88( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s32)func_80050BD4( (u8 *)D_8012D108.unk_24 + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
func_80050FD0

The party size D_800D2E68
================
*/
s16 func_80050FD0( void )
{
    return D_800D2E68;
}

/*
================
func_80050FDC

Script variable D_80133DD8.unk_404: set from the next expression when set > 0
================
*/
s32 func_80050FDC( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        D_80133DD8.unk_404 = func_80050C78( cursor );
    }
    return D_80133DD8.unk_404;
}

/*
================
func_80051010

Script variable: party slot n (set <= 0). With set > 0, n = -1 adds the character of the next
expression to the party at the leader's place (-1 when the party is full or has it), and
n = -2 takes it out (-1 when it was not in the party); the leader's record and
Fld_SetLeader follow the new first slot
================
*/
s32 func_80051010( u8 **cursor, s32 set )
{
    s32 id;
    s32 x;
    s32 z;
    s32 dir;
    s32 i;
    s32 j;
    s32 ch;

    id = func_80050C78( cursor );
    if ( set > 0 ) {
        if ( id == -1 ) {
            id = func_80050C78( cursor );
            if ( D_800D2E68 == 3 ) {
                id = -1;
            } else {
                x = D_80133DD8.unk_408->unk_0.unk_4;
                z = D_80133DD8.unk_408->unk_0.unk_8;
                dir = D_80133DD8.unk_408->unk_0.unk_20;
                for ( i = 0; i < D_800D2E68; i++ ) {
                    if ( D_80133DD8.unk_8.unk_0[i] == id ) {
                        id = -1;
                        break;
                    }
                }
                if ( i >= D_800D2E68 ) {
                    D_80133DD8.unk_8.unk_0[D_800D2E68++] = id;
                    D_80133DD8.unk_E4[id].unk_0.unk_4 = x;
                    D_80133DD8.unk_E4[id].unk_0.unk_8 = z;
                    D_80133DD8.unk_E4[id].unk_0.unk_20 = dir;
                    if ( D_800D2E68 >= 2 ) {
                        for ( j = 0; j < D_800D2E68; j++ ) {
                            D_80133DD8.unk_43A[D_80133DD8.unk_8.unk_0[j]] = 1;
                        }
                        for ( ch = 0; ch < 3; ch++ ) {
                            if ( func_8003050C( ch ) == 0 && D_80133DD8.unk_43A[ch] != 0 ) {
                                D_80133DD8.unk_8.unk_0[D_800D2E68++] = ch;
                                D_80133DD8.unk_E4[ch].unk_0.unk_4 = x;
                                D_80133DD8.unk_E4[ch].unk_0.unk_8 = z;
                                D_80133DD8.unk_E4[ch].unk_0.unk_20 = dir;
                            }
                        }
                        D_80133DD8.unk_43A[D_80133DD8.unk_8.unk_0[0]] = 2;
                    }
                }
            }
        } else if ( id == -2 ) {
            id = func_80050C78( cursor );
            for ( i = 0; i < D_800D2E68; i++ ) {
                if ( D_80133DD8.unk_8.unk_0[i] == id ) {
                    for ( j = i; j < D_800D2E68 - 1; j++ ) {
                        D_80133DD8.unk_8.unk_0[j] = D_80133DD8.unk_8.unk_0[j + 1];
                    }
                    D_80133DD8.unk_8.unk_0[j] = -1;
                    D_80133DD8.unk_43A[id] = 0;
                    if ( --D_800D2E68 == 1 ) {
                        D_80133DD8.unk_43A[D_80133DD8.unk_8.unk_0[0]] = 0;
                    }
                    break;
                }
            }
            if ( i >= D_800D2E68 ) {
                id = -1;
            }
        }
    } else {
        id = D_80133DD8.unk_8.unk_0[id];
    }
    if ( D_80133DD8.unk_8.unk_0[0] != -1 ) {
        D_80133DD8.unk_408 = &D_80133DD8.unk_E4[D_80133DD8.unk_8.unk_0[0]];
        Fld_SetLeader( D_80133DD8.unk_8.unk_0[0] );
    }
    return id;
}

/*
================
func_800513C4

Script variable: unk_2 of character n (level), set from the next expression when set > 0
================
*/
s32 func_800513C4( u8 **cursor, s32 set )
{
    s32 n;

    n = func_80050C78( cursor );
    if ( set > 0 ) {
        D_80133DD8.unk_14[n].unk_2 = func_80050C78( cursor );
    }
    return D_80133DD8.unk_14[n].unk_2;
}

/*
================
func_80051450

Script variable: unk_20 of character n, set from the next expression when set > 0
================
*/
s32 func_80051450( u8 **cursor, s32 set )
{
    s32 n;

    n = func_80050C78( cursor );
    if ( set > 0 ) {
        D_80133DD8.unk_14[n].unk_20 = func_80050C78( cursor );
    }
    return D_80133DD8.unk_14[n].unk_20;
}

/*
================
func_800514DC

Script variable: unk_1 of character n (flags), set from the next expression when set > 0
================
*/
s32 func_800514DC( u8 **cursor, s32 set )
{
    s32 n;

    n = func_80050C78( cursor );
    if ( set > 0 ) {
        D_80133DD8.unk_14[n].unk_1 = func_80050C78( cursor );
    }
    return D_80133DD8.unk_14[n].unk_1;
}

/*
================
func_80051568

The entry list D_80133DD8.unk_174 for the scripts: n 0 asks whether entry id is held (-1 when
it is, else 0); n > 0 adds one (up to 99 with the ones equipped, or into a free slot), n < 0
takes one away. 0 when that was done, else -1
================
*/
s32 func_80051568( s32 id, s32 n )
{
    s32 result;
    s32 full;
    s32 i;

    if ( n != 0 ) {
        full = 0;
        result = -1;
        for ( i = 0; i < 0x100; i++ ) {
            if ( D_80133DD8.unk_174[i] == id && D_80133DD8.unk_274[i] != 0 ) {
                if ( n > 0 ) {
                    if ( D_80133DD8.unk_274[i] + func_80046124( id ) < 99 ) {
                        D_80133DD8.unk_274[i]++;
                        result = 0;
                    } else {
                        full = 1;
                    }
                } else {
                    D_80133DD8.unk_274[i]--;
                    result = 0;
                }
                break;
            }
        }
        if ( result != 0 && n > 0 && !full ) {
            for ( i = 0; i < 0x100; i++ ) {
                if ( D_80133DD8.unk_274[i] == 0 ) {
                    D_80133DD8.unk_174[i] = id;
                    D_80133DD8.unk_274[i] = 1;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 0x100; i++ ) {
            if ( D_80133DD8.unk_274[i] != 0 && id == D_80133DD8.unk_174[i] ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
func_80051714

Script variable: whether the entry named by the next expression is held (func_80051568). With
set, that expression is followed by an entry id: one of it is added, or taken away when the
first value was -2
================
*/
s32 func_80051714( u8 **cursor, s32 set )
{
    s32 value;

    value = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        return func_80051568( func_80050C78( cursor ), set );
    }
    return func_80051568( value, 0 );
}

/*
================
func_80051780

Script variable: whether character 2's list D_80133DD8.unk_3C4 holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), or taken out when the first value was -2
================
*/
s32 func_80051780( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2)
        value = func_80050C78( cursor );
        result = -1;
        for ( i = 0; i < 64; i++ ) {
            if ( D_80133DD8.unk_3C4[i] == value ) {
                result = 0;
                if ( set <= 0 ) {
                    D_80133DD8.unk_3C4[i] = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 64; i++ ) {
                if ( D_80133DD8.unk_3C4[i] == 0xFF ) {
                    D_80133DD8.unk_3C4[i] = value;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 64; i++ ) {
            if ( D_80133DD8.unk_3C4[i] == 0xFF ) {
                break;
            }
            if ( value == D_80133DD8.unk_3C4[i] ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
func_800518B8

Script variable: whether character 0's list D_80133DD8.unk_374 holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), its unk_4 from D_80015F2C, or taken out when the first
value was -2
================
*/
s32 func_800518B8( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2), as in func_80051780
        value = func_80050C78( cursor );
        result = -1;
        for ( i = 0; i < 8; i++ ) {
            if ( D_80133DD8.unk_374[i].unk_0 == value ) {
                result = 0;
                if ( set <= 0 ) {
                    D_80133DD8.unk_374[i].unk_0 = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 8; i++ ) {
                if ( D_80133DD8.unk_374[i].unk_0 == 0xFF ) {
                    D_80133DD8.unk_374[i].unk_0 = value;
                    D_80133DD8.unk_374[i].unk_4 =
                        D_80015F2C[D_80133DD8.unk_374[i].unk_0].unk_1;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 8; i++ ) {
            if ( D_80133DD8.unk_374[i].unk_0 == 0xFF ) {
                break;
            }
            if ( value == D_80133DD8.unk_374[i].unk_0 ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
func_80051A20

Script variable: whether character 1's list D_80133DD8.unk_3A4 holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF) with its D_80016460 count, or taken out when the first value
was -2
================
*/
s32 func_80051A20( u8 **cursor, s32 set )
{
    s32 value;
    s32 result;
    s32 i;

    value = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a1); a separate id local moves 18 words
        value = func_80050C78( cursor );
        result = -1;
        for ( i = 0; i < 16; i++ ) {
            if ( D_80133DD8.unk_3A4[i].unk_0 == value ) {
                result = 0;
                if ( set <= 0 ) {
                    D_80133DD8.unk_3A4[i].unk_0 = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 16; i++ ) {
                if ( D_80133DD8.unk_3A4[i].unk_0 == 0xFF ) {
                    D_80133DD8.unk_3A4[i].unk_0 = value;
                    D_80133DD8.unk_3A4[i].unk_1 = D_80016460[value & 0xF].unk_1;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 16; i++ ) {
            if ( D_80133DD8.unk_3A4[i].unk_0 == 0xFF ) {
                break;
            }
            if ( value == D_80133DD8.unk_3A4[i].unk_0 ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
func_80051B80

Script variable: whether a character holds tool id (the next expression; unk_2F, 0xFF for an
empty place), -1 when one does. With set, that expression is followed by the tool: it is given
to its owner (character id / 4) in a free place, or taken away when the first value was -2
(the others move up, and unk_0 with them); 0 once done, else -1
================
*/
s32 func_80051B80( u8 **cursor, s32 set )
{
    unkCharacter_t *ch;
    s32 id;
    s32 result;
    s32 i;
    s32 j;
    s32 k;

    id = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( id == -2 ) {
            set = -set;
        }
        id = func_80050C78( cursor );
        result = -1;
        for ( i = 0; i < 3; i++ ) {
            ch = &D_80133DD8.unk_14[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->unk_2F[j] == id ) {
                    if ( set <= 0 ) {
                        for ( k = j; k < 3; k++ ) {
                            ch->unk_2F[k] = ch->unk_2F[k + 1];
                            if ( ch->unk_0 == k && k != 0 ) {
                                ch->unk_0--;
                            }
                        }
                        ch->unk_2F[k] = 0xFF;
                        if ( ch->unk_0 == k && k != 0 ) {
                            ch->unk_0--;
                        }
                    }
                    result = 0;
                    break;
                }
            }
        }
        if ( result != 0 && set > 0 ) {
            i = id / 4;
            ch = &D_80133DD8.unk_14[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->unk_2F[j] == 0xFF ) {
                    ch->unk_2F[j] = id;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 3; i++ ) {
            ch = &D_80133DD8.unk_14[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->unk_2F[j] == 0xFF ) {
                    break;
                }
                if ( id == ch->unk_2F[j] ) {
                    result = -1;
                    break;
                }
            }
        }
    }
    return result;
}

/*
================
func_80051D7C

Script operator: a == b (-1 for true)
================
*/
s32 func_80051D7C( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a == b );
}

/*
================
func_80051DBC

Script operator: a != b (-1 for true)
================
*/
s32 func_80051DBC( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a != b );
}

/*
================
func_80051DFC

Script operator: a > b (-1 for true)
================
*/
s32 func_80051DFC( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a > b );
}

/*
================
func_80051E38

Script operator: a >= b (-1 for true)
================
*/
s32 func_80051E38( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a >= b );
}

/*
================
func_80051E78

Script operator: a < b (-1 for true)
================
*/
s32 func_80051E78( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a < b );
}

/*
================
func_80051EB4

Script operator: a <= b (-1 for true)
================
*/
s32 func_80051EB4( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a <= b );
}

/*
================
func_80051EF4

Script operator: a & b
================
*/
s32 func_80051EF4( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a & b;
}

/*
================
func_80051F2C

Script operator: a | b
================
*/
s32 func_80051F2C( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a | b;
}

/*
================
func_80051F64

Script operator: a ^ b
================
*/
s32 func_80051F64( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a ^ b;
}

/*
================
func_80051F9C

Script operator: !a (1 for true, unlike the comparisons)
================
*/
s32 func_80051F9C( u8 **cursor, s32 set )
{
    return func_80050C78( cursor ) == 0;
}

/*
================
func_80051FBC

Script operator: a + b
================
*/
s32 func_80051FBC( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a + b;
}

/*
================
func_80051FF4

Script operator: a - b
================
*/
s32 func_80051FF4( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a - b;
}

/*
================
func_8005202C

Script operator: a * b
================
*/
s32 func_8005202C( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a * b;
}

/*
================
func_80052068

Script operator: a / b
================
*/
s32 func_80052068( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a / b;
}

/*
================
func_800520C8

Script operator: a % b
================
*/
s32 func_800520C8( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a % b;
}

/*
================
func_80052128

Evaluates the script expression at *cursor like func_80050C78, passing set to its operator
================
*/
s32 func_80052128( u8 **cursor, s32 set )
{
    return D_800C8680[*( *cursor )++]( cursor, set );
}
