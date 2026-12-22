// map_053_photosphere.c -- the program of map 53, Photosphere; BIN\CDSTG.BIN entry 53. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0xAA5C of the program, formerly AA5C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg053/map_053_photosphere.h"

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
Map_StartMirrorScroll

A texture behind the map, mirrored about the middle, that scrolls with the player. Start handler:
unless a record already runs handler 1, takes the first free record for handler n, without an
animation and with its scroll y cleared, and sets up both buffers' six semi-transparent quads
(160 x 128 texels each)
================
*/
void Map_StartMirrorScroll( s32 n )
{
    progRec_t   *rec;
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
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 6; k++ ) {
                    poly = &mirrorScrollQuads[buf][k];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 576, 0 );
                    poly->clut = getClut( 0, 484 );
                    setUV4( poly, 0, 0, 160, 0, 0, 128, 160, 128 );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepMirrorScroll

Step handler of Map_StartMirrorScroll's record: unless a battle is on, adds to ordering table 0
(entry 511) the buffer's six quads: three rows of two, 160 x 128 each, the left one mirrored
(width -161, so it ends at x - 1), scrolled down by y / 16 within 128 and moved with the screen
offset; then, unless the menu is on, y goes back by eight times the player's stepZ. The scroll is
read as unsigned (retail shifts it with srl)
================
*/
void Map_StepMirrorScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;
    u_long      scroll;
    s32         i;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    scroll = rec->y;
    for ( i = 0; i < 6; i++ ) {
        poly = &mirrorScrollQuads[buf][i];
        if ( i % 2 == 0 ) {
            setXYWH( poly, x + 160, ( scroll >> 4 & 0x7F ) + i / 2 * 128 - 128 + y, -161, 128 );
        } else {
            setXYWH( poly, x + 160, ( scroll >> 4 & 0x7F ) + i / 2 * 128 - 128 + y, 160, 128 );
        }
        addPrim( ot, poly );
    }
    if ( !( mainIface->runFlags & RUNF_MENU ) ) {
        rec->y -= mainIface->gameState->player->stepZ * 8;
    }
}

/*
================
Map_ActorSway

Actor behaviour: the actor sways in x about the place it had when it started (workA), its
offset workB going up by 2 a frame to 80 (stage 1) and down by 2 to -80 (stage 2); it
starts going up when run with n 2, else down. Run with n 4, the actor keeps its place
================
*/
void Map_ActorSway( s32 n, fldActor_t *actor )
{
    fldBody_t *body;

    body = &actor->body;
    switch ( actor->stage ) {
    case 0:
        actor->stage = n == 2 ? 1 : 2;
        actor->workA = body->x;
        actor->workB = 0;
        break;
    case 1:
        actor->workB += 2;
        if ( actor->workB > 80 ) {
            actor->stage = 2;
        }
        break;
    case 2:
        actor->workB -= 2;
        if ( actor->workB < -80 ) {
            actor->stage = 1;
        }
        break;
    }
    if ( n != 4 ) {
        body->x = actor->workA + actor->workB;
    }
}

/*
================
Map_StartLeaderAnim

Start handler: takes the first free record for handler n and gives it its own animation record
(resource 400, entry 25) at the party leader's place on the screen (layer record 0's offsets, 160
and 104 off), then requests the map's sound 0 (cdstg057's Map_StartLeaderAnim with another entry
and the flags)
================
*/
void Map_StartLeaderAnim( s32 n )
{
    progRec_t   *rec;
    fldPlace_t      *leader;
    fldLayer_t      *layer;
    s32             i;

    leader = mainIface->gameState->leader;
    layer = mainIface->layers[0];
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 25;
            rec->anim->pos.vx = leader->body.x - layer->scrollX - 160;
            rec->anim->pos.vy = leader->body.z - layer->scrollY - 104;
            rec->anim->pos.vz = 0;
            mainIface->requests = MAPREQ_SOUND | SND_MAP;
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
Map_StepLeaderAnim

Unless the debug view, a battle, a screen or the menu is on: turns the record off (id 0) once its
animation is done
================
*/
void Map_StepLeaderAnim( progRec_t *rec )
{
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) )
         && Map_IsAnimDone( rec ) ) {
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
Map_HurtParty

Every party character's HP down by 42, to 1 at the least
================
*/
void Map_HurtParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            game->chars[id].hp -= 42;
            if ( game->chars[id].hp <= 0 ) {
                game->chars[id].hp = 1;
            }
        }
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { Map_StartMirrorScroll, Map_StepMirrorScroll },
    { NULL, Map_ActorSway },
    { NULL, Map_ActorSway },
    { NULL, Map_ActorSway },
    { Map_StartLeaderAnim, Map_StepLeaderAnim },
    { Map_StartKnockBack, Map_StepKnockBack },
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

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F040);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F088);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F08C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F3F8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014F3FC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014FD8C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014FD90);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8014FEA0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152554);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152558);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8015255C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152560);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_801525A4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_801525A8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_801525F8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152618);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8015263C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8015265C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8015266C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8015267C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8015268C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8015269C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_801526AC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_801526C8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_801526E4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152700);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152710);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152720);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152730);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152734);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_8015274C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/map_053_photosphere", D_80152750);
