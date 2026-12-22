// map_063_pandemonium.c -- the program of map 63, Pandemonium; BIN\CDSTG.BIN entry 63. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0xD43C of the program, formerly D43C.c; the file name is invented (R7).

#include "common.h"
#include "cdstg063/map_063_pandemonium.h"

/*
================
Map_PlaceParty

For a script: puts the three characters at places of their own on this map (charMaps, places)
================
*/
void Map_PlaceParty( void )
{
    mainIface->gameState->charMaps[0] = 0x3F;
    mainIface->gameState->places[0].body.x = 0x300;
    mainIface->gameState->places[0].body.z = 0xA04;
    mainIface->gameState->places[0].body.dir = 0xC;
    mainIface->gameState->charMaps[1] = 0x3F;
    mainIface->gameState->places[1].body.x = 0x300;
    mainIface->gameState->places[1].body.z = 0xE64;
    mainIface->gameState->places[1].body.dir = 0xC;
    mainIface->gameState->charMaps[2] = 0x3F;
    mainIface->gameState->places[2].body.x = 0x540;
    mainIface->gameState->places[2].body.z = 0xB44;
    mainIface->gameState->places[2].body.dir = 0xC;
}

/*
================
Map_FindActor

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 Map_FindActor( s32 kind )
{
    s32 n;
    s32 i;

    n = mainIface->actorCount;
    for ( i = 0; i < n; i++ ) {
        if ( mainIface->actors[i].def->kind == kind ) {
            break;
        }
    }
    return i;
}

/*
================
Map_ProjectActors

For a script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 |
variable 2, and lets the GTE project them (animation flag 2)
================
*/
void Map_ProjectActors( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = mainIface->script->vars[0].n;
    kind = mainIface->script->vars[1].n;
    lo = mainIface->script->vars[2].n;
    hi = mainIface->script->vars[3].n;
    for ( i = 0; i < n; i++ ) {
        id = Map_FindActor( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags |= 2;
    }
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
Map_SetStepSound

For a script: the leader's steps sound with the map's sound 8
================
*/
void Map_SetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x8;
}

/*
================
Map_ResetStepSound

For a script: the leader's steps sound as usual again
================
*/
void Map_ResetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND;
}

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

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F040);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F088);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F08C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F44C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F450);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F454);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F650);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F654);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F798);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8014F79C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80150578);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015057C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153220);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153224);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153228);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015322C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153278);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015327C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015330C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015331C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015332C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153348);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153358);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153384);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_801533A0);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_801533B0);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015340C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153454);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153470);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015348C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_801534C8);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_801534D8);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_801534E8);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_801534F8);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153508);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153518);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153528);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015352C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_80153548);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/map_063_pandemonium", D_8015354C);
