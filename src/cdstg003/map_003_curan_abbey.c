// map_003_curan_abbey.c -- the program of map 3, Curan Abbey; BIN\CDSTG.BIN entry 3. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xCBAC of the program, formerly CBAC.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg003/map_003_curan_abbey.h"

/*
================
Map_StartSpriteField

Start handler: unless a record already runs handler 1, takes the first 15 free records for handler
n, one per place of fieldSprites (its index in workB, x and y in 16ths in workA and y, its kind
in workF), and sets up both buffers' sprite for each: a semi-transparent POLY_FT4 with the
texture area of its kind
================
*/
void Map_StartSpriteField( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             count;
    s32             kind;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 15 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = count;
            rec->workA = fieldSprites[count].x << 4;
            rec->y = fieldSprites[count].y << 4;
            kind = fieldSprites[count].kind;
            rec->workF = kind;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &fieldSpritePrims[buf][count];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 896, 0 );
                poly->clut = getClut( 0, 489 );
                setUV4( poly,
                        fieldSpriteAreas[kind].x, fieldSpriteAreas[kind].y,
                        fieldSpriteAreas[kind].x + fieldSpriteAreas[kind].w,
                        fieldSpriteAreas[kind].y,
                        fieldSpriteAreas[kind].x,
                        fieldSpriteAreas[kind].y + fieldSpriteAreas[kind].h,
                        fieldSpriteAreas[kind].x + fieldSpriteAreas[kind].w,
                        fieldSpriteAreas[kind].y + fieldSpriteAreas[kind].h );
            }
            count++;
        }
    }
}

INCLUDE_ASM("asm/cdstg003/nonmatchings/map_003_curan_abbey", Map_StepSpriteField);

#ifdef NON_MATCHING
/*
================
Map_StepSpriteField

Step handler of Map_StartSpriteField's records: the buffer's sprite of the record's place at its
(workA, y) / 16 less (128, 64) from the view's origin, the size of its kind's texture area,
into entry 511 of the first ordering table; unless the menu is on the place moves against the
player's step (times 16, plus 4), wrapping at 0x1C00 and 0x1400 (a record turned off is freed)

Parked: cdstg020's Map_StepSpriteField with flag 0x4 instead of 0x404. The constant association is
solved (div - 128 + x keeps x - 128 together; workA - 4 - step * 16 keeps step * 16 + 4); what is
left is one instruction: retail loads kind (workF) right after workB into the register it
shifts in place (t0), this source later into another (v1), which costs a delay slot. All
declaration orders, kind first, kind as s16 (loads early but sign-extends) were compiled
Lane 105: kind's register follows the evaluation order of x1, not kind's statement: retail
loads w (kind * 8) after x1's division, so the sum came first; with w first (w + ( ... )), the
draft's, GCC gives kind v1 and the load sits late. 54 term orders of x1 compiled: sum-first
spellings give kind t0 (retail's x and y registers too) but fold reassociates the sum (x - 128
no longer shared); the closest, x + ( rec->workA / 16 - 128 ) + w, is one operand order off
(not adopted: not a spelling anyone writes beside x0's). setXYWH (any x0 spelling): worse.
Lane 142: locals for x0, y0, w and h make CSE merge the divisions, which retail keeps apart: excluded
================
*/
void Map_StepSpriteField( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;
    s32         kind;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    poly = &fieldSpritePrims[buf][rec->workB];
    kind = rec->workF;
    setXY4( poly,
            rec->workA / 16 - 128 + x, rec->y / 16 - 64 + y,
            fieldSpriteAreas[kind].w + ( rec->workA / 16 - 128 + x ), rec->y / 16 - 64 + y,
            rec->workA / 16 - 128 + x, fieldSpriteAreas[kind].h + ( rec->y / 16 - 64 + y ),
            fieldSpriteAreas[kind].w + ( rec->workA / 16 - 128 + x ),
            fieldSpriteAreas[kind].h + ( rec->y / 16 - 64 + y ) );
    addPrim( ot, poly );
    if ( mainIface->runFlags & RUNF_MENU ) {
        return;
    }
    rec->workA = rec->workA - 4 - mainIface->gameState->player->stepX * 16;
    rec->y = rec->y - 4 - mainIface->gameState->player->stepZ * 16;
    if ( rec->workA > 0x1C00 ) {
        rec->workA -= 0x1C00;
    }
    if ( rec->workA < 0 ) {
        rec->workA += 0x1C00;
    }
    if ( rec->y > 0x1400 ) {
        rec->y -= 0x1400;
    }
    if ( rec->y < 0 ) {
        rec->y += 0x1400;
    }
}
#endif

/*
================
Map_SetRecordAnim

Gives the record animation record i (resource 403) at its depth and entry, at full colour
================
*/
void Map_SetRecordAnim( progRec_t *rec, s32 i, s32 depth, s32 entry )
{
    rec->anim = &mapRecAnims[i];
    rec->anim->flags = 0x1008;
    rec->anim->depth = depth;
    rec->anim->resId = 403;
    rec->anim->entry = entry;
    rec->anim->pos.vz = 0;
    rec->anim->r = 0x80;
    rec->anim->g = 0x80;
    rec->anim->b = 0x80;
}

