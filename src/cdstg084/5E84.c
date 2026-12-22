// 5E84.c -- the program of map 84 (nameless: near Adlehyde); BIN\CDSTG.BIN entry 84; placeholder
// unit name (R7). Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg084/5E84.h"

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F040);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F088);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F08C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F20C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F210);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F4D0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F4D4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A2C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A30);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A34);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A38);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A5C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A60);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A64);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A78);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A7C);

/*
================
Map_StartTwinGrids

Start handler: a record that runs handler 1 switches to handler n; else takes the first free
record for handler n and sets up both buffers' two 8 x 8 grids of semi-transparent textured quads
(their points D_801586B8 and D_80159CE8: 128 apart, rising and sinking by 16 a step) and their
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
                        poly = &D_80157278[buf][i * 8 + col];
                        poly->tag = 9 << 24;
                        setcode( poly, 0x2F );
                        poly->tpage = getTPage( 0, 2, 384, 0 );
                        poly->clut = getClut( 0, 481 );
                        v = &D_801586B8[i * 8 + col];
                        v->vx = i * 128;
                        v->vy = -16 * col;
                        v->vz = 0x400 - col * 128;
                        poly = &D_801588E8[buf][i * 8 + col];
                        poly->tag = 9 << 24;
                        setcode( poly, 0x2F );
                        poly->tpage = getTPage( 0, 2, 384, 0 );
                        poly->clut = getClut( 0, 481 );
                        v = &D_80159CE8[i * 8 + col];
                        v->vy = col * 16;
                        v->vx = i * 128;
                        v->vz = 0x400 - col * 128;
                    }
                }
                setStgTexWindow( &D_801588B8[buf][0], &tw[2] );
                setStgTexWindow( &D_801588B8[buf][1], &tw[1] );
                setStgTexWindow( &D_80159EE8[buf][0], &tw[2] );
                setStgTexWindow( &D_80159EE8[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", Map_StepTwinGrids);

#ifdef NON_MATCHING
/*
================
Map_StepTwinGrids

Step handler of Map_StartTwinGrids' record: unless a battle is on (a record turned off is freed),
projects both grids (each quad 128 wide and deep, the first one stepping down by 16, the second
up) into entry 1 of the first ordering table, inside their texture windows; the texture scrolls by
4 a frame (the frame count D_801567A0), as cdstg073's Map_StepTwinGrids

Parked: retail has a 0x18-byte frame of which only the SVECTOR at sp+0 is used: 16 unused bytes
at sp+8 (a VECTOR's size), as in cdstg073's Map_StepTwinGrids and cdstg001's Map_StepTileGrid; no
sibling has a real local in that slot (decision B2, deferred). The draft also differs in
registers (buf in t4, not t5; mainIface in v0, not a2), not pursued while the frame is open
================
*/
void Map_StepTwinGrids( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    SVECTOR     v;
    u_long      *ot;
    POLY_FT4    *poly;
    SVECTOR     *p;
    s32         row;
    s32         col;
    s32         u;

    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    ot = arg->ot[0];
    addPrim( &ot[1], &D_801588B8[buf][1] );
    for ( row = 0; row < 8; row++ ) {
        u = row % 2 * 64;
        for ( col = 0; col < 8; col++ ) {
            p = &D_801586B8[row * 8 + col];
            poly = &D_80157278[buf][row * 8 + col];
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
            poly->u0 = poly->u2 = u;
            poly->u1 = poly->u3 = u + 64;
            poly->v0 = poly->v1 = ( -D_801567A0 * 4 & 0x7F ) + col % 2 * 64;
            poly->v2 = poly->v3 = ( -D_801567A0 * 4 & 0x7F ) + col % 2 * 64 + 64;
            addPrim( &ot[1], poly );
        }
    }
    addPrim( &ot[1], &D_801588B8[buf][0] );
    addPrim( &ot[1], &D_80159EE8[buf][1] );
    for ( row = 0; row < 8; row++ ) {
        u = row % 2 * 64;
        for ( col = 0; col < 8; col++ ) {
            p = &D_80159CE8[row * 8 + col];
            poly = &D_801588E8[buf][row * 8 + col];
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
            poly->u0 = poly->u2 = u;
            poly->u1 = poly->u3 = u + 64;
            poly->v0 = poly->v1 = ( -D_801567A0 * 4 & 0x7F ) + col % 2 * 64;
            poly->v2 = poly->v3 = ( -D_801567A0 * 4 & 0x7F ) + col % 2 * 64 + 64;
            addPrim( &ot[1], poly );
        }
    }
    addPrim( &ot[1], &D_80159EE8[buf][0] );
    D_801567A0++;
}
#endif

