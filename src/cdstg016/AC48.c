// AC48.c -- BIN\CDSTG.BIN entry 16, the program of map 16; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg016/AC48.h"

/*
================
func_80159C48
================
*/
void func_80159C48( void )
{
    mainIface->gameState->forces[0].known |= 8;
}

/*
================
func_80159C70

Init handler: unless a record already runs handler 1, takes the first free record for handler
n and sets up both buffers' quad: semi-transparent (mode 2), the whole 256 x 256 texture
================
*/
void func_80159C70( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;

    rec = D_8015A318;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = D_8015A318;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015A2C8[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2F );
                poly->tpage = getTPage( 0, 2, 960, 0 );
                poly->clut = getClut( 0, 490 );
                setUV4( poly, 0, 0, 255, 0, 0, 255, 255, 255 );
            }
            return;
        }
    }
}

/*
================
func_80159D4C

Update handler of func_80159C70's record: unless main's flags 0x60000000, the buffer's quad over
the screen and 32 past each edge, into entry 1 of the fourth ordering table
================
*/
void func_80159D4C( progRec_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;

    ot = &arg->unk_0[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    poly = &D_8015A2C8[buf];
    setXY4( poly, x - 32, y - 32, x + 352, y - 32, x - 32, y + 288, x + 352, y + 288 );
    addPrim( ot, poly );
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A28C[1] = {
    { func_80159C70, func_80159D4C },
};

/*
================
main

The program's entry, run by main's Exec with argc n: n > 0 runs the init handler of entry n - 1;
n = 0 the update handler of the entry the record WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        D_8015A28C[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_8015A28C[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

/*
================
func_80159EB0

Every actor of kind script variable 18: its unk_64 to 0
================
*/
void func_80159EB0( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == mainIface->script->vars[18].n ) {
            mainIface->actors[i].held = 0;
        }
    }
}

/*
================
func_80159F28
================
*/
void func_80159F28( void )
{
    mainIface->gameState->charMaps[0] = 0x10;
    mainIface->gameState->places[0].body.x = 0x230;
    mainIface->gameState->places[0].body.z = 0x64;
    mainIface->gameState->places[0].body.dir = 0xC;
}

/*
================
func_80159F68
================
*/
void func_80159F68( void )
{
    mainIface->gameState->charMaps[1] = 0x10;
    mainIface->gameState->places[1].body.x = 0xA0;
    mainIface->gameState->places[1].body.z = 0x1DC;
    mainIface->gameState->places[1].body.dir = 0;
}

/*
================
func_80159FA4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80159FA4( void )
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

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F040);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F088);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F08C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F21C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F220);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F34C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F350);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F514);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F518);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EDC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EE0);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EE4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EE8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EFC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151F00);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151F04);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151F20);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151F24);
