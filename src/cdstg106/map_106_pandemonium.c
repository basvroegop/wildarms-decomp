// map_106_pandemonium.c -- the program of map 106 (nameless: Pandemonium); BIN\CDSTG.BIN entry 106.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x98B4 of the program, formerly 98B4.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg106/map_106_pandemonium.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F040);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F088);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F08C);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F21C);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F220);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F634);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F638);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8014F6AC);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8015190C);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_80151910);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_80151914);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_80151918);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_8015196C);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_80151970);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_80151974);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_80151990);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/map_106_pandemonium", D_80151994);

/*
================
Map_StartFadingBackdrop

A picture behind the map that fades out when the script asks. Start handler: unless a record of
handler 1 runs already, takes the first free record for handler n with workB (the brightness) at
0x80, and sets up both buffers' two sprites (160 x 240 each, colour tables 484 and 485) with their
draw modes
================
*/
void Map_StartFadingBackdrop( s32 n )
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
            rec->workB = 0x80;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &fadingBackdrops[buf][0];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 0, 484 );
                setUV0( sprt, 0, 0 );
                setWH( sprt, 160, 240 );
                setRGB0( sprt, 0x80, 0x80, 0x80 );
                setStgDrawMode( &fadingBackdropModes[buf][0], 0, 1, getTPage( 0, 1, 576, 0 ) );
                sprt = &fadingBackdrops[buf][1];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 0, 485 );
                setUV0( sprt, 0, 0 );
                setWH( sprt, 160, 240 );
                setRGB0( sprt, 0x80, 0x80, 0x80 );
                setStgDrawMode( &fadingBackdropModes[buf][1], 0, 1, getTPage( 0, 1, 640, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepFadingBackdrop

Step handler of Map_StartFadingBackdrop's record: unless a battle is on, adds both sprites of the
buffer (the second one at the screen offset, the first 160 to its right) with their draw modes to
ordering table 0 (entry 511), at the record's brightness; while script variable 9 is 1, the
brightness goes down by 1 a frame to 0
================
*/
void Map_StepFadingBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    SPRT        *sprt;
    u_long      *ot;
    s32         x;
    s32         y;

    ot = arg->ot[0] + 511;
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( ( mainIface->runFlags & RUNF_BATTLE ) == 0 ) {
        if ( mainIface->script->vars[9].n == 1 && rec->workB != 0 ) {
            rec->workB--;
        }
        sprt = &fadingBackdrops[buf][0];
        setXY0( sprt, x + 160, y );
        addPrim( ot, sprt );
        setRGB0( sprt, rec->workB, rec->workB, rec->workB );
        addPrim( ot, &fadingBackdropModes[buf][0] );
        sprt = &fadingBackdrops[buf][1];
        setXY0( sprt, x, y );
        addPrim( ot, sprt );
        setRGB0( sprt, rec->workB, rec->workB, rec->workB );
        addPrim( ot, &fadingBackdropModes[buf][1] );
    }
}

/*
================
Map_StartTwoLayerScroll

Start handler: takes the first free record for handler n with y and workG at -0x800, and sets
up both buffers' two sprites (320 x 384, each with a texture window of its 128 x 128 tile), their
draw mode, and a texture window of the whole page after them
================
*/
void Map_StartTwoLayerScroll( s32 n )
{
    RECT            tw[3] = { { 0, 0, 128, 128 }, { 0, 128, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             row;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->y = -0x800;
            rec->workG = -0x800;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    sprt = &twoLayerSprites[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x64 );
                    sprt->clut = getClut( 0, 488 );
                    // BUG: row is never set (retail reads a saved register that nothing writes);
                    // the texture windows say j was meant
                    setUV0( sprt, 0, row * 128 );
                    setWH( sprt, 320, 384 );
                    setStgTexWindow( &twoLayerWindows[buf][j], &tw[j] );
                }
                setStgDrawMode( &twoLayerModes[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
                setStgTexWindow( &twoLayerPages[buf], &tw[2] );
            }
            return;
        }
    }
}

/*
================
Map_StepTwoLayerScroll

Step handler of Map_StartTwoLayerScroll's record: adds the buffer's page window, both sprites with
their texture windows and the draw mode to ordering table 0 (entry 511), the sprites at y / 16
and workG / 16 below the screen offset. While script variable 4 is 0, variable 3 (their
brightness) goes up by 1 a frame to 0x80. Both offsets scroll against the player's z step, the
second at half the speed, and wrap in -0x800..0
================
*/
void Map_StepTwoLayerScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    SPRT        *sprt;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         step;
    s32         dy;
    s32         bright;
    s32         j;

    ot = arg->ot[0] + 511;
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    step = mainIface->gameState->player->stepZ;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    addPrim( ot, &twoLayerPages[buf] );
    for ( j = 0; j < 2; j++ ) {
        sprt = &twoLayerSprites[buf][j];
        if ( j == 0 ) {
            dy = rec->y / 16;
        } else {
            dy = rec->workG / 16;
        }
        setXY0( sprt, x, dy + y );
        if ( mainIface->script->vars[4].n == 0 && mainIface->script->vars[3].n != 0x80 ) {
            mainIface->script->vars[3].n++;
        }
        bright = mainIface->script->vars[3].n;
        setRGB0( sprt, bright, bright, bright );
        addPrim( ot, sprt );
        addPrim( ot, &twoLayerWindows[buf][j] );
    }
    addPrim( ot, &twoLayerModes[buf] );
    rec->y -= ( step << 4 ) >> 1;
    rec->workG -= ( step << 4 ) >> 2;
    if ( rec->y < -0x800 ) {
        rec->y += 0x800;
    }
    if ( rec->workG < -0x800 ) {
        rec->workG += 0x800;
    }
    if ( rec->y > 0 ) {
        rec->y -= 0x800;
    }
    if ( rec->workG > 0 ) {
        rec->workG -= 0x800;
    }
}

