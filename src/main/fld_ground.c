// fld_ground.c -- the ground under a place on the field: quarter-tile attributes, the tile ahead,
// slopes, blocked steps and the actors in the way
// Starts at file offset 0x32148 of WILDARMS.EXE; split from fld_effect.c (formerly 2D704.c) in lane
// 135. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"
#include <abs.h>

u16 groundAhead;                    // .sbss common: this unit reaches it through $gp

/* ===== The ground: quarter tiles and tiles ===== */

/*
================
Fld_GetQuarterAttr

The 3-bit attribute of the quarter tile at body's place moved by dx, dz (its layer's row half
layer % 2; 5 counts as 0 and 6 as 7). For the leader with worldMode set, vehicle kind 0 maps it
through vehicleAttrs, and tiles of kind 0x7000 (and 0x5000 in mode 2, 0x1000
outside vehicle) count as 0
================
*/
s32 Fld_GetQuarterAttr( fldBody_t *body, s32 dx, s32 dz )
{
    fldLayer_t      *layer;
    u_long          *attr;
    s32             x;
    s32             z;
    s32             kind;
    u16             tile;
    s32             bits;       // the tile's bits 12-14

    x = body->x + body->centreX + dx;
    z = body->z + body->centreZ + dz;
    layer = &fldLayers[body->layer / 2];
    x = x < 0 ? layer->cols * 16 + x % ( layer->cols * 16 ) : x;
    z = z < 0 ? layer->rows * 16 + z % ( layer->rows * 16 ) : z;
    tile = layer->cells[( ( z + layer->srcY ) >> 4 ) % layer->rows * layer->cols
                         + ( ( x + layer->srcX ) >> 4 ) % layer->cols];
    attr = &layer->attrs[( tile & 0xFFF ) + layer->tileCount * (s16)( body->layer % 2 )];
    if ( x & 8 ) {
        if ( z & 8 ) {
            kind = ( *attr >> 29 ) & 7;
        } else {
            kind = ( *attr >> 23 ) & 7;
        }
    } else {
        if ( z & 8 ) {
            kind = ( *attr >> 26 ) & 7;
        } else {
            kind = ( *attr >> 20 ) & 7;
        }
    }
    if ( kind == 5 ) {
        kind = 0;
    }
    if ( kind == 6 ) {
        kind = 7;
    }
    if ( worldMode && body == &gameState.leader->body ) {
        bits = tile & 0x7000;
        if ( gameState.player->vehicle ) {
            if ( gameState.player->vehicleKind == 0 ) {
                kind = vehicleAttrs[kind];
            }
            if ( gameState.player->vehicleKind == 2 && ( bits == 0x5000 || bits == 0x7000 ) ) {
                kind = 0;
            }
        } else if ( bits == 0x1000 || bits == 0x7000 ) {
            kind = 0;
        }
    }
    return kind;
}

