// fld_script.c -- the field tools and the field script interpreter (to be split further:
// reports/units.md, section 11)
// Starts at file offset 0x39DD8 of WILDARMS.EXE; fld_contact.c, menu_list.c, game_item.c and
// game_spell.c were cut from the start of this file (formerly 33EE8.c) in lane 136. The file name is
// invented (R7).

#define PARTY_MENU_RING_AS_FIELDS /* decision N: see menu_main.h */
#include "common.h"
#include "main/main.h"

// BUG: this unit was compiled against a loose byte at partyMenuRing + 6 (the low byte of the
// record's sound field sound), not the record (decision N in AGENTS.md): retail reads and writes it
// with lbu/sb, which no access to the s16 member gives
extern u8               partyMenuRequest;   // RULE-EXCEPTION: R2, decision N (see above)
#include <abs.h>
#include <memory.h>
#include <rand.h>

// this unit's .sdata
s32 currentArea = -1;
s32 nextArea = -1;
s32 areaGlow = 0;
s32 leavingArea = -1;
s32 resetAreaMove = 0;

s16 scriptWait;                     /* .sbss common: this unit reaches it through $gp */
s16 partySize;
s32 breakSound;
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
s16 currentRect;
s16 pendingStartCount;
s16 scriptWaitActor;
u8 encounterDelay;
RECT *textBoxRects;
s32 keepPartyPlace;
s32 areaLeft;
s32 areaTop;
s32 areaToX;
s32 areaToZ;
s32 areaRows;
s32 areaCols;
s32 textBoxColour;
s32 textPanelFlags;
progRec_t *progRecs;
u8 *mapSoundOffsets;
u8 *mapSoundData;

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

/* ===== Field: the view size and the map start ===== */

/*
================
Fld_SetViewSize

Sets the field view from the world map mode (worldMode): WORLDF_FLYING selects the large view
(FLD_VIEW_COLS_LARGE x FLD_VIEW_ROWS_LARGE tiles at x scale 2, projection distance 0x80) instead
of FLD_VIEW_COLS x FLD_VIEW_ROWS (0x200); the view's size in tiles and pixels, the grid's columns
and rows and the period of the flight view's sine curve (viewRows)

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

    worldMode = flags;
    large = flags & WORLDF_FLYING;
    scale = large ? 2 : 1;
    scaleX = scale;
    scaleY = 1;
    w = large ? FLD_VIEW_COLS_LARGE : FLD_VIEW_COLS;
    viewCols = w;
    h = large ? FLD_VIEW_ROWS_LARGE : FLD_VIEW_ROWS;
    drawCols = w + 1;
    drawRows = h + 1;
    gridCols = w + 2;
    gridRows = h + 2;
    viewW = w * FLD_TILE;
    viewRows = h;
    viewH = h * FLD_TILE;
    dist = large ? 0x80 : 0x200;
    projDist = dist;
}

/*
================
Fld_ResetAreaMove

Resets currentArea .. resetAreaMove
================
*/
void Fld_ResetAreaMove( void )
{
    currentArea = -1;
    nextArea = -1;
    areaGlow = 0;
    leavingArea = -1;
    resetAreaMove = 0;
}

/*
================
Fld_LoadMapData

Takes the map data (Sys_GetResource buffer -4): its pointer table at +0x40 gives fldMap's
map record pointers, progRecs, mapSoundOffsets and mapSoundData; then base becomes the buffer's
64K base. The exec header (a buffer -4 too) only when the map's hasProgram is set
================
*/
void Fld_LoadMapData( void )
{
    fldMap.base = (void **)Sys_GetResource( -4 ) + 16;
    fldMap.header = fldMap.base[0];
    fldMap.rects = fldMap.base[1];
    fldMap.areas = fldMap.base[2];
    fldMap.tileAnims = fldMap.base[3];
    fldMap.images = fldMap.base[4];
    fldMap.actorDefs = fldMap.base[5];
    fldMap.kindScripts = fldMap.base[6];
    fldMap.rectScripts = fldMap.base[7];
    fldMap.scripts = fldMap.base[8];
    fldMap.soundBanks = fldMap.base[9];
    fldMap.sounds = fldMap.base[10];
    fldMap.encounterTables.byRect = fldMap.base[11];
    fldMap.regions = fldMap.base[12];
    fldMap.flightMask = fldMap.base[13];
    fldMap.unk_48 = fldMap.base[14];
    progRecs = fldMap.base[15];
    mapSoundOffsets = fldMap.base[16];
    mapSoundData = fldMap.base[17];
    fldMap.base = (void **)( (u32)Sys_GetResource( -4 ) & 0xFFFF0000 );
    if ( fldMap.header->hasProgram != 0 ) {
        fldMap.exec = Sys_GetResource( -4 );
        fldMap.exec->s_addr = 0;
    } else {
        fldMap.exec = NULL;
    }
    placeNameRise = 0;
}

/*
================
Fld_StartMap

Starts the map: loads its data (Fld_LoadMapData), takes the leader's place from the map header
unless keepPartyPlace keeps the old one, clears the script state, the timer and the waiting
starts, sets flightView from flightViews[0], clears the flags and script variables when
newGame asks for it, sets flag 0x1EB and resets the screen record viewClip
================
*/
void Fld_StartMap( void )
{
    Fld_LoadMapData();
    if ( keepPartyPlace == 0 ) {
        gameState.partyX = fldMap.header->startX;
        gameState.partyZ = fldMap.header->startZ;
        gameState.partyDir = fldMap.header->startDir;
    }
    fldMap.scrollX = 0;
    fldMap.scrollZ = 0;
    fldMap.scrollTime = 0;
    fldMap.timerStep = 0;
    fldMap.timerEnd = 0;
    fldMap.timer = 0;
    flightLevel = 0;
    Fld_SetViewSize( fldMap.header->worldMode );
    Fld_SetCullBounds();
    flightView[0] = flightViews[flightLevel][0];
    flightView[1] = flightViews[flightLevel][1];
    flightView[2] = flightViews[flightLevel][2];
    viewZoom = 0;
    placeActor = 0;
    pendingStartCount = 0;
    scriptResult = 0;
    scriptWait = 0;
    scriptWaitActor = 0;
    partyMenuRequest = 0;
    breakSound = -1;
    fldMap.script = NULL;
    fldMap.callDepth = 0;
    fldMap.loopDepth = 0;
    if ( newGame != 0 ) {
        memset( gameFlags, 0, sizeof( gameFlags ) );
        // all 0x200 bytes of it, as Game_RestoreSave copies them (more than scriptBlock_t)
        memset( &scriptBlock, 0, 0x200 );
        returnArea = -1;
        keepPartyPlace = 0;
    }
    Game_SetFlag( 0x1EB );
    Fld_ResetAreaMove();
    hurtSound = 0x37;
    stepSound = 0;
    footprintStepSound = 0;
    encounterSound = 0;
    timerSound = 0;
    breakScriptForced = 0;
    viewClip.state = VIEWCLIP_OFF;
    viewClip.step = 0;
    encounterDelay = 2;
    viewClip.w = viewClip.wTo = gameSettings.screenW;
    viewClip.h = viewClip.hTo = gameSettings.screenH;
}

/*
================
Fld_SetupScriptTextBox

Sets up the script's text box: textBox with the panel rects of textPanelRects, its colour
textColour | 0x300, and the panel infoPanel at rect 4
================
*/
void Fld_SetupScriptTextBox( void )
{
    fldMap.textBox = &textBox;
    textBoxRects = textPanelRects;
    textPanelFlags = 0;
    textBoxColour = textColour | 0x300;
    Menu_AddPanel( &infoPanel, 0, &textPanelRects[4], PANELF_INSTANT );
}

/* ===== Script: the text helpers and the commands ===== */

/* The field script: a byte code at fldMap.script, run by Fld_RunScript through the command table
   scriptCmds (by opcode). A command returns -2 to go on, -1 to stop for this frame, or its
   opcode to run again next frame */

/*
================
Fld_ScrSkipText

Moves the script cursor past the text at it, which ends on 0, 0xFE, 0xFF or 0xFD (Shift-JIS
lead bytes take their second byte along); 1 when the text holds a 0x1B
================
*/
s32 Fld_ScrSkipText( void )
{
    s32 found;
    u8 c;

    found = 0;
    while ( *fldMap.script != 0 && *fldMap.script != 0xFE && *fldMap.script != 0xFF
            && ( c = *fldMap.script ) != 0xFD ) {
        if ( c == 0x1B ) {
            found = 1;
        }
        if ( ( c >= 0x81 && c <= 0x9F ) || ( c >= 0xE0 && c <= 0xFC ) ) {
            fldMap.script++;
        }
        fldMap.script++;
    }
    fldMap.script++;
    return found;
}

/*
================
Fld_ScrSkipMoves

Moves the script cursor past the next 0xFE or 0xFF byte
================
*/
void Fld_ScrSkipMoves( void )
{
    while ( *fldMap.script != 0xFE && *fldMap.script != 0xFF ) {
        fldMap.script++;
    }
    fldMap.script++;
}

/*
================
Fld_ScrGetActor

fldMap.actor
================
*/
s32 Fld_ScrGetActor( void )
{
    return fldMap.actor;
}

/*
================
Fld_ScrReturn

Script command, return: back to the caller on the call stack, if there is one (-2). Else the
script ends: the actor the leader touches is released, the leader's place is kept in
gameState.partyX..partyDir (when keepPartyPlace asks for it), and the first waiting script start
goes on (Fld_StartActorScript); with none, flag 0x1FE is cleared; -1
================
*/
s32 Fld_ScrReturn( void )
{
    fldActor_t *actor;
    s32 kind;
    s32 flag;
    s32 result;
    s32 i;

    if ( fldMap.callDepth != 0 ) {
        fldMap.script = scriptReturnStack[--fldMap.callDepth];
        result = SCR_NEXT;
    } else {
        if ( attractMode != 0 ) {
            Sys_ExecOpening();
        }
        fldMap.script = NULL;
        runFlags &= ~RUNF_SCRIPT;
        if ( gameState.leader->touched != 0 ) {
            Fld_GetActor( gameState.leader->touched - 1 )->held = 0;
        }
        if ( mapChange == 0 && keepPartyPlace != 0 ) {
            gameState.partyX = gameState.leader->body.x;
            gameState.partyZ = gameState.leader->body.z;
            returnArea = nextArea;
            gameState.partyDir = (s16)( gameState.player->dir / 3 );
        }
        if ( pendingStartCount != 0 ) {
            kind = pendingStartKinds[0];
            flag = pendingStartFlags[0];
            actor = pendingStartActors[0];
            for ( i = 0; i < pendingStartCount - 1; i++ ) {
                pendingStartKinds[i] = pendingStartKinds[i + 1];
                pendingStartFlags[i] = pendingStartFlags[i + 1];
                pendingStartActors[i] = pendingStartActors[i + 1];
            }
            pendingStartCount--;
            Fld_StartActorScript( kind, flag, actor );
        } else {
            Game_ClearFlag( 0x1FE );
        }
        result = SCR_YIELD;
    }
    return result;
}

