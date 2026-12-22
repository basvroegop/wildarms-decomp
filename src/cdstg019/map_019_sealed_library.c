// map_019_sealed_library.c -- the program of map 19, Sealed Library; BIN\CDSTG.BIN entry 19.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xD62C of the program, formerly D62C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg019/map_019_sealed_library.h"

/*
================
Map_MovePartyToMap20

For a script: characters 0 and 1 are on map 20 from now on, if they were on map 3 (Curan Abbey,
before and after)
================
*/
void Map_MovePartyToMap20( void )
{
    if ( mainIface->gameState->charMaps[0] == 3 ) {
        mainIface->gameState->charMaps[0] = 20;
    }
    if ( mainIface->gameState->charMaps[1] == 3 ) {
        mainIface->gameState->charMaps[1] = 20;
    }
}

/*
================
Map_FillTrailRecs

Every free record becomes handler 4, not running (workE 0), with animation record i
(resource 403, entry 12) in the middle of the screen (as cdstg003's Map_FillTrailRecs)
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
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 403;
            rec->anim->entry = 12;
            rec->anim->pos.vx = 320;
            rec->anim->pos.vy = 240;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StartOrbiters

Start handler (as cdstg003's Map_StartOrbiters, the animation start written out): takes the first
two free records for handler n at the party leader's place (workC, workD), each with its own
angle (0 and 0x800, workE), workG 5 + its number, workH and workA cleared, and animation record
i (resource 403, entry 6) 24 out from the place along the angle; then the free records become
risers (Map_FillTrailRecs)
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
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 403;
            rec->anim->entry = 6;
            rec->anim->pos.vx = rec->workC - mainIface->layers[0]->scrollX - 160 +
                                mainIface->rcos( angle ) * 24 / 4096;
            rec->anim->pos.vy = rec->workD - mainIface->layers[0]->scrollY - 120 +
                                mainIface->rsin( angle ) * 24 / 4096;
            rec->anim->pos.vz = 0;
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

Step handler of Map_StartOrbiters' records (as cdstg003's Map_StepOrbiters, with two flying states
less): unless the debug view, a battle, a screen or the menu is on, state 0 waits for
Map_IsAnimDone and starts the animation (entry 5); state 1 circles the place (workC, workD) 24
out, the angle workE going down 0x40 a frame, until workG turns are done; then state 2 flies off
in a straight line from the place, in 16ths, for 64 frames (the record is freed then). Every 4th
frame of a running record Map_SpawnTrail starts a riser from it. In states 2 and 3 workF / workG
are the step in x and y; workA counts the frames for the risers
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
            rec->workH = 2;
            rec->workE = 64;
            rec->workC = ( rec->workC + 24 ) * 16;
            rec->workD *= 16;
            rec->workF = ( 0x3000 - rec->workC ) / 64;
            rec->workG = ( 0x700 - rec->workD ) / 64;
        }
        break;
    case 2:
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

Start handler (as cdstg003's Map_StartTwinkles, at a fixed place and with the animation start
written out): takes the first two free records for handler n at the place (0x230, 0x2E6) (workC,
workD), with delays of 20 and 30 frames (workE) and animation record i (resource 403, mode 1,
entry 7) at a random spot by the place on the screen (x 0..31, y 0..47 past it)
================
*/
void Map_StartTwinkles( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = 0x230;
            rec->workD = 0x2E6;
            rec->workE = count * 10 + 20;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 403;
            rec->anim->entry = 7;
            count++;
            rec->anim->pos.vx = rec->workC + ( mainIface->rand() & 0x1F ) -
                                mainIface->layers[0]->scrollX - 176;
            rec->anim->pos.vy = rec->workD + mainIface->rand() % 48 -
                                mainIface->layers[0]->scrollY - 144;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepTwinkles

Step handler: unless the debug view, a battle, a screen or the menu is on, every 20 frames
(workE) the animation starts again at a new random spot by the record's place (workC, workD). A
record with a negative id ends (as cdstg003's Map_StepTwinkles)
================
*/
void Map_StepTwinkles( progRec_t *rec )
{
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
    rec->anim->pos.vx =
        rec->workC + ( mainIface->rand() & 0x1F ) - mainIface->layers[0]->scrollX - 176;
    rec->anim->pos.vy =
        rec->workD + mainIface->rand() % 48 - mainIface->layers[0]->scrollY - 144;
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
Map_StartLoneOrbiter

One of the orbiters, alone, leaving a trail: handler 4 flies along lines
(Map_StepLoneOrbiterPath), handler 5 rises (Map_StepLoneOrbiterRise). Start handler: takes the
first free record for handler n, with workA and workB cleared (for handler 6 also the place
workC, workD at 0x6E40, 0x2E40 and workF, workG cleared), with animation record i (resource
403, entry 5) in the middle of the screen; then the free records become handler 4
(Map_FillTrailRecs)
================
*/
void Map_StartLoneOrbiter( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workA = 0;
            rec->workB = 0;
            if ( n == 6 ) {
                rec->workC = 0x6E40;
                rec->workD = 0x2E40;
                rec->workF = 0;
                rec->workG = 0;
            }
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 403;
            rec->anim->entry = 5;
            rec->anim->pos.vx = 320;
            rec->anim->pos.vy = 240;
            rec->anim->pos.vz = 0;
            break;
        }
    }
    Map_FillTrailRecs();
}

/*
================
Map_SetOrbiterPath

Sets the record's step (workC, workD) to 1/32 along angle, in 16ths, and its start (workF,
workG) to (x, y), in 16ths
================
*/
void Map_SetOrbiterPath( progRec_t *rec, s16 angle, s16 x, s16 y )
{
    rec->workC = mainIface->rcos( angle ) / 512 * 16;
    rec->workD = mainIface->rsin( angle ) / 512 * 16;
    rec->workF = x * 16;
    rec->workG = y * 16;
}

/*
================
Map_StepLoneOrbiterPath

Step handler (handler 4): unless the debug view, a battle, a screen or the menu is on, a record
turned off (id < 0) is freed; at frames 0, 120, 200, 280, 370 and 470 (workB) it starts a new
straight line (Map_SetOrbiterPath); every frame it moves along the line, the animation at the
position, and every 3rd frame Map_SpawnTrail starts a riser from it. Off the screen (x past 180, y
past 140) it stops. The position is workF / workG and the step workC / workD (in 16ths), workA
counts the frames for the risers
================
*/
void Map_StepLoneOrbiterPath( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    switch ( rec->workB ) {
    case 0:
        Map_SetOrbiterPath( rec, 0, -180, 32 );
        break;
    case 120:
        Map_SetOrbiterPath( rec, 0x800, 180, -32 );
        break;
    case 200:
        Map_SetOrbiterPath( rec, 0x2BC, -110, -140 );
        break;
    case 280:
        Map_SetOrbiterPath( rec, 0xE42, -80, 140 );
        break;
    case 370:
        Map_SetOrbiterPath( rec, 0x708, 180, -88 );
        break;
    case 470:
        Map_SetOrbiterPath( rec, 0xC00, 32, 140 );
        break;
    }
    rec->workF += rec->workC;
    rec->workB++;
    rec->workG += rec->workD;
    rec->anim->pos.vx = rec->workF / 16;
    rec->anim->pos.vy = rec->workG / 16;
    if ( ++rec->workA % 3 == 0 ) {
        Map_SpawnTrail( rec, 0 );
    }
    if ( rec->anim->pos.vx < -180 || rec->anim->pos.vx > 180 ||
         rec->anim->pos.vy < -140 || rec->anim->pos.vy > 140 ) {
        rec->workC = 0;
        rec->workD = 0;
    }
}

/*
================
Map_StepLoneOrbiterRise

Step handler (handler 5): unless the debug view, a battle, a screen or the menu is on, a record
turned off (id < 0) is freed; else its animation sits at the place (workC, workD) less the offset
(workF, workG), in 16ths, on the screen, the y offset growing by 4 a frame, and every 7th frame
Map_SpawnTrail starts a rising riser from it. workA counts the frames for the risers
================
*/
void Map_StepLoneOrbiterRise( progRec_t *rec )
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
    rec->anim->pos.vx = ( rec->workC - rec->workF ) / 16 - layer->scrollX - 160;
    rec->anim->pos.vy = ( rec->workD - rec->workG ) / 16 - layer->scrollY - 120;
    rec->workG += 4;
    if ( ++rec->workA % 7 == 0 ) {
        Map_SpawnTrail( rec, 1 );
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { NULL, NULL },
    { Map_StartOrbiters, Map_StepOrbiters },
    { Map_StartTwinkles, Map_StepTwinkles },
    // a step handler in the start slot as well: main would run it with argc as its record
    { (void (*)( s32 n ))Map_StepTrail, Map_StepTrail },
    { Map_StartLoneOrbiter, Map_StepLoneOrbiterPath },
    { Map_StartLoneOrbiter, Map_StepLoneOrbiterRise },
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

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F040);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F088);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F08C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F22C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F230);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F248);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F24C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F580);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F584);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F6B8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8014F6BC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_80150364);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_80150368);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801504D0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801540C8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801540CC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801540D0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801540D4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_80154128);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8015412C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_80154168);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_80154174);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_80154180);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8015418C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8015419C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801541B8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801541C8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801541D4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801541EC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_801541F0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_80154208);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/map_019_sealed_library", D_8015420C);
