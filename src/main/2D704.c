// 2D704.c -- the field effects: the records fldEffects, spawned by kind (FLDFX_*) and run each
// frame, their handlers by kind (the tools' effects: Bombs, P-Glove, Guitar, Skates, Hanpan,
// Grapple, Tear Drop, Radar; the footprints, the dust and the pieces of a broken actor), and the
// ground under a place: quarter-tile attributes, the tile ahead, slopes and blocked steps
// (invented names, R7; unit name a placeholder, boundary evidence in reports/units.md)

#define GRAPPLE_ROPE_AS_ARRAY    /* decision R: see 13CAC.h */
#define MAIN_MENU_RING_AS_FIELDS /* decision N: see 472B0.h */
#include "common.h"
#include "main/main.h"
#include <rand.h>
#include <abs.h>

// BUG: 13CAC's RECT, declared here as a larger object of unknown size (decision R): this unit keeps
// its address in a register (Fld_EffectGrapple), which GCC 2.7 does only for an object that is not
// small data; 13CAC reaches the same RECT through $gp. US and EU exact with this view
extern RECT grappleRope[];   // RULE-EXCEPTION: R2, decision R
// BUG: the loose field grappleStepZ (sound of the menu record mainMenuRing), not the record
// (decision N): Fld_EffectGrapple stores it as a scalar of its own (EU orders that store so)
extern s16  grappleStepZ;   // RULE-EXCEPTION: R2, decision N (see above)

// this unit's .sdata
s32 effectFrames = 0;

s32 footprintTime;                     /* .sbss commons: this unit reaches them through $gp */
s32 footprintSide;
s32 bombCount;
s32 footprintCount;
s32 effectsMade;
s32 grappleReachX;
s32 grappleReachZ;
u16 groundAhead;

/* ===== The effect records ===== */

/*
================
Fld_ClearEffects

Frees the fldEffects records (with keep > 0, not those of kinds 12, 13 and 15), clears
effectsMade, bombCount, footprintCount and footprintTime, sets footprintSide and runs Fld_ResetTools
================
*/
void Fld_ClearEffects( s32 keep )
{
    fldEffect_t *rec;
    s32 i;

    effectsMade = 0;
    for ( i = 0, rec = fldEffects; i < 40; i++, rec++ ) {
        if ( keep <= 0
             || ( rec->kind != FLDFX_ORBIT && rec->kind != 13 && rec->kind != FLDFX_SKATES ) ) {
            rec->kind = 0;
        }
    }
    bombCount = 0;
    footprintCount = 0;
    footprintTime = 0;
    footprintSide = 1;
    Fld_ResetTools();
}

/*
================
Fld_GetEffect

Record i of fldEffects
================
*/
fldEffect_t *Fld_GetEffect( s32 i )
{
    return &fldEffects[i];
}

/* ===== An animation at a place (FLDFX_ANIM, FLDFX_RADAR_MARK) ===== */

/*
================
Fld_StartAnimEffect

Start handler (effectKinds): starts the record's animation id at entry arg2 (flags 0x200 for
kind 20); a record tied to an actor (unk_7C) with actor flag 0x100000 runs the actor's script
of kind def->kind (Fld_StartActorScript), unless breakScriptForced is clear and a script runs
already
================
*/
void Fld_StartAnimEffect( fldEffect_t *rec, s32 id, s32 arg2 )
{
    fldActor_t *actor;

    rec->unk_64 = 0;
    Fld_InitAnim( &rec->anim, id, arg2, 0, rec->kind == FLDFX_RADAR_MARK ? 0x200 : 0, 1 );
    rec->anim.depth = rec->place.body.layer;
    if ( rec->unk_7C >= 0 ) {
        actor = Fld_GetActor( rec->unk_7C );
        if ( breakScriptForced ) {
            if ( ( actor->flags & ACTF_BREAK_SCRIPT ) && actor->def->kind ) {
                Fld_StartActorScript( actor->def->kind, 0x1E2, actor );
            }
        } else {
            if ( ( actor->flags & ACTF_BREAK_SCRIPT ) && actor->def->kind
                 && fldMap.script == NULL ) {
                Fld_StartActorScript( actor->def->kind, 0x1E2, actor );
            }
        }
    }
}

/*
================
Fld_EffectAnim

Update handler: follows actor unk_7C when it has one (kind 20: 12 above it, and ends once the
actor's flag 0x2 is clear), places the draw area as Fld_EffectFootprint does, and ends when
Fld_RunAnim says so; counts the animation's hold while fldRunning is clear
================
*/
void Fld_EffectAnim( fldEffect_t *rec )
{
    fldLayer_t          *layer;
    fldBody_t           *body;
    fldActor_t          *actor;
    s32                 y;
    s32                 z;
    s32                 scale;
    s16                 sx;
    s16                 sy;

    layer = gameState.player->layer;
    body = &rec->place.body;
    if ( rec->unk_7C >= 0 ) {
        actor = Fld_GetActor( rec->unk_7C );
        rec->place.body.x = actor->body.x;
        z = actor->body.z;
        if ( rec->kind == FLDFX_RADAR_MARK ) {
            z -= 12;
        }
        rec->place.body.z = z;
        if ( rec->kind == FLDFX_RADAR_MARK && !( actor->body.flags & BODYF_SHOWN ) ) {
            rec->kind = 0;
        }
    }
    if ( worldMode ) {
        sx = ( ( ( body->x - layer->scrollX ) & FLD_WORLD_MASK ) - viewW / 2 ) * scaleX;
    } else {
        sx = ( body->x - layer->scrollX - viewW / 2 ) * scaleX;
    }
    rec->anim.pos.vx = sx;
    scale = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            y = ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - y ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2 ) * scale;
        }
    } else {
        sy = ( body->z - layer->scrollY - viewH / 2 ) * scale;
    }
    rec->anim.pos.vy = sy;
    if ( Fld_RunAnim( &rec->anim, body->y >> 5, -1, NULL ) ) {
        rec->kind = 0;
    }
    if ( fldRunning == 0 ) {
        rec->anim.hold++;
    }
}

/* ===== Scattered round a place (FLDFX_SCATTER, kinds 6..11) ===== */

/*
================
Fld_StartScatter

Start handler (effectKinds): sets the record up by kind from random bits (an offset dx, dz of 0..15
and a frame k), moving its start unk_70, unk_74 around its direction or a random one, then
starts its animation id at entry arg2 with the kind's flags (frame k & 3 unless the direction
was cleared to -1)
================
*/
void Fld_StartScatter( fldEffect_t *rec, s32 id, s32 arg2 )
{
    fldBody_t       *body;
    s32             r;
    s32             dx;
    s32             dz;
    s32             k;
    s32             flags;
    s32             angle;

    body = &rec->place.body;
    r = rand();
    flags = 0;
    dx = r & 0xF;
    dz = ( r >> 4 ) & 0xF;
    k = ( r >> 8 ) & 0xF;
    switch ( rec->kind ) {
    case FLDFX_SCATTER:
        rec->unk_70 += dx - 8;
        rec->unk_74 += dz - 8;
        body->y -= ( ( k & 3 ) + 4 ) * 32;
        break;
    case 6:
        angle = ( body->dir + ( ( effectFrames & 1 ) ? -6 : 6 ) ) * 170;
        rec->unk_70 += rsin( angle ) * dx / 4096;
        rec->unk_74 -= rcos( angle ) * dz / 4096;
        rec->unk_68 = 0;
        break;
    case 7:
        angle = ( body->dir + ( ( effectFrames & 1 ) ? -9 : 9 ) ) * 170;
        rec->unk_70 += rsin( angle ) / 512;
        rec->unk_74 -= rcos( angle ) / 512;
        body->dir = -1;
        break;
    case 8:
        angle = ( body->dir + ( ( effectFrames & 1 ) ? -6 : 6 ) ) * 170;
        rec->unk_70 += rsin( angle ) * dx / 4096;
        rec->unk_74 -= rcos( angle ) * dz / 4096;
        flags = 2;
        break;
    case 9:
        if ( VSYNC_EVERY( 0 ) ) {
            body->dir = frameTimer.vsyncs % 24;
        }
        angle = body->dir * 170;
        rec->unk_70 -= rsin( angle ) / 512;
        rec->unk_74 += rcos( angle ) / 512;
        rec->unk_68 = 0;
        break;
    case 10:
        if ( VSYNC_EVERY( 0 ) ) {
            body->dir = frameTimer.vsyncs % 24;
        }
        angle = body->dir * 170;
        rec->unk_70 -= rsin( angle ) / 1024;
        rec->unk_74 += rcos( angle ) / 1024;
        flags = 0x200;
        rec->unk_68 = -( ( rand() & 0x7F ) + 0x20 );
        body->dir = -1;
        break;
    case 11:
        if ( VSYNC_EVERY( 0 ) ) {
            body->dir = frameTimer.vsyncs % 24;
        }
        angle = body->dir * 170;
        rec->unk_70 -= rsin( angle ) / 1024;
        rec->unk_74 += rcos( angle ) / 1024;
        rec->unk_68 = ( rand() & 0x7F ) + 0x20;
        body->dir = -1;
        flags = 0x200;
        body->y = -rec->unk_68 * 32;
        break;
    }
    rec->unk_64 = ( body->dir >= 0 ) ? k & 3 : 0;
    Fld_InitAnim( &rec->anim, id, arg2, 0, flags, 1 );
    rec->anim.depth = body->layer;
}

