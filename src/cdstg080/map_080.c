// map_080.c -- the program of map 80 (nameless: an event after the Ghost Ship); BIN\CDSTG.BIN entry
// 80. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x50C4 of the program, formerly 50C4.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg080/map_080.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F040);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F088);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F08C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F21C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F220);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F344);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F348);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F444);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F448);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8014F45C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_80150180);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_80150184);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_80150188);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_8015018C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_801501D0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_801501D4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_801501D8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_801501E8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/map_080", D_801501EC);

/*
================
Map_StartBand

Start handler: takes the first free record for handler n and sets up both buffers' sprite (a 320 x
96 band), its draw mode and two texture windows: the band's 64 x 128 tile, and the whole page
again after it; the wave phase bandPhase starts at 0 (as cdstg098's Map_StartBand)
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
            bandPhase = 0;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &bands[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 16, 480 );
                setUV0( sprt, 0, 128 );
                setWH( sprt, 320, 96 );
                setStgDrawMode( &bandModes[buf], 0, 1, getTPage( 0, 1, 320, 0 ) );
                setStgTexWindow( &bandWindows[buf][0], &tw[0] );
                setStgTexWindow( &bandWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
Map_StepBand

Step handler of Map_StartBand's record: a record turned off (id < 0) is freed; else adds the band
to entry 1 of the third ordering table, inside its texture window and draw mode, 172 lines below
the view's origin and bobbing by the cosine of the wave phase bandPhase (/ 1024 while script
variable 0 is 0, else / 512), and moves the phase on by 32 (mod 4096; as cdstg098's Map_StepBand)
================
*/
void Map_StepBand( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     dy;

    ot = &arg->ot[2][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( mainIface->script->vars[0].n == 0 ) {
        dy = mainIface->rcos( bandPhase ) / 1024 + 172;
    } else {
        dy = mainIface->rcos( bandPhase ) / 512 + 172;
    }
    addPrim( ot, &bandWindows[buf][1] );
    sprt = &bands[buf];
    setXY0( sprt, x, dy + y );
    addPrim( ot, sprt );
    addPrim( ot, &bandModes[buf] );
    addPrim( ot, &bandWindows[buf][0] );
    bandPhase = ( bandPhase + 32 ) & 0xFFF;
}

/*
================
Map_StartLineWave

The screen as 240 lines, the even and the odd ones waving apart. Start handler: takes the first
free record for handler n, without an animation, with workA 0 and y 0x800, and sets up both
buffers' 240 one-line sprites (224 wide, each on its own texture line, semi-transparent mode 3,
unshaded) and their draw mode
================
*/
void Map_StartLineWave( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             line;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            rec->y = 0x800;
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                for ( line = 0; line < 240; line++ ) {
                    sprt = &lineWaveSprites[buf][line];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x67 );
                    sprt->clut = getClut( 0, 483 );
                    setUV0( sprt, 0, line );
                    setWH( sprt, 224, 1 );
                }
                setStgDrawMode( &lineWaveModes[buf], 0, 1, getTPage( 0, 3, 512, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepLineWave

Step handler of Map_StartLineWave's record: unless a battle, a screen or the menu is on, the
buffer's 240 line sprites and their draw mode into entry 1 of the fourth ordering table, each line
shifted by 48 - its cosine / 32: the even lines by the phase workA, the odd ones by y, both
moving on by 0x80 a line; the phases move on by 4 a frame. A record with a negative id ends
================
*/
void Map_StepLineWave( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     even;
    s32     odd;
    s32     dx;
    s32     line;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    even = rec->workA;
    odd = rec->y;
    for ( line = 0; line < 240; line++ ) {
        sprt = &lineWaveSprites[buf][line];
        if ( !( line & 1 ) ) {
            dx = 48 - mainIface->rcos( even ) / 32;
        } else {
            dx = 48 - mainIface->rcos( odd ) / 32;
        }
        even = ( even + 0x80 ) & 0xFFF;
        odd = ( odd + 0x80 ) & 0xFFF;
        setXY0( sprt, dx + x, line + y );
        addPrim( ot, sprt );
    }
    addPrim( ot, &lineWaveModes[buf] );
    rec->workA = ( rec->workA + 4 ) & 0xFFF;
    rec->y = ( rec->y + 4 ) & 0xFFF;
}

/*
================
Map_StartRowAnims

Five animations in a row that play again and again, with a sound. Start handler: takes the first
five free records for handler n, each with a random delay of 0..31 frames (workB) and its own
animation record (resource 400, entry 5, mode 2, full colour), 16 apart in a row at the top left
of the map on the screen
================
*/
void Map_StartRowAnims( s32 n )
{
    progRec_t   *rec;
    fldLayer_t      *layer;
    s32             count;
    s32             i;

    layer = mainIface->layers[0];
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 5 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workB = mainIface->rand() % 32;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x100A;
            rec->anim->depth = 2;
            rec->anim->resId = 400;
            rec->anim->entry = 5;
            rec->anim->r = rec->anim->g = rec->anim->b = 0x80;
            rec->anim->pos.vx = count * 16 - layer->scrollX - 32;
            rec->anim->pos.vy = 32 - layer->scrollY;
            count++;
            rec->anim->pos.vz = 0;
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
Map_StepRowAnims

Step handler of Map_StartRowAnims's records: unless the debug view, a battle, a screen or the menu
is on, the delay workB counts down; at 0 the animation starts entry 3, workB goes to -1 and
requests the map's sound 0. After that, each time the animation has played, it starts again and
plays the sound again. A record with a negative id ends
================
*/
void Map_StepRowAnims( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workB != 0 ) {
        if ( rec->workB > 0 ) {
            rec->workB--;
        }
    } else {
        rec->anim->entry = 3;
        rec->anim->frame = -1;
        rec->anim->hold = 0;
        rec->workB = -1;
        mainIface->requests = MAPREQ_SOUND | SND_MAP;
    }
    if ( rec->workB == -1 && Map_IsAnimDone( rec ) ) {
        rec->anim->frame = -1;
        rec->anim->hold = 0;
        mainIface->requests = MAPREQ_SOUND | SND_MAP;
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
Map_StartActorBob

Ten actors bob up and down on the wave of Map_StartBand. Start handler: takes the first ten free
records for handler n, without an animation, one per actor kind 4..13 (workB), each at the place
of the first actor of its kind (workA, y)
================
*/
void Map_StartActorBob( s32 n )
{
    progRec_t   *rec;
    s32             actor;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 10 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = count + 4;
            actor = Map_FindActor( count + 4 );
            rec->workA = mainIface->actors[actor].body.x;
            rec->y = mainIface->actors[actor].body.z;
            count++;
        }
    }
}

/*
================
Map_StepActorBob

Step handler of Map_StartActorBob's records: the actor of the record's kind bobs in z about its
place by the cosine of the wave phase bandPhase, / 1024 while script variable 0 is 0, else / 512
================
*/
void Map_StepActorBob( progRec_t *rec )
{
    s32 actor;

    actor = Map_FindActor( rec->workB );
    if ( mainIface->script->vars[0].n == 0 ) {
        mainIface->actors[actor].body.z =
            rec->y + mainIface->rcos( bandPhase ) / 1024;
    } else {
        mainIface->actors[actor].body.z =
            rec->y + mainIface->rcos( bandPhase ) / 512;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartBand, Map_StepBand },
    { Map_StartLineWave, Map_StepLineWave },
    { Map_StartRowAnims, Map_StepRowAnims },
    { Map_StartActorBob, Map_StepActorBob },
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
