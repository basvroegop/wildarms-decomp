// map_041_mount_zenom.c -- the program of map 41, Mount Zenom; BIN\CDSTG.BIN entry 41. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0x9290 of the program, formerly 9290.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg041/map_041_mount_zenom.h"

/*
================
Map_GetJumpState

For a script: the player's jump (fldPlayer_t.jump), 0 while there is none
================
*/
s32 Map_GetJumpState( void )
{
    return mainIface->gameState->player->jump;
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
Map_SetFlag

Sets flag n of the game (gameFlags)
================
*/
void Map_SetFlag( s32 n )
{
    mainIface->gameFlags[n / 32] |= 1 << ( n % 32 );
}

/*
================
Map_TakeActorItem

For a script: sets flag 0x1E0 while the leader touches an actor, and takes the item from the
definition of the first actor of kind script variable 1
================
*/
void Map_TakeActorItem( void )
{
    fldActor_t *actor;

    if ( mainIface->gameState->leader->touched != 0 ) {
        Map_SetFlag( 0x1E0 );
    }
    actor = &mainIface->actors[Map_FindActor( mainIface->script->vars[1].n )];
    actor->def->item = -1;
}

/*
================
Map_StartTiledBackdrop

Start handler: unless a record already runs handler 1, takes the first free record for handler n
and sets up both buffers' four sprites (160 x 128 each, a 2 x 2 tiling of the texture, grey 128)
and draw mode (as cdstg087's Map_StartTiledBackdrop)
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
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->y = 0;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x64 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 4; k++ ) {
                    sprt = &tiledBackdrops[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x64 );
                    sprt->clut = getClut( 0, 486 );
                    setUV0( sprt, 0, k / 2 * 128 );
                    setWH( sprt, 160, 128 );
                    setRGB0( sprt, 128, 128, 128 );
                }
                setStgDrawMode( &tiledBackdropModes[buf], 0, 1, getTPage( 0, 1, 704, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepTiledBackdrop

Step handler of Map_StartTiledBackdrop's record: unless a battle is on, places the four sprites at
the view's origin less 64 in y, in the colour of the map's tint (mapTint), and adds them and their
draw mode to the ordering table (as cdstg087's Map_StepTiledBackdrop)
================
*/
void Map_StepTiledBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     r;
    s32     g;
    s32     b;
    s32     k;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    r = mainIface->tint->r;
    g = mainIface->tint->g;
    b = mainIface->tint->b;
    for ( k = 0; k < 4; k++ ) {
        sprt = &tiledBackdrops[buf][k];
        setXY0( sprt, k % 2 * 160 + x, k / 2 * 128 - 64 + y );
        setRGB0( sprt, r, g, b );
        addPrim( ot, sprt );
    }
    addPrim( ot, &tiledBackdropModes[buf] );
}

/*
================
Map_ResetDrifter

A drifter of Map_StartDriftField starts over. Puts a record at a random point of the screen (in
16ths), with workF cleared, a random workH of -16..15, a random speed of 24..47 (workA) and a
random y of 8..22, even. The point goes in workC / workD
================
*/
void Map_ResetDrifter( progRec_t *rec )
{
    rec->workC = ( mainIface->rand() % 320 - 160 ) * 16;
    rec->workD = ( mainIface->rand() % 240 - 120 ) * 16;
    rec->workF = 0;
    rec->workH = mainIface->rand() % 32 - 16;
    rec->workA = mainIface->rand() % 24 + 24;
    rec->y = mainIface->rand() % 8 * 2 + 8;
}

/*
================
Map_StartDriftField

Start handler: unless a record already runs handler 2, gives the first 20 free records handler n
at a random point (Map_ResetDrifter), each with its own animation record (resource 400, entry 14)
(as cdstg044's Map_StartDriftField)
================
*/
void Map_StartDriftField( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 2 ) {
            return;
        }
    }
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 20 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            Map_ResetDrifter( rec );
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 14;
            rec->anim->pos.vy = -136;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepDriftField

Step handler of Map_StartDriftField's records: unless the debug view, a battle, a screen or the
menu is on (a record turned off is freed, but still drawn), places the animation at the record's
point, swaying by sin( workF ) / 256 in x, and moves it by (workH, y) against the player's step,
wrapping round the screen; the sway's angle goes on by workA (as cdstg044's Map_StepDriftField).
The point is workC / workD, in 16ths
================
*/
void Map_StepDriftField( progRec_t *rec )
{
    s32 dx;
    s32 dz;

    dx = mainIface->gameState->player->stepX * 16;
    dz = mainIface->gameState->player->stepZ * 16;
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
    }
    rec->anim->pos.vx = rec->workC / 16 - mainIface->rsin( rec->workF ) / 256;
    rec->anim->pos.vy = rec->workD / 16;
    rec->workC += rec->workH - dx;
    rec->workD += rec->y - dz;
    rec->workF += rec->workA;
    if ( rec->workC > 0xB00 ) {
        rec->workC = -0xB00;
    }
    if ( rec->workC < -0xB00 ) {
        rec->workC = 0xB00;
    }
    if ( rec->workD > 0x880 ) {
        rec->workD = -0x880;
    }
    if ( rec->workD < -0x880 ) {
        rec->workD = 0x880;
    }
}

/*
================
Map_StartGroupRisers

Start handler: clears groupX and sets groupY to -64, then starts up to 3 free records with
handler n: a delay in workH (1 for the first, then 16 more each plus 0..7 at random), the slot in
workB and workG, the count in workA and a random direction (0 or 1) in workE (as cdstg027's
Map_StartScreenRisers)
================
*/
void Map_StartGroupRisers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    groupX = 0;
    groupY = -64;
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workH = count * 16 + 1;
            if ( rec->workH != 1 ) {
                rec->workH += mainIface->rand() & 7;
            }
            rec->workB = i;
            rec->workG = i;
            rec->workE = mainIface->rand() & 1;
            rec->workA = count;
            count++;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepGroupRisers

Step handler of Map_StartGroupRisers' records: unless the debug view, a battle, a screen or the
menu is on, the first record (workA 0) moves the common place groupX, groupY against the player's
step. After the delay workH, takes animation record workG (resource 400, entry 13) at that place,
with a random speed in workC; then drifts it up and sideways (by workE) and against the player's
step, inside -192..192 x -152..152, and once the animation has played its entry to the end (or is
stopped) waits again (workH 1, no animation) while script variable 0 is 0, else ends (as
cdstg027's Map_StepScreenRisers). The sideways way gone is workF, in 1/32; the slot in workB is
not read
================
*/
void Map_StepGroupRisers( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->workA == 0 ) {
        groupX -= mainIface->gameState->player->stepX;
        groupY -= mainIface->gameState->player->stepZ;
    }
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            rec->anim = &mapRecAnims[rec->workG];
            rec->anim->flags = 0x1200;
            rec->anim->resId = 400;
            rec->anim->entry = 13;
            rec->anim->pos.vx = groupX;
            rec->anim->pos.vy = groupY;
            rec->anim->pos.vz = 0;
            rec->anim->depth = 1;
            rec->workC = mainIface->rand() & 0x1F;
            rec->workF = 0;
        }
    } else {
        rec->workF += rec->workC;
        if ( rec->workE != 0 ) {
            rec->anim->pos.vx += rec->workF >> 5;
        } else {
            rec->anim->pos.vx -= rec->workF >> 5;
        }
        rec->workF &= 0x1F;
        rec->anim->pos.vy--;
        rec->anim->pos.vx -= mainIface->gameState->player->stepX;
        rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
        if ( rec->anim->pos.vx < -192 ) {
            rec->anim->pos.vx = -192;
        }
        if ( rec->anim->pos.vx > 192 ) {
            rec->anim->pos.vx = 192;
        }
        if ( rec->anim->pos.vy < -152 ) {
            rec->anim->pos.vy = -152;
        }
        if ( rec->anim->pos.vy > 152 ) {
            rec->anim->pos.vy = 152;
        }
        anim = rec->anim;
        entry = &anim->entries[anim->entry];
        if ( anim->hold == 0x8000 || ( anim->hold == 1 && anim->frame + 1 == entry->count ) ) {
            if ( mainIface->script->vars[0].n == 0 ) {
                rec->workH = 1;
                rec->anim = NULL;
                return;
            }
            rec->id = 0;
        }
    }
}

/*
================
Map_StartScreenBurst

A burst of eight out from above the middle of the screen. Start handler: takes the first eight
free records for handler n, each at (0, -64) with a random angle workH (0..4095), its number in
workE, workC and workD cleared, and its own animation record (resource 400, entry 13) there
================
*/
void Map_StartScreenBurst( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workA = 0;
            rec->y = -64;
            rec->workH = mainIface->rand() & 0xFFF;
            rec->workE = count;
            rec->workC = 0;
            rec->workD = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1200;
            rec->anim->resId = 400;
            rec->anim->entry = 13;
            rec->anim->pos.vx = rec->workA;
            rec->anim->pos.vy = rec->y;
            count++;
            rec->anim->pos.vz = 0;
            rec->anim->depth = 1;
        }
    }
}

