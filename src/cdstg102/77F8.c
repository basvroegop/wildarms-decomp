// 77F8.c -- the program of map 102 (nameless: the epilogue, part 4); BIN\CDSTG.BIN entry 102;
// placeholder unit name (R7). Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg102/77F8.h"

/*
================
Map_StartDiagonalFallers

Start handler: takes the first 30 free records for handler n, each drifting left and down by a
random multiple (1..4) of 4 sin 0x600 (in 16ths), with its own animation record (resource 400,
entry 1 or 2) at a random place along the top
================
*/
void Map_StartDiagonalFallers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 30 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_14 = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            count++;
            rec->anim->entry = mainIface->rand() % 2 + 1;
            rec->anim->pos.vx = mainIface->rand() % 480 - 160;
            rec->anim->pos.vy = -120 - ( mainIface->rand() & 0x7F );
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepDiagonalFallers

Step handler of Map_StartDiagonalFallers' records: unless the debug view, a battle, a screen or
the menu is on, the record's animation drifts left by unk_14 and down by unk_16 (in 16ths; the
fractions kept in unk_1A, unk_1C); once it is past the bottom or the left edge, it starts again at
a random x along the top, or ends if the record is turned off
================
*/
void Map_StepDiagonalFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->unk_1A -= rec->unk_14;
    rec->unk_1C += rec->unk_16;
    rec->anim->pos.vx += rec->unk_1A >> 4;
    rec->anim->pos.vy += rec->unk_1C >> 4;
    rec->unk_1A &= 0xF;
    rec->unk_1C &= 0xF;
    if ( rec->anim->pos.vy > 120 || rec->anim->pos.vx < -160 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        rec->anim->pos.vx = mainIface->rand() % 480 - 160;
        rec->anim->pos.vy = -136;
    }
}

/*
================
Map_RollQuadStep

Gives quad i a random step: 1..3 in x and y, none in z
================
*/
void Map_RollQuadStep( s32 i )
{
    D_801587C0[i].vx = mainIface->rand() % 3 + 1;
    D_801587C0[i].vy = mainIface->rand() % 3 + 1;
    D_801587C0[i].vz = 0;
}

/*
================
Map_ResetQuad

Starts quad i again: at a random point of the screen (x -160..159, y -120..119), 512 deep, with
a new step (Map_RollQuadStep)
================
*/
void Map_ResetQuad( s32 i )
{
    D_80158570[i].vx = mainIface->rand() % 320 - 160;
    D_80158570[i].vy = mainIface->rand() % 240 - 120;
    D_80158570[i].vz = 512;
    Map_RollQuadStep( i );
}

