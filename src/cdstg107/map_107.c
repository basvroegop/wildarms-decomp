// map_107.c -- the program of map 107 (nameless: the epilogue, part 1); BIN\CDSTG.BIN entry 107.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x706C of the program, formerly 706C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg107/map_107.h"

/*
================
Map_ResetFountainPoint

Starts particle i of fountainPoints again at (0xA00, 0xB20) with a random step of 32..71 along a
random angle (/ 4096)
================
*/
void Map_ResetFountainPoint( s32 i )
{
    s32 angle;
    s32 speed;

    fountainPoints[i].x = 0xA00;
    fountainPoints[i].y = 0xB20;
    angle = mainIface->rand() & 0xFFF;
    speed = mainIface->rand() % 40 + 32;
    fountainPoints[i].stepX = speed * mainIface->rsin( angle ) / 4096;
    fountainPoints[i].stepY = speed * mainIface->rcos( angle ) / 4096;
    fountainPoints[i].ticks = 0;
}

/*
================
Map_StartFountain

A fountain of 64 particles. Start handler: takes the first free record for handler n, without an
animation, and for both buffers starts the 64 particles (Map_ResetFountainPoint), each 4 frames
after the one before (delay), with their sprites (16 x 16) and the sprites' draw mode
================
*/
void Map_StartFountain( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 64; j++ ) {
                    Map_ResetFountainPoint( j );
                    fountainPoints[j].delay = j * 4;
                    sprt = &fountainSprites[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 497 );
                    setWH( sprt, 16, 16 );
                }
                setStgDrawMode( &fountainModes[buf], 0, 1, getTPage( 0, 1, 704, 256 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepFountain

Step handler of Map_StartFountain's record: unless a battle is on (a record turned off is freed),
each of the 64 particles waits out its delay, then is drawn into entry 1 of the second ordering
table at its place (in 16ths, centred 8 left and up of the view's origin) with frame ticks / 8 of
its texture strip, moves on by its step and starts again (Map_ResetFountainPoint) once it is
outside -256..0x1400 x -256..0xF00; then the particles' draw mode
================
*/
void Map_StepFountain( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     i;

    ot = &arg->ot[1][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    for ( i = 0; i < 64; i++ ) {
        sprt = &fountainSprites[buf][i];
        if ( fountainPoints[i].delay != 0 ) {
            fountainPoints[i].delay--;
            continue;
        }
        setXY0( sprt, fountainPoints[i].x / 16 - 8 + x, fountainPoints[i].y / 16 - 8 + y );
        setUV0( sprt, fountainPoints[i].ticks / 8 * 16, 0 );
        addPrim( ot, sprt );
        fountainPoints[i].x += fountainPoints[i].stepX;
        fountainPoints[i].y += fountainPoints[i].stepY;
        fountainPoints[i].ticks = ( fountainPoints[i].ticks + 1 ) % 32;
        if ( fountainPoints[i].x < -256 || fountainPoints[i].x > 0x1400
             || fountainPoints[i].y < -256 || fountainPoints[i].y > 0xF00 ) {
            Map_ResetFountainPoint( i );
        }
    }
    addPrim( ot, &fountainModes[buf] );
}

/*
================
Map_StartRisers

Start handler: starts up to 16 free records with handler n, each with a random rise speed of
16..47 in workD and a random depth below the screen (y, in 16ths), and its own animation
record (resource 400, entry 28 or 29, grey 192) at a random x of -32..31 and that depth (as
cdstg092's Map_StartRisers)
================
*/
void Map_StartRisers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 16 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workD = mainIface->rand() % 32 + 16;
            rec->y = ( -120 - ( mainIface->rand() & 0x7F ) ) * 16;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x100A;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = mainIface->rand() % 2 + 28;
            rec->anim->pos.vx = mainIface->rand() % 64 - 32;
            rec->anim->pos.vy = rec->y / 16;
            rec->anim->pos.vz = 0;
            count++;
            rec->anim->r = rec->anim->g = rec->anim->b = 0xC0;
        }
    }
}

/*
================
Map_StepRisers

Step handler of Map_StartRisers' records: unless the debug view, a battle, a screen or the menu is
on, the animation rises by workD a frame (in 16ths); once it is past the top it starts again at
the bottom (y -136) with a random entry and x, or the record ends if it is turned off (as
cdstg092's Map_StepRisers)
================
*/
void Map_StepRisers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->y += rec->workD;
    rec->anim->pos.vy = rec->y / 16;
    if ( rec->anim->pos.vy > 120 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        rec->anim->entry = mainIface->rand() % 2 + 28;
        rec->anim->frame = -1;
        rec->anim->hold = 0;
        rec->anim->flags = 0x100A;
        rec->anim->pos.vx = mainIface->rand() % 64 - 32;
        rec->y = -0x880;
        rec->anim->pos.vy = -136;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartFountain, Map_StepFountain },
    { Map_StartRisers, Map_StepRisers },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for; n < 0 runs behaviour -n for the actor argv
points to
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc < 0 ) {
        mapHandlers[-argc - 1].step( -argc, argv );
    } else if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F040);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F088);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F08C);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F230);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8014F234);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_801500F8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_801500FC);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_80150100);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_80150104);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_80150118);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_8015011C);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_80150120);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_80150134);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/map_107", D_80150138);
