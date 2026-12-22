// map_015_tarjon_village.c -- the program of map 15, Tarjon Village; BIN\CDSTG.BIN entry 15.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x73DC of the program, formerly 73DC.c; the file name is invented (R7).

#include "common.h"
#include "cdstg015/map_015_tarjon_village.h"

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
Map_PlaceRudyOffMap

For a script: puts Rudy (character 0) on map 15, but outside of it (x and z -16)
================
*/
void Map_PlaceRudyOffMap( void )
{
    mainIface->gameState->charMaps[0] = 0xF;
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

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F040);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F088);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F08C);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F124);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F128);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F3E0);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F514);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F518);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F8D4);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8014F8D8);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_80152714);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_80152718);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8015271C);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_80152720);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_80152724);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_80152748);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_8015274C);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_80152750);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_80152764);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/map_015_tarjon_village", D_80152768);