/*
================
Map_StepScreenBurst

Step handler of Map_StartScreenBurst's records: unless the debug view, a battle, a screen or the
menu is on, the animation moves out from its record's place along the angle workH (the offsets
workC, workD grow by cos and sin / 2048), and the record ends once the animation has played its
entry to the end (or is stopped). The point it starts from is workA / y
================
*/
void Map_StepScreenBurst( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->workC += mainIface->rcos( rec->workH ) / 2048;
    rec->workD += mainIface->rsin( rec->workH ) / 2048;
    rec->anim->pos.vx = rec->workC + rec->workA;
    rec->anim->pos.vy = rec->workD + rec->y;
    anim = rec->anim;
    entry = &anim->entries[anim->entry];
    if ( anim->hold == 0x8000 || ( anim->hold == 1 && anim->frame + 1 == entry->count ) ) {
        rec->id = 0;
    }
}

/*
================
Map_StartKnockBack

Takes the first free record for effect n, without an animation (Map_StepKnockBack)
================
*/
void Map_StartKnockBack( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepKnockBack

Asks main to knock the leader back (MAPREQ_KNOCK_BACK) and ends at once
================
*/
void Map_StepKnockBack( progRec_t *rec )
{
    mainIface->requests = MAPREQ_KNOCK_BACK;
    rec->id = 0;
}

/*
================
Map_SpawnOneShot

Gives the first free record handler 7, with workB cleared and its own animation record
(resource 400, mode 2, entry 21) at pos, 16 up (as cdstg083's Map_StartLoneRiser). pos is an
SVECTOR by value (x and y read): Map_StepSinkers passes an animation's unk_26
================
*/
void Map_SpawnOneShot( SVECTOR pos )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = 7;
            rec->workB = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 2;
            rec->anim->resId = 400;
            rec->anim->entry = 21;
            rec->anim->pos.vx = pos.vx;
            rec->anim->pos.vy = pos.vy - 16;
            rec->anim->pos.vz = 0;
            return;
        }
    }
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
Map_StepOneShot

Step handler: ends the record after 41 frames. workB counts the frames
================
*/
void Map_StepOneShot( progRec_t *rec )
{
    if ( ++rec->workB > 40 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartSinkers

Three that sink down the screen, one after the other, each leaving short animations
(Map_SpawnOneShot). Start handler: gives the first three free records handler n, with workA
cleared, their workB from sinkerDelays, and their own animation record (resource 400, entry 20) at
x sinkerXs (from the left edge) and y -152 (as cdstg074's Map_StartFloaters)
================
*/
void Map_StartSinkers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workB = sinkerDelays[count];
            rec->workA = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 3;
            rec->anim->resId = 400;
            rec->anim->entry = 20;
            rec->anim->pos.vx = sinkerXs[count] - 160;
            rec->anim->pos.vy = -152;
            rec->anim->pos.vz = 0;
            count++;
        }
    }
}

/*
================
Map_StepSinkers

Step handler: while the delay workB runs, counts it down (the map's sound 3 at its end); then the
animation sinks 4 a frame, every 6th frame Map_SpawnOneShot starts one more at its position, and
the record ends below y 152
================
*/
void Map_StepSinkers( progRec_t *rec )
{
    if ( rec->workB != 0 ) {
        if ( --rec->workB == 0 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x3;
        }
        return;
    }
    rec->anim->pos.vy += 4;
    if ( rec->workA % 6 == 0 ) {
        Map_SpawnOneShot( rec->anim->pos );
    }
    rec->workA++;
    if ( rec->anim->pos.vy > 152 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[7] = {
    { Map_StartTiledBackdrop, Map_StepTiledBackdrop },
    { Map_StartDriftField, Map_StepDriftField },
    { Map_StartGroupRisers, Map_StepGroupRisers },
    { Map_StartScreenBurst, Map_StepScreenBurst },
    { Map_StartKnockBack, Map_StepKnockBack },
    { Map_StartSinkers, Map_StepSinkers },
    { NULL, Map_StepOneShot },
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

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F040);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F088);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F08C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F22C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F230);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F234);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F328);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F32C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F460);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014F464);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014FCE8);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_8014FCEC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151E64);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151E68);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151E6C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151E70);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151ECC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151ED0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151F0C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151F1C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151F28);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151F34);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151F58);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151F7C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151F90);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151FA4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151FB8);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151FC4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151FD0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151FDC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80151FF0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80152004);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80152008);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80152020);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/map_041_mount_zenom", D_80152024);
