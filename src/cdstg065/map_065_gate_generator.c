// map_065_gate_generator.c -- the program of map 65, Gate Generator; BIN\CDSTG.BIN entry 65.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xA800 of the program, formerly A800.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg065/map_065_gate_generator.h"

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
Map_ProjectActors

For a script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 |
variable 2, and lets the GTE project them (animation flag 2)
================
*/
void Map_ProjectActors( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = mainIface->script->vars[0].n;
    kind = mainIface->script->vars[1].n;
    lo = mainIface->script->vars[2].n;
    hi = mainIface->script->vars[3].n;
    for ( i = 0; i < n; i++ ) {
        id = Map_FindActor( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags |= 2;
    }
}

/*
================
Map_FlattenActors

For a script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 |
variable 2, and draws them flat again (animation flag 2 off; see Map_ProjectActors)
================
*/
void Map_FlattenActors( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = mainIface->script->vars[0].n;
    kind = mainIface->script->vars[1].n;
    lo = mainIface->script->vars[2].n;
    hi = mainIface->script->vars[3].n;
    for ( i = 0; i < n; i++ ) {
        id = Map_FindActor( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags &= ~2;
    }
}

/*
================
Map_PutActorsOnLayer1

Every actor of kind 0x6E: body.layer to 1
================
*/
void Map_PutActorsOnLayer1( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x6E ) {
            mainIface->actors[i].body.layer = 1;
        }
    }
}

/*
================
Map_PutActorsOnLayer0

Every actor of kind 0x6E: body.layer to 0
================
*/
void Map_PutActorsOnLayer0( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x6E ) {
            mainIface->actors[i].body.layer = 0;
        }
    }
}

/*
================
Map_SetHurtSound

For a script: a hurting floor sounds with the map's sound 9
================
*/
void Map_SetHurtSound( void )
{
    mainIface->requests = MAPREQ_HURT_SOUND | SND_MAP | 0x9;
}

/*
================
Map_StartColourBackdrop

Start handler: takes the first free record for handler n, with workA and the three colour phases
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
            rec->workA = 0;
            colourPhase1 = 0;
            colourPhase2 = 0;
            colourPhase3 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &colourBackdrops[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &colourBackdropModes[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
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
three colour phases, scaled by the record's fade-in workA (up by 8 a frame to 0x400; cdstg084's
Map_StepColourBackdrop without its colour offsets)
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
    poly = &colourBackdrops[buf];
    fade = rec->workA;
    blue = mainIface->rsin( fade ) * 100 / 4096 * mainIface->rsin( colourPhase1 ) / 4096;
    red0 = mainIface->rsin( fade ) * 70 / 4096 * mainIface->rsin( colourPhase2 ) / 4096;
    red1 = mainIface->rsin( fade ) * 45 / 4096 * mainIface->rsin( colourPhase3 ) / 4096;
    setRGB0( poly, red0, 0, blue );
    setRGB1( poly, red1, 0, blue );
    setRGB2( poly, red1, 0, blue );
    setRGB3( poly, red0, 0, blue );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    colourPhase1 = ( colourPhase1 + 16 ) & 0x7FF;
    colourPhase2 = ( colourPhase2 + 24 ) & 0x7FF;
    colourPhase3 = ( colourPhase3 + 24 ) & 0x7FF;
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &colourBackdropModes[buf] );
    if ( rec->workA != 0x400 ) {
        rec->workA += 8;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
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

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F040);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F088);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F08C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F2E0);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F2E4);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F2E8);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F2EC);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F2F0);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F42C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014F430);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014FC48);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014FC4C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014FE44);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8014FE48);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_801510A8);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8015245C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_80152460);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_80152464);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_80152468);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_801524BC);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_801524C0);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_80152518);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_80152528);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8015253C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8015254C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_80152658);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_8015265C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_80152674);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/map_065_gate_generator", D_80152678);