/*
================
Fld_EffectScatter

Update handler: kinds 6 and 10 fall by unk_68 (counted down each frame), kind 11 too until it
is back at -32 and ends; then circles round unk_70, unk_74 at half the radius unk_64 in its
direction, places the draw area as Fld_EffectFootprint does, ends when Fld_RunAnim says so and
otherwise turns (unk_64 counts up) while it has a direction; counts hold while fldRunning is
clear
================
*/
void Fld_EffectScatter( fldEffect_t *rec )
{
    fldAnim_t       *anim;
    fldLayer_t      *layer;
    fldBody_t       *body;
    s32             angle;
    s32             r;
    s32             y;
    s32             scale;
    s16             sx;
    s16             sy;

    layer = gameState.player->layer;
    body = &rec->place.body;
    anim = &rec->anim;
    switch ( rec->kind ) {
    case 6:
    case 10:
        if ( fldRunning ) {
            rec->unk_68--;
            body->y += rec->unk_68;
        }
        break;
    case 11:
        if ( fldRunning ) {
            rec->unk_68--;
            body->y += rec->unk_68;
            if ( body->y >= -32 ) {
                rec->kind = 0;
                body->y = -32;
            }
        }
        break;
    }
    angle = body->dir * 170;
    r = rec->unk_64 >> 1;
    body->x = rec->unk_70 - rsin( angle ) * r / 4096;
    body->z = rec->unk_74 + rcos( angle ) * r / 4096;
    if ( worldMode ) {
        sx = ( ( ( body->x - layer->scrollX ) & FLD_WORLD_MASK ) - viewW / 2 ) * scaleX;
    } else {
        sx = ( body->x - layer->scrollX - viewW / 2 ) * scaleX;
    }
    anim->pos.vx = sx;
    scale = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            y = ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - y ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2 ) * scale;
        }
    } else {
        sy = ( body->z - layer->scrollY - viewH / 2 ) * scale;
    }
    anim->pos.vy = sy;
    if ( Fld_RunAnim( anim, body->y >> 5, -1, NULL ) ) {
        rec->kind = 0;
    } else if ( fldRunning && body->dir >= 0 ) {
        rec->unk_64++;
    }
    if ( fldRunning == 0 ) {
        anim->hold++;
    }
}

/* ===== The Bombs (FLDFX_BOMBS) ===== */

/*
================
Fld_StartBombs

Start handler (effectKinds): while fewer than 8 run (bombCount), plays sound 10 and starts the
record's animation 0x25A at entry 2 with a 0x18 x 0x18 extent, and effectShadow's at entry 0x13;
the record is freed otherwise
================
*/
void Fld_StartBombs( fldEffect_t *rec, s32 id, s32 arg2 )
{
    if ( bombCount < 8 ) {
        Snd_PlayPanned( 10, leaderScreenX );
        rec->unk_64 = 0;
        bombCount++;
        Fld_InitAnim( &rec->anim, 0x25A, 2, 0, 0, 1 );
        rec->place.body.depth = 0x18;
        rec->place.body.width = 0x18;
        rec->place.body.y = 0;
        rec->place.body.centreZ = 0;
        rec->place.body.centreX = 0;
        rec->anim.depth = rec->place.body.layer;
        Fld_InitAnim( &effectShadow, 0x25A, 0x13, 0, 2, 0 );
    } else {
        rec->kind = 0;
    }
}

/*
================
Fld_EffectBombs

Update handler: places the draw area as Fld_EffectFootprint does; when Fld_RunAnim says the drop has
landed, the first time (body flags 0) starts animation entry 3 of 0x25A at height -0x100 with
sound 9 and sets up every actor Fld_FindBreakable finds under it (its own animation, the splash of
Fld_BreakActor), and the second time ends the record; until then effectShadow follows it. Counts
the animation's hold while fldRunning is clear, with RUNF_SCRIPT before the landing, or while the
player runs action 9

The counter's increment stands in both arms of the last test: GCC 2.7 cross-jumps the two after
reload, but at allocation time anim has the two extra uses that put it ahead of body ($s2, $s3).
With one increment under an || chain the two registers swap
================
*/
void Fld_EffectBombs( fldEffect_t *rec )
{
    fldLayer_t          *layer;
    fldAnim_t           *anim;
    fldBody_t           *body;
    fldActor_t          *actor;
    s32                 i;
    s32                 y;
    s32                 scale;
    s16                 sx;
    s16                 sy;

    layer = gameState.player->layer;
    body = &rec->place.body;
    anim = &rec->anim;
    if ( worldMode ) {
        sx = ( ( ( body->x - layer->scrollX ) & FLD_WORLD_MASK ) - viewW / 2 ) * scaleX;
    } else {
        sx = ( body->x - layer->scrollX - viewW / 2 ) * scaleX;
    }
    anim->pos.vx = sx;
    scale = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            y = ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - y ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2 ) * scale;
        }
    } else {
        sy = ( body->z - layer->scrollY - viewH / 2 ) * scale;
    }
    anim->pos.vy = sy;
    if ( Fld_RunAnim( anim, body->y >> 5, -1, NULL ) ) {
        if ( body->flags == 0 ) {
            body->flags = 1;
            Fld_InitAnim( anim, 0x25A, 3, 0, 0, 1 );
            body->y = -0x100;
            Fld_RunAnim( anim, -8, -1, NULL );
            Snd_PlayPanned( 9, anim->pos.vx );
            i = 0;
            for ( ;; ) {
                i = Fld_FindBreakable( body, i );
                if ( i == 0 ) {
                    break;
                }
                actor = Fld_GetActor( i - 1 );
                Fld_InitAnim( &actor->anim, actor->def->altAnim / 100 + 400,
                               actor->def->altAnim % 100, 0, actor->anim.flags, 0 );
                scriptBlock.vars[14].n = -1;
                Fld_BreakActor( body, actor, actor->def->breakKind );
            }
        } else {
            rec->kind = 0;
            bombCount--;
        }
    } else if ( body->flags == 0 ) {
        effectShadow.pos.vx = anim->pos.vx;
        effectShadow.pos.vy = anim->pos.vy;
        effectShadow.pos.vz = anim->pos.vz;
        Fld_RunAnim( &effectShadow, 0, -1, NULL );
    }
    if ( fldRunning == 0 ) {
        anim->hold++;
    } else if ( ( ( runFlags & RUNF_SCRIPT ) && body->flags == 0 )
                || ( gameState.player->act.state != 0
                     && gameState.player->act.kind == TOOL_WATCH ) ) {
        anim->hold++;
    }
}

/* ===== The pieces that bounce (FLDFX_SHARD, FLDFX_PGLOVE) ===== */

/*
================
Fld_StartShard

Start handler (effectKinds): starts the record's animation id at entry arg2 (mirrored at random)
and sets it up from random bits: unk_64 0..3, unk_68 64..88 (unk_78 192 less), frame 0 and
hold 0..63, a 4 x 4 extent and a direction 0..23; then effectShadow's animation 0x13
================
*/
void Fld_StartShard( fldEffect_t *rec, s32 id, s32 arg2 )
{
    s32 r;

    r = rand();
    rec->unk_64 = ( r >> 10 ) & 3;
    Fld_InitAnim( &rec->anim, id, arg2, r & 1, 0, 0 );
    rec->unk_68 = ( ( ( r >> 12 ) & 3 ) + 8 ) * 8;
    rec->unk_78 = rec->unk_68 - 0xC0;
    rec->anim.frame = 0;
    rec->anim.hold = ( r >> 14 ) & 0x3F;
    rec->anim.depth = rec->place.body.layer;
    r = rand();
    rec->place.body.width = 4;
    rec->place.body.depth = 4;
    rec->unk_6C = 1;
    rec->place.body.centreX = 0;
    rec->place.body.centreZ = 0;
    rec->place.body.dir = r % 24;
    Fld_InitAnim( &effectShadow, 0x25A, 0x13, 0, 2, 0 );
}