/*
================
Map_StartQuadRow

A row of 11 quads into the depth (GTE). Start handler: clears the turns of the whole and of the
row and the row's translation, takes the first free record for handler n with workB cleared, and
sets up the 11 quads of the row: each at z -850 + 170 i, unturned, its point at 0, -64, 512 and at
scale 1 x 1, and both buffers' textured quads
================
*/
void Map_StartQuadRow( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    rowFieldTurn.vz = 0;
    rowFieldTurn.vy = 0;
    rowFieldTurn.vx = 0;
    rowCommonTurn.vz = 0;
    rowCommonTurn.vy = 0;
    rowCommonTurn.vx = 0;
    rowTrans.vz = 0;
    rowTrans.vy = 0;
    rowTrans.vx = 0;
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 11; j++ ) {
                    rowTurns[j].vz = -850 + j * 170;
                    rowPoints[j].vx = 0;
                    rowPoints[j].vy = -64;
                    rowPoints[j].vz = 512;
                    rowScales[j].vx = 0x1000;
                    rowScales[j].vy = 0x1000;
                    rowScales[j].vz = 0;
                    rowTurns[j].vx = 0;
                    rowTurns[j].vy = 0;
                    poly = &rowQuads[buf][j];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 960, 0 );
                    poly->clut = getClut( 0, 490 );
                    setUV4( poly, 0, 0, 16, 0, 0, 160, 16, 160 );
                }
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg106/nonmatchings/map_106_pandemonium", Map_StepQuadRow);

