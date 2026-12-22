// map_125_malduke.c -- the program of map 125, Malduke; BIN\CDSTG.BIN entry 125. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0x73D8 of the program, formerly 73D8.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg125/map_125_malduke.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F040);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F088);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F08C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F214);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F218);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F34C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8014F350);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_80151888);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8015188C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_80151890);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_80151894);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_80151920);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_80151924);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_80151928);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_8015193C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/map_125_malduke", D_80151940);


/*
================
Map_StartScrollScreen

Start handler: unless a record already runs handler 1, takes the first free record for handler n
(its scroll workA, y at 0) and sets up both buffers' screen sprite and its draw mode
================
*/
void Map_StartScrollScreen( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            rec->y = 0;
            // RULE-EXCEPTION: R31, setSprt and setShadeTex( sprt, 1 ) store the length alone (sb)
            // and the code twice; retail writes the whole tag word, length 4 and no link, and code
            // 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &scrollScreens[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 487 );
                setWH( sprt, 320, 240 );
                setStgDrawMode( &scrollScreenModes[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepScrollScreen

Step handler of Map_StartScrollScreen's record: adds the screen sprite, its texture scrolled by
the record's workA, y (in 16ths; an odd offset moves the sprite back by one instead), and its
draw mode to the ordering table
================
*/
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    u32     u;
    u32     v;

    ot = arg->ot[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    u = rec->workA / 16 % 256;
    v = rec->y / 16 % 256;
    sprt = &scrollScreens[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( &ot[511], sprt );
    addPrim( &ot[511], &scrollScreenModes[buf] );
}

/*
================
Map_StartCentreAnim

Start handler: takes the first free record for handler n, with its own animation record (resource
402, entry 1) at the screen's centre
================
*/
void Map_StartCentreAnim( s32 n )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 0;
            rec->anim->resId = 402;
            rec->anim->entry = 1;
            rec->anim->pos.vx = 0;
            rec->anim->pos.vy = 0;
            rec->anim->pos.vz = 0;
            return;
        }
    }
}

/*
================
Map_StepCentreAnim

Ends the record once the effect is turned off (id < 0)
================
*/
void Map_StepCentreAnim( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartCentreSlide

Start handler: takes the first free record for handler n, with its own animation record (resource
402, entry 2) and a timer of 3200 (workB); at 200, 200 unless scriptBlock.unk_54 is set, else at
the screen's centre
================
*/
void Map_StartCentreSlide( s32 n )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workB = 3200;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 402;
            rec->anim->entry = 2;
            if ( mainIface->script->unk_54 == 0 ) {
                rec->anim->pos.vx = 200;
                rec->anim->pos.vy = 200;
            } else {
                rec->anim->pos.vx = 0;
                rec->anim->pos.vy = 0;
            }
            rec->anim->pos.vz = 0;
            return;
        }
    }
}

/*
================
Map_StepCentreSlide

Step handler of Map_StartCentreSlide's record: turns it off once id < 0; unless scriptBlock.unk_54
is set, while its animation is right of the centre, moves it to the timer / 16 on both axes and
counts the timer down by 4
================
*/
void Map_StepCentreSlide( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
    }
    if ( mainIface->script->unk_54 == 0 && rec->anim->pos.vx > 0 ) {
        rec->anim->pos.vx = rec->workB / 16;
        rec->anim->pos.vy = rec->workB / 16;
        rec->workB -= 4;
    }
}

