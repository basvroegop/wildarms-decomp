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

    n = mainIface->actorCount;
    for ( i = 0; i < n; i++ ) {
        if ( mainIface->actors[i].def->kind == kind ) {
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

    n = mainIface->script->vars[0].n;
    kind = mainIface->script->vars[1].n;
    lo = mainIface->script->vars[2].n;
    hi = mainIface->script->vars[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_8015A988( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags |= 2;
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

    n = mainIface->script->vars[0].n;
    kind = mainIface->script->vars[1].n;
    lo = mainIface->script->vars[2].n;
    hi = mainIface->script->vars[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_8015A988( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags &= ~2;
    }
}

/*
================
func_8015AB54
================
*/
s32 func_8015AB54( void )
{
    gameState_t *game;
    s32 result;

    game = mainIface->gameState;
    result = 0;
    if ( ( game->leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) ) == BODYF_IN_VIEW ) {
        result = game->player->unk_7C == 0;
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
actor (main's Fld_UpdateActors runs the program with it); retail keeps both the argument and the
typed local in registers (a copy at the start), which the cast to a local gives
================
*/
void func_8015ABA0( s32 n, char **argv )
{
    fldActor_t          *actor;
    fldPlace_t          *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;
    fldAnimEntry_t *entry;

    leader = mainIface->gameState->leader;
    actor = (fldActor_t *)argv;
    switch ( actor->stage ) {
    case 0:
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !func_8015AB54() ) {
            return;
        }
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
        if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
            actor->timer = 30;
            actor->unk_9C = 0;
            actor->stage++;
            actor->body.fracZ = actor->body.z;
            mainIface->requests = MAPREQ_NO_ENCOUNTERS;
        }
        break;
    case 1:
        if ( actor->body.flags & BODYF_IN_VIEW ) {
            x = leader->body.x + leader->body.centreX;
            z = leader->body.z + leader->body.centreZ;
            dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
            dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
            if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
                mainIface->requests = MAPREQ_NO_ENCOUNTERS;
            }
        }
        if ( --actor->timer == 0 ) {
            actor->stage++;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->altAnim / 100 + 400;
            actor->anim.entry = actor->def->altAnim % 100;
            actor->timer = 300;
            mainIface->requests |= MAPREQ_SOUND | SND_MAP | 0xA;
        }
        break;
    case 2:
        if ( actor->timer != 0 ) {
            actor->timer--;
        }
        if ( actor->body.flags & BODYF_IN_VIEW ) {
            x = leader->body.x + leader->body.centreX;
            z = leader->body.z + leader->body.centreZ;
            dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
            dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
            if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
                mainIface->requests = MAPREQ_NO_ENCOUNTERS;
                if ( func_8015AB54() ) {
                    mainIface->requests |= MAPREQ_KNOCK_BACK;
                }
                actor->timer = 300;
            } else if ( actor->timer == 0 ) {
                actor->anim.resId = 402;
                actor->anim.entry = 26;
                actor->stage++;
                actor->anim.flags |= 0x1000;
                mainIface->requests |= MAPREQ_SOUND | SND_MAP | 0xA;
            }
        } else {
            actor->stage = 0;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->anim / 100 + 400;
            actor->anim.entry = actor->def->anim % 100;
        }
        break;
    case 3:
        entry = &actor->anim.entries[actor->anim.entry];
        if ( actor->anim.hold == 1 && actor->anim.frame + 1 == entry->count ) {
            actor->stage = 0;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->anim / 100 + 400;
            actor->anim.entry = actor->def->anim % 100;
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
void func_8015B0C4( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    fldBody_t       *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    body = &actor->body;
    switch ( actor->stage ) {
    case 0:
        if ( ( actor->body.flags & BODYF_IN_VIEW ) && func_8015AB54() ) {
            x = leader->body.x + leader->body.centreX;
            dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
            z = leader->body.z + leader->body.centreZ;
            dz = z - ( actor->body.z + actor->body.centreZ );
            if ( dx <= actor->body.width / 2 && dz >= 0 && dz <= 120 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x2;
                actor->timer = 12;
                actor->unk_9C = 0;
                actor->stage++;
                actor->body.fracZ = actor->body.z;
            }
        }
        break;
    case 1:
        actor->unk_9C += 6;
        actor->body.z = actor->body.fracZ + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->timer = 30;
            actor->stage++;
        }
        break;
    case 2:
        actor->body.z = actor->body.fracZ + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->timer = 24;
            actor->stage++;
        }
        break;
    case 3:
        actor->unk_9C -= 3;
        actor->body.z = actor->body.fracZ + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->stage = 0;
        }
        break;
    }
    if ( ( actor->body.flags & BODYF_IN_VIEW ) && func_8015AB54() ) {
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( body->x + body->centreX ) );
        dz = ABS( z - ( body->z + body->centreZ ) );
        if ( dx <= body->width / 2 && dz <= body->depth / 2 ) {
            mainIface->requests = MAPREQ_KNOCK_BACK;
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
void func_8015B3A8( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    fldBody_t       *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    body = &actor->body;
    switch ( actor->stage ) {
    case 0:
        if ( ( actor->body.flags & BODYF_IN_VIEW ) && func_8015AB54() ) {
            z = leader->body.z + leader->body.centreZ;
            dz = ABS( z - ( body->z + body->centreZ ) );
            if ( dz <= body->depth / 2 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x1;
                actor->unk_9C = 0;
                actor->stage++;
                body->fracX = body->x;
                actor->timer = 3;
            }
        }
        break;
    case 1:
        if ( --actor->timer == 0 ) {
            actor->timer = 12;
            actor->stage++;
        }
        break;
    case 2:
        actor->unk_9C += 6;
        body->x = body->fracX + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->timer = 30;
            actor->stage++;
        }
        break;
    case 3:
        body->x = body->fracX + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->timer = 24;
            actor->stage++;
        }
        break;
    case 4:
        actor->unk_9C -= 3;
        body->x = body->fracX + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->stage = 0;
        }
        break;
    }
    if ( ( actor->body.flags & BODYF_IN_VIEW ) && func_8015AB54() ) {
        z = leader->body.z + leader->body.centreZ;
        x = leader->body.x + leader->body.centreX;
        dx = ABS( x - ( body->x + body->centreX ) );
        dz = ABS( z - ( body->z + body->centreZ ) );
        if ( dx <= body->width / 2 && dz <= body->depth / 2 ) {
            mainIface->requests = MAPREQ_KNOCK_BACK;
        }
    }
}

/*
================
func_8015B698

func_8015B3A8 the other way: the actor moves to -x first
================
*/
void func_8015B698( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    fldBody_t       *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    body = &actor->body;
    switch ( actor->stage ) {
    case 0:
        if ( ( actor->body.flags & BODYF_IN_VIEW ) && func_8015AB54() ) {
            z = leader->body.z + leader->body.centreZ;
            dz = ABS( z - ( body->z + body->centreZ ) );
            if ( dz <= body->depth / 2 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x1;
                actor->unk_9C = 0;
                actor->stage++;
                body->fracX = body->x;
                actor->timer = 3;
            }
        }
        break;
    case 1:
        if ( --actor->timer == 0 ) {
            actor->timer = 12;
            actor->stage++;
        }
        break;
    case 2:
        actor->unk_9C += 6;
        body->x = body->fracX - actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->timer = 30;
            actor->stage++;
        }
        break;
    case 3:
        body->x = body->fracX - actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->timer = 24;
            actor->stage++;
        }
        break;
    case 4:
        actor->unk_9C -= 3;
        body->x = body->fracX - actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->stage = 0;
        }
        break;
    }
    if ( ( actor->body.flags & BODYF_IN_VIEW ) && func_8015AB54() ) {
        z = leader->body.z + leader->body.centreZ;
        x = leader->body.x + leader->body.centreX;
        dx = ABS( x - ( body->x + body->centreX ) );
        dz = ABS( z - ( body->z + body->centreZ ) );
        if ( dx <= body->width / 2 && dz <= body->depth / 2 ) {
            mainIface->requests = MAPREQ_KNOCK_BACK;
        }
    }
}
