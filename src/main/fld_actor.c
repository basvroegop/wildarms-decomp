// fld_actor.c -- the actors of a map: their step and facing, setting them up, the actors of a
// placed area, what the script does with them
// Starts at file offset 0x29064 of WILDARMS.EXE, formerly the middle of 281D4.c: split in lane 135.
// The cut is a group boundary, see reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include <rand.h>
#include "main/main.h"

s32 actorCount;                     // .sbss common; fld_actorstate defines it too

/* ===== An actor's step and facing, touching another ===== */

/*
================
Fld_MoveActor

Moves actor a frame along its direction (one of 8, the direction / 3) at its speed, in 1/4096
pixels: the whole part is the step, which the ground (Fld_BlockStep) and, for a pushed one or one
with ACTF_STOPS_AT_ACTORS, the other actors (Fld_MoveAgainstActors) may cut; the fraction is kept
================
*/
void Fld_MoveActor( fldActor_t *actor )
{
    // RULE-EXCEPTION: R19, retail narrows the direction / 3 to 16 bits before the shift, at both
    // uses (fld_player's Fld_StepLift does the same; perhaps a shared macro)
    actor->body.fracX
        += rsin( (s16)( actor->body.dir / 3 ) << 9 ) * actor->body.speed >> 8;
    actor->body.fracZ
        += rcos( (s16)( actor->body.dir / 3 ) << 9 ) * actor->body.speed >> 8;
    actor->stepX = actor->body.fracX / 4096;
    actor->stepZ = -actor->body.fracZ / 4096;
    if ( !( actor->body.flags & BODYF_SCRIPTED ) && ( actor->stepX != 0 || actor->stepZ != 0 ) ) {
        Fld_BlockStep( &actor->body, &actor->stepX, &actor->stepZ,
                       ( actor->flags & ACTF_PUSHED ) ? 3 : 4 );
        if ( ( actor->flags & ( ACTF_STOPS_AT_ACTORS | ACTF_PUSHED ) )
             && !( actor->body.flags & BODYF_SCRIPTED ) ) {
            if ( actor->body.flags & BODYF_TESTED ) {
                actor->stepX = actor->stepZ = 0;
            } else {
                Fld_MoveAgainstActors( &actor->body, 0, &actor->stepX, &actor->stepZ );
            }
        }
    }
    actor->body.fracX %= 4096;
    actor->body.fracZ %= 4096;
}

/*
================
Fld_FaceActor

Picks the animation entry and flip for the actor's facing turned by the view (Fld_ViewDir), and
its pose: 0 standing, 4 walking, 8 chasing; a negative facing keeps the base entry. A change
restarts the animation (Fld_ResetAnim)
================
*/
void Fld_FaceActor( fldActor_t *actor, s32 dir )
{
    s32 n;
    s32 entry;
    s32 flip;

    if ( actor->body.facing < 0 ) {
        entry = actor->anim.baseEntry;
        flip = actor->anim.flags & 1;
    } else {
        n = Fld_ViewDir( actor->body.facing );
        if ( actor->flags & ACTF_DIRS_2 ) {
            entry = faceAnims2[dir * 2 + n / 12] + actor->anim.baseEntry;
            flip = faceFlips2[dir * 2 + n / 12];
        } else if ( actor->flags & ACTF_DIRS_8 ) {
            entry = faceAnims8[dir * 2 + n / 3] + actor->anim.baseEntry;
            flip = faceFlips8[dir * 2 + n / 3];
        } else {
            entry = faceAnims4[n / 6 + dir] + actor->anim.baseEntry;
            flip = faceFlips4[n / 6 + dir];
        }
    }
    if ( entry != actor->anim.entry || flip != ( actor->anim.flags & 1 ) ) {
        actor->anim.entry = entry;
        actor->anim.flags = ( actor->anim.flags & ~1 ) | flip;
        Fld_ResetAnim( &actor->anim );
    }
}