/*
================
Map_FillTrailRecs

Every free record becomes a riser (handler 4, not running: workE 0) with animation record i
(entry 12) in the middle of the screen
================
*/
void Map_FillTrailRecs( void )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = 4;
            rec->workE = 0;
            Map_SetRecordAnim( rec, i, 0, 12 );
            rec->anim->pos.vx = 320;
            rec->anim->pos.vy = 240;
        }
    }
}

/*
================
Map_StartOrbiters

Start handler: takes the first two free records for handler n at the party leader's place (workC,
workD), each with its own angle (0 and 0x800, workE), workG 5 + its number, workH and workA
cleared, and animation record i (entry 6) 24 out from the place along the angle; then the free
records become risers (Map_FillTrailRecs). The places are spelled A - B - 160 + c, which GCC's
folder turns into retail's A - B + (c - 160)
================
*/
void Map_StartOrbiters( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             angle;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->id == 0 ) {
            angle = count * 0x800;
            rec->id = n;
            rec->workC = mainIface->gameState->leader->body.x;
            rec->workD = mainIface->gameState->leader->body.z;
            rec->workG = count + 5;
            rec->workH = 0;
            rec->workE = angle;
            rec->workA = 0;
            Map_SetRecordAnim( rec, i, 0, 6 );
            rec->anim->pos.vx = rec->workC - mainIface->layers[0]->scrollX - 160 +
                                mainIface->rcos( angle ) * 24 / 4096;
            rec->anim->pos.vy = rec->workD - mainIface->layers[0]->scrollY - 120 +
                                mainIface->rsin( angle ) * 24 / 4096;
            count++;
        }
    }
    Map_FillTrailRecs();
}

/*
================
Map_IsAnimDone

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 Map_IsAnimDone( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    s32 done;

    anim = rec->anim;
    done = 0;
    entry = &anim->entries[anim->entry];
    if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count ) || anim->hold == 0x8000 ) {
        done = 1;
    }
    return done;
}

/*
================
Map_SpawnTrail

Starts the first record of handler 4 that is not running (workE 0) at the place of src's
animation, in map coordinates (layer record 0's offsets and the half screen added): its animation
from the start, workE 1, and workH 1 when rise is set (Map_StepTrail then moves it down by 2 a
frame). The place goes in workC / workD
================
*/
void Map_SpawnTrail( progRec_t *src, s16 rise )
{
    fldLayer_t      *layer;
    progRec_t   *rec;
    s32             i;

    layer = mainIface->layers[0];
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 4 && rec->workE == 0 ) {
            rec->workC = src->anim->pos.vx + layer->scrollX + 160;
            rec->workD = src->anim->pos.vy + layer->scrollY + 120;
            rec->anim->frame = -1;
            rec->anim->hold = 0;
            rec->workE = 1;
            rec->workH = 0;
            if ( rise ) {
                rec->workH = 1;
            }
            return;
        }
    }
}

/*
================
Map_StepOrbiters

Step handler of Map_StartOrbiters' records: unless the debug view, a battle, a screen or the menu
is on, state 0 waits for Map_IsAnimDone and starts the animation (entry 5); state 1 circles the
place (workC, workD) 24 out, the angle workE going down 0x40 a frame, until workG turns are done;
then (states 2 and 3) it flies off in a straight line from the place, in 16ths, for 64 frames (the
record is freed then). Every 4th frame of a running record Map_SpawnTrail starts a riser from it.
State 1's places are spelled A - B - 160 + c, which GCC's folder turns into retail's A - B + (c -
160). In states 2 and 3 workF / workG are the step in x and y; workA counts the frames for the
risers
================
*/
void Map_StepOrbiters( progRec_t *rec )
{
    fldLayer_t      *layer;
    s32             angle;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    switch ( rec->workH ) {
    case 0:
        if ( Map_IsAnimDone( rec ) ) {
            rec->workH = 1;
            rec->anim->frame = -1;
            rec->anim->hold = 0;
            rec->anim->entry = 5;
        }
        break;
    case 1:
        angle = rec->workE;
        rec->anim->pos.vx =
            rec->workC - layer->scrollX - 160 + mainIface->rcos( angle ) * 24 / 4096;
        rec->anim->pos.vy =
            rec->workD - layer->scrollY - 120 + mainIface->rsin( angle ) * 24 / 4096;
        rec->workE = ( rec->workE - 64 ) & 0xFFF;
        if ( rec->workE == 0 && --rec->workG == 0 ) {
            rec->workH = 3;
            rec->workE = 64;
            rec->workC = ( rec->workC + 24 ) * 16;
            rec->workD *= 16;
            rec->workF = ( 0x3000 - rec->workC ) / 64;
            rec->workG = ( 0x700 - rec->workD ) / 64;
        }
        break;
    case 2:
    case 3:
        rec->workC += rec->workF;
        rec->workD += rec->workG;
        rec->anim->pos.vx = rec->workC / 16 - layer->scrollX - 160;
        rec->anim->pos.vy = rec->workD / 16 - layer->scrollY - 120;
        if ( --rec->workE == 0 ) {
            rec->id = 0;
        }
        break;
    }
    if ( !( ++rec->workA & 3 ) && rec->workH != 0 ) {
        Map_SpawnTrail( rec, 0 );
    }
}

