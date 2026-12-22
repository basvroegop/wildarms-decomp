// map_071_malduke.c -- the program of map 71, Malduke; BIN\CDSTG.BIN entry 71. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xE4E4 of the program, formerly E4E4.c; the file name is invented (R7).

#include "common.h"
#include "cdstg071/map_071_malduke.h"

/*
================
Map_GetJumpState

For a script: the player's jump (fldPlayer_t.jump), 0 while there is none
================
*/
s32 Map_GetJumpState( void )
{
    return mainIface->gameState->player->jump;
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
Map_SetPartyLayer

For a script: finds the party's place (partyX, partyZ) in list script variable 0 of the layer
spots, and puts the first script variable 1 characters of the party and the player on the spot's
layer; the leader's steps then sound with the map's sound 6 on layer 0, else as usual

The script variables and the spot are read through mainIface; the interface local is taken
after them (retail copies the loaded pointer into a register of its own)
================
*/
void Map_SetPartyLayer( void )
{
    mapIface_t   *ifc;
    layerSpot_t  *spots;
    s32             count;
    s32             list;
    s32             x;
    s32             z;
    s32             i;
    s32             k;

    count = mainIface->script->vars[1].n;
    x = mainIface->gameState->partyX;
    z = mainIface->gameState->partyZ;
    list = mainIface->script->vars[0].n;
    ifc = mainIface;
    for ( i = 0; ; i++ ) {
        spots = layerSpots[list];
        if ( spots[i].layer == -1 ) {
            return;
        }
        if ( x == spots[i].x && z == spots[i].z ) {
            for ( k = 0; k < count; k++ ) {
                ifc->gameState->places[ifc->gameState->party.ids[k]].body.layer = spots[i].layer;
                ifc->gameState->player->layer = ifc->layers[spots[i].layer / 2];
            }
            if ( spots[i].layer == 0 ) {
                ifc->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x6;
            } else {
                ifc->requests = MAPREQ_STEP_SOUND;
            }
            return;
        }
    }
}

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F040);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F088);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F08C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F21C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F220);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F344);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F348);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F794);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F798);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F868);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_8014F86C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150B8C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150B90);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150B94);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150B98);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150C24);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150C28);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150C50);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150C74);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150C98);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150CBC);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150CE0);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150D04);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150D28);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150D4C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150D70);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150D94);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150DB8);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150DBC);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150DDC);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/map_071_malduke", D_80150DE0);
