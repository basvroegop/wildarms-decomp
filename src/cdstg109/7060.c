// 7060.c -- BIN\CDSTG.BIN entry 109, the program of map 109; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg109/7060.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F040);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F088);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F08C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F128);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F12C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F130);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F154);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F158);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F284);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F288);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F480);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F484);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F4BC);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151AC8);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151ACC);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151AD0);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151AD4);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B10);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B14);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B18);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B2C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B30);


/*
================
Map_StartTiledBackdrop

Init handler: takes the first free record for handler n and sets up both buffers' four sprites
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
                    sprt = &D_80159378[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 482 );
                    setUV0( sprt, 0, k / 2 * 128 );
                    setWH( sprt, 160, 128 );
                }
                setStgDrawMode( &D_80159360[buf], 0, 1, getTPage( 0, 1, 448, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepTiledBackdrop

Update handler: unless main's flag 0x40000000 is set, places the four sprites at the view's
origin and adds them and their draw mode to the ordering table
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
        sprt = &D_80159378[buf][k];
        setXY0( sprt, k % 2 * 160 + x, k / 2 * 128 + y );
        addPrim( ot, sprt );
    }
    addPrim( ot, &D_80159360[buf] );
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
Map_StartActorSlide

Init handler: takes the first free record for handler n, from the place of the first actor of
kind 8 (in 16ths), for 16 frames
================
*/
void Map_StartActorSlide( s32 n )
{
    progRec_t   *rec;
    s32             i;
    s32             actor;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = Map_FindActor( 8 );
            rec->unk_8 = mainIface->actors[actor].body.x * 16;
            rec->unk_C = mainIface->actors[actor].body.z * 16;
            rec->unk_10 = 16;
            return;
        }
    }
}

