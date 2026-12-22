// fld_tool.c -- the tools of the player on the field, Bombs to Wand: starting one, running it
// Starts at file offset 0x39DD8 of WILDARMS.EXE; split from fld_script.c (formerly 33EE8.c) in lane
// 136. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

// .sbss commons: defined here, so this unit reaches them through $gp
s16 grappleState;
s16 gloveTouched;
s16 watchTime;
s16 tearDropCount;
s16 radarRunning;
s16 skatesIndex;
s16 gloveTime;
s16 grappleIndex;
s16 lighterTime;
s16 tearTime;
s16 hanpanIndex;
s16 vaseTime;
s16 wandTime;

/* ===== Field: the tools ===== */

/* The player's tool action (fldPlayer_t.act, kind = toolNames id: Bombs .. Wand) */

/*
================
Fld_ResetTools

Clears the counters of the tools' actions and effects (tearDropCount .. wandTime)
================
*/
void Fld_ResetTools( void )
{
    skatesIndex = 0;
    hanpanIndex = 0;
    grappleIndex = 0;
    radarRunning = 0;
    gloveTime = 0;
    lighterTime = 0;
    vaseTime = 0;
    wandTime = 0;
    tearDropCount = 0;
}

/*
================
Fld_StartToolScript

When the actor rec touches has ACTF_TOOL_SCRIPT: holds it and calls Fld_StartActorScript with its
kind and 0x1E7; 1 when it did
================
*/
s32 Fld_StartToolScript( fldPlace_t *rec )
{
    fldActor_t *actor;
    s32 result;

    result = 0;
    if ( rec->touched != 0 ) {
        actor = Fld_GetActor( rec->touched - 1 );
        if ( actor->flags & ACTF_TOOL_SCRIPT ) {
            result = 1;
            actor->held = 1;
            Fld_StartActorScript( actor->def->kind, 0x1E7, actor );
        }
    }
    return result;
}

/*
================
Fld_StartTool

Starts the player's action act with kind when nothing else holds the player: no menu
(worldMode, mapChange), kind not 0xFF, the player idle (no action, Fld_IsPlayerBusy, dash,
lift, the leader's flag 0x80, attr 0x8E000) and, for the Hanpan, no fldEffects record of kind
0x10; otherwise clears toolRequest
================
*/
void Fld_StartTool( gameState_t *game, s32 kind )
{
    fldPlayer_t *player;

    player = game->player;
    if ( worldMode == 0 && mapChange == 0 && kind != 0xFF && player->act.state == 0
         && !Fld_IsPlayerBusy() && player->dash.state == 0 && player->lift.actor == 0
         && !( game->leader->body.flags & BODYF_FALLING ) && !( player->attr & 0x8E000 )
         && ( player->act.kind != TOOL_HANPAN || !Fld_CountEffects( FLDFX_HANPAN ) ) ) {
        player->act.state = 1;
        player->act.kind = kind;
        return;
    }
    toolRequest = 0;
}

/*
================
Fld_ActorDefFlagOff

Whether def's flag showFlag is clear, or def has none (invented name, R7). Retail materialises the
result (1 on the branch, the call's == 0 after it) before Fld_RunTool tests it, as an inlined
return value is; an || in the test itself branches instead
================
*/
static inline s32 Fld_ActorDefFlagOff( actorDef_t *def )
{
    if ( def->showFlag < 0 ) {
        return 1;
    }
    return !Game_TestFlag( def->showFlag );
}

