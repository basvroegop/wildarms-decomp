// 103D0.c -- the unit every map program of BIN\CDSTG.BIN links last (the same bytes in all 127,
// relocations aside): small helpers on the game state, reached through WILDARMS.EXE's interface
// table. One file, built for each program (config/cdstg<nnn>.yaml: dir: ../cdstg000); placeholder
// unit name (R7). Boundaries and evidence: reports/overlays.md.

#include "cdstg000/103D0.h"

// the step func_8015F45C adds to a character's unk_1C: row 0 at 4, row 1 at 0, row 2 between;
// the column is rand() & 0xF
s8 D_8015F6DC[3][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, -1, -1, 0 },
};

/*
================
func_8015F3D0
================
*/
s32 func_8015F3D0( void )
{
    return mainIface->gameState->leader->body.dir;
}

/*
================
func_8015F3F8
================
*/
s32 func_8015F3F8( void )
{
    return mainIface->gameState->player->dash.state;
}

/*
================
func_8015F420
================
*/
u32 func_8015F420( void )
{
    return mainIface->actors[mainIface->map->actor].flags & ACTF_CHEST;
}

/*
================
func_8015F45C
================
*/
void func_8015F45C( void )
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
        game->chars[id].condition += D_8015F6DC[row][mainIface->rand() & 0xF];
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
func_8015F5C4
================
*/
void func_8015F5C4( void )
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