/*
================
Map_StartTumblingQuads

Start handler: unless a record already runs handler 9, takes the first free record for handler n,
clears the three turns and sets up the 32 quads: started by Map_ResetQuad, at scale 1, unturned,
each with a random colour of D_801579E4 and a semi-transparent quad per buffer, and both buffers'
draw mode
================
*/
void Map_StartTumblingQuads( s32 n )
{
    progRec_t   *rec;
    POLY_F4         *poly;
    s32             i;
    s32             buf;
    s32             k;
    s32             c;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 9 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            D_801588C0.vx = D_801588C0.vy = D_801588C0.vz = 0;
            D_80158468.vx = D_80158468.vy = D_80158468.vz = 0;
            D_80158798.vx = D_80158798.vy = D_80158798.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 5 and no link,
            // and code 0x2A once
            for ( k = 0; k < 32; k++ ) {
                c = mainIface->rand() % 7;
                for ( buf = 0; buf < 2; buf++ ) {
                    Map_ResetQuad( k );
                    D_80158470[k].vx = 0x1000;
                    D_80158470[k].vy = 0x1000;
                    D_80158470[k].vz = 0x1000;
                    D_80158690[k].vx = D_80158690[k].vy = D_80158690[k].vz = 0;
                    poly = &D_80158910[buf][k];
                    poly->tag = 5 << 24;
                    setcode( poly, 0x2A );
                    setRGB0( poly, D_801579E4[c].r, D_801579E4[c].g, D_801579E4[c].b );
                    setStgDrawMode( &D_801588F8[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepTumblingQuads

Step handler: the 32 quads. Each one is placed in the view: its point turned by D_801588C0, then
the turn D_80158468, its own turn D_80158690 and scale D_80158470 about it (as cdstg098's
Map_StepFlakes); its quad goes into entry 1 of the fourth ordering table. Unless the menu is on,
it moves by its step against the player's, its turn moves on by a random 0..56 about x and y, and
past x +-176 or y +-136 it comes in again from the other side with a new step. The draw mode goes
in last
================
*/
void Map_StepTumblingQuads( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_F4 *poly;
    s32     dx;
    s32     dz;
    s32     i;

    ot = &arg->ot[3][1];
    dx = mainIface->gameState->player->stepX;
    dz = mainIface->gameState->player->stepZ;
    mainIface->RotMatrix( &D_801588C0, &D_801588D8 );
    for ( i = 0; i < 32; i++ ) {
        gte_SetRotMatrix( &D_801588D8 );
        gte_SetTransMatrix( &D_801588D8 );
        gte_ApplyRotMatrix( &D_80158570[i], &D_801588C8 );
        mainIface->TransMatrix( &D_80158670, &D_801588C8 );
        mainIface->RotMatrix( &D_80158468, &D_80158670 );
        gte_ldclmv( &D_80158670 );
        gte_rtir();
        gte_stclmv( &D_80158670 );
        gte_ldclmv( (char *)&D_80158670 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158670 + 2 );
        gte_ldclmv( (char *)&D_80158670 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158670 + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and D_80158798 are
        // SVECTORs
        mainIface->ScaleMatrix( &D_80158670, &D_80158470[i] );
        mainIface->RotMatrix( &D_80158690[i], &D_801587A0 );
        mainIface->TransMatrix( &D_801587A0, &D_80158798 );
        gte_SetRotMatrix( &D_801587A0 );
        gte_SetTransMatrix( &D_801587A0 );
        gte_ldclmv( &D_80158670 );
        gte_rtir();
        gte_stclmv( &D_80158670 );
        gte_ldclmv( (char *)&D_80158670 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158670 + 2 );
        gte_ldclmv( (char *)&D_80158670 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158670 + 4 );
        gte_SetRotMatrix( &D_80158670 );
        gte_SetTransMatrix( &D_80158670 );
        poly = &D_80158910[buf][i];
        gte_ldv0( &D_80157A00[0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &D_80157A00[1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &D_80157A00[2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        gte_ldv0( &D_80157A00[3] );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( ot, poly );
        if ( mainIface->runFlags & RUNF_MENU ) {
            continue;
        }
        D_80158570[i].vx += D_801587C0[i].vx - dx;
        D_80158570[i].vy += D_801587C0[i].vy - dz;
        D_80158690[i].vx += mainIface->rand() % 8 * 8;
        D_80158690[i].vy += mainIface->rand() % 8 * 8;
        if ( D_80158570[i].vx > 176 ) {
            D_80158570[i].vx = -176;
            Map_RollQuadStep( i );
        }
        if ( D_80158570[i].vx < -176 ) {
            D_80158570[i].vx = 176;
            Map_RollQuadStep( i );
        }
        if ( D_80158570[i].vy > 136 ) {
            D_80158570[i].vy = -136;
            Map_RollQuadStep( i );
        }
        if ( D_80158570[i].vy < -136 ) {
            D_80158570[i].vy = 136;
            Map_RollQuadStep( i );
        }
    }
    addPrim( ot, &D_801588F8[buf] );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartDiagonalFallers, Map_StepDiagonalFallers },
    { Map_StartTumblingQuads, Map_StepTumblingQuads },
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

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F040);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F088);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F2D4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F2D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F3FC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F400);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F838);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F83C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8B4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514B8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514CC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514D0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514E4);
