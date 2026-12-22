// ED7C.c -- BIN\CDSTG.BIN entry 33, the program of map 33; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg033/ED7C.h"

/*
================
func_8015DD7C

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015DD7C( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}

/*
================
func_8015DDE8
================
*/
void func_8015DDE8( void )
{
    mainIface->gameState->charMaps[0] = 0x1E;
    mainIface->gameState->places[0].body.x = 0xFFF0;
    mainIface->gameState->places[0].body.z = 0xFFF0;
    mainIface->gameState->places[0].body.dir = 0xC;
}

/*
================
func_8015DE28

Every actor of kind 0x3A, 0x7C: its unk_64 to 0
================
*/
void func_8015DE28( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind == 0x3A || kind == 0x7C ) {
            mainIface->actors[i].held = 0;
        }
    }
}

/*
================
func_8015DEAC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015DEAC( s32 kind )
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
func_8015DF08

Init handler: takes the first free record for handler n, brightness 128 rising by 1, and gives
the first actor of kind script variable 9 its colour (animation flag 8) at grey 128
================
*/
void func_8015DF08( s32 n )
{
    progRec_t   *rec;
    s32             i;
    s32             actor;

    rec = D_8015E408;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_10 = 128;
            rec->unk_8 = 1;
            actor = func_8015DEAC( mainIface->script->vars[9].n );
            mainIface->actors[actor].anim.flags |= 8;
            mainIface->actors[actor].anim.r = mainIface->actors[actor].anim.g =
                mainIface->actors[actor].anim.b = 128;
            return;
        }
    }
}

/*
================
func_8015DFD4

Update handler of func_8015DF08's record: the actor's grey pulses between 96 and 192 by 1 a
frame; a record turned off (unk_4 < 0) ends once it is back at 128
================
*/
void func_8015DFD4( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    rec->unk_10 += rec->unk_8;
    if ( rec->unk_10 == 192 ) {
        rec->unk_8 = -1;
    }
    if ( rec->unk_10 == 96 ) {
        rec->unk_8 = 1;
    }
    actor = func_8015DEAC( mainIface->script->vars[9].n );
    mainIface->actors[actor].anim.r = mainIface->actors[actor].anim.g =
        mainIface->actors[actor].anim.b = rec->unk_10;
    if ( rec->id < 0 && rec->unk_10 == 128 ) {
        rec->id = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015E3D0[1] = {
    { func_8015DF08, func_8015DFD4 },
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
        D_8015E3D0[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_8015E3D0[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F040);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F088);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014FEE4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8014FEE8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_80150008);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_8015000C);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_801589B4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_801589B8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_801589BC);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_801589C0);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_801589F4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_801589F8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_801589FC);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_80158A10);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/ED7C", D_80158A14);