/*
================
Fld_FindHitActor

1 + the index of the first other actor (shown, without any of the ACTF_* flags in mask, on the
same layer) whose extent overlaps body's moved by dx, dz; 0 if none.
================
*/
s32 Fld_FindHitActor( fldBody_t *body, s32 dx, s32 dz, s32 mask )
{
    fldActor_t *actor;
    s32 i;
    s32 hit;
    s32 x;
    s32 z;
    s32 distX;
    s32 distZ;
    s32 halfW;
    s32 halfD;

    actor = fldActors;
    i = 0;
    hit = 0;
    x = body->x + body->centreX + dx;
    z = body->z + body->centreZ + dz;
    for ( ; i < actorCount; i++, actor++ ) {
        if ( body != &actor->body && ( actor->body.flags & BODYF_SHOWN ) && !( actor->flags & mask )
             && body->layer == actor->body.layer ) {
            distX = x - ( actor->body.x + actor->body.centreX );
            if ( distX < 0 ) {
                distX = ( actor->body.x + actor->body.centreX ) - x;
            }
            distZ = z - ( actor->body.z + actor->body.centreZ );
            if ( distZ < 0 ) {
                distZ = ( actor->body.z + actor->body.centreZ ) - z;
            }
            halfW = ( body->width + actor->body.width ) / 2;
            halfD = ( body->depth + actor->body.depth ) / 2;
            if ( distX < halfW && distZ < halfD ) {
                hit = i + 1;
                break;
            }
        }
    }
    return hit;
}

/*
================
Fld_FindBreakable

1 + the index of the first actor from first on that breaks (its definition's breakKind; shown, not
carried or bouncing, on the same layer) and whose extent touches body's; 0 if none. For the Bombs
(fld_effect)
================
*/
s32 Fld_FindBreakable( fldBody_t *body, s32 first )
{
    fldActor_t *actor;
    s32 i;
    s32 hit;
    s32 x;
    s32 z;
    s32 distX;
    s32 distZ;
    s32 halfW;
    s32 halfD;

    hit = 0;
    actor = &fldActors[first];
    x = body->x + body->centreX;
    z = body->z + body->centreZ;
    for ( i = first; i < actorCount; i++, actor++ ) {
        if ( body != &actor->body && ( actor->body.flags & BODYF_SHOWN ) ) {
            if ( !( actor->body.flags & BODYF_CARRIED ) && actor->def->breakKind != 0
                 && body->layer == actor->body.layer && actor->state != ACTS_BOUNCE ) {
                distX = x - ( actor->body.x + actor->body.centreX );
                if ( distX < 0 ) {
                    distX = ( actor->body.x + actor->body.centreX ) - x;
                }
                distZ = z - ( actor->body.z + actor->body.centreZ );
                if ( distZ < 0 ) {
                    distZ = ( actor->body.z + actor->body.centreZ ) - z;
                }
                halfW = ( body->width + actor->body.width ) / 2;
                halfD = ( body->depth + actor->body.depth ) / 2;
                if ( distX <= halfW && distZ <= halfD ) {
                    hit = i + 1;
                    break;
                }
            }
        }
    }
    return hit;
}

/* ===== Setting the actors up, the vehicles, finding them ===== */

