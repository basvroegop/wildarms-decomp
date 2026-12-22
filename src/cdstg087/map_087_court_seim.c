// map_087_court_seim.c -- the program of map 87 (nameless: an event at Court Seim); BIN\CDSTG.BIN
// entry 87. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x755C of the program, formerly 755C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg087/map_087_court_seim.h"

/*
================
Map_StartTiledBackdrop

Start handler: takes the first free record for handler n and sets up both buffers' four sprites
(160 x 128 each, a 2 x 2 tiling of the texture) and draw mode
================
*/
void Map_StartTiledBackdrop( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             k;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 4; k++ ) {
                    sprt = &tiledBackdrops[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 482 );
                    setUV0( sprt, 0, k / 2 * 128 );
                    setWH( sprt, 160, 128 );
                }
                setStgDrawMode( &tiledBackdropModes[buf], 0, 1, getTPage( 0, 1, 448, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepTiledBackdrop

Step handler: unless a battle is on, places the four sprites at the view's origin and adds them
and their draw mode to the ordering table
================
*/
void Map_StepTiledBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     k;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    for ( k = 0; k < 4; k++ ) {
        sprt = &tiledBackdrops[buf][k];
        setXY0( sprt, k % 2 * 160 + x, k / 2 * 128 + y );
        addPrim( ot, sprt );
    }
    addPrim( ot, &tiledBackdropModes[buf] );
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
Map_StartActorGlide

Start handler: takes the first free record for handler n, without an animation, at the place of
the actor of the kind in script variable 0 (in 16ths), with a step of 12 in the direction of
script variable 1 (workC its sine, workD its cosine part)
================
*/
void Map_StartActorGlide( s32 n )
{
    progRec_t   *rec;
    s32             actor;
    s32             dir;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = Map_FindActor( mainIface->script->vars[0].n );
            rec->workA = mainIface->actors[actor].body.x << 4;
            rec->y = mainIface->actors[actor].body.z << 4;
            dir = mainIface->script->vars[1].n;
            rec->workC = mainIface->rsin( dir ) * 12 / 4096;
            rec->workD = mainIface->rcos( dir ) * 12 / 4096;
            return;
        }
    }
}

/*
================
Map_StepActorGlide

Step handler of Map_StartActorGlide's record: unless a battle or a screen is on, puts the actor of
the kind in script variable 0 at the record's place, then moves the place by its step; below x
0x130 (in 16ths), or with a negative id, the record ends. The place is workA / y, in 16ths
================
*/
void Map_StepActorGlide( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    if ( rec->id >= 0 ) {
        actor = Map_FindActor( mainIface->script->vars[0].n );
        mainIface->actors[actor].body.x = rec->workA / 16;
        mainIface->actors[actor].body.z = rec->y / 16;
        rec->workA += rec->workC;
        rec->y += rec->workD;
        if ( rec->workA >= 0x130 ) {
            return;
        }
    }
    rec->id = 0;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartTiledBackdrop, Map_StepTiledBackdrop },
    { Map_StartActorGlide, Map_StepActorGlide },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F040);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F088);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F08C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F10C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F110);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F114);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F138);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F13C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F260);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F264);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F308);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8014F30C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_801503F0);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_801503F4);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_801503F8);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_801503FC);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_80150420);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_80150424);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_80150428);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_8015043C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/map_087_court_seim", D_80150440);
