// fld_contact.c -- the field's contact tests: a body against the party leader and the actors, the
// zoom near the places of the world map, the actor the leader touches
// Starts at file offset 0x33EE8 of WILDARMS.EXE; split from fld_script.c (formerly 33EE8.c) in lane
// 136. Its own start is a unit boundary of uncertain position; the cut behind it is a group
// boundary, see reports/units.md, section 11. The file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <abs.h>

// .sdata: this unit reaches it through $gp
s32 pushFrames = 0;
s32 viewZoomTarget = 0;

/* ===== Field: bodies against the party leader and the actors ===== */

/* Collision of a moving body with the leader and the other actors, the world map's zoom towards
   nearby places, and which actor the leader touches */

/*
================
Fld_StopAtLeader

Stops the move *dx, *dz of body (sets both to 0) when it would end inside the party leader's
extent on the same layer
================
*/
void Fld_StopAtLeader( fldBody_t *body, s32 *dx, s32 *dz )
{
    s32 x;
    s32 z;
    s32 distX;
    s32 distZ;
    s32 w;
    s32 d;
    fldBody_t *leader;

    x = body->x + body->centreX + *dx;
    z = body->z + body->centreZ + *dz;
    leader = &gameState.leader->body;
    if ( body->layer == leader->layer ) {
        distX = x - ( leader->x + leader->centreX );
        if ( distX < 0 ) {
            distX = leader->x + leader->centreX - x;
        }
        distZ = z - ( leader->z + leader->centreZ );
        if ( distZ < 0 ) {
            distZ = leader->z + leader->centreZ - z;
        }
        w = ( body->width + leader->width ) / 2;
        d = ( body->depth + leader->depth ) / 2;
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
Fld_MoveAgainstActors

Moves body by *dx, *dz against the other actors (flag 2, one of 0x30001, none of 0x40000188,
and 0x2000 too without mask, kind on in fldMap.kindScripts, the same layer). The player's body
slides along an actor it would end inside (none with actor flag 1, nor with 0x1000 while
RUNF_SCRIPT is set); any other body stops at the first one, which gets flag 0x10000000
as body does. *dx, *dz get the move left; 1 + the actor that stopped it, -1 when the player
was stopped, else 0
================
*/
s32 Fld_MoveAgainstActors( fldBody_t *body, s32 mask, s32 *dx, s32 *dz )
{
    fldActor_t *actor;
    fldBody_t *other;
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

    body->flags |= BODYF_TESTED;
    result = 0;
    stopped = 0;
    if ( !( *dx | *dz ) ) {
        return 0;
    }
    moveX = *dx;
    moveZ = *dz;
    baseX = body->x + body->centreX;
    baseZ = body->z + body->centreZ;
    n = actorCount;
    isPlayer = body == &gameState.leader->body;
    layer = body->layer;
    w = body->width;
    d = body->depth;
    kinds = fldMap.kindScripts;
    x = baseX + moveX;
    z = baseZ + moveZ;
    for ( actor = fldActors, i = 0; i < n; i++, actor++ ) {
        if ( !( moveX | moveZ ) ) {
            break;
        }
        other = &actor->body;
        if ( body == other || layer != other->layer ) {
            continue;
        }
        flags = other->flags;
        if ( !( flags & BODYF_SHOWN ) || !( flags & BODYF_DRAWN )
             || ( flags & ( mask ? BODYF_CARRIED | BODYF_FALLING | BODYF_SCRIPTED | BODYF_UNDER_AREA
                                  : BODYF_CARRIED | BODYF_FALLING | BODYF_SCRIPTED
                                        | BODYF_PASSES_LEADER | BODYF_UNDER_AREA ) )
             || !kinds[actor->def->kind] ) {
            continue;
        }
        actorFlags = actor->flags;
        if ( isPlayer ) {
            if ( ( actorFlags & ACTF_VEHICLE ) && ( runFlags & RUNF_SCRIPT ) ) {
                continue;
            }
        } else if ( ( actorFlags & ACTF_PASSABLE ) && !( actorFlags & mask ) ) {
            continue;
        }
        distX = x - ( other->x + other->centreX );
        absX = distX < 0 ? -distX : distX;
        distZ = z - ( other->z + other->centreZ );
        absZ = distZ < 0 ? -distZ : distZ;
        halfW = ( w + other->width ) / 2;
        halfD = ( d + other->depth ) / 2;
        if ( absX <= halfW && absZ <= halfD && absX < halfW && absZ < halfD ) {
            if ( isPlayer ) {
                if ( actorFlags & ACTF_PASSABLE ) {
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
                other->flags |= 0x10000000;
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
Fld_StartViewZoom

Starts the zoom on the world map (viewZoom) at 32, as the leader takes off (Fld_StepInput);
Fld_StepViewZoom lets it run out (invented name, R7)
================
*/
void Fld_StartViewZoom( void )
{
    viewZoom = 32;
}

/*
================
Fld_ClearViewZoom

Clears viewZoom; nothing calls it (invented name, R7)
================
*/
void Fld_ClearViewZoom( void )
{
    viewZoom = 0;
}

/*
================
Fld_StepViewZoom

Steps the zoom near the places of the world map (invented name, R7), while worldMode is set:
finds the nearest shown place (ACTF_PLACE) within 96 of body, not one whose definition's item is
negative while the player rides vehicle 2, and keeps in placeActor 1 + the one body stands
inside (0 for none). Unless the player rides vehicle 1, viewZoom moves by 2 towards three times
how much nearer than 96 it is (0 without one), with Fld_RedrawLayers( 60 ) on each step
================
*/
void Fld_StepViewZoom( fldBody_t *body )
{
    fldActor_t *actor;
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

    if ( worldMode == 0 ) {
        return;
    }
    best = 96;
    inside = 0;
    n = actorCount;
    near = 0;
    viewZoomTarget = 0;
    x = body->x + body->centreX;
    z = body->z + body->centreZ;
    if ( flightLevel == 0 && ( body->flags & BODYF_IN_VIEW ) ) {
        for ( i = 0, actor = fldActors; i < n; i++, actor++ ) {
            if ( !( actor->body.flags & BODYF_SHOWN ) || !( actor->flags & ACTF_PLACE ) ) {
                continue;
            }
            if ( gameState.player->vehicle != 0 && gameState.player->vehicleKind == 2
                 && actor->def->item < 0 ) {
                continue;
            }
            dx = x - ( actor->body.x + actor->body.centreX );
            dz = z - ( actor->body.z + actor->body.centreZ );
            dist = SquareRoot0( dx * dx + dz * dz );
            if ( dist < best ) {
                near++;
                if ( ABS( dx ) <= actor->body.width / 2 && ABS( dz ) <= actor->body.depth / 2 ) {
                    inside = i + 1;
                }
                best = dist;
            }
        }
        if ( inside != 0 ) {
            if ( inside != ABS( placeActor ) ) {
                placeActor = inside;
            }
        } else {
            placeActor = 0;
        }
    }
    if ( gameState.player->vehicle != 0 && gameState.player->vehicleKind == 1 ) {
        return;
    }
    if ( near != 0 ) {
        viewZoomTarget = ( 96 - best ) * 3;
        if ( viewZoom < viewZoomTarget ) {
            viewZoom += 2;
            if ( viewZoom > viewZoomTarget ) {
                viewZoom = viewZoomTarget;
            }
            Fld_RedrawLayers( 60 );
        } else if ( viewZoom > viewZoomTarget ) {
            viewZoom -= 2;
            if ( viewZoom < 0 ) {
                viewZoom = 0;
            }
            Fld_RedrawLayers( 60 );
        }
    } else {
        if ( viewZoom != 0 ) {
            viewZoom -= 2;
            if ( viewZoom < 0 ) {
                viewZoom = 0;
            }
            Fld_RedrawLayers( 60 );
        }
        placeActor = 0;
    }
}

/*
================
Fld_TouchActors

Tests the leader's record against the actors on its layer. ACTF_PASSABLE and
ACTF_ANY_SIDE actors count where they overlap the leader; the others only when the player faces
dir (a multiple of 6) and the step (dx, dz) along dir would overlap them, the nearest one
counting. The last actor hit goes to the record's touched and touchedFlags, the earlier one is let
go (held). With push set, an ACTF_PUSHABLE actor that the leader keeps walking into for 20 frames
is moved (Fld_PushActor). Returns 1 when the actor hit is not ACTF_PASSABLE
================
*/
s32 Fld_TouchActors( gameState_t *game, s32 dir, s32 dx, s32 dz, s32 push )
{
    fldPlace_t *self;
    fldActor_t *actor;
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
    self = game->leader;
    facing = game->player->dir;
    layer = self->body.layer;
    w = self->body.width;
    d = self->body.depth;
    if ( runFlags & RUNF_SCRIPT ) {
        return 0;
    }
    angle = ( dir / 3 ) << 9;
    dx += rsin( angle ) / 4096;
    dz += -rcos( angle ) / 4096;
    best = 0x7FFFFFFF;
    found = 0;
    hitFlags = 0;
    actor = &fldActors[actorCount - 1];
    i = actorCount - 1;
    x = self->body.x + self->body.centreX;
    z = self->body.z + self->body.centreZ;
    nx = x + dx;
    nz = z + dz;
    for ( ; i >= 0; i--, actor-- ) {
        flags = actor->body.flags;
        if ( layer != actor->body.layer || !( flags & BODYF_SHOWN ) || !( flags & BODYF_DRAWN )
             || ( flags & BODYF_NO_TOUCH ) ) {
            continue;
        }
        if ( actor->flags & ( ACTF_PASSABLE | ACTF_ANY_SIDE ) ) {
            distX = x - ( actor->body.x + actor->body.centreX );
            if ( distX < 0 ) {
                distX = ( actor->body.x + actor->body.centreX ) - x;
            }
            distZ = z - ( actor->body.z + actor->body.centreZ );
            if ( distZ < 0 ) {
                distZ = ( actor->body.z + actor->body.centreZ ) - z;
            }
            if ( actor->flags & ACTF_ANY_SIDE ) {
                halfW = ( w + actor->body.width ) / 2;
                halfD = ( d + actor->body.depth ) / 2;
            } else {
                halfW = actor->body.width / 2;
                halfD = actor->body.depth / 2;
            }
            hit = halfW >= distX && halfD >= distZ;
        } else {
            if ( facing != dir || facing % 6 != 0 ) {
                continue;
            }
            distX = nx - ( actor->body.x + actor->body.centreX );
            if ( distX < 0 ) {
                distX = ( actor->body.x + actor->body.centreX ) - nx;
            }
            distZ = nz - ( actor->body.z + actor->body.centreZ );
            if ( distZ < 0 ) {
                distZ = ( actor->body.z + actor->body.centreZ ) - nz;
            }
            halfW = ( w + actor->body.width ) / 2;
            halfD = ( d + actor->body.depth ) / 2;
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
                fldActors[found - 1].held = 0;
            }
            hitFlags = actor->flags;
            found = i + 1;
            if ( ( hitFlags & ACTF_PUSHABLE ) && game->player->knock.state == 0
                 && game->player->bounce == 0 ) {
                hitFlags |= ACTF_PUSHED;
                if ( push != 0 && ( ( dz != 0 && distX < halfW / 2 && halfD >= distZ )
                                    || ( dx != 0 && halfW >= distX && distZ < halfD / 2 ) ) ) {
                    if ( ++pushFrames >= 20 ) {
                        pushFrames = 20;
                        if ( !( actor->flags & ACTF_PUSHED ) ) {
                            Fld_PushActor( actor, ( hitFlags & ACTF_SLIDES ) ? -1 : 8 );
                        }
                    }
                    break;
                }
                pushFrames = 0;
            }
        } else {
            actor->held = 0;
        }
    }
    if ( found != 0 ) {
        if ( fldMap.kindScripts[fldActors[found - 1].def->kind] != 0 ) {
            self->touched = found;
        }
        self->touchedFlags = hitFlags;
        result = !( hitFlags & ACTF_PASSABLE );
    } else {
        self->touched = 0;
        self->touchedFlags = 0;
        pushFrames = 0;
    }
    return result;
}

/*
================
Fld_FindActorAt

1 + the actor standing at body's place (same layer, same x and z), or 0. Only visible actors
(flag 2, one of 0x30001, none of 0x60000188) whose kind is on in fldMap.kindScripts count
================
*/
s32 Fld_FindActorAt( fldBody_t *body )
{
    fldActor_t *actor;
    fldBody_t *other;
    s32 layer;
    s32 x;
    s32 z;
    s32 n;
    u16 *kinds;
    s32 flags;
    s32 found;
    s32 i;

    actor = fldActors;
    i = 0;
    layer = body->layer;
    x = body->x;
    z = body->z;
    n = actorCount;
    kinds = fldMap.kindScripts;
    found = 0;
    for ( ; i < n; i++, actor++ ) {
        other = &actor->body;
        flags = other->flags;
        if ( body != other && layer == other->layer && ( flags & BODYF_SHOWN )
             && ( flags & BODYF_DRAWN )
             && !( flags & BODYF_NO_TOUCH ) && kinds[actor->def->kind] && x == other->x
             && z == other->z ) {
            found = i + 1;
            break;
        }
    }
    return found;
}