/*
================
Fld_SetupActor

Sets actor up at tile x, z from its kind record and definition: its body, layer record, flags and
animation. The game flags def->showFlag and def->hideFlag decide whether it is shown; for an
ACTF_CHEST actor showFlag picks the other animation instead. On the world map it is drawn at 0xC00
(3/4). Returns actorCount + 1
================
*/
s32 Fld_SetupActor( fldActor_t *actor, s32 x, s32 z, actorKind_t *kind, actorDef_t *def )
{
    s32 i;
    s32 id;
    s32 entry;

    actor->body.flags = BODYF_SHOWN;
    actor->def = def;
    actor->body.x = x * 16 + 8 + kind->dx;
    actor->body.z = z * 16 + 16 + kind->dz;
    actor->body.y = 0;
    actor->body.dir = kind->dir;
    actor->body.layer = kind->layer;
    actor->body.centreX = kind->centreX;
    actor->body.centreZ = kind->centreZ;
    actor->body.width = kind->width;
    actor->body.depth = kind->depth;
    actor->body.speed = def->speed * 16;
    actor->held = actor->touched = 0;
    actor->body.fracX = actor->body.fracZ = 0;
    actor->script = actor->step = NULL;
    actor->fallBehind = 0;
    actor->fallScaleX = actor->fallScaleY = 0x1000;
    actor->scaleSpeedX = actor->scaleSpeedY = 0;
    actor->layer = &fldLayers[actor->body.layer / 2];
    if ( actor->body.layer / 2 != 0 ) {
        i = Fld_FindRect( actor->body.x, actor->body.z, NULL );
        if ( i != 0 ) {
            i--;
            actor->body.x -= ( Fld_GetRect( i )->partX - Fld_GetRect( i )->x0 ) * 16;
            actor->body.z -= ( Fld_GetRect( i )->partZ - Fld_GetRect( i )->z0 ) * 16;
        }
    }
    actor->state = def->state;
    actor->flags = def->flagsLo | ( def->flagsHi << 16 );
    actor->timer = rand() & 0x3F;
    actor->workA = actor->workB = 0;
    actor->stage = 0;
    actor->body.facing = kind->dir;
    if ( def->anim < 0 ) {
        id = 0;
        entry = -1;
    } else {
        id = def->anim / 100;
        entry = def->anim % 100;
    }
    Fld_InitAnim( &actor->anim, id + 400, entry, 0, ( actor->flags & ACTF_PROJECTED ) ? 2 : 0, 0 );
    actor->anim.baseEntry = entry;
    if ( entry >= 0 ) {
        if ( actor->state == ACTS_WANDER ) {
            Fld_FaceActor( actor, 4 );
        } else {
            Fld_FaceActor( actor, 0 );
            if ( actor->flags & ACTF_CHEST ) {
                if ( def->showFlag >= 0 && Game_TestFlag( def->showFlag ) ) {
                    Fld_InitAnim( &actor->anim, def->altAnim / 100 + 400, def->altAnim % 100, 0,
                                   ( actor->flags & ACTF_PROJECTED ) ? 2 : 0, 0 );
                    actor->anim.baseEntry = def->altAnim % 100;
                    Fld_FaceActor( actor, 0 );
                }
                if ( def->hideFlag >= 0 && Game_TestFlag( def->hideFlag ) ) {
                    actor->body.flags = 0;
                }
            }
        }
    }
    if ( !( actor->flags & ACTF_CHEST ) ) {
        if ( def->showFlag >= 0 && !Game_TestFlag( def->showFlag ) ) {
            actor->body.flags = 0;
        }
        if ( def->hideFlag >= 0 && Game_TestFlag( def->hideFlag ) ) {
            actor->body.flags = 0;
        }
    }
    if ( worldMode ) {
        actor->scaleX = actor->scaleY = 0xC00;
        actor->body.flags |= BODYF_SCALED;
    }
    return actorCount + 1;
}

/*
================
Fld_SetupActorKind

Fld_SetupActor with the kind's record of file 0xCD and its definition.
================
*/
s32 Fld_SetupActorKind( fldActor_t *actor, s32 x, s32 z, s32 kind )
{
    actorKind_t *kinds;

    kinds = Sys_GetResource( 0xCD );
    return Fld_SetupActor( actor, x, z, &kinds[kind], Fld_GetActorDef( kind ) );
}

/*
================
Fld_FindVehicle

1 + the index of the actor of vehicle id (the first ACTF_VEHICLE one whose definition's altAnim is
id), or 0.
================
*/
s32 Fld_FindVehicle( s32 id )
{
    fldActor_t *actor;
    s32 i;
    s32 found;

    found = 0;
    for ( i = 0, actor = fldActors; i < actorCount; i++, actor++ ) {
        if ( ( actor->flags & ACTF_VEHICLE ) && actor->def->altAnim == id ) {
            found = i + 1;
            break;
        }
    }
    return found;
}

/*
================
Fld_PlaceVehicle

Places the actor of vehicle v: the one already set up with its id (Fld_FindVehicle), or a new
one at the end of fldActors from the vehicles' kind record and definition (vehicleKinds[v + 1],
vehicleDefs[v + 1]) facing the vehicle's direction; then moves it to the vehicle's place
(gameState.vehicles[v]) and shows it
================
*/
void Fld_PlaceVehicle( s32 v )
{
    fldActor_t          *actor;
    s32                 i;

    i = Fld_FindVehicle( v );
    if ( i != 0 ) {
        i--;
        actor = Fld_GetActor( i );
    } else {
        i = actorCount;
        vehicleKinds[v + 1].dir = gameState.vehicles[v].dir;
        actor = Fld_GetActor( actorCount );
        actorCount = Fld_SetupActor( actor, 0x60, 0x27, &vehicleKinds[v + 1], &vehicleDefs[v + 1] );
    }
    actor->body.x = gameState.vehicles[v].x;
    actor->body.z = gameState.vehicles[v].z;
    actor->body.dir = actor->body.facing = gameState.vehicles[v].dir;
    fldActors[i].body.flags |= BODYF_SHOWN;
}