/*
================
Fld_ScrCall

Script command: calls the script at the 16-bit offset after the opcode (0xFFFE: the script of
the current rectangle currentRect), returning after the offset; the call stack
scriptReturnStack keeps at most 10
================
*/
s32 Fld_ScrCall( void )
{
    if ( fldMap.callDepth >= 10 ) {
        fldMap.callDepth--;
    }
    scriptReturnStack[fldMap.callDepth++] = fldMap.script + 2;
    if ( ( fldMap.script[0] | ( fldMap.script[1] << 8 ) ) == 0xFFFE ) {
        fldMap.script =
            Fld_MapPtr( (u8 *)fldMap.base + fldMap.rectScripts[currentRect] );
    } else {
        fldMap.script = Fld_ScrTarget( fldMap.script );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrEnd

Script command: ends the script
================
*/
s32 Fld_ScrEnd( void )
{
    fldMap.script = NULL;
    fldMap.callDepth = 0;
    fldMap.loopDepth = 0;
    runFlags &= ~RUNF_SCRIPT;
    return SCR_YIELD;
}

/*
================
Fld_ScrPlaceTextBox

Script command: places the text box by the byte after it: 0 the first rect of textPanelRects (the
second while the player's draw offset anim.pos.vy is 19 or more), 1 and 2 that rect, 3 the
third, with the 16-bit flags and its x, y, w, h after it. A new height clears the text box's
lines; then the box's panel is set to the rect (flags | 0x30 while it is in state 3, else 0x20)
================
*/
s32 Fld_ScrPlaceTextBox( void )
{
    RECT *rect;
    s16 h;

    h = textBoxRects->h;
    switch ( *fldMap.script++ ) {
    case 0:
        textPanelFlags = 0;
        textBoxRects = gameState.player->anim.pos.vy >= 19 ? &textPanelRects[1]
                                                           : &textPanelRects[0];
        break;
    case 1:
    case 2:
        textPanelFlags = 0;
        textBoxRects = &textPanelRects[fldMap.script[-1] - 1];
        break;
    case 3:
        textPanelFlags = fldMap.script[0] | ( fldMap.script[1] << 8 );
        rect = &textPanelRects[fldMap.script[-1] - 1];
        textBoxRects = rect;
        rect->x = fldMap.script[2] | ( fldMap.script[3] << 8 );
        rect->y = fldMap.script[4] | ( fldMap.script[5] << 8 );
        rect->w = fldMap.script[6] | ( fldMap.script[7] << 8 );
        rect->h = fldMap.script[8] | ( fldMap.script[9] << 8 );
        fldMap.script += 10;
        break;
    }
    if ( textBoxRects->h != h ) {
        textBox.lineCount = 0;
    }
    if ( fldMap.textBox->panel.state == PANEL_OPEN ) {
        Menu_OpenPanel( &fldMap.textBox->panel, textBoxRects, textPanelFlags | 0x30 );
    } else {
        Menu_OpenPanel( &fldMap.textBox->panel, textBoxRects, textPanelFlags | 0x20 );
    }
    return SCR_YIELD;
}

/*
================
Fld_ScrCloseTextBox

Script commands 4 and 5: opens the panel of the script's text box (state 5 next), then waits
for it to close and closes the box (-1, done)
================
*/
s32 Fld_ScrCloseTextBox( s32 op )
{
    if ( op == SCR_CLOSE_TEXTBOX_WAIT ) {
        if ( Menu_IsPanelClosed( &fldMap.textBox->panel ) ) {
            Menu_CloseTextBox( fldMap.textBox );
            op = SCR_YIELD;
        }
    } else {
        Menu_ClosePanel( &fldMap.textBox->panel );
        op = SCR_CLOSE_TEXTBOX_WAIT;
    }
    return op;
}

/*
================
Fld_ScrText

Script command, the text with a choice: op 7 goes on while the text box shows it. The box's
state picks the stage: at 2 and 3 the choice panel (the text box's choicePanel, textPanelRects[3]
widened to the lines Menu_DrawTextLines draws, and the money panel while showGella is set) opens
with choice at state - 1, then up and down (0x4000, 0x8000) move choice between 1 and 2 and
0x200000 picks it (scriptResult = choice - 1; 0x80000 cancels with 2); at 4 the panels close and
the command ends (-2). Else the text starts: 7, or -2 when it is the last
================
*/
s32 Fld_ScrText( s32 op )
{
    s32 pad;
    s32 sound;

    if ( op == SCR_TEXT_WAIT ) {
        switch ( fldMap.textBox->state ) {
        case TEXTBOX_ENDED:
            // retail tests this stage as a case of its own
            break;
        case TEXTBOX_ASK_FIRST:
        case TEXTBOX_ASK_SECOND:
            if ( textBox.choice == 0 ) {
                textBox.choiceW = Menu_DrawTextLines( textBoxColour );
                textBox.choiceW = ( textBox.choiceW / 16 + ( ( textBox.choiceW % 16 ) != 0 ) ) * 16;
                textPanelRects[3].w = textBox.choiceW + 16;
                Menu_OpenPanel( &textBox.choicePanel, &textPanelRects[3], 0 );
                if ( showGella != 0 ) {
                    Menu_OpenPanel( &infoPanel, &textPanelRects[6], PANELF_INSTANT );
                }
                textBox.choice = fldMap.textBox->state - 1;
                Snd_Play( 24 );
                break;
            }
            sound = -1;
            pad = Sys_GetPadActions();
            if ( ( pad & 0x4000 ) && textBox.choice == 2 ) {
                textBox.choice = 1;
                sound = 0;
            } else if ( ( pad & 0x8000 ) && textBox.choice == 1 ) {
                textBox.choice = 2;
                sound = 0;
            }
            if ( pad & 0x200000 ) {
                sound = 1;
                scriptResult = textBox.choice - 1;
            }
            if ( pad & 0x80000 ) {
                scriptResult = 2;
                sound = 2;
            }
            if ( sound >= 0 ) {
                Snd_Play( sound );
                if ( sound != 0 ) {
                    Menu_EndText( fldMap.textBox );
                }
            }
            break;
        case TEXTBOX_DONE:
            switch ( textBox.choice ) {
            case 0:
                op = SCR_NEXT;
                break;
            case 1:
            case 2:
                Menu_ClosePanel( &textBox.choicePanel );
                if ( showGella != 0 ) {
                    Menu_ClosePanel( &infoPanel );
                }
                textBox.choice = 3;
                break;
            case 3:
                if ( Menu_IsPanelClosed( &textBox.choicePanel ) ) {
                    textBox.choice = 4;
                    op = SCR_NEXT;
                }
                break;
            }
            break;
        }
    } else {
        Menu_OpenTextBox( fldMap.textBox, (char *)fldMap.script, textBoxRects, textBoxColour );
        op = SCR_TEXT_WAIT;
        if ( Fld_ScrSkipText() ) {
            op = SCR_NEXT;
        }
    }
    return op;
}

/*
================
Fld_ScrLet

Script command: evaluates an assignment into scriptResult
================
*/
s32 Fld_ScrLet( void )
{
    scriptResult = Fld_ScrEvalSet( &fldMap.script, 1 );
    return SCR_NEXT;
}

/*
================
Fld_ScrJump

Script command: jumps to the 16-bit offset after it
================
*/
s32 Fld_ScrJump( void )
{
    fldMap.script = Fld_ScrBranch( fldMap.script, -1 );
    return SCR_NEXT;
}

/*
================
Fld_ScrBreak

Script command: jumps to the 16-bit offset after it, leaving one level of fldMap.loopDepth
================
*/
s32 Fld_ScrBreak( void )
{
    fldMap.script = Fld_ScrBranch( fldMap.script, -1 );
    if ( fldMap.loopDepth != 0 ) {
        fldMap.loopDepth--;
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrIf

Script command: if; evaluates the expression after it and jumps to the 16-bit offset after
that when it is 0
================
*/
s32 Fld_ScrIf( void )
{
    s32 value;

    value = Fld_ScrEvalSet( &fldMap.script, 0 );
    fldMap.script = Fld_ScrBranch( fldMap.script, value == 0 );
    return SCR_NEXT;
}

/*
================
Fld_ScrWhile

Script command: a loop while the condition after the opcode holds. The first pass pushes the
loop's start and end on the loop stack (at most 20); when the condition fails, the script goes
on after the loop and the level is popped
================
*/
s32 Fld_ScrWhile( void )
{
    u8 *start;
    s32 cond;

    start = fldMap.script;
    cond = Fld_ScrEvalSet( &fldMap.script, 0 );
    if ( fldMap.loopDepth == 0 || start - 1 != fldMap.loops[fldMap.loopDepth - 1].start ) {
        if ( fldMap.loopDepth >= 20 ) {
            fldMap.loopDepth--;
        }
        fldMap.loops[fldMap.loopDepth].start = start - 1;
        fldMap.loops[fldMap.loopDepth].end = Fld_ScrTarget( fldMap.script );
        fldMap.loopDepth++;
    }
    fldMap.script = Fld_ScrBranch( fldMap.script, cond == 0 );
    if ( cond == 0 && fldMap.loopDepth != 0 ) {
        fldMap.loopDepth--;
    }
    return SCR_NEXT;
}

/* ===== Script: areas and party placement ===== */

/* The map's areas (tile rectangles copied to where they are placed) and placing the party, for
   the go-to command after them */

/*
================
Fld_SelectArea

Makes area (of fldMap.areas) the current one: its tile rectangle in areaLeft, areaTop
and areaCols x areaRows, where it is placed in areaToX, areaToZ. Nothing for area < 0
================
*/
void Fld_SelectArea( s32 area )
{
    mapArea_t *rec;

    if ( area >= 0 ) {
        rec = &fldMap.areas[area];
        areaToX = rec->toX;
        areaToZ = rec->toZ;
        areaLeft = rec->x0;
        areaTop = rec->z0;
        areaCols = rec->x1 - rec->x0 + 1;
        areaRows = rec->z1 - rec->z0 + 1;
    }
}

/*
================
Fld_SaveAreaTiles

Copies the layer's tiles of the current area's rectangle (n < 0), or of where it is placed, row
by row into lzRing
================
*/
void Fld_SaveAreaTiles( s32 n )
{
    u16             *buf;
    fldLayer_t      *layer;
    s32             x;
    s32             y;
    s32             i;

    buf = (u16 *)lzRing;
    layer = gameState.player->layer;
    for ( y = 0; y < areaRows; y++ ) {
        for ( x = 0; x < areaCols; x++ ) {
            if ( n < 0 ) {
                i = ( y + areaTop ) * layer->cols + ( x + areaLeft );
            } else {
                i = ( y + areaToZ ) * layer->cols + ( x + areaToX );
            }
            *buf++ = layer->cells[i];
        }
    }
}

/*
================
Fld_RestoreAreaTiles

Puts the tiles Fld_SaveAreaTiles saved in lzRing back where area is placed, without their bit
15; nothing for area < 0
================
*/
void Fld_RestoreAreaTiles( s32 area )
{
    u16             *buf;
    fldLayer_t      *layer;
    s32             x;
    s32             y;

    if ( area >= 0 ) {
        buf = (u16 *)lzRing;
        layer = gameState.player->layer;
        for ( y = 0; y < areaRows; y++ ) {
            for ( x = 0; x < areaCols; x++ ) {
                layer->cells[( y + areaToZ ) * layer->cols + ( x + areaToX )] =
                    *buf++ & 0x7FFF;
            }
        }
    }
}

/*
================
Fld_CopyAreaTiles

Copies the layer's tiles of the current area's rectangle to where it is placed (n is not read)
================
*/
void Fld_CopyAreaTiles( s32 n )
{
    fldLayer_t      *layer;
    s32             x;
    s32             y;
    s32             from;
    s32             to;

    layer = gameState.player->layer;
    for ( y = 0; y < areaRows; y++ ) {
        for ( x = 0; x < areaCols; x++ ) {
            from = ( y + areaTop ) * layer->cols + ( x + areaLeft );
            to = ( y + areaToZ ) * layer->cols + ( x + areaToX );
            layer->cells[to] = layer->cells[from];
        }
    }
}

/*
================
Fld_ChangeArea

Moves to the area nextArea: with none (< 0) the current one currentArea is put back first
(Fld_RestoreAreaTiles, Fld_MarkActorsLeaving); then the pending Fld_MoveActorsBack of leavingArea,
if any
================
*/
void Fld_ChangeArea( void )
{
    if ( nextArea < 0 ) {
        Fld_RestoreAreaTiles( currentArea );
        Fld_MarkActorsLeaving( currentArea );
    }
    currentArea = nextArea;
    Fld_SelectArea( currentArea );
    if ( leavingArea >= 0 ) {
        Fld_MoveActorsBack( leavingArea );
        leavingArea = -1;
    }
}

/*
================
Fld_UpdateArea

Per frame: counts areaGlow down by 8 (not in a battle or while a menu is open); at the end it runs
Fld_ChangeArea, and Fld_ResetAreaMove with resetAreaMove set. Then Fld_RedrawLayers( 15 )
================
*/
void Fld_UpdateArea( void )
{
    if ( areaGlow != 0 && !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
        areaGlow -= 8;
        if ( areaGlow <= 0 ) {
            areaGlow = 0;
            Fld_ChangeArea();
            if ( resetAreaMove != 0 ) {
                Fld_ResetAreaMove();
            }
        }
    }
    Fld_RedrawLayers( 15 );
}

/*
================
Fld_GetArea

currentArea
================
*/
s32 Fld_GetArea( void )
{
    return currentArea;
}

/*
================
Fld_PlaceParty

Puts every party member at x, z, facing dir unless dir is -1 (also the player record's
direction)
================
*/
void Fld_PlaceParty( s32 x, s32 z, s32 dir )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = &gameState;
    for ( i = 0; i < partySize; i++ ) {
        id = game->party.ids[i];
        game->places[id].body.x = x;
        game->places[id].body.z = z;
        if ( dir != -1 ) {
            game->places[id].body.dir = dir * 3;
        }
    }
    if ( dir != -1 ) {
        game->player->dir = dir * 3;
    }
}

/*
================
Fld_EnterLeaderRect

Moves to the leader's rectangle (Fld_EnterRect) and sets the two layer records up for it; each
party member's place loses the second part's offset of the layer (and moves for op 0xFB and
0xFA)
================
*/
void Fld_EnterLeaderRect( s32 op )
{
    gameState_t *game = &gameState;
    fldLayer_t *rec;
    s32 id;
    s32 i;

    rec = fldLayers;
    currentRect = Fld_EnterRect( gameState.leader->body.x, gameState.leader->body.z );
    for ( i = 0; i < 2; i++, rec++ ) {
        Fld_SetupLayer( rec, i, currentRect );
    }
    for ( i = 0; i < partySize; i++ ) {
        id = game->party.ids[i];
        game->places[id].body.x -= gameState.player->layer->srcX;
        game->places[id].body.z -= gameState.player->layer->srcY;
        if ( op == 0xFB ) {
            game->places[id].body.x -= 16;
        }
        if ( op == 0xFA ) {
            game->places[id].body.x += 16;
            game->places[id].body.z -= 8;
        }
    }
    for ( rec = fldLayers, i = 0; i < 2; i++, rec++ ) {
        Fld_PlaceLayer( rec );
    }
}

/* ===== Script: the commands (continued) ===== */

/*
================
Fld_ScrGoTo

Script command, go to a place: kind, x, z (16-bit; 0xFFFE keeps the leader's, from the place
kept in gameState.partyX) and a direction byte (-2 keeps the leader's). Kinds below 0x80
change the map (Fld_SetMap); the others place the party on this map (Fld_PlaceParty),
taking the kept area back when the place is the leader's. 0xFD and 0xFE then enter the area
in the byte after it, 0xFC marks the area in the byte after it; 0 for x and z only does that
================
*/
s32 Fld_ScrGoTo( void )
{
    gameState_t *game;
    s32 kept;
    s32 redraw;
    s32 x;
    s32 z;
    s32 dir;
    s32 kind;

    kept = 0;
    game = &gameState;
    dir = (s8)fldMap.script[5];
    kind = fldMap.script[0];
    x = fldMap.script[1] | ( fldMap.script[2] << 8 );
    z = fldMap.script[3] | ( fldMap.script[4] << 8 );
    fldMap.script += 6;
    if ( x == 0xFFFE ) {
        kept = 1;
        x = gameState.partyX + gameState.player->layer->srcX;
    }
    if ( z == 0xFFFE ) {
        kept = 1;
        z = gameState.partyZ + gameState.player->layer->srcY;
    }
    if ( dir == -2 ) {
        dir = gameState.partyDir;
        kept = 1;
    }
    if ( x | z ) {
        if ( kind < 0x80 || kind == 0xFF || kind == 0xFA || kind == 0xFB ) {
            keepPartyPlace = 1;
        }
        if ( kind < 0x80 ) {
            placeNameRise = 1;
            fldMap.scrollTime = -1;
            game->partyX = x;
            game->partyZ = z;
            game->partyDir = dir;
            returnArea = -1;
            Fld_SetMap( kind );
            mapChange = -1;
            mapChangeFlags = MAPCHGF_SET | MAPCHGF_LOAD;
        } else {
            encounterDelay = 2;
            redraw = 1;
            if ( kept ) {
                if ( returnArea >= 0 ) {
                    if ( currentArea >= 0 ) {
                        Fld_RestoreAreaTiles( currentArea );
                        Fld_MarkActorsLeaving( currentArea );
                        Fld_MoveActorsBack( leavingArea );
                        Fld_ResetActors();
                        leavingArea = -1;
                    } else {
                        Fld_ResetActors();
                    }
                    areaGlow = 1;
                    nextArea = returnArea;
                    redraw = 0;
                    Fld_SelectArea( nextArea );
                    Fld_SaveAreaTiles( nextArea );
                    Fld_MoveActorsToArea( nextArea, 1 );
                    Fld_CopyAreaTiles( nextArea );
                } else if ( currentArea >= 0 ) {
                    areaGlow = 0x80;
                    nextArea = -1;
                    Fld_MarkActorsLeaving( currentArea );
                }
            }
            if ( kept && gameState.player->lift.actor != 0 ) {
                gameState.player->lift.actor = 0;
            }
            Fld_ClearEffects( 1 );
            Fld_PlaceParty( x, z, dir );
            Fld_EnterLeaderRect( kind );
            if ( redraw ) {
                Fld_ResetActors();
            }
        }
    }
    if ( game->leader->touched != 0 ) {
        Fld_GetActor( game->leader->touched - 1 )->held = 0;
    }
    if ( kind == 0xFD || kind == 0xFE ) {
        if ( areaGlow != 0 ) {
            Fld_ChangeArea();
        }
        areaGlow = ( x | z ) ? 1 : 0x80;
        nextArea = (s8)*fldMap.script++;
        Fld_SelectArea( nextArea );
        if ( nextArea < 0 ) {
            Fld_MarkActorsLeaving( currentArea );
        } else {
            if ( kind == 0xFD ) {
                resetAreaMove = 1;
            }
            if ( currentArea < 0 ) {
                Fld_SaveAreaTiles( nextArea );
                Fld_MoveActorsToArea( nextArea, 1 );
                Fld_CopyAreaTiles( nextArea );
            } else {
                Fld_ClearEffects( 1 );
                Fld_MarkActorsLeaving( currentArea );
                Fld_MoveActorsToArea( nextArea, 1 );
                Fld_CopyAreaTiles( nextArea );
                Fld_SelectArea( currentArea );
            }
        }
    }
    if ( kind == 0xFC ) {
        nextArea = (s8)*fldMap.script++;
        Fld_SelectArea( nextArea );
        Fld_MoveActorsToArea( nextArea, 0 );
        Fld_CopyAreaTiles( nextArea );
        nextArea = -1;
    }
    Fld_RedrawLayers( 15 );
    return SCR_NEXT;
}

/*
================
func_8004D5E0

With arg0 set, clears scriptWait and returns -2; else 0
================
*/
s32 func_8004D5E0( s32 arg0 )
{
    if ( arg0 != 0 ) {
        scriptWait = 0;
        return -2;
    }
    return 0;
}

/*
================
Fld_ScrWait

Script command, wait (scriptWait holds what for): first the 16-bit kind after it, with an
actor id (as Fld_ScrBreakActor reads it, 0 none) for kinds -4, -7, -13 and -14 (scriptWaitActor);
then each frame until the wait is over (-2, or -1 for none): -1 the screen fade (Gfx_IsFading) and
-2 the leader's actor (unless its flag 0x100 is set) move on to 1; -3..-18 wait for a script
counter, an actor's animation or move, the party, the tiles, the leader, the screen, the
target place, partyMenuRequest or the sound; a positive kind counts frames down
================
*/
s32 Fld_ScrWait( s32 op )
{
    s16 id;
    s32 result;
    s32 timed;

    if ( scriptWait != 0 ) {
        if ( scriptWait == -1 ) {
            if ( !Gfx_IsFading() ) {
                scriptWait = 1;
            }
            result = op;
        } else if ( scriptWait == -2 ) {
            if ( !( gameState.leader->body.flags & BODYF_SCRIPTED ) && !Fld_IsActorMoving( -1 ) ) {
                scriptWait = 1;
            }
            result = op;
        } else {
            timed = 0;
            if ( scriptWait == -3 ) {
                result = fldMap.scrollTime == 0;
            } else if ( scriptWait == -4 ) {
                result = Fld_IsActorAnimDone( scriptWaitActor );
            } else if ( scriptWait == -6 ) {
                result = areaGlow == 0;
            } else if ( scriptWait == -7 || scriptWait == -14 ) {
                if ( scriptWaitActor != 0 ) {
                    result = Fld_IsActorTintDone( scriptWaitActor );
                } else {
                    result = Fld_IsPartyTintDone( &gameState );
                }
            } else if ( scriptWait == -8 ) {
                result = Fld_IsTileAnimRunning() == 0;
            } else if ( scriptWait == -9 ) {
                result = !( gameState.leader->body.flags & BODYF_SCRIPTED );
            } else if ( scriptWait == -13 ) {
                result = Fld_IsActorMoving( scriptWaitActor ) == 0;
            } else if ( scriptWait == -15 ) {
                result = viewClip.state != VIEWCLIP_STEP;
            } else if ( scriptWait == -16 ) {
                result = ( moveTarget.toX | moveTarget.toZ ) == 0;
            } else if ( scriptWait == -17 ) {
                result = partyMenuRequest == 0;
            } else if ( scriptWait == -18 ) {
                result = Snd_GetXaState() >= 4;
            } else {
                scriptWait -= frameStep;
                timed = 1;
                if ( scriptWait <= 0 ) {
                    scriptWait = 0;
                    result = SCR_YIELD;
                } else {
                    result = op;
                }
            }
            if ( !timed ) {
                if ( result ) {
                    scriptWait = 0;
                    result = SCR_NEXT;
                } else {
                    result = op;
                }
            }
        }
    } else {
        scriptWait = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        if ( scriptWait == -4 || scriptWait == -7 || scriptWait == -14 || scriptWait == -13 ) {
            id = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            if ( id == 0 ) {
                scriptWaitActor = 0;
            } else if ( id == -1 ) {
                scriptWaitActor = Fld_ScrGetActor();
            } else {
                if ( id < 0 ) {
                    id = ( &scriptBlock.vars[20] )[id].n;
                }
                scriptWaitActor = Fld_FindActor( id, BODYF_SHOWN );
            }
        }
        if ( scriptWait == 0 ) {
            result = SCR_YIELD;
        } else {
            result = op;
        }
    }
    return result;
}

/*
================
Fld_ScrShowActor

Script command op (0xF or 0x10) on the 16-bit id after it: 1000 frees the fldEffects records
of kind 0x10; 0 sets (0xF) or clears (0x10) the leader's flag 1; else the actor (-1
Fld_ScrGetActor's, a negative id a script variable, else the Fld_FindActor actor of that kind,
-id when there is none) gets Fld_ShowActor (0xF) or Fld_HideActor (0x10)
================
*/
s32 Fld_ScrShowActor( s32 op )
{
    s16 id;
    s16 index;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( id == 1000 ) {
        Fld_FreeEffects( FLDFX_HANPAN );
        return SCR_NEXT;
    }
    if ( id == 0 ) {
        if ( op == SCR_SHOW_ACTOR ) {
            gameState.leader->body.flags |= BODYF_IN_VIEW;
        } else if ( op == SCR_HIDE_ACTOR ) {
            gameState.leader->body.flags &= ~BODYF_IN_VIEW;
        }
        return SCR_NEXT;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
    } else {
        if ( id < 0 ) {
            id = ( &scriptBlock.vars[20] )[id].n;
        }
        if ( op == SCR_SHOW_ACTOR ) {
            index = Fld_FindActor( id, 0 );
        } else if ( op == SCR_HIDE_ACTOR ) {
            index = Fld_FindActor( id, BODYF_SHOWN );
        }
        if ( index < 0 ) {
            index = -id;
        }
    }
    if ( op == SCR_SHOW_ACTOR ) {
        Fld_ShowActor( index, BODYF_SHOWN );
    } else if ( op == SCR_HIDE_ACTOR ) {
        Fld_HideActor( index, BODYF_IN_AREA | BODYF_UNDER_AREA | BODYF_LEAVING_AREA | BODYF_TESTED
                                  | BODYF_SCRIPTED | BODYF_SHOWN );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrPlaceActors

Script command, place actors: a 16-bit id, x, z, a direction and a layer byte, a 16-bit value
and a state byte, each kept unless -1. Id 0 places every party member (their gameState.places
records; the layer also picks the player's fldLayers record, x and z are taken relative to
it); else the actors of kind id (-1 Fld_ScrGetActor's, a negative one a script variable) start
there (Fld_PlaceActor). x, z -2 are the leader's (z -3 16 nearer), -4 the actor of kind 2's
while worldMode bit 0 is set
================
*/
s32 Fld_ScrPlaceActors( void )
{
    fldActor_t *actor;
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

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    x = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    z = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    dir = (s8)*fldMap.script++;
    layer = (s8)*fldMap.script++;
    n = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    state = (s8)*fldMap.script++;
    if ( id == 0 ) {
        for ( i = 0; i < partySize; i++ ) {
            c = gameState.party.ids[i];
            if ( layer != -1 ) {
                gameState.places[c].body.layer = layer;
                gameState.player->layer = &fldLayers[layer / 2];
            }
            if ( n != -1 ) {
                gameState.places[c].body.speed = n;
            }
            if ( x != -1 ) {
                gameState.places[c].body.x = x - gameState.player->layer->srcX;
            }
            if ( z != -1 ) {
                gameState.places[c].body.z = z - gameState.player->layer->srcY;
            }
            if ( dir != -1 ) {
                gameState.places[c].body.dir = gameState.player->dir = dir * 3 % 24;
            }
        }
        return SCR_NEXT;
    }
    if ( worldMode & 1 ) {
        c = Fld_FindVehicle( 2 );
        if ( c != 0 ) {
            actor = Fld_GetActor( c - 1 );
            if ( x == -4 ) {
                x = actor->body.x;
            }
            if ( z == -4 ) {
                z = actor->body.z;
            }
        }
    }
    if ( x == -2 ) {
        x = gameState.leader->body.x;
    }
    if ( z == -2 ) {
        z = gameState.leader->body.z;
    }
    if ( z == -3 ) {
        z = gameState.leader->body.z - 16;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
        Fld_PlaceActor( index, x, z, dir, layer, n, state );
        return SCR_NEXT;
    }
    if ( id < 0 ) {
        id = ( &scriptBlock.vars[20] )[id].n;
    }
    actor = Fld_GetActor( 0 );
    for ( i = 0; i < actorCount; i++, actor++ ) {
        if ( actor->def->kind == id ) {
            Fld_PlaceActor( i, x, z, dir, layer, n, state );
        }
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrAnimate

Script command: the 16-bit id after it, a 16-bit animation and a byte n. Id 0 is the party,
for which the animation picks an action of fld_player (0..8; 5, 7 and 8 take n); else the actor
(-1 Fld_ScrGetActor's, a negative id a script variable, else the Fld_FindActor actor of that
kind with mask 2) starts the animation (-1 and -2: its definition's anim and altAnim) with n,
unless its flag 0x80000000 is set
================
*/
s32 Fld_ScrAnimate( void )
{
    s16 id;
    s16 index;
    s16 anim;
    u8 n;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    anim = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    n = *fldMap.script++;
    if ( id == 0 ) {
        if ( anim == 0 ) {
            Fld_StopPlayerActs( &gameState );
        }
        if ( anim == 1 ) {
            Fld_KnockBack( &gameState, 0, 0, 1 );
        }
        if ( anim == 2 ) {
            Fld_StartFall( &gameState );
        }
        if ( anim == 3 ) {
            Fld_StartDrop( &gameState );
        }
        if ( anim == 4 ) {
            Fld_KnockBack( &gameState, 0, 0, -1 );
        }
        if ( anim == 5 ) {
            Fld_SetMode( &gameState, n );
        }
        if ( anim == 6 ) {
            Fld_StartBounce( &gameState );
        }
        if ( anim == 7 ) {
            Fld_StartStrips( &gameState, n );
        }
        if ( anim == 8 ) {
            Fld_StartJump( &gameState, 0, 0, n * 16 );
        }
        return SCR_NEXT;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
    } else {
        if ( id < 0 ) {
            id = ( &scriptBlock.vars[20] )[id].n;
        }
        index = Fld_FindActor( id, BODYF_SHOWN );
    }
    if ( !( Fld_GetActor( index )->flags & ACTF_LOOSE ) ) {
        if ( anim == -1 ) {
            anim = Fld_GetActor( index )->def->anim;
        } else if ( anim == -2 ) {
            anim = Fld_GetActor( index )->def->altAnim;
        }
        Fld_StartActorAnim( index, anim, n );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrMoves

Script command: gives the byte script after the 16-bit id to an actor (-1 Fld_ScrGetActor's, a
negative id a script variable, else the Fld_FindActor actor of that kind with mask 2), or for
id 0 to the leader through fldLeaderMove: leading 0xFD bytes toggle the leader's BODYF_SOLID,
an 0xF0 pair sets the player's mode.state, and the first step's frames and direction are taken
================
*/
s32 Fld_ScrMoves( void )
{
    fldPlace_t *leader;
    fldLeaderMove_t *walk;
    fldPlayer_t *player;
    s16 id;
    s16 index;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( id == 0 ) {
        leader = gameState.leader;
        walk = gameState.leaderMove;
        player = gameState.player;
        leader->body.flags = ( leader->body.flags & ~BODYF_SOLID ) | BODYF_SCRIPTED;
        walk->script = walk->step = fldMap.script;
        while ( *walk->step == 0xFD ) {
            leader->body.flags ^= BODYF_SOLID;
            walk->step++;
        }
        if ( walk->step[0] == 0xF0 ) {
            player->mode.state = walk->step[1];
            walk->step += 2;
        }
        walk->frames = walk->step[1];
        if ( walk->step[0] & 0x80 ) {
            leader->body.facing = ( ( walk->step[0] >> 4 ) & 7 ) * 3;
        } else {
            leader->body.facing = -1;
        }
    } else {
        if ( id == -1 ) {
            index = Fld_ScrGetActor();
        } else {
            if ( id < 0 ) {
                id = ( &scriptBlock.vars[20] )[id].n;
            }
            index = Fld_FindActor( id, BODYF_SHOWN );
        }
        Fld_StartActorMoves( index, fldMap.script );
    }
    Fld_ScrSkipMoves();
    return SCR_NEXT;
}

/*
================
Fld_ScrScreen

Script command, screen effects, by the signed sub-op byte after it: 0 and 1 a fade
(Gfx_StartFade), -1 a colour fade from eight bytes (Gfx_SetFade), -3 three 16-bit values to
fldMap.scrollX..scrollTime, -5 the x and y shake on or off, -10 the view's move and -11 its turn
(three signed bytes; all 0 resets the view), -12 the colour fade mapTint (a target colour,
16-bit frames and a byte; 0 frames sets it at once), -15 the viewClip record
================
*/
s32 Fld_ScrScreen( void )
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

    op = (s8)*fldMap.script++;
    switch ( op ) {
    case 0:
    case 1:
        Gfx_StartFade( op );
        break;
    case -1:
        fromR = *fldMap.script++;
        fromG = *fldMap.script++;
        fromB = *fldMap.script++;
        toR = *fldMap.script++;
        toG = *fldMap.script++;
        toB = *fldMap.script++;
        arg6 = *fldMap.script++;
        arg7 = *fldMap.script++;
        Gfx_SetFade( fromR, fromG, fromB, toR, toG, toB, arg6, arg7 );
        break;
    case -3:
        fldMap.scrollX = (s16)( fldMap.script[0] | ( fldMap.script[1] << 8 ) );
        fldMap.script += 2;
        fldMap.scrollZ = (s16)( fldMap.script[0] | ( fldMap.script[1] << 8 ) );
        fldMap.script += 2;
        fldMap.scrollTime = (s16)( fldMap.script[0] | ( fldMap.script[1] << 8 ) );
        fldMap.script += 2;
        fldMap.scrollSumX = 0;
        fldMap.scrollSumZ = 0;
        break;
    case -5:
        x = *fldMap.script++;
        y = *fldMap.script++;
        if ( x != 0 ) {
            viewMotion.shakeX.half.start = 3;
        } else {
            viewMotion.shakeX.half.start = 0;
            viewMotion.shakeX.half.step = 1;
        }
        if ( y != 0 ) {
            viewMotion.shakeY.half.start = 3;
        } else {
            viewMotion.shakeY.half.start = 0;
            viewMotion.shakeY.half.step = 1;
        }
        Fld_RedrawLayers( 48 );
        break;
    case -10:
        x = (s8)*fldMap.script++;
        y = (s8)*fldMap.script++;
        z = (s8)*fldMap.script++;
        if ( x != 0 ) {
            viewMotion.move.vx = x;
        } else {
            viewMotion.move.vx = 0;
        }
        if ( y != 0 ) {
            viewMotion.move.vy = y;
        } else {
            viewMotion.move.vy = 0;
        }
        if ( z != 0 ) {
            viewMotion.move.vz = z;
        } else {
            viewMotion.move.vz = 0;
        }
        if ( viewMotion.move.vx == 0 && viewMotion.move.vy == 0 && viewMotion.move.vz == 0 ) {
            Gfx_ResetViewMove( &fldView );
            Fld_RedrawLayers( 60 );
        }
        break;
    case -11:
        x = (s8)*fldMap.script++;
        y = (s8)*fldMap.script++;
        z = (s8)*fldMap.script++;
        if ( x != 0 ) {
            viewMotion.turn.vx = x;
        } else {
            viewMotion.turn.vx = 0;
        }
        if ( y != 0 ) {
            viewMotion.turn.vy = y;
        } else {
            viewMotion.turn.vy = 0;
        }
        if ( z != 0 ) {
            viewMotion.turn.vz = z;
        } else {
            viewMotion.turn.vz = 0;
        }
        if ( viewMotion.turn.vx == 0 && viewMotion.turn.vy == 0 && viewMotion.turn.vz == 0 ) {
            Gfx_ResetViewTurn( &fldView );
            Fld_RedrawLayers( 60 );
        }
        break;
    case -12:
        mapTint.rTo = r = *fldMap.script++;
        mapTint.gTo = g = *fldMap.script++;
        mapTint.bTo = b = *fldMap.script++;
        mapTint.frames = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        mapTint.step = *fldMap.script++;
        if ( mapTint.frames != 0 ) {
            mapTint.on = 1;
        } else {
            mapTint.on = 0;
            mapTint.r = r;
            mapTint.g = g;
            mapTint.b = b;
            Fld_RedrawLayers( 3 );
        }
        break;
    case -15:
        viewClip.wTo = n = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        viewClip.hTo = m = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        viewClip.step = (s8)*fldMap.script++;
        if ( viewClip.step > 0 ) {
            viewClip.state = VIEWCLIP_STEP;
        } else if ( viewClip.step < 0 ) {
            viewClip.state = VIEWCLIP_OFF;
        } else {
            viewClip.state = VIEWCLIP_HELD;
            viewClip.w = n;
            viewClip.h = m;
        }
        break;
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrEncounter

Script command: starts a battle, Fld_SetEncounter with the backdrop (a signed byte), the battle (16
bits), the wipe's mode (a byte) and the music (24 bits) after it, unless areaGlow is set or
Fld_GetArea has one; scriptResult tells whether it ran
================
*/
s32 Fld_ScrEncounter( void )
{
    s16 kind;
    s32 a;
    s32 b;
    s32 c;

    kind = (s8)*fldMap.script++;
    a = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    b = *fldMap.script++;
    c = fldMap.script[0] | ( fldMap.script[1] << 8 ) | ( fldMap.script[2] << 16 );
    fldMap.script += 3;
    if ( areaGlow == 0 && Fld_GetArea() < 0 ) {
        Fld_SetEncounter( kind, a, b, c, 0 );
        scriptResult = 1;
    } else {
        scriptResult = 0;
    }
    return SCR_YIELD;
}

/*
================
Fld_ScrOpenMenu

Script command: opens menu screen kind (MSCREEN_*, the signed byte after it; when it is negative,
partyMenuRequest is set instead, for the party menu). The Magic Guild and the save screen take a
byte, the name entry a byte and a script variable, the shop an item list ended by 0xFF (into
menuListIds, one each). The two card screens go to Menu_EnterOverlayScreen, the others to
Menu_EnterScreen
================
*/
s32 Fld_ScrOpenMenu( void )
{
    s16 kind;
    u8 a;
    u8 b;
    u8 id;
    s32 i;

    a = 0;
    kind = (s8)*fldMap.script++;
    scriptScreen = kind;
    b = 0;
    if ( kind < 0 ) {
        partyMenuRequest = 1;
        return SCR_YIELD;
    }
    switch ( kind ) {
    case MSCREEN_CARD_FILES:
    case MSCREEN_SHOP_SELL:
    case MSCREEN_ICON_EDITOR:
    case MSCREEN_WINDOW_EDITOR:
    case MSCREEN_ARM_UPGRADE:
    case MSCREEN_RELOAD:
        break;
    case MSCREEN_MAGIC_GUILD:
    case MSCREEN_CARD_SAVE:
        a = *fldMap.script++;
        break;
    case MSCREEN_NAME:
        a = *fldMap.script++;
        b = scriptBlock.vars[*fldMap.script++].n;
        break;
    case MSCREEN_SHOP_BUY:
        menuListLen = 0;
        for ( i = 0; ( id = *fldMap.script++ ) != 0xFF; i++ ) {
            menuListIds[i] = id;
            menuListCounts[i] = 1;
            menuListLen++;
        }
        menuListCounts[i] = 0;
        break;
    }
    if ( scriptScreen == MSCREEN_CARD_FILES || scriptScreen == MSCREEN_CARD_SAVE ) {
        Menu_EnterOverlayScreen( scriptScreen, a, b );
    } else {
        Menu_EnterScreen( scriptScreen, a, b );
    }
    return SCR_YIELD;
}

/*
================
Fld_ScrMapProgram

Script command: Fld_CallMapProgram with the signed byte after it, unless 0 (invented name, R7)
================
*/
s32 Fld_ScrMapProgram( void )
{
    s32 n;

    n = (s8)*fldMap.script++;
    if ( n != 0 ) {
        Fld_CallMapProgram( n );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrCallCode

Script command: calls the code at the 32-bit address after it, with the actor count and the
address in mapIface; the result goes to scriptResult. Then the setup the
called code asked for in mapIface.requests (Fld_DoMapRequests)
================
*/
s32 Fld_ScrCallCode( void )
{
    u32 addr;

    mapIface.actorCount = actorCount;
    addr = fldMap.script[0] | ( fldMap.script[1] << 8 ) | ( fldMap.script[2] << 16 )
         | ( fldMap.script[3] << 24 );
    fldMap.script += 4;
    mapIface.code = addr;
    scriptResult = ( (s32 (*)( void ))addr )();
    if ( mapIface.requests != 0 ) {
        Fld_DoMapRequests( mapIface.requests );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrTint

Script command op (0x19 sets the flag): the 16-bit id after it and a signed mode byte, which
-1 follows with three colour bytes. Id 0 is the party (Fld_SetPartyTint), -1 Fld_ScrGetActor's
actor, a negative one a script variable, else the Fld_FindActor actor of that kind with mask 2
(Fld_SetActorTint)
================
*/
s32 Fld_ScrTint( s32 op )
{
    s16 id;
    s16 index;
    s16 mode;
    u8 r;
    u8 g;
    u8 b;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    mode = (s8)*fldMap.script++;
    // r, g and b are left unset for the other modes, which do not read them
    if ( mode == -1 ) {
        r = *fldMap.script++;
        g = *fldMap.script++;
        b = *fldMap.script++;
    }
    if ( id == 0 ) {
        Fld_SetPartyTint( &gameState, mode, op == SCR_TINT_SET, r, g, b );
        return SCR_NEXT;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
    } else {
        if ( id < 0 ) {
            id = ( &scriptBlock.vars[20] )[id].n;
        }
        index = Fld_FindActor( id, BODYF_SHOWN );
    }
    Fld_SetActorTint( index, mode, op == SCR_TINT_SET, r, g, b );
    return SCR_NEXT;
}

/*
================
Fld_ScrTiles

Script command, by the byte after it: 0xFF copies map tiles (pairs of 16-bit destination and
source tiles for Fld_CopyTile, ended by 0xFFFF); 0xFE loads images (16-bit resource ids past
206, ended by 0xFFFF, each with the rect of its plain pixels and the rect of the LZSS data that
follows them); else it is a state for Fld_SetTileAnim with each byte after it, ended by 0xFF
================
*/
s32 Fld_ScrTiles( void )
{
    RECT rect;
    u16 *image;
    s32 src;
    // RULE-EXCEPTION: R30, one id for the destination tile, the image and the animated tile:
    // retail holds all three in $a0 and copies the tile to $a1 for Fld_CopyTile; a local of its
    // own is built in $a1 directly
    s32 id;
    s32 mode;

    mode = *fldMap.script++;
    if ( mode == 0xFF ) {
        while ( 1 ) {
            id = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            if ( id == 0xFFFF ) {
                break;
            }
            src = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            // RULE-EXCEPTION: R25, no parameter list in scope: id and src go unextended
            // (gfx_vram.h)
            Fld_CopyTile( gameState.player->layer, id, src );
        }
    } else if ( mode == 0xFE ) {
        while ( 1 ) {
            id = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            if ( id == 0xFFFF ) {
                break;
            }
            image = Sys_GetResource( id + 206 );
            rect.x = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.y = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.w = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.h = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            LoadImage( &rect, (u_long *)image );
            image += rect.w * rect.h;
            rect.x = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.y = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.w = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.h = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            Sys_LzLoadImage( &rect, (u8 *)image );
        }
    } else {
        while ( ( id = *fldMap.script++ ) != 0xFF ) {
            Fld_SetTileAnim( id, mode );
        }
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrMoveActor

Script command: the 16-bit id after it, a signed mode byte and four 16-bit values (a place x, z
unless -1, and a speed); id 0 sets them on the party (Fld_SetPartyScale), -1 on Fld_ScrGetActor's
actor, a negative one names a script variable, else the Fld_FindActor actor of that kind with
mask 2 (Fld_SetActorScale)
================
*/
s32 Fld_ScrMoveActor( void )
{
    s16 id;
    s16 index;
    s16 mode;
    s16 x;
    s16 z;
    s16 vx;
    s16 vz;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    mode = (s8)*fldMap.script++;
    x = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    z = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    vx = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    vz = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( id == 0 ) {
        Fld_SetPartyScale( &gameState, mode, x, z, vx, vz );
        return SCR_NEXT;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
    } else {
        if ( id < 0 ) {
            id = ( &scriptBlock.vars[20] )[id].n;
        }
        index = Fld_FindActor( id, BODYF_SHOWN );
    }
    Fld_SetActorScale( index, mode, x, z, vx, vz );
    return SCR_NEXT;
}

/*
================
Fld_ScrBreakActor

Script command: Fld_BreakActor of the given kind (the byte) on an actor: the 16-bit id after the
command, -1 for Fld_ScrGetActor's actor, a negative one for a script variable; then the
Fld_FindActor actor of that kind with mask 2. Nothing for id 0 (invented
name, R7)
================
*/
s32 Fld_ScrBreakActor( void )
{
    fldActor_t *actor;
    s16 id;
    s16 index;
    u8 kind;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    kind = *fldMap.script++;
    if ( id != 0 ) {
        if ( id == -1 ) {
            index = Fld_ScrGetActor();
        } else {
            if ( id < 0 ) {
                // counted back from the end of the 20 variables; retail folds the 20 into the
                // base address, which vars[id + 20] does not give
                id = ( &scriptBlock.vars[20] )[id].n;
            }
            index = Fld_FindActor( id, BODYF_SHOWN );
        }
        actor = Fld_GetActor( index );
        Fld_BreakActor( &actor->body, actor, kind );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrSetTarget

Script command: the 16-bit id, x and z after it. Sets flags 0x1100 on the leader (id 0) or on
an actor (-1 Fld_ScrGetActor's, a negative id a script variable, else the Fld_FindActor actor of
that kind with mask 2), which also gets state 2; x and z (-1: the actor's, -2: the leader's)
go to the target place moveTarget, whose timer is cleared.
Each arm stores the target place itself: one store sequence after the if leaves the five stores
and the return value in one block, where sched1 puts v0 = -2 first; per arm, jump2 merges the
two identical tails after sched1 (US and EU exact)
================
*/
s32 Fld_ScrSetTarget( void )
{
    fldActor_t *actor;
    s16 id;
    s16 index;
    s16 x;
    s16 z;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    x = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    z = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( id == 0 ) {
        gameState.leader->body.flags |= BODYF_SCRIPTED | BODYF_TO_TARGET;
        moveTarget.x = x;
        moveTarget.toX = x;
        moveTarget.z = z;
        moveTarget.toZ = z;
        moveTarget.turnTime = 0;
    } else {
        if ( id == -1 ) {
            index = Fld_ScrGetActor();
        } else {
            if ( id < 0 ) {
                id = ( &scriptBlock.vars[20] )[id].n;
            }
            index = Fld_FindActor( id, BODYF_SHOWN );
        }
        actor = Fld_GetActor( index );
        actor->state = 2;
        actor->body.flags |= BODYF_SCRIPTED | BODYF_TO_TARGET;
        if ( x == -1 ) {
            x = actor->body.x;
        }
        if ( z == -1 ) {
            z = actor->body.z;
        }
        if ( x == -2 ) {
            x = gameState.leader->body.x;
        }
        if ( z == -2 ) {
            z = gameState.leader->body.z;
        }
        moveTarget.x = x;
        moveTarget.toX = x;
        moveTarget.z = z;
        moveTarget.toZ = z;
        moveTarget.turnTime = 0;
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrWindow

Script command on the second layer's windows (fldWindows, bits 16 and 17 of fldLayers[1]):
a mode byte and a 16-bit value. Mode 1 or 2 opens window mode - 1 at the place and size after
it (-1, -2 close it); the layer is drawn with them while one is open (scriptWindows). Mode 0
opens the next free window on the actor of that kind, when the map allows it (header->windows)
================
*/
s32 Fld_ScrWindow( void )
{
    fldActor_t *actor;
    fldWindow_t *win;
    s16 id;
    s16 mode;
    s32 i;

    mode = (s8)*fldMap.script++;
    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( mode != 0 ) {
        win = &fldWindows[ABS( mode ) - 1];
        win->tileX = id;
        win->tileZ = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        win->w = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        win->h = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        win->x = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        win->y = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        if ( mode == 1 ) {
            fldLayers[1].flags |= LAYERF_WINDOW0;
        }
        if ( mode == -1 ) {
            fldLayers[1].flags &= ~LAYERF_WINDOW0;
        }
        if ( mode == 2 ) {
            fldLayers[1].flags |= LAYERF_WINDOW1;
        }
        if ( mode == -2 ) {
            fldLayers[1].flags &= ~LAYERF_WINDOW1;
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            fldLayers[1].flags |= LAYERF_DRAWN;
        } else {
            fldLayers[1].flags &= ~LAYERF_DRAWN;
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            scriptWindows = 1;
            Fld_RedrawWindows( &fldLayers[1] );
        } else {
            scriptWindows = 0;
        }
    } else {
        if ( fldMap.header->windows != 0 ) {
            actor = Fld_GetActor( Fld_FindActor( id, 0 ) );
            i = ( fldLayers[1].flags >> 16 ) & 1;
            win = &fldWindows[i];
            win->tileX = actor->body.x / 16 - win->w / 2;
            win->tileZ = actor->body.z / 16 - win->h / 2;
            fldLayers[1].flags |= LAYERF_DRAWN;
            switch ( i ) {
            case 0:
                fldLayers[1].flags |= LAYERF_WINDOW0;
                actor->body.flags |= BODYF_HAS_WINDOW0;
                break;
            case 1:
                fldLayers[1].flags |= LAYERF_WINDOW1;
                actor->body.flags |= BODYF_HAS_WINDOW1;
                break;
            }
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            Fld_RedrawWindows( &fldLayers[1] );
        }
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrTimer

Script command: starts the on-screen timer fldMap.timer (frames) at the minutes and
seconds after it, towards the minutes and seconds after those (timerEnd), counting up (timerStep
1, to the end of that second) or down (-1); the fifth value hides the tenths. Equal times
close the timer's panel
================
*/
s32 Fld_ScrTimer( void )
{
    s16 minutes;
    s16 seconds;
    s16 endMinutes;
    s16 endSeconds;
    s16 noTenths;
    s32 start;
    s32 end;

    minutes = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    seconds = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    endMinutes = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    endSeconds = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    noTenths = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    start = minutes * 3600 + seconds * 60;
    end = endMinutes * 3600 + endSeconds * 60;
    fldMap.timer = start;
    fldMap.timerEnd = end;
    fldMap.timerScript = noTenths;
    if ( start == end ) {
        fldMap.timerStep = 0;
        Menu_ClosePanel( &infoPanel );
    } else {
        if ( start < end ) {
            fldMap.timerStep = 1;
            fldMap.timerEnd = end + 59;
        }
        if ( fldMap.timerEnd < start ) {
            fldMap.timerStep = -1;
            // BUG (decision V): retail reloads timerEnd and stores it back unchanged here (lw, sw);
            // the statement that compiled to it is unknown (the up branch adds 59 to the end).
            // Not setVector or another SDK macro: retail stores only this one word, not the
            // words around it. EU (cdk) is exact with this line and 15 words off without it,
            // and `= end` is 3 words off in US and 9 in EU (lane 77): the original had a
            // statement here that stores timerEnd unchanged; its spelling is open
            // RULE-EXCEPTION: R17, decision V: EU proves a statement here; its spelling is open
            fldMap.timerEnd = fldMap.timerEnd;
        }
        if ( noTenths ) {
            Menu_OpenPanel( &infoPanel, &textPanelRects[4], PANELF_INSTANT );
        } else {
            Menu_OpenPanel( &infoPanel, &textPanelRects[5], PANELF_INSTANT );
        }
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrSound

Script command: the 24-bit id after it: with bit 23 set, kept (without that bit) in
breakSound; with bit 12, Snd_SetupSfxTables with its low 12 bits; else played with Snd_Play
================
*/
s32 Fld_ScrSound( void )
{
    s32 id;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 ) | ( fldMap.script[2] << 16 );
    fldMap.script += 3;
    if ( id & 0x800000 ) {
        id &= ~0x800000;
        breakSound = id;
    } else if ( id & 0x1000 ) {
        Snd_SetupSfxTables( 3, id & 0xFFF );
    } else {
        Snd_Play( id );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrMusic

Script command: Snd_PlayMusic with the 24-bit id after it, which also goes to fldMusic when
none of its bits 0xF3F000 are set
================
*/
s32 Fld_ScrMusic( void )
{
    s32 id;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 ) | ( fldMap.script[2] << 16 );
    fldMap.script += 3;
    Snd_PlayMusic( id );
    if ( !( id & 0xF3F000 ) ) {
        fldMusic = id;
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrVehicle

Script command on vehicle c's record gameState.vehicles[c] (the signed bytes after it: c, then
a state): a state of 0 or more takes the highest flight level, x, z (16-bit; -2 the leader's, z
-3 the leader's - 16) and a direction byte, each kept unless -1, and places the vehicle
(Fld_PlaceVehicle, while worldMode is set); the player gets off it first. State -2 clears
flag 0x2 of its actor, any other negative one puts the player on it
================
*/
s32 Fld_ScrVehicle( void )
{
    fldActor_t *actor;
    gameVehicle_t *rec;
    s16 c;
    s16 state;
    s16 b;
    s16 x;
    s16 z;
    s16 dir;

    c = (s8)*fldMap.script++;
    state = (s8)*fldMap.script++;
    if ( state >= 0 ) {
        b = (s8)*fldMap.script++;
        x = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        z = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        dir = (s8)*fldMap.script++;
        if ( x == -2 ) {
            x = gameState.leader->body.x;
        }
        if ( z == -2 ) {
            z = gameState.leader->body.z;
        }
        if ( z == -3 ) {
            z = gameState.leader->body.z - 16;
        }
        rec = &gameState.vehicles[c];
        rec->placed = state;
        if ( gameState.player->vehicle == c ) {
            gameState.player->vehicle = 0;
            vehicleBoarded = 0;
        }
        if ( state != 0 ) {
            if ( b != -1 ) {
                rec->maxLevel = b;
            }
            if ( x != -1 ) {
                rec->x = x;
            }
            if ( z != -1 ) {
                rec->z = z;
            }
            if ( dir != -1 ) {
                rec->dir = dir * 3;
            }
            if ( worldMode != 0 ) {
                Fld_PlaceVehicle( c );
            }
        }
        return SCR_NEXT;
    }
    if ( state == -2 ) {
        Fld_HideActor( Fld_FindVehicle( c ) - 1, BODYF_SHOWN );
        return SCR_NEXT;
    }
    gameState.player->vehicle = Fld_FindVehicle( c );
    actor = Fld_GetActor( gameState.player->vehicle - 1 );
    gameState.player->vehicleKind = actor->def->altAnim;
    Fld_HideActor( gameState.player->vehicle - 1, BODYF_SHOWN );
    Fld_PlaceParty( actor->body.x, actor->body.z, actor->body.facing );
    Fld_EnterLeaderRect( 0 );
    gameState.leader->body.speed = c != 2 ? leaderSpeed * 2 : leaderSpeed;
    vehicleBoarded = 1;
    return SCR_NEXT;
}

/*
================
Fld_ScrEnding

Script command: the end of the game; OPENING.EXE plays the ending movie (its third, WAEND)
================
*/
void Fld_ScrEnding( void )
{
    bootSettings->ending = 1;
    showEnding = 1;
    Sys_ExecOpening();
}

/*
================
Fld_ScrSetEntrance

Script command: the two 16-bit values and the signed byte after it become the entrance the Escape
spell warps to (gameState.entranceX, entranceZ and entranceDir; invented name, R7)
================
*/
s32 Fld_ScrSetEntrance( void )
{
    gameState.entranceX = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    gameState.entranceZ = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    gameState.entranceDir = (s8)*fldMap.script++;
    return SCR_NEXT;
}

/*
================
Fld_ScrNop

A script command that does nothing (invented name, R7)
================
*/
void Fld_ScrNop(void) {
}

/*
================
Fld_ScrRestart

Game_Restart (back to main's setjmp)
================
*/
void Fld_ScrRestart( void )
{
    Game_Restart();
}

/*
================
Fld_ScrAnimTile

Script command: Gfx_EnableClutAnim with the two bytes after it: a colour animation of the map and
whether it runs
================
*/
s32 Fld_ScrAnimTile( void )
{
    s32 i;
    s32 set;

    i = *fldMap.script++;
    set = *fldMap.script++;
    Gfx_EnableClutAnim( i, set );
    return SCR_NEXT;
}

/* ===== Script: starting scripts and the interpreter ===== */

/*
================
Fld_StartActorScript

Starts the map's script for actor kind kind, as actor (-1 for none), after clearing flags
0x1E0..0x1EA (not 0x1E3) and setting flag (unless negative). While a script runs the start
waits in pendingStartKinds (four at most); nothing while mapChange is set or the player's action is
of kind 9
================
*/
void Fld_StartActorScript( s32 kind, s32 flag, fldActor_t *actor )
{
    if ( mapChange != 0 ) {
        return;
    }
    if ( gameState.player->act.state != 0 && gameState.player->act.kind == TOOL_WATCH ) {
        return;
    }
    toolRequest = 0;
    if ( fldMap.script != NULL ) {
        if ( pendingStartCount < 4 ) {
            pendingStartKinds[pendingStartCount] = kind;
            pendingStartFlags[pendingStartCount] = flag;
            pendingStartActors[pendingStartCount] = actor;
            pendingStartCount++;
        }
        return;
    }
    scriptWindows = 0;
    runFlags |= RUNF_SCRIPT;
    Game_ClearFlag( 0x1E0 );
    Game_ClearFlag( 0x1E1 );
    Game_ClearFlag( 0x1E2 );
    Game_ClearFlag( 0x1E4 );
    Game_ClearFlag( 0x1E5 );
    Game_ClearFlag( 0x1E6 );
    Game_ClearFlag( 0x1E7 );
    Game_ClearFlag( 0x1E8 );
    Game_ClearFlag( 0x1E9 );
    Game_ClearFlag( 0x1EA );
    if ( flag >= 0 ) {
        Game_SetFlag( flag );
    }
    fldMap.script = Fld_MapPtr( (u8 *)fldMap.base + fldMap.kindScripts[kind] );
    fldMap.resumeOp = -1;
    if ( actor == (fldActor_t *)-1 ) {
        fldMap.actor = -1;
    } else {
        fldMap.actor = actor - Fld_GetActor( 0 );
    }
    keepPartyPlace = 0;
}

/*
================
Fld_StartCommonScript

Starts script i of commonScripts (not while mapChange is set): no command pending, runFlags
bit 1 set, and its number in scriptBlock.commonScript
================
*/
void Fld_StartCommonScript( s32 i )
{
    u8 *script;

    if ( mapChange == 0 ) {
        script = commonScripts[i];
        fldMap.resumeOp = -1;
        scriptWindows = 0;
        fldMap.actor = -1;
        keepPartyPlace = 0;
        scriptBlock.commonScript = i;
        runFlags |= RUNF_SCRIPT;
        fldMap.script = script;
    }
}

/*
================
Fld_StartMapScript

Starts the map's script i (fldMap.scripts), unless a script runs or the map has none
================
*/
void Fld_StartMapScript( s32 i )
{
    if ( fldMap.scripts != NULL && fldMap.script == NULL ) {
        scriptWindows = 0;
        runFlags |= RUNF_SCRIPT;
        fldMap.script = Fld_MapPtr( (u8 *)fldMap.base + fldMap.scripts[i] );
        fldMap.resumeOp = -1;
        fldMap.actor = -1;
        keepPartyPlace = 0;
    }
}

/*
================
Fld_StartTimerScript

Starts the map's script fldMap.timerScript, if it has one
================
*/
void Fld_StartTimerScript( void )
{
    if ( fldMap.timerScript != 0 ) {
        scriptWindows = 0;
        runFlags |= RUNF_SCRIPT;
        fldMap.script = Fld_MapPtr( (u8 *)fldMap.base + fldMap.timerScript );
        fldMap.resumeOp = -1;
        fldMap.actor = -1;
        keepPartyPlace = 0;
    }
}

/*
================
Fld_RunScript

The map's part of a frame, given the pad word. Counts the script timer fldMap.timer up (a
tick sound every 60 frames, Fld_StartTimerScript at its end); handles the actor the leader
touches (its script starts with Fld_StartActorScript: 0x1E5 with ACTF_TOUCH_SCRIPT, 0x1E1
for a chest or a loose item, else 0x1E0; an ACTF_LIFTABLE one is lifted, Fld_GrabActor) and the
one it stopped touching (0x1E6); then runs the script commands while RUNF_SCRIPT on.
Returns pad, without 0x20340000 once the script has ended
================
*/
s32 Fld_RunScript( s32 pad )
{
    fldActor_t *actor;
    fldPlayer_t *pl;
    gameState_t *game;
    s32 ok;
    s32 touch;
    s32 bits;
    s32 kind;
    s32 flag;
    s32 op;
    s32 i;

    touch = 0;
    gameState.player->effects = 0;
    if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU | RUNF_SCRIPT ) ) ) {
        if ( fldMap.timerStep != 0
             && ( gameState.player->act.state == 0 || gameState.player->act.kind != TOOL_WATCH )
             && gameState.player->escape == 0 && !( gameState.leader->body.flags & BODYF_FALLING )
             && fldMap.timer >= 0 && fldMap.timer <= 215998 ) {
            fldMap.timer += fldMap.timerStep;
            if ( fldMap.timer % 60 == 0 && timerSound != 0 ) {
                Snd_Play( timerSound | 0x40000 );
            }
            if ( fldMap.timer == fldMap.timerEnd ) {
                fldMap.timerStep = 0;
                Fld_StartTimerScript();
            }
        }
        game = &gameState;
        pl = gameState.player;
        if ( gameState.leader->touched != 0 ) {
            actor = Fld_GetActor( gameState.leader->touched - 1 );
            ok = 1;
            if ( pl->vehicle != 0 && pl->vehicleKind == 2 && vehicleBoarded != 0
                 && ( !( actor->flags & ACTF_PLACE ) || actor->def->item < 0 ) ) {
                ok = 0;
            }
            // the test for a new actor under ACTF_ON_TOUCH is written in both branches: retail
            // jumps from the first into the one copy GCC keeps (cross-jumping)
            if ( ( pad & 0x200000 ) && pl->escape == 0 && pl->strips == 0 && pl->act.state == 0
                 && pl->knock.state == 0 && pl->jump == 0 && pl->bounce == 0
                 && pl->lift.actor == 0 && Fld_CountEffects( FLDFX_HANPAN ) == 0 && ok ) {
                if ( !( game->leader->touchedFlags & ACTF_ON_TOUCH ) ) {
                    touch = 1;
                    Fld_StopDash( &gameState );
                } else if ( game->leader->lastTouched == 0
                            || actor->def->kind
                                   != Fld_GetActor( game->leader->lastTouched - 1 )->def->kind ) {
                    touch = 1;
                }
            } else if ( pl->escape == 0 && pl->strips == 0
                        && ( game->leader->touchedFlags & ACTF_ON_TOUCH ) ) {
                if ( game->leader->lastTouched == 0
                     || actor->def->kind
                            != Fld_GetActor( game->leader->lastTouched - 1 )->def->kind ) {
                    touch = 1;
                }
            }
            if ( touch ) {
                bits = game->leader->touchedFlags;
                if ( bits & ACTF_LIFTABLE ) {
                    if ( pl->lift.actor == 0 ) {
                        Fld_GrabActor( game );
                        game->leader->body.speed = leaderSpeed;
                    }
                } else {
                    kind = actor->def->kind;
                    if ( kind != 0 ) {
                        // BUG: flag stays unset for an ACTF_LOOSE actor without an item
                        if ( bits & ACTF_TOUCH_SCRIPT ) {
                            scriptBlock.vars[15].n = -1;
                            flag = 0x1E5;
                        } else if ( bits & ( ACTF_CHEST | ACTF_LOOSE ) ) {
                            if ( actor->def->item >= 0 || ( bits & ACTF_CHEST ) ) {
                                scriptBlock.vars[12].n = actor->def->item;
                                flag = 0x1E1;
                            }
                        } else {
                            flag = 0x1E0;
                            if ( !( bits & ( ACTF_PASSABLE | ACTF_ON_TOUCH ) ) ) {
                                for ( i = 0; i < partySize; i++ ) {
                                    gameState.places[gameState.party.ids[i]].body.speed =
                                        leaderSpeed;
                                }
                            }
                        }
                        if ( fldMap.kindScripts[kind] >= 2 ) {
                            actor->held = 1;
                            Fld_StartActorScript( kind, flag, actor );
                        }
                        game->leader->lastTouched = game->leader->touched;
                    } else if ( worldMode != 0 && pl->vehicle == 0 ) {
                        pl->vehicle = game->leader->touched;
                        pl->vehicleKind = Fld_GetActor( pl->vehicle - 1 )->def->altAnim;
                        if ( pl->vehicleKind == 2 ) {
                            stepSound = 0x40002;
                        }
                        if ( pl->vehicleKind == 0 || pl->vehicleKind == 2 ) {
                            Fld_StartCommonScript( abs( pl->dir ) % 24 / 6 + 3 );
                        }
                        pl->invisible = 0;
                        pl->anim.flags &= ~4;
                        Fld_SetFootprints( 0 );
                        leaderShadow.r = leaderShadow.g = leaderShadow.b = 0x80;
                    }
                }
            }
        } else {
            if ( gameState.leader->lastTouched != 0 ) {
                gameState.leader->touched = gameState.leader->lastTouched;
                actor = Fld_GetActor( gameState.leader->lastTouched - 1 );
                if ( actor->flags & ACTF_TOUCH_SCRIPT ) {
                    kind = actor->def->kind;
                    scriptBlock.vars[15].n = -1;
                    Fld_StartActorScript( kind, 0x1E6, actor );
                }
            }
            game->leader->lastTouched = 0;
        }
    }
    if ( ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) )
         && scriptBlock.battleScript == 0 ) {
        return pad;
    }
    if ( runFlags & RUNF_SCRIPT ) {
        do {
            op = fldMap.resumeOp;
            if ( op < 0 ) {
                if ( fldMap.loopDepth != 0
                     && fldMap.script == fldMap.loops[fldMap.loopDepth - 1].end ) {
                    fldMap.script = fldMap.loops[fldMap.loopDepth - 1].start;
                }
                op = *fldMap.script++;
            }
            fldMap.resumeOp = scriptCmds[op]( op, pad );
        } while ( fldMap.resumeOp == SCR_NEXT );
        if ( !( runFlags & RUNF_SCRIPT ) ) {
            pad &= 0xDFCBFFFF;
        }
    }
    return pad;
}

/* ===== Script: map offsets, expressions, variables and flags ===== */

/* The expression evaluator: an operator byte (exprOps) and its operands; the operands that
   name a variable take a new value with set > 0. The flag bits gameFlags */

/*
================
Fld_MapPtr

p, moved up 64 KiB when it lies below the buffer of resource -4
================
*/
u8 *Fld_MapPtr( u8 *p )
{
    if ( p < (u8 *)Sys_GetResource( -4 ) ) {
        p += 0x10000;
    }
    return p;
}

/*
================
Fld_ScrTarget

The map data at the 16-bit offset at p (low byte first)
================
*/
u8 *Fld_ScrTarget( u8 *p )
{
    return Fld_MapPtr( (u8 *)fldMap.base + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
Fld_ScrBranch

Past the 16-bit offset at p when cond is 0, else its target
================
*/
u8 *Fld_ScrBranch( u8 *p, s32 cond )
{
    if ( cond != 0 ) {
        return Fld_ScrTarget( p );
    }
    return p + 2;
}

/*
================
Fld_ScrEval

Evaluates the script expression at *cursor: runs the operator its first byte names
(exprOps), which reads its operands past it
================
*/
s32 Fld_ScrEval( u8 **cursor )
{
    return exprOps[*( *cursor )++]( cursor, 0 );
}

/*
================
Fld_ExprConst

Script operand: a 16-bit signed constant (low byte first)
================
*/
s32 Fld_ExprConst( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s16)( p[0] | ( p[1] << 8 ) );
}

/*
================
Fld_ExprResult

Script variable scriptResult: set from the next expression when set > 0
================
*/
s32 Fld_ExprResult( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        scriptResult = Fld_ScrEval( cursor );
    }
    return scriptResult;
}

/*
================
Fld_ExprRand

Script operand: a random number
================
*/
s32 Fld_ExprRand( u8 **cursor, s32 set )
{
    return rand();
}

/*
================
Fld_ExprVar

Script operand: a variable of scriptBlock (a negative number n is variable n + 20); with set > 0
it first takes the value of the expression after it
================
*/
s32 Fld_ExprVar( u8 **cursor, s32 set )
{
    s32 i;

    i = Fld_ScrEval( cursor );
    if ( i < 0 ) {
        i += 20;
    }
    if ( set > 0 ) {
        scriptBlock.vars[i].n = Fld_ScrEval( cursor );
    }
    return scriptBlock.vars[i].n;
}

/*
================
Game_SetFlag

Sets flag i of gameFlags
================
*/
void Game_SetFlag( s32 i )
{
    gameFlags[i / 32] |= 1 << ( i % 32 );
}

/*
================
Game_ClearFlag

Clears flag i of gameFlags
================
*/
void Game_ClearFlag( s32 i )
{
    gameFlags[i / 32] &= ~( 1 << ( i % 32 ) );
}

INCLUDE_ASM("asm/main/nonmatchings/fld_script", Game_TestFlag);
#ifdef NON_MATCHING
/*
================
Game_TestFlag

Flag i of gameFlags: -1 when set, else 0

NON_MATCHING (exact, parked): byte-exact only with the single-use locals word and bit, which
keep GCC from folding the test into (word >> r) & 1; its siblings Game_SetFlag and
Game_ClearFlag match only without them. A temp that steers codegen (Section F), so open
Sweep 2 (2026-12-02): an if with return -1 / return 0, a ?:, the plain -( ( ... ) != 0 ), and a word
or a bit local alone all fold into the shift (850..1190 against 0); only both locals keep the and
Reviewed 2026-12-12: still parked; EU@cdk is 1 word off with these locals (counterpart ratio 0.70)
Lane 79: the EU counterpart is right (neighbours map 1:1, DC0/E04/E90 exact; the 0.70 is cdk's
branch for the != 0). EU's one word: it sets up gameFlags's address before the sll; the same with
?:, a bit = *word & mask local or gameFlags + i / 32 (an if/return: EU 19 words), so still parked
Lane 106: word = gameFlags then word += i / 32 (US 8, EU 7), word as a value local (US 3, EU 5),
bit declared first, u32 bit: none better than EU 1 word, so still parked
================
*/
s32 Game_TestFlag( s32 i )
{
    s32 *word;
    s32 bit;

    word = &gameFlags[i / 32];
    bit = 1 << ( i % 32 );
    return -( ( *word & bit ) != 0 );
}
#endif

/*
================
Fld_ExprFlag

Script variable: flag n of gameFlags (-1 and -2: the current actor's two flag ids), set or
cleared from the next expression when set > 0; flags from 0x500 on read as 0
================
*/
s32 Fld_ExprFlag( u8 **cursor, s32 set )
{
    s32 n;
    s32 value;

    n = Fld_ScrEval( cursor );
    if ( n == -1 ) {
        n = Fld_GetActor( Fld_ScrGetActor() )->def->showFlag;
    } else if ( n == -2 ) {
        n = Fld_GetActor( Fld_ScrGetActor() )->def->hideFlag;
    }
    if ( set > 0 ) {
        value = Fld_ScrEval( cursor );
    }
    if ( (u32)n < 0x500 ) {
        if ( set > 0 ) {
            if ( value != 0 ) {
                Game_SetFlag( n );
            } else {
                Game_ClearFlag( n );
            }
        }
        return Game_TestFlag( n );
    }
    return 0;
}

/*
================
Fld_ExprAddr

Script operand: the address of the map data at a 16-bit offset
================
*/
s32 Fld_ExprAddr( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s32)Fld_MapPtr( (u8 *)fldMap.base + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
Fld_ExprPartySize

The party size partySize
================
*/
s16 Fld_ExprPartySize( void )
{
    return partySize;
}

/*
================
Fld_ExprGella

Script variable gameState.gella: set from the next expression when set > 0
================
*/
s32 Fld_ExprGella( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        gameState.gella = Fld_ScrEval( cursor );
    }
    return gameState.gella;
}

/*
================
Fld_ExprParty

Script variable: party slot n (set <= 0). With set > 0, n = -1 adds the character of the next
expression to the party at the leader's place (-1 when the party is full or has it), and
n = -2 takes it out (-1 when it was not in the party); the leader's record and
Fld_SetLeader follow the new first slot
================
*/
s32 Fld_ExprParty( u8 **cursor, s32 set )
{
    s32 id;
    s32 x;
    s32 z;
    s32 dir;
    s32 i;
    s32 j;
    s32 ch;

    id = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        if ( id == -1 ) {
            id = Fld_ScrEval( cursor );
            if ( partySize == 3 ) {
                id = -1;
            } else {
                x = gameState.leader->body.x;
                z = gameState.leader->body.z;
                dir = gameState.leader->body.dir;
                for ( i = 0; i < partySize; i++ ) {
                    if ( gameState.party.ids[i] == id ) {
                        id = -1;
                        break;
                    }
                }
                if ( i >= partySize ) {
                    gameState.party.ids[partySize++] = id;
                    gameState.places[id].body.x = x;
                    gameState.places[id].body.z = z;
                    gameState.places[id].body.dir = dir;
                    if ( partySize >= 2 ) {
                        for ( j = 0; j < partySize; j++ ) {
                            gameState.partyRoles[gameState.party.ids[j]] = 1;
                        }
                        for ( ch = 0; ch < 3; ch++ ) {
                            if ( Game_FindInParty( ch ) == 0 && gameState.partyRoles[ch] != 0 ) {
                                gameState.party.ids[partySize++] = ch;
                                gameState.places[ch].body.x = x;
                                gameState.places[ch].body.z = z;
                                gameState.places[ch].body.dir = dir;
                            }
                        }
                        gameState.partyRoles[gameState.party.ids[0]] = 2;
                    }
                }
            }
        } else if ( id == -2 ) {
            id = Fld_ScrEval( cursor );
            for ( i = 0; i < partySize; i++ ) {
                if ( gameState.party.ids[i] == id ) {
                    for ( j = i; j < partySize - 1; j++ ) {
                        gameState.party.ids[j] = gameState.party.ids[j + 1];
                    }
                    gameState.party.ids[j] = -1;
                    gameState.partyRoles[id] = 0;
                    if ( --partySize == 1 ) {
                        gameState.partyRoles[gameState.party.ids[0]] = 0;
                    }
                    break;
                }
            }
            if ( i >= partySize ) {
                id = -1;
            }
        }
    } else {
        id = gameState.party.ids[id];
    }
    if ( gameState.party.ids[0] != -1 ) {
        gameState.leader = &gameState.places[gameState.party.ids[0]];
        Fld_SetLeader( gameState.party.ids[0] );
    }
    return id;
}

/*
================
Fld_ExprLevel

Script variable: level of character n (level), set from the next expression when set > 0
================
*/
s32 Fld_ExprLevel( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].level = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].level;
}

/*
================
Fld_ExprExp

Script variable: exp of character n, set from the next expression when set > 0
================
*/
s32 Fld_ExprExp( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].exp = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].exp;
}

/*
================
Fld_ExprCharFlags

Script variable: states of character n, set from the next expression when set > 0
================
*/
s32 Fld_ExprCharFlags( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].states = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].states;
}

/*
================
Game_ChangeItem

The entry list gameState.items for the scripts: n 0 asks whether entry id is held (-1 when
it is, else 0); n > 0 adds one (up to 99 with the ones equipped, or into a free slot), n < 0
takes one away. 0 when that was done, else -1
================
*/
s32 Game_ChangeItem( s32 id, s32 n )
{
    s32 result;
    s32 full;
    s32 i;

    if ( n != 0 ) {
        full = 0;
        result = -1;
        for ( i = 0; i < 0x100; i++ ) {
            if ( gameState.items[i] == id && gameState.itemCounts[i] != 0 ) {
                if ( n > 0 ) {
                    if ( gameState.itemCounts[i] + Game_CountEquipped( id ) < 99 ) {
                        gameState.itemCounts[i]++;
                        result = 0;
                    } else {
                        full = 1;
                    }
                } else {
                    gameState.itemCounts[i]--;
                    result = 0;
                }
                break;
            }
        }
        if ( result != 0 && n > 0 && !full ) {
            for ( i = 0; i < 0x100; i++ ) {
                if ( gameState.itemCounts[i] == 0 ) {
                    gameState.items[i] = id;
                    gameState.itemCounts[i] = 1;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 0x100; i++ ) {
            if ( gameState.itemCounts[i] != 0 && id == gameState.items[i] ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
Fld_ExprItem

Script variable: whether the entry named by the next expression is held (Game_ChangeItem). With
set, that expression is followed by an entry id: one of it is added, or taken away when the
first value was -2
================
*/
s32 Fld_ExprItem( u8 **cursor, s32 set )
{
    s32 value;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        return Game_ChangeItem( Fld_ScrEval( cursor ), set );
    }
    return Game_ChangeItem( value, 0 );
}

/*
================
Fld_ExprSpell

Script variable: whether character 2's list gameState.spells holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), or taken out when the first value was -2
================
*/
s32 Fld_ExprSpell( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2)
        value = Fld_ScrEval( cursor );
        result = -1;
        for ( i = 0; i < 64; i++ ) {
            if ( gameState.spells[i] == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.spells[i] = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 64; i++ ) {
                if ( gameState.spells[i] == 0xFF ) {
                    gameState.spells[i] = value;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 64; i++ ) {
            if ( gameState.spells[i] == 0xFF ) {
                break;
            }
            if ( value == gameState.spells[i] ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
Fld_ExprArm

Script variable: whether character 0's list gameState.arms holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), its bullets from armDefs, or taken out when the first
value was -2
================
*/
s32 Fld_ExprArm( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2), as in Fld_ExprSpell
        value = Fld_ScrEval( cursor );
        result = -1;
        for ( i = 0; i < 8; i++ ) {
            if ( gameState.arms[i].id == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.arms[i].id = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 8; i++ ) {
                if ( gameState.arms[i].id == 0xFF ) {
                    gameState.arms[i].id = value;
                    gameState.arms[i].bullets =
                        armDefs[gameState.arms[i].id].bullets;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 8; i++ ) {
            if ( gameState.arms[i].id == 0xFF ) {
                break;
            }
            if ( value == gameState.arms[i].id ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
Fld_ExprFastDraw

Script variable: whether character 1's list gameState.fastDraws holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF) with its fastDrawDefs count, or taken out when the first value
was -2
================
*/
s32 Fld_ExprFastDraw( u8 **cursor, s32 set )
{
    s32 value;
    s32 result;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a1); a separate id local moves 18 words
        value = Fld_ScrEval( cursor );
        result = -1;
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.fastDraws[i].id = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 16; i++ ) {
                if ( gameState.fastDraws[i].id == 0xFF ) {
                    gameState.fastDraws[i].id = value;
                    gameState.fastDraws[i].cost = fastDrawDefs[value & 0xF].cost;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id == 0xFF ) {
                break;
            }
            if ( value == gameState.fastDraws[i].id ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
Fld_ExprTool

Script variable: whether a character holds tool id (the next expression; tools, 0xFF for an
empty place), -1 when one does. With set, that expression is followed by the tool: it is given
to its owner (character id / 4) in a free place, or taken away when the first value was -2
(the others move up, and tool with them); 0 once done, else -1
================
*/
s32 Fld_ExprTool( u8 **cursor, s32 set )
{
    gameChar_t *ch;
    s32 id;
    s32 result;
    s32 i;
    s32 j;
    s32 k;

    id = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( id == -2 ) {
            set = -set;
        }
        id = Fld_ScrEval( cursor );
        result = -1;
        for ( i = 0; i < 3; i++ ) {
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == id ) {
                    if ( set <= 0 ) {
                        for ( k = j; k < 3; k++ ) {
                            ch->tools[k] = ch->tools[k + 1];
                            if ( ch->tool == k && k != 0 ) {
                                ch->tool--;
                            }
                        }
                        ch->tools[k] = 0xFF;
                        if ( ch->tool == k && k != 0 ) {
                            ch->tool--;
                        }
                    }
                    result = 0;
                    break;
                }
            }
        }
        if ( result != 0 && set > 0 ) {
            i = id / 4;
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == 0xFF ) {
                    ch->tools[j] = id;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 3; i++ ) {
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == 0xFF ) {
                    break;
                }
                if ( id == ch->tools[j] ) {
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
Fld_ExprEq

Script operator: a == b (-1 for true)
================
*/
s32 Fld_ExprEq( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a == b );
}

/*
================
Fld_ExprNe

Script operator: a != b (-1 for true)
================
*/
s32 Fld_ExprNe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a != b );
}

/*
================
Fld_ExprGt

Script operator: a > b (-1 for true)
================
*/
s32 Fld_ExprGt( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a > b );
}

/*
================
Fld_ExprGe

Script operator: a >= b (-1 for true)
================
*/
s32 Fld_ExprGe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a >= b );
}

/*
================
Fld_ExprLt

Script operator: a < b (-1 for true)
================
*/
s32 Fld_ExprLt( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a < b );
}

/*
================
Fld_ExprLe

Script operator: a <= b (-1 for true)
================
*/
s32 Fld_ExprLe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a <= b );
}

/*
================
Fld_ExprAnd

Script operator: a & b
================
*/
s32 Fld_ExprAnd( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a & b;
}

/*
================
Fld_ExprOr

Script operator: a | b
================
*/
s32 Fld_ExprOr( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a | b;
}

/*
================
Fld_ExprXor

Script operator: a ^ b
================
*/
s32 Fld_ExprXor( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a ^ b;
}

/*
================
Fld_ExprNot

Script operator: !a (1 for true, unlike the comparisons)
================
*/
s32 Fld_ExprNot( u8 **cursor, s32 set )
{
    return Fld_ScrEval( cursor ) == 0;
}

/*
================
Fld_ExprAdd

Script operator: a + b
================
*/
s32 Fld_ExprAdd( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a + b;
}

/*
================
Fld_ExprSub

Script operator: a - b
================
*/
s32 Fld_ExprSub( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a - b;
}

/*
================
Fld_ExprMul

Script operator: a * b
================
*/
s32 Fld_ExprMul( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a * b;
}

/*
================
Fld_ExprDiv

Script operator: a / b
================
*/
s32 Fld_ExprDiv( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a / b;
}

/*
================
Fld_ExprMod

Script operator: a % b
================
*/
s32 Fld_ExprMod( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a % b;
}

/*
================
Fld_ScrEvalSet

Evaluates the script expression at *cursor like Fld_ScrEval, passing set to its operator
================
*/
s32 Fld_ScrEvalSet( u8 **cursor, s32 set )
{
    return exprOps[*( *cursor )++]( cursor, set );
}
