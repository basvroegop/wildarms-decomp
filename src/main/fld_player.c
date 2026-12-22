// fld_player.c -- the party on the field: the map programs (BIN\CDSTG.BIN) main runs, the party and
// a new game, the player's frame (Fld_RunPlayer) with its chain of steps (input, turn, lift, dash,
// knock-back, jump, bounce, fall, drop, tints, floors, the spells Escape, Invisible and Curse), the
// leader's walk and the view's scroll, and the field's frame (Fld_Frame) (invented names, R7;
// boundary evidence in reports/units.md)
// Starts at file offset 0x1EEF4 of WILDARMS.EXE, formerly 1EEF4.c; the file name is invented (R7).

#define MAIN_MENU_RING_AS_FIELDS /* decision N: see menu_main.h */
#define GROUND_SLIPPERY_LAST_AS_ARRAY  /* decision R: see fld_player.h */
#define GROUND_AHEAD_AS_ARRAY     /* decision R: see fld_script.h */
#include "common.h"
#include <abs.h>
#include <libapi.h>
#include <rand.h>
#include "main/main.h"

// BUG: this unit was compiled against the loose field grappleStepZ (the field sound of the menu
// record mainMenuRing), not the record (decision N in AGENTS.md): Fld_MoveLeader reads it as a
// scalar of its own (with the struct member: 164 words off and 8 bytes longer)
extern s16              grappleStepZ;   // RULE-EXCEPTION: R2, decision N (see above)

// BUG: a lone 4-byte common (between infoPanel and libcd's D_80117A3C), declared here as a
// larger object of unknown size (decision R): Fld_StepDash keeps its address in a register,
// which GCC 2.7 does only for an object that is not small data. No EU key: EU's Fld_StepDash is
// other source (frame 48, 98 words off), though it too reaches groundSlippery and the last frame's
// from one register
extern s32              groundSlipperyLast[];  // RULE-EXCEPTION: R2, decision R
// BUG: fld_effect's ground value, declared here as a larger object of unknown size (decision R), as
// in fld_script: Fld_StepLeader keeps its address in a register over each probe pair, which GCC 2.7
// does only for an object that is not small data; fld_effect reaches the same u16 through $gp
extern u16              groundAhead[];   // RULE-EXCEPTION: R2, decision R

/* ===== This unit's .sdata and commons ===== */

u8  vehicleBoarded = 0;
u8  dirPadBits[4][2] = { { 1, 1 }, { 2, 2 }, { 4, 4 }, { 8, 8 } };
s16 liftThrowDir = 0;
s16 pushX = 0;
s16 pushZ = 0;

u8  startForce[2];                  /* .sbss commons: this unit reaches them through $gp */
s32 dropTimer;
s16 teleportPlace;
s16 dashMaxSpeed;
u8  toolRequest;
s32 turnFrame;
s32 leaderId;
progRec_t *progRecs;
s16 leaderSpeed;
s32 savedInvisibleTime;
s16 partySize;                      /* .sbss common: this unit reaches it through $gp */
s16 windowsDelay;                     /* .sbss commons: this unit reaches them through $gp */
s32 fldRunning;
s16 windowsOn;
s16 scriptWindows;
s32 leaderClutShown;
s32 leaderCellShown;
s16 currentRect;                    /* .sbss common: this unit reaches it through $gp */

/* ===== The map programs ===== */

/*
================
Fld_CallMapProgram

Runs the map's exec (fldMap.exec) with n: 0 resets (Fld_ResetMapProgram), n < 0 turns the
records with id -n off, n > 0 runs it and sets up again the animations it flagged
================
*/
void Fld_CallMapProgram( s32 n )
{
    progRec_t   *rec;
    s32             i;

    if ( fldMap.exec != NULL ) {
        if ( n == 0 ) {
            Fld_ResetMapProgram();
        } else if ( n < 0 ) {
            for ( i = 0, rec = progRecs; i < 32; i++, rec++ ) {
                if ( rec->id == ABS( n ) ) {
                    rec->id = -rec->id;
                }
            }
        } else {
            Exec( fldMap.exec, n, NULL );
            for ( rec = progRecs, i = 0; i < 32; i++, rec++ ) {
                if ( rec->anim != NULL && ( rec->anim->flags & 0x1000 ) ) {
                    rec->anim->flags &= ~0x1000;
                    Fld_InitAnim( rec->anim, rec->anim->resId, rec->anim->entry,
                                   rec->anim->flags & 1, rec->anim->flags, 0 );
                }
            }
        }
    }
}

/*
================
Fld_DoMapRequests

Does what a map program asked for in mapIface.requests (flags, MAPREQ_*), then clears it: each of
the top 8 bits picks a setting, and the low 24 bits are its value (a sound id, or the system flags
to toggle)
================
*/
void Fld_DoMapRequests( s32 flags )
{
    if ( flags & MAPREQ_SOUND ) {
        Snd_Play( flags & MAPREQ_VALUE );
    }
    if ( flags & MAPREQ_KNOCK_BACK ) {
        Fld_KnockBack( &gameState, 0, 0, -1 );
    }
    if ( flags & MAPREQ_TOGGLE_RUNF ) {
        runFlags ^= flags & MAPREQ_VALUE;
    }
    if ( flags & MAPREQ_NO_ENCOUNTERS ) {
        encountersOn = 0;
    }
    if ( flags & MAPREQ_STEP_SOUND ) {
        stepSound = flags & MAPREQ_VALUE;
        stepCount = 0;
    }
    if ( flags & MAPREQ_FOOTPRINT_SOUND ) {
        footprintStepSound = flags & MAPREQ_VALUE;
    }
    if ( flags & MAPREQ_PUSH_SOUND ) {
        pushFloorSound = flags & MAPREQ_VALUE;
        pushFloorPlaying = 0;
    }
    if ( flags & MAPREQ_HURT_SOUND ) {
        hurtSound = flags & MAPREQ_VALUE;
    }
    mapIface.requests = 0;
}

/*
================
Fld_RunMapProgram

Runs the map's exec (fldMap.exec) with argc 0 and main()'s OTs as argv, on the
scratchpad stack, for each progRecs record in use, after filling in mapIface (the system
flags, buf, the actors, the rectangle the view is in, the pad's actions); then the setup the
program asked for (Fld_DoMapRequests) and the record's animation. Not while runFlags has
RUNF_FIELD_HELD or RUNF_BATTLE
================
*/
void Fld_RunMapProgram( u_long **ot, s32 buf )
{
    progRec_t   *rec;
    s32             i;

    if ( !( runFlags & ( RUNF_BATTLE | RUNF_FIELD_HELD ) ) ) {
        savedSp = SetSp( 0x1F8003C0 );
        mapIface.runFlags = runFlags;
        mapIface.buf = buf;
        mapIface.actorCount = actorCount;
        mapIface.currentRect = currentRect;
        mapIface.padActions = Sys_GetPadActionsCopy();
        Gfx_SetView( gameState.player->layer->view );
        if ( fldMap.exec != NULL ) {
            for ( rec = progRecs, i = 0; i < 32; i++, rec++ ) {
                if ( rec->id == 0 ) {
                    continue;
                }
                mapIface.rec = rec;
                Exec( fldMap.exec, 0, (char **)ot );
                if ( mapIface.requests != 0 ) {
                    Fld_DoMapRequests( mapIface.requests );
                }
                if ( rec->anim == NULL ) {
                    continue;
                }
                if ( rec->anim->flags & 0x1000 ) {
                    rec->anim->flags &= ~0x1000;
                    Fld_InitAnim( rec->anim, rec->anim->resId, rec->anim->entry,
                                   rec->anim->flags & 1, rec->anim->flags, 0 );
                }
                if ( runFlags & ( RUNF_SCREEN | RUNF_MENU ) ) {
                    rec->anim->hold++;
                }
                Fld_RunAnim( rec->anim, 0, -1, NULL );
            }
        }
        SetSp( savedSp );
    }
}

/* ===== The party, a new game, the map ===== */

/*
================
Fld_IsDebugWalk

With SYSF_DEBUG, bit 0x20 of Sys_GetPadActions's word: the leader then walks without the ground's
effects (Fld_StepLeader, Fld_MoveLeader, the floors; fld_leaderanim's ground kind)
================
*/
s32 Fld_IsDebugWalk( void )
{
    if ( sysFlags & SYSF_DEBUG ) {
        return Sys_GetPadActions() & 0x20;
    }
    return 0;
}

/*
================
Fld_SetLeaderLayer

Puts the party leader on layer and the player on that layer pair's record
================
*/
void Fld_SetLeaderLayer( s16 layer )
{
    gameState.leader->body.layer = layer;
    gameState.player->layer = &fldLayers[layer / 2];
}

/*
================
Fld_ViewDir

Direction dir (0..23) turned by the heading of the player's layer's view
================
*/
s32 Fld_ViewDir( s32 dir )
{
    return ( dir + gameState.player->layer->view->heading ) % 24;
}

/*
================
Sys_ResetSaver

Restarts the screen saver's count: saverIdle 0, saverDelay from the settings' minutes and
seconds
================
*/
void Sys_ResetSaver( void )
{
    saverIdle = 0;
    saverDelay = gameSettings.saverMinutes * 3600 + gameSettings.saverSeconds * 60;
}

INCLUDE_ASM("asm/main/nonmatchings/fld_player", Game_InitNewGame);
#ifdef NON_MATCHING
// NON_MATCHING (draft, 268 of 300 words differ): gameState_t.unk_4 (s16) and leaderId (defined
// here) are in, and so is u8 startForce[2] (a .sbss common: [0] through $gp, [1] by symbol, as
// aspsx does for an offset into a common). Open: retail keeps four of the
// section pointers (levels, equip, arms, money) and its strength-reduced loop values on the
// stack (frame 0x90, here 0x80), and does not take gameState.player's address as a base for
// the playTime store
/*
================
Game_InitNewGame

Starts a new game from resource -15: a table of eleven offsets from its start to the sections
that fill the game state (the entry lists, the money, the characters' levels, flags, equipment
and ARM bytes); each character starts on the map and place of charStarts
================
*/
void Game_InitNewGame( void )
{
    s32             *res;
    u8              *levels;
    u8              *have;
    u8              *equip;
    u8              *list0;
    u8              *list1;
    u8              *list2;
    u8              *arms;
    s32             *money;
    u8              *bytes;
    u8              *flags;
    u16             *entry;
    gameState_t     *game;
    gameChar_t      *ch;
    s32             i;
    s32             j;
    s32             n;

    res = Sys_GetResource( -15 );
    n = 0;
    levels = (u8 *)res + res[0];
    have = (u8 *)res + res[1];
    equip = (u8 *)res + res[2];
    list0 = (u8 *)res + res[3];
    list1 = (u8 *)res + res[4];
    list2 = (u8 *)res + res[5];
    arms = (u8 *)res + res[6];
    money = (s32 *)( (u8 *)res + res[7] );
    bytes = (u8 *)res + res[8];
    flags = (u8 *)res + res[9];
    entry = (u16 *)( (u8 *)res + res[10] );
    startForce[0] = bytes[0];
    startForce[1] = bytes[1];
    Game_InitForces();
    forcedEnemySkill = *entry;
    Sys_ResetSaver();
    gameState.player = &fldPlayer;
    gameState.leaderMove = &fldLeaderMove;
    gameState.playTime = 0;
    gameState.unk_4 = 0;
    game = &gameState;
    gameState.leader = &game->places[gameState.party.ids[0]];

    for ( i = 0; i < 256; i++ ) {
        game->items[n] = i;
        game->itemCounts[n] = have[i];
        if ( have[i] ) {
            n++;
        }
    }
    for ( ; n < 256; n++ ) {
        game->items[n] = 0;
        game->itemCounts[n] = 0;
    }
    for ( i = 0; i < 8; i++ ) {
        game->arms[i].id = list0[i];
        game->arms[i].levels[0] = 0;
        game->arms[i].levels[1] = 0;
        game->arms[i].levels[2] = 0;
        game->arms[i].bullets = armDefs[game->arms[i].id].bullets;
    }
    for ( i = 0; i < 16; i++ ) {
        game->fastDraws[i].id = list1[i];
        game->fastDraws[i].cost = fastDrawDefs[list1[i] & 0xF].cost;
    }
    for ( i = 0; i < 64; i++ ) {
        game->spells[i] = list2[i];
    }
    for ( i = 0; i < 3; i++ ) {
        game->vehicles[i].placed = 0;
        game->vehicles[i].maxLevel = 0;
    }
    game->gella = *money;
    for ( i = 0; i < 3; i++ ) {
        game->charMaps[i] = charStarts[i].map;
        game->places[i].body.x = charStarts[i].x;
        game->places[i].body.z = charStarts[i].z;
        game->places[i].body.dir = charStarts[i].dir;
        game->partyRoles[i] = 0;
        ch = &game->chars[i];
        ch->hp = ch->maxHp = ch->mp = ch->maxMp = ch->strength = ch->vitality = ch->sorcery =
            ch->response = ch->exp = 0;
        ch->condition = 2;
        ch->states = flags[i];
        ch->level = levels[i] - 1;
        for ( j = 0; j < levels[i]; j++ ) {
            Game_RaiseLevelStats( i, j );
        }
        for ( j = 0; j < 5; j++ ) {
            ch->equip[j] = -1;
            if ( equip[i * 5 + j] != 0xFF ) {
                Game_Equip( ch, j, Game_FindItemSlot( equip[i * 5 + j] ) );
            }
        }
        ch->autoBattle = 0;
        for ( j = 0; j < 4; j++ ) {
            ch->tools[j] = arms[i * 4 + j];
        }
        ch->tool = 0;
    }
    keepPartyPlace = 0;
    leaderId = -1;
}
#endif

/*
================
Game_FindInParty

1 + the party slot of character id, 0 when id is not in the party
================
*/
s32 Game_FindInParty( s32 id )
{
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < partySize; i++ ) {
        if ( gameState.party.ids[i] == id ) {
            n = i + 1;
            break;
        }
    }
    return n;
}

/*
================
Fld_SetLeader

Makes character id the party leader. When id is in the party it moves to the front and the
leader's place and animation pass to it; otherwise the party is formed again from id and the
characters with a gameState.partyRoles entry, the leader starts where id's record stands, and the
map changes to id's (gameState.charMaps) when it is another
================
*/
void Fld_SetLeader( s32 id )
{
    s32 list[3];
    s32 layer;
    s32 a24;
    s32 a28;
    s32 a2C;
    s32 a2A;
    s32 i;

    if ( id == leaderId ) {
        return;
    }
    if ( Game_FindInParty( id ) ) {
        leaderId = id;
        Sys_LoadChBin();
        if ( partySize >= 2 ) {
            gameState.partyRoles[gameState.party.ids[0]] = 1;
        }
        for ( i = 0; i < partySize; i++ ) {
            if ( gameState.party.ids[i] == leaderId ) {
                break;
            }
        }
        for ( ; i > 0; i-- ) {
            gameState.party.ids[i] = gameState.party.ids[i - 1];
        }
        gameState.party.ids[i] = leaderId;
        if ( partySize >= 2 ) {
            gameState.partyRoles[gameState.party.ids[0]] = 2;
        }
        layer = gameState.leader->body.layer;
        a24 = gameState.leader->body.speed;
        a28 = gameState.leader->touched;
        a2C = gameState.leader->touchedFlags;
        a2A = gameState.leader->lastTouched;
        gameState.leader = &gameState.places[gameState.party.ids[0]];
        Fld_SetLeaderLayer( layer );
        gameState.leader->body.speed = a24;
        gameState.leader->touched = a28;
        gameState.leader->touchedFlags = a2C;
        gameState.leader->lastTouched = a2A;
        Fld_InitAnim( &gameState.player->anim, 0x68, 0, 0, 8, 0 );
        return;
    }
    i = 0;
    if ( gameState.partyRoles[id] != 0 ) {
        partySize = 1;
        list[0] = id;
        for ( i = 0; i < 3; i++ ) {
            if ( i != id && gameState.partyRoles[i] != 0 ) {
                list[partySize++] = i;
                gameState.partyRoles[i] = 1;
            }
        }
        for ( i = 0; i < partySize; i++ ) {
            gameState.party.ids[i] = list[i];
        }
        gameState.partyRoles[id] = 2;
    } else {
        i = 1;
        gameState.party.ids[0] = id;
        partySize = 1;
    }
    for ( ; i < 3; i++ ) {
        gameState.party.ids[i] = -1;
    }
    Fld_StopDash( &gameState );
    gameState.player->stepX = gameState.player->stepZ = 0;
    gameState.partyX = gameState.places[id].body.x;
    gameState.partyZ = gameState.places[id].body.z;
    keepPartyPlace = 1;
    mapChange = -1;
    gameState.partyDir = (s16)( gameState.places[id].body.dir / 3 );
    if ( gameState.map != gameState.charMaps[id] ) {
        gameState.map = gameState.charMaps[id];
        mapChangeFlags = MAPCHGF_SET | MAPCHGF_LOAD;
    } else {
        mapChangeFlags = MAPCHGF_SET;
    }
    returnArea = -1;
}

/*
================
Game_SetTool

Selects tool slot tool (gameChar_t.tools) of character ch
================
*/
void Game_SetTool( s32 ch, s32 tool )
{
    gameChar_t *c;

    c = &gameState.chars[ch];
    if ( c->tool != tool ) {
        c->tool = tool;
    }
}