/*
================
Map_StepActorSlide

Update handler: moves the first actor of kind 8 to the record's place, and the place by
(4, 1.5) a frame, until the record's frames are up
================
*/
void Map_StepActorSlide( progRec_t *rec )
{
    s32 actor;

    actor = Map_FindActor( 8 );
    mainIface->actors[actor].body.x = rec->unk_8 / 16;
    mainIface->actors[actor].body.z = rec->unk_C / 16;
    rec->unk_8 += 64;
    rec->unk_C += 24;
    if ( --rec->unk_10 == 0 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartBand

Init handler: takes the first free record for handler n and sets up both buffers' sprite (a
320 x 96 band), its draw mode and two texture windows: the band's 64 x 128 tile, and the whole
page again after it
================
*/
void Map_StartBand( s32 n )
{
    RECT            tw[2] = { { 0, 128, 64, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            D_8015860C = 0;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80157AE0[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 32, 489 );
                setUV0( sprt, 0, 128 );
                setWH( sprt, 320, 96 );
                setStgDrawMode( &D_80159418[buf], 0, 1, getTPage( 0, 1, 896, 0 ) );
                setStgTexWindow( &D_80157B20[buf][0], &tw[0] );
                setStgTexWindow( &D_80157B20[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
Map_StepBand

Update handler: a record turned off (unk_4 < 0) is freed; else adds the band 144 lines below the
view's origin to ordering table entry 1, inside its texture window and draw mode, and moves the
counter D_8015860C on by 32 (mod 4096)
================
*/
void Map_StepBand( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;

    x = mainIface->settings->screenX;
    ot = arg->ot[0];
    y = mainIface->settings->screenY;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    addPrim( &ot[1], &D_80157B20[buf][1] );
    sprt = &D_80157AE0[buf];
    setXY0( sprt, x, y + 144 );
    addPrim( &ot[1], sprt );
    addPrim( &ot[1], &D_80159418[buf] );
    addPrim( &ot[1], &D_80157B20[buf][0] );
    D_8015860C = ( D_8015860C + 32 ) & 0xFFF;
}

/*
================
Map_StartTintFlicker

Init handler: takes the first free record for handler n, at brightness 128 (unk_14) going down
(unk_16 -1, unk_18 1) without an animation, and starts main's colour fade: the first component
to 240 for handler 4, else 160, the other two to grey 128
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
            rec->unk_14 = 128;
            rec->unk_16 = -1;
            rec->unk_18 = 1;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = n == 4 ? 240 : 160;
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

Update handler of Map_StartTintFlicker's record: a record turned off (unk_4 < 0) is freed; else
moves the brightness unk_14 by unk_18 and, once it leaves 88..128 (104..128 for other handlers
than 4), turns back at a random speed of unk_16 or twice it; the colour fade of main (mapTint)
gets it as all its components. The same as cdstg027's Map_StepTintFlicker, with handler 4 for 9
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
    rec->unk_14 += rec->unk_18;
    if ( rec->id == 4 ) {
        if ( rec->unk_14 < 88 || rec->unk_14 > 128 ) {
            rec->unk_16 = -rec->unk_16;
            rec->unk_18 = rec->unk_16 << ( mainIface->rand() & 1 );
        }
        if ( rec->unk_14 > 128 ) {
            rec->unk_14 = 128;
        }
        if ( rec->unk_14 < 88 ) {
            rec->unk_14 = 88;
        }
    } else {
        if ( rec->unk_14 < 104 || rec->unk_14 > 128 ) {
            rec->unk_16 = -rec->unk_16;
            rec->unk_18 = rec->unk_16 << ( mainIface->rand() & 1 );
        }
        if ( rec->unk_14 > 128 ) {
            rec->unk_14 = 128;
        }
        if ( rec->unk_14 < 104 ) {
            rec->unk_14 = 104;
        }
    }
    mainIface->tint->frames = 0x7FFF;
    fade = mainIface->tint;
    fade->g = fade->gTo = fade->b = fade->bTo = rec->unk_14;
    mainIface->layers[0]->flags |= 3;
}

/*
================
Map_ResetFlake

Starts flake i again: at a random x (-160..152, in steps of 8), 120 above the middle and 512
deep, with a random shape (0..3) and fall speed (1..2)
================
*/
void Map_ResetFlake( s32 i )
{
    D_80158798[i].vx = mainIface->rand() % 40 * 8 - 160;
    D_80158798[i].vy = -120;
    D_80158798[i].vz = 512;
    D_80158918[i] = mainIface->rand() % 4;
    D_801592C8[i] = mainIface->rand() % 2 + 1;
}

/*
================
Map_StartFlakes

Init handler: takes the first free record for handler n, clears the three turns and sets up the
48 flakes: started by Map_ResetFlake, each 6 frames after the one before, at scale 1, unturned,
with a grey semi-transparent triangle per buffer
================
*/
void Map_StartFlakes( s32 n )
{
    progRec_t   *rec;
    POLY_F3         *poly;
    s32             i;
    s32             buf;
    s32             k;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            D_80159328.vx = D_80159328.vy = D_80159328.vz = 0;
            D_80158610.vx = D_80158610.vy = D_80158610.vz = 0;
            D_801592A0.vx = D_801592A0.vy = D_801592A0.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF3 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x22 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 48; k++ ) {
                    Map_ResetFlake( k );
                    D_80157B50[k] = k * 6;
                    D_80158618[k].vx = 0x1000;
                    D_80158618[k].vy = 0x1000;
                    D_80158618[k].vz = 0x1000;
                    D_80158998[k].vx = D_80158998[k].vy = D_80158998[k].vz = 0;
                    poly = &D_80158B20[buf][k];
                    poly->tag = 4 << 24;
                    setcode( poly, 0x22 );
                    setRGB0( poly, 0xC0, 0xC0, 0xC0 );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepFlakes

Update handler: the 48 flakes. Each one whose timer has run out (-99: never) is placed in the
view: its point turned by D_80159328, then its own turn D_80158998 and scale D_80158618 about
it; its triangle (shape D_80158918) goes into entry 1 of the fourth ordering table. It falls by
its speed down to 152, and starts again from the top below that; its turn moves on by a random
0..56 about x and y
================
*/
void Map_StepFlakes( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_F3 *poly;
    s32     shape;
    s32     i;

    ot = &arg->ot[3][1];
    mainIface->RotMatrix( &D_80159328, &D_80159340 );
    for ( i = 0; i < 48; i++ ) {
        if ( D_80157B50[i] == -99 ) {
            continue;
        }
        if ( --D_80157B50[i] > 0 ) {
            continue;
        }
        D_80157B50[i] = 1;
        gte_SetRotMatrix( &D_80159340 );
        gte_SetTransMatrix( &D_80159340 );
        gte_ApplyRotMatrix( &D_80158798[i], &D_80159330 );
        mainIface->TransMatrix( &D_80158978, &D_80159330 );
        mainIface->RotMatrix( &D_80158610, &D_80158978 );
        gte_ldclmv( &D_80158978 );
        gte_rtir();
        gte_stclmv( &D_80158978 );
        gte_ldclmv( (char *)&D_80158978 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158978 + 2 );
        gte_ldclmv( (char *)&D_80158978 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158978 + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and D_801592A0 are
        // SVECTORs
        mainIface->ScaleMatrix( &D_80158978, &D_80158618[i] );
        mainIface->RotMatrix( &D_80158998[i], &D_801592A8 );
        mainIface->TransMatrix( &D_801592A8, &D_801592A0 );
        gte_SetRotMatrix( &D_801592A8 );
        gte_SetTransMatrix( &D_801592A8 );
        gte_ldclmv( &D_80158978 );
        gte_rtir();
        gte_stclmv( &D_80158978 );
        gte_ldclmv( (char *)&D_80158978 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158978 + 2 );
        gte_ldclmv( (char *)&D_80158978 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158978 + 4 );
        gte_SetRotMatrix( &D_80158978 );
        gte_SetTransMatrix( &D_80158978 );
        poly = &D_80158B20[buf][i];
        shape = D_80158918[i];
        gte_ldv0( &D_80157A1C[shape][0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &D_80157A1C[shape][1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &D_80157A1C[shape][2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        addPrim( ot, poly );
        if ( D_80158798[i].vy < 152 ) {
            D_80158798[i].vy += D_801592C8[i];
        } else {
            Map_ResetFlake( i );
        }
        D_80158998[i].vx += mainIface->rand() % 8 * 8;
        D_80158998[i].vy += mainIface->rand() % 8 * 8;
    }
}

/*
================
Map_StartColourBackdrop

Init handler: takes the first free record for handler n, with unk_8 and the three colour phases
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
            D_801585FC = 0;
            D_80158600 = 0;
            D_80158604 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_80157BB0[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &D_80157B08[buf], 0, 1, getTPage( 0, 1, 448, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepColourBackdrop

Update handler: unless main's flag 0x40000000 is set (a record turned off is freed), draws the
screen quad, additive, into entry 1 of the third ordering table: its corners mix three colour
waves (amplitudes 100, 70 and 45, phases D_801585FC, D_80158600, D_80158604), all faded in by
the sine of the record's unk_8, which grows by 8 a frame up to 0x400
================
*/
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     fade;
    s32     a;
    s32     b;
    s32     c;

    ot = arg->ot[2];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    poly = &D_80157BB0[buf];
    fade = rec->unk_8;
    a = mainIface->rsin( fade ) * 100 / 4096 * mainIface->rsin( D_801585FC ) / 4096;
    b = mainIface->rsin( fade ) * 70 / 4096 * mainIface->rsin( D_80158600 ) / 4096;
    c = mainIface->rsin( fade ) * 45 / 4096 * mainIface->rsin( D_80158604 ) / 4096;
    setRGB0( poly, a, b, 0 );
    setRGB1( poly, a, c, b );
    setRGB2( poly, a, c, 0 );
    setRGB3( poly, a, b, c );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    D_801585FC = ( D_801585FC + 16 ) & 0x7FF;
    D_80158600 = ( D_80158600 + 24 ) & 0x7FF;
    D_80158604 = ( D_80158604 + 24 ) & 0x7FF;
    addPrim( &ot[1], poly );
    addPrim( &ot[1], &D_80157B08[buf] );
    if ( rec->unk_8 != 0x400 ) {
        rec->unk_8 += 8;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { Map_StartTiledBackdrop, Map_StepTiledBackdrop },
    { Map_StartActorSlide, Map_StepActorSlide },
    { Map_StartBand, Map_StepBand },
    { Map_StartTintFlicker, Map_StepTintFlicker },
    { Map_StartFlakes, Map_StepFlakes },
    { Map_StartColourBackdrop, Map_StepColourBackdrop },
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
