// 7E74.c -- BIN\CDSTG.BIN entry 126, the program of map 126; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg126/7E74.h"

/*
================
func_80156E74

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80156E74( s32 kind )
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
func_80156ED0

Sets flag n of the game's flag words (gameFlags)
================
*/
void func_80156ED0( s32 n )
{
    mainIface->gameFlags[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_80156F18

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_80156F18( void )
{
    fldActor_t *actor;

    if ( mainIface->gameState->leader->touched != 0 ) {
        func_80156ED0( 0x1E0 );
    }
    actor = &mainIface->actors[func_80156E74( mainIface->script->vars[1].n )];
    actor->def->item = -1;
}

/*
================
func_80156FA4

Init handler: takes the first free record for handler n at the place of the first actor of
kind script variable 0, for a bounce: x speed script variable 1, falling from 896 up (in 16ths)
at -128 and gravity 4
================
*/
void func_80156FA4( s32 n )
{
    progRec_t   *rec;
    s32             i;
    s32             actor;

    rec = D_80157980;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = func_80156E74( mainIface->script->vars[0].n );
            rec->unk_8 = mainIface->actors[actor].body.x;
            rec->unk_C = mainIface->actors[actor].body.z;
            rec->unk_14 = 0;
            rec->unk_16 = 0;
            rec->unk_18 = 0x380;
            rec->unk_1C = 0;
            rec->unk_1E = -128;
            rec->unk_1A = mainIface->script->vars[1].n;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80157088

Update handler of func_80156FA4's record: moves the actor of kind script variable 0 along the
bounce. Each landing (896) sets main's flags 0x1000016 and halves the bounce; it ends once the
bounce is gone
================
*/
void func_80157088( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->unk_14 += rec->unk_1A;
    rec->unk_16 += rec->unk_1C += 4;
    if ( rec->unk_16 > 0x380 ) {
        mainIface->requests = MAPREQ_SOUND | 0x16;
        rec->unk_16 = 0x380;
        rec->unk_1C = rec->unk_1E = rec->unk_1E / 2;
        rec->unk_18 /= 3;
        if ( rec->unk_1C == 0 ) {
            rec->id = 0;
        }
    }
    actor = func_80156E74( mainIface->script->vars[0].n );
    mainIface->actors[actor].body.x = rec->unk_8 + rec->unk_14 / 16;
    mainIface->actors[actor].body.z = rec->unk_C + rec->unk_16 / 16;
}

/*
================
func_801571F4

Init handler: takes the first free record for handler n at the place of the first actor of
kind script variable 0, in state 0 with its frame count cleared
================
*/
void func_801571F4( s32 n )
{
    progRec_t   *rec;
    s32             i;
    s32             actor;

    rec = D_80157980;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = func_80156E74( mainIface->script->vars[0].n );
            rec->unk_8 = mainIface->actors[actor].body.x;
            rec->unk_C = mainIface->actors[actor].body.z;
            rec->unk_10 = 0;
            rec->unk_18 = 0;
            return;
        }
    }
}

/*
================
func_801572B0

Update handler of func_801571F4's record: after 60 frames (state 0) the actor of kind script
variable 0 gets animation unk_26 0, then (state 1) walks right by 4 until past 688, where it
gets unk_8C 8 and the record ends
================
*/
void func_801572B0( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    actor = func_80156E74( mainIface->script->vars[0].n );
    switch ( rec->unk_10 ) {
    case 0:
        if ( ++rec->unk_18 > 60 ) {
            mainIface->actors[actor].body.layer = 0;
            rec->unk_10 = 1;
        }
        break;
    case 1:
        mainIface->actors[actor].body.x += 4;
        if ( mainIface->actors[actor].body.x > 688 ) {
            mainIface->actors[actor].state = 8;
            rec->id = 0;
        }
        break;
    }
}

/*
================
func_801573C8

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_801573C8( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = D_80157980;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
func_80157410

Update handler: walks each party character right by 4 with the layer's view (x - 160, y - 120)
on it; once one is past 672, script variable 1 goes to 1 and the record ends
================
*/
void func_80157410( progRec_t *rec )
{
    fldLayer_t      *layer;
    gameState_t     *game;
    s32             i;
    s32             id;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            game->places[id].body.x += 4;
            layer->scrollX = game->places[id].body.x - 160;
            layer->scrollY = game->places[id].body.z - 120;
            if ( game->places[id].body.x > 672 ) {
                mainIface->script->vars[1].n = 1;
                rec->id = 0;
            }
        }
    }
    layer->flags |= 3;
}

/*
================
func_801574DC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_801574DC( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = D_80157980;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
func_80157524
================
*/
void func_80157524( progRec_t *rec )
{
    mainIface->requests = MAPREQ_KNOCK_BACK;
    rec->id = 0;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015792C[4] = {
    { func_80156FA4, func_80157088 },
    { func_801571F4, func_801572B0 },
    { func_801573C8, func_80157410 },
    { func_801574DC, func_80157524 },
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
        D_8015792C[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_8015792C[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

/*
================
func_801575EC

Every actor of kind 0x76: animation flag 0x400 on
================
*/
void func_801575EC( void )
{
    fldActor_t *actor;
    s32 n;
    s32 i;

    n = mainIface->actorCount;
    actor = mainIface->actors;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( actor->def->kind == 0x76 ) {
            actor->anim.flags |= 0x400;
        }
    }
}

/*
================
func_80157658

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_80157658( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F040);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F088);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F08C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F308);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F30C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F448);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F44C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014FD60);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014FD64);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152118);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8015211C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152120);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152124);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152180);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152184);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801521D4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801521F0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152210);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152230);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152250);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152270);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152280);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152290);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801522AC);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801522C8);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801522E4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801522F4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152304);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152308);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8015231C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152320);
