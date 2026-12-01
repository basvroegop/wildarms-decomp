// 103D0.c -- the unit every map program of BIN\CDSTG.BIN links last (the same bytes in all 127,
// relocations aside): small helpers on the game state, reached through WILDARMS.EXE's interface
// table. One file, built for each program (config/cdstg<nnn>.yaml: dir: ../cdstg000); placeholder
// unit name (R7). Boundaries and evidence: reports/overlays.md.

#include "cdstg000/103D0.h"

// the step func_8015F45C adds to a character's unk_1C: row 0 at 4, row 1 at 0, row 2 between;
// the column is rand() & 0xF
s8 D_8015F6DC[3][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, -1, -1, 0 },
};

/*
================
func_8015F3D0
================
*/
s32 func_8015F3D0( void )
{
    return D_8015F634->unk_18->unk_408->unk_0.unk_20;
}

/*
================
func_8015F3F8
================
*/
s32 func_8015F3F8( void )
{
    return D_8015F634->unk_18->unk_410->unk_58.unk_0;
}

/*
================
func_8015F420
================
*/
u32 func_8015F420( void )
{
    return D_8015F634->unk_2C[D_8015F634->unk_48->unk_20].unk_90 & 0x4000;
}

/*
================
func_8015F45C
================
*/
void func_8015F45C( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;
    s32 row;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id < 0 ) {
            continue;
        }
        if ( !( game->unk_14[id].unk_1 & 0x40 ) ) {
            game->unk_14[id].unk_4 = game->unk_14[id].unk_6;
        }
        game->unk_14[id].unk_8 = game->unk_14[id].unk_A;
        row = ( game->unk_14[id].unk_1C == 4 ) ? 0 : ( game->unk_14[id].unk_1C == 0 ) ? 1 : 2;
        game->unk_14[id].unk_1C += D_8015F6DC[row][D_8015F634->rand() & 0xF];
        if ( game->unk_14[id].unk_1C >= 5 ) {
            game->unk_14[id].unk_1C = 4;
        }
        if ( game->unk_14[id].unk_1C < 0 ) {
            game->unk_14[id].unk_1C = 0;
        }
    }
}

/*
================
func_8015F5C4
================
*/
void func_8015F5C4( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            game->unk_14[id].unk_1 = 0;
        }
    }
}
