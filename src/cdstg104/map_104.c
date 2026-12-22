// map_104.c -- the program of map 104 (nameless: the epilogue, the last part); BIN\CDSTG.BIN entry
// 104. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x6D84 of the program, formerly 6D84.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg104/map_104.h"

/*
================
Map_StartFlierSource

Start handler: takes the first free record for Map_StepFlierSource, without an animation
================
*/
void Map_StartFlierSource( s32 id )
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
Map_StepFlierSource

Step handler (a record turned off is freed): every 16 frames (workB) the first free record
becomes handler 2, at a random angle from 256..1023 200 out from the screen's middle, in 16ths
(workA, y), with its own animation record (resource 401, entry 0) there, and a step (workC,
workD) of 32, 64 or 96 / 4096 along a random angle from 320..831
================
*/
void Map_StepFlierSource( progRec_t *src )
{
    progRec_t   *rec;
    s32             i;
    s32             angle;
    s32             speed;

    if ( src->id < 0 ) {
        src->id = 0;
        return;
    }
    if ( !( src->workB & 0xF ) ) {
        rec = mapRecs;
        for ( i = 0; i < 32; i++, rec++ ) {
            if ( rec->id == 0 ) {
                rec->id = 2;
                angle = mainIface->rand() % 768 + 256;
                rec->workA = ( mainIface->layers[0]->scrollX + 160 -
                               mainIface->rsin( angle ) * 200 / 4096 ) * 16;
                rec->y = ( mainIface->layers[0]->scrollY + 160 +
                               mainIface->rcos( angle ) * 200 / 4096 ) * 16;
                rec->anim = &mapRecAnims[i];
                rec->anim->flags = 0x1000;
                rec->anim->depth = 0;
                rec->anim->resId = 401;
                rec->anim->entry = 0;
                rec->anim->pos.vx = rec->workA / 16 - mainIface->layers[0]->scrollX - 160;
                rec->anim->pos.vy = rec->y / 16 - mainIface->layers[0]->scrollY - 120;
                rec->anim->pos.vz = 0;
                angle = mainIface->rand() % 512 + 320;
                speed = ( mainIface->rand() % 3 + 1 ) * 32;
                rec->workC = speed * mainIface->rsin( angle ) / 4096;
                rec->workD = speed * mainIface->rcos( angle ) / 4096;
                break;
            }
        }
    }
    src->workB++;
}

/*
================
Map_StepFlier

Step handler of a flier Map_StepFlierSource started: the record's place (workA, y, in 16ths)
moves by its step (workC right, workD up) and its animation follows it on the screen; the record
ends past x 180
================
*/
void Map_StepFlier( progRec_t *rec )
{
    rec->workA += rec->workC;
    rec->y -= rec->workD;
    rec->anim->pos.vx = rec->workA / 16 - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y / 16 - mainIface->layers[0]->scrollY - 120;
    if ( rec->anim->pos.vx >= 180 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartFadingTrio

Three that come up out of the dark, draw together and fade again. Start handler: takes the first
three free records for handler n (workB cleared), placed k / 1..3 of the way along a line at
angle 0x400, 48 long, from (196, 824) (in 16ths, workA and y), with a step (workC, workD) of
1 / 16 of the way back, and each its own animation record (resource 401, mode 1, entry k, black)
there; k is the count of records taken so far plus one
================
*/
void Map_StartFadingTrio( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workB = 0;
            rec->workA = ( 196 - ( count + 1 ) * 48 * mainIface->rsin( 0x400 ) / 4096 ) * 16;
            // rsin again, as retail (rcos may have been meant)
            rec->y = ( ( count + 1 ) * 48 * mainIface->rsin( 0x400 ) / 4096 + 824 ) * 16;
            rec->workC = ( 196 - rec->workA / 16 ) / 16;
            rec->workD = ( 824 - rec->y / 16 ) / 16;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1008;
            rec->anim->r = 0;
            rec->anim->g = 0;
            rec->anim->b = 0;
            rec->anim->depth = 1;
            rec->anim->resId = 401;
            rec->anim->entry = count + 1;
            rec->anim->pos.vx = rec->workA / 16 - mainIface->layers[0]->scrollX - 160;
            rec->anim->pos.vy = rec->y / 16 - mainIface->layers[0]->scrollY - 120;
            rec->anim->pos.vz = 0;
            count++;
        }
    }
}

/*
================
Map_StepFadingTrio

Step handler of Map_StartFadingTrio's records: unless the debug view, a battle, a screen or the
menu is on, and while script variable 0 is set, the animation sits at the record's place; for 256
frames (workB) it brightens by 2 a frame up to 32 and the place moves by the step (workC,
workD), then it darkens by 4 a frame down to 0
================
*/
void Map_StepFadingTrio( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( mainIface->script->vars[0].n == 0 ) {
        return;
    }
    rec->anim->pos.vx = rec->workA / 16 - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y / 16 - mainIface->layers[0]->scrollY - 120;
    if ( rec->workB < 256 ) {
        if ( rec->anim->r < 32 ) {
            rec->anim->r += 2;
            rec->anim->g += 2;
            rec->anim->b += 2;
        }
        rec->workA += rec->workC;
        rec->y += rec->workD;
    } else if ( rec->anim->r != 0 ) {
        rec->anim->r -= 4;
        rec->anim->g -= 4;
        rec->anim->b -= 4;
    }
    rec->workB++;
}

/*
================
Map_StartCaption

Start handler: takes the first free record for handler n, without an animation and with its
brightness workB cleared, and sets up both buffers' sprite (72 x 24, black, semi-transparent) and
its draw mode (dithered, drawing to the display area allowed; as cdstg077's Map_StartCaption)
================
*/
void Map_StartCaption( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x66
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &captions[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 48, 497 );
                setUV0( sprt, 40, 0 );
                setWH( sprt, 72, 24 );
                setRGB0( sprt, 0, 0, 0 );
                setStgDrawMode( &captionModes[buf], 1, 1, getTPage( 0, 2, 704, 256 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepCaption

Step handler of Map_StartCaption's record: unless a battle is on, the buffer's sprite at (216,
184) from the view's origin, at grey workB, and its draw mode into entry 1 of the fifth ordering
table; the grey goes up by one a frame to 128 (as cdstg077's Map_StepCaption)
================
*/
void Map_StepCaption( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;

    ot = &arg->ot[4][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    sprt = &captions[buf];
    setXY0( sprt, x + 216, y + 184 );
    setRGB0( sprt, rec->workB, rec->workB, rec->workB );
    addPrim( ot, sprt );
    addPrim( ot, &captionModes[buf] );
    if ( rec->workB < 128 ) {
        rec->workB++;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartFlierSource, Map_StepFlierSource },
    { NULL, Map_StepFlier },
    { Map_StartFadingTrio, Map_StepFadingTrio },
    { Map_StartCaption, Map_StepCaption },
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

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F040);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F088);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F08C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F20C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F210);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F26C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_8014F270);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A44);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A48);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A4C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A50);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A54);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A58);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A5C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A6C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/map_104", D_80150A70);
