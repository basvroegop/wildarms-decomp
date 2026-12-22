// map_102.c -- the program of map 102 (nameless: the epilogue, part 4); BIN\CDSTG.BIN entry 102.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x77F8 of the program, formerly 77F8.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg102/map_102.h"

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
            rec->workC = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workD = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workF = 0;
            rec->workG = 0;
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
the menu is on, the record's animation drifts left by workC and down by workD (in 16ths; the
fractions kept in workF, workG); once it is past the bottom or the left edge, it starts again at
a random x along the top, or ends if the record is turned off
================
*/
void Map_StepDiagonalFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->workF -= rec->workC;
    rec->workG += rec->workD;
    rec->anim->pos.vx += rec->workF >> 4;
    rec->anim->pos.vy += rec->workG >> 4;
    rec->workF &= 0xF;
    rec->workG &= 0xF;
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
    tumbleSteps[i].vx = mainIface->rand() % 3 + 1;
    tumbleSteps[i].vy = mainIface->rand() % 3 + 1;
    tumbleSteps[i].vz = 0;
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
    tumblePoints[i].vx = mainIface->rand() % 320 - 160;
    tumblePoints[i].vy = mainIface->rand() % 240 - 120;
    tumblePoints[i].vz = 512;
    Map_RollQuadStep( i );
}

/*
================
Map_StartTumblingQuads

Start handler: unless a record already runs handler 9, takes the first free record for handler n,
clears the three turns and sets up the 32 quads: started by Map_ResetQuad, at scale 1, unturned,
each with a random colour of tumbleColours and a semi-transparent quad per buffer, and both buffers'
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
            tumbleFieldTurn.vx = tumbleFieldTurn.vy = tumbleFieldTurn.vz = 0;
            tumbleCommonTurn.vx = tumbleCommonTurn.vy = tumbleCommonTurn.vz = 0;
            tumbleTrans.vx = tumbleTrans.vy = tumbleTrans.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 5 and no link,
            // and code 0x2A once
            for ( k = 0; k < 32; k++ ) {
                c = mainIface->rand() % 7;
                for ( buf = 0; buf < 2; buf++ ) {
                    Map_ResetQuad( k );
                    tumbleScales[k].vx = 0x1000;
                    tumbleScales[k].vy = 0x1000;
                    tumbleScales[k].vz = 0x1000;
                    tumbleTurns[k].vx = tumbleTurns[k].vy = tumbleTurns[k].vz = 0;
                    poly = &tumbleQuads[buf][k];
                    poly->tag = 5 << 24;
                    setcode( poly, 0x2A );
                    setRGB0( poly, tumbleColours[c].r, tumbleColours[c].g, tumbleColours[c].b );
                    setStgDrawMode( &tumbleModes[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepTumblingQuads

Step handler: the 32 quads. Each one is placed in the view: its point turned by tumbleFieldTurn,
then the turn tumbleCommonTurn, its own turn tumbleTurns and scale tumbleScales about it (as
cdstg098's Map_StepFlakes); its quad goes into entry 1 of the fourth ordering table. Unless the
menu is on, it moves by its step against the player's, its turn moves on by a random 0..56 about x
and y, and past x +-176 or y +-136 it comes in again from the other side with a new step. The draw
mode goes in last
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
    mainIface->RotMatrix( &tumbleFieldTurn, &tumbleFieldMatrix );
    for ( i = 0; i < 32; i++ ) {
        gte_SetRotMatrix( &tumbleFieldMatrix );
        gte_SetTransMatrix( &tumbleFieldMatrix );
        gte_ApplyRotMatrix( &tumblePoints[i], &tumblePlace );
        mainIface->TransMatrix( &tumbleMatrix, &tumblePlace );
        mainIface->RotMatrix( &tumbleCommonTurn, &tumbleMatrix );
        gte_ldclmv( &tumbleMatrix );
        gte_rtir();
        gte_stclmv( &tumbleMatrix );
        gte_ldclmv( (char *)&tumbleMatrix + 2 );
        gte_rtir();
        gte_stclmv( (char *)&tumbleMatrix + 2 );
        gte_ldclmv( (char *)&tumbleMatrix + 4 );
        gte_rtir();
        gte_stclmv( (char *)&tumbleMatrix + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and tumbleTrans are
        // SVECTORs
        mainIface->ScaleMatrix( &tumbleMatrix, &tumbleScales[i] );
        mainIface->RotMatrix( &tumbleTurns[i], &tumbleTurnMatrix );
        mainIface->TransMatrix( &tumbleTurnMatrix, &tumbleTrans );
        gte_SetRotMatrix( &tumbleTurnMatrix );
        gte_SetTransMatrix( &tumbleTurnMatrix );
        gte_ldclmv( &tumbleMatrix );
        gte_rtir();
        gte_stclmv( &tumbleMatrix );
        gte_ldclmv( (char *)&tumbleMatrix + 2 );
        gte_rtir();
        gte_stclmv( (char *)&tumbleMatrix + 2 );
        gte_ldclmv( (char *)&tumbleMatrix + 4 );
        gte_rtir();
        gte_stclmv( (char *)&tumbleMatrix + 4 );
        gte_SetRotMatrix( &tumbleMatrix );
        gte_SetTransMatrix( &tumbleMatrix );
        poly = &tumbleQuads[buf][i];
        gte_ldv0( &tumbleCorners[0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &tumbleCorners[1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &tumbleCorners[2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        gte_ldv0( &tumbleCorners[3] );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( ot, poly );
        if ( mainIface->runFlags & RUNF_MENU ) {
            continue;
        }
        tumblePoints[i].vx += tumbleSteps[i].vx - dx;
        tumblePoints[i].vy += tumbleSteps[i].vy - dz;
        tumbleTurns[i].vx += mainIface->rand() % 8 * 8;
        tumbleTurns[i].vy += mainIface->rand() % 8 * 8;
        if ( tumblePoints[i].vx > 176 ) {
            tumblePoints[i].vx = -176;
            Map_RollQuadStep( i );
        }
        if ( tumblePoints[i].vx < -176 ) {
            tumblePoints[i].vx = 176;
            Map_RollQuadStep( i );
        }
        if ( tumblePoints[i].vy > 136 ) {
            tumblePoints[i].vy = -136;
            Map_RollQuadStep( i );
        }
        if ( tumblePoints[i].vy < -136 ) {
            tumblePoints[i].vy = 136;
            Map_RollQuadStep( i );
        }
    }
    addPrim( ot, &tumbleModes[buf] );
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

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F040);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F088);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F08C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F2D4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F2D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F3FC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F400);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F838);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F83C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F8B4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F8BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_8014F8C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514B8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514C4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514C8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514CC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514D0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/map_102", D_801514E4);
