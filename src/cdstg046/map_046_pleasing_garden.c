// map_046_pleasing_garden.c -- the program of map 46, Pleasing Garden; BIN\CDSTG.BIN entry 46.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x9B60 of the program, formerly 9B60.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg046/map_046_pleasing_garden.h"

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
Map_SetStepSound

For a script: the leader's steps sound with the map's sound 1
================
*/
void Map_SetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x1;
}

/*
================
Map_ResetStepSound

For a script: the leader's steps sound as usual again
================
*/
void Map_ResetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND;
}

/*
================
Map_StartFloatScreen

A screen-sized texture and four large sprites float past behind the map. Start handler: unless a
record already runs handler 1, turns off every record of handler 4 and takes the first free record
for handler n (workA, y cleared); sets up both buffers' screen sprite (322 x 242, unshaded)
and its draw mode, and four semi-transparent 144 x 112 sprites (their places floatSpots scaled by
16, every other one from v 112) and theirs (as cdstg062's Map_StartFloatLayers)
================
*/
void Map_StartFloatScreen( s32 n )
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
        if ( rec->id == 4 ) {
            rec->id = 0;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            rec->y = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then the code
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &floatScreens[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 0, 488 );
                setWH( sprt, 322, 242 );
                setRGB0( sprt, 0x80, 0x80, 0x80 );
                setStgDrawMode( &floatScreenModes[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
                for ( k = 0; k < 4; k++ ) {
                    floatSpots[k][2] = floatSpots[k][0] * 16;
                    floatSpots[k][3] = floatSpots[k][1] * 16;
                    sprt = &floatSprites[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x66 );
                    sprt->clut = getClut( 0, 489 );
                    setUV0( sprt, 0, ( k & 1 ) * 112 );
                    setWH( sprt, 144, 112 );
                    setRGB0( sprt, 0x80, 0x80, 0x80 );
                }
                setStgDrawMode( &floatSpriteModes[buf], 0, 1, getTPage( 0, 1, 896, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepFloatScreen

Step handler of Map_StartFloatScreen's record: unless a battle is on, adds the four sprites (at
their places floatSpots, in 16ths, less (144, 112) from the view's origin), their draw mode, the
screen sprite (its texture at the scroll workA, y / 16 mod 256, as Map_StepScrollScreen) and
its draw mode to entry 511 of the first ordering table, all in the map's tint (mapTint); unless
the menu is on, the places move against the player's step (times 16, plus 8) and wrap around at
0x1D00 by 0x1600, and the scroll with it (plus 4)
================
*/
void Map_StepFloatScreen( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     r;
    s32     g;
    s32     b;
    s32     k;
    u_long  u;      // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long  v;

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
        sprt = &floatSprites[buf][k];
        setXY0( sprt, floatSpots[k][2] / 16 - 144 + x, floatSpots[k][3] / 16 - 112 + y );
        setRGB0( sprt, r, g, b );
        addPrim( ot, sprt );
        if ( !( mainIface->runFlags & RUNF_MENU ) ) {
            floatSpots[k][2] = floatSpots[k][2] - 8 - mainIface->gameState->player->stepX * 16;
            floatSpots[k][3] = floatSpots[k][3] - 8 - mainIface->gameState->player->stepZ * 16;
            if ( floatSpots[k][2] > 0x1D00 ) {
                floatSpots[k][2] -= 0x1D00;
            }
            if ( floatSpots[k][2] < 0 ) {
                floatSpots[k][2] += 0x1D00;
            }
            if ( floatSpots[k][3] > 0x1600 ) {
                floatSpots[k][3] -= 0x1600;
            }
            if ( floatSpots[k][3] < 0 ) {
                floatSpots[k][3] += 0x1600;
            }
        }
    }
    addPrim( ot, &floatSpriteModes[buf] );
    u = rec->workA / 16 % 256;
    v = rec->y / 16 % 256;
    sprt = &floatScreens[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    setRGB0( sprt, r, g, b );
    addPrim( ot, sprt );
    addPrim( ot, &floatScreenModes[buf] );
    if ( mainIface->runFlags & RUNF_MENU ) {
        return;
    }
    rec->workA += mainIface->gameState->player->stepX * 16 + 4;
    rec->y += mainIface->gameState->player->stepZ * 16 + 4;
}

/*
================
Map_StartLastSeenAnim

What Map_ActorRoute's actor leaves on the screen where it was last seen. Start handler: takes the
first free record for handler n, with its own animation record (resource 400, entry 13) at the
place the actor behaviour Map_ActorRoute last saw its actor at (lastSeenX, lastSeenY), workF
cleared and workG at 60 (as cdstg073's Map_StartCentreAnim)
================
*/
void Map_StartLastSeenAnim( s32 n )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 0;
            rec->anim->resId = 400;
            rec->anim->entry = 13;
            rec->anim->pos.vx = lastSeenX;
            rec->anim->pos.vy = lastSeenY;
            rec->anim->pos.vz = 0;
            rec->workF = 0;
            rec->workG = 60;
            return;
        }
    }
}

/*
================
Map_StepLastSeenAnim

Step handler of Map_StartLastSeenAnim's record: unless the debug view, a battle, a screen or the
menu is on, the animation moves against the player's step; state 0 plays entry 13, state 1 entry
15 after 30 frames, and the record ends 30 frames later (or when turned off)
================
*/
void Map_StepLastSeenAnim( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    rec->anim->pos.vx -= mainIface->gameState->player->stepX;
    rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
    switch ( rec->workF ) {
    case 0:
        rec->workF++;
        rec->workG = 30;
        rec->anim->flags |= 0x1000;
        rec->anim->resId = 400;
        rec->anim->entry = 13;
        break;
    case 1:
        if ( --rec->workG == 0 ) {
            rec->workG = 30;
            rec->workF++;
            rec->anim->flags |= 0x1000;
            rec->anim->resId = 400;
            rec->anim->entry = 15;
        }
        break;
    case 2:
        if ( --rec->workG == 0 ) {
            rec->id = 0;
        }
        break;
    }
}

/*
================
Map_IsActorAnimDone

1 once the actor's animation has played its entry to the end, or is stopped; else 0
================
*/
s32 Map_IsActorAnimDone( fldActor_t *actor )
{
    fldAnimEntry_t *entry;
    s32 done;

    done = 0;
    entry = &actor->anim.entries[actor->anim.entry];
    if ( ( actor->anim.hold == 0 && actor->anim.frame + 1 >= entry->count )
         || actor->anim.hold == 0x8000 ) {
        done = 1;
    }
    return done;
}

INCLUDE_ASM("asm/cdstg046/nonmatchings/map_046_pleasing_garden", Map_ActorRoute);

#ifdef NON_MATCHING
/*
================
Map_ActorRoute

Actor behaviour: the actor walks one of eight routes (routes, picked at random) leg by leg,
swaying about its path while a leg has no step, and spawns Map_StartLastSeenAnim's record now and
then; states 100..103 (when scriptBlock's mapVars30[16] is 1) stop it, play entries 18..20 and
clear it again

Parked (2026-12-02), 2 places off: retail loads mainIface at the top, before the state test,
and uses it only for the first rsin (only a single-use local gives that; the permuter's best
state is the same local), and the registers of rand() % 8 and the route's start (x, z) in state 0
Lane 144: (1) the early load is what CSE leaves of a read of mainIface before the test whose own
result is dead: an unused local initialised from one of its members (scriptBlock_t *script =
mainIface->script;) gives the same code as the single-use local (498 words, residue 103); which
read the source had there is not shown by the bytes, so neither is taken. (2) State 0 is the order
of two quantities of local-alloc: the remainder with the index (10 references over 6 insns) and
the index times 30 (7 over 4). This build gives the remainder $v0 first, so the copy of rand()'s
value moves to $v1; retail gives the product $v0 first, which needs an eighth reference to it (or
three fewer to the remainder). An int local for the index (routes[k]) is 12 words off with every
later register right, but loses retail's andi 0xFF; a route pointer puts the address in a register
(18); 168 forms of the index's type, its assignment and the store's place: none exact
================
*/
void Map_ActorRoute( s32 n, fldActor_t *actor )
{
    lastSeenX = actor->anim.pos.vx;
    lastSeenY = actor->anim.pos.vy;
    if ( actor->stage < 100 ) {
        if ( actor->stage == 2 ) {
            routeSway += 0x60;
        }
        if ( routeStepX ) {
            routeOffsetX += routeStepX;
        } else {
            routeOffsetX = mainIface->rsin( routeSway ) * 3 / 4096;
        }
        if ( routeStepZ ) {
            routeOffsetZ += routeStepZ;
        } else {
            routeOffsetZ = mainIface->rsin( routeSway ) * 3 / 4096;
        }
        actor->body.x = routeStartX + routeOffsetX;
        actor->body.z = routeStartZ + routeOffsetZ;
        if ( mainIface->script->mapVars30[16] == 1 ) {
            actor->stage = 100;
        }
    }
    switch ( actor->stage ) {
    case 0:
        actor->flags |= ACTF_BREAK_SCRIPT;
        actor->def->breakKind = 99;
        routeIndex = mainIface->rand() % 8;
        routeStartX = routes[routeIndex].x;
        routeStartZ = routes[routeIndex].z;
        actor->timer = 60;
        actor->anim.resId = 400;
        actor->anim.entry = 17;
        actor->body.width = actor->body.depth = 16;
        routeLeg = 0;
        routeFrames = 0;
        routeStepX = 0;
        routeStepZ = 0;
        routeOffsetX = 0;
        routeOffsetZ = 0;
        actor->body.centreX = 0;
        actor->body.centreZ = 0;
        actor->anim.flags |= 0x1000;
        actor->stage++;
        break;
    case 1:
        if ( --actor->timer == 0 ) {
            routeFrames = routes[routeIndex].legs[routeLeg].length
                         / routes[routeIndex].speed;
            routeStepX = routes[routeIndex].legs[routeLeg].stepX
                         * routes[routeIndex].speed;
            routeStepZ = routes[routeIndex].legs[routeLeg].stepZ
                         * routes[routeIndex].speed;
            actor->timer = 1;
            actor->anim.flags = ( actor->anim.flags | 0x1000 ) & ~1;
            actor->stage++;
            actor->anim.entry = ABS( routes[routeIndex].legs[routeLeg].entry );
            if ( routes[routeIndex].legs[routeLeg].entry < 0 ) {
                actor->anim.flags |= 1;
            }
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x2;
        } else if ( !( actor->timer & 3 ) ) {
            Map_StartLastSeenAnim( 2 );
        }
        break;
    case 2:
        if ( --routeFrames == 0 ) {
            routeStartX += routeOffsetX;
            routeStartZ += routeOffsetZ;
            routeOffsetX = 0;
            routeOffsetZ = 0;
            routeLeg++;
            if ( routes[routeIndex].legs[routeLeg].length > 0 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x2;
                actor->stage = 1;
                actor->timer = 1;
            } else {
                routeFrames = 60;
                routeStepX = 0;
                routeStepZ = 0;
                actor->stage = 3;
                actor->timer = 4;
            }
        } else if ( --actor->timer == 0 ) {
            actor->timer = 4;
            Map_StartLastSeenAnim( 2 );
        }
        break;
    case 3:
        if ( --routeFrames == 0 ) {
            routeFrames = 0;
            routeStepX = 0;
            routeStepZ = 0;
            actor->stage = 4;
        } else if ( --actor->timer == 0 ) {
            actor->timer = 4;
            Map_StartLastSeenAnim( 2 );
        }
        break;
    case 4:
        mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x2;
        actor->anim.resId = 400;
        actor->anim.entry = 16;
        actor->stage++;
        actor->anim.flags |= 0x1000;
        break;
    case 5:
        if ( Map_IsActorAnimDone( actor ) ) {
            actor->stage = 0;
            actor->anim.entry = -1;
        }
        break;
    case 100:
        actor->flags &= ~ACTF_BREAK_SCRIPT;
        actor->def->breakKind = 0;
        actor->anim.resId = 400;
        actor->anim.entry = 18;
        actor->body.width = actor->body.depth = 23;
        actor->stage++;
        actor->anim.flags |= 0x1000;
        break;
    case 101:
        if ( Map_IsActorAnimDone( actor ) ) {
            actor->timer = 120;
            actor->anim.resId = 400;
            actor->anim.entry = 19;
            actor->stage++;
            actor->anim.flags |= 0x1000;
            mainIface->requests = MAPREQ_SOUND | SND_MAP;
        }
        break;
    case 102:
        if ( --actor->timer == 0 ) {
            actor->stage++;
            actor->anim.resId = 400;
            actor->anim.entry = 20;
            actor->anim.flags |= 0x1000;
            actor->flags &= ~ACTF_ON_TOUCH;
        } else {
            actor->flags |= ACTF_ON_TOUCH;
        }
        break;
    case 103:
        if ( Map_IsActorAnimDone( actor ) ) {
            actor->stage = 0;
            actor->anim.entry = -1;
            mainIface->script->mapVars30[16] = 0;
        }
        break;
    }
}
#endif

/*
================
Map_StartScrollScreen

Start handler: turns off every record of handler 1; then, unless a record already runs handler 4,
takes the first free record for handler n, without an animation and with its scroll workA, y
cleared, and sets up both buffers' sprite (322 x 242, semi-transparent mode 2, unshaded) and its
draw mode (as cdstg059's Map_StartScrollScreen)
================
*/
void Map_StartScrollScreen( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            rec->id = 0;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 4 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            rec->y = 0;
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &scrollScreens[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 487 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &scrollScreenModes[buf], 0, 1, getTPage( 0, 2, 768, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepScrollScreen

Step handler of Map_StartScrollScreen's record: unless a battle is on, the buffer's sprite and its
draw mode into entry 1 of ordering table 3, its texture at the scroll (workA, y) / 16 mod 256
(the even part; the odd pixel moves the sprite instead, as cdstg017's Map_StepScrollScreen);
unless the menu is on the scroll moves with the player's step, 16 per unit, plus 8 in x and -8 in
z
================
*/
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    u_long  u;      // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long  v;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    u = rec->workA / 16 % 256;
    v = rec->y / 16 % 256;
    sprt = &scrollScreens[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &scrollScreenModes[buf] );
    if ( mainIface->runFlags & RUNF_MENU ) {
        return;
    }
    rec->workA += mainIface->gameState->player->stepX * 16 + 8;
    rec->y += mainIface->gameState->player->stepZ * 16 - 8;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartFloatScreen, Map_StepFloatScreen },
    { Map_StartLastSeenAnim, Map_StepLastSeenAnim },
    { NULL, Map_ActorRoute },
    { Map_StartScrollScreen, Map_StepScrollScreen },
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

/*
================
Map_SaveActor62Place

For a script: saves the place (x and z) of the first actor of kind 0x62 in the script block's
mapVars30[17] and mapVars30[18]
================
*/
void Map_SaveActor62Place( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x62 ) {
            mainIface->script->mapVars30[17] = mainIface->actors[i].body.x;
            mainIface->script->mapVars30[18] = mainIface->actors[i].body.z;
            return;
        }
    }
}

/*
================
Map_SaveActor6EPlace

For a script: saves the place (x and z) of the first actor of kind 0x6E in the script block's
mapVars30[17] and mapVars30[18]
================
*/
void Map_SaveActor6EPlace( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x6E ) {
            mainIface->script->mapVars30[17] = mainIface->actors[i].body.x;
            mainIface->script->mapVars30[18] = mainIface->actors[i].body.z;
            return;
        }
    }
}

/*
================
Map_RestoreActor6EPlace

For a script: puts the first actor of kind 0x6E back at the place the script block's mapVars30[17]
and mapVars30[18] hold (Map_SaveActor6EPlace)
================
*/
void Map_RestoreActor6EPlace( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x6E ) {
            mainIface->actors[i].body.x = mainIface->script->mapVars30[17];
            mainIface->actors[i].body.z = mainIface->script->mapVars30[18];
            return;
        }
    }
}

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F040);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F088);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F08C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F348);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F34C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F358);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F35C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F520);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F524);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F658);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014F65C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014FE60);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014FE64);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014FF48);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014FFD8);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8014FFDC);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_8015166C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151670);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151674);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151678);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_801516AC);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_801516B0);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151718);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151724);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151738);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151864);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151868);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151880);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/map_046_pleasing_garden", D_80151884);
