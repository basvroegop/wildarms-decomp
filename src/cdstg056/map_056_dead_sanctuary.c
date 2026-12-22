// map_056_dead_sanctuary.c -- the program of map 56, Dead Sanctuary; BIN\CDSTG.BIN entry 56.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xC008 of the program, formerly C008.c; the file name is invented (R7).

#include "common.h"
#include "cdstg056/map_056_dead_sanctuary.h"

/*
================
Map_TeachForce

For a script: teaches the party Cecilia's third Force command (forceRecord_t.known)
================
*/
void Map_TeachForce( void )
{
    mainIface->gameState->forces[2].known |= 4;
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

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F040);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F088);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F08C);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F260);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F264);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F268);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F4C4);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F4C8);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F604);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014F608);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014FDB4);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8014FDB8);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152108);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8015210C);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152110);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152114);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152148);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_8015214C);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152190);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_801521A0);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_801521B0);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_801521C0);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_801521D0);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_801521EC);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152208);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152214);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152220);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152230);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152240);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152250);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152260);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152270);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152274);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152290);

INCLUDE_RODATA("asm/cdstg056/nonmatchings/map_056_dead_sanctuary", D_80152294);
