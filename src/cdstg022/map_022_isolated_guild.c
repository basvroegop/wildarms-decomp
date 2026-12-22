// map_022_isolated_guild.c -- the program of map 22, Isolated Guild; BIN\CDSTG.BIN entry 22.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x589C of the program, formerly 589C.c; the file name is invented (R7).

#include "common.h"
#include "cdstg022/map_022_isolated_guild.h"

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

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F040);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F088);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F08C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F208);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F20C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F29C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F2A0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_80150450);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_80150454);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_80150458);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8015045C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_80150498);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_8015049C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_801504A0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_801504B4);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/map_022_isolated_guild", D_801504B8);