/*
================
Fld_SetMap

n >= 0: the map of the party (gameState.map and each member's charMaps); n < 0: the entry
teleportPlace (-n - 1) of teleportPlaces that Fld_StepEscape uses while worldMode is set (the spell
Teleport: Menu_OptionPageUpdate's OPTION_TELEPORT)
================
*/
void Fld_SetMap( s32 n )
{
    s32 i;

    if ( n >= 0 ) {
        gameState.map = n;
        for ( i = 0; i < partySize; i++ ) {
            gameState.charMaps[gameState.party.ids[i]] = n;
        }
    } else {
        teleportPlace = ABS( n ) - 1;
    }
}

/*
================
Fld_Init

Sets up the field state: mode 0 for a new party (from the map's header when newGame is set),
then the characters' places; otherwise the player record, the leader's trail and the animations
================
*/
void Fld_Init( s32 mode )
{
    gameState_t     *game;
    fldPlayer_t     *pl;
    fldPlace_t      *rec;
    s32             i;

    leaderSpeed = worldMode ? 0x100 : 0x200;
    dashMaxSpeed = worldMode ? 0x200 : 0x400;
    vehicleBoarded = 0;
    game = &gameState;
    if ( mode == 0 ) {
        if ( newGame != 0 ) {
            partySize = 0;
            for ( i = 0; i < 3; i++ ) {
                gameState.party.ids[i] = fldMap.header->party[i];
                if ( gameState.party.ids[i] >= 0 ) {
                    partySize++;
                }
            }
            if ( partySize >= 2 ) {
                for ( i = 0; i < partySize; i++ ) {
                    gameState.partyRoles[gameState.party.ids[i]] = i + 1;
                }
            }
            for ( i = 0; i < 3; i++ ) {
                gameState.chars[i].condition = rand() % 3 + 1;
            }
        }
        for ( i = 0; i < 3; i++ ) {
            rec = &game->places[i];
            rec->body.flags = BODYF_IN_VIEW | BODYF_SHOWN | BODYF_SOLID | BODYF_TINTED;
            if ( Game_FindInParty( i ) ) {
                rec->body.x = game->partyX;
                rec->body.z = game->partyZ;
                rec->body.y = 0;
                rec->body.dir = game->partyDir * 3;
            }
            rec->body.facing = -1;
            rec->body.centreZ = -4;
            rec->body.centreX = 0;
            rec->body.width = 16;
            rec->body.depth = 16;
            rec->body.fracZ = 0;
            rec->body.fracX = 0;
            rec->touchedFlags = 0;
            rec->lastTouched = 0;
            rec->touched = 0;
            rec->body.layer = 0;
            rec->body.speed = leaderSpeed;
        }
    } else {
        partySize = 0;
        for ( i = 0; i < 3; i++ ) {
            if ( gameState.party.ids[i] >= 0 ) {
                partySize++;
            }
        }
        pl = &fldPlayer;
        game->player = pl;
        game->leaderMove = &fldLeaderMove;
        game->leader = &game->places[game->party.ids[0]];
        fldLeaderMove.script = NULL;
        fldLeaderMove.step = NULL;
        fldLeaderMove.fallBehind = 0;
        fldLeaderMove.fallScaleX = 0x1000;
        fldLeaderMove.fallScaleY = 0x1000;
        if ( worldMode ) {
            game->leader->body.flags |= BODYF_SCALED;
            fldLeaderMove.scale.y = fldLeaderMove.scale.x = 0xC00;
        } else {
            fldLeaderMove.scale.y = fldLeaderMove.scale.x = 0x1000;
        }
        pl->dir = pl->prevDir = game->leader->body.dir;
        pl->layer = fldLayers;
        pl->dash.state = pl->dash.stage = pl->dash.speed = pl->lift.actor
            = pl->lift.state = pl->knock.state = pl->drop
            = pl->mode.state = pl->jump = pl->bounce
            = pl->act.state = 0;
        pl->mode.chars[0].wait = -1;
        pl->ground = pl->attr = pl->prevAttr = pl->tile
            = pl->effects = pl->vehicle = pl->spellTime = pl->escape
            = pl->invisible = pl->curse = pl->strips
            = pl->hurtTime = 0;
        pl->tileX = game->leader->body.x >> 4;
        pl->tileZ = game->leader->body.z >> 4;
        for ( i = 0; i < 16; i++ ) {
            leaderTrailX[i] = game->leader->body.x;
            leaderTrailZ[i] = game->leader->body.z;
        }
        for ( i = 23; i >= 0; i-- ) {
            momentum[i] = 0;
        }
        leaderId = -1;
        Fld_SetLeader( game->party.ids[0] );
        Fld_InitAnim( &pl->anim, 0x68, 0, 0, 8, 0 );
        pl->anim.r = pl->anim.g = pl->anim.b = 0x80;
        Fld_InitAnim( &leaderShadow, 0x25A, 0, 0, 0x10A, 0 );
        leaderShadow.r = leaderShadow.g = leaderShadow.b = 0x80;
        Fld_InitAnim( &liftShadow, 0x25A, 0, 0, 0x10A, 0 );
        liftShadow.r = liftShadow.g = liftShadow.b = 0x80;
        leaderClutShown = -1;
        leaderCellShown = -1;
    }
    windowsOn = 0;
    windowsDelay = 0;
    toolRequest = 0;
}

/*
================
func_80030ED8

1 while the party leader has flag 0x1 without 0x80 (not falling) and no drop runs (no
caller)
================
*/
s32 func_80030ED8( void )
{
    return ( gameState.leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) ) == BODYF_IN_VIEW
           && gameState.player->drop == 0;
}

/* ===== Momentum ===== */

/*
================
Fld_ClearMomentum

Clears the leader's speed in every direction (momentum)
================
*/
void Fld_ClearMomentum( void )
{
    s32 i;

    for ( i = 23; i >= 0; i-- ) {
        momentum[i] = 0;
    }
}

/*
================
Fld_DecayMomentum

Slows the leader's speed in every direction but skip by n, not below 0
================
*/
void Fld_DecayMomentum( s32 skip, s32 n )
{
    s32 i;

    for ( i = 0; i < 24; i++ ) {
        if ( i != skip && momentum[i] != 0 ) {
            momentum[i] -= n;
            if ( momentum[i] < 0 ) {
                momentum[i] = 0;
            }
        }
    }
}

/*
================
Fld_OtherMomentum

The bits of half the leader's speed in every direction but skip, 0 on a world map (worldMode
bit 0)
================
*/
s32 Fld_OtherMomentum( s32 skip )
{
    s32 bits;
    s32 i;

    bits = 0;
    if ( !( worldMode & 1 ) ) {
        for ( i = 0; i < 24; i++ ) {
            if ( i != skip ) {
                bits |= momentum[i] / 2;
            }
        }
    }
    return bits;
}

/*
================
Fld_AnyMomentum

Not 0 while the leader has speed in any direction
================
*/
s32 Fld_AnyMomentum( void )
{
    s32 bits;
    s32 i;

    bits = 0;
    for ( i = 0; i < 24; i++ ) {
        bits |= momentum[i];
    }
    return bits;
}

/* ===== Steps: the leader's script, the turn, the input ===== */

/*
================
Fld_StepLeaderScript

Steps the party leader's script (fldLeaderMove): each step is two bytes, a direction and its
frames; 0xFD flips the leader's flag 0x4, 0xF0 sets the player's mode, 0xFE loops and 0xFF
ends it. Returns the step's low nibble
================
*/
s32 Fld_StepLeaderScript( gameState_t *game, s32 v )
{
    fldLeaderMove_t   *rec;
    fldPlace_t      *pos;
    s32             c;
    u8              step;

    rec = game->leaderMove;
    pos = game->leader;
    c = *rec->step;
    if ( rec->frames == 0 || --rec->frames == 0 ) {
        rec->step += 2;
        while ( *rec->step == 0xFD ) {
            pos->body.flags ^= BODYF_SOLID;
            rec->step++;
        }
        if ( *rec->step == 0xF0 ) {
            game->player->mode.state = rec->step[1];
            rec->step += 2;
        }
        if ( *rec->step == 0xFE ) {
            rec->step = rec->script;
        }
        if ( *rec->step == 0xFF ) {
            if ( pos->body.facing >= 0 ) {
                pos->body.dir = game->player->dir = pos->body.facing;
            }
            pos->body.flags |= BODYF_SOLID;
        } else {
            rec->frames = rec->step[1];
            step = *rec->step;
            c = step & 0xF;
            pos->body.facing = ( step & 0x80 ) ? ( ( step >> 4 ) & 7 ) * 3 : -1;
        }
    }
    return c;
}

/*
================
Fld_FaceTarget

Turns the party leader towards the target place moveTarget: every 30 frames the sectorDirs
direction of Fld_Direction8 to it, kept in between; without a place (x or z 0) the leader loses
flags 0x1100 and keeps dir
================
*/
s32 Fld_FaceTarget( gameState_t *game, s32 dir )
{
    fldPlace_t *pos;

    pos = game->leader;
    if ( moveTarget.toX == 0 || moveTarget.toZ == 0 ) {
        moveTarget.turnTime = 0;
    }
    if ( moveTarget.turnTime != 0 ) {
        dir = moveTarget.dir;
    } else if ( moveTarget.toX == 0 && moveTarget.toZ == 0 ) {
        pos->body.flags &= ~( BODYF_SCRIPTED | BODYF_TO_TARGET );
    } else {
        dir = sectorDirs[Fld_Direction8( pos->body.x - moveTarget.x,
                                        pos->body.z - moveTarget.z )];
        moveTarget.turnTime = 30;
        moveTarget.dir = dir;
    }
    return dir;
}

/*
================
Fld_IsPlayerBusy

1 while the player is busy
================
*/
s32 Fld_IsPlayerBusy( void )
{
    fldPlayer_t     *pl;
    s32             busy;

    pl = gameState.player;
    busy = 0;
    if ( pl->dash.state == 1 || pl->knock.state != 0
         || ( gameState.leader->body.flags & BODYF_FALLING ) || pl->jump != 0 || pl->bounce != 0
         || pl->drop != 0 || ( pl->lift.state != 0 && pl->lift.state != 3 )
         || pl->escape != 0 || pl->invisible == 1 || pl->invisible == 3 ) {
        busy = 1;
    }
    return busy;
}


/*
================
Fld_ShuffleDirPads

Shuffles the pad bits dirPadBits[i][0] at random from the plain column [1] (fld_layer, when a
map starts)
================
*/
void Fld_ShuffleDirPads( void )
{
    s32 used[4] = { 0, 0, 0, 0 };
    s32 i;
    s32 k;

    for ( i = 0; i < 4; i++ ) {
        k = rand() & 3;
        while ( used[k] ) {
            k = ( k + 1 ) & 3;
        }
        used[k] = 1;
        dirPadBits[i][0] = dirPadBits[k][1];
    }
}

/*
================
Fld_StepInput

One step of Fld_RunPlayer's chain: the player's input. Pad bit 0x80000 also sets the mouse.
Unless the player is busy, the pad turns the player per dirPadBits (the plain column while the
leader is in flag 0x100, the message block is up or the leader lacks character flag 8, else the
shuffled one). On vehicle kind 0 or 2 the leader is put on the vehicle actor once
(vehicleBoarded); in the flying vehicle (kind 1) 0x200000 and 0x80000 raise and lower the flight
level flightLevel, flightView steps towards flightViews's record of it, and on its way up or down
the party takes off or lands. Then 0x200000 lifts the touched actor (lift) or throws it
================
*/
s32 Fld_StepInput( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t         *pl;
    fldLift_t           *lift;
    fldActor_t          *actor;
    s32                 alt;
    s16                 n;
    s32                 prev;
    s32                 moved;
    s32                 hits;
    s32                 z;
    s32                 dir;
    s32                 d;

    pl = game->player;
    lift = &pl->lift;
    if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) && ( v & 0x80000 ) ) {
        SetMouse( 1, 0x138, 0x18 );
    }
    if ( Fld_IsPlayerBusy() ) {
        return v;
    }
    if ( pl->act.state != 0 || toolRequest != 0 ) {
        return 0;
    }
    alt = 0;
    if ( ( game->leader->body.flags & BODYF_SCRIPTED ) || scriptBlock.walkOnly != 0
         || !( gameState.chars[gameState.party.ids[0]].states & 0x8 ) ) {
        alt = 1;
    }
    if ( pl->vehicle <= 0 || pl->vehicleKind != 1 ) {
        if ( v & dirPadBits[0][alt] ) {
            *p = -1;
            if ( ( v & 0x4 ) && alt ) {
                pl->dir = 21;
            } else if ( ( v & 0x8 ) && alt ) {
                pl->dir = 3;
            } else {
                pl->dir = 0;
            }
        }
        if ( v & dirPadBits[1][alt] ) {
            *p = -1;
            pl->dir = ( v & 0x4 ) && alt ? 15 : ( v & 0x8 ) && alt ? 9 : 12;
        }
        if ( v & dirPadBits[2][alt] ) {
            *p = -1;
            pl->dir = ( v & 0x1 ) && alt ? 21 : ( v & 0x2 ) && alt ? 15 : 18;
        }
        if ( v & dirPadBits[3][alt] ) {
            *p = -1;
            pl->dir = ( v & 0x1 ) && alt ? 3 : ( v & 0x2 ) && alt ? 9 : 6;
        }
    }
    if ( pl->vehicle != 0 ) {
        if ( pl->vehicleKind == 0 || pl->vehicleKind == 2 ) {
            if ( vehicleBoarded == 0 && !( runFlags & RUNF_SCRIPT ) ) {
                n = ABS( pl->vehicle );
                actor = Fld_GetActor( n - 1 );
                game->leader->body.dir = actor->body.facing;
                Fld_PlaceParty( actor->body.x, actor->body.z, -1 );
                vehicleBoarded = 1;
                if ( pl->vehicleKind == 2 ) {
                    game->player->dir = game->leader->body.dir;
                    game->leader->body.speed = leaderSpeed;
                }
                Fld_HideVehicle( pl->vehicleKind );
            }
        } else if ( pl->vehicleKind == 1 ) {
            prev = flightView[2];
            moved = 0;
            if ( v & 0x200000 ) {
                if ( flightLevel < game->vehicles[1].maxLevel + 1 ) {
                    flightLevel++;
                    v &= ~0x200000;
                    if ( flightLevel == 1 ) {
                        Snd_Play( 0x40003 );
                    }
                }
            }
            if ( v & 0x80000 ) {
                if ( flightLevel > 0 ) {
                    flightLevel--;
                    v &= ~0x80000;
                    if ( flightLevel == 0 ) {
                        Snd_Play( 0x40004 );
                    }
                }
            }
            if ( flightView[0] < flightViews[flightLevel][0] ) {
                moved = 1;
                flightView[0] += 8;
            }
            if ( flightView[0] > flightViews[flightLevel][0] ) {
                moved = 1;
                flightView[0] -= 8;
            }
            if ( flightView[1] < flightViews[flightLevel][1] ) {
                moved = 1;
                flightView[1] += 1;
            }
            if ( flightView[1] > flightViews[flightLevel][1] ) {
                moved = 1;
                flightView[1] -= 1;
            }
            if ( flightView[2] < flightViews[flightLevel][2] ) {
                moved = 1;
                flightView[2] += 0x40;
            }
            if ( flightView[2] > flightViews[flightLevel][2] ) {
                moved = 1;
                flightView[2] -= 0x40;
            }
            if ( moved ) {
                n = ABS( pl->vehicle );
                actor = Fld_GetActor( n - 1 );
                game->leader->body.y = flightView[2] / 2;
                if ( flightView[2] != 0 ) {
                    if ( prev == 0 ) {
                        game->leader->body.layer = 1;
                        game->leader->body.x = actor->body.x;
                        game->leader->body.z = actor->body.z;
                        Fld_HideActor( n - 1, BODYF_SHOWN );
                        game->leader->body.dir = pl->dir = actor->body.facing;
                        Fld_ClearMomentum();
                        Fld_SetViewSize( WORLDF_FLYING | 1 );
                        Fld_PlaceLayer( game->player->layer );
                        Gfx_ResetView( &fldView );
                        Gfx_SetView( &fldView );
                        Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0, 0, 0, 2, -12 );
                        Fld_StartViewZoom();
                    } else if ( flightView[2] == flightViews[1][2]
                                && game->vehicles[pl->vehicleKind].maxLevel != 0 ) {
                        Fld_ReadTileAhead( game, 0, 0 );
                        if ( groundAhead[0] == 0x3000 ) {
                            flightLevel = 2;
                            flightView[2] -= 0x40;
                        }
                    }
                } else {
                    hits = 0;
                    z = game->leader->body.z;
                    dir = pl->dir;
                    game->leader->body.z = z + 8;
                    for ( d = 0; d < 24; d += 3 ) {
                        pl->dir = d;
                        hits |= Fld_ReadTileAhead( game, 0x800, 0 );
                    }
                    game->leader->body.z = z;
                    pl->dir = dir;
                    Fld_ReadTileAhead( game, 0, 0 );
                    if ( ( hits & 0xFFF00000 ) || groundAhead[0] == 0x1000
                         || Fld_LeaderHitsActor( 0, 0 ) ) {
                        flightLevel = 1;
                        Snd_Play( 0x40003 );
                        flightView[2] -= 0x40;
                    } else {
                        game->leader->body.layer = 0;
                        Fld_ShowActor( n - 1, BODYF_SHOWN );
                        Fld_PlaceActor( n - 1, game->leader->body.x,
                                       game->leader->body.z, -1,
                                       game->leader->body.layer, 0, -1 );
                        actor->body.dir = actor->body.facing = pl->dir;
                        Fld_FaceActor( actor, 0 );
                        pl->vehicle = 0;
                        game->vehicles[pl->vehicleKind].x = actor->body.x;
                        game->vehicles[pl->vehicleKind].z = actor->body.z;
                        game->vehicles[pl->vehicleKind].dir = actor->body.facing;
                        Fld_SetViewSize( 1 );
                        Fld_PlaceLayer( game->player->layer );
                        Gfx_ResetView( &fldView );
                        Gfx_SetView( &fldView );
                        Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0, 0, 0, 2, -12 );
                    }
                }
                Gfx_SetScreenOffset();
                Gfx_ResetView( &fldView );
                Fld_RedrawLayers( 60 );
            }
        }
    }
    if ( lift->actor != 0 && ( v & 0x200000 ) ) {
        n = ABS( lift->actor );
        actor = Fld_GetActor( n - 1 );
        if ( lift->actor > 0 ) {
            lift->unk_6 = 0;
            lift->state = 1;
            // always 10 here; retail still reloads unk_6 after clearing it
            lift->timer = lift->unk_6 ? 55 : 10;
            Fld_InitAnim( &actor->anim, actor->def->altAnim / 100 + 400,
                           actor->def->altAnim % 100, 0, actor->anim.flags, 0 );
            if ( actor->flags & ACTF_LIFT_SCRIPT ) {
                Fld_StartActorScript( actor->def->kind, 0x1E8, actor );
            }
        } else {
            actor->body.flags |= BODYF_PASSES_LEADER;
            lift->state = 4;
            lift->timer = 6;
        }
        v &= ~0x200000;
    }
    return v;
}

