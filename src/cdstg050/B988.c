// B988.c -- BIN\CDSTG.BIN entry 50, unit 1 of 2 of the program of map 50; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md. The map data before it is an object of its own
// (config/cdstg050.yaml, mapdata): this unit's .rodata holds only its jump tables.

#include "common.h"
#include <abs.h>
#include "cdstg050/B988.h"

/*
================
func_8015A988

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015A988( s32 kind )
{
    s32 n;
    s32 i;

    n = D_8015F634->unk_28;
    for ( i = 0; i < n; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == kind ) {
            break;
        }
    }
    return i;
}

/*
================
func_8015A9E4

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_8015A9E4( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_8015A988( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_8015AA9C

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and clears
animation flag 2
================
*/
void func_8015AA9C( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_8015A988( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 &= ~2;
    }
}

/*
================
func_8015AB54
================
*/
s32 func_8015AB54( void )
{
    unkGame_t *game;
    s32 result;

    game = D_8015F634->unk_18;
    result = 0;
    if ( ( game->unk_408->unk_0.unk_0 & 0x81 ) == 1 ) {
        result = game->unk_410->unk_7C.half.unk_0 == 0;
    }
    return result;
}

/*
================
func_8015ABA0

Behaviour of an actor: state 0 waits for the party leader (func_8015AB54) inside its extent,
then sets main's flags 0x8000000 and waits 30 frames (state 1, main's flags 0x8000000 while
the leader stays inside); then the animation of unk_6 for 300 frames (state 2): the leader
inside sets 0x8000000 (and 0x2000000 with func_8015AB54) and restarts the 300, the time
running out plays entry 26 of resource 402 (state 3); once that has played to the end, or
the actor is turned off in state 2, back to state 0 with the animation of unk_4. argv is the
actor (main's func_8003D060 runs the program with it); retail keeps both the argument and the
typed local in registers (a copy at the start), which the cast to a local gives
================
*/
void func_8015ABA0( s32 n, char **argv )
{
    UnkActor_8003ADE8   *actor;
    unk80133EBC_t       *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;
    unkActorAnimEntry_t *entry;

    leader = D_8015F634->unk_18->unk_408;
    actor = (UnkActor_8003ADE8 *)argv;
    switch ( actor->unk_8D ) {
    case 0:
        if ( !( actor->unk_3C.unk_0 & 1 ) || !func_8015AB54() ) {
            return;
        }
        x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
        z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
        dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
        dz = ABS( z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
        if ( dx <= actor->unk_3C.unk_1C / 2 && dz <= actor->unk_3C.unk_1E / 2 ) {
            actor->unk_8E = 30;
            actor->unk_9C = 0;
            actor->unk_8D++;
            actor->unk_3C.unk_14 = actor->unk_3C.unk_8;
            D_8015F634->unk_60 = 0x08000000;
        }
        break;
    case 1:
        if ( actor->unk_3C.unk_0 & 1 ) {
            x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
            z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
            dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
            dz = ABS( z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
            if ( dx <= actor->unk_3C.unk_1C / 2 && dz <= actor->unk_3C.unk_1E / 2 ) {
                D_8015F634->unk_60 = 0x08000000;
            }
        }
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8D++;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_C.unk_10 = actor->unk_4->unk_6 / 100 + 400;
            actor->unk_C.unk_14 = actor->unk_4->unk_6 % 100;
            actor->unk_8E = 300;
            D_8015F634->unk_60 |= 0x0104000A;
        }
        break;
    case 2:
        if ( actor->unk_8E != 0 ) {
            actor->unk_8E--;
        }
        if ( actor->unk_3C.unk_0 & 1 ) {
            x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
            z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
            dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
            dz = ABS( z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
            if ( dx <= actor->unk_3C.unk_1C / 2 && dz <= actor->unk_3C.unk_1E / 2 ) {
                D_8015F634->unk_60 = 0x08000000;
                if ( func_8015AB54() ) {
                    D_8015F634->unk_60 |= 0x02000000;
                }
                actor->unk_8E = 300;
            } else if ( actor->unk_8E == 0 ) {
                actor->unk_C.unk_10 = 402;
                actor->unk_C.unk_14 = 26;
                actor->unk_8D++;
                actor->unk_C.unk_16 |= 0x1000;
                D_8015F634->unk_60 |= 0x0104000A;
            }
        } else {
            actor->unk_8D = 0;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_C.unk_10 = actor->unk_4->unk_4 / 100 + 400;
            actor->unk_C.unk_14 = actor->unk_4->unk_4 % 100;
        }
        break;
    case 3:
        entry = &actor->unk_C.unk_0[actor->unk_C.unk_14];
        if ( actor->unk_C.unk_18 == 1 && actor->unk_C.unk_1A + 1 == entry->unk_0 ) {
            actor->unk_8D = 0;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_C.unk_10 = actor->unk_4->unk_4 / 100 + 400;
            actor->unk_C.unk_14 = actor->unk_4->unk_4 % 100;
        }
        break;
    }
}

/*
================
func_8015B0C4

Behaviour of an actor: state 0 waits for the party leader (func_8015AB54) within its half
width across and 0..120 in front of it, then sets main's flags 0x1040002 and moves it 12 frames
6 a frame (state 1), stays 30 frames (state 2), and moves it back 24 frames 3 a frame
(state 3); in every state main's flags become 0x2000000 while the leader is inside its extent
================
*/
void func_8015B0C4( s32 n, UnkActor_8003ADE8 *actor )
{
    unk80133EBC_t   *leader;
    unkActorBody_t  *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = D_8015F634->unk_18->unk_408;
    body = &actor->unk_3C;
    switch ( actor->unk_8D ) {
    case 0:
        if ( ( actor->unk_3C.unk_0 & 1 ) && func_8015AB54() ) {
            x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
            dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
            z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
            dz = z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A );
            if ( dx <= actor->unk_3C.unk_1C / 2 && dz >= 0 && dz <= 120 ) {
                D_8015F634->unk_60 = 0x01040002;
                actor->unk_8E = 12;
                actor->unk_9C = 0;
                actor->unk_8D++;
                actor->unk_3C.unk_14 = actor->unk_3C.unk_8;
            }
        }
        break;
    case 1:
        actor->unk_9C += 6;
        actor->unk_3C.unk_8 = actor->unk_3C.unk_14 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 30;
            actor->unk_8D++;
        }
        break;
    case 2:
        actor->unk_3C.unk_8 = actor->unk_3C.unk_14 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 24;
            actor->unk_8D++;
        }
        break;
    case 3:
        actor->unk_9C -= 3;
        actor->unk_3C.unk_8 = actor->unk_3C.unk_14 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8D = 0;
        }
        break;
    }
    if ( ( actor->unk_3C.unk_0 & 1 ) && func_8015AB54() ) {
        x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
        z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
        dx = ABS( x - ( body->unk_4 + body->unk_18 ) );
        dz = ABS( z - ( body->unk_8 + body->unk_1A ) );
        if ( dx <= body->unk_1C / 2 && dz <= body->unk_1E / 2 ) {
            D_8015F634->unk_60 = 0x02000000;
        }
    }
}