/*
================
Fld_ReadTileAhead

Unless system flag 0x20000000 or 0x40000000 is set, the attribute word of the tile ahead of the
leader: mask units in its direction (the tile under it with mask 0, which with flag also stores
the tile, its kind bits and the word in the player record, the word before in prevAttr). The kind
bits go to groundAhead and the word's low half to attrAhead

The map row as its own local tz (as Fld_FindSlope's tile coordinates): with the row inline in
the index the wrapped z sits in the wrong temporary
================
*/
s32 Fld_ReadTileAhead( gameState_t *game, s32 mask, s32 flag )
{
    fldBody_t       *body;
    fldLayer_t      *layer;
    s32             row;
    s32             dx;
    s32             dz;
    s32             x;
    s32             z;
    s32             tz;
    u32             tile;
    u32             *attr;

    if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) ) {
        body = &game->leader->body;
        row = worldMode ? 0 : body->layer;
        layer = game->player->layer;
        if ( mask ) {
            dx = ( rsin( (s16)( game->player->dir / 3 ) << 9 ) * mask >> 8 ) / 4096;
            dz = -( rcos( (s16)( game->player->dir / 3 ) << 9 ) * mask >> 8 ) / 4096;
            x = body->x + body->centreX + dx;
            z = body->z + body->centreZ - 4 + dz;
            x = x < 0 ? layer->cols * 16 + x % ( layer->cols * 16 ) : x;
            z = z < 0 ? layer->rows * 16 + z % ( layer->rows * 16 ) : z;
            tz = ( z + layer->srcY ) >> 4;
            tile = layer->cells[tz % layer->rows * layer->cols
                                 + ( ( x + layer->srcX ) >> 4 ) % layer->cols];
            attr = &layer->attrs[( tile & 0xFFF ) + layer->tileCount * ( row % 2 )];
        } else {
            x = body->x + body->centreX;
            z = body->z + body->centreZ - 4;
            x = x < 0 ? layer->cols * 16 + x % ( layer->cols * 16 ) : x;
            z = z < 0 ? layer->rows * 16 + z % ( layer->rows * 16 ) : z;
            tz = ( z + layer->srcY ) >> 4;
            tile = layer->cells[tz % layer->rows * layer->cols
                                 + ( ( x + layer->srcX ) >> 4 ) % layer->cols];
            attr = &layer->attrs[( tile & 0xFFF ) + layer->tileCount * ( row % 2 )];
            if ( flag ) {
                game->player->tile = tile & 0xFFF;
                game->player->ground = tile & 0x7000;
                game->player->prevAttr = game->player->attr;
                game->player->attr = *attr;
            }
        }
        groundAhead = tile & 0x7000;
        attrAhead = *attr;
        return *attr;
    }
    // R36: falls off the end as retail does, which leaves the tested runFlags bits in $v0
}

/*
================
Fld_GetActorTileWord

The word of the layer's attrs for the tile under the centre of the actor's extent (as
Fld_GetActorTile), in the row half of its layer (layer % 2; row 0 while worldMode is set)

The body pointer needs the ternary for row (an if keeps GCC from holding actor + 0x3C in a
register); the map entry and the word's address are locals, as in Fld_GetQuarterAttr
================
*/
s32 Fld_GetActorTileWord( fldActor_t *actor )
{
    fldBody_t *body;
    fldLayer_t *layer;
    s32 row;
    s32 x;
    s32 z;
    u16 tile;
    u32 *attr;

    body = &actor->body;
    row = worldMode ? 0 : body->layer;
    x = body->x + body->centreX;
    layer = actor->layer;
    z = body->z + body->centreZ;
    x = x < 0 ? layer->cols * 16 + x % ( layer->cols * 16 ) : x;
    z = z < 0 ? layer->rows * 16 + z % ( layer->rows * 16 ) : z;
    tile = layer->cells[( ( z + layer->srcY ) >> 4 ) % layer->rows * layer->cols
                         + ( ( x + layer->srcX ) >> 4 ) % layer->cols];
    attr = &layer->attrs[( tile & 0xFFF ) + layer->tileCount * ( row % 2 )];
    return *attr;
}

/*
================
Fld_GetActorTile

The tile under the centre of the actor's extent: the low 12 bits of its layer's map entry,
with a place left of or above the map wrapped around it
================
*/
s32 Fld_GetActorTile( fldActor_t *actor )
{
    fldLayer_t *layer;
    s32 x;
    s32 z;

    x = actor->body.x + actor->body.centreX;
    layer = actor->layer;
    z = actor->body.z + actor->body.centreZ;
    x = x < 0 ? layer->cols * 16 + x % ( layer->cols * 16 ) : x;
    z = z < 0 ? layer->rows * 16 + z % ( layer->rows * 16 ) : z;
    return layer->cells[( ( z + layer->srcY ) >> 4 ) % layer->rows * layer->cols
                         + ( ( x + layer->srcX ) >> 4 ) % layer->cols] & 0xFFF;
}

