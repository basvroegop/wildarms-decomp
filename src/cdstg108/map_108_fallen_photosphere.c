// map_108_fallen_photosphere.c -- the program of map 108 (nameless: the fallen Photosphere);
// BIN\CDSTG.BIN entry 108. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x5B7C of the program, formerly 5B7C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg108/map_108_fallen_photosphere.h"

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

Step handler of Map_StartRedFlicker's record: moves the brightness workC by workE and turns back
(at twice workD) once it leaves 88..128; the last two components of the map's tint (mapTint) get
it
================
*/
void Map_StepRedFlicker( progRec_t *rec )
{
    mapTint_t *fade;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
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
Map_SetFade

Starts main's screen fade (screenFade) from the colour (arg0, arg1, arg2) to (arg3, arg4,
arg5); the sign of arg7 picks the kind, its size goes to unk_4. A copy of WILDARMS.EXE's
Gfx_SetFade, through the interface table; nothing in this program calls it
================
*/
void Map_SetFade( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 )
{
    if ( arg7 != 0 ) {
        mainIface->fade->mode = ( arg7 > 0 ) ? 0x101 : 0x201;
    } else {
        mainIface->fade->mode = 0;
    }
    mainIface->fade->abr = arg6;
    mainIface->fade->speed = ABS( arg7 );
    mainIface->fade->r = arg0;
    mainIface->fade->g = arg1;
    mainIface->fade->b = arg2;
    mainIface->fade->rTo = arg3;
    mainIface->fade->gTo = arg4;
    mainIface->fade->bTo = arg5;
}

/*
================
Map_StartLightning

Start handler: takes the first free record for handler n, with its frame count cleared and the
first flash 60 frames on
================
*/
void Map_StartLightning( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workB = 0;
            rec->workE = 60;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepLightning

Step handler of Map_StartLightning's record: lightning. Every workE frames the map's tint
(mapTint) goes back to grey 128 and the next flash is set 20..78 frames on; 8 frames into each
period the fade starts to 24 (speed 4). A record turned off (id < 0) is freed, with the fade at
128. workB counts the frames
================
*/
void Map_StepLightning( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        mainIface->tint->on = 1;
        mainIface->tint->frames = 0x7FFF;
        mainIface->tint->r = mainIface->tint->rTo = 128;
        mainIface->tint->g = mainIface->tint->gTo = 128;
        mainIface->tint->b = mainIface->tint->bTo = 128;
        return;
    }
    if ( rec->workB % rec->workE == 0 ) {
        mainIface->tint->on = 1;
        mainIface->tint->frames = 0x7FFF;
        mainIface->tint->r = mainIface->tint->rTo = 128;
        mainIface->tint->g = mainIface->tint->gTo = 128;
        mainIface->tint->b = mainIface->tint->bTo = 128;
        rec->workE = mainIface->rand() % 30 * 2 + 20;
        rec->workB = 1;
    }
    if ( rec->workB % rec->workE == 8 ) {
        mainIface->tint->on = 1;
        mainIface->tint->frames = 0x7FFF;
        mainIface->tint->rTo = 24;
        mainIface->tint->gTo = 24;
        mainIface->tint->bTo = 24;
        mainIface->tint->step = 4;
    }
    rec->workB++;
}

/*
================
Map_StartSparkSource

Start handler: takes the first free record for handler n, at (160, 240), with its frame count
cleared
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
            rec->y = 240;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepSparkSource

Step handler of Map_StartSparkSource's record: a record turned off (id < 0) is freed; else every
32 frames gives the first free record handler 4 at a random place about the record's (x -160..
128, y -80..48, in steps of 32), with its own animation record (resource 402, entry 11). The place
is workA / y, the frame count workB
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
    if ( !( rec->workB & 0x1F ) ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 4;
                spark->workA = rec->workA + ( mainIface->rand() % 10 * 32 - 160 );
                spark->y = rec->y + ( mainIface->rand() % 5 * 32 - 80 );
                spark->workB = 0;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 1;
                spark->anim->resId = 402;
                spark->anim->entry = 11;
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
screen, for 49 frames. The place is workA / y, the frame count workB
================
*/
void Map_StepSpark( progRec_t *rec )
{
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 49 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartRedFlicker, Map_StepRedFlicker },
    { Map_StartLightning, Map_StepLightning },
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

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F040);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F088);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F08C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F32C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_8014F330);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B18);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B1C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B20);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B24);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B70);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B74);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B78);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B88);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/map_108_fallen_photosphere", D_80150B8C);