/*
================
Map_StartColourBackdrop

Start handler: takes the first free record for handler n, with unk_8 and the three colour phases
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
            rec->unk_8 = 0;
            D_80157264 = 0;
            D_80157268 = 0;
            D_8015726C = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_80156818[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &D_80156800[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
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
three colour phases, scaled by the record's fade-in unk_8 (up by 8 a frame to 0x400)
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
    poly = &D_80156818[buf];
    fade = rec->unk_8;
    blue = mainIface->rsin( fade ) * 100 / 4096 * mainIface->rsin( D_80157264 ) / 4096 + 32;
    red0 = mainIface->rsin( fade ) * 70 / 4096 * mainIface->rsin( D_80157268 ) / 4096 + 64;
    red1 = mainIface->rsin( fade ) * 45 / 4096 * mainIface->rsin( D_8015726C ) / 4096 + 8;
    setRGB0( poly, red0, 0, blue );
    setRGB1( poly, red1, 0, blue );
    setRGB2( poly, red1, 0, blue );
    setRGB3( poly, red0, 0, blue );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    D_80157264 = ( D_80157264 + 16 ) & 0x7FF;
    D_80157268 = ( D_80157268 + 24 ) & 0x7FF;
    D_8015726C = ( D_8015726C + 24 ) & 0x7FF;
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &D_80156800[buf] );
    if ( rec->unk_8 != 0x400 ) {
        rec->unk_8 += 8;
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
with unk_10 cleared and unk_18 / unk_1E at 0x555 / 0xAAA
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
            rec->unk_10 = 0;
            rec->unk_18 = 0x555;
            rec->unk_1E = 0xAAA;
            return;
        }
    }
}

/*
================
Map_StepActorCircles

Step handler of Map_StartActorCircles's record: unless a battle or a screen is on, moves the
actors of the kinds in scriptBlock.unk_50..unk_5C on circles of radius 24 around their places, by
the record's three angles (unk_10, unk_18, unk_1E; the last two actors share one)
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
    mainIface->actors[i].body.x = mainIface->rsin( rec->unk_10 ) * 24 / 4096 + 400;
    mainIface->actors[i].body.z = mainIface->rcos( rec->unk_10 ) * 24 / 4096 + 144;
    i = Map_FindActor( mainIface->script->unk_54 );
    mainIface->actors[i].body.x = mainIface->rsin( rec->unk_18 ) * 24 / 4096 + 560;
    mainIface->actors[i].body.z = mainIface->rcos( rec->unk_18 ) * 24 / 4096 + 144;
    i = Map_FindActor( mainIface->script->unk_58 );
    mainIface->actors[i].body.x = mainIface->rsin( rec->unk_1E ) * 24 / 4096 + 480;
    mainIface->actors[i].body.z = mainIface->rcos( rec->unk_1E ) * 24 / 4096 + 144;
    i = Map_FindActor( mainIface->script->unk_5C );
    mainIface->actors[i].body.x = mainIface->rsin( rec->unk_1E ) * 24 / 4096 + 481;
    mainIface->actors[i].body.z = mainIface->rcos( rec->unk_1E ) * 24 / 4096 + 132;
    rec->unk_10 = ( rec->unk_10 + 24 ) & 0xFFF;
    rec->unk_18 = ( rec->unk_18 + 32 ) & 0xFFF;
    rec->unk_1E = ( rec->unk_1E - 24 ) & 0xFFF;
}

/*
================
Map_TakeActorSlot

Takes the first free one of the 32 actor slots D_80158678: its index, or -1 when all are taken
================
*/
s32 Map_TakeActorSlot( void )
{
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        if ( D_80158678[i] == 0 ) {
            D_80158678[i] = 1;
            return i;
        }
    }
    return -1;
}

/*
================
Map_StartActorSparks

Start handler: frees all 32 actor slots, then takes the first free record for handler n with
unk_10 cleared
================
*/
void Map_StartActorSparks( s32 n )
{
    progRec_t   *rec;
    s32             slot;
    s32             i;

    for ( slot = 31; slot >= 0; slot-- ) {
        D_80158678[slot] = 0;
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
Map_StepActorSparks

Step handler of Map_StartActorSparks' record: every script variable 2 frames, a record of handler
5 for a free actor slot, at script variables 3 / 4 (in tiles) and with a step of length variable 5
in a random direction; the actor of kind variable 0 + its slot is shown at full scale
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
    if ( rec->unk_10 % mainIface->script->vars[2].n == 0 ) {
        spawn = mapRecs;
        for ( i = 0; i < 32; i++, spawn++ ) {
            if ( spawn->id == 0 ) {
                slot = spawn->unk_10 = Map_TakeActorSlot();
                if ( slot == -1 ) {
                    break;
                }
                spawn->id = 5;
                spawn->unk_8 = mainIface->script->vars[3].n * 16;
                spawn->unk_C = mainIface->script->vars[4].n * 16;
                spawn->unk_18 = 0;
                angle = mainIface->rand() & 0xFFF;
                spawn->unk_14 = mainIface->script->vars[5].n * mainIface->rsin( angle ) / 4096;
                spawn->unk_16 = mainIface->script->vars[5].n * mainIface->rcos( angle ) / 4096;
                spawn->anim = NULL;
                i = Map_FindActor( spawn->unk_10 + mainIface->script->vars[0].n );
                mainIface->actors[i].body.flags |= BODYF_SCALED;
                mainIface->actors[i].scaleX = 0x1000;
                mainIface->actors[i].scaleY = 0x1000;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
Map_StepActorSpark

Step handler of Map_StepActorSparks' records: moves the actor of kind script variable 0 + the slot
by the record's step, grows it by variable 1 a frame, and frees the slot and the record after
variable 6 frames
================
*/
void Map_StepActorSpark( progRec_t *rec )
{
    s32 i;

    i = Map_FindActor( rec->unk_10 + mainIface->script->vars[0].n );
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
    mainIface->actors[i].body.x = rec->unk_8 / 16;
    mainIface->actors[i].body.z = rec->unk_C / 16;
    mainIface->actors[i].scaleX += mainIface->script->vars[1].n;
    mainIface->actors[i].scaleY += mainIface->script->vars[1].n;
    if ( ++rec->unk_18 >= mainIface->script->vars[6].n ) {
        D_80158678[rec->unk_10] = 0;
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
