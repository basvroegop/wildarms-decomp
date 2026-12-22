// map_013_rosetta_town.c -- the program of map 13, Rosetta Town; BIN\CDSTG.BIN entry 13. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0xBC58 of the program, formerly BC58.c; the file name is invented (R7).

#include "common.h"
#include "cdstg013/map_013_rosetta_town.h"

/*
================
Map_SetFootprintSound

For a script: the footprints of the map sound with the map's sound 0
================
*/
void Map_SetFootprintSound( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP;
}

/*
================
Map_ReleaseActors

Every actor of kind 0x21: is let go (held 0)
================
*/
void Map_ReleaseActors( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x21 ) {
            mainIface->actors[i].held = 0;
        }
    }
}

/*
================
Map_GetPlayerDir

For a script: the direction the player faces
================
*/
s16 Map_GetPlayerDir( void )
{
    return mainIface->gameState->player->dir;
}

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

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F040);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F088);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F08C);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F148);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F14C);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F170);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F174);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F2A0);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F2A4);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F780);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8014F784);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_80155478);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_8015547C);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_80155480);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_80155484);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_801554C8);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_801554CC);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_801554D0);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_801554E4);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/map_013_rosetta_town", D_801554E8);
