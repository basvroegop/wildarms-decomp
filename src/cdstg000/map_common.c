// map_common.c -- the unit every map program of BIN\CDSTG.BIN links last (the same bytes in all
// 127, relocations aside): what the scripts of any map may ask or do through opcode 24 (CallCode):
// where the leader faces or dashes, a chest or not, an inn's rest and a cure. One file, built for
// each program (config/cdstg<nnn>.yaml: dir: ../cdstg000); its functions and data have invented
// names (R7). Boundaries and evidence: reports/overlays.md.
// Linked last in every program, at text offset 0x103D0 in program 0, formerly 103D0.c; the file
// name is invented (R7).

#include "cdstg000/map_common.h"

// the step Map_RestParty adds to a character's luck (condition, 0..4), by row: 0 at 4 (it can only
// go down), 1 at 0 (only up), 2 between; the column is rand() & 0xF
s8 restLuckSteps[3][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, -1, -1, 0 },
};

/*
================
Map_GetLeaderDir

The direction the party leader faces, for a script (the chest scripts of many maps test it for 6)
================
*/
s32 Map_GetLeaderDir( void )
{
    return mainIface->gameState->leader->body.dir;
}

/*
================
Map_GetDashState

The state of the leader's dash, for a script
================
*/
s32 Map_GetDashState( void )
{
    return mainIface->gameState->player->dash.state;
}

/*
================
Map_IsActorChest

Whether the script's actor is a chest (0 if not)
================
*/
u32 Map_IsActorChest( void )
{
    return mainIface->actors[mainIface->map->actor].flags & ACTF_CHEST;
}

/*
================
Map_RestParty

A night at an inn: every character of the party gets its HP (unless it has Disease) and MP back,
and its luck goes up or down by one step, by chance
================
*/
void Map_RestParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;
    s32 row;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id < 0 ) {
            continue;
        }
        if ( !( game->chars[id].states & 0x40 ) ) {
            game->chars[id].hp = game->chars[id].maxHp;
        }
        game->chars[id].mp = game->chars[id].maxMp;
        row = ( game->chars[id].condition == 4 ) ? 0 : ( game->chars[id].condition == 0 ) ? 1 : 2;
        game->chars[id].condition += restLuckSteps[row][mainIface->rand() & 0xF];
        if ( game->chars[id].condition >= 5 ) {
            game->chars[id].condition = 4;
        }
        if ( game->chars[id].condition < 0 ) {
            game->chars[id].condition = 0;
        }
    }
}

/*
================
Map_CureParty

Clears every state of the party's characters
================
*/
void Map_CureParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            game->chars[id].states = 0;
        }
    }
}