/*
================
Fld_StepTurn

One step of Fld_RunPlayer's chain: turns the party leader one step a frame (every other or
fourth frame while slowed) toward the player's direction, the short way round
================
*/
s32 Fld_StepTurn( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t     *pl;
    fldPlace_t      *pos;
    s32             turn;
    s32             d;

    pl = game->player;
    if ( pl->knock.state != 0 || pl->jump != 0 ) {
        return v;
    }
    pos = game->leader;
    turn = 0;
    if ( pl->dir != pos->body.dir ) {
        if ( flightView[2] != 0 && pl->vehicle != 0 ) {
            turn = ( ++turnFrame % 4 ) == 0;
        } else if ( pl->dash.state == 0 || ++turnFrame % 2 == 0 ) {
            turn = 1;
        }
    }
    if ( turn ) {
        // the step down stores twice, as retail: the decremented value, then that % 24
        d = pl->dir - pos->body.dir;
        if ( ABS( d ) == 12 ) {
            pos->body.dir++;
            pos->body.dir %= 24;
        } else if ( ABS( d ) > 12 ) {
            if ( d > 0 ) {
                pos->body.dir = ( pos->body.dir != 0 ? --pos->body.dir : 23 ) % 24;
            } else {
                pos->body.dir++;
                pos->body.dir %= 24;
            }
        } else if ( ABS( d ) < 12 ) {
            if ( d > 0 ) {
                pos->body.dir++;
                pos->body.dir %= 24;
            } else {
                pos->body.dir = ( pos->body.dir != 0 ? --pos->body.dir : 23 ) % 24;
            }
        }
    }
    if ( pos->body.dir != pl->prevDir ) {
        pos->body.fracX = 0;
        pos->body.fracZ = 0;
        pl->prevDir = pos->body.dir;
    }
    return v;
}

/* ===== Steps: the lift ===== */

/*
================
Fld_IsLiftThrown

1 once the lifted actor is thrown or dropped (lift.state 4 on)
================
*/
s32 Fld_IsLiftThrown( void )
{
    return gameState.player->lift.state >= 4;
}

/*
================
Fld_GrabActor

Grabs the actor the party leader touches (the lift), with sound 0x2B, unless its flag
0x80000000 is set or it overlaps noCarryQuarters
================
*/
void Fld_GrabActor( gameState_t *game )
{
    if ( !( Fld_GetActor( game->leader->touched - 1 )->flags & ACTF_LOOSE )
         && noCarryQuarters == 0 ) {
        game->player->lift.actor = game->leader->touched;
        Snd_PlayPanned( 0x2B, leaderScreenX );
    }
}

/*
================
Fld_DropLift

Lets the lifted actor go: clears the lift, the leader's touched and the actor's flag 0x8
================
*/
void Fld_DropLift( gameState_t *game )
{
    fldPlayer_t *pl;
    fldActor_t *actor;

    pl = game->player;
    if ( pl->lift.actor != 0 ) {
        actor = Fld_GetActor( ABS( pl->lift.actor ) - 1 );
        pl->lift.actor = 0;
        pl->lift.state = 0;
        gameState.leader->touched = 0;
        actor->held = 0;
        actor->body.flags &= ~BODYF_CARRIED;
    }
}

/*
================
Fld_StepLift

One step of Fld_RunPlayer's chain: the actor the player carries (lift.actor, its id + 1, set by
Fld_GrabActor): 1 grabs it, 2 lifts it to height 23 while the anim plays out, 4 waits, 5
throws it in the leader's direction (liftThrowDir) until it lands, 6 drops it. From state 2 on
it moves with the player and its shadow liftShadow is placed under it on screen
================
*/
s32 Fld_StepLift( gameState_t *game, s32 v, s32 *p )
{
    fldLift_t           *lift;
    fldActor_t          *actor;
    fldAnim_t           *anim;
    fldAnimEntry_t *entry;
    s16                 id;
    s16                 hit;
    s32                 dir;
    s32                 angle;
    s32                 x;
    s32                 z;
    s32                 dx;
    s32                 dz;
    s32                 done;

    lift = &game->player->lift;
    if ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return v;
    }
    id = ABS( lift->actor );
    if ( id == 0 ) {
        return v;
    }
    actor = Fld_GetActor( id - 1 );
    switch ( lift->state ) {
    case 1:
        actor->body.flags |= BODYF_CARRIED;
        lift->actor = -id;
        lift->dx = ABS( game->leader->body.x - actor->body.x );
        lift->dz = ABS( game->leader->body.z - actor->body.z );
        lift->height = 0;
        lift->timer--;
        if ( lift->timer == 0 ) {
            lift->state = 2;
        }
        break;
    case 2:
        STEP_DOWN( lift->dx, 0, 2 );
        STEP_UP( lift->dx, 0, 2 );
        STEP_DOWN( lift->dz, 0, 2 );
        STEP_UP( lift->dz, 0, 2 );
        STEP_UP( lift->height, 23, 4 );
        if ( !( lift->dx | lift->dz ) && lift->height == 23 ) {
            anim = &game->player->anim;
            entry = &anim->entries[anim->entry];
            if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count && anim->loops == 1 )
                 || anim->hold >= 0x7000 ) {
                lift->state = 3;
            }
        }
        break;
    case 4:
        lift->timer--;
        if ( lift->timer == 0 ) {
            lift->dx = 8;
            lift->dz = 8;
            lift->state = 5;
            liftThrowDir = game->leader->body.dir;
        }
        break;
    case 5:
        // x and z are set again below the switch; these values are never used. Retail keeps
        // both calls and a branch between them (the rounding of / 4096, removed later as dead):
        // without it the /3 constant lives in one block and takes $s0 from lift
        x = rsin( (s16)( game->player->dir / 3 ) << 9 ) / 4096;
        z = rcos( (s16)( game->player->dir / 3 ) << 9 ) / 4096;
        lift->dx += 5;
        lift->dz += 5;
        STEP_DOWN( lift->height, 0, lift->timer >> 2 );
        lift->timer++;
        if ( lift->height == 0 ) {
            lift->state = 6;
        }
        break;
    case 6:
        if ( actor->flags & ( ACTF_BREAK_SCRIPT | ACTF_LAND_SCRIPT ) ) {
            // BUG: x and z are set only below, after the switch
            hit = Fld_FindHitActor( &actor->body, x - actor->body.x, z - actor->body.z,
                                 0 );
            if ( hit != 0 ) {
                scriptBlock.vars[14].n = Fld_GetActor( hit - 1 )->def->kind;
            } else {
                scriptBlock.vars[14].n = 0;
            }
        }
        Fld_DropLift( game );
        Fld_BreakActor( &actor->body, actor, actor->def->breakKind );
        break;
    }
    if ( lift->state < 2 ) {
        return v;
    }
    if ( lift->state >= 5 ) {
        dir = liftThrowDir;
    } else {
        dir = game->player->dir;
    }
    angle = dir / 3 << 9;
    x = game->leader->body.x + rsin( angle ) * lift->dx / 4096;
    z = game->leader->body.z - rcos( angle ) * lift->dz / 4096;
    done = 0;
    if ( Fld_IsLiftThrown() ) {
        dx = x - actor->body.x;
        dz = z - actor->body.z;
        if ( !( game->leader->body.flags & BODYF_SOLID ) ) {
            dx = dz = 0;
        } else {
            Fld_BlockStep( &actor->body, &dx, &dz, 1 );
        }
        if ( dx != x - actor->body.x || dz != z - actor->body.z ) {
            scriptBlock.vars[14].n = 0;
            Fld_DropLift( game );
            Fld_BreakActor( &actor->body, actor, actor->def->breakKind );
            done = 1;
        } else {
            hit = Fld_FindHitActor( &actor->body, dx, dz, 1 );
            if ( hit != 0 ) {
                if ( actor->flags & ( ACTF_BREAK_SCRIPT | ACTF_LAND_SCRIPT ) ) {
                    scriptBlock.vars[14].n = Fld_GetActor( hit - 1 )->def->kind;
                }
                Fld_DropLift( game );
                Fld_BreakActor( &actor->body, actor, actor->def->breakKind );
                done = 1;
            }
        }
    }
    if ( !done ) {
        actor->body.x = x;
        actor->body.z = z;
        actor->body.y = -( lift->height << 5 );
        actor->body.layer = game->leader->body.layer;
        liftShadow.pos.vx = worldMode ? ( ( ( actor->body.x - game->player->layer->scrollX )
                                               & FLD_WORLD_MASK ) - viewW / 2 ) * scaleX
                                       : ( actor->body.x - game->player->layer->scrollX
                                           - viewW / 2 ) * scaleX;
        liftShadow.pos.vy = ( worldMode
                                 ? ( worldMode & WORLDF_FLYING
                                     ? -rsin( 0x400 - ( ( actor->body.z
                                                          - game->player->layer->scrollY )
                                                        & FLD_WORLD_MASK )
                                                      * ( 0x400 / viewRows ) / 16 )
                                           * viewH / 4096 + viewH / 2 - 24
                                     : ( ( actor->body.z - game->player->layer->scrollY )
                                         & FLD_WORLD_MASK ) - viewH / 2 )
                                 : actor->body.z - game->player->layer->scrollY
                                   - viewH / 2 ) * scaleY;
    }
    return v;
}

/* ===== Steps: the dash ===== */

/*
================
func_80032964

Empty (no caller)
================
*/
void func_80032964( void )
{
}

/*
================
Fld_StopDash

Stops the player's dash, with sound 0x2000C
================
*/
void Fld_StopDash( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->dash.state != 0 ) {
        Snd_Play( 0x2000C );
        pl->dash.state = 0;
        pl->dash.stage = 0;
        pl->dash.speed = 0;
    }
}

// The dash is fldDash_t (&pl->dash in $s1, as retail). Retail computes &groundSlipperyLast once
// into $s0 for its store before Fld_ReadTileAhead and its load after; cc1 does that only for an
// object it does not see as small data: this unit's view of it is a larger object (decision R,
// declaration at the top)
/*
================
Fld_StepDash

One step of Fld_RunPlayer's chain: the player's dash. Held 0x10000000 starts it (with
0x20000000) and builds its speed up to dashMaxSpeed; let go it slows by 0x20. On ground with
attribute 0x40000 (groundSlippery: it slides on) and in the flying vehicle the leader's speed per
direction (momentum) runs instead
================
*/
s32 Fld_StepDash( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t         *pl;
    fldPlace_t          *pos;
    fldDash_t           *dash;
    s32                 dir;
    s32                 up;
    s32                 down;
    s32                 max;
    s32                 held;

    pl = game->player;
    pos = game->leader;
    dash = &pl->dash;
    if ( pl->knock.state != 0 || pl->jump != 0 || pl->bounce != 0 || pl->lift.actor != 0
         || pl->escape != 0 ) {
        return v;
    }
    if ( ( worldMode & 1 ) || ( pl->act.state != 0 && pl->act.kind == TOOL_SKATES ) ) {
        groundSlippery = 0;
        groundSlipperyLast[0] = 0;
    } else {
        groundSlipperyLast[0] = groundSlippery;
        groundSlippery = Fld_ReadTileAhead( game, 0, 0 ) & 0x40000;
        if ( groundSlippery != groundSlipperyLast[0] && groundSlippery != 0 ) {
            Fld_ClearMomentum();
            Fld_StopDash( game );
        }
    }
    if ( ( worldMode != 0 && pl->vehicle != 0 ) || groundSlippery != 0 ) {
        dir = pl->dir;
        if ( groundSlippery != 0 ) {
            up = 8;
            down = 8;
            max = 0x400;
        } else {
            down = 16;
            up = 16;
            max = 0x600;
        }
        if ( pl->vehicle < 0 || groundSlippery != 0 ) {
            if ( v & 0x1000000F ) {
                if ( momentum[dir] < max && Fld_OtherMomentum( dir ) == 0 ) {
                    momentum[dir] += up;
                }
            } else if ( momentum[dir] != 0 ) {
                momentum[dir] -= down;
                if ( momentum[dir] < 0 ) {
                    momentum[dir] = 0;
                }
            }
        } else {
            momentum[dir] -= down;
            if ( momentum[dir] < 0 ) {
                momentum[dir] = 0;
            }
        }
        if ( Fld_AnyMomentum() != 0 ) {
            *p = -1;
            if ( worldMode & 1 ) {
                if ( flightView[2] < flightViews[1][2] ) {
                    if ( !( rand() & 7 ) ) {
                        pl->effects = 2;
                    }
                } else if ( !( rand() & 3 ) ) {
                    pl->effects = 4;
                }
            }
        }
        Fld_DecayMomentum( dir, down );
        return v;
    }
    held = v & 0x10000000;
    if ( dash->state < 2 && held ) {
        if ( dash->state == 0 ) {
            if ( dash->stage == 0 && ( v & 0x20000000 ) ) {
                dash->stage = 1;
            }
            if ( dash->stage != 0 ) {
                pos->body.speed = 0;
                dash->state = 1;
                dash->speed = dashMaxSpeed / 2;
            } else {
                pos->body.speed = leaderSpeed;
            }
        } else {
            dash->dir = pl->dir;
            if ( dash->speed < dashMaxSpeed ) {
                dash->speed += 16;
                if ( !( rand() & 7 ) ) {
                    pl->effects = 1;
                }
            } else {
                dash->stage = 3;
            }
            if ( dash->stage >= 2 ) {
                *p = -1;
            }
        }
    } else {
        if ( dash->state != 0 ) {
            dash->speed -= 32;
            if ( dash->speed <= 0 ) {
                dash->speed = 0;
                dash->state = 0;
                if ( held ) {
                    dash->stage = 2;
                } else {
                    dash->stage = 0;
                }
            } else {
                dash->state = 2;
                if ( !( rand() & 7 ) ) {
                    pl->effects = 1;
                }
            }
            if ( dash->stage >= 2 ) {
                v |= 0x10000000;
                *p = -1;
            } else if ( dash->speed > dashMaxSpeed / 2 ) {
                dash->speed = dashMaxSpeed / 2;
            }
        }
        if ( !( pos->body.flags & BODYF_SCRIPTED ) && pos->body.speed < leaderSpeed ) {
            if ( dash->state != 0 ) {
                pos->body.speed += 8;
            } else {
                pos->body.speed = leaderSpeed;
            }
        }
    }
    if ( !( pos->body.flags & BODYF_SCRIPTED )
         && ( ( pl->attr & 0x80000 ) || ( pos->touchedFlags & ACTF_PUSHED ) ) ) {
        Fld_StopDash( game );
        if ( pos->body.speed < 0x100 ) {
            pos->body.speed += 8;
        } else {
            pos->body.speed = 0x100;
        }
    }
    if ( dash->state != 0 ) {
        if ( !( rand() & 0xF ) ) {
            pl->effects = 1;
        }
        if ( pl->act.state == 0 && *p != 0 && dash->speed >= dashMaxSpeed / 2
             && VSYNC_EVERY( 7 ) ) {
            if ( ( ( pl->attr >> 4 ) & 0x3F ) == 1 ) {
                if ( footprintStepSound != 0 ) {
                    Snd_PlayPanned( footprintStepSound, leaderScreenX );
                }
            } else {
                Snd_PlayPanned( stepSound ? stepSound : 0x16, leaderScreenX );
            }
        }
    }
    return v;
}