/*
================
Fld_HideVehicle

Hides the actor of vehicle id
================
*/
void Fld_HideVehicle( s32 id )
{
    fldActor_t *actor;
    s32 i;

    actor = fldActors;
    for ( i = 0; i < actorCount; i++, actor++ ) {
        if ( ( actor->flags & ACTF_VEHICLE ) && actor->def->altAnim == id ) {
            actor->body.flags &= ~BODYF_SHOWN;
        }
    }
}

/*
================
Fld_PlaceActors

Places the map's actors: the spawn records of file 0xCC in set 0, first the ACTF_PASSABLE ones,
then the others; with worldMode bit 0 the vehicles (Fld_PlaceVehicle); then each
character outside the party that stands on this map, as its kind of fldMap.header, with
the fldWindows windows centred on the first two of them
================
*/
void Fld_PlaceActors( void )
{
    fldActor_t          *actor;
    actorSpawn_t     *spawn;
    fldWindow_t       *win;
    s32                 set;
    s32                 i;
    s32                 n;

    set = 0;
    pushFrames = 0;
    actorCount = 0;
    spawn = Sys_GetResource( 0xCC );
    actor = fldActors;
    for ( i = 0; i < 320; i++, spawn++ ) {
        if ( spawn->set == 0xFF ) {
            break;
        }
        if ( spawn->set == set && ( Fld_GetActorDef( spawn->kind )->flagsLo & ACTF_PASSABLE ) ) {
            actorCount = Fld_SetupActorKind( actor, spawn->x, spawn->z, spawn->kind );
            actor->spawn = spawn;
            actor++;
        }
    }
    spawn = Sys_GetResource( 0xCC );
    for ( i = 0; i < 320; i++, spawn++ ) {
        if ( spawn->set == 0xFF ) {
            break;
        }
        if ( spawn->set == set && !( Fld_GetActorDef( spawn->kind )->flagsLo & ACTF_PASSABLE ) ) {
            actorCount = Fld_SetupActorKind( actor, spawn->x, spawn->z, spawn->kind );
            actor->spawn = spawn;
            actor++;
        }
    }
    if ( worldMode & 0x1 ) {
        for ( i = 0; i < 3; i++ ) {
            if ( gameState.vehicles[i].placed ) {
                Fld_PlaceVehicle( i );
            }
        }
    }
    n = 0;
    for ( i = 0; i < 3; i++ ) {
        if ( Game_FindInParty( i ) == 0 && gameState.charMaps[i] == gameState.map
             && gameState.partyRoles[i] != 1 ) {
            actor = Fld_GetActor( actorCount );
            actorCount = Fld_SetupActorKind( actor, 0, 0, fldMap.header->charKinds[i] );
            actor->body.x = gameState.places[i].body.x;
            actor->body.z = gameState.places[i].body.z;
            actor->body.dir = actor->body.facing = gameState.places[i].body.dir;
            if ( fldMap.header->windows != 0 ) {
                win = &fldWindows[n];
                win->tileX = actor->body.x / 16 - win->w / 2;
                win->tileZ = actor->body.z / 16 - win->h / 2;
                fldLayers[1].flags |= LAYERF_DRAWN;
                switch ( n ) {
                case 0:
                    n = 1;
                    fldLayers[1].flags |= LAYERF_WINDOW0;
                    actor->body.flags |= BODYF_HAS_WINDOW0;
                    break;
                case 1:
                    fldLayers[1].flags |= LAYERF_WINDOW1;
                    actor->body.flags |= BODYF_HAS_WINDOW1;
                    break;
                }
            }
        }
    }
    if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
        Fld_RedrawWindows( &fldLayers[1] );
    }
}

/*
================
Fld_GetActor
================
*/
fldActor_t *Fld_GetActor( s32 id )
{
    return &fldActors[id];
}

/*
================
Fld_FindActor

The last actor of kind with any of the BODYF_* flags in mask (any flags when mask is 0), or -1.
================
*/
s32 Fld_FindActor( s32 kind, s32 mask )
{
    s32 i;

    for ( i = actorCount - 1; i >= 0; i-- ) {
        if ( fldActors[i].def->kind == kind
             && ( mask == 0 || ( fldActors[i].body.flags & mask ) ) ) {
            break;
        }
    }
    return i;
}

