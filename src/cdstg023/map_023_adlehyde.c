// map_023_adlehyde.c -- the program of map 23, Adlehyde; BIN\CDSTG.BIN entry 23. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0x729C of the program, formerly 729C.c; the file name is invented (R7).

#include "common.h"
#include "cdstg023/map_023_adlehyde.h"

/*
================
main

The program's entry: this program has no handlers, so it returns at once
================
*/
int main( int argc, char **argv )
{
}

/*
================
Map_PushTouchedActor

For a script, when the P-Glove (TOOL_P_GLOVE) hits an actor: the actor the leader touches is
pushed off (ACTF_PUSHED) the way the player faces
================
*/
void Map_PushTouchedActor( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}

/*
================
Map_PlaceRudyOffMap

For a script: puts Rudy (character 0) on map 30, but outside of it (x and z -16)
================
*/
void Map_PlaceRudyOffMap( void )
{
    mainIface->gameState->charMaps[0] = 0x1E;
    mainIface->gameState->places[0].body.x = 0xFFF0;
    mainIface->gameState->places[0].body.z = 0xFFF0;
    mainIface->gameState->places[0].body.dir = 0xC;
}

/*
================
Map_HealParty

For a script: gives every character of the party its HP (unless it has Disease) and MP back
================
*/
void Map_HealParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            if ( !( game->chars[id].states & 0x40 ) ) {
                game->chars[id].hp = game->chars[id].maxHp;
            }
            game->chars[id].mp = game->chars[id].maxMp;
        }
    }
}

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F040);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F088);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F08C);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014FEE4);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8014FEE8);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_80150008);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8015000C);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_80151858);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8015185C);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_80151860);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_80151864);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_80151870);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_80151874);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_80151878);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_8015188C);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/map_023_adlehyde", D_80151890);
