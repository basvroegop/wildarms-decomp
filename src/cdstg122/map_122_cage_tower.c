// map_122_cage_tower.c -- the program of map 122, Cage Tower; BIN\CDSTG.BIN entry 122. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0x9E20 of the program, formerly 9E20.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg122/map_122_cage_tower.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F040);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F088);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F08C);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F260);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F264);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F268);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F35C);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F360);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F494);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014F498);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014FC68);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8014FC6C);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152358);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8015235C);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152360);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152364);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801523D8);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801523DC);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152420);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152430);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152440);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152450);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152460);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152470);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152480);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8015248C);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152498);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801524A8);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801524B4);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801524C0);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801524CC);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801524D8);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801524E4);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_801524F0);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152500);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152510);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152514);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_8015252C);

INCLUDE_RODATA("asm/cdstg122/nonmatchings/map_122_cage_tower", D_80152530);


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
Map_StartTiledScroll

Start handler: unless a record already runs handler 1, takes the first free record for handler n
(its scroll y at 0) and sets up both buffers' screen sprite, its draw mode and two texture
windows (a 128 x 128 tile, then the whole page again)

The running test counts in a local of its own (j): retail keeps that counter in another
register than the take loop's i
================
*/
void Map_StartTiledScroll( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;

    rec = mapRecs;
    for ( j = 0; j < 32; j++, rec++ ) {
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
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &tiledScrolls[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 486 );
                setWH( sprt, 320, 242 );
                setStgDrawMode( &tiledScrollModes[buf], 0, 1, getTPage( 0, 1, 704, 0 ) );
                setStgTexWindow( &tiledScrollWindows[buf][0], &tw[0] );
                setStgTexWindow( &tiledScrollWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
Map_StepTiledScroll

Step handler: unless a battle is on, adds the screen sprite (its texture's v the record's scroll
y / 16, mod 256, on even lines) inside its texture window and draw mode to entry 511 of the
first ordering table; the scroll follows the player's step in z (8 per step) unless the menu is on
================
*/
void Map_StepTiledScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     v;

    ot = arg->ot[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    v = rec->y / 16 % 256;
    addPrim( &ot[511], &tiledScrollWindows[buf][1] );
    sprt = &tiledScrolls[buf];
    setXY0( sprt, x, y - ( v & 1 ) );
    setUV0( sprt, 0, v & 0xFE );
    addPrim( &ot[511], sprt );
    addPrim( &ot[511], &tiledScrollModes[buf] );
    addPrim( &ot[511], &tiledScrollWindows[buf][0] );
    if ( !( mainIface->runFlags & RUNF_MENU ) ) {
        rec->y += mainIface->gameState->player->stepZ * 8;
    }
}

/*
================
Map_IsLeaderShown

1 while the party leader is on the screen and does not fall, else 0
================
*/
s32 Map_IsLeaderShown( void )
{
    return ( mainIface->gameState->leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) )
           == BODYF_IN_VIEW;
}

/*
================
Map_ActorCrumblingFloor

Behaviour of an actor (main's Fld_UpdateActors runs the program with it): state 0 waits for the
party leader (Map_IsLeaderShown) inside its extent; state 1 waits 32 frames; state 2 shakes it
about its place for 32 frames (floorShakes), then makes it fall (state 8, scale 1, grey 128,
its altAnim) and requests the map's sound 3
================
*/
void Map_ActorCrumblingFloor( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    switch ( actor->stage ) {
    case 0:
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !Map_IsLeaderShown() ) {
            return;
        }
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
        if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
            actor->timer = 1;
            actor->stage++;
            return;
        }
        break;
    case 1:
        if ( --actor->timer == 0 ) {
            actor->timer = 32;
            actor->stage++;
            actor->body.fracX = actor->body.x;
            actor->body.fracZ = actor->body.z;
            return;
        }
        break;
    case 2:
        if ( --actor->timer == 0 ) {
            actor->state = 8;
            actor->fallScaleX = 0x1000;
            actor->fallScaleY = 0x1000;
            actor->timer = 60;
            actor->anim.r = actor->anim.g = actor->anim.b = 0x80;
            actor->fallBehind = 0;
            actor->body.flags |= BODYF_FADE_OUT_BLEND | BODYF_FALLING;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->altAnim / 100 + 400;
            actor->anim.entry = actor->def->altAnim % 100;
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x3;
            return;
        }
        actor->body.x = actor->body.fracX + floorShakes[32 - actor->timer];
        break;
    }
}

/*
================
Map_PlaceDrifter

Puts a record at a random point of the screen (in 16ths) with a random speed of 64..126. The point
goes in workC / workD, the speed in workA
================
*/
void Map_PlaceDrifter( progRec_t *rec )
{
    rec->workC = ( mainIface->rand() % 320 - 160 ) * 16;
    rec->workD = ( mainIface->rand() % 240 - 120 ) * 16;
    rec->workA = mainIface->rand() % 32 * 2 + 64;
}

/*
================
Map_StartDriftField

Start handler: unless a record already runs handler 3, gives the first 15 free records handler n
at a random point (Map_PlaceDrifter), each with its own animation record (resource 400, entry 10)
================
*/
void Map_StartDriftField( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 3 ) {
            return;
        }
    }
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 15 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            Map_PlaceDrifter( rec );
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 3;
            rec->anim->resId = 400;
            rec->anim->entry = 10;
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
point and moves it left by its speed against the player's step, wrapping round the screen. The
point is workC / workD, in 16ths, the speed workA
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
    rec->anim->pos.vx = rec->workC / 16;
    rec->anim->pos.vy = rec->workD / 16;
    rec->workC -= rec->workA - dx;
    rec->workD += rec->workA - dz;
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

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[3] = {
    { Map_StartTiledScroll, Map_StepTiledScroll },
    { NULL, Map_ActorCrumblingFloor },
    { Map_StartDriftField, Map_StepDriftField },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for; n < 0 runs behaviour -n for the actor argv
points to
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc < 0 ) {
        mapHandlers[-argc - 1].step( -argc, argv );
    } else if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}
