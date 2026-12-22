// fld_party.c -- the party on the field: its members, leader and tools, a new game, the map it is
// on
// Starts at file offset 0x1F314 of WILDARMS.EXE; split from fld_player.c (formerly 1EEF4.c) in lane
// 135. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include <abs.h>
#include "main/main.h"

u8  startForce[2];                  /* .sbss commons: this unit reaches them through $gp */
s16 teleportPlace;
s32 leaderId;
s16 partySize;
s16 forcedEnemySkill;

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

INCLUDE_ASM("asm/main/nonmatchings/fld_party", Game_InitNewGame);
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
