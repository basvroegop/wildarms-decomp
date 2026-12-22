// map_050_giants_cradle.c -- unit 1 of 2 of the program of map 50, Giant's Cradle; BIN\CDSTG.BIN
// entry 50. Boundaries and evidence: reports/overlays.md. The map data before it is an object of
// its own (config/cdstg050.yaml, mapdata): this unit's .rodata holds only its jump tables.
// Text at offset 0xB988 of the program, formerly B988.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg050/map_050_giants_cradle.h"

/*
================
Map_FindActor

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 Map_FindActor( s32 kind )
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
Map_ProjectActors

For a script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 |
variable 2, and lets the GTE project them (animation flag 2)
================
*/
void Map_ProjectActors( void )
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
        id = Map_FindActor( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags |= 2;
    }
}

/*
================
Map_FlattenActors

For a script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 |
variable 2, and draws them flat again (animation flag 2 off; see Map_ProjectActors)
================
*/
void Map_FlattenActors( void )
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
        id = Map_FindActor( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags &= ~2;
    }
}

/*
================
Map_IsLeaderStanding

1 while the party leader is on the screen and neither falls nor drops, else 0
================
*/
s32 Map_IsLeaderStanding( void )
{
    gameState_t *game;
    s32 result;

    game = mainIface->gameState;
    result = 0;
    if ( ( game->leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) ) == BODYF_IN_VIEW ) {
        result = game->player->drop == 0;
    }
    return result;
}

/*
================
Map_ActorFloorTrap

Behaviour of an actor: state 0 waits for the party leader (Map_IsLeaderStanding) inside its
extent, then stops the encounters (MAPREQ_NO_ENCOUNTERS) and waits 30 frames (state 1, no
encounters while the leader stays inside); then altAnim for 300 frames (state 2): a
leader inside stops the encounters, is knocked back (MAPREQ_KNOCK_BACK) while
Map_IsLeaderStanding, and restarts the 300, the time running out plays entry 26 of resource 402
(state 3); once that has played to the end, or the actor is turned off in state 2, back to state 0
with the animation of its definition. argv is the actor (main's Fld_UpdateActors runs the program
with it); retail keeps both the argument and the typed local in registers (a copy at the start),
which the cast to a local gives
================
*/
void Map_ActorFloorTrap( s32 n, char **argv )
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
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !Map_IsLeaderStanding() ) {
            return;
        }
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
        if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
            actor->timer = 30;
            actor->workA = 0;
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
                if ( Map_IsLeaderStanding() ) {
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
Map_ActorLungeDown

Behaviour of an actor: state 0 waits for the party leader (Map_IsLeaderStanding) within its half
width across and 0..120 in front of it, then requests the map's sound 2 and moves it 12 frames 6 a
frame (state 1), stays 30 frames (state 2), and moves it back 24 frames 3 a frame (state 3); in
every state it knocks the leader back (MAPREQ_KNOCK_BACK) while the leader is inside its extent
================
*/
void Map_ActorLungeDown( s32 n, fldActor_t *actor )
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
        if ( ( actor->body.flags & BODYF_IN_VIEW ) && Map_IsLeaderStanding() ) {
            x = leader->body.x + leader->body.centreX;
            dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
            z = leader->body.z + leader->body.centreZ;
            dz = z - ( actor->body.z + actor->body.centreZ );
            if ( dx <= actor->body.width / 2 && dz >= 0 && dz <= 120 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x2;
                actor->timer = 12;
                actor->workA = 0;
                actor->stage++;
                actor->body.fracZ = actor->body.z;
            }
        }
        break;
    case 1:
        actor->workA += 6;
        actor->body.z = actor->body.fracZ + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->timer = 30;
            actor->stage++;
        }
        break;
    case 2:
        actor->body.z = actor->body.fracZ + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->timer = 24;
            actor->stage++;
        }
        break;
    case 3:
        actor->workA -= 3;
        actor->body.z = actor->body.fracZ + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->stage = 0;
        }
        break;
    }
    if ( ( actor->body.flags & BODYF_IN_VIEW ) && Map_IsLeaderStanding() ) {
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
Map_ActorLungeRight

Behaviour of an actor: state 0 waits for the party leader (Map_IsLeaderStanding) level with it
(within its half depth), then requests the map's sound 1 and waits 3 frames (state 1) and 12 more
(state 2 on), moves it to +x 12 frames 6 a frame (state 2), stays 30 frames (state 3) and moves it
back 24 frames 3 a frame (state 4); in every state it knocks the leader back (MAPREQ_KNOCK_BACK)
while the leader is inside its extent
================
*/
void Map_ActorLungeRight( s32 n, fldActor_t *actor )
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
        if ( ( actor->body.flags & BODYF_IN_VIEW ) && Map_IsLeaderStanding() ) {
            z = leader->body.z + leader->body.centreZ;
            dz = ABS( z - ( body->z + body->centreZ ) );
            if ( dz <= body->depth / 2 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x1;
                actor->workA = 0;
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
        actor->workA += 6;
        body->x = body->fracX + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->timer = 30;
            actor->stage++;
        }
        break;
    case 3:
        body->x = body->fracX + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->timer = 24;
            actor->stage++;
        }
        break;
    case 4:
        actor->workA -= 3;
        body->x = body->fracX + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->stage = 0;
        }
        break;
    }
    if ( ( actor->body.flags & BODYF_IN_VIEW ) && Map_IsLeaderStanding() ) {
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
Map_ActorLungeLeft

Map_ActorLungeRight the other way: the actor moves to -x first
================
*/
void Map_ActorLungeLeft( s32 n, fldActor_t *actor )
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
        if ( ( actor->body.flags & BODYF_IN_VIEW ) && Map_IsLeaderStanding() ) {
            z = leader->body.z + leader->body.centreZ;
            dz = ABS( z - ( body->z + body->centreZ ) );
            if ( dz <= body->depth / 2 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x1;
                actor->workA = 0;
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
        actor->workA += 6;
        body->x = body->fracX - actor->workA;
        if ( --actor->timer == 0 ) {
            actor->timer = 30;
            actor->stage++;
        }
        break;
    case 3:
        body->x = body->fracX - actor->workA;
        if ( --actor->timer == 0 ) {
            actor->timer = 24;
            actor->stage++;
        }
        break;
    case 4:
        actor->workA -= 3;
        body->x = body->fracX - actor->workA;
        if ( --actor->timer == 0 ) {
            actor->stage = 0;
        }
        break;
    }
    if ( ( actor->body.flags & BODYF_IN_VIEW ) && Map_IsLeaderStanding() ) {
        z = leader->body.z + leader->body.centreZ;
        x = leader->body.x + leader->body.centreX;
        dx = ABS( x - ( body->x + body->centreX ) );
        dz = ABS( z - ( body->z + body->centreZ ) );
        if ( dx <= body->width / 2 && dz <= body->depth / 2 ) {
            mainIface->requests = MAPREQ_KNOCK_BACK;
        }
    }
}
