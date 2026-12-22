// fld_leaderanim.c -- the party leader's animation, picked each frame from what the leader does
// Starts at file offset 0x281D4 of WILDARMS.EXE; split from fld_actor.c (formerly 281D4.c) in lane
// 135. Its start is proven, the cut behind it is a group boundary: see reports/units.md, section
// 11. The file name is invented (R7).

#include "common.h"
#include <rand.h>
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