/*
================
Map_StartTwinkles

Start handler: takes the first two free records for handler n at the place in script variables 0
and 1 (workC, workD), with delays of 20 and 30 frames (workE) and animation record i (mode 1,
entry 7) at a random spot by the place on the screen (x 0..31, y 0..47 past it)
================
*/
void Map_StartTwinkles( s32 n )
{
    progRec_t   *rec;
    fldLayer_t      *layer;
    s32             count;
    s32             i;

    layer = mainIface->layers[0];
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = mainIface->script->vars[0].n;
            rec->workD = mainIface->script->vars[1].n;
            rec->workE = count * 10 + 20;
            Map_SetRecordAnim( rec, i, 1, 7 );
            count++;
            rec->anim->pos.vx =
                rec->workC + ( mainIface->rand() & 0x1F ) - layer->scrollX - 176;
            rec->anim->pos.vy = rec->workD + mainIface->rand() % 48 - layer->scrollY - 144;
        }
    }
}

/*
================
Map_StepTwinkles

Step handler of Map_StartTwinkles' records: unless the debug view, a battle, a screen or the menu
is on, every 20 frames (workE) the animation starts again at a new random spot by the record's
place (as Map_StartTwinkles places it). A record with a negative id ends
================
*/
void Map_StepTwinkles( progRec_t *rec )
{
    fldLayer_t *layer;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( --rec->workE != 0 ) {
        return;
    }
    rec->workE = 20;
    rec->anim->frame = -1;
    rec->anim->hold = 0;
    rec->anim->pos.vx = rec->workC + ( mainIface->rand() & 0x1F ) - layer->scrollX - 176;
    rec->anim->pos.vy = rec->workD + mainIface->rand() % 48 - layer->scrollY - 144;
}

/*
================
Map_StepTrail

Step handler of the records Map_SpawnTrail starts: unless the debug view, a battle, a screen or
the menu is on, while running (workE) the animation is drawn at the record's place (workC,
workD) less layer record 0's offsets and the half screen, moving down by 2 a frame when workH is
1, until it has played (Map_IsAnimDone). A record with a negative id ends
================
*/
void Map_StepTrail( progRec_t *rec )
{
    fldLayer_t      *layer;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workE == 0 ) {
        return;
    }
    if ( Map_IsAnimDone( rec ) ) {
        rec->workE = 0;
        return;
    }
    rec->anim->pos.vx = rec->workC - layer->scrollX - 160;
    rec->anim->pos.vy = rec->workD - layer->scrollY - 120;
    if ( rec->workH == 1 ) {
        rec->workD += 2;
    }
}

/*
================
Map_SetOrbiterStep

The record's step for the angle: workF its cosine / 64, workG its sine times 42 / 4096
================
*/
void Map_SetOrbiterStep( progRec_t *rec, s16 angle )
{
    s32 s;

    s = mainIface->rsin( angle );
    rec->workF = mainIface->rcos( angle ) / 64;
    rec->workG = s * 42 / 4096;
}

/*
================
Map_StartOrbiters8

Eight orbiters round the middle of the screen, stepped by Map_StepOrbiters. Start handler: takes
the first eight free records for handler n, at (0x6E00, 0x3F00) with workE 0x40 and workH 2, each
with the step of its own angle (0x200 apart, Map_SetOrbiterStep) and animation record i (entry 5)
in the middle of the screen; then the free records become risers (Map_FillTrailRecs). The place is
workC / workD, the step workF / workG; workA counts the frames
================
*/
void Map_StartOrbiters8( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->workC = 0x6E00;
            rec->workD = 0x3F00;
            rec->workE = 0x40;
            rec->id = n;
            rec->workA = 0;
            rec->workH = 2;
            rec->workF = 0;
            rec->workG = 0;
            Map_SetOrbiterStep( rec, count << 9 );
            Map_SetRecordAnim( rec, i, 0, 5 );
            count++;
            rec->anim->pos.vx = 320;
            rec->anim->pos.vy = 240;
        }
    }
    Map_FillTrailRecs();
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[5] = {
    { Map_StartSpriteField, Map_StepSpriteField },
    { Map_StartOrbiters, Map_StepOrbiters },
    { Map_StartTwinkles, Map_StepTwinkles },
    // a step handler in the start slot as well: main would run it with argc as its record
    { (void (*)( s32 n ))Map_StepTrail, Map_StepTrail },
    { Map_StartOrbiters8, Map_StepOrbiters },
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

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F040);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F088);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F08C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F22C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F230);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F248);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F24C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F580);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F584);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F6C0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8014F6C4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_8015036C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80150370);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_801504D8);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157E40);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157E44);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157E48);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157E4C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157ED0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157ED4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157ED8);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157EEC);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/map_003_curan_abbey", D_80157EF0);
