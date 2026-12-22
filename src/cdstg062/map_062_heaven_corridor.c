// map_062_heaven_corridor.c -- the program of map 62, Heaven Corridor; BIN\CDSTG.BIN entry 62.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x9510 of the program, formerly 9510.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg062/map_062_heaven_corridor.h"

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
Map_TeachForce

For a script: teaches the party Cecilia's "Dual Cast" (forceRecord_t.known)
================
*/
void Map_TeachForce( void )
{
    mainIface->gameState->forces[2].known |= 8;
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
Map_StartFloatLayers

Two sets of large sprites float past, one behind the map and one before it, with a blue tile
behind them. Start handler: unless a record already runs handler 1, takes the first free record
for handler n (workA, y cleared) and sets up both buffers' two sets of four 144 x 112 sprites
(their places floatSpots scaled by 16, every other one from v 112), their draw modes and a blue
semi-transparent tile over the screen
================
*/
void Map_StartFloatLayers( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    TILE            *tile;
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
            rec->workA = 0;
            rec->y = 0;
            // RULE-EXCEPTION: R31, setSprt / setTile and setSemiTrans store the length alone
            // (sb) and the code twice; retail writes the whole tag word and the code once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 4; k++ ) {
                    floatSpots[0][k][2] = floatSpots[0][k][0] * 16;
                    floatSpots[0][k][3] = floatSpots[0][k][1] * 16;
                    sprt = &floatSpritesBack[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 16, 487 );
                    setUV0( sprt, 0, ( k & 1 ) * 112 );
                    setWH( sprt, 144, 112 );
                }
                for ( k = 0; k < 4; k++ ) {
                    floatSpots[1][k][2] = floatSpots[1][k][0] * 16;
                    floatSpots[1][k][3] = floatSpots[1][k][1] * 16;
                    sprt = &floatSpritesFront[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x67 );
                    sprt->clut = getClut( 0, 487 );
                    setUV0( sprt, 0, ( k & 1 ) * 112 );
                    setWH( sprt, 144, 112 );
                }
                setStgDrawMode( &floatModesBack[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
                setStgDrawMode( &floatModesFront[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
                tile = &floatTiles[buf];
                tile->tag = 3 << 24;
                setcode( tile, 0x61 );
                setWH( tile, 320, 240 );
                setRGB0( tile, 0x40, 0x50, 0xB0 );
            }
            return;
        }
    }
}

/*
================
Map_StepFloatLayers

Step handler of Map_StartFloatLayers's record: unless a battle is on, adds the first four sprites
(at their places floatSpots, in 16ths, less (144, 112) from the view's origin), their draw mode
and the tile to entry 511 of the first ordering table, the other four and theirs to entry 1 of the
fourth; unless the menu is on, the places move against the player's step (times 16, plus 4 and 8)
and wrap around at 0x1D00 by 0x1600
================
*/
void Map_StepFloatLayers( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    TILE    *tile;
    s32     x;
    s32     y;
    s32     k;

    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    ot = &arg->ot[0][511];
    for ( k = 0; k < 4; k++ ) {
        sprt = &floatSpritesBack[buf][k];
        setXY0( sprt, floatSpots[0][k][2] / 16 - 144 + x, floatSpots[0][k][3] / 16 - 112 + y );
        addPrim( ot, sprt );
        if ( !( mainIface->runFlags & RUNF_MENU ) ) {
            floatSpots[0][k][2] = floatSpots[0][k][2] - 4
                                  - mainIface->gameState->player->stepX * 16;
            floatSpots[0][k][3] = floatSpots[0][k][3] - 4
                                  - mainIface->gameState->player->stepZ * 16;
            if ( floatSpots[0][k][2] > 0x1D00 ) {
                floatSpots[0][k][2] -= 0x1D00;
            }
            if ( floatSpots[0][k][2] < 0 ) {
                floatSpots[0][k][2] += 0x1D00;
            }
            if ( floatSpots[0][k][3] > 0x1600 ) {
                floatSpots[0][k][3] -= 0x1600;
            }
            if ( floatSpots[0][k][3] < 0 ) {
                floatSpots[0][k][3] += 0x1600;
            }
        }
    }
    addPrim( ot, &floatModesBack[buf] );
    tile = &floatTiles[buf];
    setXY0( tile, x, y );
    addPrim( ot, tile );
    ot = &arg->ot[3][1];
    for ( k = 0; k < 4; k++ ) {
        sprt = &floatSpritesFront[buf][k];
        setXY0( sprt, floatSpots[1][k][2] / 16 - 144 + x, floatSpots[1][k][3] / 16 - 112 + y );
        addPrim( ot, sprt );
        if ( !( mainIface->runFlags & RUNF_MENU ) ) {
            floatSpots[1][k][2] = floatSpots[1][k][2] - 8
                                  - mainIface->gameState->player->stepX * 16;
            floatSpots[1][k][3] = floatSpots[1][k][3] - 8
                                  - mainIface->gameState->player->stepZ * 16;
            if ( floatSpots[1][k][2] > 0x1D00 ) {
                floatSpots[1][k][2] -= 0x1D00;
            }
            if ( floatSpots[1][k][2] < 0 ) {
                floatSpots[1][k][2] += 0x1D00;
            }
            if ( floatSpots[1][k][3] > 0x1600 ) {
                floatSpots[1][k][3] -= 0x1600;
            }
            if ( floatSpots[1][k][3] < 0 ) {
                floatSpots[1][k][3] += 0x1600;
            }
        }
    }
    addPrim( ot, &floatModesFront[buf] );
}

/*
================
Map_ReadGroundKinds

Fills groundKinds with the ground kinds (3 bits each) of the half tiles of the 3 x 3 tiles of
layer record 0 about the place (x, z), from the tile attributes of row 0. body is not read
================
*/
void Map_ReadGroundKinds( fldBody_t *body, s32 x, s32 z )
{
    fldLayer_t      *layer;
    u32             *attr;
    s32             row;
    s32             tz;
    s32             col;
    s32             i;
    s32             j;

    layer = mainIface->layers[0];
    row = 0;    // main's own lookup (fld_ground) takes the body's layer here
    z = ( ( z + layer->srcY ) >> 4 ) - 1;
    x = ( ( x + layer->srcX ) >> 4 ) - 1;
    // BUG: the row wraps by the layer's width and the column by its height (the loops below
    // wrap them the other way)
    if ( z < 0 ) {
        z = layer->cols + z % layer->cols;
    }
    if ( x < 0 ) {
        x = layer->rows + x % layer->rows;
    }
    tz = z;
    for ( i = 0; i < 3; i++ ) {
        col = x;
        for ( j = 0; j < 3; j++ ) {
            attr = &layer->attrs[( layer->cells[tz * layer->cols + col] & 0xFFF ) +
                                  layer->tileCount * ( row % 2 )];
            groundKinds[i * 2][j * 2] = *attr >> 20 & 7;
            groundKinds[i * 2][j * 2 + 1] = *attr >> 23 & 7;
            groundKinds[i * 2 + 1][j * 2] = *attr >> 26 & 7;
            groundKinds[i * 2 + 1][j * 2 + 1] = *attr >> 29;
            col++;
            col %= layer->cols;
        }
        tz++;
        tz %= layer->rows;
    }
}

INCLUDE_ASM("asm/cdstg062/nonmatchings/map_062_heaven_corridor", Map_ClipActorStep);

#ifdef NON_MATCHING
/*
================
Map_ClipActorStep

Clips the step (*dx, *dz) of the body against the half tiles of kind 5 and from 7 on about it
(Map_ReadGroundKinds): where the body's extent (width, depth, plus 8, halved) overlaps one, the
step is pushed out along the axis of the smaller overlap. 1 when the step is then (0, 0), else 0

Parked: registers only (14 words): retail keeps ddx in its own register and copies it for the
absolute value, this source the other way round (and the inner loop's pointer and ddz swap
registers). ABS(), a ternary and if-forms, declaration orders: no change (lane 68: six abs forms, each
right after its difference or both after both: no change; ddz / ddx / the row pointer are within
1% in global-alloc's priorities)
================
*/
s32 Map_ClipActorStep( fldBody_t *body, s32 *dx, s32 *dz )
{
    fldLayer_t      *layer;
    s32             blocked;
    s32             x;
    s32             z;
    s32             w;
    s32             h;
    s32             tx;
    s32             tz;
    s32             cx;
    s32             cz;
    s32             ddx;
    s32             ddz;
    s32             adx;
    s32             adz;
    s32             hw;
    s32             hd;
    s32             i;
    s32             j;

    blocked = 0;
    if ( ( *dx | *dz ) == 0 ) {
        return 0;
    }
    x = body->x + body->centreX + *dx;
    z = body->z + body->centreZ + *dz + 8;
    layer = mainIface->layers[0];
    w = layer->cols * 16;
    h = layer->rows * 16;
    x = x < 0 ? w + x % w : x;
    z = z < 0 ? h + z % h : z;
    Map_ReadGroundKinds( body, x, z );
    tz = ( z >> 4 ) - 1;
    tx = ( x >> 4 ) - 1;
    // BUG: as in Map_ReadGroundKinds, the row wraps by the layer's width and the column by its
    // height
    if ( tz < 0 ) {
        tz = layer->cols + tz % layer->cols;
    }
    if ( tx < 0 ) {
        tx = layer->rows + tx % layer->rows;
    }
    cz = tz * 16;
    for ( i = 0; i < 6; i++ ) {
        cx = tx * 16;
        for ( j = 0; j < 6; j++ ) {
            if ( groundKinds[i][j] >= 5 && groundKinds[i][j] != 6 ) {
                ddx = x - ( cx + 4 );
                adx = ddx < 0 ? -ddx : ddx;
                ddz = z - ( cz + 12 );
                adz = ddz < 0 ? -ddz : ddz;
                hw = ( body->width + 8 ) / 2;
                hd = ( body->depth + 8 ) / 2;
                if ( adx <= hw && adz <= hd && adx < hw && adz < hd ) {
                    if ( adz < adx ) {
                        if ( ddx < 0 ) {
                            *dx -= hw - adx;
                        } else {
                            *dx += hw - adx;
                        }
                    } else if ( adx < adz ) {
                        if ( ddz < 0 ) {
                            *dz -= hd - adz;
                        } else {
                            *dz += hd - adz;
                        }
                    }
                    x = body->x + body->centreX + *dx;
                    z = body->z + body->centreZ + *dz + 8;
                    x = x < 0 ? layer->cols * 16 + x % ( layer->cols * 16 ) : x;
                    z = z < 0 ? layer->rows * 16 + z % ( layer->rows * 16 ) : z;
                }
            }
            cx = ( cx + 8 ) % w;
        }
        cz = ( cz + 8 ) % h;
    }
    if ( ( *dx | *dz ) == 0 ) {
        blocked = 1;
    }
    return blocked;
}
#endif

/*
================
Map_ActorMirrorLeader

Actor behaviour: the leader's mirror image. The first time it keeps the party leader's place; then
the actor makes the leader's step of the last frame the other way round, in x and in z, as far as
Map_ClipActorStep lets it
================
*/
void Map_ActorMirrorLeader( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    fldBody_t       *body;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    body = &actor->body;
    switch ( actor->stage ) {
    case 0:
        actor->stage++;
        lastLeaderX = leader->body.x;
        lastLeaderZ = leader->body.z;
        break;
    case 1:
        dx = lastLeaderX - leader->body.x;
        dz = lastLeaderZ - leader->body.z;
        lastLeaderX = leader->body.x;
        lastLeaderZ = leader->body.z;
        Map_ClipActorStep( body, &dx, &dz );
        body->x += dx;
        body->z += dz;
        break;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartFloatLayers, Map_StepFloatLayers },
    { NULL, Map_ActorMirrorLeader },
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

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F040);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F088);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F08C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F22C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F230);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F234);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F370);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F374);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F4A8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014F4AC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014FB90);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014FB94);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_8014FC58);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A20);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A24);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A28);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A2C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A40);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A44);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A80);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A8C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151A98);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151AA4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151AB0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151ABC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151AC8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151AD4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151AE0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151AEC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151AF8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151B04);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151B10);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151B1C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151B28);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151B34);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151B38);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151B50);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/map_062_heaven_corridor", D_80151B54);