/* ===== Steps: knock-back ===== */

/*
================
Fld_HurtParty

Takes amount from the hp of every party member (not below 1) and holds the player for time
frames (hurtTime), with sound hurtSound and a red flash
================
*/
void Fld_HurtParty( gameState_t *game, s32 amount, s32 time )
{
    fldPlayer_t     *pl;
    s32             i;

    pl = game->player;
    Snd_PlayPanned( hurtSound, leaderScreenX );
    pl->hurtTime = time;
    Gfx_SetFade( 0x60, 0, 0, 0, 0, 0, 1, -16 );
    for ( i = 0; i < partySize; i++ ) {
        if ( ( game->chars[game->party.ids[i]].hp -= amount ) <= 0 ) {
            game->chars[game->party.ids[i]].hp = 1;
        }
    }
}

/*
================
Fld_KnockBack

Knocks the player back (n > 0) or down (n < 0, also Fld_HurtParty): turns the player to face
away from the party leader's direction and starts the knock, with an optional screen shake
================
*/
void Fld_KnockBack( gameState_t *game, s32 shakeX, s32 shakeY, s32 n )
{
    fldPlayer_t         *pl;
    fldKnock_t          *knock;

    pl = game->player;
    knock = &pl->knock;
    if ( knock->state != 0 ) {
        return;
    }
    if ( pl->hurtTime != 0 && n < 0 ) {
        return;
    }
    if ( pl->act.state != 0 && pl->act.kind != TOOL_SKATES ) {
        return;
    }
    if ( toolRequest ) {
        return;
    }
    Fld_StopDash( game );
    if ( !worldMode || pl->vehicle == 0 ) {
        game->leader->body.speed = worldMode ? 0x80 : 0x100;
        knock->prevDir = pl->dir;
        pl->dir = ( game->leader->body.dir + 12 ) % 24;
        knock->speed = 32;
        knock->state = n;
        pl->effects = 1;
        if ( !worldMode ) {
            if ( shakeX ) {
                viewMotion.shakeX.half.step = 31;
                viewMotion.shakeX.half.start = 0;
            }
            if ( shakeY ) {
                viewMotion.shakeY.half.step = 31;
                viewMotion.shakeY.half.start = 0;
            }
        }
        if ( knock->state < 0 ) {
            Fld_HurtParty( game, knockBackDamage, 90 );
        } else {
            Snd_PlayPanned( 6, leaderScreenX );
        }
    } else {
        pl->effects = 1;
    }
}

/*
================
Fld_EndKnock

Ends the knock: the player's direction before it, the leader back on the ground and at
leaderSpeed
================
*/
void Fld_EndKnock( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->knock.state != 0 ) {
        pl->dir = pl->knock.prevDir;
        pl->knock.state = 0;
        pl->effects = 1;
        game->leader->body.y = flightView[2];
        footprintStepCount = 0;
        game->leader->body.speed = leaderSpeed;
    }
}
/*
================
Fld_IsDashFull

1 while the dash runs at its full stage (and, unless system flag 0x2, at dashMaxSpeed)
================
*/
s32 Fld_IsDashFull( gameState_t *game )
{
    if ( runFlags & RUNF_SCRIPT ) {
        return game->player->dash.state != 0 && game->player->dash.stage >= 2;
    }
    return game->player->dash.state != 0 && game->player->dash.stage >= 2
           && game->player->dash.speed >= dashMaxSpeed;
}

/*
================
Fld_StepKnock

One step of Fld_RunPlayer's chain: while the knock runs, moves the party leader's height
(body.y) by its speed (falling by 2 a frame) and ends with Fld_EndKnock
================
*/
s32 Fld_StepKnock( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->knock.state != 0 ) {
        *p = -1;
        if ( pl->knock.state > 0 ) {
            if ( pl->knock.state == 1 ) {
                game->leader->body.y -= pl->knock.speed;
                if ( ( pl->knock.speed -= 2 ) <= 0 ) {
                    pl->knock.speed = 0;
                    pl->knock.state++;
                }
                return v;
            }
        } else if ( pl->knock.state == -1 ) {
            game->leader->body.y -= pl->knock.speed;
            if ( ( pl->knock.speed -= 2 ) <= 0 ) {
                pl->knock.speed = 0;
                pl->knock.state--;
            }
            return v;
        }
        game->leader->body.y += pl->knock.speed;
        pl->knock.speed += 2;
        if ( game->leader->body.y >= flightView[2] ) {
            Fld_EndKnock( game );
        }
    }
    return v;
}

/* ===== Steps: jump, bounce, fall, drop ===== */

/*
================
Fld_StartJump

Starts the player's jump down a ledge of n (jumpCount) with sound 7, unless a jump runs or the
player is held (hurtTime); on a world map only effects' effect. Fld_StepLeader starts it after
31 frames of walking against a ledge
================
*/
void Fld_StartJump( gameState_t *game, s32 arg1, s32 arg2, s32 n )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->jump == 0 && pl->hurtTime == 0 ) {
        Fld_StopDash( game );
        if ( !worldMode ) {
            Snd_Play( 7 );
            game->leader->body.speed = 0x80;
            pl->jump = 1;
            pl->jumpCount = n;
            pl->jumpSpeed = 32;
            pl->effects = 1;
        } else {
            pl->effects = 1;
        }
    }
}

/*
================
Fld_EndJump

Ends the jump: the leader back on the ground
================
*/
void Fld_EndJump( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->jump != 0 ) {
        pl->jump = 0;
        pl->jumpCount = 0;
        game->leader->body.y = flightView[2];
    }
}

/*
================
Fld_StepJump

One step of Fld_RunPlayer's chain: the player's jump (jump): 1 rises by jumpSpeed (falling by
2), 2 falls back to flightView[2] and moves the leader down by jumpCount, 3 drops faster and lands
with a sound, 4 waits jumpCount frames before Fld_EndJump ends it
================
*/
s32 Fld_StepJump( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->jump == 0 ) {
        return v;
    }
    switch ( pl->jump ) {
    case 1:
        *p = -1;
        game->leader->body.y -= pl->jumpSpeed;
        if ( ( pl->jumpSpeed -= 2 ) <= 0 ) {
            pl->jumpSpeed = 0;
            pl->jump++;
        }
        break;
    case 2:
        *p = -1;
        game->leader->body.y += pl->jumpSpeed;
        pl->jumpSpeed += 2;
        if ( game->leader->body.y >= flightView[2] ) {
            game->leader->body.z
                += pl->jumpCount - ( game->leader->body.y - flightView[2] );
            game->leader->body.y -= pl->jumpCount * 32;
            pl->jump++;
        }
        break;
    case 3:
        *p = -1;
        game->leader->body.y += pl->jumpSpeed;
        pl->jumpSpeed += 4;
        if ( game->leader->body.y >= flightView[2] ) {
            Snd_Play( 0x16 );
            pl->jumpCount = 30;
            game->leader->body.y = flightView[2];
            game->player->effects = 1;
            pl->jump++;
        }
        break;
    case 4:
        if ( --pl->jumpCount == 0 ) {
            Fld_EndJump( game );
        }
        break;
    }
    return v;
}

/*
================
Fld_StartBounce

Starts the player's bounce (bounce), with sound 0x16; on a world map only effects' effect
================
*/
void Fld_StartBounce( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->bounce == 0 && pl->hurtTime == 0 ) {
        Fld_StopDash( game );
        if ( !worldMode ) {
            game->leader->body.speed = 0xAA;
            pl->bounce = 1;
            pl->bounceCount = 0;
            pl->bounceSpeed = 32;
            pl->effects = 1;
        } else {
            pl->effects = 1;
        }
        Snd_Play( 0x16 );
    }
}

/*
================
Fld_EndBounce

Ends the bounce: the leader back on the ground
================
*/
void Fld_EndBounce( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->bounce != 0 ) {
        pl->bounce = 0;
        pl->bounceCount = 0;
        game->leader->body.y = flightView[2];
    }
}

/*
================
Fld_StepBounce

One step of Fld_RunPlayer's chain: the player's bounce (bounce): 1 rises by bounceSpeed (falling by
2), 2 falls back to flightView[2], 3 drops faster and on landing bounces again lower (bounceCount
counts the bounces; the third ends it, Fld_EndBounce), with sound 0x16
================
*/
s32 Fld_StepBounce( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->bounce == 0 ) {
        return v;
    }
    switch ( pl->bounce ) {
    case 1:
        *p = -1;
        game->leader->body.y -= pl->bounceSpeed;
        if ( ( pl->bounceSpeed -= 2 ) <= 0 ) {
            pl->bounceSpeed = 0;
            pl->bounce++;
        }
        break;
    case 2:
        *p = -1;
        game->leader->body.y += pl->bounceSpeed;
        pl->bounceSpeed += 2;
        if ( game->leader->body.y >= flightView[2] ) {
            game->leader->body.y -= pl->bounceCount * 32;
            pl->bounce++;
        }
        break;
    case 3:
        *p = -1;
        game->leader->body.y += pl->bounceSpeed;
        pl->bounceSpeed += 4;
        if ( game->leader->body.y >= flightView[2] ) {
            if ( ++pl->bounceCount >= 3 ) {
                Fld_EndBounce( game );
            } else {
                pl->bounceSpeed = 32 - pl->bounceCount * 4;
                pl->bounce = 1;
                game->leader->body.speed -= 32;
                if ( game->leader->body.speed < 0 ) {
                    game->leader->body.speed = 0;
                }
            }
            game->player->effects = 1;
            Snd_Play( 0x16 );
        }
        break;
    }
    return v;
}

/*
================
Fld_StartFall

Starts the party leader's fall (flag 0x80) into a hole, with sound 7, and ends the player's
action; fld_leaderanim starts it on ground kinds 2 and 3
================
*/
void Fld_StartFall( gameState_t *game )
{
    if ( !( game->leader->body.flags & BODYF_FALLING ) ) {
        Snd_Play( 7 );
        game->leader->body.flags |= BODYF_FALLING;
        game->player->escape = 0;
        game->player->anim.flags &= ~0x4;
        if ( game->player->act.state != 0 ) {
            game->player->act.state = 0;
            Fld_ResetTools();
            game->leader->body.flags |= BODYF_SOLID;
        }
    }
}

/*
================
Fld_EndFall

Ends the fall: clears flag 0x80 and the scales (fldLeaderMove)
================
*/
void Fld_EndFall( gameState_t *game )
{
    fldPlace_t      *pos;
    fldLeaderMove_t   *rec;

    pos = game->leader;
    rec = game->leaderMove;
    if ( pos->body.flags & BODYF_FALLING ) {
        pos->body.flags &= ~BODYF_FALLING;
        rec->fallBehind = 0;
        rec->fallScaleX = 0x1000;
        rec->fallScaleY = 0x1000;
    }
}

/*
================
Fld_StepFall

One step of Fld_RunPlayer's chain: while the party leader falls (flag 0x80), shrinks
fldLeaderMove's fall scales, turns the player by one step and moves the leader down every other
VSync
================
*/
s32 Fld_StepFall( gameState_t *game, s32 v, s32 *p )
{
    fldLeaderMove_t *rec;

    rec = game->leaderMove;
    if ( !( game->leader->body.flags & BODYF_FALLING ) ) {
        return v;
    }
    rec->fallScaleX -= 0x30;
    rec->fallScaleY -= 0x30;
    game->player->dir = ( game->player->dir + 1 ) % 24;
    game->leader->body.z += frameTimer.vsyncs & 1;
    return v;
}

/*
================
Fld_StartDrop

Starts the player's drop from above (drop): the leader 0x1700 above the ground, dropTimer 60
================
*/
void Fld_StartDrop( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->drop == 0 ) {
        pl->drop = 1;
        dropTimer = 60;
        game->leader->body.y = flightView[2] - 0x1700;
    }
}

/*
================
Fld_EndDrop

Ends the drop: the leader back on the ground
================
*/
void Fld_EndDrop( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->drop != 0 ) {
        pl->drop = 0;
        game->leader->body.y = flightView[2];
    }
}

/*
================
Fld_StepDrop

One step of Fld_RunPlayer's chain for the drop (drop): 1 lowers the party leader (body.y)
and turns the player until it reaches flightView[2], then shakes the screen; later the
countdown dropTimer ends it (Fld_EndDrop)
================
*/
s32 Fld_StepDrop( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->drop != 0 ) {
        if ( pl->drop == 1 ) {
            game->leader->body.y += 0x100;
            if ( game->leader->body.y >= flightView[2] ) {
                Snd_Play( 8 );
                game->leader->body.y = flightView[2];
                pl->drop = 2;
                game->player->effects = 1;
                viewMotion.shakeY.half.step = 31;
                viewMotion.shakeY.half.start = 0;
            } else {
                game->player->dir = ( game->player->dir + 1 ) % 24;
            }
        } else if ( --dropTimer == 0 ) {
            Fld_EndDrop( game );
        }
    }
    return v;
}

/* ===== Steps: the mode, the scale ===== */

/*
================
Fld_InitModeChar

Starts record i of the player's eight (mode.chars): its character by the pad bits of
Sys_GetPadActions (0x2000 random, 0x1000 by the party leader, else 'z'), when it starts and how it
drifts
================
*/
void Fld_InitModeChar( fldPlayerChar_t *e, s32 i )
{
    s32 pad;
    s32 n;

    pad = Sys_GetPadActions();
    if ( pad & 0x2000 ) {
        e->text[0] = rand() % 83 - 128;
    } else if ( pad & 0x1000 ) {
        switch ( gameState.party.ids[0] ) {
        case 0:
            e->text[0] = 0xD9;
            break;
        case 1:
            e->text[0] = 0xD8;
            break;
        case 2:
            e->text[0] = 0xD7;
            break;
        }
    } else {
        e->text[0] = 0x7A;
    }
    e->text[1] = 0;
    e->wait = ( pad & 0x3000 ) ? i * 12 : i * 16;
    e->rise = 0;
    e->riseSpeed = 32;
    e->sway = ( rand() & 7 ) - 3;
    n = ( rand() & 0xF ) + 8;
    e->swaySpeed = ( rand() & 1 ) ? n : -n;
}

/*
================
Fld_SetMode

Sets the player's mode (mode.state; a leader script's 0xF0 step sets it too): 2 plays sound
0x32 unless character 1 leads the party, 3 starts its eight records (Fld_InitModeChar)
================
*/
void Fld_SetMode( gameState_t *game, s16 mode )
{
    fldPlayerMode_t     *rec;
    s32                 i;

    rec = &game->player->mode;
    rec->state = mode;
    switch ( mode ) {
    case 2:
        if ( gameState.party.ids[0] != 1 ) {
            Snd_Play( 0x32 );
        }
        break;
    case 3:
        for ( i = 0; i < 8; i++ ) {
            Fld_InitModeChar( &rec->chars[i], i );
        }
        break;
    }
}

/*
================
Fld_ClearMode

Clears the player's mode
================
*/
void Fld_ClearMode( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->mode.state != 0 ) {
        pl->mode.state = 0;
    }
}

/*
================
Fld_StepMode

One step of Fld_RunPlayer's chain, after the mode's helpers; empty: passes v on unchanged
================
*/
s32 Fld_StepMode( gameState_t *game, s32 v, s32 *p )
{
    return v;
}

/*
================
Fld_SetPartyScale

Sets the party leader's sprite scale (fldLeaderMove.scale: x and y unless -1, and their speeds);
the scale applies while mode is -1 (flag 0x40). The script's Fld_ScrMoveActor for id 0
================
*/
void Fld_SetPartyScale( gameState_t *game, s16 mode, s16 x, s16 y, s16 speedX, s16 speedY )
{
    fldScale_t *scale;

    scale = &game->leaderMove->scale;
    if ( mode == -1 ) {
        game->leader->body.flags |= BODYF_SCALED;
    } else {
        game->leader->body.flags &= ~BODYF_SCALED;
    }
    if ( x != -1 ) {
        scale->x = x;
    }
    if ( y != -1 ) {
        scale->y = y;
    }
    scale->speedX = speedX;
    scale->speedY = speedY;
}

/*
================
Fld_StepPartyScale

One step of Fld_RunPlayer's chain: while the party leader has flag 0x40, moves
fldLeaderMove's scale by its speeds times the frame step, not below 0
================
*/
s32 Fld_StepPartyScale( gameState_t *game, s32 v, s32 *p )
{
    fldLeaderMove_t *rec;

    rec = game->leaderMove;
    if ( game->leader->body.flags & BODYF_SCALED ) {
        rec->scale.x += rec->scale.speedX * frameStep;
        rec->scale.y += rec->scale.speedY * frameStep;
        if ( rec->scale.x < 0 ) {
            rec->scale.x = 0;
        }
        if ( rec->scale.y < 0 ) {
            rec->scale.y = 0;
        }
    }
    return v;
}

/* ===== Steps: tints ===== */

/*
================
Fld_ClearTint

Ends a tint of body and anim: clears the fade flags (0x30 with flag, else 0x600), the colour
back to 0x80
================
*/
void Fld_ClearTint( fldBody_t *body, fldAnim_t *anim, s32 flag )
{
    if ( flag ) {
        body->flags &= ~( BODYF_FADE_OUT_BLEND | BODYF_FADE_IN_BLEND );
        anim->flags &= ~0x10;
        if ( !( body->flags & BODYF_TINTED ) ) {
            anim->flags &= ~0x8;
        }
    } else {
        body->flags &= ~( BODYF_FADE_IN | BODYF_FADE_OUT );
        if ( !( body->flags & BODYF_TINTED ) ) {
            anim->flags &= ~0x8;
        }
    }
    anim->r = anim->g = anim->b = 0x80;
}