/*
================
Fld_EffectShard

Update handler: circles round unk_70, unk_74 at half the radius unk_64 in the body's direction, held
back by Fld_BlockStep (the circle stops growing while it is), places the draw area as
Fld_EffectFootprint does, and on odd counts of unk_6C draws itself and effectShadow at its place.
While fldRunning is set it rises (body flags 0: by unk_68, slowing by 4), then falls back to the
ground (1, 2: speeding up by 4) and bounces with half the speed unk_78, shrinking the circle on odd
counts once bouncing; it ends when the bounce speed is 0
================
*/
void Fld_EffectShard( fldEffect_t *rec )
{
    fldLayer_t      *layer;
    fldBody_t       *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;
    s32             moved;
    s32             y;
    s32             scale;
    s16             sx;
    s16             sy;

    layer = gameState.player->layer;
    body = &rec->place.body;
    x = -( rsin( body->dir * 170 ) * ( rec->unk_64 >> 1 ) ) / 4096;
    dx = x;
    z = rcos( body->dir * 170 ) * ( rec->unk_64 >> 1 ) / 4096;
    dz = z;
    body->x = rec->unk_70;
    body->z = rec->unk_74;
    Fld_BlockStep( body, &dx, &dz, 2 );
    moved = 0;
    if ( x != dx || z != dz ) {
        moved = 1;
    }
    body->x = rec->unk_70 + dx;
    body->z = rec->unk_74 + dz;
    if ( worldMode ) {
        sx = ( ( ( body->x - layer->scrollX ) & FLD_WORLD_MASK ) - viewW / 2 ) * scaleX;
    } else {
        sx = ( body->x - layer->scrollX - viewW / 2 ) * scaleX;
    }
    rec->anim.pos.vx = sx;
    scale = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            y = ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - y ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2 ) * scale;
        }
    } else {
        sy = ( body->z - layer->scrollY - viewH / 2 ) * scale;
    }
    rec->anim.pos.vy = sy;
    if ( rec->unk_6C & 1 ) {
        Fld_RunAnim( &rec->anim, body->y >> 5, -1, NULL );
        effectShadow.pos.vx = rec->anim.pos.vx;
        effectShadow.pos.vy = rec->anim.pos.vy;
        effectShadow.pos.vz = rec->anim.pos.vz;
        Fld_RunAnim( &effectShadow, 0, -1, NULL );
    }
    if ( fldRunning ) {
        if ( !moved ) {
            rec->unk_64++;
        }
        switch ( body->flags ) {
        case 0:
            rec->unk_68 -= 4;
            body->y -= rec->unk_68;
            if ( rec->unk_68 <= 0 ) {
                body->flags++;
            }
            break;
        case 2:
            rec->unk_6C++;
            if ( rec->unk_6C & 1 ) {
                rec->unk_64--;
            }
            // fall through
        case 1:
            rec->unk_68 += 4;
            body->y += rec->unk_68;
            if ( body->y >= 0 ) {
                body->y = 0;
                rec->unk_78 /= 2;
                rec->unk_68 = rec->unk_78;
                if ( rec->unk_68 == 0 ) {
                    rec->kind = 0;
                }
                body->flags = 2;
            }
            break;
        }
    } else {
        rec->anim.hold++;
    }
}

/*
================
Fld_StartPGlove

Start handler (effectKinds): like Fld_StartShard (unk_64 1..3 here), with a random direction and
the extent of the actor the record is tied to (unk_7C); starts its animation id at entry arg2
and effectShadow's at entry 0x13
================
*/
void Fld_StartPGlove( fldEffect_t *rec, s32 id, s32 arg2 )
{
    fldActor_t *actor;
    fldBody_t *body;
    s32 r;

    r = rand();
    body = &rec->place.body;
    rec->unk_64 = ( r >> 10 ) & 3;
    if ( rec->unk_64 == 0 ) {
        rec->unk_64 = 3;
    }
    rec->unk_68 = ( ( ( r >> 12 ) & 3 ) + 8 ) * 8;
    rec->unk_78 = rec->unk_68 - 0xC0;
    rec->anim.frame = 0;
    rec->anim.hold = ( r >> 14 ) & 0x3F;
    r = rand();
    rec->unk_6C = 1;
    body->dir = r % 24;
    if ( rec->unk_7C >= 0 ) {
        actor = Fld_GetActor( rec->unk_7C );
    } else {
        actor = NULL;
    }
    // BUG: with no actor (unk_7C < 0) this reads through NULL (R36: as retail)
    body->centreX = actor->body.centreX;
    body->centreZ = actor->body.centreZ;
    body->width = actor->body.width;
    body->depth = actor->body.depth;
    Fld_InitAnim( &rec->anim, id, arg2, 0, 0, 0 );
    rec->anim.depth = body->layer;
    Fld_InitAnim( &effectShadow, 0x25A, 0x13, 0, 2, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/2D704", Fld_EffectPGlove);
#ifdef NON_MATCHING
/*
================
Fld_EffectPGlove

Update handler: Fld_EffectShard without effectShadow, drawn every frame

NON_MATCHING, MATCH-PENDING by review (2026-12-01): byte-exact only with the constant flag
below (draw = 1, tested right away), which is a fakematch (R17): the flag carries no meaning
and only steers the register. What it shows: retail's state switch compares with a 1 that
lives in $s2, a call-saved register, so in the original a value of 1 was live across the draw
call. Sibling Fld_EffectShard tests a real flag, rec->unk_6C & 1, at that spot, so the original
may have had a real condition there. Without the flag the 1 is loaded into $v0 at the compare
(3 of 276 words); a flag that is set and not tested is dropped
Lane 79 (2026-12-12): EU (cdk) is exact with the flag and 4 words off without it, so EU also
has a value of 1 live there; still held, no decision covers a constant flag and no meaningful
source for the 1 was found
================
*/
void Fld_EffectPGlove( fldEffect_t *rec )
{
    fldLayer_t      *layer;
    fldBody_t       *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;
    s32             moved;
    s32             draw;
    s32             y;
    s32             scale;
    s16             sx;
    s16             sy;

    layer = gameState.player->layer;
    body = &rec->place.body;
    x = -( rsin( body->dir * 170 ) * ( rec->unk_64 >> 1 ) ) / 4096;
    dx = x;
    z = rcos( body->dir * 170 ) * ( rec->unk_64 >> 1 ) / 4096;
    dz = z;
    body->x = rec->unk_70;
    body->z = rec->unk_74;
    Fld_BlockStep( body, &dx, &dz, 2 );
    moved = 0;
    if ( x != dx || z != dz ) {
        moved = 1;
    }
    body->x = rec->unk_70 + dx;
    body->z = rec->unk_74 + dz;
    if ( worldMode ) {
        sx = ( ( ( body->x - layer->scrollX ) & FLD_WORLD_MASK ) - viewW / 2 ) * scaleX;
    } else {
        sx = ( body->x - layer->scrollX - viewW / 2 ) * scaleX;
    }
    rec->anim.pos.vx = sx;
    scale = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            y = ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - y ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2 ) * scale;
        }
    } else {
        sy = ( body->z - layer->scrollY - viewH / 2 ) * scale;
    }
    rec->anim.pos.vy = sy;
    draw = 1;
    if ( draw ) {
        Fld_RunAnim( &rec->anim, body->y >> 5, -1, NULL );
    }
    if ( fldRunning ) {
        if ( !moved ) {
            rec->unk_64++;
        }
        switch ( body->flags ) {
        case 0:
            rec->unk_68 -= 4;
            body->y -= rec->unk_68;
            if ( rec->unk_68 <= 0 ) {
                body->flags++;
            }
            break;
        case 2:
            rec->unk_6C++;
            if ( rec->unk_6C & 1 ) {
                rec->unk_64--;
            }
            // fall through
        case 1:
            rec->unk_68 += 4;
            body->y += rec->unk_68;
            if ( body->y >= 0 ) {
                body->y = 0;
                rec->unk_78 /= 2;
                rec->unk_68 = rec->unk_78;
                if ( rec->unk_68 == 0 ) {
                    rec->kind = 0;
                }
                body->flags = 2;
            }
            break;
        }
    } else {
        rec->anim.hold++;
    }
}
#endif

/* ===== The footprints (FLDFX_FOOTPRINT) ===== */