#ifdef NON_MATCHING
/*
================
Map_StepQuadRow

Step handler of Map_StartQuadRow's record: the 11 quads of the row. Each one is placed in the
view: its point turned by rowFieldTurn, then the row's turn rowCommonTurn and its scale about it,
then its own turn rowTurns; its quad (shape rowCorners) goes into entry 1 of ordering table
0. For the first 97 frames each quad's scale grows by 0x80 in z a frame

Parked, 3 words off: the shape pointer set after i (in the for's init) shortens its life by one
insn, which puts it ahead of ot in global-alloc (s5 / s6 as retail). Left: the loop pass hoists
addPrim's 0xFF000000 (-dL: life 6, moved last), so reload rebuilds it in the spill register a3;
retail builds it in the loop (a1), i.e. retail's loop has a few more insns or one more movable
ahead of it. Declaration orders, m[0][1] for the +2 rows, other poly / scale spellings: no change.
Lane 105: retail's a1 is not a reload (reload avoids a1, which the calls' arguments use explicitly,
and picks a3 as here), so retail never hoisted the constant. -dL: life 6 (savings 1) is moved and
life 2 (savings 2) is not, so 20 <= threshold <= 29 against 117 insns; retail's loop had more than
6 x threshold insns, or its two masks were still separate pseudos before the loop pass. The GTE
macros are inline_c.h's (inline_o.h would add moves to $12, not in retail). Permuter (default, 20
minutes): 2215 -> 2200 only
Lane 142: byte-exact with a signed / or % by a power of two in the loop whose result is not used,
almost anywhere and of almost anything (x = i % 2; x = rowPlace.vz / 4; x = rowTrans.vz / 4). Its
branch survives until flow, so the loop pass counts its insns and leaves the mask in the loop. So
the original most likely computed something here that this step does not use, as Map_StepTwinGrids
of cdstg073 does (the template's scroll); nothing shows what, so the draft leaves it out. Without
it 1000 variants gave nothing (shape set in the loop: 67 words; q = rowQuads[buf]: 19)
Lane 144: the mask is a movable of life 6 (insn 280 to its second use), moved while threshold x 6
>= 117 (after three earlier moves the threshold is 20 to 26). Two more leads, neither counted:
- byte-exact with setaddr( poly, getaddr( ot ) ); *ot = ( *ot & 0xFF000000 ) | ( (u_long)poly &
  0x00FFFFFF ); the hand-written second half clears *ot before it masks poly, so the mask's life is
  5. Written out by hand in both halves: 31 words (the mask in a saved register); nothing else in
  the game links a primitive by hand, so this is a probe, not source
- shape = rowCorners; anywhere inside the loop is one more moved value and leaves the mask in the
  loop as retail, but shape then gets the last saved register and &shape[3] is folded (one insn
  more)
Lane 146: the numbers. The threshold starts at 29 and loses 3 a move: 26 after rowMatrix's
address, 23 after rowTurnMatrix's, 20 after the low mask; 20 x 6 = 120 >= 117, so the high mask
moves. Retail's did not: its loop had at least 121 insns at the loop pass (four more than this
one, gone again by the end), or one more value moved ahead of the mask. Nothing the step uses
gives either; no structural lead left without a sister that shows the unused computation
================
*/
void Map_StepQuadRow( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    SVECTOR     *shape;
    u_long      *ot;
    POLY_FT4    *poly;
    s32         i;

    ot = &arg->ot[0][1];
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    mainIface->RotMatrix( &rowFieldTurn, &rowFieldMatrix );
    for ( i = 0, shape = rowCorners; i < 11; i++ ) {
        gte_SetRotMatrix( &rowFieldMatrix );
        gte_SetTransMatrix( &rowFieldMatrix );
        gte_ApplyRotMatrix( &rowPoints[i], &rowPlace );
        mainIface->TransMatrix( &rowMatrix, &rowPlace );
        mainIface->RotMatrix( &rowCommonTurn, &rowMatrix );
        gte_ldclmv( &rowMatrix );
        gte_rtir();
        gte_stclmv( &rowMatrix );
        gte_ldclmv( (char *)&rowMatrix + 2 );
        gte_rtir();
        gte_stclmv( (char *)&rowMatrix + 2 );
        gte_ldclmv( (char *)&rowMatrix + 4 );
        gte_rtir();
        gte_stclmv( (char *)&rowMatrix + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and rowTrans are
        // SVECTORs
        mainIface->ScaleMatrix( &rowMatrix, &rowScales[i] );
        mainIface->RotMatrix( &rowTurns[i], &rowTurnMatrix );
        mainIface->TransMatrix( &rowTurnMatrix, &rowTrans );
        gte_SetRotMatrix( &rowTurnMatrix );
        gte_SetTransMatrix( &rowTurnMatrix );
        gte_ldclmv( &rowMatrix );
        gte_rtir();
        gte_stclmv( &rowMatrix );
        gte_ldclmv( (char *)&rowMatrix + 2 );
        gte_rtir();
        gte_stclmv( (char *)&rowMatrix + 2 );
        gte_ldclmv( (char *)&rowMatrix + 4 );
        gte_rtir();
        gte_stclmv( (char *)&rowMatrix + 4 );
        gte_SetRotMatrix( &rowMatrix );
        gte_SetTransMatrix( &rowMatrix );
        poly = &rowQuads[buf][i];
        gte_ldv0( &shape[0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &shape[1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &shape[2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        gte_ldv0( &shape[3] );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( ot, poly );
        if ( rec->workB <= 96 ) {
            rowScales[i].vz += 0x80;
        }
    }
    rec->workB++;
}
#endif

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
in a random direction; the actor of kind variable 0 + its slot is shown at scale 0. workB counts
the frames. The actor's record gets its place in workA / y, its step in workC / workD, the slot in
workB and its frame count in workE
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
                mainIface->actors[i].scaleX = 0;
                mainIface->actors[i].scaleY = 0;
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

/*
================
Map_StartActorStack

Start handler: takes the first free record for Map_StepActorStack, without an animation
================
*/
void Map_StartActorStack( s32 id )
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
Map_StepActorStack

Step handler: keeps the actor of kind 10 on top of the one of kind 9, by that one's height (scaleY
of 255). workB is cleared but not used
================
*/
void Map_StepActorStack( void )
{
    s32 below;
    s32 above;
    s32 height;

    below = Map_FindActor( 9 );
    above = Map_FindActor( 10 );
    height = mainIface->actors[below].scaleY * 255 / 4096;
    mainIface->actors[above].body.z = mainIface->actors[below].body.z - height - 2;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { Map_StartFadingBackdrop, Map_StepFadingBackdrop },
    { Map_StartTwoLayerScroll, Map_StepTwoLayerScroll },
    { Map_StartQuadRow, Map_StepQuadRow },
    { Map_StartActorSparks, Map_StepActorSparks },
    { NULL, Map_StepActorSpark },
    { Map_StartActorStack, Map_StepActorStack },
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
