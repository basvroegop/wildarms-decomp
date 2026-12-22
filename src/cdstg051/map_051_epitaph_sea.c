// map_051_epitaph_sea.c -- the program of map 51, Epitaph Sea; BIN\CDSTG.BIN entry 51. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0xCCB8 of the program, formerly CCB8.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg051/map_051_epitaph_sea.h"

/*
================
Map_IsNameRight

1 when the string of script variable 0 is the one rightName points at ("Metal Bird"), else 0
================
*/
s32 Map_IsNameRight( void )
{
    char    *a;
    char    *b;
    s32     len;
    s32     i;

    // RULE-EXCEPTION: R30, i is the first string's length as well: retail keeps both in one
    // register, and a length of its own moves it
    a = mainIface->script->vars[0].str;
    i = 0;
    while ( *a++ != '\0' ) {
        i++;
    }
    b = rightName;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = mainIface->script->vars[0].str;
    b = rightName;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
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
Map_ReleaseActors

Every actor of kind 0x32: is let go (held 0)
================
*/
void Map_ReleaseActors( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x32 ) {
            mainIface->actors[i].held = 0;
        }
    }
}

/*
================
Map_StartStillBackdrop

A picture that stands still behind the map. Start handler: unless a record already runs handler 1,
takes the first free record for handler n, without an animation and with y cleared, and sets
up both buffers' sprite (320 x 176, semi-transparent), its draw mode and two semi-transparent
quads on the texture's band below it (160 x 64 texels)
================
*/
void Map_StartStillBackdrop( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    POLY_FT4        *poly;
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
            // RULE-EXCEPTION: R31, setSprt / setPolyFT4 and setSemiTrans store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 or 9 and no
            // link, and code 0x65 or 0x2D once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &stillBackdrops[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 16, 488 );
                setUV0( sprt, 0, 0 );
                setWH( sprt, 320, 176 );
                setStgDrawMode( &stillBackdropModes[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
                for ( k = 0; k < 2; k++ ) {
                    poly = &stillBackdropQuads[buf][k];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 832, 0 );
                    poly->clut = getClut( 16, 488 );
                    setUV4( poly, 0, 176, 160, 176, 0, 240, 160, 240 );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepStillBackdrop

Step handler of Map_StartStillBackdrop's record: unless a battle is on, the buffer's sprite at the
view's origin, its draw mode and the two quads on the band below it (176..240; the second one
mirrored, on the right half) into entry 511 of the first ordering table
================
*/
void Map_StepStillBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    POLY_FT4    *poly;
    s32         x;
    s32         y;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    sprt = &stillBackdrops[buf];
    setXY0( sprt, x, y );
    addPrim( ot, sprt );
    addPrim( ot, &stillBackdropModes[buf] );
    poly = &stillBackdropQuads[buf][0];
    setXY4( poly, x, y + 176, x + 160, y + 176, x, y + 240, x + 160, y + 240 );
    addPrim( ot, poly );
    poly = &stillBackdropQuads[buf][1];
    setXY4( poly, x + 320, y + 176, x + 159, y + 176, x + 320, y + 240, x + 159, y + 240 );
    addPrim( ot, poly );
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
Map_StartSparkSource

Start handler: takes the first free record for handler n, without an animation and with workB
cleared, at the place of the actor of the kind in script variable 0, 32 up in z
================
*/
void Map_StartSparkSource( s32 n )
{
    progRec_t   *rec;
    s32             actor;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = Map_FindActor( mainIface->script->vars[0].n );
            rec->workA = mainIface->actors[actor].body.x;
            rec->y = mainIface->actors[actor].body.z - 32;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepSparkSource

Step handler of Map_StartSparkSource's record: every 12 frames (workB) takes the first free record
for handler 4 as a spark at a random spot within 32 of the record's place, with its own animation
record (resource 400, entry 36 or 37) there on the screen. A record with a negative id ends. The
place is workA / y
================
*/
void Map_StepSparkSource( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workB % 12 == 0 ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 4;
                spark->workA = rec->workA - ( 32 - mainIface->rand() % 64 );
                spark->y = rec->y - ( 32 - mainIface->rand() % 64 );
                spark->workB = 0;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 0;
                spark->anim->resId = 400;
                spark->anim->entry = ( mainIface->rand() & 1 ) + 36;
                spark->anim->pos.vx = spark->workA - mainIface->layers[0]->scrollX - 160;
                spark->anim->pos.vy = spark->y - mainIface->layers[0]->scrollY - 120;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->workB++;
}

/*
================
Map_StepSpark

Step handler: y down by one per frame; the animation's offsets are (workA, y) less layer
record 0's scrollX / scrollY and the half screen (160, 120); the record goes off after 40 frames
================
*/
void Map_StepSpark( progRec_t *rec )
{
    rec->y--;
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 40 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartStillBackdrop, Map_StepStillBackdrop },
    { Map_StartKnockBack, Map_StepKnockBack },
    { Map_StartSparkSource, Map_StepSparkSource },
    { NULL, Map_StepSpark },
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

/*
================
Map_SetPushSound

For a script: a pushing floor sounds with the map's sound 1
================
*/
void Map_SetPushSound( void )
{
    mainIface->requests = MAPREQ_PUSH_SOUND | SND_MAP | 0x1;
}

/*
================
Map_ClearPushSound

For a script: a pushing floor makes no sound any more
================
*/
void Map_ClearPushSound( void )
{
    mainIface->requests = MAPREQ_PUSH_SOUND;
}

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F040);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F088);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F08C);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F444);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F448);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F574);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014F578);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014FB3C);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014FB40);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8014FBE4);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801514F4);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801524B0);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801524B4);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801524B8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801524BC);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801524F8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801524FC);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_80152524);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_80152534);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_80152560);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_8015259C);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801525B8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801525BC);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801525D8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/map_051_epitaph_sea", D_801525DC);