/*
================
Fld_SetFootprints

Sets footprintTime
================
*/
void Fld_SetFootprints( s32 n )
{
    footprintTime = n;
}

/*
================
Fld_GetFootprints

footprintTime
================
*/
s32 Fld_GetFootprints( void )
{
    return footprintTime;
}

/*
================
Fld_StartFootprint

Start handler (effectKinds): while fewer than 20 run (footprintCount) and footprintTime is set,
moves the record by its direction's footprintDX, footprintDZ offsets (on the side footprintSide,
which flips each time), starts its animation id at the direction's footprintAnims entry (one more on
the negative side) and colours it grey footprintTime; the record is freed otherwise
================
*/
void Fld_StartFootprint( fldEffect_t *rec, s32 id, s32 arg2 )
{
    if ( footprintCount < 20 && footprintTime != 0 ) {
        rec->place.body.x += footprintDX[rec->place.body.dir] * footprintSide;
        rec->place.body.z += footprintDZ[rec->place.body.dir] * footprintSide - 4;
        rec->unk_6C = 0x80;
        Fld_InitAnim( &rec->anim, id, footprintAnims[rec->place.body.dir] + ( footprintSide < 1 ),
                       footprintFlips[rec->place.body.dir], 10, 0 );
        rec->anim.r = rec->anim.g = rec->anim.b = footprintTime;
        rec->anim.depth = rec->place.body.layer;
        footprintCount++;
        footprintSide = -footprintSide;
    } else {
        rec->kind = 0;
    }
}

/*
================
Fld_EffectFootprint

Update handler: places the draw area like Fld_PlaceAnim, but wrapped to the 0x1000 map with
worldMode set and, with its flag 0x80, on a sine wave in y (period viewRows); with fldRunning set
unk_6C counts down and, once at or below the animation's r, the colour fades by one a frame until
the record ends below 2

Each arm computes the whole product, as in 281D4's Fld_ActorWander: GCC 2.7 cross-jumps the two
arms' common tail (the halving, the scale load, the multiply), which gives retail's registers
and schedule. The fade is written with -= 1 (x-- gives another store order)
================
*/
void Fld_EffectFootprint( fldEffect_t *rec )
{
    fldLayer_t *layer;
    fldBody_t *body;
    s32 y;
    s32 scale;
    s16 sx;
    s16 sy;

    layer = gameState.player->layer;
    body = &rec->place.body;
    if ( worldMode ) {
        sx = ( ( ( body->x - layer->scrollX ) & FLD_WORLD_MASK ) - viewW / 2 ) * scaleX;
    } else {
        sx = ( body->x - layer->scrollX - viewW / 2 ) * scaleX;
    }
    rec->anim.pos.vx = sx;
    scale = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            y = ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - y ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2 ) * scale;
        }
    } else {
        sy = ( body->z - layer->scrollY - viewH / 2 ) * scale;
    }
    rec->anim.pos.vy = sy;
    Fld_RunAnim( &rec->anim, 0, -1, NULL );
    if ( fldRunning != 0 && --rec->unk_6C <= rec->anim.r ) {
        rec->anim.r -= 1;
        rec->anim.g -= 1;
        rec->anim.b -= 1;
        if ( rec->anim.r < 2 ) {
            rec->kind = 0;
            footprintCount--;
        }
    }
}

/* ===== Circling the leader (FLDFX_ORBIT) ===== */

/*
================
Fld_StartOrbit

Start handler: the body's y -0x300, a random angle in its centreX and centreZ, unk_64 160,
unk_6C 1, unk_68 0; sets up the animation of resource id
================
*/
void Fld_StartOrbit( fldEffect_t *rec, s32 id, s32 arg2 )
{
    rec->place.body.y = -0x300;
    rec->place.body.centreX = rec->place.body.centreZ = rand() & 0xFFF;
    rec->unk_64 = 160;
    rec->unk_6C = 1;
    rec->unk_68 = 0;
    Fld_InitAnim( &rec->anim, id, arg2, 0, 0, 0 );
}

/*
================
Fld_EffectOrbit

Update handler: circles at radius unk_64 round the leader's place unk_68 frames back (leaderTrailX,
leaderTrailZ), on the leader's layer, and places the draw area as Fld_EffectFootprint does, drawn
while the leader has flag 0x1. While fldRunning is set it turns its angles by 0x40 and falls one
place further back every eighth frame (at most 15) while the leader is not at the place before its
own, else comes one place nearer (at least 1); while the player's spellTime is positive or curse
negative the circle shrinks to 8 (16 with worldMode clear), then counts spellTime down while curse
is positive; otherwise it grows and ends past 160, clearing curse
================
*/
void Fld_EffectOrbit( fldEffect_t *rec )
{
    fldLayer_t      *layer;
    fldBody_t       *body;
    s32             y;
    s32             scale;
    s16             sx;
    s16             sy;

    layer = gameState.player->layer;
    body = &rec->place.body;
    rec->unk_70 = leaderTrailX[rec->unk_68];
    rec->unk_74 = leaderTrailZ[rec->unk_68];
    body->x = rec->unk_70 - rsin( body->centreX ) * rec->unk_64 / 4096;
    body->z = rec->unk_74 + rcos( body->centreZ ) * rec->unk_64 / 4096;
    body->layer = gameState.leader->body.layer;
    if ( worldMode ) {
        sx = ( ( ( body->x - layer->scrollX ) & FLD_WORLD_MASK ) - viewW / 2 ) * scaleX;
    } else {
        sx = ( body->x - layer->scrollX - viewW / 2 ) * scaleX;
    }
    rec->anim.pos.vx = sx;
    scale = scaleY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            y = ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) * ( 0x400 / viewRows ) / 16;
            sy = ( -rsin( 0x400 - y ) * viewH / 4096 + viewH / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( body->z - layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2 ) * scale;
        }
    } else {
        sy = ( body->z - layer->scrollY - viewH / 2 ) * scale;
    }
    rec->anim.pos.vy = sy;
    rec->anim.depth = body->layer;
    if ( gameState.leader->body.flags & BODYF_IN_VIEW ) {
        Fld_RunAnim( &rec->anim, body->y >> 5, -1, NULL );
    }
    if ( fldRunning ) {
        body->centreX = ( body->centreX + 0x40 ) & 0xFFF;
        body->centreZ = ( body->centreZ + 0x40 ) & 0xFFF;
        if ( leaderTrailX[rec->unk_68 - 1] != gameState.leader->body.x
             || leaderTrailZ[rec->unk_68 - 1] != gameState.leader->body.z ) {
            if ( VSYNC_EVERY( 7 ) && rec->unk_68 < 15 ) {
                rec->unk_68++;
            }
        } else if ( rec->unk_68 >= 2 ) {
            rec->unk_68--;
        }
        if ( gameState.player->spellTime > 0 || gameState.player->curse < 0 ) {
            if ( rec->unk_64 > ( worldMode ? 8 : 16 ) ) {
                rec->unk_64--;
            } else if ( gameState.player->curse > 0 ) {
                gameState.player->spellTime--;
            }
        } else {
            rec->unk_64++;
            if ( rec->unk_64 > 160 ) {
                rec->kind = 0;
                gameState.player->curse = 0;
            }
        }
    } else {
        rec->anim.hold++;
    }
}

/* ===== Placing an animation ===== */

/*
================
Fld_PlaceAnim

Places anim's draw area (pos.vx, pos.vy) at body's place on layer, centred on the screen
(viewW x viewH) and scaled by scaleX, scaleY
================
*/
void Fld_PlaceAnim( fldAnim_t *anim, fldBody_t *body, fldLayer_t *layer )
{
    anim->pos.vx = ( body->x - layer->scrollX - viewW / 2 ) * scaleX;
    anim->pos.vy = ( body->z - layer->scrollY - viewH / 2 ) * scaleY;
}

/* ===== The Guitar (FLDFX_GUITAR) ===== */

/*
================
Fld_StartGuitar

Start handler for Fld_EffectGuitar: at the party leader's place (z doubled), fracZ 0, a life of 64
frames (unk_74), a random fall fracX (-3..4) and sway unk_70 (8..23 either way); sets up the
animation of resource id
================
*/
void Fld_StartGuitar( fldEffect_t *rec, s32 id, s32 arg2 )
{
    fldBody_t *leader;
    s32 sway;

    leader = &gameState.leader->body;
    rec->place.body.centreX = leader->x;
    rec->place.body.centreZ = leader->z * 2;
    rec->place.body.fracZ = 0;
    rec->unk_74 = 64;
    rec->place.body.fracX = ( rand() & 7 ) - 3;
    sway = rand() & 0xF;
    sway += 8;
    if ( !( rand() & 1 ) ) {
        sway = -sway;
    }
    rec->unk_70 = sway;
    Fld_InitAnim( &rec->anim, id, arg2, 0, 0x200, 0 );
}