/*
================
Fld_LoadQuarterAttrs

Fills quarterAttrs with the quarter-tile attributes (3 bits each) of the 3 x 3 tiles around the
place x, z of body's layer, wrapped around the map. For the party leader on a wrapped map
(worldMode), the player record's mode then clears the quarters of other tiles: with vehicle clear
those of kinds 1 and 7; else by vehicleKind 0 maps them through vehicleAttrs, 1 (once flightView[2]
has reached flightViews[1][2]) clears all but kind 3, 2 those of kinds 5 and 7
================
*/
void Fld_LoadQuarterAttrs( fldBody_t *body, s32 x, s32 z )
{
    fldLayer_t      *layer;
    fldPlayer_t     *pl;
    s32             row;
    s32             tx;
    s32             tz;
    s32             cx;
    s32             cz;
    s32             i;
    s32             j;
    u16             tile;
    u32             *attr;
    u16             kind;

    row = worldMode ? 0 : body->layer;
    layer = &fldLayers[row / 2];
    tz = ( z + layer->srcY ) / 16 - 1;
    tx = ( x + layer->srcX ) / 16 - 1;
    if ( tz < 0 ) {
        tz = layer->rows + tz % layer->rows;
    }
    if ( tx < 0 ) {
        tx = layer->cols + tx % layer->cols;
    }
    for ( cz = tz, i = 0; i < 3; i++ ) {
        for ( cx = tx, j = 0; j < 3; j++ ) {
            tile = layer->cells[cz * layer->cols + cx];
            attr = &layer->attrs[( tile & 0xFFF ) + layer->tileCount * ( row % 2 )];
            quarterAttrs[i * 2][j * 2] = ( *attr >> 20 ) & 7;
            quarterAttrs[i * 2][j * 2 + 1] = ( *attr >> 23 ) & 7;
            quarterAttrs[i * 2 + 1][j * 2] = ( *attr >> 26 ) & 7;
            quarterAttrs[i * 2 + 1][j * 2 + 1] = *attr >> 29;
            cx++;
            cx %= layer->cols;
        }
        cz++;
        cz %= layer->rows;
    }
    if ( worldMode && body == &gameState.leader->body ) {
        pl = gameState.player;
        if ( pl->vehicle ) {
            switch ( pl->vehicleKind ) {
            case 0:
                for ( i = 0; i < 6; i++ ) {
                    for ( j = 0; j < 6; j++ ) {
                        quarterAttrs[i][j] = vehicleAttrs[quarterAttrs[i][j]];
                    }
                }
                break;
            case 1:
                if ( flightView[2] < flightViews[1][2] ) {
                    break;
                }
                for ( cz = tz, i = 0; i < 3; i++ ) {
                    for ( cx = tx, j = 0; j < 3; j++ ) {
                        kind = layer->cells[cz * layer->cols + cx] & 0x7000;
                        if ( kind != 0x3000 ) {
                            quarterAttrs[i * 2][j * 2] = quarterAttrs[i * 2][j * 2 + 1]
                                = quarterAttrs[i * 2 + 1][j * 2]
                                = quarterAttrs[i * 2 + 1][j * 2 + 1] = 0;
                        }
                        cx++;
            cx %= layer->cols;
                    }
                    cz++;
        cz %= layer->rows;
                }
                break;
            case 2:
                for ( cz = tz, i = 0; i < 3; i++ ) {
                    for ( cx = tx, j = 0; j < 3; j++ ) {
                        kind = layer->cells[cz * layer->cols + cx] & 0x7000;
                        if ( kind == 0x5000 || kind == 0x7000 ) {
                            quarterAttrs[i * 2][j * 2] = quarterAttrs[i * 2][j * 2 + 1]
                                = quarterAttrs[i * 2 + 1][j * 2]
                                = quarterAttrs[i * 2 + 1][j * 2 + 1] = 0;
                        }
                        cx++;
            cx %= layer->cols;
                    }
                    cz++;
        cz %= layer->rows;
                }
                break;
            }
        } else {
            for ( cz = tz, i = 0; i < 3; i++ ) {
                for ( cx = tx, j = 0; j < 3; j++ ) {
                    kind = layer->cells[cz * layer->cols + cx] & 0x7000;
                    if ( kind == 0x1000 || kind == 0x7000 ) {
                        quarterAttrs[i * 2][j * 2] = quarterAttrs[i * 2][j * 2 + 1]
                            = quarterAttrs[i * 2 + 1][j * 2]
                            = quarterAttrs[i * 2 + 1][j * 2 + 1] = 0;
                    }
                    cx++;
            cx %= layer->cols;
                }
                cz++;
        cz %= layer->rows;
            }
        }
    }
}

