// E4E4.c -- BIN\CDSTG.BIN entry 71, the program of map 71; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg071/E4E4.h"

/*
================
func_8015D4E4
================
*/
s32 func_8015D4E4( void )
{
    return mainIface->gameState->player->unk_E0;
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
func_8015D52C

Finds the party's spot (main's unk_470, unk_474) in spot list script variable 0: the first
script variable 1 party characters face its direction, the map's view takes the layer of that
direction (/ 2), and main's flags get 0x10040006 for direction 0, else 0x10000000

The script variables and the spot are read through mainIface; the interface local is taken
after them (retail copies the loaded pointer into a register of its own)
================
*/
void func_8015D52C( void )
{
    mapIface_t   *ifc;
    unkStageSpot_t  *spots;
    s32             count;
    s32             list;
    s32             x;
    s32             z;
    s32             i;
    s32             k;

    count = mainIface->script->vars[1].n;
    x = mainIface->gameState->unk_470;
    z = mainIface->gameState->unk_474;
    list = mainIface->script->vars[0].n;
    ifc = mainIface;
    for ( i = 0; ; i++ ) {
        spots = D_8015D900[list];
        if ( spots[i].unk_4 == -1 ) {
            return;
        }
        if ( x == spots[i].unk_0 && z == spots[i].unk_2 ) {
            for ( k = 0; k < count; k++ ) {
                ifc->gameState->places[ifc->gameState->party.ids[k]].body.layer = spots[i].unk_4;
                ifc->gameState->player->layer = ifc->layers[spots[i].unk_4 / 2];
            }
            if ( spots[i].unk_4 == 0 ) {
                ifc->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x6;
            } else {
                ifc->requests = MAPREQ_STEP_SOUND;
            }
            return;
        }
    }
}

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F040);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F088);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F21C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F220);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F344);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F348);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F794);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F798);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F868);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_8014F86C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150B8C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150B90);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150B94);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150B98);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150C24);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150C28);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150C50);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150C74);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150C98);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150CBC);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150CE0);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150D04);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150D28);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150D4C);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150D70);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150D94);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150DB8);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150DBC);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150DDC);

INCLUDE_RODATA("asm/cdstg071/nonmatchings/E4E4", D_80150DE0);
