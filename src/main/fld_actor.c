// fld_actor.c -- the actors of a map: the party leader's animation, setting the actors up, what the
// script does with them, their states, updating and drawing them
// Starts at file offset 0x281D4 of WILDARMS.EXE, formerly 281D4.c; the file name is invented (R7).

#include "common.h"
#include <libapi.h>
#include <rand.h>
#include <abs.h>
#include "main/main.h"

// .sdata: Fld_PickLeaderAnim reaches these through $gp; fld_player and fld_script absolutely
s16 leaderIdleTime = 0;
s16 footprintStepCount = 0;
s32 stepSound = 0;
s16 stepCount = 0;
s32 pushFloorSound = 0;
s16 pushFloorPlaying = 0;
s32 footprintStepSound = 0;
s32 hurtSound = 0;

s32 actorCount;                     /* .sbss common: this unit reaches it through $gp */

/* ===== The party leader's animation ===== */

/*
================
Fld_PickLeaderAnim

Picks the party leader's animation for the frame from its state, by its view-relative direction
(Fld_ViewDir, unless the animation's flag 2 holds it). In this order: in flight (the altitude
flightView[2]), riding vehicle 0 or 2, the mode, the tool in use (toolAnims..), climbing (attribute
0x80000), falling, dropped, knocked, hanging on the Grapple, jumping, dashing, lifting, pushing,
walking or sliding, standing, and after 0x708 idle frames (leaderIdleTime) the idle pose. Sets the
animation and leaderShadow up when the choice or the ground kind (attr's bits 4-9) changed, starts
a fall over the holes (kinds 2 and 3), plays the step sounds every 16 or 32 frames walked, and
loads the clut and the sheet of the frame's cell into VRAM when they changed (leaderClutShown,
leaderCellShown)
================
*/
void Fld_PickLeaderAnim( gameState_t *game, s32 pad, s32 walking )
{
    fldPlace_t          *lead;
    fldPlayer_t         *pl;
    fldAnim_t           *anim;
    fldAnimEntry_t *entry;
    fldAnimFrame_t      *rec;
    fldAnimPart_t       *part;
    fldAnimCell_t       *cell;
    s32                 dir;
    s32                 loops;
    s32                 reset;
    s32                 changed;
    s32                 mask;
    s32                 mode;
    s32                 prev;
    s32                 sheet;
    s32                 at;
    s32                 base;
    u32                 frame;
    s32                 id;
    s32                 pose;
    s32                 shadow;
    s32                 flags;

    lead = game->leader;
    loops = shadow = 0;
    pl = game->player;
    if ( lead->body.facing >= 0 ) {
        if ( pl->anim.flags & 2 ) {
            dir = lead->body.facing;
        } else {
            dir = Fld_ViewDir( lead->body.facing );
        }
    } else if ( pl->anim.flags & 2 ) {
        dir = lead->body.dir;
    } else {
        dir = Fld_ViewDir( lead->body.dir );
    }
    pl->anim.flags &= ~2;
    if ( flightView[2] ) {
        if ( flightLevel ) {
            anim = &pl->anim;
            if ( anim->resId != 400 ) {
                flags = flightFlags[dir];
                pose = flightAnims[dir] + 26;
                shadow = flightShadowAnims[dir] + 26;
            } else {
                if ( pl->vehicle > 0 ) {
                    entry = &anim->entries[anim->entry];
                    if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count
                           && anim->loops == 1 )
                         || anim->hold == 0x8000 ) {
                        pose = flightAnims[dir];
                        shadow = flightShadowAnims[dir];
                        flags = flightFlags[dir];
                        pl->vehicle = -pl->vehicle;
                    } else {
                        flags = flightFlags[dir];
                        pose = flightAnims[dir] + 26;
                        shadow = flightShadowAnims[dir] + 26;
                    }
                } else {
                    pose = flightAnims[dir];
                    shadow = flightShadowAnims[dir];
                    flags = flightFlags[dir];
                }
            }
        } else {
            if ( pl->vehicle < 0 ) {
                pl->vehicle = -pl->vehicle;
            }
            flags = flightFlags[dir];
            pose = flightAnims[dir] + 52;
            shadow = flightShadowAnims[dir] + 52;
        }
        if ( flightView[2] > flightViews[1][2] && ( frameTimer.vsyncs & 1 ) ) {
            pl->effects = 8;
        }
        pl->anim.flags |= 2;
    } else if ( pl->vehicle && pl->vehicleKind == 0 && vehicleBoarded == 1 ) {
        pose = vehicle0Anims[dir];
        flags = vehicle0Flags[dir];
    } else if ( pl->vehicle && pl->vehicleKind == 2 && vehicleBoarded == 1 ) {
        if ( walking ) {
            pose = vehicle2Anims[dir];
            flags = vehicle2Flags[dir];
        } else {
            pose = vehicle2Anims[dir / 3 * 3] + 78;
            flags = vehicle2Flags[dir / 3 * 3];
        }
    } else if ( pl->mode.state ) {
        switch ( pl->mode.state ) {
        case 1:
            pose = 28;
            flags = 2;
            break;
        case 2:
            pose = 18;
            flags = 0;
            break;
        case 3:
            pose = standAnims[12];
            flags = standFlags[12];
            break;
        case 4:
            pose = pushAnims[dir];
            flags = pushFlags[dir];
            break;
        case 5:
            pose = dashAnims[dir];
            flags = dashFlags[dir];
            break;
        }
    } else if ( pl->act.state ) {
        pose = toolAnims[pl->act.kind][dir];
        loops = toolLoops[pl->act.kind];
        flags = toolFlags[pl->act.kind][dir];
        switch ( pl->act.kind ) {
        case TOOL_SKATES:
            if ( !( pl->dash.state < 2 && pl->dash.stage == 2 )
                 && pl->dash.speed < dashMaxSpeed ) {
                pose = dashAnims[dir];
                flags = dashFlags[dir];
            }
            break;
        case TOOL_P_GLOVE:
            if ( !gloveTouched ) {
                pose += 3;
            } else if ( Fld_GetActor( gloveTouched - 1 )->flags & ACTF_PASSABLE ) {
                pose += 3;
            }
            break;
        case TOOL_GRAPPLE:
            if ( grappleState == 2 ) {
                pose = bounceAnims[dir];
                flags = bounceFlags[dir];
            }
            break;
        }
    } else if ( pl->attr & 0x80000 ) {
        if ( walking && ( pl->dir == 0 || pl->dir == 3 || pl->dir == 21 ) ) {
            pose = 45;
        } else if ( walking && ( pl->dir == 12 || pl->dir == 9 || pl->dir == 15 ) ) {
            pose = 46;
        } else {
            pose = 45;
            pl->anim.flags |= 1;
        }
        flags = 2;
    } else if ( lead->body.flags & BODYF_FALLING ) {
        pose = fallAnims[dir];
        flags = fallFlags[dir];
    } else if ( pl->drop ) {
        pose = landAnims[dir];
        flags = landFlags[dir];
    } else if ( pl->knock.state < 0 ) {
        pose = knockDownAnims[dir];
        flags = knockDownFlags[dir];
    } else if ( pl->knock.state > 0 ) {
        pose = knockBackAnims[dir];
        flags = knockBackFlags[dir];
    } else if ( pl->bounce ) {
        pose = bounceAnims[dir];
        flags = bounceFlags[dir];
    } else if ( pl->jump ) {
        if ( pl->jump < 4 ) {
            pose = jumpAnims[dir];
            flags = jumpFlags[dir];
        } else {
            pose = landAnims[dir];
            flags = landFlags[dir];
        }
    } else if ( pl->jumpCount ) {
        pose = dashAnims[dir];
        flags = dashFlags[dir];
    } else if ( ( lead->body.flags & BODYF_SCRIPTED ) && lead->body.speed > 0x200 ) {
        pose = fullDashAnims[dir];
        flags = fullDashFlags[dir];
        if ( !( rand() & 0xF ) ) {
            pl->effects = 1;
        }
    } else if ( pl->dash.state ) {
        if ( ( pl->dash.state < 2 && pl->dash.stage == 2 ) || pl->dash.speed >= dashMaxSpeed ) {
            pose = fullDashAnims[dir];
            flags = fullDashFlags[dir];
        } else {
            pose = dashAnims[dir];
            flags = dashFlags[dir];
        }
    } else if ( pl->lift.actor ) {
        if ( pl->lift.state == 3 ) {
            if ( walking ) {
                pose = carryWalkAnims[dir];
                flags = carryWalkFlags[dir];
            } else {
                pose = carryAnims[dir];
                flags = carryFlags[dir];
            }
        } else {
            if ( pl->lift.state < 3 ) {
                pose = grabAnims[dir];
                flags = grabFlags[dir];
            } else {
                pose = throwAnims[dir];
                flags = throwFlags[dir];
            }
            loops = 1;
            if ( pl->lift.unk_6 ) {
                pose += 3;
            }
        }
    } else if ( ( lead->touchedFlags & ACTF_PUSHED ) && walking ) {
        pose = pushAnims[dir];
        flags = pushFlags[dir];
    } else if ( !( lead->touchedFlags & ACTF_PUSHED ) && walking ) {
        if ( groundSlippery && !( pad & 0x1000000F ) ) {
            pose = slideAnims[dir];
            flags = slideFlags[dir];
        } else {
            pose = walkAnims[dir];
            flags = walkFlags[dir];
        }
    } else {
        if ( leaderIdleTime >= 0x708 ) {
            pose = 19;
            flags = 0;
        } else {
            pose = standAnims[dir];
            flags = standFlags[dir];
        }
        if ( !pad && !runFlags && leaderIdleTime < 0x708 ) {
            leaderIdleTime++;
        }
    }
    if ( pad || runFlags ) {
        leaderIdleTime = 0;
    }
    if ( Fld_IsDebugWalk() ) {
        mode = 0;
        prev = 0;
    } else {
        mode = ( pl->attr >> 4 ) & 0x3F;
        prev = ( pl->prevAttr >> 4 ) & 0x3F;
        if ( mode == 1 ) {
            if ( walking ) {
                footprintStepCount++;
            } else {
                footprintStepCount = 0;
            }
        } else {
            footprintStepCount = 0;
            if ( stepSound ) {
                if ( walking ) {
                    stepCount++;
                } else {
                    stepCount = 0;
                }
            }
        }
    }
    if ( mode == 2 || mode == 3 ) {
        reset = 0;
        if ( fldMap.script == NULL ) {
            if ( lead->touched ) {
                if ( pl->act.kind != TOOL_GRAPPLE ) {
                    reset = ( lead->touchedFlags & ACTF_PASSABLE ) ? 0 : -1;
                }
            } else if ( pl->act.kind != TOOL_GRAPPLE || grappleState != 2 ) {
                reset = -1;
            }
            if ( reset ) {
                Fld_StartFall( &gameState );
                Fld_StartCommonScript( 0 );
                gameState.leader->touched = gameState.leader->lastTouched =
                    gameState.leader->touchedFlags = 0;
            }
        }
        if ( ( lead->body.flags & BODYF_FALLING ) && mode == 3 ) {
            game->leaderMove->fallBehind = 1;
        }
    }
    id = leaderAnimRes[flags >> 1];
    flags &= 1;
    changed = 0;
    if ( pose != pl->anim.entry || id != pl->anim.resId || flags != ( pl->anim.flags & 1 ) ) {
        Fld_InitAnim( &pl->anim, id, pose, flags, pl->anim.flags, loops );
        changed = 1;
    }
    if ( changed || mode != prev ) {
        if ( pl->vehicle ) {
            if ( pl->vehicleKind == 1 ) {
                Fld_InitAnim( &leaderShadow, id, shadow, flags, leaderShadow.flags, 0 );
            }
        } else if ( mode == 1 && pl->knock.state == 0 ) {
            leaderShadow.flags &= ~0x102;
            Fld_InitAnim( &leaderShadow, 602, 18, 0, leaderShadow.flags, 0 );
            Fld_SetFootprints( 0 );
        } else {
            leaderShadow.flags |= 0x102;
            Fld_InitAnim( &leaderShadow, 602, 0, 0, leaderShadow.flags, 0 );
            if ( prev == 1 ) {
                Fld_SetFootprints( 0x60 );
            }
        }
    }
    if ( walking && pl->knock.state == 0 ) {
        mask = 0xF;
        if ( pl->vehicle && pl->vehicleKind == 2 ) {
            mask = 0x1F;
        }
        if ( mode == 1 ) {
            if ( ( pl->dash.state == 0 || pl->dash.speed < dashMaxSpeed / 2 )
                 && ( footprintStepCount & mask ) == 1 && footprintStepSound ) {
                Snd_PlayPanned( footprintStepSound, pl->anim.pos.vx );
            }
        } else if ( stepSound && ( stepCount & mask ) == 1 ) {
            Snd_PlayPanned( stepSound, pl->anim.pos.vx );
        }
    }
    anim = &pl->anim;
    entry = &anim->entries[anim->entry];
    frame = entry->first;
    rec = &anim->frames[anim->frame >= 0 ? frame + anim->frame : frame];
    part = &anim->parts[rec->part];
    cell = &anim->cells[part->cell];
    if ( pl->vehicle == 0 ) {
        sheet = anim->resId;
        at = sheet - 0x68;
        base = ( ( cell->v >> 5 ) * 10 + (u8)( cell->u / 24 ) ) * 0x300;
        if ( leaderClutShown != at || leaderCellShown != base ) {
            Gfx_QueueVram( VRAMQ_LOAD, 0, 0x1EB, 0x100, 1,
                           (char *)Sys_GetResource( 100 ) + ( at << 9 ) );
            Gfx_QueueVram( VRAMQ_LOAD, 0x140, 0x100, 12, 32,
                           (char *)Sys_GetResource( sheet - 3 ) + base );
            leaderCellShown = base;
            leaderClutShown = at;
        }
    }
}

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