/*
================
Fld_FindActorDef

The first of the map's 320 actor definitions of kind (320 if none).
================
*/
s32 Fld_FindActorDef( s32 kind )
{
    actorDef_t *def;
    s32 i;

    for ( i = 0, def = fldMap.actorDefs; i < 320; i++, def++ ) {
        if ( def->kind == kind ) {
            break;
        }
    }
    return i;
}

/* ===== The actors of a placed area ===== */

/*
================
Fld_MoveActorsToArea

Moves the shown actors on the area's tiles along to where the area is placed (BODYF_IN_AREA when
mark is set); with mark, the ACTF_AREA_HIDES ones that stood there go BODYF_UNDER_AREA. The
reverse of Fld_MoveActorsBack.
================
*/
void Fld_MoveActorsToArea( s32 area, s32 mark )
{
    mapArea_t *rec;
    fldActor_t *actor;
    s32 i;
    s32 tileLeft;
    s32 tileTop;
    s32 tileRight;
    s32 tileBottom;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;

    i = 0;
    rec = &fldMap.areas[area];
    tileLeft = rec->x0 * 16;
    tileTop = rec->z0 * 16;
    tileRight = rec->x1 * 16 + 31;
    tileBottom = rec->z1 * 16 + 31;
    left = rec->toX * 16;
    top = rec->toZ * 16;
    right = left + ( rec->x1 - rec->x0 + 2 ) * 16 - 1;
    bottom = top + ( rec->z1 - rec->z0 + 2 ) * 16 - 1;
    for ( actor = fldActors; i < actorCount; i++, actor++ ) {
        if ( actor->body.flags & BODYF_SHOWN ) {
            if ( actor->body.x >= tileLeft && actor->body.x < tileRight
                 && actor->body.z >= tileTop && actor->body.z < tileBottom ) {
                actor->body.x -= tileLeft - rec->toX * 16;
                actor->body.z -= tileTop - rec->toZ * 16;
                if ( mark ) {
                    actor->body.flags |= BODYF_IN_AREA;
                }
            } else if ( actor->body.x >= left && actor->body.x < right
                        && actor->body.z >= top && actor->body.z < bottom && mark
                        && ( actor->flags & ACTF_AREA_HIDES ) ) {
                actor->body.flags |= BODYF_UNDER_AREA;
            }
        }
    }
}

/*
================
Fld_MarkActorInArea

Marks the actor BODYF_IN_AREA when it stands where the area is placed.
================
*/
void Fld_MarkActorInArea( fldActor_t *actor, s32 area )
{
    mapArea_t *rec;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;

    rec = &fldMap.areas[area];
    left = rec->toX * 16;
    top = rec->toZ * 16;
    right = left + ( rec->x1 - rec->x0 + 2 ) * 16 - 1;
    bottom = top + ( rec->z1 - rec->z0 + 2 ) * 16 - 1;
    if ( actor->body.x >= left && actor->body.x < right
         && actor->body.z >= top && actor->body.z < bottom ) {
        actor->body.flags |= BODYF_IN_AREA;
    }
}

/*
================
Fld_MarkActorsLeaving

The area (kept in leavingArea) goes away: its actors go from BODYF_IN_AREA to BODYF_LEAVING_AREA,
and those hidden under it show again
================
*/
void Fld_MarkActorsLeaving( s32 area )
{
    fldActor_t          *actor;
    s32                 i;

    actor = fldActors;
    for ( i = 0; i < actorCount; i++, actor++ ) {
        if ( actor->body.flags & BODYF_IN_AREA ) {
            actor->body.flags = ( actor->body.flags & ~BODYF_IN_AREA ) | BODYF_LEAVING_AREA;
        }
        if ( actor->body.flags & BODYF_UNDER_AREA ) {
            actor->body.flags &= ~BODYF_UNDER_AREA;
        }
    }
    leavingArea = area;
}