/*
================
func_8015B3A8

Behaviour of an actor: state 0 waits for the party leader (func_8015AB54) level with it
(within its half depth), then sets main's flags 0x1040001 and waits 3 frames (state 1) and 12
more (state 2 on), moves it to +x 12 frames 6 a frame (state 2), stays 30 frames (state 3)
and moves it back 24 frames 3 a frame (state 4); in every state main's flags become 0x2000000
while the leader is inside its extent
================
*/
void func_8015B3A8( s32 n, UnkActor_8003ADE8 *actor )
{
    unk80133EBC_t   *leader;
    unkActorBody_t  *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = D_8015F634->unk_18->unk_408;
    body = &actor->unk_3C;
    switch ( actor->unk_8D ) {
    case 0:
        if ( ( actor->unk_3C.unk_0 & 1 ) && func_8015AB54() ) {
            z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
            dz = ABS( z - ( body->unk_8 + body->unk_1A ) );
            if ( dz <= body->unk_1E / 2 ) {
                D_8015F634->unk_60 = 0x01040001;
                actor->unk_9C = 0;
                actor->unk_8D++;
                body->unk_10 = body->unk_4;
                actor->unk_8E = 3;
            }
        }
        break;
    case 1:
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 12;
            actor->unk_8D++;
        }
        break;
    case 2:
        actor->unk_9C += 6;
        body->unk_4 = body->unk_10 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 30;
            actor->unk_8D++;
        }
        break;
    case 3:
        body->unk_4 = body->unk_10 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 24;
            actor->unk_8D++;
        }
        break;
    case 4:
        actor->unk_9C -= 3;
        body->unk_4 = body->unk_10 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8D = 0;
        }
        break;
    }
    if ( ( actor->unk_3C.unk_0 & 1 ) && func_8015AB54() ) {
        z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
        x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
        dx = ABS( x - ( body->unk_4 + body->unk_18 ) );
        dz = ABS( z - ( body->unk_8 + body->unk_1A ) );
        if ( dx <= body->unk_1C / 2 && dz <= body->unk_1E / 2 ) {
            D_8015F634->unk_60 = 0x02000000;
        }
    }
}

/*
================
func_8015B698

func_8015B3A8 the other way: the actor moves to -x first
================
*/
void func_8015B698( s32 n, UnkActor_8003ADE8 *actor )
{
    unk80133EBC_t   *leader;
    unkActorBody_t  *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = D_8015F634->unk_18->unk_408;
    body = &actor->unk_3C;
    switch ( actor->unk_8D ) {
    case 0:
        if ( ( actor->unk_3C.unk_0 & 1 ) && func_8015AB54() ) {
            z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
            dz = ABS( z - ( body->unk_8 + body->unk_1A ) );
            if ( dz <= body->unk_1E / 2 ) {
                D_8015F634->unk_60 = 0x01040001;
                actor->unk_9C = 0;
                actor->unk_8D++;
                body->unk_10 = body->unk_4;
                actor->unk_8E = 3;
            }
        }
        break;
    case 1:
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 12;
            actor->unk_8D++;
        }
        break;
    case 2:
        actor->unk_9C += 6;
        body->unk_4 = body->unk_10 - actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 30;
            actor->unk_8D++;
        }
        break;
    case 3:
        body->unk_4 = body->unk_10 - actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 24;
            actor->unk_8D++;
        }
        break;
    case 4:
        actor->unk_9C -= 3;
        body->unk_4 = body->unk_10 - actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8D = 0;
        }
        break;
    }
    if ( ( actor->unk_3C.unk_0 & 1 ) && func_8015AB54() ) {
        z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
        x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
        dx = ABS( x - ( body->unk_4 + body->unk_18 ) );
        dz = ABS( z - ( body->unk_8 + body->unk_1A ) );
        if ( dx <= body->unk_1C / 2 && dz <= body->unk_1E / 2 ) {
            D_8015F634->unk_60 = 0x02000000;
        }
    }
}
