// fld_actorstate.c -- the states of a map's actors (their bounces, falls and moves), updating and
// drawing them
// Starts at file offset 0x2AD44 of WILDARMS.EXE; split from fld_actor.c (formerly 281D4.c) in lane
// 135. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include <libapi.h>
#include <rand.h>
#include <abs.h>
#include "main/main.h"

s32 actorCount;                     // .sbss common; fld_actor defines it too

/* ===== Starting a bounce or a fall ===== */

/*
================
Fld_StartActorBounce

Makes actor bounce from (x, z, y) on layer: itself (thrown: in a random direction, fallScaleX, at
a random speed, fallScaleY), or as the icon of the item in it (resource 900), which stays where it
lands. Then sets up actorShadow from resource 602
================
*/
void Fld_StartActorBounce( fldActor_t *actor, s32 x, s32 z, s32 y, s32 layer, s32 thrown )
{
    s32 r;

    r = rand();
    actor->state = ACTS_BOUNCE;
    actor->body.flags |= BODYF_SHOWN | BODYF_PASSES_LEADER;
    if ( thrown ) {
        actor->body.z = z;
        actor->flags |= ACTF_HANPAN | ACTF_LOOSE;
        actor->fallScaleX = ( rand() & 7 ) * 3;
        actor->fallScaleY = ( rand() & 0x3F ) + 0x3F;
        actor->body.fracZ = 0;
        actor->body.fracX = 0;
        actor->scaleY = 0;
        actor->scaleX = 0;
    } else {
        actor->flags = ACTF_PASSABLE | ACTF_ON_TOUCH | ACTF_HANPAN | ACTF_LOOSE;
        Fld_InitAnim( &actor->anim, 900, actor->def->item, 0, 0, 0 );
        actor->body.z = z - 6;
        actor->body.centreZ = -2;
        actor->body.width = 16;
        actor->body.depth = 16;
        actor->body.centreX = 0;
        actor->body.dir = -1;
    }
    actor->workA = ( ( ( r >> 12 ) & 3 ) + 8 ) * 8;
    actor->workB = actor->workA - 0xC0;
    actor->body.x = x;
    actor->body.y = y;
    actor->body.layer = layer;
    actor->stage = 0;
    Fld_InitAnim( &actorShadow, 602, 19, 0, 2, 0 );
}

/*
================
Fld_StartActorFall

Makes actor fall down a hole, with sound 7 (Fld_ActorFall)
================
*/
void Fld_StartActorFall( fldActor_t *actor )
{
    actor->state = ACTS_FALL;
    actor->fallScaleX = 0x1000;
    actor->fallScaleY = 0x1000;
    actor->timer = 60;
    actor->fallBehind = 0;
    actor->anim.b = 0x80;
    actor->anim.g = 0x80;
    actor->anim.r = 0x80;
    actor->body.flags |= BODYF_FADE_OUT_BLEND | BODYF_FALLING;
    Snd_Play( 7 );
}

/* ===== The actor states ===== */

/*
================
Fld_ActorStand

State ACTS_STAND: turns the actor (Fld_FaceActor) to its direction; a held one without
ACTF_NO_TURN faces the party leader instead (away from gameState.player->dir, one of 24).
================
*/
void Fld_ActorStand( fldActor_t *actor )
{
    if ( actor->held != 0 && !( actor->flags & ACTF_NO_TURN ) ) {
        if ( actor->body.dir >= 0 && actor->anim.entry >= 0 && !( actor->flags & ACTF_PASSABLE ) ) {
            if ( actor->body.facing >= 0 ) {
                actor->body.facing = ( gameState.player->dir + 12 ) % 24;
            }
            Fld_FaceActor( actor, 0 );
        }
    } else if ( actor->body.dir >= 0 && actor->anim.entry >= 0
                && !( actor->flags & ACTF_PASSABLE ) ) {
        if ( !( actor->flags & ACTF_NO_TURN ) && actor->body.facing >= 0 ) {
            actor->body.facing = actor->body.dir;
        }
        Fld_FaceActor( actor, 0 );
    }
}

