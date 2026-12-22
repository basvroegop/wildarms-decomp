// map_028_adlehyde_castle.c -- the program of map 28, Adlehyde Castle; BIN\CDSTG.BIN entry 28.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xC840 of the program, formerly C840.c; the file name is invented (R7).

#include "common.h"
#include "cdstg028/map_028_adlehyde_castle.h"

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
Map_PlaceCecilia

For a script: puts Cecilia (character 2) at a place on map 28, facing down
================
*/
void Map_PlaceCecilia( void )
{
    mainIface->gameState->charMaps[2] = 0x1C;
    mainIface->gameState->places[2].body.x = 0xC8;
    mainIface->gameState->places[2].body.z = 0x980;
    mainIface->gameState->places[2].body.dir = 0xC;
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

/*
================
Map_HealCecilia

For a script: gives Cecilia (character 2) her HP (unless she has Disease) and MP back
(Map_HealParty for her alone)
================
*/
void Map_HealCecilia( void )
{
    gameState_t *game;

    game = mainIface->gameState;
    if ( !( game->chars[2].states & 0x40 ) ) {
        game->chars[2].hp = game->chars[2].maxHp;
    }
    game->chars[2].mp = game->chars[2].maxMp;
}

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F040);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F088);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F08C);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F244);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F248);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F24C);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F360);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F364);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F4A0);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014F4A4);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014FEC4);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014FEC8);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8014FFE8);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_80150024);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8015612C);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_80156130);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_80156134);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_80156138);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_80156144);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_80156148);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_8015614C);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_80156160);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/map_028_adlehyde_castle", D_80156164);
