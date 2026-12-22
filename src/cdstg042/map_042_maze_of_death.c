// map_042_maze_of_death.c -- the program of map 42, Maze of Death; BIN\CDSTG.BIN entry 42.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xA65C of the program, formerly A65C.c; the file name is invented (R7).

#include "common.h"
#include "cdstg042/map_042_maze_of_death.h"

/*
================
Map_SetHurtSound

For a script: a hurting floor sounds with the map's sound 10
================
*/
void Map_SetHurtSound( void )
{
    mainIface->requests = MAPREQ_HURT_SOUND | SND_MAP | 0xA;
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

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F040);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F088);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F08C);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F37C);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F380);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F398);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F39C);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F5F8);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F5FC);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F730);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014F734);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014FEBC);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014FEC0);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014FFD0);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8014FFD4);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_80151484);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_80151488);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8015148C);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_80151490);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801514EC);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801514F0);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_80151560);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801515CC);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8015163C);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_80151648);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_80151658);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_80151680);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_8015168C);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_80151698);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801516B0);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801516C0);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801516D4);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801516D8);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801516F0);

INCLUDE_RODATA("asm/cdstg042/nonmatchings/map_042_maze_of_death", D_801516F4);