/*
================
Fld_SetTint

Tints body and anim by mode: 0 fades the colour out, 1 fades it in, -1 sets r, g, b, -2 ends
it (Fld_ClearTint); flag picks the second set of flags (fld_actor's actors, the script's
Fld_ScrTint)
================
*/
void Fld_SetTint( fldBody_t *body, fldAnim_t *anim, s32 mode, s32 flag, u8 r, u8 g,
                    u8 b )
{
    switch ( mode ) {
    case 0:
        if ( flag ) {
            body->flags = ( body->flags & ~BODYF_FADE_IN_BLEND ) | BODYF_FADE_OUT_BLEND;
        } else {
            body->flags = ( body->flags & ~BODYF_FADE_IN ) | BODYF_FADE_OUT;
        }
        break;
    case 1:
        if ( flag ) {
            body->flags = ( body->flags | BODYF_FADE_IN_BLEND ) & ~BODYF_FADE_OUT_BLEND;
        } else {
            body->flags = ( body->flags | BODYF_FADE_IN ) & ~BODYF_FADE_OUT;
        }
        break;
    case -1:
        if ( flag ) {
            body->flags |= BODYF_TINTED;
            anim->flags |= 0x18;
        } else {
            body->flags |= BODYF_TINTED;
            anim->flags |= 0x8;
        }
        anim->r = r;
        anim->g = g;
        anim->b = b;
        break;
    case -2:
        Fld_ClearTint( body, anim, flag );
        break;
    }
}

/*
================
Fld_IsTintDone

Whether the colour fade of Fld_SetTint is over: with flags 0x410 when the colour is down to
0, with 0x220 when it is back at 0x80; 1 without flag 0x1
================
*/
s32 Fld_IsTintDone( fldBody_t *body, fldAnim_t *anim )
{
    s32 done;

    done = 0;
    if ( !( body->flags & BODYF_IN_VIEW ) ) {
        return 1;
    }
    if ( body->flags & ( BODYF_FADE_OUT_BLEND | BODYF_FADE_OUT ) ) {
        if ( anim->r == 0 && anim->g == 0 && anim->b == 0 ) {
            done = 1;
        }
    } else if ( body->flags & ( BODYF_FADE_IN_BLEND | BODYF_FADE_IN ) ) {
        if ( anim->r == 0x80 && anim->g == 0x80 && anim->b == 0x80 ) {
            done = 1;
        }
    } else {
        done = 1;
    }
    return done;
}

/*
================
Fld_StepTint

Steps the fade of Fld_SetTint by 4 a frame (not while system flags 0x20000004 hold the
field)
================
*/
void Fld_StepTint( fldBody_t *body, fldAnim_t *anim )
{
    if ( body->flags & ( BODYF_FADE_OUT_BLEND | BODYF_FADE_OUT ) ) {
        if ( body->flags & BODYF_FADE_OUT_BLEND ) {
            anim->flags |= 0x18;
        } else {
            anim->flags |= 0x8;
        }
        if ( !( runFlags & ( RUNF_SCREEN | RUNF_MENU ) ) ) {
            if ( anim->r != 0 ) {
                anim->r -= 4;
            }
            if ( anim->g != 0 ) {
                anim->g -= 4;
            }
            if ( anim->b != 0 ) {
                anim->b -= 4;
            }
        }
    } else if ( body->flags & ( BODYF_FADE_IN_BLEND | BODYF_FADE_IN ) ) {
        if ( body->flags & BODYF_FADE_IN_BLEND ) {
            anim->flags |= 0x18;
        } else {
            anim->flags |= 0x8;
        }
        if ( !( runFlags & ( RUNF_SCREEN | RUNF_MENU ) ) ) {
            if ( anim->r < 0x80 ) {
                anim->r += 4;
            }
            if ( anim->g < 0x80 ) {
                anim->g += 4;
            }
            if ( anim->b < 0x80 ) {
                anim->b += 4;
            }
        }
    } else {
        anim->flags &= ~0x10;
        if ( !( body->flags & BODYF_TINTED ) ) {
            anim->flags &= ~0x8;
        }
    }
}

/*
================
Fld_SetPartyTint

Fld_SetTint on the party leader's body and the player's animation
================
*/
void Fld_SetPartyTint( gameState_t *game, s32 mode, s32 flag, u8 r, u8 g, u8 b )
{
    fldPlace_t *pos;

    pos = game->leader;
    Fld_SetTint( &pos->body, &game->player->anim, mode, flag, r, g, b );
}

/*
================
Fld_IsPartyTintDone

Fld_IsTintDone on the party leader's body and the player's animation
================
*/
s32 Fld_IsPartyTintDone( gameState_t *game )
{
    return Fld_IsTintDone( &game->leader->body, &game->player->anim );
}

/*
================
Fld_StepPartyTint

One step of Fld_RunPlayer's chain: Fld_StepTint on the party leader's body and the player's
animation
================
*/
s32 Fld_StepPartyTint( gameState_t *game, s32 v, s32 *p )
{
    Fld_StepTint( &game->leader->body, &game->player->anim );
    return v;
}

/* ===== Steps: floors ===== */

/*
================
Fld_StepDamageFloor

One step of Fld_RunPlayer's chain: on ground with attribute bits 16-17 (1..3) and while nothing
else holds the player, Fld_HurtParty by 10, 100 or 500 (floorDamage) for 20 frames
================
*/
s32 Fld_StepDamageFloor( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t     *pl;
    s32             n;

    pl = game->player;
    if ( pl->hurtTime == 0 ) {
        if ( Fld_IsDebugWalk() ) {
            return v;
        }
        n = ( pl->attr >> 16 ) & 3;
        if ( n == 0 || pl->knock.state != 0 || ( game->leader->body.flags & BODYF_FALLING ) ) {
            return v;
        }
        if ( pl->act.state == 0
             || ( pl->act.kind != TOOL_SKATES
                  && ( pl->act.kind != TOOL_GRAPPLE || grappleState != 2 ) ) ) {
            Fld_HurtParty( game, floorDamage[n - 1], 20 );
        }
    }
    return v;
}

/*
================
Fld_StepPushFloor

One step of Fld_RunPlayer's chain: the direction in the ground's attribute bits 13-15 (1..4)
pushes the leader by 4 a frame (pushX, pushZ) and starts the sound pushFloorSound; with no
direction it stops the sound
================
*/
s32 Fld_StepPushFloor( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t     *pl;
    s32             dir;

    pl = game->player;
    if ( Fld_IsDebugWalk() ) {
        return v;
    }
    dir = ( pl->attr >> 13 ) & 7;
    if ( dir != 0 && pl->knock.state == 0 && ( pl->jump == 0 || pl->jump >= 4 )
         && ( pl->act.state == 0 || pl->act.kind != TOOL_SKATES ) ) {
        switch ( dir ) {
        case 1:
            pushX = 0;
            pushZ = -4;
            break;
        case 2:
            pushX = 4;
            pushZ = 0;
            break;
        case 3:
            pushX = 0;
            pushZ = 4;
            break;
        case 4:
            pushX = -4;
            pushZ = 0;
            break;
        }
        *p = 0;
        if ( VSYNC_EVERY( 3 ) ) {
            pl->effects = 1;
        }
        if ( pushFloorPlaying == 0 && pushFloorSound != 0 ) {
            Snd_Play( pushFloorSound );
            pushFloorPlaying = 1;
        }
    } else if ( dir == 0 ) {
        if ( pushFloorPlaying != 0 && pushFloorSound != 0 ) {
            Snd_Play( pushFloorSound | 0x20000 );
            pushFloorPlaying = 0;
        }
    }
    return v;
}

/* ===== Steps: the spells Escape, Invisible and Curse, the strips ===== */

/*
================
Fld_StopPlayerActs

Ends what the player does: the dash, the knock, the fall, the drop, the mode, the jump and a
skating action (the script's Fld_ScrAnimate, action 0)
================
*/
void Fld_StopPlayerActs( gameState_t *game )
{
    fldPlayer_t *pl;

    Fld_StopDash( game );
    Fld_EndKnock( game );
    Fld_EndFall( game );
    Fld_EndDrop( game );
    Fld_ClearMode( game );
    Fld_EndJump( game );
    pl = game->player;
    if ( pl->act.state != 0 && pl->act.kind == TOOL_SKATES ) {
        pl->act.state = 0;
    }
}

/*
================
Fld_StartEscape

Starts the spell Escape ("Warp to dungeon entrance", Spell_Escape): the player's escape runs
Fld_StepEscape, the leader's sprite cut into rows (flag 0x4)
================
*/
void Fld_StartEscape( gameState_t *game )
{
    fldPlayer_t *pl;

    pl = game->player;
    if ( pl->vehicle == 0 && pl->escape == 0 ) {
        pl->invisible = 0;
        pl->spellTime = 0;
        Fld_SetFootprints( 0 );
        pl->escape = 1;
        pl->anim.wave = 1;
        pl->anim.waveLevel = 0;
        pl->anim.waveMax = 2;
        pl->anim.flags |= 0x4;
        Fld_StopDash( game );
    }
}

/*
================
Fld_StepEscape

One step of Fld_RunPlayer's chain: Escape (escape) in five states. 1 counts the anim's waveLevel up
to 48 while leaderShadow fades down, then fades the screen out (state 2); 3 puts the party at the
entrance (with worldMode set, Teleport: the place teleportPlaces[teleportPlace] and the vehicles'
places there, else gameState.entranceX..) once the fade is done; 5 counts waveLevel back down and
fades leaderShadow up
================
*/
s32 Fld_StepEscape( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t     *pl;
    s32             id;
    s32             x;
    s32             z;

    pl = game->player;
    if ( pl->escape == 0 ) {
        return v;
    }
    switch ( pl->escape ) {
    case 1:
        pl->anim.waveLevel++;
        if ( pl->anim.waveLevel >= 48 ) {
            pl->escape = 2;
            Gfx_StartFade( 0 );
        }
        if ( leaderShadow.r >= 5 ) {
            leaderShadow.r -= 2;
        }
        if ( leaderShadow.g >= 5 ) {
            leaderShadow.g -= 2;
        }
        if ( leaderShadow.b >= 5 ) {
            leaderShadow.b -= 2;
        }
        // every frame: Fld_StepPushFloor's rate test (mask 3) with a mask of 0
        if ( VSYNC_EVERY( 0 ) ) {
            pl->effects = 16;
        }
        break;
    case 2:
        if ( Gfx_IsFading() == 0 ) {
            if ( worldMode == 0 ) {
                Fld_StartCommonScript( 2 );
            }
            pl->escape = 3;
        }
        break;
    case 3:
        if ( runFlags & RUNF_SCRIPT ) {
            break;
        }
        if ( worldMode != 0 ) {
            Fld_PlaceParty( teleportPlaces[teleportPlace].x, teleportPlaces[teleportPlace].z,
                            12 );
            if ( worldMode & 1 ) {
                x = teleportPlaces[teleportPlace].vehicle0X;
                z = teleportPlaces[teleportPlace].vehicle0Z;
                if ( gameState.vehicles[0].placed != 0 ) {
                    gameState.vehicles[0].x = x;
                    gameState.vehicles[0].z = z;
                }
                id = Fld_FindVehicle( 0 );
                if ( id > 0 ) {
                    Fld_PlaceActor( id - 1, x, z, -1, -1, -1, -1 );
                }
                x = teleportPlaces[teleportPlace].vehicle1X;
                z = teleportPlaces[teleportPlace].vehicle1Z;
                if ( gameState.vehicles[1].placed != 0 ) {
                    gameState.vehicles[1].x = x;
                    gameState.vehicles[1].z = z;
                }
                id = Fld_FindVehicle( 1 );
                if ( id > 0 ) {
                    Fld_PlaceActor( id - 1, x, z, -1, -1, -1, -1 );
                }
            }
        } else {
            game->partyX = game->entranceX;
            game->partyZ = game->entranceZ;
            game->partyDir = game->entranceDir;
            Fld_PlaceParty( game->partyX, game->partyZ, game->partyDir );
        }
        Fld_EnterLeaderRect( 0 );
        if ( worldMode == 0 ) {
            Fld_StartCommonScript( 9 );
        }
        pl->escape = 4;
        Gfx_StartFade( 1 );
        break;
    case 4:
        if ( Gfx_IsFading() == 0 ) {
            pl->escape = 5;
        }
        if ( VSYNC_EVERY( 0 ) ) {
            pl->effects = 32;
        }
        break;
    case 5:
        pl->anim.waveLevel--;
        if ( pl->anim.waveLevel <= 0 ) {
            pl->escape = 0;
            pl->dir = 12;
            pl->anim.flags &= ~0x4;
        }
        if ( leaderShadow.r < 0x80 ) {
            leaderShadow.r += 2;
        }
        if ( leaderShadow.g < 0x80 ) {
            leaderShadow.g += 2;
        }
        if ( leaderShadow.b < 0x80 ) {
            leaderShadow.b += 2;
        }
        if ( VSYNC_EVERY( 0 ) ) {
            pl->effects = 32;
        }
        break;
    }
    return v;
}

/*
================
Fld_StartInvisible

Starts the spell Invisible ("Decrease encounter rate", Spell_Invisible) for 1800 frames (the
player's invisible and spellTime; fld_encounter counts the steps to an encounter a quarter as fast),
the leader's sprite cut into waving rows
================
*/
void Fld_StartInvisible( gameState_t *game )
{
    fldPlayer_t     *pl;
    s32             i;

    pl = game->player;
    if ( pl->vehicle == 0 && pl->invisible == 0 ) {
        for ( i = 0; i < 24; i++ ) {
            stripSpeeds[i] = 0;
            stripOffsets[i] = 0;
        }
        pl->invisible = 1;
        pl->spellTime = 1800;
        pl->anim.wave = 1;
        pl->anim.waveLevel = 0;
        pl->anim.waveMax = 6;
        pl->anim.flags |= 0x4;
    }
}

/*
================
Fld_StepInvisible

One step of Fld_RunPlayer's chain: while Invisible runs and the player is free, 1
counts the anim's waveLevel up to 48 while the colour of leaderShadow fades down, 2 waits spellTime
frames, 3 counts waveLevel back down and fades the colour up to 0x80, then ends
================
*/
s32 Fld_StepInvisible( gameState_t *game, s32 v, s32 *p )
{
    if ( game->player->invisible == 0 ) {
        return v;
    }
    if ( game->player->strips != 0 || game->player->escape != 0
         || ( game->leader->body.flags & BODYF_FALLING ) ) {
        return v;
    }
    Fld_SetFootprints( 0x80 );
    game->player->anim.flags |= 0x4;
    switch ( game->player->invisible ) {
    case 1:
        if ( ++game->player->anim.waveLevel >= 48 ) {
            game->player->invisible = 2;
        }
        if ( leaderShadow.r >= 5 ) {
            leaderShadow.r -= 2;
        }
        if ( leaderShadow.g >= 5 ) {
            leaderShadow.g -= 2;
        }
        if ( leaderShadow.b >= 5 ) {
            leaderShadow.b -= 2;
        }
        break;
    case 2:
        if ( !( runFlags & RUNF_SCRIPT ) && --game->player->spellTime <= 0 ) {
            game->player->invisible = 3;
        }
        break;
    case 3:
        if ( --game->player->anim.waveLevel <= 0 ) {
            game->player->invisible = 0;
            game->player->anim.flags &= ~0x4;
            Fld_SetFootprints( 0 );
        }
        if ( leaderShadow.r < 0x80 ) {
            leaderShadow.r += 2;
        }
        if ( leaderShadow.g < 0x80 ) {
            leaderShadow.g += 2;
        }
        if ( leaderShadow.b < 0x80 ) {
            leaderShadow.b += 2;
        }
        break;
    }
    return v;
}

/*
================
Fld_StartCurse

Starts a curse: n > 0 the spell Curse ("Increase encounter rate", Spell_Curse; fld_encounter
counts the steps to an encounter 8 times as fast), n < 0 while a party member has character flag
2 (Fld_RunPlayer); fld_effect's Fld_EffectOrbit draws its circle
================
*/
void Fld_StartCurse( gameState_t *game, s32 n )
{
    if ( n > 0 ) {
        if ( game->player->curse == 0 ) {
            game->player->curse = n;
        } else if ( game->player->curse > 0 ) {
            game->player->curse = 2;
            game->player->spellTime = 1800;
        }
    } else {
        if ( game->player->curse == 0 ) {
            game->player->curse = n;
        } else if ( game->player->curse > 0 ) {
            game->player->curse = -2;
        }
    }
}

/*
================
Fld_EndCurse

Ends a curse that came from a party member (curse < 0): Fld_RunPlayer, once no member has
character flag 2
================
*/
void Fld_EndCurse( gameState_t *game )
{
    if ( game->player->curse < 0 ) {
        game->player->curse = 2;
        game->player->spellTime = 0;
    }
}