/*
================
Map_StartTwinGrids

Start handler: a record that runs handler 4 switches to handler n; else takes the first free
record for handler n and sets up both buffers' two 8 x 8 grids of semi-transparent textured quads
(their points gridPoints1 and gridPoints2: 128 apart, rising and sinking by 16 a step) and their
texture windows
================
*/
void Map_StartTwinGrids( s32 n )
{
    RECT            tw[3] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    SVECTOR         *v;
    s32             count;
    s32             i;
    s32             buf;
    s32             col;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( mapRecs[i].id == 4 ) {
            mapRecs[i].id = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setPolyFT4, setSemiTrans and setShadeTex store the length
            // alone (sb) and the code three times; retail writes the whole tag word, length 9 and
            // no link, and code 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, the record loop's i counts the grid's rows as well: retail
                // keeps both in one register (t0), and a row variable of its own moves it
                for ( i = 0; i < 8; i++ ) {
                    for ( col = 0; col < 8; col++ ) {
                        poly = &gridQuads1[buf][i * 8 + col];
                        poly->tag = 9 << 24;
                        setcode( poly, 0x2F );
                        poly->tpage = getTPage( 0, 1, 832, 0 );
                        poly->clut = getClut( 0, 488 );
                        v = &gridPoints1[i * 8 + col];
                        v->vx = i * 128;
                        v->vy = -16 * col;
                        v->vz = 0x400 - col * 128;
                        poly = &gridQuads2[buf][i * 8 + col];
                        poly->tag = 9 << 24;
                        setcode( poly, 0x2F );
                        poly->tpage = getTPage( 0, 1, 832, 0 );
                        poly->clut = getClut( 0, 488 );
                        v = &gridPoints2[i * 8 + col];
                        v->vy = col * 16;
                        v->vx = i * 128;
                        v->vz = 0x400 - col * 128;
                    }
                }
                setStgTexWindow( &gridWindows1[buf][0], &tw[2] );
                setStgTexWindow( &gridWindows1[buf][1], &tw[1] );
                setStgTexWindow( &gridWindows2[buf][0], &tw[2] );
                setStgTexWindow( &gridWindows2[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg125/nonmatchings/map_125_malduke", Map_StepTwinGrids);

#ifdef NON_MATCHING
/*
================
Map_StepTwinGrids

Step handler of Map_StartTwinGrids' record: unless a battle is on (a record turned off is freed),
projects both grids (each quad 128 wide and deep, the first one stepping down by 16, the second
up) into entry 1 of the first ordering table, inside their texture windows; the texture scrolls by
scriptBlock.unk_50 a frame (the frame count gridTicks)
Parked: byte-exact since lane 142, but only with locals that nothing uses, which the user has to
decide on: the layer's place x, y (lines copied from the template: cdstg000's Map_StepFlightSky
uses them) and 16 bytes of the frame. No EU answer: its program is this one
================
*/
void Map_StepTwinGrids( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    SVECTOR     v;
    // R36, for the user to decide: declared, unused: the frame has 16 unread bytes after v (a
    // VECTOR's size; SVECTOR v[3] gives the same bytes), as in all six steps of this template
    VECTOR      w;
    fldLayer_t  *layer;
    u_long      *ot;
    POLY_FT4    *poly;
    SVECTOR     *p;
    s32         speed;
    s32         row;
    s32         col;
    s32         x;
    s32         y;

    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    speed = mainIface->script->unk_50;
    // R36, for the user to decide: x and y are not used here; the same lines as in cdstg000's
    // Map_StepFlightSky, which scrolls its texture by them. The compiler drops them, but only after
    // they have kept mainIface and layer live (retail's a2)
    layer = mainIface->layers[0];
    x = layer->scrollX;
    if ( x < 0 ) {
        x = layer->cols * 16 + x % ( layer->cols * 16 );
    }
    y = layer->scrollY;
    if ( y < 0 ) {
        y = layer->rows * 16 + y % ( layer->rows * 16 );
    }
    ot = arg->ot[0];
    addPrim( &ot[1], &gridWindows1[buf][1] );
    for ( row = 0; row < 8; row++ ) {
        for ( col = 0; col < 8; col++ ) {
            p = &gridPoints1[row * 8 + col];
            poly = &gridQuads1[buf][row * 8 + col];
            setVector( &v, p->vx - 512, p->vy, p->vz );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            setVector( &v, p->vx - 384, p->vy, p->vz );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            setVector( &v, p->vx - 512, p->vy - 16, p->vz - 128 );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            setVector( &v, p->vx - 384, p->vy - 16, p->vz - 128 );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            poly->u0 = poly->u2 = row % 2 * 64;
            poly->u1 = poly->u3 = row % 2 * 64 + 64;
            poly->v0 = poly->v1 = ( -gridTicks * speed & 0x7F ) + col % 2 * 64;
            poly->v2 = poly->v3 = ( -gridTicks * speed & 0x7F ) + col % 2 * 64 + 64;
            addPrim( &ot[1], poly );
        }
    }
    addPrim( &ot[1], &gridWindows1[buf][0] );
    addPrim( &ot[1], &gridWindows2[buf][1] );
    for ( row = 0; row < 8; row++ ) {
        for ( col = 0; col < 8; col++ ) {
            p = &gridPoints2[row * 8 + col];
            poly = &gridQuads2[buf][row * 8 + col];
            setVector( &v, p->vx - 512, p->vy, p->vz );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            setVector( &v, p->vx - 384, p->vy, p->vz );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            setVector( &v, p->vx - 512, p->vy + 16, p->vz - 128 );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            setVector( &v, p->vx - 384, p->vy + 16, p->vz - 128 );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            poly->u0 = poly->u2 = row % 2 * 64;
            poly->u1 = poly->u3 = row % 2 * 64 + 64;
            poly->v0 = poly->v1 = ( -gridTicks * speed & 0x7F ) + col % 2 * 64;
            poly->v2 = poly->v3 = ( -gridTicks * speed & 0x7F ) + col % 2 * 64 + 64;
            addPrim( &ot[1], poly );
        }
    }
    addPrim( &ot[1], &gridWindows2[buf][0] );
    gridTicks++;
}
#endif

/*
================
Map_StartSparkBurst

Puts id into the first free record of the map's 32 (id 0), without an animation and with workB
cleared
================
*/
void Map_StartSparkBurst( s32 id )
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
Map_StepSparkBurst

Step handler: a record turned off (id < 0) is freed; else every other frame gives the first free
record handler 6 at a random point 200 from the centre (in 16ths), moving in to it in 32 frames
(64 while scriptBlock.unk_58 is set), with its own animation record (resource 403, entry 20). The
spark gets its place in workA / y, the step inwards in workC / workD and its frames in workB
================
*/
void Map_StepSparkBurst( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;
    s32             angle;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( rec->workB & 1 ) ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 6;
                angle = mainIface->rand() & 0xFFF;
                spark->workA = mainIface->rsin( angle ) * 200 / 4096 * 16;
                spark->y = mainIface->rcos( angle ) * 200 / 4096 * 16;
                if ( mainIface->script->unk_58 == 0 ) {
                    spark->workC = spark->workA / 32;
                    spark->workD = spark->y / 32;
                    spark->workB = 32;
                } else {
                    spark->workC = spark->workA / 64;
                    spark->workD = spark->y / 64;
                    spark->workB = 64;
                }
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1002;
                spark->anim->depth = 3;
                spark->anim->resId = 403;
                spark->anim->entry = 20;
                spark->anim->pos.vx = spark->workA / 16;
                spark->anim->pos.vy = spark->y / 16;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->workB++;
}

/*
================
Map_StepBurstSpark

Step handler: moves the record's point (workA, y, in 16ths) by -workC / -workD and places
its animation there, for workB frames; then the record ends
================
*/
void Map_StepBurstSpark( progRec_t *rec )
{
    rec->workA -= rec->workC;
    rec->y -= rec->workD;
    rec->anim->pos.vx = rec->workA / 16;
    rec->anim->pos.vy = rec->y / 16;
    if ( --rec->workB <= 0 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { Map_StartScrollScreen, Map_StepScrollScreen },
    { Map_StartCentreAnim, Map_StepCentreAnim },
    { Map_StartCentreSlide, Map_StepCentreSlide },
    { Map_StartTwinGrids, Map_StepTwinGrids },
    { Map_StartSparkBurst, Map_StepSparkBurst },
    { NULL, Map_StepBurstSpark },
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