/*
================
Fld_EffectGuitar

Update handler: the body's place from centreX + fracZ / 64 and centreZ / 2 - fracX / 32, on the
leader's layer, drawn at height y / 32. With fldRunning set, fracZ grows by unk_74, which
counts down to the end of the record; meanwhile centreZ falls and fracX sways by unk_70, which
turns round at 0 to a random 8..23 the other way
================
*/
void Fld_EffectGuitar( fldEffect_t *rec )
{
    fldLayer_t *layer = gameState.player->layer;

    rec->place.body.x = rec->place.body.centreX + ( rec->place.body.fracZ >> 6 );
    rec->place.body.z = ( rec->place.body.centreZ >> 1 ) - ( rec->place.body.fracX >> 5 );
    rec->place.body.layer = gameState.leader->body.layer;
    Fld_PlaceAnim( &rec->anim, &rec->place.body, layer );
    rec->anim.depth = rec->place.body.layer;
    Fld_RunAnim( &rec->anim, rec->place.body.y >> 5, -1, NULL );
    if ( fldRunning != 0 ) {
        rec->place.body.fracZ += rec->unk_74;
        if ( --rec->unk_74 == 0 ) {
            rec->kind = 0;
        } else {
            rec->place.body.centreZ--;
            rec->place.body.fracX += rec->unk_70;
            if ( rec->unk_70 > 0 ) {
                if ( --rec->unk_70 == 0 ) {
                    rec->unk_70 = -( ( rand() & 0xF ) + 8 );
                }
            } else {
                if ( ++rec->unk_70 == 0 ) {
                    rec->unk_70 = ( rand() & 0xF ) + 8;
                }
            }
        }
    }
}

/* ===== The Skates (FLDFX_SKATES) ===== */

/*
================
Fld_StartSkates

Start handler: the body's centreX, centreZ from the party leader's place, unk_6C from
skatesIndex; sets up the animation of resource id
================
*/
void Fld_StartSkates( fldEffect_t *rec, s32 id, s32 arg2 )
{
    fldBody_t *leader;

    leader = &gameState.leader->body;
    rec->place.body.centreX = leader->x;
    rec->place.body.centreZ = leader->z;
    rec->unk_6C = skatesIndex;
    Fld_InitAnim( &rec->anim, id, arg2, 0, 0, 0 );
}

/*
================
Fld_EffectSkates

Update handler: the body at the leader's place unk_6C frames ago (leaderTrailX, leaderTrailZ) on
the leader's layer, with the player's animation (resId, entry, and flags | 0x18); the record
ends when the player's act.state is 0
================
*/
void Fld_EffectSkates( fldEffect_t *rec )
{
    fldLayer_t *layer = gameState.player->layer;

    rec->place.body.x = leaderTrailX[14 - rec->unk_6C];
    rec->place.body.z = leaderTrailZ[14 - rec->unk_6C];
    rec->place.body.layer = gameState.leader->body.layer;
    Fld_PlaceAnim( &rec->anim, &rec->place.body, layer );
    rec->anim.depth = rec->place.body.layer;
    rec->anim.resId = gameState.player->anim.resId;
    rec->anim.entry = gameState.player->anim.entry;
    rec->anim.flags = gameState.player->anim.flags | 0x18;
    Fld_RunAnim( &rec->anim, rec->place.body.y >> 5, -1, NULL );
    if ( gameState.player->act.state == 0 ) {
        rec->kind = 0;
    }
}

/* ===== The Hanpan (FLDFX_HANPAN) ===== */

/*
================
Fld_StartHanpan

Start handler (effectKinds): a 12 x 12 extent raised by 4, speed 3, unk_6C from hanpanIndex;
starts its animation id at its direction's hanpanAnims entry less 5, and effectShadow's at entry
0x13; with unk_6C clear, fills the 16 entries of the trail (hanpanTrailX, hanpanTrailZ,
hanpanTrailDirs, hanpanTrailAnims) with its place, direction and animation entry
================
*/
void Fld_StartHanpan( fldEffect_t *rec, s32 id, s32 arg2 )
{
    fldBody_t *body;
    s32 i;

    body = &rec->place.body;
    body->speed = 3;
    body->centreZ = -4;
    rec->unk_68 = 0;
    body->fracX = 0;
    body->fracZ = 0;
    body->centreX = 0;
    body->width = 12;
    body->depth = 12;
    rec->unk_6C = hanpanIndex;
    Fld_InitAnim( &rec->anim, id, hanpanAnims[body->dir] - 5,
                   hanpanFlips[body->dir], 0, 0 );
    rec->anim.depth = body->layer;
    Fld_InitAnim( &effectShadow, 0x25A, 0x13, 0, 2, 0 );
    if ( rec->unk_6C == 0 ) {
        for ( i = 0; i < 16; i++ ) {
            hanpanTrailX[i] = body->x;
            hanpanTrailZ[i] = body->z;
            hanpanTrailDirs[i] = body->dir;
            hanpanTrailAnims[i] = rec->anim.entry;
        }
    }
    rec->unk_7C = 15;
}