/*
================
Fld_MoveActorsBack

Moves the BODYF_LEAVING_AREA actors from where the area is placed back to its own tiles, and
clears the flag.
================
*/
void Fld_MoveActorsBack( s32 area )
{
    mapArea_t    *rec;
    fldActor_t          *actor;
    s32                 x;
    s32                 z;
    s32                 i;

    rec = &fldMap.areas[area];
    x = rec->x0 * 16;
    z = rec->z0 * 16;
    actor = fldActors;
    for ( i = 0; i < actorCount; i++, actor++ ) {
        if ( actor->body.flags & BODYF_LEAVING_AREA ) {
            actor->body.x += x - rec->toX * 16;
            actor->body.z += z - rec->toZ * 16;
            actor->body.flags &= ~BODYF_LEAVING_AREA;
        }
    }
}

/* ===== The script's actors: animation, place, moves, tint, scale ===== */

/*
================
Fld_SetActorAnim

Sets the actor's animation up from entry id: resource id / 100 + 400, entry id % 100; bit 7 of
flags and its low seven bits go to Fld_InitAnim, which keeps the animation's own flags
================
*/
void Fld_SetActorAnim( fldActor_t *actor, s32 id, u32 flags )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    fldAnimFrame_t *rec;

    anim = &actor->anim;
    Fld_InitAnim( anim, id / 100 + 400, id % 100, ( flags >> 7 ) & 1, anim->flags,
                   flags & 0x7F );
    anim->baseEntry = id % 100;
    entry = &anim->entries[anim->entry];
    rec = &anim->frames[entry->first];
    anim->hold = rec->hold;
    anim->frame = 0;
}

/*
================
Fld_StartActorAnim

Turns actor id to its default direction (12, unless ACTF_DIRS_2 keeps it; the facing follows
unless it is negative) and sets its animation up from entry anim with flags (Fld_SetActorAnim)
================
*/
void Fld_StartActorAnim( s32 id, s32 anim, u32 flags )
{
    fldActor_t *actor;

    if ( id >= 0 ) {
        actor = &fldActors[id];
        if ( !( actor->flags & ACTF_DIRS_2 ) ) {
            actor->body.dir = 12;
        }
        if ( actor->body.facing >= 0 ) {
            actor->body.facing = actor->body.dir;
        }
        Fld_SetActorAnim( actor, anim, flags );
    }
}

/*
================
Fld_IsActorAnimDone

Whether the actor's animation is over: on the last frame of a one-shot entry, or stopped.
================
*/
s32 Fld_IsActorAnimDone( s32 id )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    s32 over;

    anim = &fldActors[id].anim;
    over = 0;
    entry = &anim->entries[anim->entry];
    if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count
           && anim->loops == 1 )
         || anim->hold == 0x8000 ) {
        over = 1;
    }
    return over;
}

/*
================
Fld_ShowActor

Sets an actor up again and sets the BODYF_* flags on it. id < 0 sets up a new one of kind -id
after the last (the count becomes what Fld_SetupActorKind returns); otherwise the actor keeps its
place and speed.
================
*/
void Fld_ShowActor( s32 id, s32 flags )
{
    fldActor_t *actor;
    s32 x;
    s32 z;
    s32 keep;

    if ( id < 0 ) {
        id = Fld_SetupActorKind( &fldActors[actorCount], 0, 0, Fld_FindActorDef( -id ) );
        actorCount = id;
    } else {
        actor = &fldActors[id];
        x = actor->body.x;
        z = actor->body.z;
        keep = actor->body.speed;
        if ( actor->def->kind != 0 ) {
            Fld_SetupActorKind( actor, 0, 0, actor->def->kind );
        }
        actor->body.x = x;
        actor->body.z = z;
        actor->body.speed = keep;
    }
    fldActors[id].body.flags |= flags;
}

/*
================
Fld_HideActor

Clears the BODYF_* flags of the actor; one that is no longer shown also closes the window that is
centred on it.
================
*/
void Fld_HideActor( s32 id, s32 flags )
{
    if ( id >= 0 ) {
        fldActors[id].body.flags &= ~flags;
        if ( ( flags & BODYF_SHOWN )
             && ( fldActors[id].body.flags & ( BODYF_HAS_WINDOW0 | BODYF_HAS_WINDOW1 ) ) ) {
            if ( fldActors[id].body.flags & BODYF_HAS_WINDOW0 ) {
                fldLayers[1].flags &= ~LAYERF_WINDOW0;
            }
            if ( fldActors[id].body.flags & BODYF_HAS_WINDOW1 ) {
                fldLayers[1].flags &= ~LAYERF_WINDOW1;
            }
            Fld_RedrawWindows( &fldLayers[1] );
        }
    }
}

