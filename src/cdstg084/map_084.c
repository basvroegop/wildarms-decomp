// map_084.c -- the program of map 84 (nameless: near Adlehyde); BIN\CDSTG.BIN entry 84. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0x5E84 of the program, formerly 5E84.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg084/map_084.h"

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F040);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F088);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F08C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F20C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F210);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F4D0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_8014F4D4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A2C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A30);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A34);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A38);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A5C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A60);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A64);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A78);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/map_084", D_80150A7C);

/*
================
Map_StartTwinGrids

Start handler: a record that runs handler 1 switches to handler n; else takes the first free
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
        if ( mapRecs[i].id == 1 ) {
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
                        poly->tpage = getTPage( 0, 2, 384, 0 );
                        poly->clut = getClut( 0, 481 );
                        v = &gridPoints1[i * 8 + col];
                        v->vx = i * 128;
                        v->vy = -16 * col;
                        v->vz = 0x400 - col * 128;
                        poly = &gridQuads2[buf][i * 8 + col];
                        poly->tag = 9 << 24;
                        setcode( poly, 0x2F );
                        poly->tpage = getTPage( 0, 2, 384, 0 );
                        poly->clut = getClut( 0, 481 );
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

INCLUDE_ASM("asm/cdstg084/nonmatchings/map_084", Map_StepTwinGrids);

#ifdef NON_MATCHING
/*
================
Map_StepTwinGrids

Step handler of Map_StartTwinGrids' record: unless a battle is on (a record turned off is freed),
projects both grids (each quad 128 wide and deep, the first one stepping down by 16, the second
up) into entry 1 of the first ordering table, inside their texture windows; the texture scrolls by
4 a frame (the frame count gridTicks), as cdstg073's Map_StepTwinGrids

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
            poly->v0 = poly->v1 = ( -gridTicks * 4 & 0x7F ) + col % 2 * 64;
            poly->v2 = poly->v3 = ( -gridTicks * 4 & 0x7F ) + col % 2 * 64 + 64;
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
            poly->v0 = poly->v1 = ( -gridTicks * 4 & 0x7F ) + col % 2 * 64;
            poly->v2 = poly->v3 = ( -gridTicks * 4 & 0x7F ) + col % 2 * 64 + 64;
            addPrim( &ot[1], poly );
        }
    }
    addPrim( &ot[1], &gridWindows2[buf][0] );
    gridTicks++;
}
#endif

/*
================
Map_StartColourBackdrop

Start handler: takes the first free record for handler n, with workA and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode
================
*/
void Map_StartColourBackdrop( s32 n )
{
    progRec_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            colourPhase1 = 0;
            colourPhase2 = 0;
            colourPhase3 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &colourBackdrops[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &colourBackdropModes[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepColourBackdrop

Step handler of Map_StartColourBackdrop's record: unless a battle is on, adds the buffer's screen
quad and its draw mode to ordering table 0 (entry 511): its corners' red and blue swing with the
three colour phases, scaled by the record's fade-in workA (up by 8 a frame to 0x400)
================
*/
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    POLY_G4     *poly;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         fade;
    s32         blue;
    s32         red0;
    s32         red1;

    ot = arg->ot[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    poly = &colourBackdrops[buf];
    fade = rec->workA;
    blue = mainIface->rsin( fade ) * 100 / 4096 * mainIface->rsin( colourPhase1 ) / 4096 + 32;
    red0 = mainIface->rsin( fade ) * 70 / 4096 * mainIface->rsin( colourPhase2 ) / 4096 + 64;
    red1 = mainIface->rsin( fade ) * 45 / 4096 * mainIface->rsin( colourPhase3 ) / 4096 + 8;
    setRGB0( poly, red0, 0, blue );
    setRGB1( poly, red1, 0, blue );
    setRGB2( poly, red1, 0, blue );
    setRGB3( poly, red0, 0, blue );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    colourPhase1 = ( colourPhase1 + 16 ) & 0x7FF;
    colourPhase2 = ( colourPhase2 + 24 ) & 0x7FF;
    colourPhase3 = ( colourPhase3 + 24 ) & 0x7FF;
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &colourBackdropModes[buf] );
    if ( rec->workA != 0x400 ) {
        rec->workA += 8;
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
Map_StartActorCircles

Four actors go round in small circles. Start handler: takes the first free record for handler n,
with workB cleared and workE / workH at 0x555 / 0xAAA
================
*/
void Map_StartActorCircles( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            rec->workE = 0x555;
            rec->workH = 0xAAA;
            return;
        }
    }
}

/*
================
Map_StepActorCircles

Step handler of Map_StartActorCircles's record: unless a battle or a screen is on, moves the
actors of the kinds in scriptBlock.unk_50..unk_5C on circles of radius 24 around their places, by
the record's three angles (workB, workE, workH; the last two actors share one)
================
*/
void Map_StepActorCircles( progRec_t *rec )
{
    s32 i;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    i = Map_FindActor( mainIface->script->unk_50 );
    mainIface->actors[i].body.x = mainIface->rsin( rec->workB ) * 24 / 4096 + 400;
    mainIface->actors[i].body.z = mainIface->rcos( rec->workB ) * 24 / 4096 + 144;
    i = Map_FindActor( mainIface->script->unk_54 );
    mainIface->actors[i].body.x = mainIface->rsin( rec->workE ) * 24 / 4096 + 560;
    mainIface->actors[i].body.z = mainIface->rcos( rec->workE ) * 24 / 4096 + 144;
    i = Map_FindActor( mainIface->script->unk_58 );
    mainIface->actors[i].body.x = mainIface->rsin( rec->workH ) * 24 / 4096 + 480;
    mainIface->actors[i].body.z = mainIface->rcos( rec->workH ) * 24 / 4096 + 144;
    i = Map_FindActor( mainIface->script->unk_5C );
    mainIface->actors[i].body.x = mainIface->rsin( rec->workH ) * 24 / 4096 + 481;
    mainIface->actors[i].body.z = mainIface->rcos( rec->workH ) * 24 / 4096 + 132;
    rec->workB = ( rec->workB + 24 ) & 0xFFF;
    rec->workE = ( rec->workE + 32 ) & 0xFFF;
    rec->workH = ( rec->workH - 24 ) & 0xFFF;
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
in a random direction; the actor of kind variable 0 + its slot is shown at full scale. workB
counts the frames. The actor's record gets its place in workA / y, its step in workC / workD, the
slot in workB and its frame count in workE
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
                mainIface->actors[i].scaleX = 0x1000;
                mainIface->actors[i].scaleY = 0x1000;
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

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[5] = {
    { Map_StartTwinGrids, Map_StepTwinGrids },
    { Map_StartColourBackdrop, Map_StepColourBackdrop },
    { Map_StartActorCircles, Map_StepActorCircles },
    { Map_StartActorSparks, Map_StepActorSparks },
    { NULL, Map_StepActorSpark },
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