/*
================
Fld_EffectHanpan

Update handler of the pushed block and the blocks that follow it in a train (unk_6C, their place
in it; Fld_StartHanpan sets them up). The first (unk_6C 0) steps by state unk_68 while fldRunning
is set: 0 slides by its speed speed in its direction, the remainder in fracX and fracZ,
stops at an actor it hits (touched; with flag 0x80004000 the actor's script id goes to
scriptBlock slot 12 and it plays sound 0x1E1, with flag 0x8000000 the block snaps onto it, sound
0x1E5 with flag 0x40000; both go to state 3 with sound 0x1E7), at a wall (Fld_BlockStep) or at
the screen edge, and then turns to circle the leader at its distance; 1 closes in on the leader
by speed a frame until 2, which sits on the leader for unk_7C frames and ends the record; 3
waits for the script (fldMap) and goes on to 1 with sounds 0x1E6 and 0x1E7. A turn starts
the animation of its direction less 5 (10 after a hit). The others take their place, direction
and animation from the trail, four entries apart. The first shifts the trail by one each frame
and puts its own place at the end; all draw while on screen (the others only while they move)
================
*/
void Fld_EffectHanpan( fldEffect_t *rec )
{
    fldLayer_t          *layer;
    fldPlace_t          *place;
    fldActor_t          *actor;
    s32                 draw;
    s32                 moved;
    s32                 step;
    s32                 x;
    s32                 z;
    s32                 dx;
    s32                 dz;
    s32                 sx;
    s32                 sy;
    s32                 r;
    s32                 i;
    s32                 hit;
    s32                 sound;

    draw = 1;
    moved = 0;
    layer = gameState.player->layer;
    place = &rec->place;
    if ( rec->unk_6C == 0 ) {
        step = 0;
        switch ( rec->unk_68 ) {
        case 0:
            if ( fldRunning ) {
                place->body.fracX += ( rsin( place->body.dir / 3 << 9 ) << 4 )
                                     * place->body.speed / 4096;
                place->body.fracZ += ( rcos( place->body.dir / 3 << 9 ) << 4 )
                                     * place->body.speed / 4096;
                dx = place->body.fracX / 16;
                x = dx;
                dz = -place->body.fracZ / 16;
                z = dz;
                place->body.fracX %= 16;
                place->body.fracZ %= 16;
                if ( gameState.player->escape == 0 ) {
                    hit = Fld_MoveAgainstActors( &place->body, 0x88000000, &dx, &dz );
                    if ( hit > 0 ) {
                        place->touched = hit;
                        actor = Fld_GetActor( hit - 1 );
                        if ( actor->flags & ( ACTF_CHEST | ACTF_LOOSE ) ) {
                            if ( ( actor->flags & ACTF_CHEST ) || actor->def->item != -1 ) {
                                if ( runFlags & RUNF_SCRIPT ) {
                                    moved = 1;
                                } else {
                                    scriptBlock.vars[12].n = actor->def->item;
                                    sound = 0x1E1;
                                    Fld_StartActorScript( actor->def->kind, sound, actor );
                                    moved = 3;
                                    Game_SetFlag( 0x1E7 );
                                    rec->unk_68 = 3;
                                }
                            }
                        } else if ( actor->flags & ACTF_HANPAN ) {
                            if ( runFlags & RUNF_SCRIPT ) {
                                moved = 1;
                            } else {
                                place->body.x = actor->body.x;
                                place->body.z = actor->body.z;
                                sound = -1;
                                if ( actor->flags & ACTF_TOUCH_SCRIPT ) {
                                    sound = 0x1E5;
                                }
                                Fld_StartActorScript( actor->def->kind, sound, actor );
                                moved = 3;
                                Game_SetFlag( 0x1E7 );
                                rec->unk_68 = 3;
                            }
                        } else {
                            moved = 1;
                        }
                    }
                } else {
                    moved = 1;
                }
                if ( rec->unk_68 == 0 ) {
                    Fld_BlockStep( &place->body, &dx, &dz, 2 );
                    if ( x != dx || z != dz ) {
                        moved = 1;
                        if ( ABS( dx ) >= 9 ) {
                            dx = 0;
                        }
                        if ( ABS( dz ) >= 9 ) {
                            dz = 0;
                        }
                    } else {
                        place->body.x += x;
                        place->body.z += z;
                    }
                    sx = ( place->body.x - layer->scrollX - viewW / 2 ) * scaleX;
                    sy = ( place->body.z - layer->scrollY - viewH / 2 ) * scaleY;
                    if ( sx <= -viewW / 2 || sx >= viewW / 2
                         || sy <= -viewH / 2 || sy >= viewH / 2 ) {
                        moved = 1;
                    }
                }
                if ( moved ) {
                    rec->unk_68 = moved;
                    dx = place->body.x + dx - gameState.leader->body.x;
                    dz = place->body.z + dz - gameState.leader->body.z;
                    rec->unk_64 = ratan2( -dx, dz );
                    rec->unk_78 = SquareRoot0( dx * dx + dz * dz );
                    place->body.x = gameState.leader->body.x
                                  - rsin( rec->unk_64 ) * rec->unk_78 / 4096;
                    place->body.z = gameState.leader->body.z
                                  + rcos( rec->unk_64 ) * rec->unk_78 / 4096;
                    rec->unk_64 = ( rec->unk_64 + 0x1000 ) % 0x1000;
                    if ( rec->unk_64 * 3 / 512 != place->body.dir ) {
                        place->body.dir = rec->unk_64 * 3 / 512;
                        step = 5;
                        if ( moved == 3 ) {
                            step = 10;
                        }
                    }
                }
            }
            break;
        case 1:
            if ( fldRunning ) {
                rec->unk_78 -= place->body.speed;
                if ( rec->unk_78 > 0 ) {
                    dx = place->body.x - gameState.leader->body.x;
                    dz = place->body.z - gameState.leader->body.z;
                    rec->unk_64 = ratan2( -dx, dz );
                    r = SquareRoot0( dx * dx + dz * dz );
                    if ( r < rec->unk_78 ) {
                        rec->unk_78 = r - place->body.speed;
                    }
                    place->body.x = gameState.leader->body.x
                                  - rsin( rec->unk_64 ) * rec->unk_78 / 4096;
                    place->body.z = gameState.leader->body.z
                                  + rcos( rec->unk_64 ) * rec->unk_78 / 4096;
                    rec->unk_64 = ( rec->unk_64 + 0x1000 ) % 0x1000;
                    if ( rec->unk_64 * 3 / 512 != place->body.dir ) {
                        place->body.dir = rec->unk_64 * 3 / 512;
                        step = 5;
                    }
                } else {
                    rec->unk_68 = 2;
                }
            }
            break;
        case 2:
            if ( fldRunning ) {
                place->body.x = gameState.leader->body.x;
                place->body.z = gameState.leader->body.z;
                if ( rec->unk_7C != 0 ) {
                    rec->unk_7C--;
                } else {
                    rec->kind = 0;
                }
            }
            draw = 0;
            break;
        case 3:
            if ( fldMap.script == NULL ) {
                step = 5;
                rec->unk_68 = 1;
                actor = Fld_GetActor( place->touched - 1 );
                if ( ( actor->flags & ACTF_HANPAN )
                     && ( ( actor->flags & ACTF_TOUCH_SCRIPT ) && fldMap.script == NULL ) ) {
                    Fld_StartActorScript( actor->def->kind, 0x1E6, actor );
                    Game_SetFlag( 0x1E7 );
                }
            }
            break;
        }
        if ( step != 0 ) {
            Fld_InitAnim( &rec->anim, rec->anim.resId, hanpanAnims[place->body.dir] - step,
                           hanpanFlips[place->body.dir], 0, 0 );
        }
    } else if ( hanpanTrailX[15 - rec->unk_6C * 4] == 0 ) {
        rec->kind = 0;
        draw = 0;
    } else if ( fldRunning ) {
        place->body.x = hanpanTrailX[15 - rec->unk_6C * 4];
        place->body.z = hanpanTrailZ[15 - rec->unk_6C * 4];
        if ( rec->anim.entry != hanpanTrailAnims[15 - rec->unk_6C * 4]
             || place->body.dir != hanpanTrailDirs[15 - rec->unk_6C * 4] ) {
            place->body.dir = hanpanTrailDirs[15 - rec->unk_6C * 4];
            Fld_InitAnim( &rec->anim, rec->anim.resId, hanpanTrailAnims[15 - rec->unk_6C * 4],
                           hanpanFlips[place->body.dir], 0, 0 );
        }
        rec->anim.flags |= 0x18;
    }
    if ( fldRunning && rec->unk_6C == 0 ) {
        for ( i = 0; i < rec->unk_7C; i++ ) {
            hanpanTrailX[i] = hanpanTrailX[i + 1];
            hanpanTrailZ[i] = hanpanTrailZ[i + 1];
            hanpanTrailDirs[i] = hanpanTrailDirs[i + 1];
            hanpanTrailAnims[i] = hanpanTrailAnims[i + 1];
        }
        if ( rec->unk_68 == 2 ) {
            hanpanTrailX[i] = 0;
            hanpanTrailZ[i] = 0;
            hanpanTrailDirs[i] = 0;
            hanpanTrailAnims[i] = 0;
        } else {
            hanpanTrailX[i] = place->body.x;
            hanpanTrailZ[i] = place->body.z;
            hanpanTrailDirs[i] = place->body.dir;
            hanpanTrailAnims[i] = rec->anim.entry;
        }
    }
    if ( draw ) {
        Fld_PlaceAnim( &rec->anim, &place->body, layer );
        if ( rec->anim.pos.vx > cullLeft && rec->anim.pos.vx < cullRight
             && rec->anim.pos.vy > cullTop && rec->anim.pos.vy < cullBottom ) {
            if ( rec->unk_6C == 0 ) {
                Fld_RunAnim( &rec->anim, place->body.y >> 5, -1, NULL );
                if ( rec->unk_68 == 3 ) {
                    effectShadow.pos.vx = rec->anim.pos.vx;
                    effectShadow.pos.vy = rec->anim.pos.vy;
                    effectShadow.pos.vz = rec->anim.pos.vz;
                    Fld_RunAnim( &effectShadow, 0, -1, NULL );
                }
            } else if ( place->body.x != hanpanTrailX[rec->unk_7C]
                        || place->body.z != hanpanTrailZ[rec->unk_7C] ) {
                Fld_RunAnim( &rec->anim, place->body.y >> 5, -1, NULL );
            }
        }
    }
}

/* ===== The Grapple (FLDFX_GRAPPLE) ===== */

/*
================
Fld_StartGrapple

Start handler (effectKinds): a 4 x 4 extent raised by 4, unk_6C from grappleIndex, the start place
kept in unk_70, unk_74; starts its animation id at its direction's grappleAnims, grappleFlips
entries (or at entry arg2 with flags 0x20 when unk_6C is set), and clears grappleReachX,
grappleReachZ and the rect grappleRope with grappleState set
================
*/
void Fld_StartGrapple( fldEffect_t *rec, s32 id, s32 arg2 )
{
    fldBody_t *body;

    body = &rec->place.body;
    body->speed = 5;
    body->centreZ = -4;
    body->width = 4;
    body->depth = 4;
    rec->unk_6C = grappleIndex;
    rec->unk_68 = 0;
    rec->unk_64 = 0;
    body->fracX = 0;
    body->fracZ = 0;
    body->centreX = 0;
    rec->unk_70 = body->x;
    rec->unk_74 = body->z;
    if ( rec->unk_6C == 0 ) {
        Fld_InitAnim( &rec->anim, id, grappleAnims[body->dir], grappleFlips[body->dir], 0, 0 );
    } else {
        Fld_InitAnim( &rec->anim, id, arg2, 0, 0x20, 0 );
    }
    rec->anim.depth = body->layer;
    grappleState = 1;
    grappleReachX = 0;
    grappleReachZ = 0;
    grappleRope[0].h = 0;
    grappleRope[0].w = 0;
    grappleRope[0].y = 0;
    grappleRope[0].x = 0;
}

