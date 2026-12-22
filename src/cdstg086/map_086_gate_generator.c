// map_086_gate_generator.c -- the program of map 86 (nameless: the Gate Generator); BIN\CDSTG.BIN
// entry 86. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x8FAC of the program, formerly 8FAC.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg086/map_086_gate_generator.h"

/*
================
Map_ToggleActorsHeld

For a script: lets the actors stand still, or move again (RUNF_ACTORS_HELD)
================
*/
void Map_ToggleActorsHeld( void )
{
    mainIface->requests = MAPREQ_TOGGLE_RUNF | RUNF_ACTORS_HELD;
}

/*
================
Map_StartTintFlicker

Start handler: takes the first free record for handler n, brightness 128 moving by 2 (turning by
-1), and starts the map's tint (mapTint) at grey 128
================
*/
void Map_StartTintFlicker( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = 128;
            rec->workD = -1;
            rec->workE = 2;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = 128;
            mainIface->tint->g = mainIface->tint->gTo = 128;
            mainIface->tint->b = mainIface->tint->bTo = 128;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepTintFlicker

Step handler of Map_StartTintFlicker's record: a record turned off (id < 0) is freed; else moves
the brightness workC by workE and turns back (at twice workD) once it leaves 104..176; the
first two components of the map's tint (mapTint) get it
================
*/
void Map_StepTintFlicker( progRec_t *rec )
{
    mapTint_t *fade;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    rec->workC += rec->workE;
    if ( rec->workC < 104 || rec->workC > 176 ) {
        rec->workD = -rec->workD;
        rec->workE = rec->workD * 2;
    }
    if ( rec->workC > 176 ) {
        rec->workC = 176;
    }
    if ( rec->workC < 104 ) {
        rec->workC = 104;
    }
    mainIface->tint->frames = 0x7FFF;
    fade = mainIface->tint;
    fade->g = fade->gTo = fade->r = fade->rTo = rec->workC;
    mainIface->layers[0]->flags |= 3;
}

/*
================
Map_StartRedFlicker

Start handler: takes the first free record for handler n, brightness 128 moving by 2 (turning by
-1), and starts the map's tint (mapTint) at 240, 128, 128
================
*/
void Map_StartRedFlicker( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = 128;
            rec->workD = -1;
            rec->workE = 2;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = 240;
            mainIface->tint->g = mainIface->tint->gTo = 128;
            mainIface->tint->b = mainIface->tint->bTo = 128;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepRedFlicker

Step handler of Map_StartRedFlicker's record: as Map_StepTintFlicker, within 88..128, for the last
two components of the map's tint (mapTint). The brightness is workC, its step workE, the turn's
sign workD
================
*/
void Map_StepRedFlicker( progRec_t *rec )
{
    mapTint_t *fade;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    rec->workC += rec->workE;
    if ( rec->workC < 88 || rec->workC > 128 ) {
        rec->workD = -rec->workD;
        rec->workE = rec->workD * 2;
    }
    if ( rec->workC > 128 ) {
        rec->workC = 128;
    }
    if ( rec->workC < 88 ) {
        rec->workC = 88;
    }
    mainIface->tint->frames = 0x7FFF;
    fade = mainIface->tint;
    fade->g = fade->gTo = fade->b = fade->bTo = rec->workC;
    mainIface->layers[0]->flags |= 3;
}

/*
================
Map_StartSparkSource

Puts id into the first free record of the map's 32 (id 0), without an animation and with workB
cleared
================
*/
void Map_StartSparkSource( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepSparkSource

Step handler: a record turned off (id < 0) is freed; else every fourth frame gives the first free
record handler 4 at a random place (x 96..216, y 112..168, in steps of 8), with its own animation
record (resource 402, entry 13) there on the screen. The spark gets its place in workA / y
================
*/
void Map_StepSparkSource( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( rec->workB & 3 ) ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 4;
                spark->workA = mainIface->rand() % 16 * 8 + 96;
                spark->y = mainIface->rand() % 8 * 8 + 112;
                spark->workB = 0;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1002;
                spark->anim->depth = 1;
                spark->anim->resId = 402;
                spark->anim->entry = 13;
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
screen, for 31 frames. The place is workA / y, the frame count workB
================
*/
void Map_StepSpark( progRec_t *rec )
{
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 31 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartFlashSource

Puts id into the first free record of the map's 32 (id 0), without an animation and with workB
cleared
================
*/
void Map_StartFlashSource( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepFlashSource

Step handler: a record turned off (id < 0) is freed; else every fourth frame gives the first free
record handler 6 with its own animation record (resource 402, entry 16) at a random place on the
screen (steps of 16)
================
*/
void Map_StepFlashSource( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( rec->workB & 3 ) ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 6;
                spark->workB = 0;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 1;
                spark->anim->resId = 402;
                spark->anim->entry = 16;
                spark->anim->pos.vx = mainIface->rand() % 20 * 16 - 160;
                spark->anim->pos.vy = mainIface->rand() % 15 * 16 - 120;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->workB++;
}

/*
================
Map_StepOneShot

Step handler of Map_StepFlashSource's records: ends them after 40 frames. workB counts the frames
================
*/
void Map_StepOneShot( progRec_t *rec )
{
    if ( ++rec->workB >= 40 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { Map_StartTintFlicker, Map_StepTintFlicker },
    { Map_StartRedFlicker, Map_StepRedFlicker },
    { Map_StartSparkSource, Map_StepSparkSource },
    { NULL, Map_StepSpark },
    { Map_StartFlashSource, Map_StepFlashSource },
    { NULL, Map_StepOneShot },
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

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F040);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F088);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F08C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F200);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F38C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F390);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_8014F3BC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150D70);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150D74);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150D78);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150D7C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150E00);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150E04);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150E08);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150E20);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/map_086_gate_generator", D_80150E24);
