// map_096.c -- the program of map 96 (nameless: an event after map 95); BIN\CDSTG.BIN entry 96.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x79A4 of the program, formerly 79A4.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg096/map_096.h"

/*
================
Map_StartSparkSource

Start handler: takes the first free record for handler n, at 160, 208, with workB cleared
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
            rec->workA = 160;
            rec->y = 208;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepSparkSource

Step handler of Map_StartSparkSource's record: now and then requests the map's sound 2, and every
fourth frame starts a record of handler 2 at a random place around its own, with its own animation
record (resource 401, entry 17). The place is workA / y
================
*/
void Map_StepSparkSource( progRec_t *rec )
{
    s32             i;
    progRec_t   *spark;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( ( mainIface->rand() & 0x1F ) == 0 ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x2;
    }
    if ( ( rec->workB & 3 ) == 0 ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 2;
                spark->workA = rec->workA + ( mainIface->rand() % 80 - 40 );
                spark->y = rec->y + ( mainIface->rand() % 224 - 112 );
                spark->workB = 0;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 2;
                spark->anim->resId = 401;
                spark->anim->entry = 17;
                spark->anim->pos.vx = spark->workA - mainIface->layers[0]->scrollX - 160;
                spark->anim->pos.vy = spark->y - mainIface->layers[0]->scrollY - 120;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->workB++;
}

/*
================
Map_StepSpark

Step handler of Map_StepSparkSource's records: keeps the animation at the record's place on the
screen, and ends the record after 32 frames. The place is workA / y, the frame count workB
================
*/
void Map_StepSpark( progRec_t *rec )
{
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 32 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartMirrorBackdrop

A picture behind the map and its mirror image, with a colour cycle. Start handler: takes the first
free record for handler n with workB cleared, and sets up both buffers' two textured quads
================
*/
void Map_StartMirrorBackdrop( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    poly = &mirrorBackdrops[buf][j];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 512, 0 );
                    poly->clut = getClut( 0, 483 );
                    setUV4( poly, 0, 15, 160, 15, 0, 255, 160, 255 );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepMirrorBackdrop

Step handler of Map_StartMirrorBackdrop's record: unless a battle is on, adds both quads of the
buffer to ordering table 2 (entry 1) at the screen offset, the second one mirrored next to the
first, with the colour table moving on every second frame of a 10-frame cycle
================
*/
void Map_StepMirrorBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    POLY_FT4    *poly;
    u_long      *ot;
    s32         x;
    s32         y;

    ot = arg->ot[2];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( ( mainIface->runFlags & RUNF_BATTLE ) == 0 ) {
        poly = &mirrorBackdrops[buf][0];
        setXY4( poly, x, y, x + 160, y, x, y + 240, x + 160, y + 240 );
        // RULE-EXCEPTION: R31, getClut masks x >> 4 with 0x3F; retail ors the colour table's x
        // into the word unmasked
        poly->clut = 483 << 6 | rec->workB / 2 * 16 >> 4;
        addPrim( &ot[1], poly );
        poly = &mirrorBackdrops[buf][1];
        setXY4( poly, x + 320, y, x + 159, y, x + 320, y + 240, x + 159, y + 240 );
        poly->clut = 483 << 6 | rec->workB / 2 * 16 >> 4;
        addPrim( &ot[1], poly );
        rec->workB = ( rec->workB + 1 ) % 10;
    }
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
Map_TakeActorSlot

Takes the first free one of the 32 actor slots takenActorSlots: its index, or -1 when all are taken
================
*/
s32 Map_TakeActorSlot( void )
{
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        if ( takenActorSlots[i] == 0 ) {
            takenActorSlots[i] = 1;
            return i;
        }
    }
    return -1;
}

/*
================
Map_StartActorSparks

Start handler: frees all 32 actor slots, then takes the first free record for handler n with
workB cleared
================
*/
void Map_StartActorSparks( s32 n )
{
    progRec_t   *rec;
    s32             slot;
    s32             i;

    for ( slot = 31; slot >= 0; slot-- ) {
        takenActorSlots[slot] = 0;
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepActorSparks

Step handler of Map_StartActorSparks' record: every script variable 2 frames, a record of handler
5 for a free actor slot, at script variables 3 / 4 (in tiles) and with a step of length variable 5
in a random direction; the actor of kind variable 0 + its slot is shown at scale 0. workB counts
the frames. The actor's record gets its place in workA / y, its step in workC / workD, the slot in
workB and its frame count in workE
================
*/
void Map_StepActorSparks( progRec_t *rec )
{
    progRec_t   *spawn;
    s32             i;
    s32             slot;
    s32             angle;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workB % mainIface->script->vars[2].n == 0 ) {
        spawn = mapRecs;
        for ( i = 0; i < 32; i++, spawn++ ) {
            if ( spawn->id == 0 ) {
                slot = spawn->workB = Map_TakeActorSlot();
                if ( slot == -1 ) {
                    break;
                }
                spawn->id = 5;
                spawn->workA = mainIface->script->vars[3].n * 16;
                spawn->y = mainIface->script->vars[4].n * 16;
                spawn->workE = 0;
                angle = mainIface->rand() & 0xFFF;
                spawn->workC = mainIface->script->vars[5].n * mainIface->rsin( angle ) / 4096;
                spawn->workD = mainIface->script->vars[5].n * mainIface->rcos( angle ) / 4096;
                spawn->anim = NULL;
                i = Map_FindActor( spawn->workB + mainIface->script->vars[0].n );
                mainIface->actors[i].body.flags |= BODYF_SCALED;
                mainIface->actors[i].scaleX = 0;
                mainIface->actors[i].scaleY = 0;
                break;
            }
        }
    }
    rec->workB++;
}

/*
================
Map_StepActorSpark

Step handler of Map_StepActorSparks' records: moves the actor of kind script variable 0 + the slot
by the record's step, grows it by variable 1 a frame, and frees the slot and the record after
variable 6 frames. The place is workA / y and the step workC / workD (in 16ths), the slot workB,
the frame count workE
================
*/
void Map_StepActorSpark( progRec_t *rec )
{
    s32 i;

    i = Map_FindActor( rec->workB + mainIface->script->vars[0].n );
    rec->workA += rec->workC;
    rec->y += rec->workD;
    mainIface->actors[i].body.x = rec->workA / 16;
    mainIface->actors[i].body.z = rec->y / 16;
    mainIface->actors[i].scaleX += mainIface->script->vars[1].n;
    mainIface->actors[i].scaleY += mainIface->script->vars[1].n;
    if ( ++rec->workE >= mainIface->script->vars[6].n ) {
        takenActorSlots[rec->workB] = 0;
        rec->id = 0;
    }
}

/*
================
Map_StartSparkSourceB

Start handler: takes the first free record for handler n, at 160, 224, with workB cleared
================
*/
void Map_StartSparkSourceB( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 160;
            rec->y = 224;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepSparkSourceB

Step handler of Map_StartSparkSourceB's record: every 32 frames starts a record of handler 7 at a
random place around its own, with its own animation record (resource 402, entry 6). The place is
workA / y
================
*/
void Map_StepSparkSourceB( progRec_t *rec )
{
    s32             i;
    progRec_t   *spark;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( ( rec->workB & 0x1F ) == 0 ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 7;
                spark->workA = rec->workA + ( mainIface->rand() % 80 - 40 );
                spark->y = rec->y + ( mainIface->rand() % 192 - 96 );
                spark->workB = 0;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 2;
                spark->anim->resId = 402;
                spark->anim->entry = 6;
                spark->anim->pos.vx = spark->workA - mainIface->layers[0]->scrollX - 160;
                spark->anim->pos.vy = spark->y - mainIface->layers[0]->scrollY - 120;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->workB++;
}

/*
================
Map_StepSparkB

Step handler of Map_StepSparkSourceB's records: keeps the animation at the record's place on the
screen, and ends the record after 16 frames. The place is workA / y, the frame count workB
================
*/
void Map_StepSparkB( progRec_t *rec )
{
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 16 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[7] = {
    { Map_StartSparkSource, Map_StepSparkSource },
    { NULL, Map_StepSpark },
    { Map_StartMirrorBackdrop, Map_StepMirrorBackdrop },
    { Map_StartActorSparks, Map_StepActorSparks },
    { NULL, Map_StepActorSpark },
    { Map_StartSparkSourceB, Map_StepSparkSourceB },
    { NULL, Map_StepSparkB },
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

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F040);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F088);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F08C);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F500);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_8014F504);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_801509F0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_801509F4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_801509F8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_801509FC);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_80150A50);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_80150A54);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_80150A58);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_80150A6C);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/map_096", D_80150A70);