/*
================
Fld_EffectGrapple

Update handler of a block on the grappleState slide (the record that leads, unk_6C 0, and the ones
that follow it). While fldRunning is set: the leader swings out by its speed speed in its
direction for 30 frames (unk_68 0), back again until unk_64 is 0 (1, then it ends), or waits for
grappleState 3 (2). While it runs it moves by whole tiles of the swing, the remainder kept in
fracX and fracZ: an actor with flag 0x2000000 that it hits starts the slide (state 2, sound
0x10), flag 0x4000000 sound 0x1E7; blocked it returns (a splash and sound 0x29), else it
carries the slide offset grappleReachX, grappleReachZ; off screen it returns. The followers copy the
slide: grappleState 1 starts the RECT grappleRope from 0, 0 towards the offset, 2 steps its x and
y by the swing until they reach it (then 3, and ends the record), 0 ends it. Drawn while on
screen

The followers' step of grappleRope (case 2's else) reaches its x through the address in a
register (lui/addiu, then 0($v1)) and stores x, h, grappleStepX, y, w, grappleStepZ in that order:
GCC does that only for an object that is not small data, so this unit saw grappleRope as a larger
object (decision R, declaration at the top). Case 0 comes first in the switch (retail cross-jumps
its end into case 2's)
================
*/
void Fld_EffectGrapple( fldEffect_t *rec )
{
    fldLayer_t          *layer;
    fldPlace_t          *place;
    fldActor_t          *actor;
    s32                 moved;
    s32                 vx;
    s32                 vz;
    s32                 x;
    s32                 z;
    s32                 dx;
    s32                 dz;
    s32                 sx;
    s32                 sy;
    s32                 hit;

    moved = 0;
    layer = gameState.player->layer;
    place = &rec->place;
    if ( fldRunning ) {
        vx = ( rsin( place->body.dir / 3 << 9 ) << 4 ) * place->body.speed / 4096;
        vz = ( rcos( place->body.dir / 3 << 9 ) << 4 ) * place->body.speed / 4096;
        if ( rec->unk_6C == 0 ) {
            switch ( rec->unk_68 ) {
            case 0:
                place->body.fracX += vx;
                place->body.fracZ += vz;
                rec->unk_64++;
                if ( rec->unk_64 > 30 ) {
                    rec->unk_68 = 1;
                }
                break;
            case 1:
                place->body.fracX -= vx;
                place->body.fracZ -= vz;
                rec->unk_64--;
                if ( rec->unk_64 <= 0 ) {
                    rec->kind = 0;
                }
                break;
            case 2:
                if ( grappleState == 3 ) {
                    rec->kind = 0;
                }
                break;
            }
            if ( rec->kind != 0 ) {
                dx = place->body.fracX / 16;
                x = dx;
                dz = -place->body.fracZ / 16;
                z = dz;
                place->body.fracX %= 16;
                place->body.fracZ %= 16;
                if ( rec->unk_68 == 0 ) {
                    hit = Fld_MoveAgainstActors( &place->body, 0, &dx, &dz );
                    if ( hit > 0 ) {
                        place->touched = hit;
                        actor = Fld_GetActor( hit - 1 );
                        if ( actor->flags & ACTF_GRAPPLE ) {
                            moved = 1;
                            rec->unk_68 = 2;
                            grappleState = 2;
                            Snd_PlayPanned( 0x10, place->body.x - layer->scrollX
                                                 - viewW / 2 );
                        }
                        if ( ( actor->flags & ACTF_GRAPPLE_SCRIPT ) && fldMap.script == NULL ) {
                            Fld_StartActorScript( actor->def->kind, 0x1E7, actor );
                        }
                    }
                    Fld_BlockStep( &place->body, &dx, &dz, 2 );
                }
                if ( grappleState < 2 ) {
                    if ( x != dx || z != dz ) {
                        moved = 1;
                        rec->unk_68 = 1;
                    } else {
                        grappleReachX += x;
                        place->body.x = rec->unk_70 + grappleReachX;
                        grappleReachZ += z;
                        place->body.z = rec->unk_74 + grappleReachZ;
                    }
                }
                if ( moved ) {
                    Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x24, place->body.x, place->body.z,
                                     place->body.y, -1, place->body.layer, -1 );
                    Snd_PlayPanned( 0x29, place->body.x - layer->scrollX - viewW / 2 );
                }
                sx = ( place->body.x - layer->scrollX - viewW / 2 ) * scaleX;
                sy = ( place->body.z - layer->scrollY - viewH / 2 ) * scaleY;
                if ( sx <= -viewW / 2 || sx >= viewW / 2
                     || sy <= -viewH / 2 || sy >= viewH / 2 + 16 ) {
                    rec->unk_68 = 1;
                }
            } else {
                grappleState = 0;
            }
        } else {
            switch ( grappleState ) {
            case 0:
                rec->kind = 0;
                break;
            case 1:
                place->body.x = rec->unk_70;
                place->body.z = rec->unk_74;
                grappleRope[0].x = 0;
                grappleRope[0].y = 0;
                grappleRope[0].w = grappleReachX;
                grappleRope[0].h = grappleReachZ;
                break;
            case 2:
                place->body.fracX += vx;
                place->body.fracZ += vz;
                dx = place->body.fracX / 16;
                dz = -place->body.fracZ / 16;
                place->body.fracX %= 16;
                place->body.fracZ %= 16;
                if ( grappleRope[0].x == grappleRope[0].w
                     && grappleRope[0].y == grappleRope[0].h ) {
                    grappleState = 3;
                    rec->kind = 0;
                } else {
                    grappleRope[0].x += dx;
                    grappleRope[0].y += dz;
                    grappleRope[0].w = grappleReachX;
                    grappleRope[0].h = grappleReachZ;
                    grappleStepX = dx;
                    grappleStepZ = dz;
                }
                break;
            }
        }
    }
    if ( rec->kind != 0 ) {
        Fld_PlaceAnim( &rec->anim, &place->body, layer );
        if ( rec->anim.pos.vx > cullLeft && rec->anim.pos.vx < cullRight
             && rec->anim.pos.vy > cullTop && rec->anim.pos.vy < cullBottom ) {
            Fld_RunAnim( &rec->anim, place->body.y >> 5, -1, NULL );
        }
    }
}

/* ===== The Tear Drop (FLDFX_TEAR) ===== */

/*
================
Fld_StartTear

Start handler: keeps where the body starts in unk_70, unk_74; random unk_64 (0..255), unk_6C
(an angle) and body speed (2..9); sets up the animation of resource id and counts the record
in tearDropCount
================
*/
void Fld_StartTear( fldEffect_t *rec, s32 id, s32 arg2 )
{
    rec->unk_70 = rec->place.body.x;
    rec->unk_74 = rec->place.body.z;
    rec->unk_64 = rand() & 0xFF;
    rec->unk_6C = rand() & 0xFFF;
    rec->place.body.speed = ( rand() & 7 ) + 2;
    Fld_InitAnim( &rec->anim, id, arg2, 0, 0x200, 0 );
    tearDropCount++;
}

/*
================
Fld_EffectTear

Update handler (effectKinds): while fldRunning is set, places the record at distance unk_64 in
direction unk_6C from its start (unk_70, unk_74), the distance shrinking by its speed a frame;
draws it on the map's layer, and frees it (counting tearDropCount down) at distance 0
================
*/
void Fld_EffectTear( fldEffect_t *rec )
{
    fldLayer_t *layer;
    fldBody_t *body;

    layer = gameState.player->layer;
    body = &rec->place.body;
    if ( fldRunning ) {
        body->x = rec->unk_70 + rsin( rec->unk_6C ) * rec->unk_64 / 4096;
        body->z = rec->unk_74 + rcos( rec->unk_6C ) * rec->unk_64 / 4096;
        rec->unk_64 -= body->speed;
    }
    Fld_PlaceAnim( &rec->anim, body, layer );
    rec->anim.depth = body->layer;
    Fld_RunAnim( &rec->anim, body->y >> 5, -1, NULL );
    if ( rec->unk_64 <= 0 ) {
        rec->kind = 0;
        tearDropCount--;
    }
}

/* ===== The Radar (FLDFX_RADAR) ===== */

