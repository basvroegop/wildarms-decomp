// 9B60.c -- the program of map 46, Pleasing Garden; BIN\CDSTG.BIN entry 46; placeholder unit name
// (R7). Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg046/9B60.h"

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
for handler n (unk_8, unk_C cleared); sets up both buffers' screen sprite (322 x 242, unshaded)
and its draw mode, and four semi-transparent 144 x 112 sprites (their places D_8015A498 scaled by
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
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then the code
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015B148[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 0, 488 );
                setWH( sprt, 322, 242 );
                setRGB0( sprt, 0x80, 0x80, 0x80 );
                setStgDrawMode( &D_8015B130[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
                for ( k = 0; k < 4; k++ ) {
                    D_8015A498[k][2] = D_8015A498[k][0] * 16;
                    D_8015A498[k][3] = D_8015A498[k][1] * 16;
                    sprt = &D_8015A650[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x66 );
                    sprt->clut = getClut( 0, 489 );
                    setUV0( sprt, 0, ( k & 1 ) * 112 );
                    setWH( sprt, 144, 112 );
                    setRGB0( sprt, 0x80, 0x80, 0x80 );
                }
                setStgDrawMode( &D_8015A620[buf], 0, 1, getTPage( 0, 1, 896, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepFloatScreen

Step handler of Map_StartFloatScreen's record: unless a battle is on, adds the four sprites (at
their places D_8015A498, in 16ths, less (144, 112) from the view's origin), their draw mode, the
screen sprite (its texture at the scroll unk_8, unk_C / 16 mod 256, as Map_StepScrollScreen) and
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
        sprt = &D_8015A650[buf][k];
        setXY0( sprt, D_8015A498[k][2] / 16 - 144 + x, D_8015A498[k][3] / 16 - 112 + y );
        setRGB0( sprt, r, g, b );
        addPrim( ot, sprt );
        if ( !( mainIface->runFlags & RUNF_MENU ) ) {
            D_8015A498[k][2] = D_8015A498[k][2] - 8 - mainIface->gameState->player->stepX * 16;
            D_8015A498[k][3] = D_8015A498[k][3] - 8 - mainIface->gameState->player->stepZ * 16;
            if ( D_8015A498[k][2] > 0x1D00 ) {
                D_8015A498[k][2] -= 0x1D00;
            }
            if ( D_8015A498[k][2] < 0 ) {
                D_8015A498[k][2] += 0x1D00;
            }
            if ( D_8015A498[k][3] > 0x1600 ) {
                D_8015A498[k][3] -= 0x1600;
            }
            if ( D_8015A498[k][3] < 0 ) {
                D_8015A498[k][3] += 0x1600;
            }
        }
    }
    addPrim( ot, &D_8015A620[buf] );
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    sprt = &D_8015B148[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    setRGB0( sprt, r, g, b );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015B130[buf] );
    if ( mainIface->runFlags & RUNF_MENU ) {
        return;
    }
    rec->unk_8 += mainIface->gameState->player->stepX * 16 + 4;
    rec->unk_C += mainIface->gameState->player->stepZ * 16 + 4;
}

/*
================
Map_StartLastSeenAnim

What Map_ActorRoute's actor leaves on the screen where it was last seen. Start handler: takes the
first free record for handler n, with its own animation record (resource 400, entry 13) at the
place the actor behaviour Map_ActorRoute last saw its actor at (D_8015B120, D_8015B124), unk_1A
cleared and unk_1C at 60 (as cdstg073's Map_StartCentreAnim)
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
            rec->anim->pos.vx = D_8015B120;
            rec->anim->pos.vy = D_8015B124;
            rec->anim->pos.vz = 0;
            rec->unk_1A = 0;
            rec->unk_1C = 60;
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
    switch ( rec->unk_1A ) {
    case 0:
        rec->unk_1A++;
        rec->unk_1C = 30;
        rec->anim->flags |= 0x1000;
        rec->anim->resId = 400;
        rec->anim->entry = 13;
        break;
    case 1:
        if ( --rec->unk_1C == 0 ) {
            rec->unk_1C = 30;
            rec->unk_1A++;
            rec->anim->flags |= 0x1000;
            rec->anim->resId = 400;
            rec->anim->entry = 15;
        }
        break;
    case 2:
        if ( --rec->unk_1C == 0 ) {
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

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", Map_ActorRoute);

#ifdef NON_MATCHING
/*
================
Map_ActorRoute

Actor behaviour: the actor walks one of eight routes (D_8015A4B8, picked at random) leg by leg,
swaying about its path while a leg has no step, and spawns Map_StartLastSeenAnim's record now and
then; states 100..103 (when scriptBlock's unk_B8 is 1) stop it, play entries 18..20 and clear it
again

Parked (2026-12-02), 2 places off: retail loads mainIface at the top, before the state test,
and uses it only for the first rsin (only a single-use local gives that; the permuter's best state is the same local), and the
registers of rand() % 8 and the route's start (x, z) in state 0
================
*/
void Map_ActorRoute( s32 n, fldActor_t *actor )
{
    D_8015B120 = actor->anim.pos.vx;
    D_8015B124 = actor->anim.pos.vy;
    if ( actor->stage < 100 ) {
        if ( actor->stage == 2 ) {
            D_8015A5B4 += 0x60;
        }
        if ( D_8015A5AC ) {
            D_8015A5B8 += D_8015A5AC;
        } else {
            D_8015A5B8 = mainIface->rsin( D_8015A5B4 ) * 3 / 4096;
        }
        if ( D_8015A5B0 ) {
            D_8015A5BC += D_8015A5B0;
        } else {
            D_8015A5BC = mainIface->rsin( D_8015A5B4 ) * 3 / 4096;
        }
        actor->body.x = D_8015A5C4 + D_8015A5B8;
        actor->body.z = D_8015A5C8 + D_8015A5BC;
        if ( mainIface->script->unk_B8 == 1 ) {
            actor->stage = 100;
        }
    }
    switch ( actor->stage ) {
    case 0:
        actor->flags |= ACTF_BREAK_SCRIPT;
        actor->def->breakKind = 99;
        D_8015B11A = mainIface->rand() % 8;
        D_8015A5C4 = D_8015A4B8[D_8015B11A].unk_0;
        D_8015A5C8 = D_8015A4B8[D_8015B11A].unk_2;
        actor->timer = 60;
        actor->anim.resId = 400;
        actor->anim.entry = 17;
        actor->body.width = actor->body.depth = 16;
        D_8015B11B = 0;
        D_8015A5A8 = 0;
        D_8015A5AC = 0;
        D_8015A5B0 = 0;
        D_8015A5B8 = 0;
        D_8015A5BC = 0;
        actor->body.centreX = 0;
        actor->body.centreZ = 0;
        actor->anim.flags |= 0x1000;
        actor->stage++;
        break;
    case 1:
        if ( --actor->timer == 0 ) {
            D_8015A5A8 = D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_0
                         / D_8015A4B8[D_8015B11A].unk_4;
            D_8015A5AC = D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_4
                         * D_8015A4B8[D_8015B11A].unk_4;
            D_8015A5B0 = D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_6
                         * D_8015A4B8[D_8015B11A].unk_4;
            actor->timer = 1;
            actor->anim.flags = ( actor->anim.flags | 0x1000 ) & ~1;
            actor->stage++;
            actor->anim.entry = ABS( D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_2 );
            if ( D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_2 < 0 ) {
                actor->anim.flags |= 1;
            }
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x2;
        } else if ( !( actor->timer & 3 ) ) {
            Map_StartLastSeenAnim( 2 );
        }
        break;
    case 2:
        if ( --D_8015A5A8 == 0 ) {
            D_8015A5C4 += D_8015A5B8;
            D_8015A5C8 += D_8015A5BC;
            D_8015A5B8 = 0;
            D_8015A5BC = 0;
            D_8015B11B++;
            if ( D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_0 > 0 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x2;
                actor->stage = 1;
                actor->timer = 1;
            } else {
                D_8015A5A8 = 60;
                D_8015A5AC = 0;
                D_8015A5B0 = 0;
                actor->stage = 3;
                actor->timer = 4;
            }
        } else if ( --actor->timer == 0 ) {
            actor->timer = 4;
            Map_StartLastSeenAnim( 2 );
        }
        break;
    case 3:
        if ( --D_8015A5A8 == 0 ) {
            D_8015A5A8 = 0;
            D_8015A5AC = 0;
            D_8015A5B0 = 0;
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
            mainIface->script->unk_B8 = 0;
        }
        break;
    }
}
#endif

/*
================
Map_StartScrollScreen

Start handler: turns off every record of handler 1; then, unless a record already runs handler 4,
takes the first free record for handler n, without an animation and with its scroll unk_8, unk_C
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
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015A6F0[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 487 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &D_8015A638[buf], 0, 1, getTPage( 0, 2, 768, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepScrollScreen

Step handler of Map_StartScrollScreen's record: unless a battle is on, the buffer's sprite and its
draw mode into entry 1 of ordering table 3, its texture at the scroll (unk_8, unk_C) / 16 mod 256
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
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    sprt = &D_8015A6F0[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015A638[buf] );
    if ( mainIface->runFlags & RUNF_MENU ) {
        return;
    }
    rec->unk_8 += mainIface->gameState->player->stepX * 16 + 8;
    rec->unk_C += mainIface->gameState->player->stepZ * 16 - 8;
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
unk_BC and unk_C0
================
*/
void Map_SaveActor62Place( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x62 ) {
            mainIface->script->unk_BC = mainIface->actors[i].body.x;
            mainIface->script->unk_C0 = mainIface->actors[i].body.z;
            return;
        }
    }
}

/*
================
Map_SaveActor6EPlace

For a script: saves the place (x and z) of the first actor of kind 0x6E in the script block's
unk_BC and unk_C0
================
*/
void Map_SaveActor6EPlace( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x6E ) {
            mainIface->script->unk_BC = mainIface->actors[i].body.x;
            mainIface->script->unk_C0 = mainIface->actors[i].body.z;
            return;
        }
    }
}

/*
================
Map_RestoreActor6EPlace

For a script: puts the first actor of kind 0x6E back at the place the script block's unk_BC and
unk_C0 hold (Map_SaveActor6EPlace)
================
*/
void Map_RestoreActor6EPlace( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x6E ) {
            mainIface->actors[i].body.x = mainIface->script->unk_BC;
            mainIface->actors[i].body.z = mainIface->script->unk_C0;
            return;
        }
    }
}

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F040);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F088);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F08C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F348);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F34C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F358);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F35C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F520);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F524);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F658);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F65C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FE60);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FE64);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FF48);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FFD8);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FFDC);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8015166C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151670);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151674);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151678);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_801516AC);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_801516B0);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151718);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151724);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151738);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151864);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151868);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151880);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151884);