/*
================
Fld_ActorWander

State ACTS_WANDER: while the actor is held it stops and turns to face the party leader; while it
is drawn it picks a new random direction (one of 0, 6, 12, 18) or a pause when its timer runs
out, steps (Fld_MoveActor) and stops when the step would leave the screen and both
fldWindows windows
================
*/
void Fld_ActorWander( fldActor_t *actor )
{
    s32 r;
    s16 dir;
    fldPlace_t place;   // a place record like the party's (only x and z are set)
    s32 y;
    s32 sx;
    s32 sy;
    s32 scale;
    s32 xscale;
    s32 in;

    if ( actor->held != 0 ) {
        actor->stepX = 0;
        actor->stepZ = 0;
        if ( !( actor->flags & ACTF_NO_TURN ) && actor->body.dir >= 0
             && !( actor->flags & ACTF_PASSABLE ) ) {
            dir = ( gameState.player->dir + 12 ) % 24;
            actor->body.dir = dir;
            if ( actor->body.facing >= 0 ) {
                actor->body.facing = dir;
            }
            actor->timer = 0;
            Fld_FaceActor( actor, 0 );
        }
        return;
    }
    if ( !( actor->body.flags & BODYF_DRAWN ) ) {
        goto stop;
    }
    if ( actor->timer != 0 ) {
        actor->timer--;
    } else {
        r = rand();
        actor->timer = r & 0x3F;
        actor->body.fracX = 0;
        actor->body.fracZ = 0;
        if ( ( ( r >> 6 ) & 3 ) == 0 ) {
            actor->state = -ABS( actor->state );
            Fld_FaceActor( actor, 0 );
        } else if ( actor->body.dir >= 0 ) {
            dir = ( ( r >> 8 ) & 3 ) * 6;
            actor->body.dir = dir;
            actor->state = ABS( actor->state );
            if ( actor->body.facing >= 0 ) {
                actor->body.facing = dir;
            }
            Fld_FaceActor( actor, 4 );
        }
    }
    if ( actor->state < 0 ) {
        goto stop;
    }
    Fld_MoveActor( actor );
    place.body.x = actor->body.x + actor->stepX;
    place.body.z = actor->body.z + actor->stepZ;
    if ( actor->anim.flags & 0x2 ) {
        if ( worldMode ) {
            sx = ( ( ( place.body.x - actor->layer->scrollX ) & FLD_WORLD_MASK )
                - viewW / 2 ) * scaleX;
        } else {
            sx = ( place.body.x - actor->layer->scrollX - viewW / 2 ) * scaleX;
        }
    } else {
        // times the scale and back again, as retail does (mult, then div by the same value)
        xscale = scaleX;
        if ( worldMode ) {
            sx = ( ( ( place.body.x - actor->layer->scrollX ) & FLD_WORLD_MASK )
                - viewW / 2 ) * xscale / xscale;
        } else {
            sx = ( place.body.x - actor->layer->scrollX - viewW / 2 ) * xscale / xscale;
        }
    }
    scale = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            y = ( ( place.body.z - actor->layer->scrollY ) & FLD_WORLD_MASK )
                * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - y ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( place.body.z - actor->layer->scrollY ) & FLD_WORLD_MASK )
                - viewH / 2 ) * scale;
        }
    } else {
        sy = ( place.body.z - actor->layer->scrollY - viewH / 2 ) * scale;
    }
    if ( cullLeft < sx && sx < cullRight && cullTop < sy && sy < cullBottom ) {
        return;
    }
    if ( windowsOn != 0 && ( fldLayers[1].flags & LAYERF_WINDOWS ) ) {
        in = 0;
        if ( fldLayers[1].flags & LAYERF_WINDOW0 ) {
            sx = place.body.x - fldWindows[0].tileX * 16 + fldWindows[0].x
                - viewW / 2;
            sy = place.body.z - fldWindows[0].tileZ * 16 - 8 + fldWindows[0].y
                - viewH / 2;
            if ( cullWin0Left < sx && sx < cullWin0Right
                 && cullWin0Top < sy && sy < cullWin0Bottom ) {
                in = 1;
            }
        }
        if ( fldLayers[1].flags & LAYERF_WINDOW1 ) {
            sx = place.body.x - fldWindows[1].tileX * 16 + fldWindows[1].x
                - viewW / 2;
            sy = place.body.z - fldWindows[1].tileZ * 16 - 8 + fldWindows[1].y
                - viewH / 2;
            if ( cullWin1Left < sx && sx < cullWin1Right
                 && cullWin1Top < sy && sy < cullWin1Bottom ) {
                in = 1;
            }
        }
        if ( in ) {
            return;
        }
    }
stop:
    actor->stepX = 0;
    actor->stepZ = 0;
}