/*
================
Fld_RunTool

One step of Fld_RunPlayer's chain: runs the player's action act (Fld_StartTool starts it)
by its kind, with its sound (kind + 10). State 1 starts the action; -1 and -2 run it; on 1 or 3
afterwards it ends, starting the script of the actor the leader touches when the kind asks for
it (Fld_StartToolScript), and 1 then goes on to 2, which waits for the player's animation to end
(the Guitar then calls a random encounter, or starts map script 2 where Fld_GetEncounterKind says
so). The Skates also hold the player and the party (flags | 0x30000000). toolRequest is cleared once
the action is over
================
*/
s32 Fld_RunTool( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t         *pl;
    fldPlace_t          *leader;
    fldAct_t            *act;
    fldActor_t          *actor;
    fldAnim_t           *anim;
    fldAnimEntry_t *entry;
    s32                 x;
    s32                 z;
    s32                 i;
    s32                 n;
    u8                  c;
    s32                 touched;

    touched = 0;
    pl = game->player;
    leader = game->leader;
    act = &pl->act;
    if ( act->state == 0 ) {
        return v;
    }
    scriptBlock.vars[13].n = act->kind;
    switch ( act->kind ) {
    case TOOL_BOMBS:
        Fld_SpawnEffect( FLDFX_BOMBS, 0x25A, 2, leader->body.x, leader->body.z, leader->body.y,
                         pl->knock.state != 0 ? -1 : leader->body.dir, leader->body.layer, -1 );
        act->state = 0;
        break;
    case TOOL_RADAR:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            x = game->leader->body.x;
            z = game->leader->body.z;
            for ( i = 0; i < 20; i++ ) {
                Fld_SpawnEffect( FLDFX_RADAR, 0x25A, 0x2E, x + radarOffsetX[i], z + radarOffsetZ[i],
                                 leader->body.y, -1, leader->body.layer, -1 );
            }
            act->state = -1;
        } else if ( radarRunning == 0 ) {
            actor = Fld_GetActor( 0 );
            for ( i = 0; i < actorCount; i++, actor++ ) {
                if ( ( actor->body.flags & BODYF_SHOWN ) && actor->def->item != -1
                     && actor->body.x >= scrollBounds[0] && actor->body.x < scrollBounds[2]
                     && actor->body.z >= scrollBounds[1] && actor->body.z < scrollBounds[3]
                     && Fld_ActorDefFlagOff( actor->def ) ) {
                    if ( actor->body.flags & BODYF_IN_VIEW ) {
                        // BUG: z is not set on this path (retail passes whatever $s2 holds)
                        n = Fld_SpawnEffect( FLDFX_RADAR_MARK, 0x25A, 0x23,
                                             actor->body.z + actor->body.centreZ, z, actor->body.y,
                                             -1, actor->body.layer, i );
                        if ( n >= 0 ) {
                            Fld_GetEffect( n )->anim.loops = 3;
                        }
                    }
                    Snd_Play( 0x28 );
                }
            }
            act->state = 0;
        }
        break;
    case TOOL_SKATES:
        v |= 0x30000000;
        switch ( act->state ) {
        case 1:
            Snd_Play( act->kind + 10 );
            act->state = -1;
            break;
        case -1:
        case -2:
            if ( pl->dash.state == 0 ) {
                act->state = 0;
            } else if ( act->state == -1 ) {
                x = game->leader->body.x;
                z = game->leader->body.z;
                for ( i = 0; i < 6; i++ ) {
                    skatesIndex = i;
                    if ( pl->invisible == 2 ) {
                        break;
                    }
                    n = Fld_SpawnEffect( FLDFX_SKATES, 0x6A, 8, x, z, leader->body.y,
                                         leader->body.dir, leader->body.layer, -1 );
                    if ( n < 0 ) {
                        break;
                    }
                    anim = &Fld_GetEffect( n )->anim;
                    anim->r = anim->g = anim->b = 0x40 - i * 8;
                    anim->loops = 0;
                }
                act->state = -2;
            }
            break;
        }
        break;
    case TOOL_P_GLOVE:
        if ( act->state == 1 ) {
            act->state = -1;
            gloveTime = 0;
            gloveTouched = leader->touched;
        } else if ( act->state == -1 ) {
            if ( ++gloveTime == 16 ) {
                Snd_PlayPanned( act->kind + 10, leaderScreenX );
                x = game->leader->body.x + rsin( (s16)( game->player->dir / 3 ) << 9 ) / 512;
                z = game->leader->body.z - rcos( (s16)( game->player->dir / 3 ) << 9 ) / 512;
                if ( leader->touched != 0 ) {
                    actor = Fld_GetActor( leader->touched - 1 );
                    Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x24, x, z, leader->body.y - 0x200, -1,
                                     leader->body.layer, -1 );
                    if ( actor->body.flags & BODYF_PASSES_LEADER ) {
                        touched = 0;
                    } else {
                        touched = 1;
                    }
                } else {
                    viewMotion.shakeY.half.step = 0x1F;
                    viewMotion.shakeY.half.start = 0;
                    for ( i = 0; i < 8; i++ ) {
                        Fld_SpawnEffect( FLDFX_PGLOVE, 0x25A, 0x2B, x, z, leader->body.y, -1,
                                         leader->body.layer, -1 );
                    }
                    touched = 0;
                }
                act->state = 1;
            }
        }
        break;
    case TOOL_HANPAN:
        if ( act->state == 1 ) {
            Snd_PlayPanned( act->kind + 10, leaderScreenX );
            x = game->leader->body.x
                + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            z = game->leader->body.z
                - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            for ( i = 0; i < 4; ) {
                hanpanIndex = i;
                n = Fld_SpawnEffect( FLDFX_HANPAN, 0x25A, 0, x, z, 0, game->player->dir,
                                     leader->body.layer, -1 );
                if ( n < 0 ) {
                    break;
                }
                anim = &Fld_GetEffect( n )->anim;
                c = 0x80 - i * 32;
                i++;
                anim->r = anim->g = anim->b = c;
            }
        }
        break;
    case TOOL_LIGHTER:
        if ( act->state == 1 ) {
            lighterTime = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( ++lighterTime == 1 ) {
                Snd_PlayPanned( act->kind + 10, leaderScreenX );
                x = game->leader->body.x
                    + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
                z = game->leader->body.z
                    - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
                Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x25, x, z, leader->body.y - 0x300, -1,
                                 leader->body.layer, -1 );
                touched = 1;
                act->state = 1;
            }
        }
        break;
    case TOOL_GRAPPLE:
        if ( act->state == 1 ) {
            Snd_PlayPanned( act->kind + 10, leaderScreenX );
            game->leader->body.flags &= ~BODYF_SOLID;
            x = game->leader->body.x + rsin( (s16)( game->player->dir / 3 ) << 9 ) / 1024;
            z = game->leader->body.z - rcos( (s16)( game->player->dir / 3 ) << 9 ) / 1024;
            for ( i = 0; i < 2; i++ ) {
                grappleIndex = i;
                if ( Fld_SpawnEffect( FLDFX_GRAPPLE, 0x25A, 0x2B, x, z, leader->body.y - 0x180,
                                      game->player->dir, leader->body.layer, -1 ) < 0 ) {
                    break;
                }
            }
            act->state = -1;
        } else if ( act->state == -1 && grappleState == 0 ) {
            game->leader->body.flags |= BODYF_SOLID;
            act->state = 0;
        }
        break;
    case TOOL_GUITAR:
        if ( act->state == 1 ) {
            Snd_PlayPanned( 0x11, leaderScreenX );
        } else if ( ( frameTimer.vsyncs & 0xF ) == 0xF ) {
            act->state = 2;
            x = game->leader->body.x;
            z = game->leader->body.z;
            Fld_GetEffect( Fld_SpawnEffect( FLDFX_GUITAR, 0x25A, ( rand() & 1 ) | 0x2C, x, z,
                                            leader->body.y - 0x200, -1, leader->body.layer,
                                            -1 ) )->anim.loops = 0;
        }
        break;
    case TOOL_TEAR:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            tearTime = 60;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( --tearTime == 0 ) {
                act->state = -2;
            } else {
                x = game->leader->body.x;
                z = game->leader->body.z;
                Fld_SpawnEffect( FLDFX_TEAR, 0x25A, 0x2E, x - 8, z, leader->body.y - 0x2C0, -1,
                                 leader->body.layer, -1 );
            }
        } else if ( act->state == -2 ) {
            if ( tearDropCount == 0 ) {
                touched = 1;
                Snd_Play( ( act->kind + 10 ) | 0x20000 );
                act->state = 3;
            }
        }
        break;
    case TOOL_WATCH:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            watchTime = 60;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( --watchTime == 0 ) {
                Fld_StartCommonScript( 1 );
                act->state = -2;
            }
        } else if ( act->state == -2 ) {
            if ( screenFade.mode == 2 ) {
                act->state = 0;
            }
        }
        break;
    case TOOL_VASE:
        if ( act->state == 1 ) {
            vaseTime = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            Snd_PlayPanned( act->kind + 10, leaderScreenX );
            x = game->leader->body.x
                + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            z = game->leader->body.z
                - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            anim = &Fld_GetEffect( Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x2F, x, z - 4,
                                                    leader->body.y, -1, leader->body.layer,
                                                    -1 ) )->anim;
            touched = 1;
            anim->flags |= 2;
            act->state = 1;
        }
        break;
    case TOOL_WAND:
        if ( act->state == 1 ) {
            wandTime = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( ++wandTime == 20 ) {
                Snd_PlayPanned( act->kind + 10, leaderScreenX );
                act->state = 1;
                touched = 1;
                if ( leader->touched != 0 ) {
                    actor = Fld_GetActor( leader->touched - 1 );
                    if ( actor->flags & ACTF_TOOL_SCRIPT ) {
                        Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x30, actor->body.x, actor->body.z + 2,
                                         0, -1, leader->body.layer, -1 );
                    }
                }
            }
        }
        break;
    }
    switch ( act->state ) {
    case 1:
    case 3:
        if ( touched ) {
            Fld_StartToolScript( leader );
        }
        act->state = act->state == 1 ? 2 : 0;
        break;
    case 2:
        anim = &game->player->anim;
        entry = &anim->entries[anim->entry];
        if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count && anim->loops == 1 )
             || anim->hold >= 0x7000 ) {
            act->state = 0;
            if ( act->kind == TOOL_GUITAR ) {
                Snd_PlayPanned( 0x20011, leaderScreenX );
                switch ( Fld_GetEncounterKind() ) {
                case 0:
                    break;
                case 2:
                    Fld_StartMapScript( 2 );
                    break;
                default:
                    Fld_SetEncounter( -1, -1, 0, 0, 1 );
                    break;
                }
            }
        }
        break;
    }
    if ( act->state == 0 ) {
        toolRequest = 0;
    }
    return v;
}