/*
================
Fld_StepCurse

One step of Fld_RunPlayer's chain: a pending curse of 1 or -1 (Fld_StartCurse) becomes 2 or
-2, for 1800 frames, and sets effects to 0x40
================
*/
s32 Fld_StepCurse( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t     *pl;
    s32             n;

    pl = game->player;
    n = pl->curse;
    if ( n == 0 ) {
        return v;
    }
    // guess: the active states 2 and -2 listed as a case of their own; the bytes show a case
    // below -1 (the n < 0 test after n == -1 is GCC's split of that case tree), -2 alone gives
    // the same code
    switch ( n ) {
    case -2:
    case 2:
        break;
    case -1:
    case 1:
        pl->curse = n * 2;
        game->player->spellTime = 1800;
        game->player->effects = 0x40;
        break;
    }
    return v;
}

/*
================
Fld_StartStrips

Starts the strips of the leader's sprite (strips = n + 1; the script's Fld_ScrAnimate, action
7): 3-pixel columns (anim.wave -3) that rise one by one (stripSpeeds, stripOffsets)
================
*/
void Fld_StartStrips( gameState_t *game, s32 n )
{
    fldPlayer_t     *pl;
    s32             i;

    pl = game->player;
    if ( pl->vehicle == 0 && pl->strips == 0 ) {
        for ( i = 0; i < 24; i++ ) {
            stripSpeeds[i] = 0;
            stripOffsets[i] = 0;
        }
        pl->strips = n + 1;
        pl->anim.wave = -3;
        pl->anim.waveLevel = 0;
        pl->anim.waveMax = 6;
        pl->anim.flags |= 0x204;
    }
}

/*
================
Fld_StepStrips

One step of Fld_RunPlayer's chain: the strips of the leader's sprite (Fld_StartStrips). State 1
sets one strip moving at random every 16 frames and moves the moving ones up until all 24 move,
then state 2 holds them for spellTime frames, state 3 brings them back and ends; the colour of
leaderShadow drops meanwhile and comes back. strips above 100 runs the states to the end in one
frame
================
*/
s32 Fld_StepStrips( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t     *pl = game->player;
    s32             n;      // RULE-EXCEPTION: R30, also the random first cell of state 1:
                            // retail keeps both in $a3 (one pseudo; a second local takes $a2,
                            // 6 words)
    s32             i;

    if ( pl->strips == 0 ) {
        return v;
    }
    switch ( pl->strips & 3 ) {
    case 1:
        for ( ;; ) {
            if ( ( ++pl->anim.waveLevel >> 4 ) & 1 ) {
                n = rand() % 24;
                for ( i = 0; i < 24; i++ ) {
                    if ( stripOffsets[( n + i ) % 24] == 0 ) {
                        stripSpeeds[( n + i ) % 24] = 8;
                        break;
                    }
                }
            }
            n = 0;
            for ( i = 0; i < 24; i++ ) {
                if ( stripSpeeds[i] != 0 ) {
                    n++;
                    stripOffsets[i] -= stripSpeeds[i]++ / 8;
                }
            }
            if ( n >= 24 ) {
                savedInvisibleTime = pl->spellTime;
                pl->spellTime = 120;
                pl->strips++;
            }
            if ( leaderShadow.r >= 5 ) {
                leaderShadow.r -= 2;
            }
            if ( leaderShadow.g >= 5 ) {
                leaderShadow.g -= 2;
            }
            if ( leaderShadow.b >= 5 ) {
                leaderShadow.b -= 2;
            }
            if ( pl->strips > 100 ) {
                if ( n < 24 ) {
                    continue;
                }
            } else if ( VSYNC_EVERY( 7 ) ) {
                pl->effects = 0x80;
            }
            break;
        }
        if ( pl->strips < 100 ) {
            break;
        }
        // fall through
    case 2:
        for ( ;; ) {
            if ( --pl->spellTime <= 0 ) {
                pl->strips++;
            } else {
                for ( i = 0; i < 24; i++ ) {
                    stripOffsets[i] -= stripSpeeds[i]++ / 8;
                }
            }
            if ( pl->strips > 100 ) {
                if ( --pl->spellTime <= 0 ) {
                    break;
                }
                continue;
            } else if ( VSYNC_EVERY( 7 ) ) {
                pl->effects = 0x80;
            }
            break;
        }
        break;
    case 3:
        n = 0;
        for ( i = 0; i < 24; i++ ) {
            if ( stripOffsets[i] == 0 ) {
                n++;
            } else {
                stripOffsets[i] += stripSpeeds[i]-- / 8;
                if ( stripOffsets[i] > 0 ) {
                    stripOffsets[i] = 0;
                }
            }
        }
        if ( n >= 24 ) {
            pl->strips = 0;
            pl->anim.flags &= ~0x204;
            if ( pl->invisible != 0 ) {
                pl->spellTime = savedInvisibleTime;
                pl->invisible = 1;
                pl->anim.wave = 1;
                pl->anim.waveLevel = 0;
                pl->anim.waveMax = 6;
                pl->anim.flags |= 0x4;
            }
        }
        if ( leaderShadow.r < 0x80 ) {
            leaderShadow.r += 2;
        }
        if ( leaderShadow.g < 0x80 ) {
            leaderShadow.g += 2;
        }
        if ( leaderShadow.b < 0x80 ) {
            leaderShadow.b += 2;
        }
        if ( VSYNC_EVERY( 7 ) ) {
            pl->effects = 0x100;
        }
        break;
    }
    return v;
}

/* ===== The walk ===== */

/*
================
Fld_StepLeader

Checks the party leader's step dx, dz for the frame and then takes it: on attribute 0x1C00
ground (Fld_ReadTileAhead) facing a straight direction it counts jumpCount and at 31 calls
Fld_StartJump, a blocked step knocks the player back (Fld_KnockBack); vehicle kind 0 is left when
the ground on both sides of it is 0x6000, kind 2 with pad bit 0x80000 when it is not 0x3000,
0x4000 or 0x5000. Then the leader moves and the other party members get its place
================
*/
// BUG: moved is read uninitialized when the first test fails (retail never writes $s7 on that
// path).
void Fld_StepLeader( gameState_t *game, s32 v, s32 dir, s32 *dx, s32 *dz, s32 walk )
{
    fldPlace_t          *rec;
    fldPlayer_t         *pl;
    fldActor_t          *actor;
    s32                 hit[4];
    s32                 ground;
    s32                 moved;          // RULE-EXCEPTION: R30, also the follower loop's counter
    s32                 x;
    s32                 z;
    s32                 px;
    s32                 pz;
    s32                 mx;
    s32                 mz;
    s32                 n;
    s32                 nx;
    s32                 nz;

    x = *dx;
    z = *dz;
    rec = game->leader;
    pl = game->player;
    if ( Fld_IsDebugWalk() == 0 ) {
        if ( flightView[2] >= flightViews[1][2] && ( rec->body.flags & BODYF_SOLID )
             && pl->jump == 0 ) {
            moved = Fld_BlockStep( &rec->body, dx, dz, 0 );
            if ( moved ) {
                momentum[pl->dir] = 0;
                if ( Fld_IsDashFull( game ) ) {
                    ground = Fld_ReadTileAhead( game, 0xC00, 0 );
                    if ( ( ground & 0x1C00 ) && pl->dir % 6 == 0 ) {
                        Fld_StartJump( game, x, z, ( ground >> 6 ) & 0x70 );
                    } else {
                        Fld_KnockBack( game, x, z, 1 );
                    }
                }
            } else if ( pl->dir % 6 == 0 && Fld_IsDashFull( game ) ) {
                if ( ( x != 0 && *dx == 0 ) || ( z != 0 && *dz == 0 ) ) {
                    Fld_KnockBack( game, x, z, 1 );
                }
            }
            if ( pl->vehicle != 0 && pl->vehicleKind == 1 ) {
                if ( ABS( x ) >= 4 || ABS( z ) >= 4 ) {
                    if ( *dx != x || *dz != z ) {
                        *dx = *dz = 0;
                        moved = 1;
                        momentum[pl->dir] = 0;
                    }
                } else if ( *dx * x < 0 || *dz * z < 0 ) {
                    momentum[pl->dir] = 0;
                }
            }
        }
        if ( pl->knock.state == 0 && ( Fld_ReadTileAhead( game, 0x800, 0 ) & 0x80000 )
             && Fld_IsDashFull( game ) ) {
            Fld_KnockBack( game, x, z, 1 );
        }
        if ( ( rec->body.flags & BODYF_SOLID ) && pl->jump == 0 ) {
            if ( moved ) {
                ground = Fld_ReadTileAhead( game, 0xC00, 0 );
            }
            if ( moved && ( ground & 0x1C00 ) && pl->dir % 6 == 0 ) {
                pl->jumpCount++;
                if ( pl->jumpCount >= 31 ) {
                    Fld_StartJump( game, x, z, ( ground >> 6 ) & 0x70 );
                }
            } else {
                pl->jumpCount = 0;
            }
        }
        if ( pl->vehicle != 0 && pl->vehicleKind == 0 && vehicleBoarded != 0 && pl->dir % 3 == 0 ) {
            px = game->leader->body.x;
            pz = game->leader->body.z;
            if ( pl->dir == 0 || pl->dir == 12 ) {
                game->leader->body.x = px + 7;
                Fld_ReadTileAhead( game, 0xC00, 0 );
                hit[0] = groundAhead[0];
                game->leader->body.x = px - 7;
                Fld_ReadTileAhead( game, 0xC00, 0 );
                hit[1] = groundAhead[0];
                mx = 0;
                mz = pl->dir == 0 ? -16 : 16;
            } else {
                game->leader->body.z = pz + 7;
                Fld_ReadTileAhead( game, 0xC00, 0 );
                hit[0] = groundAhead[0];
                game->leader->body.z = pz - 7;
                Fld_ReadTileAhead( game, 0xC00, 0 );
                hit[1] = groundAhead[0];
                mx = pl->dir == 18 ? -16 : 16;
                mz = 0;
            }
            game->leader->body.x = px;
            game->leader->body.z = pz;
            Fld_ReadTileAhead( game, 0xC00, 0 );
            if ( hit[0] == 0x5000 || hit[1] == 0x5000 ) {
                *dx = x = *dz = z = 0;
            }
            if ( hit[0] == hit[1] && hit[0] == 0x6000 && Fld_LeaderHitsActor( mx, mz ) == 0 && moved
                 && game->leader->body.dir == pl->dir && pl->dir % 6 == 0 ) {
                vehicleBoarded = 0;
                n = ABS( pl->vehicle ) - 1;
                actor = Fld_GetActor( n );
                Fld_ShowActor( n, BODYF_SHOWN );
                Fld_PlaceActor( n, game->leader->body.x, game->leader->body.z, -1,
                               game->leader->body.layer, 0, -1 );
                actor->body.dir = actor->body.facing = pl->dir;
                Fld_FaceActor( actor, 0 );
                pl->vehicle = 0;
                game->vehicles[pl->vehicleKind].x = actor->body.x;
                game->vehicles[pl->vehicleKind].z = actor->body.z;
                game->vehicles[pl->vehicleKind].dir = actor->body.facing;
                Fld_StartCommonScript( ABS( pl->dir ) % 24 / 6 + 3 );
            }
        }
        if ( !( rec->body.flags & BODYF_SCRIPTED ) ) {
            if ( Fld_MoveAgainstActors( &rec->body, 0, dx, dz ) && Fld_IsDashFull( game ) ) {
                Fld_KnockBack( game, x, z, 1 );
            }
            if ( Fld_TouchActors( game, dir, *dx, *dz, walk ) && Fld_IsDashFull( game ) ) {
                Fld_KnockBack( game, x, z, 1 );
                if ( pl->act.kind == TOOL_SKATES ) {
                    if ( pl->act.state == -2 ) {
                        Fld_StartToolScript( game->leader );
                    }
                } else if ( rec->touched != 0 ) {
                    actor = Fld_GetActor( rec->touched - 1 );
                    if ( actor->flags & ACTF_DASH_SCRIPT ) {
                        actor->held = 1;
                        Fld_StartActorScript( actor->def->kind, 0x1EA, actor );
                    }
                }
            }
        }
    }
    if ( pl->vehicle != 0 && pl->vehicleKind == 2 && vehicleBoarded != 0 && runFlags == 0
         && ( v & 0x80000 ) ) {
        Fld_ReadTileAhead( game, 0, 0 );
        hit[0] = groundAhead[0];
        if ( hit[0] != 0x5000 && hit[0] != 0x3000 && hit[0] != 0x4000 && pl->dir % 6 == 0 ) {
            px = game->leader->body.x;
            pz = game->leader->body.z;
            if ( pl->dir == 0 || pl->dir == 12 ) {
                game->leader->body.z = pl->dir == 0 ? pz - 8 : pz + 8;
                game->leader->body.x = px + 7;
                Fld_ReadTileAhead( game, 0, 0 );
                hit[0] = groundAhead[0];
                game->leader->body.x = px - 7;
                Fld_ReadTileAhead( game, 0, 0 );
                hit[1] = groundAhead[0];
                game->leader->body.z = pl->dir == 0 ? pz - 24 : pz + 28;
                game->leader->body.x = px + 7;
                Fld_ReadTileAhead( game, 0, 0 );
                hit[2] = groundAhead[0];
                game->leader->body.x = px - 7;
                Fld_ReadTileAhead( game, 0, 0 );
                hit[3] = groundAhead[0];
                mx = 0;
                mz = pl->dir == 0 ? -16 : 16;
            } else {
                game->leader->body.x = pl->dir == 18 ? px - 8 : px + 8;
                game->leader->body.z = pz + 7;
                Fld_ReadTileAhead( game, 0, 0 );
                hit[0] = groundAhead[0];
                game->leader->body.z = pz - 7;
                Fld_ReadTileAhead( game, 0, 0 );
                hit[1] = groundAhead[0];
                game->leader->body.x = pl->dir == 18 ? px - 25 : px + 25;
                game->leader->body.z = pz + 7;
                Fld_ReadTileAhead( game, 0, 0 );
                hit[2] = groundAhead[0];
                game->leader->body.z = pz - 7;
                Fld_ReadTileAhead( game, 0, 0 );
                hit[3] = groundAhead[0];
                mx = pl->dir == 18 ? -16 : 16;
                mz = 0;
            }
            game->leader->body.x = px;
            game->leader->body.z = pz;
            Fld_ReadTileAhead( game, 0xC00, 0 );
            if ( hit[0] != 0x5000 && hit[0] != 0x3000 && hit[0] != 0x4000
                 && hit[1] != 0x5000 && hit[1] != 0x3000 && hit[1] != 0x4000
                 && hit[2] != 0x5000 && hit[2] != 0x3000 && hit[2] != 0x4000
                 && hit[3] != 0x5000 && hit[3] != 0x3000 && hit[3] != 0x4000
                 && Fld_LeaderHitsActor( mx, mz ) == 0 && game->leader->body.dir == pl->dir ) {
                vehicleBoarded = 0;
                n = ABS( pl->vehicle ) - 1;
                actor = Fld_GetActor( n );
                Fld_ShowActor( n, BODYF_SHOWN );
                Fld_PlaceActor( n, game->leader->body.x, game->leader->body.z, -1,
                               game->leader->body.layer, 0, -1 );
                actor->body.dir = actor->body.facing = pl->dir;
                Fld_FaceActor( actor, 0 );
                pl->vehicle = 0;
                game->vehicles[pl->vehicleKind].x = actor->body.x;
                game->vehicles[pl->vehicleKind].z = actor->body.z;
                game->vehicles[pl->vehicleKind].dir = actor->body.facing;
                Fld_StartCommonScript( ABS( game->player->dir ) % 24 / 6 + 3 );
                stepSound = 0;
            }
        }
    }
    if ( rec->touched != 0
         && ( rec->touchedFlags & ( ACTF_PASSABLE | ACTF_PUSHABLE ) ) != ACTF_PASSABLE
         && pl->knock.state != 0 ) {
        Fld_GetActor( rec->touched - 1 )->held = 0;
        rec->touched = 0;
        rec->lastTouched = 0;
    }
    nx = rec->body.x + *dx;
    nz = rec->body.z + *dz;
    if ( worldMode == 0 ) {
        rec->body.x = nx;
        rec->body.z = nz;
    } else {
        rec->body.x = nx & FLD_WORLD_MASK;
        rec->body.z = nz & FLD_WORLD_MASK;
    }
    // RULE-EXCEPTION: R30: retail counts this loop in $s7, moved's register; with a counter of its
    // own it goes to $a1, moved to the stack and z to $fp (292 words off in US, 303 in EU)
    for ( moved = 1; moved < partySize; moved++ ) {
        game->places[game->party.ids[moved]].body.flags = rec->body.flags;
        game->places[game->party.ids[moved]].body.x = rec->body.x;
        game->places[game->party.ids[moved]].body.z = rec->body.z;
        game->places[game->party.ids[moved]].body.y = rec->body.y;
        game->places[game->party.ids[moved]].body.dir = rec->body.dir;
    }
}