/*
================
Fld_Direction8

One of 8 directions (0..7) for the vector dx, dz.
================
*/
s32 Fld_Direction8( s32 dx, s32 dz )
{
    s32 angle;
    s32 dir;

    angle = ratan2( dx, dz ) + 0x900;
    dir = 4;
    if ( angle >= 0x200 ) {
        dir = 3;
        if ( angle >= 0x400 ) {
            dir = 2;
            if ( angle >= 0x600 ) {
                dir = 1;
                if ( angle >= 0x800 ) {
                    dir = 0;
                    if ( angle >= 0xA00 ) {
                        if ( angle < 0xC00 ) {
                            dir = 7;
                        } else {
                            dir = 5;
                            if ( angle < 0xE00 ) {
                                dir = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return dir;
}

/*
================
Fld_ActorMoves

State ACTS_MOVES, while BODYF_SCRIPTED is set: with BODYF_TO_TARGET the actor turns towards
moveTarget (as fld_player's Fld_FaceTarget turns the leader) every 30 frames; otherwise it runs its
moves: two-byte steps (direction, kind; frames), the kind-15 steps three bytes longer with an
animation (flip, id, entry). 0xFE goes back to the script's start, 0xFF ends it.
================
*/
void Fld_ActorMoves( fldActor_t *actor )
{
    fldBody_t       *body;
    fldAnimEntry_t *entry;
    fldAnimFrame_t *rec;
    s32             dir;
    s32             turn;
    s32             done;
    s32             kind;
    s32             flip;
    s32             id;
    s32             base;

    if ( !( actor->body.flags & BODYF_SCRIPTED ) ) {
        return;
    }
    if ( actor->body.flags & BODYF_TO_TARGET ) {
        body = &actor->body;
        if ( moveTarget.toX == 0 || moveTarget.toZ == 0 ) {
            moveTarget.turnTime = 0;
        }
        if ( moveTarget.turnTime != 0 ) {
            dir = moveTarget.dir;
        } else if ( moveTarget.toX == 0 && moveTarget.toZ == 0 ) {
            body->flags &= ~( BODYF_SCRIPTED | BODYF_TO_TARGET );
            actor->state = ACTS_STAND;
        } else {
            dir = Fld_Direction8( body->x - moveTarget.x,
                                 body->z - moveTarget.z ) * 3;
            moveTarget.turnTime = 30;
            moveTarget.dir = dir;
        }
        if ( actor->body.flags & BODYF_TO_TARGET ) {
            body->dir = dir;
            if ( body->facing >= 0 ) {
                body->facing = dir;
            }
            Fld_FaceActor( actor, 0 );
            Fld_MoveActor( actor );
        }
        return;
    }
    do {
        // RULE-EXCEPTION: R30, the step's first byte goes into dir: retail takes its kind with sra
        // and andi 0xF (cc1 drops both for a byte in a local of its own, which it knows is
        // zero-extended); it keeps them only for a variable that may be unset on entry, as dir is
        // on the 0x1100 path above
        dir = actor->step[0];
        turn = 0;
        if ( !( dir & 0x8 ) ) {
            actor->body.dir = ( dir & 0xF ) * 3;
            turn = 1;
        }
        kind = dir >> 4 & 0xF;
        if ( kind != 8 ) {
            if ( kind == 15 ) {
                if ( actor->body.facing >= 0 ) {
                    actor->body.facing = 12;
                }
                flip = actor->step[2];
                base = actor->step[4];
                id = actor->step[3];
                if ( base != actor->anim.entry || base != actor->anim.baseEntry
                     || flip != ( actor->anim.flags & 1 ) || id + 400 != actor->anim.resId ) {
                    Fld_InitAnim( &actor->anim, id + 400, base, flip, actor->anim.flags,
                                   actor->anim.loops );
                    actor->anim.baseEntry = base;
                    entry = &actor->anim.entries[actor->anim.entry];
                    rec = &actor->anim.frames[entry->first];
                    actor->anim.hold = rec->hold;
                    actor->anim.frame = 0;
                }
            } else {
                actor->body.facing = kind * 3;
                Fld_FaceActor( actor, turn << 2 );
            }
        }
        done = actor->frames;           // a step whose frames ran out ends the frame's steps
        if ( done != 0 ) {
            if ( turn ) {
                Fld_MoveActor( actor );
            }
            actor->frames--;
        }
        if ( actor->frames != 0 ) {
            return;
        }
        if ( actor->step[0] >> 4 == 15 ) {
            actor->step += 5;
        } else {
            actor->step += 2;
        }
        if ( actor->step[0] == 0xFE ) {
            done = 1;
            actor->step = actor->script;
        }
        if ( actor->step[0] == 0xFF ) {
            done = 1;
            actor->state = ACTS_STAND;
            actor->body.fracX = 0;
            actor->body.fracZ = 0;
            actor->body.flags &= ~BODYF_SCRIPTED;
        } else {
            actor->frames = actor->step[1];
        }
    } while ( !done );
}

/*
================
Fld_ActorChase

State ACTS_CHASE: after a random wait (0..31 frames) the actor heads for the party leader, or one
time in four in a random direction; not while it is held
================
*/
void Fld_ActorChase( fldActor_t *actor )
{
    s32 r;

    if ( actor->held == 0 ) {
        if ( actor->timer != 0 ) {
            actor->timer--;
        } else {
            r = rand();
            actor->timer = r & 0x1F;
            actor->body.fracX = 0;
            actor->body.fracZ = 0;
            if ( !( r & 0x300 ) ) {
                actor->body.dir = ( r >> 5 & 7 ) * 3;
            } else {
                actor->body.dir = Fld_Direction8(
                    actor->body.x - gameState.leader->body.x,
                    actor->body.z - gameState.leader->body.z ) * 3;
            }
            actor->body.facing = actor->body.dir;
            Fld_FaceActor( actor, 8 );
        }
        if ( actor->body.flags & BODYF_SHOWN ) {
            Fld_MoveActor( actor );
        }
    }
}

/*
================
Fld_ActorBounce

State ACTS_BOUNCE (Fld_StartActorBounce). A thrown actor moves by the speed in fallScaleY (spent
one per frame) along the direction in fallScaleX, the steps adding up in scaleX, scaleY (1/4096
pixels) and checked by Fld_BlockStep. Then the bounce: stage 0 climbs, 1 falls back to the ground
and halves the speed workB on landing, 2 once it is spent: a thrown actor then takes its
definition's state and animation, and with ACTF_LAND_SCRIPT calls Fld_StartActorScript (0x1E2) with
script variable 14 set to the kind of the actor it lands on, or 0
================
*/
void Fld_ActorBounce( fldActor_t *actor )
{
    s32 dx;
    s32 dz;
    s16 hit;

    if ( !( actor->flags & ACTF_PASSABLE ) ) {
        actor->body.fracX += actor->fallScaleY;
        actor->body.fracZ = actor->body.fracX >> 7;
        actor->body.fracX &= 0x7F;
        if ( actor->fallScaleY != 0 ) {
            actor->fallScaleY--;
        }
        actor->scaleX += rsin( actor->fallScaleX * 170 ) * actor->body.fracZ;
        actor->scaleY += rcos( actor->fallScaleX * 170 ) * actor->body.fracZ;
        dx = actor->scaleX / 4096;
        dz = -( actor->scaleY / 4096 );
        Fld_BlockStep( &actor->body, &dx, &dz, 3 );
        actor->body.x += dx;
        actor->body.z += dz;
        actor->scaleX %= 4096;
        // BUG: scaleY keeps only bit 12 instead of its remainder (% 4096, as scaleX); retail andi
        actor->scaleY &= 0x1000;
    }
    switch ( actor->stage ) {
    case 0:
        actor->workA -= 4;
        actor->body.y -= actor->workA;
        if ( actor->workA <= 0 ) {
            actor->stage++;
        }
        break;
    case 1:
        actor->workA += 4;
        actor->body.y += actor->workA;
        if ( actor->body.y >= 0 ) {
            actor->body.y = 0;
            actor->workA = actor->workB = actor->workB / 2;
            if ( actor->workA == 0 ) {
                actor->stage = 2;
                if ( !( actor->flags & ACTF_PASSABLE ) ) {
                    actor->flags &= ~ACTF_LOOSE;
                    actor->state = actor->def->state;
                    actor->timer = 0;
                    Fld_SetActorAnim( actor, actor->def->anim, 0 );
                    if ( ( actor->flags & ACTF_LAND_SCRIPT ) && actor->def->kind != 0
                         && fldMap.script == NULL ) {
                        hit = Fld_FindHitActor( &actor->body, 0, 0, 0 );
                        if ( hit != 0 ) {
                            scriptBlock.vars[14].n = Fld_GetActor( hit - 1 )->def->kind;
                        } else {
                            scriptBlock.vars[14].n = 0;
                        }
                        Fld_StartActorScript( actor->def->kind, 0x1E2, actor );
                    }
                }
            }
        }
        break;
    case 2:             // landed
        break;
    }
}

/*
================
Fld_ActorFall

State ACTS_FALL (Fld_StartActorFall): shrinks the actor and moves it on in z for a frame; over
ground kind 3 (Fld_GetActorTileWord) fallBehind is set, and it is hidden when its timer runs out
================
*/
void Fld_ActorFall( fldActor_t *actor )
{
    actor->fallScaleX -= 0x40;
    actor->fallScaleY -= 0x40;
    actor->body.z++;
    if ( ( Fld_GetActorTileWord( actor ) & 0x3F0 ) == 0x30 ) {
        actor->fallBehind = 1;
    }
    if ( --actor->timer == 0 ) {
        actor->body.flags &= ~BODYF_SHOWN;
    }
}

/*
================
Fld_ActorCarried

State ACTS_CARRIED, of an actor the leader carries or one leaving with an area: nothing;
fld_player's Fld_StepLift places it
================
*/
void Fld_ActorCarried( void )
{
}

/*
================
Fld_PushActor

The leader pushes actor for time frames in its direction, or (time < 0) until something stops it
(Fld_ActorPushed); not while the leader lifts something
================
*/
void Fld_PushActor( fldActor_t *actor, s32 time )
{
    if ( gameState.player->lift.actor == 0 ) {
        actor->flags |= ACTF_PUSHED;
        if ( time < 0 ) {
            actor->flags |= ACTF_SLIDING;
        }
        actor->timer = time;
        actor->body.dir = gameState.player->dir;
    }
}

/*
================
Fld_ActorPushed

State ACTS_PUSHED (Fld_PushActor), while the timer is not 0: a positive one counts down at speed
0x100, a negative one slides at 0x400 (0x200 with ACTF_SLIDING) until it is stopped; steps through
Fld_MoveActor (sound 0x36 at count 7). At the end of the push, or each frame of a slide, it tests
the tiles at its four corners: over ground of kind 2 or 3 at all four it falls (Fld_StartActorFall)
with its other animation; else the actor it is pushed onto (Fld_FindActorAt) gets
Fld_StartActorScript 0x1E5 (script variable 15 this actor's kind), and 0x1E6 once it is off it. A
finished actor takes its definition's state and speed again
================
*/
void Fld_ActorPushed( fldActor_t *actor )
{
    s32 tile[4];
    s32 x;
    s32 z;
    s32 flat;
    s32 hit;

    if ( actor->timer == 0 ) {
        return;
    }
    if ( actor->timer > 0 ) {
        actor->timer--;
    }
    actor->body.speed = ( actor->timer >= 0 ) ? 0x100
                                                  : ( actor->flags & ACTF_SLIDING ) ? 0x200 : 0x400;
    Fld_MoveActor( actor );
    if ( ( actor->stepX | actor->stepZ ) == 0 ) {
        actor->flags &= ~ACTF_PUSHED;
    } else {
        if ( actor->timer <= 0 ) {
            actor->body.x += actor->stepX;
            actor->body.z += actor->stepZ;
            actor->stepZ = 0;
            actor->stepX = 0;
            if ( actor->timer == 0 ) {
                actor->flags &= ~ACTF_PUSHED;
            }
        }
        if ( actor->body.speed == 0x100 && actor->timer == 7 ) {
            Snd_PlayPanned( 0x36, actor->anim.pos.vx );
        }
    }
    if ( !( actor->flags & ACTF_PUSHED ) || actor->timer < 0 ) {
        x = actor->body.x;
        z = actor->body.z;
        actor->body.x = x - 1;
        actor->body.z = z - 1;
        tile[0] = Fld_GetActorTileWord( actor ) & 0x3F0;
        actor->body.x = x + 1;
        actor->body.z = z - 1;
        tile[1] = Fld_GetActorTileWord( actor ) & 0x3F0;
        actor->body.x = x - 1;
        actor->body.z = z + 1;
        tile[2] = Fld_GetActorTileWord( actor ) & 0x3F0;
        actor->body.x = x + 1;
        actor->body.z = z + 1;
        tile[3] = Fld_GetActorTileWord( actor ) & 0x3F0;
        actor->body.x = x;
        actor->body.z = z;
        flat = 0;
        if ( ( tile[0] == 0x20 || tile[0] == 0x30 ) && ( tile[1] == 0x20 || tile[1] == 0x30 )
             && ( tile[2] == 0x20 || tile[2] == 0x30 ) && ( tile[3] == 0x20 || tile[3] == 0x30 ) ) {
            flat = 1;
        }
        if ( ( actor->flags & ( ACTF_SLIDING | ACTF_PUSHED ) ) != ACTF_PUSHED && flat ) {
            Fld_StartActorFall( actor );
            Fld_SetActorAnim( actor, actor->def->altAnim, 0 );
        } else if ( gameState.player->act.state == 0
                    || gameState.player->act.kind != TOOL_WATCH ) {
            hit = Fld_FindActorAt( &actor->body );
            if ( hit != 0 ) {
                pushFrames = 0;
                scriptBlock.vars[15].n = actor->def->kind;
                Fld_StartActorScript( fldActors[hit - 1].def->kind, 0x1E5, &fldActors[hit - 1] );
                actor->touched = hit;
                if ( actor->timer < 0 ) {
                    actor->flags &= ~ACTF_PUSHED;
                }
            } else {
                if ( actor->touched != 0 ) {
                    scriptBlock.vars[15].n = actor->def->kind;
                    Fld_StartActorScript( fldActors[actor->touched - 1].def->kind, 0x1E6,
                                   &fldActors[actor->touched - 1] );
                }
                actor->touched = 0;
            }
        }
    }
    if ( !( actor->flags & ACTF_PUSHED ) ) {
        actor->state = actor->def->state;
        actor->body.speed = actor->def->speed * 16;
        actor->timer = 0;
    }
}

/*
================
Fld_ResetActors

Sets up again (Fld_SetupActorKind) every ACTF_RESETS actor, where it started.
================
*/
void Fld_ResetActors( void )
{
    fldActor_t *actor;
    s32 i;

    for ( actor = fldActors, i = 0; i < actorCount; i++, actor++ ) {
        if ( actor->flags & ACTF_RESETS ) {
            Fld_SetupActorKind( actor, actor->spawn->x, actor->spawn->z,
                                actor->spawn->kind );
        }
    }
}

/* ===== The actors each frame ===== */

/*
================
Fld_UpdateActors

Updates every actor for one frame: clears BODYF_PASSES_LEADER of the ones apart from the leader,
runs the handler of its state (actorStateFns; states from ACTS_PROGRAM on run the map's exec with
argc 64 - state), moves it by its step (stopping it at moveTarget), places it on the screen (its
animation's pos) and sets BODYF_IN_VIEW / animation flag 0x2000 while it is in view,
BODYF_IN_WINDOW0 / 0x4000 and BODYF_IN_WINDOW1 / 0x8000 while it is in a window of fldWindows
================
*/
void Fld_UpdateActors( void )
{
    s32 win1;           // the leader's layer record has window 1 / 2 of fldWindows on
    s32 win2;
    s32 left;           // the view bounds (Fld_SetCullBounds), cached
    s32 right;
    s32 top;
    s32 bottom;
    s32 left1;          // the bounds of window 1 and 2
    s32 right1;
    s32 top1;
    s32 bottom1;
    s32 left2;
    s32 right2;
    s32 top2;
    s32 bottom2;
    s32 dx0;            // the distance to moveTarget before the move
    s32 dz0;
    s32 lx;             // the leader's extent: centre and size
    s32 lz;
    s32 lw;
    s32 ld;
    s16 sy;
    fldActor_t *actor;
    fldLayer_t *layer;
    fldAnim_t *anim;
    s32 flags;
    s8 state;
    s32 n;
    s32 i;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s32 in;
    s32 scale;
    s32 row;
    s32 halfW;
    fldWindow_t *area1;
    fldWindow_t *area2;
    SVECTOR *pos;
    s32 halfD;

    area1 = &fldWindows[0];
    area2 = &fldWindows[1];
    lx = gameState.leader->body.x + gameState.leader->body.centreX;
    lz = gameState.leader->body.z + gameState.leader->body.centreZ;
    lw = gameState.leader->body.width;
    ld = gameState.leader->body.depth;
    if ( windowsOn != 0 ) {
        win1 = fldLayers[1].flags & LAYERF_WINDOW0;
        win2 = fldLayers[1].flags & LAYERF_WINDOW1;
    } else {
        win2 = 0;
        win1 = 0;
    }
    left = cullLeft;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            top = cullTop - 16;
        } else {
            top = cullTop - 32;
        }
    } else {
        top = cullTop;
    }
    bottom = cullBottom;
    right = cullRight;
    if ( worldMode ) {
        bottom += 16;
    }
    n = actorCount;
    left1 = cullWin0Left;
    top1 = cullWin0Top;
    right1 = cullWin0Right;
    bottom1 = cullWin0Bottom;
    left2 = cullWin1Left;
    top2 = cullWin1Top;
    right2 = cullWin1Right;
    bottom2 = cullWin1Bottom;
    for ( i = 0, actor = fldActors; i < n; i++, actor++ ) {
        actor->body.flags &= ~BODYF_TESTED;
    }
    for ( i = 0, actor = fldActors; i < n; i++, actor++ ) {
        flags = actor->body.flags;
        if ( !( flags & BODYF_SHOWN ) ) {
            continue;
        }
        if ( flags & BODYF_UNDER_AREA ) {
            continue;
        }
        dx = ABS( lx - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( lz - ( actor->body.z + actor->body.centreZ ) );
        halfW = ( lw + actor->body.width ) / 2;
        halfD = ( ld + actor->body.depth ) / 2;
        if ( !( actor->flags & ACTF_LOOSE ) && ( halfW < dx || halfD < dz ) ) {
            actor->body.flags = flags & ~BODYF_PASSES_LEADER;
        }
        layer = actor->layer;
        anim = &actor->anim;
        actor->stepZ = 0;
        actor->stepX = 0;
        if ( anim->flags & 0x2000 ) {
            if ( ( layer->tiles[Fld_GetActorTile( actor )].upper & 0x6000 ) == 0x6000 ) {
                anim->flags |= 0x800;
            } else {
                anim->flags &= ~0x800;
            }
        }
        state = ABS( actor->state );
        if ( flags & ( BODYF_CARRIED | BODYF_LEAVING_AREA ) ) {
            state = ACTS_CARRIED;
        } else if ( actor->flags & ACTF_PUSHED ) {
            state = ACTS_PUSHED;
        }
        if ( state >= ACTS_PROGRAM ) {
            // the map program gets the actor as its argv
            Exec( fldMap.exec, ACTS_PROGRAM - state, (char **)actor );
            if ( mapIface.requests != 0 ) {
                Fld_DoMapRequests( mapIface.requests );
            }
            if ( anim->flags & 0x1000 ) {
                anim->flags &= ~0x1000;
                Fld_InitAnim( anim, anim->resId, anim->entry, anim->flags & 1, anim->flags,
                               0 );
            }
        } else {
            actorStateFns[state]( actor );
        }
        if ( ( state == ACTS_WANDER || state == ACTS_CHASE ) && !( flags & BODYF_SCRIPTED )
             && ( actor->stepX | actor->stepZ ) != 0 ) {
            Fld_StopAtLeader( &actor->body, &actor->stepX, &actor->stepZ );
        }
        if ( actor->body.flags & BODYF_TO_TARGET ) {
            if ( moveTarget.toX != 0 ) {
                dx0 = actor->body.x - moveTarget.toX;
            } else {
                actor->stepX = 0;
            }
            if ( moveTarget.toZ != 0 ) {
                dz0 = actor->body.z - moveTarget.toZ;
            } else {
                actor->stepZ = 0;
            }
        }
        actor->body.x += actor->stepX;
        actor->body.z += actor->stepZ;
        if ( worldMode ) {
            actor->body.x &= FLD_WORLD_MASK;
            actor->body.z &= FLD_WORLD_MASK;
        }
        if ( actor->body.flags & BODYF_TO_TARGET ) {
            if ( moveTarget.toX != 0 ) {
                if ( dx0 * ( actor->body.x - moveTarget.toX ) <= 0 ) {
                    actor->body.x = moveTarget.toX;
                    moveTarget.toX = 0;
                }
            } else {
                actor->body.x = moveTarget.x;
            }
            if ( moveTarget.toZ != 0 ) {
                if ( dz0 * ( actor->body.z - moveTarget.toZ ) <= 0 ) {
                    actor->body.z = moveTarget.toZ;
                    moveTarget.toZ = 0;
                }
            } else {
                actor->body.z = moveTarget.z;
            }
        }
        pos = &anim->pos;
        scale = scaleY;
        if ( worldMode ) {
            if ( worldMode & WORLDF_FLYING ) {
                row = ( ( actor->body.z - layer->scrollY ) & FLD_WORLD_MASK )
                      * ( 0x400 / viewRows ) / 16;
                sy = ( -rsin( 0x400 - row ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
            } else {
                sy = ( ( ( actor->body.z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2 )
                     * scale;
            }
        } else {
            sy = ( actor->body.z - layer->scrollY - viewH / 2 ) * scale;
        }
        pos->vy = sy;
        if ( worldMode ) {
            if ( anim->flags & 0x2 ) {
                pos->vx = ( ( ( actor->body.x - layer->scrollX ) & FLD_WORLD_MASK )
                            - viewW / 2 ) * scaleX;
            } else {
                // times the scale and back again, as retail does (mult, then div by the same
                // value, like Fld_ActorWander)
                pos->vx = ( ( ( actor->body.x - layer->scrollX ) & FLD_WORLD_MASK )
                            - viewW / 2 ) * scaleX / scaleX;
            }
            if ( worldMode & WORLDF_FLYING ) {
                dx = ( ( actor->body.x - layer->scrollX ) & FLD_WORLD_MASK ) - viewW / 2;
                dz = ( ( actor->body.z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2;
                in = left < dx && dx < right && top < dz && dz < bottom;
            } else {
                dx = ABS( gameState.leader->body.x - actor->body.x ) & FLD_WORLD_MASK;
                dz = ABS( gameState.leader->body.z - actor->body.z ) & FLD_WORLD_MASK;
                in = dx < 0xC0 && dz < 0x98;
                if ( !in ) {
                    in = dx < 0xC0 && dz >= 0xF69;
                }
                if ( !in ) {
                    in = dx >= 0xF41 && dz < 0x98;
                }
            }
        } else {
            pos->vx = ( actor->body.x - layer->scrollX - viewW / 2 ) * scaleX;
            if ( actor->flags & ACTF_WIDE_CULL ) {
                in = pos->vx > -224 && pos->vx < 224 && pos->vy > -176 && pos->vy < 240;
            } else {
                in = left < pos->vx && pos->vx < right && top < pos->vy
                     && pos->vy < bottom;
            }
        }
        if ( in ) {
            actor->body.flags |= BODYF_IN_VIEW;
            anim->flags |= 0x2000;
        } else {
            actor->body.flags &= ~BODYF_IN_VIEW;
            anim->flags &= ~0x2000;
        }
        actor->body.flags &= ~( BODYF_IN_WINDOW0 | BODYF_IN_WINDOW1 );
        anim->flags &= 0x3FFF;
        if ( win1 ) {
            sx = actor->body.x - area1->tileX * 16 + area1->x - viewW / 2;
            sz = actor->body.z - area1->tileZ * 16 - 8 + area1->y
                 - viewH / 2;
            if ( left1 < sx && sx < right1 && top1 < sz && sz < bottom1 ) {
                actor->body.flags |= BODYF_IN_WINDOW0;
                anim->flags |= 0x4000;
            }
        }
        if ( win2 ) {
            sx = actor->body.x - area2->tileX * 16 + area2->x - viewW / 2;
            sz = actor->body.z - area2->tileZ * 16 - 8 + area2->y
                 - viewH / 2;
            if ( left2 < sx && sx < right2 && top2 < sz && sz < bottom2 ) {
                actor->body.flags |= BODYF_IN_WINDOW1;
                anim->flags |= 0x8000;
            }
        }
    }
}

/*
================
Fld_RunActors

Runs Fld_UpdateActors on the scratchpad stack, while the field runs (runFlags); returns
the pad word.
================
*/
s32 Fld_RunActors( s32 pad )
{
    if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_ACTORS_HELD | RUNF_FIELD_HELD
                         | RUNF_MENU ) ) ) {
        PushMatrix();
        savedSp = SetSp( 0x1F8003C0 );
        Fld_UpdateActors();
        SetSp( savedSp );
        PopMatrix();
    }
    return pad;
}

/*
================
Fld_DrawActors

Draws the actors: each shown one (BODYF_DRAWN, not under an area, playing an entry) gets its
layer, the fade of its area (areaGlow) or Fld_StepTint's colour, and gives the fldWindows window it
is in its place there; a falling one is drawn with the layer's view scaled by fallScaleX and
fallScaleY, a BODYF_SCALED one with it scaled by the growing scaleX and scaleY; a bouncing one's
actorShadow is drawn on the ground under it
================
*/
void Fld_DrawActors( u_long *ot, s32 buf )
{
    fldActor_t          *actor;
    fldBody_t           *body;
    fldAnim_t           *anim;
    view_t       *view;
    fldWindow_t       *win0;
    fldWindow_t       *win1;
    u32                 flags;
    s32                 fade;
    s32                 t;
    s32                 n;
    s32                 i;
    s32                 y;

    fade = areaGlow;
    n = actorCount;
    t = nextArea;
    win0 = &fldWindows[0];
    win1 = &fldWindows[1];
    for ( i = 0, actor = fldActors; i < n; i++, actor++ ) {
        body = &actor->body;
        flags = body->flags;
        if ( !( flags & BODYF_SHOWN ) || !( flags & BODYF_DRAWN )
             || ( flags & BODYF_UNDER_AREA ) ) {
            continue;
        }
        anim = &actor->anim;
        if ( anim->entry < 0 ) {
            continue;
        }
        if ( runFlags & ( RUNF_SCREEN | RUNF_ACTORS_HELD | RUNF_MENU ) ) {
            anim->hold++;
        }
        if ( actor->held != 0 && ( actor->flags & ACTF_HOLDS_STILL ) ) {
            Fld_ResetAnim( anim );
        }
        anim->depth = body->layer;
        if ( fade != 0 ) {
            if ( flags & BODYF_IN_AREA ) {
                anim->flags |= 0x8;
                anim->r = anim->g = anim->b = -0x80 - fade;
            }
            if ( flags & BODYF_LEAVING_AREA ) {
                anim->flags |= 0x8;
                anim->r = anim->g = anim->b = fade;
                if ( t >= 0 ) {
                    anim->flags |= 0x10;
                }
            }
        } else {
            Fld_StepTint( body, anim );
        }
        if ( windowsOn != 0 ) {
            if ( flags & BODYF_IN_WINDOW0 ) {
                win0->actorX = win0->x
                                      + ( body->x - win0->tileX * 16 )
                                      - viewW / 2;
                win0->actorY = body->z - win0->tileZ * 16 - 8 + win0->y
                                      - viewH / 2;
            }
            if ( flags & BODYF_IN_WINDOW1 ) {
                win1->actorX = win1->x
                                      + ( body->x - win1->tileX * 16 )
                                      - viewW / 2;
                win1->actorY = body->z - win1->tileZ * 16 - 8 + win1->y
                                      - viewH / 2;
            }
        }
        y = body->y >> 5;
        if ( ABS( actor->state ) == ACTS_FALL ) {
            actorView = *gameState.player->layer->view;
            actorView.scale.vx = actor->fallScaleX;
            actorView.scale.vy = actor->fallScaleY;
            Fld_RunAnim( anim, y, actor->fallBehind ? 0x1FA : 0x1F8, &actorView );
        } else {
            if ( flags & BODYF_SCALED ) {
                view = &actorView;
                *view = *gameState.player->layer->view;
                actor->scaleX += actor->scaleSpeedX * frameStep;
                actor->scaleY += actor->scaleSpeedY * frameStep;
                if ( actor->scaleX < 0 ) {
                    actor->scaleX = 0;
                }
                if ( actor->scaleY < 0 ) {
                    actor->scaleY = 0;
                }
                view->scale.vx = actor->scaleX;
                view->scale.vy = actor->scaleY;
            } else {
                view = NULL;
            }
            Fld_RunAnim( anim, y, -1, view );
        }
        if ( ABS( actor->state ) == ACTS_BOUNCE ) {
            actorShadow.pos.vx = anim->pos.vx;
            actorShadow.pos.vy = anim->pos.vy;
            actorShadow.pos.vz = anim->pos.vz;
            Fld_RunAnim( &actorShadow, 0, -1, NULL );
        }
    }
}

/*
================
Fld_RunDrawActors

Runs Fld_DrawActors on the scratchpad stack, unless RUNF_BATTLE or RUNF_FIELD_HELD is
set.
================
*/
void Fld_RunDrawActors( u_long *ot, s32 buf )
{
    if ( !( runFlags & ( RUNF_BATTLE | RUNF_FIELD_HELD ) ) ) {
        savedSp = SetSp( 0x1F8003C0 );
        Fld_DrawActors( ot, buf );
        SetSp( savedSp );
    }
}
