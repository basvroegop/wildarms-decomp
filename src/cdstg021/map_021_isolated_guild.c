// map_021_isolated_guild.c -- the program of map 21, Isolated Guild; BIN\CDSTG.BIN entry 21.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x5728 of the program, formerly 5728.c; the file name is invented (R7).

#include "common.h"
#include "cdstg021/map_021_isolated_guild.h"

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
Map_DrainParty

For a script: takes 9999 HP and MP from every character of the party, but leaves it 1 of each;
Rudy (character 0) keeps his MP
================
*/
void Map_DrainParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            game->chars[id].hp -= 9999;
            if ( game->chars[id].hp <= 0 ) {
                game->chars[id].hp = 1;
            }
            if ( id != 0 ) {
                game->chars[id].mp -= 9999;
                if ( game->chars[id].mp <= 0 ) {
                    game->chars[id].mp = 1;
                }
            }
        }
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

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F040);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F088);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F08C);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F208);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F20C);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F28C);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8014F290);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_801502DC);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_801502E0);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_801502E4);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_801502E8);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_80150324);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_80150328);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_8015032C);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_80150340);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/map_021_isolated_guild", D_80150344);