/* ===== Slopes, steps and the actors in the way ===== */

#ifdef NON_MATCHING
// NON_MATCHING (160 of 330 words; up to the inner loop exact): the distances. Retail computes
// d = ( x - 4 ) - px in place (x - ( px + 4 ) gives that order, ABS of it folds differently) and
// takes |d| two-armed with a copy (bltz, copy; j, ddx = d; ddx = -copy); an if/else on d >= 0
// gets that order, but jump.c turns it into ddx = d; if ( d < 0 ) ddx = -d. With the two arms
// the switch's reload and retest of the quarter appear (the extended block ends at the join).
// Tried (lane 22): ABS( d ), d < 0 ? -d : d, if/else on d < 0, libmath's _ABS form (all fold or
// convert to one arm), five associations of the distance; also the SDK ABS( x - ( px + 4 ) ).
// The doubled range test (<= then <) is retail's (four slt/branch pairs)
// Lane 96: Fld_BlockStep's closing form (cx = x - 4; d = cx - px; if ( d >= 0 ) a = d; else
// a = -d;) is no closer here (US 160 words, EU 70): this wall is elsewhere (US and EU both)
/*
================
Fld_FindSlope

Whether body, moved by *dx, *dz, runs into a slope: walks the 6 x 6 quarter attributes
Fld_LoadQuarterAttrs sets up around the place (z 8 further) and, for a quarter of kind 1..4 that the
extent overlaps, picks the new direction by the larger of the two steps (99 for an even
diagonal); -1 for none or no step
================
*/
s32 Fld_FindSlope( fldBody_t *body, s32 *dx, s32 *dz )
{
    fldLayer_t      *layer;
    s32             ret;
    s32             adx;
    s32             adz;
    s32             row;
    s32             x;
    s32             z;
    s32             w;
    s32             h;
    s32             tx;
    s32             tz;
    s32             px;
    s32             pz;
    s32             i;
    s32             j;
    s32             d;
    s32             ddx;
    s32             ddz;
    s32             hw;
    s32             hd;

    ret = -1;
    if ( ( *dx | *dz ) == 0 ) {
        return -1;
    }
    adx = ABS( *dx );
    adz = ABS( *dz );
    row = worldMode ? 0 : body->layer;
    x = body->x + body->centreX + *dx;
    z = body->z + body->centreZ + *dz + 8;
    layer = &fldLayers[row / 2];
    w = layer->cols * 16;
    h = layer->rows * 16;
    x = x < 0 ? w + x % w : x;
    z = z < 0 ? h + z % h : z;
    Fld_LoadQuarterAttrs( body, x, z );
    tz = z / 16 - 1;
    tx = x / 16 - 1;
    if ( tz < 0 ) {
        tz = layer->rows + tz % layer->rows;
    }
    if ( tx < 0 ) {
        tx = layer->cols + tx % layer->cols;
    }
    pz = tz * 16;
    for ( i = 0; i < 6; i++ ) {
        px = tx * 16;
        for ( j = 0; j < 6; j++ ) {
            if ( quarterAttrs[i][j] < 5 ) {
                d = x - ( px + 4 );
                if ( d >= 0 ) {
                    ddx = d;
                } else {
                    ddx = -d;
                }
                d = z - ( pz + 12 );
                if ( d >= 0 ) {
                    ddz = d;
                } else {
                    ddz = -d;
                }
                hw = ( body->width + 8 ) / 2;
                hd = ( body->depth + 8 ) / 2;
                if ( ddx <= hw && ddz <= hd )
                if ( ddx < hw && ddz < hd ) {
                    switch ( quarterAttrs[i][j] ) {
                    case 0:
                        break;
                    case 1:
                        if ( adx == adz ) {
                            if ( *dx > 0 && *dz > 0 ) {
                                ret = 99;
                            }
                        } else if ( adz < adx ) {
                            if ( *dx > 0 ) {
                                ret = 3;
                            }
                        } else if ( *dz > 0 ) {
                            ret = 15;
                        }
                        break;
                    case 2:
                        if ( adx == adz ) {
                            if ( *dx < 0 && *dz > 0 ) {
                                ret = 99;
                            }
                        } else if ( adz < adx ) {
                            if ( *dx < 0 ) {
                                ret = 21;
                            }
                        } else if ( *dz > 0 ) {
                            ret = 9;
                        }
                        break;
                    case 3:
                        if ( adx == adz ) {
                            if ( *dx > 0 && *dz < 0 ) {
                                ret = 99;
                            }
                        } else if ( adz < adx ) {
                            if ( *dx > 0 ) {
                                ret = 9;
                            }
                        } else if ( *dz < 0 ) {
                            ret = 21;
                        }
                        break;
                    case 4:
                        if ( adx == adz ) {
                            if ( *dx < 0 && *dz < 0 ) {
                                ret = 99;
                            }
                        } else if ( adz < adx ) {
                            if ( *dx < 0 ) {
                                ret = 15;
                            }
                        } else if ( *dz < 0 ) {
                            ret = 3;
                        }
                        break;
                    }
                }
            }
            px += 8;
            px %= w;
        }
        pz += 8;
        pz %= h;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/fld_ground", Fld_FindSlope);
#endif

/*
================
Fld_BlockStep

Moves body's step *dx, *dz out of the quarter tiles it would run into (Fld_LoadQuarterAttrs sets
them up around the new place): for the party leader those of kind 5 or more (kind 5 with the player
record's lift.actor clear only counts noCarryQuarters), for others any but 0 and 6 (with body flag
0x8) or 5 and more. Mode 0x1 stops the step at the first; 0x2 and 0x4 lengthen the probe by 2 for
some directions. The leader is also kept inside scrollBounds. 1 when the step ends up 0
================
*/
s32 Fld_BlockStep( fldBody_t *body, s32 *dx, s32 *dz, s32 mode )
{
    fldLayer_t      *layer;
    s32             blocked;
    s32             row;
    s32             off;
    s32             x;
    s32             z;
    s32             w;
    s32             h;
    s32             hw;
    s32             hd;
    s32             tx;
    s32             tz;
    s32             px;
    s32             pz;
    s32             cx;
    s32             cz;
    s32             ddx;
    s32             ddz;
    s32             adx;
    s32             adz;
    s32             i;
    s32             j;

    blocked = 0;
    if ( ( *dx | *dz ) == 0 ) {
        return 0;
    }
    row = worldMode ? 0 : body->layer;
    off = 8;
    x = body->x + body->centreX + *dx;
    layer = &fldLayers[row / 2];
    z = body->z + body->centreZ + *dz + 8;
    w = layer->cols * 16;
    h = layer->rows * 16;
    hw = ( body->width + 8 ) / 2;
    hd = ( body->depth + 8 ) / 2;
    if ( body != &gameState.leader->body ) {
        if ( mode & 0x2 ) {
            if ( body->dir == 12 ) {
                z = body->z + body->centreZ + *dz + 10;
            }
        } else if ( mode & 0x4 ) {
            if ( body->dir != 0 ) {
                z = body->z + body->centreZ + *dz + 10;
                off = 10;
            }
        }
    }
    x = x < 0 ? w + x % w : x;
    z = z < 0 ? h + z % h : z;
    if ( body == &gameState.leader->body ) {
        noCarryQuarters = 0;
        if ( x < scrollBounds[0] || x >= scrollBounds[2]
             || z < scrollBounds[1] || z >= scrollBounds[3] ) {
            return blocked;
        }
    }
    Fld_LoadQuarterAttrs( body, x, z );
    tz = z / 16 - 1;
    tx = x / 16 - 1;
    if ( tz < 0 ) {
        tz = layer->rows + tz % layer->rows;
    }
    if ( tx < 0 ) {
        tx = layer->cols + tx % layer->cols;
    }
    for ( pz = tz * 16, i = 0; i < 6; i++, pz = ( pz + 8 ) % h ) {
        for ( px = tx * 16, j = 0; j < 6; j++, px = ( px + 8 ) % w ) {
            if ( body == &gameState.leader->body ) {
                if ( quarterAttrs[i][j] < 5 ) {
                    continue;
                }
            } else {
                if ( quarterAttrs[i][j] == 6 || quarterAttrs[i][j] == 0 ) {
                    continue;
                }
                if ( !( body->flags & BODYF_CARRIED ) && quarterAttrs[i][j] < 5 ) {
                    continue;
                }
            }
            cx = x - 4;
            ddx = cx - px;
            if ( ddx >= 0 ) {
                adx = ddx;
            } else {
                adx = -ddx;
            }
            cz = z - 12;
            ddz = cz - pz;
            if ( ddz >= 0 ) {
                adz = ddz;
            } else {
                adz = -ddz;
            }
            // R36: the <= tests are implied by the < tests; retail makes all four
            if ( adx <= hw && adz <= hd && adx < hw && adz < hd ) {
                if ( body == &gameState.leader->body && gameState.player->lift.actor == 0
                     && quarterAttrs[i][j] == 5 ) {
                    noCarryQuarters++;
                    continue;
                }
                if ( mode & 0x1 ) {
                    *dx = *dz = 0;
                    break;
                }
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
                z = body->z + body->centreZ + *dz + off;
                x = x < 0 ? layer->cols * 16 + x % ( layer->cols * 16 ) : x;
                z = z < 0 ? layer->rows * 16 + z % ( layer->rows * 16 ) : z;
            }
        }
    }
    if ( ( *dx | *dz ) == 0 ) {
        blocked = 1;
    }
    return blocked;
}

/*
================
Fld_LeaderHitsActor

Whether an actor (body flag 0x2 and one of 0x30001) overlaps the party leader's extent moved
by dx, dz; the leader's extent counts double while the player record's vehicle is set and its
vehicleKind is 1
================
*/
s32 Fld_LeaderHitsActor( s32 dx, s32 dz )
{
    fldPlace_t *leader;
    fldActor_t *actor;
    s32 found;
    s32 x;
    s32 z;
    s32 w;
    s32 d;
    s32 ax;
    s32 az;
    s32 i;
    s32 hw;
    s32 hd;
    s32 n;

    leader = gameState.leader;
    x = leader->body.x + leader->body.centreX + dx;
    z = leader->body.z + leader->body.centreZ + dz;
    n = actorCount;
    found = 0;
    if ( gameState.player->vehicle && gameState.player->vehicleKind == 1 ) {
        w = leader->body.width * 2;
        d = leader->body.depth * 2;
    } else {
        w = leader->body.width;
        d = leader->body.depth;
    }
    actor = fldActors;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( ( actor->body.flags & BODYF_SHOWN ) && ( actor->body.flags & BODYF_DRAWN ) ) {
            ax = x - ( actor->body.x + actor->body.centreX );
            if ( ax < 0 ) {
                ax = ( actor->body.x + actor->body.centreX ) - x;
            }
            az = z - ( actor->body.z + actor->body.centreZ );
            if ( az < 0 ) {
                az = ( actor->body.z + actor->body.centreZ ) - z;
            }
            hw = ( w + actor->body.width ) / 2;
            hd = ( d + actor->body.depth ) / 2;
            if ( ax < hw && az < hd ) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