/*
================
Fld_ScrollView

Scrolls the player's layer by the step (or the script's scroll, fldMap.scrollTime), inside
scrollBounds and while the leader is past the screen's middle, and the other active layers by
their parallax and drift
================
*/
void Fld_ScrollView( gameState_t *game, s32 *dx, s32 *dz )
{
    fldLayer_t *rec;
    s32 mx;
    s32 mz;
    s32 x;
    s32 z;
    s32 nx;
    s32 nz;
    s32 shift;
    s32 mask;
    s32 i;

    if ( fldMap.scrollTime != 0 ) {
        fldMap.scrollTime--;
        fldMap.scrollSumX += fldMap.scrollX;
        fldMap.scrollSumZ += fldMap.scrollZ;
        mx = fldMap.scrollSumX / 16;
        mz = fldMap.scrollSumZ / 16;
    } else {
        mx = *dx;
        mz = *dz;
        fldMap.scrollX = 0;
        fldMap.scrollZ = 0;
        fldMap.scrollSumX = 0;
        fldMap.scrollSumZ = 0;
    }
    rec = game->player->layer;
    x = rec->scrollX;
    z = rec->scrollY;
    nx = x + mx;
    nz = z + mz;
    if ( worldMode == 0 ) {
        if ( nx < scrollBounds[0] ) {
            mx = 0;
            x = scrollBounds[0];
        } else if ( nx + viewW > scrollBounds[2] ) {
            mx = 0;
            x = scrollBounds[2] - viewW;
        } else if ( fldMap.scrollTime != 0 ) {
            x = nx;
        } else if ( ( game->player->anim.pos.vx < 0 && mx < 0 )
                    || ( game->player->anim.pos.vx > 0 && mx > 0 ) ) {
            x = nx;
        } else {
            mx = 0;
        }
        if ( nz < scrollBounds[1] ) {
            mz = 0;
            z = scrollBounds[1];
        } else if ( nz + viewH > scrollBounds[3] ) {
            mz = 0;
            z = scrollBounds[3] - viewH;
        } else if ( fldMap.scrollTime != 0 ) {
            z = nz;
        } else if ( ( game->player->anim.pos.vy < 16 && mz < 0 )
                    || ( game->player->anim.pos.vy > 16 && mz > 0 ) ) {
            z = nz;
        } else {
            mz = 0;
        }
    } else if ( fldMap.scrollTime != 0 ) {
        x = nx;
        z = nz;
    } else {
        if ( ( game->player->anim.pos.vx < 0 && *dx < 0 )
             || ( game->player->anim.pos.vx > 0 && *dx > 0 ) ) {
            x = nx;
        } else {
            mx = 0;
        }
        if ( worldMode & WORLDF_FLYING ) {
            if ( ( game->player->anim.pos.vy < 48 && mz < 0 )
                 || ( game->player->anim.pos.vy > 48 && mz > 0 ) ) {
                z = nz;
            } else {
                mz = 0;
            }
        } else if ( ( game->player->anim.pos.vy < 16 && mz < 0 )
                    || ( game->player->anim.pos.vy > 16 && mz > 0 ) ) {
            z = nz;
        } else {
            mz = 0;
        }
    }

    rec = fldLayers;
    for ( i = 0; i < 2; i++, rec++ ) {
        if ( !( rec->flags & LAYERF_ACTIVE ) ) {
            continue;
        }
        if ( rec == game->player->layer ) {
            if ( x != rec->scrollX || z != rec->scrollY ) {
                rec->scrollX = x;
                rec->scrollY = z;
                Fld_RedrawLayers( 12 );
            }
            continue;
        }
        rec->accX += mx * 16;
        rec->accY += mz * 16;
        if ( rec->driftX != 0 ) {
            rec->accX += rec->driftX;
        }
        if ( rec->driftY != 0 ) {
            rec->accY += rec->driftY;
        }
        shift = ABS( rec->parallax );
        if ( rec->parallax > 0 ) {
            rec->scrollX += ( rec->accX << shift ) >> 4;
            rec->scrollY += ( rec->accY << shift ) >> 4;
            rec->accX &= 0xF;
            rec->accY &= 0xF;
        } else if ( rec->parallax < 0 ) {
            rec->scrollX += ( rec->accX >> shift ) >> 4;
            rec->scrollY += ( rec->accY >> shift ) >> 4;
            mask = ( 16 << shift ) - 1;
            rec->accX &= mask;
            rec->accY &= mask;
        } else {
            rec->scrollX = x;
            rec->scrollY = z;
        }
        if ( rec->driftX != 0 || rec->driftY != 0 ) {
            Fld_RedrawLayers( 12 );
        }
    }
    *dx = mx;
    *dz = mz;
    if ( viewMotion.shakeX.half.step | viewMotion.shakeY.half.step ) {
        Fld_RedrawLayers( 0x30 );
    }
}

INCLUDE_ASM("asm/main/nonmatchings/fld_player", Fld_MoveLeader);
#ifdef NON_MATCHING
// NON_MATCHING (46 of 617 words, with the loose grappleStepZ of decision N): only pl and x trade
// $s4/$s5. Cause (cc1 -dl, global-alloc priority floor_log2(refs) * refs / live length): pl has
// 26 refs over 456 insns (0.228), x 21 over 355 (0.237), so x is allocated first; retail needs one
// more weighted ref on pl or one less on x. Lane 46: the permuter (decl, temps; 15 min each)
// gets there only with fake code (a do { } while ( 0 ) round the three calls after the move, or
// the dash block duplicated under a test). Lane N: the call to Fld_StepLeader in both arms of the
// grappleStepX test (31 refs) puts pl in $s4, but the calls no longer share &pl->stepX/&pl->stepZ
// in $s1/$s0 (129 words). Also tried: declaration orders, tx/tz order, the stores to pos/pl chained
// (also as one expression), pos before pl, x/z loaded inside the walk test, x/z folded into tx/tz,
// dir by if/else, the slope move as two statements
// Lane near-55 (make why) confirms: x 21/355 (2366) before pl 26/456 (2280); no new spelling
// Lane 70: the margins are thin both ways: pl at 27 refs gives 2368 (any +1 live length loses it),
// x at 20 gives 2253 (still above z, 2190); or x live 369+ (now 355), or pl live 439- (now 456)
// Lane 97: US and EU (cdk) are both exact with only "do { ... } while ( 0 );" round the call to
// Fld_StepLeader (flow weights its three pl refs by loop depth: pl 29 refs, 2543). Round the other
// three calls alone: no change. A single-use do-while is section F; no macro or helper with that
// call exists elsewhere (the call sequence occurs only here), so it stays open. Also tried: the
// pos/pl stores after both pos stores (x 20 refs, but one word more), pl->dir in a local for
// the side-step tests (50 words)
/*
================
Fld_MoveLeader

Moves the party leader for the frame: by the momentum counters on attribute 0x40000 ground
(or the debug walk), else by its speed in its direction (plus the dash) and the screen push
pushX/pushZ; down a slope (Fld_FindSlope) it slides, and walking into a wall it
side-steps round a corner. Then the step goes to Fld_StepLeader and Fld_ScrollView, and with flag
0x1000 the leader stops on the moveTarget place
================
*/
s32 Fld_MoveLeader( gameState_t *game, s32 v, s32 walk )
{
    fldPlayer_t     *pl;
    fldPlace_t      *pos;
    s32             x;
    s32             z;
    s32             i;
    s32             slope;
    s32             dir;
    s32             side;
    s32             tx;
    s32             tz;
    s32             hit[4];
    s32             dx;
    s32             dz;

    pl = game->player;
    pos = game->leader;
    if ( runFlags & RUNF_BATTLE ) {
        return v;
    }
    x = pos->body.fracX;
    z = pos->body.fracZ;
    if ( walk != 0 || pushX != 0 || pushZ != 0 ) {
        if ( ( pl->vehicle != 0 && pl->vehicleKind == 1 ) || groundSlippery != 0 ) {
            for ( i = 0; i < 24; i++ ) {
                if ( momentum[i] != 0 ) {
                    x += rsin( i / 3 << 9 ) * momentum[i] >> 8;
                    z += rcos( i / 3 << 9 ) * momentum[i] >> 8;
                }
            }
        } else {
            if ( walk != 0 ) {
                x += rsin( (s16)( pl->dir / 3 ) << 9 ) * pos->body.speed >> 8;
                z += rcos( (s16)( pl->dir / 3 ) << 9 ) * pos->body.speed >> 8;
                if ( pl->dash.speed > 0 ) {
                    x += rsin( (s16)( pl->dash.dir / 3 ) << 9 ) * pl->dash.speed >> 8;
                    z += rcos( (s16)( pl->dash.dir / 3 ) << 9 ) * pl->dash.speed >> 8;
                }
            }
            x += pushX << 12;
            z -= pushZ << 12;
            tx = x / 4096;
            tz = -z / 4096;
            if ( !Fld_IsDebugWalk() ) {
                if ( flightView[2] == 0 && ( pos->body.flags & BODYF_SOLID ) && pl->jump == 0
                     && ( slope = Fld_FindSlope( &pos->body, &tx, &tz ) ) >= 0 ) {
                    if ( slope == 99 ) {
                        if ( Fld_IsDashFull( game ) ) {
                            Fld_KnockBack( game, 1, 1, 1 );
                        }
                        x = pos->body.fracX;
                        z = pos->body.fracZ;
                    } else {
                        dir = slope;
                        if ( pl->dir != pl->dash.dir ) {
                            dir = pl->dash.dir;
                        }
                        x = pos->body.fracX + ( rsin( slope / 3 << 9 ) * pos->body.speed >> 8 );
                        z = pos->body.fracZ + ( rcos( slope / 3 << 9 ) * pos->body.speed >> 8 );
                        if ( pl->dash.speed > 0 ) {
                            x += rsin( dir / 3 << 9 ) * pl->dash.speed >> 8;
                            z += rcos( dir / 3 << 9 ) * pl->dash.speed >> 8;
                        }
                    }
                } else if ( walk != 0 ) {
                    if ( pl->dir == 0 ) {
                        tz -= 8;
                        hit[0] = Fld_GetQuarterAttr( &pos->body, tx - 7, tz );
                        hit[1] = Fld_GetQuarterAttr( &pos->body, tx, tz );
                        hit[2] = Fld_GetQuarterAttr( &pos->body, tx + 7, tz );
                    } else if ( pl->dir == 12 ) {
                        tz += 8;
                        hit[0] = Fld_GetQuarterAttr( &pos->body, tx - 7, tz );
                        hit[1] = Fld_GetQuarterAttr( &pos->body, tx, tz );
                        hit[2] = Fld_GetQuarterAttr( &pos->body, tx + 7, tz );
                    } else if ( pl->dir == 6 ) {
                        tx += 8;
                        hit[0] = Fld_GetQuarterAttr( &pos->body, tx, tz - 7 );
                        hit[1] = Fld_GetQuarterAttr( &pos->body, tx, tz );
                        hit[2] = Fld_GetQuarterAttr( &pos->body, tx, tz + 7 );
                    } else if ( pl->dir == 18 ) {
                        tx -= 8;
                        hit[0] = Fld_GetQuarterAttr( &pos->body, tx, tz - 7 );
                        hit[1] = Fld_GetQuarterAttr( &pos->body, tx, tz );
                        hit[2] = Fld_GetQuarterAttr( &pos->body, tx, tz + 7 );
                    }
                    hit[3] = hit[0] | hit[1] | hit[2];
                    if ( hit[3] == 7 && !( runFlags & RUNF_SCRIPT )
                         && ( pos->body.flags & BODYF_SOLID ) ) {
                        side = -1;
                        if ( pl->dir == 0 || pl->dir == 12 ) {
                            if ( Fld_GetQuarterAttr( &pos->body, tx - 8, tz ) == 0 ) {
                                if ( ( ( pos->body.x & 7 ) >= 1 && ( pos->body.x & 7 ) <= 6 )
                                     || Fld_GetQuarterAttr( &pos->body, tx - 1, tz ) == 0 ) {
                                    side = 18;
                                }
                            } else if ( Fld_GetQuarterAttr( &pos->body, tx + 8, tz ) == 0 ) {
                                if ( ( ( pos->body.x & 7 ) >= 1 && ( pos->body.x & 7 ) <= 6 )
                                     || Fld_GetQuarterAttr( &pos->body, tx, tz ) == 0 ) {
                                    side = 6;
                                }
                            }
                        } else if ( pl->dir == 6 || pl->dir == 18 ) {
                            if ( Fld_GetQuarterAttr( &pos->body, tx, tz - 8 ) == 0 ) {
                                if ( ( ( pos->body.z & 7 ) >= 1 && ( pos->body.z & 7 ) <= 6 )
                                     || Fld_GetQuarterAttr( &pos->body, tx, tz - 1 ) == 0 ) {
                                    side = 0;
                                }
                            } else if ( Fld_GetQuarterAttr( &pos->body, tx, tz + 8 ) == 0 ) {
                                if ( ( ( pos->body.z & 7 ) >= 1 && ( pos->body.z & 7 ) <= 6 )
                                     || Fld_GetQuarterAttr( &pos->body, tx, tz ) == 0 ) {
                                    side = 12;
                                }
                            }
                        }
                        if ( side >= 0 ) {
                            x = pos->body.fracX + ( rsin( side / 3 << 9 ) * 512 >> 8 );
                            z = pos->body.fracZ + ( rcos( side / 3 << 9 ) * 512 >> 8 );
                        }
                    }
                }
            }
        }
        pos->body.fracX = x;
        pl->stepX = x / 4096;
        pos->body.fracZ = z;
        pl->stepZ = -z / 4096;
        pos->body.fracX %= 4096;
        pos->body.fracZ %= 4096;
    }
    if ( pos->body.flags & BODYF_TO_TARGET ) {
        if ( moveTarget.toX != 0 ) {
            dx = pos->body.x - moveTarget.toX;
        }
        if ( moveTarget.toZ != 0 ) {
            dz = pos->body.z - moveTarget.toZ;
        }
    }
    if ( pl->act.kind == TOOL_GRAPPLE && grappleState == 2
         && !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU | RUNF_SCRIPT ) ) ) {
        pl->stepX = grappleStepX;
        pl->stepZ = grappleStepZ;
    }
    Fld_StepLeader( game, v, pl->dir, &pl->stepX, &pl->stepZ, walk );
    Fld_StepEncounters();
    Fld_CountSteps();
    Fld_ScrollView( game, &pl->stepX, &pl->stepZ );
    if ( pos->body.flags & BODYF_TO_TARGET ) {
        if ( moveTarget.toX != 0 ) {
            if ( dx * ( pos->body.x - moveTarget.toX ) <= 0 ) {
                pos->body.x = moveTarget.toX;
                moveTarget.toX = 0;
            }
        } else {
            pos->body.x = moveTarget.x;
        }
        if ( moveTarget.toZ != 0 ) {
            if ( dz * ( pos->body.z - moveTarget.toZ ) <= 0 ) {
                pos->body.z = moveTarget.toZ;
                moveTarget.toZ = 0;
            }
        } else {
            pos->body.z = moveTarget.z;
        }
    }
    return v;
}
#endif

/* ===== The player's frame ===== */