/*
================
Fld_StartRadar

Start handler (effectKinds): keeps the start place in unk_70, unk_74 and aims from there at the
party leader (unk_6C the direction, unk_68 the distance, both in 1/32 units), starting at
distance 0; starts its animation id at entry arg2 with flags 0x200 and sets radarRunning
================
*/
void Fld_StartRadar( fldEffect_t *rec, s32 id, s32 arg2 )
{
    s32 dx;
    s32 dz;

    rec->unk_70 = rec->place.body.x;
    rec->unk_74 = rec->place.body.z;
    dx = ( rec->unk_70 - gameState.leader->body.x ) << 5;
    dz = ( rec->unk_74 - gameState.leader->body.z ) << 5;
    rec->unk_6C = ratan2( dx, dz );
    rec->unk_64 = 0;
    rec->unk_68 = SquareRoot0( dx * dx + dz * dz );
    rec->unk_78 = 0;
    rec->place.body.x = rec->unk_70 + rsin( rec->unk_6C ) * rec->unk_64 / 4096;
    rec->place.body.z = rec->unk_74 + rcos( rec->unk_6C ) * rec->unk_64 / 4096;
    Fld_InitAnim( &rec->anim, id, arg2, 0, 0x200, 0 );
    rec->unk_7C = 0;
    radarRunning = 1;
}

/*
================
Fld_EffectRadar

Update handler (effectKinds) for Fld_StartRadar's records: while fldRunning is set, spirals out
from the start (the distance grows by unk_68 / 64 a frame, the direction turns 0x20); draws it
on the map's layer and frees it after 60 frames, clearing radarRunning
================
*/
void Fld_EffectRadar( fldEffect_t *rec )
{
    fldLayer_t *layer;
    fldBody_t *body;

    layer = gameState.player->layer;
    body = &rec->place.body;
    if ( fldRunning ) {
        body->x = rec->unk_70 + rsin( rec->unk_6C ) * rec->unk_64 / 4096;
        body->z = rec->unk_74 + rcos( rec->unk_6C ) * rec->unk_64 / 4096;
        rec->unk_78 += rec->unk_68;
        rec->unk_64 += rec->unk_78 >> 6;
        rec->unk_6C += 0x20;
        rec->unk_7C++;
        rec->unk_78 &= 0x3F;
    }
    Fld_PlaceAnim( &rec->anim, body, layer );
    rec->anim.depth = body->layer;
    Fld_RunAnim( &rec->anim, body->y >> 5, -1, NULL );
    if ( rec->unk_7C > 60 ) {
        rec->kind = 0;
        radarRunning = 0;
    }
}

/* ===== Spawning and running the effects ===== */

/*
================
Fld_SpawnEffect

Fills a free record of fldEffects as kind, from arg3..arg8, and runs the kind's init handler
with arg1, arg2; effectsMade counts the records made, modulo 40. The record's index, or -1 when
none is free
================
*/
s32 Fld_SpawnEffect( s32 kind, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                     s32 arg8 )
{
    fldEffect_t *rec;
    s32 i;

    for ( rec = fldEffects, i = 0; i < 40; i++, rec++ ) {
        if ( rec->kind == 0 ) {
            rec->kind = kind;
            rec->place.body.flags = 0;
            rec->place.body.x = rec->unk_70 = arg3;
            rec->place.body.z = rec->unk_74 = arg4;
            rec->place.body.y = rec->unk_78 = arg5;
            rec->place.body.dir = arg6;
            rec->place.body.layer = arg7;
            rec->anim.pos.vx = rec->anim.pos.vy = rec->anim.pos.vz = 0;
            rec->unk_7C = arg8;
            effectKinds[rec->kind].start( rec, arg1, arg2 );
            effectsMade = ( effectsMade + 1 ) % 40;
            break;
        }
    }
    if ( i < 40 ) {
        return i;
    }
    return -1;
}

/*
================
Fld_RunEffects

Each frame: counts footprintTime down (with fldRunning set, on odd VSyncs), runs the update
handler of every used record of fldEffects and counts the frame in effectFrames
================
*/
void Fld_RunEffects( void )
{
    fldEffect_t *rec;
    s32 i;

    if ( fldRunning != 0 && footprintTime != 0 && ( frameTimer.vsyncs & 1 ) ) {
        footprintTime--;
    }
    for ( rec = fldEffects, i = 0; i < 40; i++, rec++ ) {
        if ( rec->kind != 0 ) {
            effectKinds[rec->kind].run( rec );
        }
    }
    effectFrames++;
}

/*
================
Fld_CountEffects

How many records of fldEffects are of kind
================
*/
s32 Fld_CountEffects( s32 kind )
{
    fldEffect_t *rec;
    s32 n;
    s32 i;

    rec = fldEffects;
    n = 0;
    for ( i = 0; i < 40; i++, rec++ ) {
        if ( rec->kind == kind ) {
            n++;
        }
    }
    return n;
}

/*
================
Fld_FreeEffects

Frees the records of fldEffects of kind
================
*/
void Fld_FreeEffects( s32 kind )
{
    s32 i;

    for ( i = 0; i < 40; i++ ) {
        if ( fldEffects[i].kind == kind ) {
            fldEffects[i].kind = 0;
        }
    }
}

/* ===== Breaking an actor ===== */

/*
================
Fld_BreakActor

Breaks a thrown or bombed actor (body is its body) by its breakKind: 1 and 3 into six
fldEffects shards (3 on layer 1), 2 into six at the offsets shardDX/shardDY; 4 bounces it instead
(Fld_StartActorBounce, thrown) unless it holds an item, 5 and 99 leave it standing (99 also starts
its script). Then an animation where it was, the sound breakSound (or 44) at its screen x, and the
item in it, if any, which bounces out of it (Fld_StartActorBounce)
================
*/
void Fld_BreakActor( fldBody_t *body, fldActor_t *actor, s32 kind )
{
    s32 frames;
    s32 id;
    s32 height;
    s32 sound;
    s32 x;
    s32 z;
    s32 res;
    s32 entry;
    s32 i;

    sound = 0;
    x = actor->body.x;
    z = actor->body.z;
    res = actor->anim.resId;
    entry = actor->anim.entry + 1;
    actor->body.flags &= ~BODYF_SHOWN;
    id = actor - Fld_GetActor( 0 );
    frames = 0;
    switch ( kind ) {
    case 1:
        frames = 5;
        height = 16;
        sound = 44;
        for ( i = 0; i < 6; i++ ) {
            Fld_SpawnEffect( FLDFX_SHARD, res, entry + i % 2, x, z, body->y - 0x300, -1,
                             body->layer, -1 );
        }
        break;
    case 2:
        frames = 6;
        height = 24;
        sound = 44;
        for ( i = 0; i < 6; i++ ) {
            Fld_SpawnEffect( FLDFX_SHARD, res, entry + i, x + shardDX[i], z,
                             body->y + ( shardDY[i] << 5 ), -1, body->layer, -1 );
        }
        break;
    case 3:
        frames = 6;
        height = 16;
        sound = 44;
        for ( i = 0; i < 6; i++ ) {
            Fld_SpawnEffect( FLDFX_SHARD, res, entry + i % 2, x, z, body->y - 0x300, -1, 1, -1 );
        }
        break;
    case 4:
        if ( actor->def->item < 0 && !( actor->flags & ACTF_LOOSE ) ) {
            Fld_StartActorBounce( actor, x, z, actor->body.y, body->layer, 1 );
        }
        break;
    case 5:
        frames = 6;
        height = 24;
        actor->body.flags |= BODYF_SHOWN;
        break;
    case 99:
        if ( ( actor->flags & ACTF_BREAK_SCRIPT ) && actor->def->kind != 0
             && fldMap.script == NULL ) {
            Fld_StartActorScript( actor->def->kind, 0x1E2, actor );
        }
        actor->body.flags |= BODYF_SHOWN;
        break;
    }
    if ( frames != 0 ) {
        Fld_SpawnEffect( FLDFX_ANIM, 0x25A, frames, x, z, body->y - ( height << 5 ), -1,
                         body->layer, id );
    }
    if ( breakSound >= 0 ) {
        Snd_PlayPanned( breakSound, actor->body.x - actor->layer->scrollX - viewW / 2 );
        breakSound = -1;
    } else if ( sound != 0 ) {
        Snd_PlayPanned( sound, actor->body.x - actor->layer->scrollX - viewW / 2 );
    }
    if ( actor->def->item >= 0 && !( actor->flags & ACTF_LOOSE ) ) {
        Fld_StartActorBounce( actor, x, z, actor->body.y - 0x200, body->layer, 0 );
    }
}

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
INCLUDE_ASM("asm/main/nonmatchings/2D704", Fld_FindSlope);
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
