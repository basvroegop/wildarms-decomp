// map_091.c -- the program of map 91 (nameless: an event with a narration); BIN\CDSTG.BIN entry 91.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x5200 of the program, formerly 5200.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg091/map_091.h"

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
Map_StartSparkSource

Start handler: takes the first free record for handler n, for the actor of the kind in script
variable 0 (workE), with workB cleared
================
*/
void Map_StartSparkSource( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            rec->workE = Map_FindActor( mainIface->script->vars[0].n );
            return;
        }
    }
}

/*
================
Map_StepSparkSource

Step handler: each frame, takes the first free record for handler 2 at a random place by the actor
of the kind in script variable 0 (x -64..56 in steps of 8, z 80..95 past it), with its own
animation record (resource 402, entry 9) at that place on the screen; counts the frames in workB.
A record with a negative id ends. The two sums are spelled so that GCC's folder keeps retail's
terms (x - 64, rand() % 16 + 80), as in cdstg051's spark spawner. The place is workA / y
================
*/
void Map_StepSparkSource( progRec_t *rec )
{
    progRec_t   *spark;
    s32             actor;
    s32             i;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    spark = mapRecs;
    actor = Map_FindActor( mainIface->script->vars[0].n );
    for ( i = 0; i < 32; i++, spark++ ) {
        if ( spark->id == 0 ) {
            spark->id = 2;
            spark->workA =
                mainIface->actors[actor].body.x - ( 64 - mainIface->rand() % 16 * 8 );
            spark->y =
                mainIface->actors[actor].body.z + 80 + mainIface->rand() % 16;
            spark->workB = 0;
            spark->anim = &mapRecAnims[i];
            spark->anim->flags = 0x1000;
            spark->anim->depth = 1;
            spark->anim->resId = 402;
            spark->anim->entry = 9;
            spark->anim->pos.vx = spark->workA - mainIface->layers[0]->scrollX - 160;
            spark->anim->pos.vy = spark->y - mainIface->layers[0]->scrollY - 120;
            spark->anim->pos.vz = 0;
            break;
        }
    }
    rec->workB++;
}

/*
================
Map_StepSpark

Step handler: keeps the animation at the record's place on the screen, and ends the record after
25 frames. The place is workA / y, the frame count workB
================
*/
void Map_StepSpark( progRec_t *rec )
{
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 25 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartSparkSource, Map_StepSparkSource },
    { NULL, Map_StepSpark },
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

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F040);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F088);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F08C);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F0FC);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F100);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F104);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F230);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F234);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F38C);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8014F390);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_80150484);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_80150488);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_8015048C);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_80150490);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_801504D4);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_801504D8);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_801504DC);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_801504EC);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/map_091", D_801504F0);