/*
================
Fld_PlaceActor

Places an actor; -1 leaves a value as it is. dir is one of 8 (-2: none, -3: 4), layer also
picks the fldLayers record, and a bouncing actor keeps its state. A moved actor is tested
against the current area (Fld_MarkActorInArea).
================
*/
void Fld_PlaceActor( s32 id, s32 x, s32 z, s16 dir, s16 layer, s16 speed, s16 state )
{
    fldActor_t *actor;

    if ( id >= 0 ) {
        actor = &fldActors[id];
        if ( x != -1 ) {
            actor->body.x = x;
        }
        if ( z != -1 ) {
            actor->body.z = z;
        }
        actor->body.y = 0;
        if ( dir >= 0 ) {
            actor->body.dir = dir * 3;
            if ( actor->body.facing >= 0 ) {
                actor->body.facing = actor->body.dir;
            }
        }
        if ( dir == -2 ) {
            actor->body.dir = actor->body.facing = -1;
        }
        if ( dir == -3 ) {
            actor->body.dir = actor->body.facing = 12;
        }
        if ( layer != -1 ) {
            actor->body.layer = layer;
            actor->layer = &fldLayers[layer / 2];
        }
        if ( speed != -1 ) {
            actor->body.speed = speed;
        }
        if ( state != -1 && actor->state != ACTS_BOUNCE ) {
            actor->state = state;
        }
        actor->timer = 0;
        if ( Fld_GetArea() >= 0 && ( x != -1 || z != -1 ) ) {
            Fld_MarkActorInArea( actor, Fld_GetArea() );
        }
    }
}

/*
================
Fld_StartActorMoves

Starts the script's moves on the actor (Fld_ActorMoves)
================
*/
void Fld_StartActorMoves( s32 id, u8 *script )
{
    fldActor_t *actor;

    actor = &fldActors[id];
    actor->step = script;
    actor->script = script;
    actor->body.flags |= BODYF_SCRIPTED;
    actor->frames = actor->step[1];
    actor->state = ACTS_MOVES;
}

/*
================
Fld_IsActorMoving

Whether the actor (any actor when id < 0) is shown and moved by a script.
================
*/
s32 Fld_IsActorMoving( s32 id )
{
    fldActor_t *actor;
    s32 i;

    if ( id < 0 ) {
        actor = fldActors;
        for ( i = 0; i < actorCount; i++, actor++ ) {
            if ( ( actor->body.flags & ( BODYF_SHOWN | BODYF_SCRIPTED ) ) == 0x102 ) {
                break;
            }
        }
        return i < actorCount;
    }
    return ( fldActors[id].body.flags & ( BODYF_SHOWN | BODYF_SCRIPTED ) ) == 0x102;
}

/*
================
Fld_SetActorTint

Sets the body flags and colour of actor id by mode (Fld_SetTint)
================
*/
void Fld_SetActorTint( s32 id, s32 mode, s32 flag, u8 r, u8 g, u8 b )
{
    fldActor_t *actor;

    actor = &fldActors[id];
    Fld_SetTint( &actor->body, &actor->anim, mode, flag, r, g, b );
}

/*
================
Fld_IsActorTintDone

Fld_IsTintDone on actor id's body and animation
================
*/
s32 Fld_IsActorTintDone( s32 id )
{
    fldActor_t *actor;

    actor = &fldActors[id];
    return Fld_IsTintDone( &actor->body, &actor->anim );
}

/*
================
Fld_SetActorScale

Draws actor id with a scale of its own (mode -1) or not; x and y set it (-1: as it is), and it
grows by speedX and speedY a frame
================
*/
void Fld_SetActorScale( s32 id, s16 mode, s16 x, s16 y, s16 speedX, s16 speedY )
{
    fldActor_t *actor;

    actor = &fldActors[id];
    if ( mode == -1 ) {
        actor->body.flags |= BODYF_SCALED;
    } else {
        actor->body.flags &= ~BODYF_SCALED;
    }
    if ( x != -1 ) {
        actor->scaleX = x;
    }
    if ( y != -1 ) {
        actor->scaleY = y;
    }
    actor->scaleSpeedX = speedX;
    actor->scaleSpeedY = speedY;
}