/*
================
Fld_RunPlayer

The player's frame on the field, v the pad. Keeps the world map's music playing (0x40002, or
the vehicle's, by vehicleKind), and does nothing more while system flag 0x20000000 holds the
view (screenStack entry 13). Otherwise clears the frame's step and, with flag 0x4, takes it
from Fld_ScrollView; else runs the turn (a scripted leader through Fld_FaceTarget or
Fld_StepLeaderScript), the ground under the leader, the input and the chain of steps, the walk
(Fld_MoveLeader) and the carried actor, decides whether the windows may show (windowsOn, after
30 frames), and starts the records of the player's effects flags. Then places the player's
animation and leaderShadow on the screen as Fld_EffectFootprint does, marks the leader inside the
fldWindows windows, adds the script's push fldMap.scrollSumX to the step and keeps the last 16
places of the leader

What the bytes fix: leaderShadow is placed through a pointer (its stores are absolute and the
+ 5 reads the word back; with the global named there GCC keeps its address in a register and
forwards the value); each placement has its own scale and row (shared ones change the
schedule and the registers), as have the party test and the window tests; kind is set to -1
inside the effects block (before it, the leader's height loads after its direction); and the
chain passes &walk to every step, also to those that read two arguments
================
*/
s32 Fld_RunPlayer( s32 v )
{
    gameState_t     *game;
    fldBody_t       *body;
    fldLeaderMove_t   *move;
    fldPlayer_t     *pl;
    gameChar_t      *ch;
    fldAnim_t       *anim;
    s32             walk;
    s32             n;
    s32             found;
    s32             flags;
    s32             i;
    s32             id;
    s32             kind;
    s32             res;
    s32             entry;
    s32             x;
    s32             z;
    s32             y;
    s32             dir;
    s32             layer;
    s32             div;
    s32             scale;
    s32             scale1;
    s32             scale2;
    s32             row;
    s32             row1;
    s32             row2;
    s16             sx;
    s16             sy;
    s32             wx;
    s32             wz;

    game = &gameState;
    body = &gameState.leader->body;
    move = gameState.leaderMove;
    pl = gameState.player;
    anim = &leaderShadow;
    walk = 0;
    if ( !( runFlags & RUNF_BATTLE ) && gameState.map == 0 && fldMusic == 0x40FFF ) {
        n = 2;
        if ( pl->vehicle ) {
            n = pl->vehicleKind;
        }
        id = n | 0x40000;
        if ( id != Snd_GetMusic() ) {
            Snd_PlayMusic( id );
        }
    }
    if ( ( runFlags & RUNF_SCREEN ) && screenStack[screenDepth] == 13 ) {
        return v;
    }
    pl->stepX = pl->stepZ = 0;
    pushX = pushZ = 0;
    if ( runFlags & RUNF_MENU ) {
        Fld_ScrollView( game, &pl->stepX, &pl->stepZ );
    } else {
        if ( !( runFlags & RUNF_BATTLE ) ) {
            found = 0;
            for ( i = 0; i < partySize; i++ ) {
                found |= gameState.chars[gameState.party.ids[i]].states & 0x2;
            }
            if ( found ) {
                Fld_StartCurse( &gameState, -1 );
            } else {
                Fld_EndCurse( &gameState );
            }
        }
        if ( body->flags & BODYF_SCRIPTED ) {
            if ( body->flags & BODYF_TO_TARGET ) {
                v = Fld_FaceTarget( game, v );
            } else {
                v = Fld_StepLeaderScript( game, v );
            }
        } else {
            if ( body->facing >= 0 ) {
                body->dir = game->player->dir = body->facing;
            }
            body->facing = -1;
        }
        Fld_ReadTileAhead( game, 0, 1 );
        if ( ( pl->layer->tiles[pl->tile].upper & 0x6000 ) == 0x6000 ) {
            pl->anim.flags |= 0x800;
        } else {
            pl->anim.flags &= ~0x800;
        }
        if ( runFlags == 0 || ( body->flags & BODYF_SCRIPTED ) ) {
            v = Fld_StepInput( game, v, &walk );
            if ( ( body->flags & ( BODYF_SCRIPTED | BODYF_TO_TARGET ) ) == BODYF_SCRIPTED
                 && *move->step == 0xFF ) {
                body->flags &= ~BODYF_SCRIPTED;
                if ( worldMode ) {
                    body->speed = pl->vehicle ? leaderSpeed * 2 : leaderSpeed;
                }
            }
        }
        if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
            if ( runFlags & RUNF_SCRIPT ) {
                v = 0;
            }
            ch = &game->chars[game->party.ids[0]];
            if ( toolRequest ) {
                Fld_StartTool( game, ch->tools[ch->tool] );
                v = 0;
                walk = 0;
            }
            if ( ( v & 0x100000 ) && pl->jump == 0
                 && ( groundSlippery == 0 || Fld_AnyMomentum() == 0 )
                 && scriptBlock.walkOnly == 0 ) {
                Fld_EndJump( game );
                v = 0;
                walk = 0;
                toolRequest = 1;
            }
            v = Fld_StepTurn( game, v, &walk );
            v = Fld_RunTool( game, v, &walk );
            v = Fld_StepDash( game, v, &walk );
            v = Fld_StepKnock( game, v, &walk );
            v = Fld_StepJump( game, v, &walk );
            v = Fld_StepBounce( game, v, &walk );
            v = Fld_StepFall( game, v, &walk );
            v = Fld_StepDrop( game, v, &walk );
            v = Fld_StepMode( game, v, &walk );
            v = Fld_StepPartyScale( game, v, &walk );
            v = Fld_StepPartyTint( game, v, &walk );
            v = Fld_StepDamageFloor( game, v, &walk );
            v = Fld_StepPushFloor( game, v, &walk );
            v = Fld_StepEscape( game, v, &walk );
            v = Fld_StepInvisible( game, v, &walk );
            v = Fld_StepCurse( game, v, &walk );
            v = Fld_StepStrips( game, v, &walk );
        }
        if ( !( runFlags & ( RUNF_BATTLE | RUNF_MENU ) ) ) {
            Fld_PickLeaderAnim( game, v, walk );
        }
        v = Fld_MoveLeader( game, v, walk );
        v = Fld_StepLift( game, v, &walk );
        Fld_StepViewZoom( body );
        windowsOn = fldMap.header->windows && walk == 0 && pl->dash.state == 0
                     && pl->act.state == 0 && screenFade.mode == 0
                     && !( runFlags & ( RUNF_BATTLE | RUNF_MENU | RUNF_SCRIPT ) );
        if ( ( runFlags & RUNF_SCRIPT ) && scriptWindows ) {
            windowsOn = 1;
        }
        if ( ( runFlags & RUNF_SCREEN ) && screenStack[screenDepth] == 13 ) {
            windowsOn = 0;
        }
        if ( windowsOn ) {
            if ( windowsDelay ) {
                windowsOn = 0;
                if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
                    windowsDelay--;
                    if ( windowsDelay == 0 && ( fldLayers[1].flags & LAYERF_WINDOWS ) ) {
                        Fld_RedrawWindows( &fldLayers[1] );
                    }
                }
            }
        } else {
            windowsDelay = 30;
        }
        if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
            if ( ( gameState.leader->body.flags & BODYF_IN_VIEW ) && pl->knock.state == 0
                 && !( gameState.leader->body.flags & BODYF_FALLING ) && Fld_GetFootprints()
                 && VSYNC_EVERY( 7 ) ) {
                Fld_SpawnEffect( FLDFX_FOOTPRINT, 0x25A, ( ( frameTimer.vsyncs & 0xF ) >> 3 ) + 7,
                                 body->x, body->z, body->y, body->dir, body->layer, -1 );
            }
            if ( pl->effects ) {
                kind = -1;
                flags = pl->effects;
                x = body->x;
                z = body->z;
                y = body->y;
                dir = body->dir;
                layer = body->layer;
                if ( flags & 0x1 ) {
                    kind = FLDFX_SCATTER;
                    res = 0x25A;
                    entry = 1;
                    if ( pl->knock.state ) {
                        dir = -1;
                    }
                }
                if ( flags & 0x2 ) {
                    kind = 8;
                    res = 0x190;
                    entry = 0x56;
                }
                if ( flags & 0x4 ) {
                    res = 0x190;
                    layer = 0;
                    y = 0;
                    if ( pl->ground == 0x4000 || pl->ground == 0x5000 ) {
                        kind = 7;
                        entry = 0x58;
                    } else {
                        kind = 6;
                        entry = 0x57;
                    }
                }
                if ( flags & 0x8 ) {
                    res = 0x190;
                    layer = 0;
                    y = 0;
                    if ( pl->ground == 0x4000 || pl->ground == 0x5000 ) {
                        kind = 9;
                        entry = 0x58;
                    } else {
                        kind = 9;
                        entry = 0x57;
                    }
                }
                if ( flags & 0x10 ) {
                    kind = 10;
                    res = 0x25A;
                    entry = 0x2E;
                }
                if ( flags & 0x20 ) {
                    kind = 11;
                    res = 0x25A;
                    entry = 0x2E;
                }
                if ( ( flags & 0x40 ) && Fld_CountEffects( FLDFX_ORBIT ) == 0 ) {
                    kind = FLDFX_ORBIT;
                    res = 0x25A;
                    entry = 0x11;
                }
                if ( flags & 0x80 ) {
                    kind = 10;
                    res = 0x25A;
                    entry = 0x2E;
                }
                if ( flags & 0x100 ) {
                    kind = 11;
                    res = 0x25A;
                    entry = 0x2E;
                }
                if ( kind >= 0 ) {
                    Fld_SpawnEffect( kind, res, entry, x, z, y, dir, layer, -1 );
                }
            }
        }
    }
    if ( pl->anim.flags & 0x2 ) {
        if ( worldMode ) {
            sx = ( ( ( body->x - pl->layer->scrollX ) & FLD_WORLD_MASK )
                   - viewW / 2 ) * scaleX;
        } else {
            sx = ( body->x - pl->layer->scrollX - viewW / 2 ) * scaleX;
        }
        pl->anim.pos.vx = sx;
        scale = scaleY;
        if ( worldMode ) {
            if ( worldMode & WORLDF_FLYING ) {
                row = ( ( body->z - pl->layer->scrollY ) & FLD_WORLD_MASK )
                      * ( 0x400 / viewRows ) / 16;
                sy = ( -rsin( 0x400 - row ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
            } else {
                sy = ( ( ( body->z - pl->layer->scrollY ) & FLD_WORLD_MASK )
                       - viewH / 2 ) * scale;
            }
        } else {
            sy = ( body->z - pl->layer->scrollY - viewH / 2 ) * scale;
        }
        pl->anim.pos.vy = sy;
    } else {
        // R36: times and divided by the same scale, as retail (one load, mult, then div)
        div = scaleX;
        if ( worldMode ) {
            pl->anim.pos.vx = ( ( ( body->x - pl->layer->scrollX ) & FLD_WORLD_MASK )
                                     - viewW / 2 ) * div / div;
        } else {
            pl->anim.pos.vx = ( body->x - pl->layer->scrollX - viewW / 2 ) * div / div;
        }
        scale1 = scaleY;
        if ( worldMode ) {
            if ( worldMode & WORLDF_FLYING ) {
                row1 = ( ( body->z - pl->layer->scrollY ) & FLD_WORLD_MASK )
                       * ( 0x400 / viewRows ) / 16;
                sy = ( -rsin( 0x400 - row1 ) * viewH / 4096 + viewH / 2 - 24 ) * scale1;
            } else {
                sy = ( ( ( body->z - pl->layer->scrollY ) & FLD_WORLD_MASK )
                       - viewH / 2 ) * scale1;
            }
        } else {
            sy = ( body->z - pl->layer->scrollY - viewH / 2 ) * scale1;
        }
        pl->anim.pos.vy = sy;
    }
    if ( worldMode ) {
        sx = ( ( ( body->x - pl->layer->scrollX ) & FLD_WORLD_MASK )
               - viewW / 2 ) * scaleX;
    } else {
        sx = ( body->x - pl->layer->scrollX - viewW / 2 ) * scaleX;
    }
    anim->pos.vx = sx;
    scale2 = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            row2 = ( ( body->z - pl->layer->scrollY ) & FLD_WORLD_MASK )
                   * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - row2 ) * viewH / 4096 + viewH / 2 - 24 ) * scale2;
        } else {
            sy = ( ( ( body->z - pl->layer->scrollY ) & FLD_WORLD_MASK )
                   - viewH / 2 ) * scale2;
        }
    } else {
        sy = ( body->z - pl->layer->scrollY - viewH / 2 ) * scale2;
    }
    anim->pos.vy = sy;
    if ( viewZoom ) {
        leaderShadow.pos.vy += 5;
    }
    body->flags &= ~( BODYF_IN_WINDOW0 | BODYF_IN_WINDOW1 );
    pl->anim.flags &= 0x3FFF;
    leaderShadow.flags &= 0x3FFF;
    if ( windowsOn ) {
        if ( fldLayers[1].flags & LAYERF_WINDOW0 ) {
            wx = body->x - fldWindows[0].tileX * 16 + fldWindows[0].x - viewW / 2;
            wz = body->z - fldWindows[0].tileZ * 16 - 8 + fldWindows[0].y - viewH / 2;
            if ( cullWin0Left < wx && wx < cullWin0Right
                 && cullWin0Top < wz && wz < cullWin0Bottom ) {
                body->flags |= BODYF_IN_WINDOW0;
                pl->anim.flags |= 0x4000;
                leaderShadow.flags |= 0x4000;
            }
        }
        if ( fldLayers[1].flags & LAYERF_WINDOW1 ) {
            wx = body->x - fldWindows[1].tileX * 16 + fldWindows[1].x - viewW / 2;
            wz = body->z - fldWindows[1].tileZ * 16 - 8 + fldWindows[1].y - viewH / 2;
            if ( cullWin1Left < wx && wx < cullWin1Right
                 && cullWin1Top < wz && wz < cullWin1Bottom ) {
                body->flags |= BODYF_IN_WINDOW1;
                pl->anim.flags |= 0x8000;
                leaderShadow.flags |= 0x8000;
            }
        }
    }
    pl->stepX += fldMap.scrollSumX / 16;
    pl->stepZ += fldMap.scrollSumZ / 16;
    if ( fldMap.scrollTime ) {
        fldMap.scrollSumX %= 16;
        fldMap.scrollSumZ %= 16;
    }
    if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
        for ( i = 0; i < 15; i++ ) {
            leaderTrailX[i] = leaderTrailX[i + 1];
            leaderTrailZ[i] = leaderTrailZ[i + 1];
        }
        leaderTrailX[i] = body->x;
        leaderTrailZ[i] = body->z;
    }
    return v;
}

/*
================
Fld_PlayerFrame

Fld_RunPlayer with pad v on the scratchpad stack (sys_main's frame loop)
================
*/
s32 Fld_PlayerFrame( s32 v )
{
    s32 ret;

    savedSp = SetSp( 0x1F8003C0 );
    ret = Fld_RunPlayer( v );
    SetSp( savedSp );
    return ret;
}

/* ===== The field's frame ===== */

/*
================
Fld_RunFrame

The field's frame: the view, the records (Fld_RunEffects), then the player's animation (scaled by
fldLeaderMove while the leader has flag 0x80 or 0x40) and the two .bss animations leaderShadow and
liftShadow; with leader flags 0x10000 and 0x20000 the fldWindows windows follow the leader.
guess: ot and buf unused: the body reads neither, and Fld_Frame passes them
================
*/
void Fld_RunFrame( u_long **ot, s32 buf )
{
    gameState_t     *game;
    fldPlayer_t     *pl;
    s32             draw;
    s32             y;
    // R36: declared, unused; EU (cdk) keeps the same 0x50 (make eucheck: mixed, EU's part)
    view_t   view;

    game = &gameState;
    Gfx_SetViewOwnScale( &fldView );
    fldRunning = ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_FIELD_HELD | RUNF_MENU ) ) == 0;
    Fld_RunEffects();
    pl = game->player;
    Gfx_SetView( &fldView );
    if ( !( game->leader->body.flags & BODYF_IN_VIEW ) ) {
        return;
    }
    if ( runFlags & ( RUNF_SCREEN | RUNF_MENU ) ) {
        pl->anim.hold++;
    }
    pl->anim.depth = liftShadow.depth = game->leader->body.layer;
    leaderShadow.depth = pl->vehicle == 0 ? game->leader->body.layer : 0;
    draw = !( pl->anim.flags & 0x4 ) || pl->anim.waveLevel < 0xC0;
    if ( draw && pl->hurtTime != 0 && !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
        pl->hurtTime--;
        if ( !( viewMotion.shakeX.half.step | viewMotion.shakeY.half.step )
             && ( pl->hurtTime & 1 ) ) {
            draw = 0;
        }
    }
    if ( game->leader->body.flags & BODYF_IN_WINDOW0 ) {
        fldWindows[0].actorX = fldWindows[0].x
                              + ( game->leader->body.x - fldWindows[0].tileX * 16 )
                              - viewW / 2;
        fldWindows[0].actorY = game->leader->body.z - fldWindows[0].tileZ * 16 - 8
                              + fldWindows[0].y - viewH / 2;
    }
    if ( game->leader->body.flags & BODYF_IN_WINDOW1 ) {
        fldWindows[1].actorX = fldWindows[1].x
                              + ( game->leader->body.x - fldWindows[1].tileX * 16 )
                              - viewW / 2;
        fldWindows[1].actorY = game->leader->body.z - fldWindows[1].tileZ * 16 - 8
                              + fldWindows[1].y - viewH / 2;
    }
    if ( draw ) {
        y = game->leader->body.y >> 5;
        if ( game->leader->body.flags & BODYF_FALLING ) {
            pl->view = *pl->layer->view;
            pl->view.scale.vx = game->leaderMove->fallScaleX;
            pl->view.scale.vy = game->leaderMove->fallScaleY;
            Fld_RunAnim( &pl->anim, y, game->leaderMove->fallBehind ? 0x1FA : 0x1F8,
                         &pl->view );
        } else if ( game->leader->body.flags & BODYF_SCALED ) {
            pl->view = *pl->layer->view;
            pl->view.scale.vx = game->leaderMove->scale.x;
            pl->view.scale.vy = game->leaderMove->scale.y;
            Fld_RunAnim( &pl->anim, y, -1, &pl->view );
        } else {
            Fld_RunAnim( &pl->anim, y, -1, pl->layer->view );
        }
    }
    if ( ( pl->vehicle == 0 && !( game->leader->body.flags & BODYF_FALLING )
           && ( pl->jump == 0 || pl->jump == 3 || pl->jump == 4 )
           && !( pl->attr & 0x80000 ) )
         || ( pl->vehicle != 0 && pl->vehicleKind == 1 ) ) {
        if ( game->leader->body.flags & BODYF_SCALED ) {
            Fld_RunAnim( &leaderShadow, 0, -1, &pl->view );
        } else {
            Fld_RunAnim( &leaderShadow, 0, -1, pl->layer->view );
        }
    }
    if ( pl->lift.actor != 0 && pl->lift.state >= 2
         && !( game->leader->body.flags & BODYF_FALLING ) ) {
        Fld_RunAnim( &liftShadow, 0, -1, pl->layer->view );
    }
}

/*
================
Fld_Frame

Unless system flag 0x40000000 or 0x100 is set: Fld_RunFrame on the scratchpad stack, then
Fld_DrawModeChars into main()'s OTs ot of buffer buf
================
*/
void Fld_Frame( u_long **ot, s32 buf )
{
    if ( !( runFlags & ( RUNF_BATTLE | RUNF_FIELD_HELD ) ) ) {
        savedSp = SetSp( 0x1F8003C0 );
        Fld_RunFrame( ot, buf );
        SetSp( savedSp );
        Fld_DrawModeChars( ot, buf );
    }
}
