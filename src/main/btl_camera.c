// btl_camera.c -- the battle's camera and light: the rings of lines (Jack's Force, an effect step),
// placing and moving the camera and the light, the handlers of their moves, the shake
// Starts at file offset 0x6824C of WILDARMS.EXE; split in lane 137, which cut btl_shot.c from the
// end of this file (formerly 6824C.c). Its own start is a unit boundary of uncertain position; the
// cut is a group boundary, see reports/units.md, section 11. The file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <rand.h>

// this unit's .sbss (statics; the 4 bytes after them have no known user and stay asm:
// btl_camera_tail)
static s32 ringFrame;              // frames Btl_ForceRings has run
static s32 ringInner;              // its inner radius
static s32 ringOuter;              // its outer radius

/* ===== The rings of lines ===== */

/*
================
Btl_ForceRings

Eight rings of lines in random colours around unit, growing for 13 frames (parts 0 to 7, set up
when again is 0); returns 0 once they are freed
================
*/
s32 Btl_ForceRings( btlUnit_t *unit, s32 again )
{
    btlLineSet_t            *part;
    btlLine_t               *line;
    VECTOR                  pos;
    s32                     running = 1;
    s32                     angle;
    s32                     turn;
    s32                     i;
    u8                      r;
    u8                      g;
    u8                      b;

    if ( again == 0 ) {
        for ( i = 0; i < 8; i++ ) {
            Btl_NewLineSet( i, 8, 7, 1 );
        }
        ringFrame = 0;
    }
    ringOuter = ringFrame * 8 + 32;
    ringInner = ( ringFrame << 7 ) / 12;
    pos = unit->move.pos;
    Btl_AddPos( &pos, &unit->offset );
    pos.vx /= 256;
    pos.vy /= 256;
    pos.vz /= 256;
    for ( turn = 0x100, i = 0; i < 8; i++, turn += 0x200 ) {
        part = &btlLineSets[i];
        part->view.trans = pos;
        part->view.rot.vy = turn;
        line = part->lines;
        for ( angle = ( i & 1 ) << 8; angle < 0x1000; angle += 0x200, line++ ) {
            line->p0.vx = rcos( angle ) * ringInner / 4096;
            line->p0.vy = rsin( angle ) * ringInner / 4096;
            line->p0.vz = 0;
            line->p1.vx = rcos( angle ) * ringOuter / 4096;
            line->p1.vy = rsin( angle ) * ringOuter / 4096;
            line->p1.vz = 0;
            r = rand() & 1;
            g = rand() & 1;
            b = rand() & 1;
            line->color0.r = r * 64;
            line->color0.g = g * 64;
            line->color0.b = b * 64;
            line->color1.r = r * 255;
            line->color1.g = g * 255;
            line->color1.b = b * 255;
        }
    }
    if ( ++ringFrame >= 13 ) {
        Btl_FreeLineSets();
        running = 0;
    }
    return running;
}

/*
================
Btl_StepLineRing

Step 0 sets up part 0 (256 lines) and step 1 fills it: a ring of lines from a random radius of
60 to 119 out to 200, black to grey; step 2 frees the part and the records
================
*/
void Btl_StepLineRing( s32 step )
{
    btlLineSet_t            *part;
    btlLine_t               *line;
    s32                     angle;
    s32                     extra;

    part = btlLineSets;
    switch ( step ) {
    case 0:
        part = Btl_NewLineSet( 0, 256, 9, 1 );
        // fall through
    case 1:
        line = part->lines;
        for ( angle = 0; angle < 0x1000; angle += 16, line++ ) {
            extra = rand() % 60;
            line->p0.vx = rcos( angle ) * ( 60 + extra ) / 4096;
            line->p0.vy = rsin( angle ) * ( 60 + extra ) / 4096;
            line->p0.vz = 0;
            line->p1.vx = rcos( angle ) * 200 / 4096;
            line->p1.vy = rsin( angle ) * 200 / 4096;
            line->p1.vz = 0;
            line->color0.r = 0;
            line->color0.g = 0;
            line->color0.b = 0;
            line->color1.r = 0x80;
            line->color1.g = 0x80;
            line->color1.b = 0x80;
        }
        break;
    case 2:
        part->used = 0;
        btlLinesUsed = 0;
        break;
    }
}

/* ===== Placing the camera ===== */

/*
================
Btl_StopCamera

Stops the moves of ctx->cam in mask (bit i: move i)
================
*/
void Btl_StopCamera( btlCtx_t *ctx, s32 mask )
{
    if ( mask & 1 ) {
        ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    }
    if ( mask & 2 ) {
        ctx->cam.handler[CAM_AT] = CAMH_STOP;
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: exact but for the unused search loop: here it leaves an 8-byte phantom slot
// (frame 0x48, retail 0x40) and swaps i and the ids cursor ($a1/$a2). The unit local (as in
// Btl_GetMonstersSizeKind) gives retail's address order in its index. The slot is the pseudo of the
// loop's copied entry test (i < ctx->groups.count): combine folds i = 0 into it (blez) and leaves a
// USE of the dead pseudo after the code label that ends the early-return block, and reload
// gives it a slot (Btl_GetMonstersSizeKind has no label before its loop). Tried: while, goto,
// continue, nested ifs, an if/else instead of the return, a local bound, ctx->groups.count > i,
// ++i, the unit taken before the count test, local order. Permuter (2026-12-01, decl and control
// with stack diffs, 10 minutes): only do { } while ( 0 ) around the group (fixes the swap, not the
// slot; Section F). Lane 69: an id local for ctx->groups.ids[i], ctx->groups.group + index, a while
// with i++ first, count > 0: none removes the slot. EU (cdk) has the same 72-byte frame as ours, so
// US's source differs here
/*
================
Btl_PlaceCamera

Places the two moves of ctx->cam (handler 4, 16 frames) for the camera setting
gameSettings.battleView (MVS): below MVS_SIDE handler 1 for both; MVS_SIDE a side view, each at
its start's distance (ctx->cam.home[0], ctx->cam.home[1]) from the middle, with the picture
btlEncounter 0x179 or 0xA0 shifted by 100; above (MVS_FRONT), a view from the front. The places
are kept in camPresets
================
*/
void Btl_PlaceCamera( btlCtx_t *ctx )
{
    btlGroup_t          *group;
    VECTOR              to0;
    VECTOR              to1;
    btlUnit_t           *unit;
    s32                 i;
    s32                 x;
    s32                 z;

    if ( gameSettings.battleView < MVS_SIDE ) {
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
        return;
    }
    // R36: the search's result is not used, as in retail
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = &ctx->groups.group[ctx->groups.ids[i]];
        if ( group->count != 0 ) {
            unit = &group->unit[group->ids[0]];
            if ( unit->def->flags & MONF_BOSS ) {
                break;
            }
        }
    }
    if ( gameSettings.battleView == MVS_SIDE ) {
        x = abs( ctx->cam.home[CAM_EYE].vx ) / 10;
        z = abs( ctx->cam.home[CAM_EYE].vz ) / 10;
        to0.vx = -csqrt( ( x * x + z * z ) << 12 ) / 4096 * 10;
        to0.vy = -300;
        to0.vz = 0;
        x = abs( ctx->cam.home[CAM_AT].vx ) / 10;
        z = abs( ctx->cam.home[CAM_AT].vz ) / 10;
        to1.vx = -csqrt( ( x * x + z * z ) << 12 ) / 4096 * 10;
        to1.vy = ctx->cam.home[CAM_AT].vy;
        to1.vz = 0;
        if ( btlEncounter == 0x179 ) {
            to0.vx -= 100;
        }
        if ( btlEncounter == 0xA0 ) {
            to1.vx += 100;
        }
    } else {
        x = abs( ctx->cam.home[CAM_EYE].vx ) / 10;
        z = abs( ctx->cam.home[CAM_EYE].vz ) / 10;
        to0.vx = 0;
        to0.vy = ctx->cam.home[CAM_EYE].vy;
        to0.vz = -csqrt( ( x * x + z * z ) << 12 ) / 4096 * 10;
        x = abs( ctx->cam.home[CAM_AT].vx ) / 10;
        z = abs( ctx->cam.home[CAM_AT].vz ) / 10;
        to1.vx = 0;
        to1.vy = ctx->cam.home[CAM_AT].vy;
        to1.vz = -csqrt( ( x * x + z * z ) << 12 ) / 4096 * 10;
    }
    Btl_SetMoveTo( &ctx->cam.moves[CAM_EYE], &to0 );
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    camPresets[0] = to0;
    Btl_SetMoveTo( &ctx->cam.moves[CAM_AT], &to1 );
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
    camPresets[1] = to1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/btl_camera", Btl_PlaceCamera);
#endif

/*
================
Btl_CamSummon

Moves 0 and 1 of ctx->cam (handler 4) in 16 frames: move 0 to place summonPlace of
summonEyes, mirrored at random, move 1 to summonAt
================
*/
void Btl_CamSummon( btlCtx_t *ctx )
{
    Btl_SetMoveTo( &ctx->cam.moves[CAM_EYE], &summonEyes[summonPlace] );
    if ( rand() & 1 ) {
        ctx->cam.moves[CAM_EYE].to.vx = -ctx->cam.moves[CAM_EYE].to.vx;
    }
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    Btl_SetMoveTo( &ctx->cam.moves[CAM_AT], summonAt );
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamFixedOnUnit

Moves 0 and 1 of ctx->cam (handler 4) in 32 frames: move 0 to camFixedEye, mirrored at
random, move 1 to where unit is, plus its offset
================
*/
void Btl_CamFixedOnUnit( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_SetMoveTo( &ctx->cam.moves[CAM_EYE], &camFixedEye );
    if ( rand() & 1 ) {
        ctx->cam.moves[CAM_EYE].to.vx = -ctx->cam.moves[CAM_EYE].to.vx;
    }
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0xE0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to = unit->move.pos;
    Btl_AddPos( &ctx->cam.moves[CAM_AT].to, &unit->offset );
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0xE0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamFixedShot

Kind 17: moves 0 and 1 of ctx->cam (handler 4) in 32 frames to places of camFixedPlaces; move
0 to its second place with btlBackdropId 8 or 9, mirrored at random
================
*/
void Btl_CamFixedShot( btlCtx_t *ctx )
{
    camShotKind = 17;
    Btl_SetMoveTo( &ctx->cam.moves[CAM_EYE], &camFixedPlaces[0] );
    if ( btlBackdropId == 8 || btlBackdropId == 9 ) {
        Btl_SetMoveTo( &ctx->cam.moves[CAM_EYE], &camFixedPlaces[1] );
    }
    if ( rand() & 1 ) {
        ctx->cam.moves[CAM_EYE].to.vx = -ctx->cam.moves[CAM_EYE].to.vx;
    }
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0xE0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    Btl_SetMoveTo( &ctx->cam.moves[CAM_AT], &camFixedPlaces[2] );
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0xE0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_800799D0

Runs move 0 of ctx->cam (handler 4) over frames to the middle of where moves 0 and 1 are,
at height -70
================
*/
void func_800799D0( btlCtx_t *ctx, s32 frames )
{
    VECTOR to;
    VECTOR add;

    to = ctx->cam.moves[CAM_EYE].pos;
    add = ctx->cam.moves[CAM_AT].pos;
    to.vx = ( to.vx + add.vx ) / 512;
    to.vy = -70;
    to.vz = ( to.vz + add.vz ) / 512;
    Btl_SetMoveTo( &ctx->cam.moves[CAM_EYE], &to );
    ctx->cam.moves[CAM_EYE].frames = frames;
    ctx->cam.moves[CAM_EYE].left = frames;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
}

/*
================
Btl_CamEyeToward

Btl_CamEyeTowardBy at 8/4096 of the way, with pos's own height
================
*/
void Btl_CamEyeToward( btlCtx_t *ctx, VECTOR *pos, s32 frames )
{
    Btl_CamEyeTowardBy( ctx, pos, frames, 0, 8 );
}

/*
================
Btl_CamEyeTowardBy

Runs move 0 of ctx->cam (handler 4) over frames, from where it is to scale/4096 of where
it is plus pos; at height -50 plus where it is unless keepHeight is 0
================
*/
void Btl_CamEyeTowardBy( btlCtx_t *ctx, VECTOR *pos, s32 frames, s32 keepHeight,
                    s32 scale )
{
    VECTOR to;
    VECTOR add;
    s32             y;

    to = ctx->cam.moves[CAM_EYE].pos;
    add = *pos;
    y = -50;
    if ( keepHeight == 0 ) {
        y = add.vy;
    }
    to.vx = ( to.vx + add.vx ) * scale / 4096;
    to.vy = ( to.vy + y ) * scale / 4096;
    to.vz = ( to.vz + add.vz ) * scale / 4096;
    Btl_SetMoveTo( &ctx->cam.moves[CAM_EYE], &to );
    ctx->cam.moves[CAM_EYE].frames = frames;
    ctx->cam.moves[CAM_EYE].left = frames;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
}

/*
================
Btl_CamFollowUnit

Makes move 1 of ctx->cam follow unit (handler 5)
================
*/
void Btl_CamFollowUnit( btlCtx_t *ctx, btlUnit_t *unit )
{
    ctx->cam.follow[CAM_AT] = unit;
    ctx->cam.handler[CAM_AT] = CAMH_AT_UNIT_MID;
}

/*
================
Btl_CamCloseIn

Moves move 0 of ctx->cam (handler 4) over frames a third of the way from it towards move 1,
at height -70 above; with unit in the party and UST_DOWN clear, also move 1 to the target of
unit's command, at its own height
================
*/
void Btl_CamCloseIn( btlCtx_t *ctx, btlUnit_t *unit, s32 frames )
{
    VECTOR to;
    VECTOR target;

    to = ctx->cam.moves[CAM_EYE].pos;
    target = ctx->cam.moves[CAM_AT].pos;
    to.vx = ( ( to.vx + target.vx ) / 3 - target.vx ) / 256;
    to.vy = -70;
    to.vz = ( ( to.vz + target.vz ) / 3 - target.vz ) / 256;
    to.vx += ctx->cam.moves[CAM_EYE].pos.vx / 256;
    to.vy += ctx->cam.moves[CAM_EYE].pos.vy / 256;
    to.vz += ctx->cam.moves[CAM_EYE].pos.vz / 256;
    Btl_SetMoveTo( &ctx->cam.moves[CAM_EYE], &to );
    ctx->cam.moves[CAM_EYE].frames = frames;
    ctx->cam.moves[CAM_EYE].left = frames;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    if ( unit->chr != NULL && Btl_TestBit( unit->stateBits, UST_DOWN ) == 0 ) {
        Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &target );
        ctx->cam.moves[CAM_AT].to.vx = ctx->cam.moves[CAM_AT].pos.vx;
        ctx->cam.moves[CAM_AT].to.vy = target.vy;
        ctx->cam.moves[CAM_AT].to.vz = ctx->cam.moves[CAM_AT].pos.vz;
        ctx->cam.moves[CAM_AT].frames = frames;
        ctx->cam.moves[CAM_AT].left = frames;
        ctx->cam.moves[CAM_AT].ease = 0;
        ctx->cam.handler[CAM_AT] = CAMH_MOVE;
    }
}

/*
================
Btl_CamLookAt

Runs move 1 of ctx->cam (handler 4) over frames to pos; with direct 0 through
Btl_SetMoveTo, else pos as it is
================
*/
void Btl_CamLookAt( btlCtx_t *ctx, VECTOR *pos, s32 frames, s32 direct )
{
    if ( direct == 0 ) {
        // BUG: passes the address of the parameter pos, not pos
        Btl_SetMoveTo( &ctx->cam.moves[CAM_AT], &pos );
    } else {
        ctx->cam.moves[CAM_AT].to = *pos;
    }
    ctx->cam.moves[CAM_AT].frames = frames;
    ctx->cam.moves[CAM_AT].left = frames;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamOrbit

Move 0 of ctx->cam circles move 1 (handler 5) from where it is, turning by step a frame:
a full turn in 0x1000 / |step| frames, or 16 without a step
================
*/
void Btl_CamOrbit( btlCtx_t *ctx, s32 step )
{
    s32 radius;
    s32 angle;

    ctx->cam.moves[CAM_EYE].from = ctx->cam.moves[CAM_AT].pos;
    ctx->cam.moves[CAM_EYE].to = ctx->cam.moves[CAM_EYE].pos;
    radius = Btl_MoveLength( &ctx->cam.moves[CAM_EYE] );
    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (btl_model.h)
    angle = Btl_AngleTo( ctx->cam.moves[CAM_EYE].to.vz / 256,
                           ctx->cam.moves[CAM_EYE].to.vx / 256,
                           ctx->cam.moves[CAM_EYE].from.vz / 256,
                           ctx->cam.moves[CAM_EYE].from.vx / 256 );
    ctx->cam.moves[CAM_EYE].to.vx = radius;
    ctx->cam.moves[CAM_EYE].to.vy = angle;
    ctx->cam.moves[CAM_EYE].left = 0;
    if ( step != 0 ) {
        ctx->cam.moves[CAM_EYE].frames = 0x1000 / abs( step );
    } else {
        ctx->cam.moves[CAM_EYE].frames = 16;
    }
    ctx->cam.moves[CAM_EYE].ease = step;
    ctx->cam.handler[CAM_EYE] = CAMH_EYE_CIRCLE;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/* ===== Moving the light ===== */

/*
================
Btl_PlaceLight

Puts the move of ctx->light at pos
================
*/
void Btl_PlaceLight( btlCtx_t *ctx, VECTOR pos )
{
    ctx->light.move.pos = pos;
}

/*
================
Btl_StopLight

Stops the move of ctx->light
================
*/
void Btl_StopLight( btlCtx_t *ctx )
{
    ctx->light.handler = LIGHTH_STOP;
}

/*
================
Btl_ReturnLight

Runs the move of ctx->light with handler 1 over frames
================
*/
void Btl_ReturnLight( btlCtx_t *ctx, s32 frames )
{
    ctx->light.handler = LIGHTH_HOME;
    ctx->light.move.frames = frames;
    ctx->light.move.left = frames;
}

/*
================
Btl_OrbitLight

The move of ctx->light circles from at the height of to (handler 3), from where to is,
turning by step a frame: a full turn in 0x1000 / |step| frames, or 16 without a step
================
*/
void Btl_OrbitLight( btlCtx_t *ctx, s32 step, VECTOR from, VECTOR to )
{
    s32 radius;
    s32 angle;

    ctx->light.move.from = from;
    ctx->light.move.to = to;
    radius = Btl_MoveLength( &ctx->light.move );
    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (btl_model.h)
    angle = Btl_AngleTo( ctx->light.move.to.vz / 256,
                           ctx->light.move.to.vx / 256,
                           ctx->light.move.from.vz / 256,
                           ctx->light.move.from.vx / 256 );
    ctx->light.move.to.vx = radius;
    ctx->light.move.to.vy = angle;
    if ( step != 0 ) {
        ctx->light.move.left = ctx->light.move.frames = 0x1000 / abs( step );
    } else {
        ctx->light.move.left = ctx->light.move.frames = 16;
    }
    ctx->light.move.ease = step;
    ctx->light.move.from.vy = to.vy;
    ctx->light.handler = LIGHTH_CIRCLE;
}

/*
================
Btl_MoveLight

Runs the move of ctx->light from from to to over frames (handler 2)
================
*/
void Btl_MoveLight( btlCtx_t *ctx, VECTOR *from, VECTOR *to,
                    s32 frames )
{
    ctx->light.move.from = *from;
    ctx->light.move.to = *to;
    ctx->light.move.frames = frames;
    ctx->light.move.left = frames;
    ctx->light.move.ease = 0;
    ctx->light.handler = LIGHTH_MOVE;
}

/* ===== The handlers of the eye ===== */

/*
================
Btl_CamEyeStop

Handler 0 (CAMH_STOP) of the eye: ends it
================
*/
s32 Btl_CamEyeStop( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    cam->flags &= ~CAMF_EYE;
    cam->lastHandler[idx] = cam->handler[idx];
    return 0;
}

/*
================
Btl_CamEyeHome

Handler 1 (CAMH_HOME) of the eye: from where it is back to cam->home in 16 frames
================
*/
s32 Btl_CamEyeHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->moves[idx].from = cam->moves[idx].pos;
        Btl_SetMoveTo( &cam->moves[idx], &cam->home[idx] );
        cam->moves[idx].frames = 16;
        cam->moves[idx].left = 16;
        cam->lastHandler[idx] = cam->handler[idx];
    } else if ( Btl_StepMove( &cam->moves[idx] ) == 0 ) {
        cam->handler[idx] = CAMH_STOP;
    }
    return 0;
}

/*
================
Btl_CamEyeSetHome

Handlers 2 and 3 (CAMH_SET_HOME, CAMH_PRESET) of the eye: puts it at cam->home (CAMH_PRESET at
camPresets when the camera setting gameSettings.battleView is MVS_SIDE or more)
================
*/
s32 Btl_CamEyeSetHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    btlMove_t *move;

    move = &cam->moves[idx];
    Btl_SetMoveTo( move, &cam->home[idx] );
    if ( cam->handler[idx] == CAMH_PRESET && gameSettings.battleView >= MVS_SIDE ) {
        Btl_SetMoveTo( move, &camPresets[idx] );
    }
    cam->moves[idx].from = cam->moves[idx].to;
    cam->moves[idx].pos = cam->moves[idx].from;
    cam->moves[idx].frames = 0;
    cam->moves[idx].left = 0;
    cam->lastHandler[idx] = cam->handler[idx];
    cam->handler[idx] = CAMH_STOP;
    return 0;
}

/*
================
Btl_CamEyeMove

Handler 4 (CAMH_MOVE) of the eye: starts from where it is, then steps it (Btl_EaseMove when its
ease is set)
================
*/
s32 Btl_CamEyeMove( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    s32 running;

    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->moves[idx].from = cam->moves[idx].pos;
        cam->lastHandler[idx] = cam->handler[idx];
    } else {
        if ( cam->moves[idx].ease != 0 ) {
            running = Btl_EaseMove( &cam->moves[idx] );
        } else {
            running = Btl_StepMove( &cam->moves[idx] );
        }
        if ( running == 0 ) {
            cam->handler[idx] = CAMH_STOP;
        }
    }
    return 0;
}

/*
================
Btl_CamEyeCircle

Handler 5 (CAMH_EYE_CIRCLE) of the eye: circles from, at radius to.vx and angle to.vy, stepped
by left and ease, for frames frames (forever when frames is 0)
================
*/
s32 Btl_CamEyeCircle( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    btlMove_t *move;

    move = &cam->moves[idx];
    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->lastHandler[idx] = cam->handler[idx];
    } else {
        cam->moves[idx].pos.vx = cam->moves[idx].from.vx;
        cam->moves[idx].pos.vz = cam->moves[idx].from.vz;
        cam->moves[idx].pos.vx +=
        ( move->to.vx * rsin( move->to.vy ) / 4096 ) << 8;
        cam->moves[idx].pos.vz +=
        ( move->to.vx * rcos( move->to.vy ) / 4096 ) << 8;
        move->to.vy += move->ease;
        move->to.vx += move->left;
        if ( move->frames > 0 && --move->frames == 0 ) {
            cam->handler[idx] = CAMH_STOP;
        }
    }
    return 0;
}

/*
================
Btl_CamEyeSpiral

Handler 6 (CAMH_EYE_SPIRAL) of the eye: circles from like handler 5, the radius growing by
to.vz, and falls until pos.vy is -0x7D000
================
*/
s32 Btl_CamEyeSpiral( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    btlMove_t *move;

    move = &cam->moves[idx];
    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->lastHandler[idx] = cam->handler[idx];
    }
    cam->moves[idx].pos.vx = cam->moves[idx].from.vx;
    cam->moves[idx].pos.vz = cam->moves[idx].from.vz;
    cam->moves[idx].pos.vx +=
        ( move->to.vx * rsin( move->to.vy ) / 4096 ) << 8;
    cam->moves[idx].pos.vz +=
        ( move->to.vx * rcos( move->to.vy ) / 4096 ) << 8;
    move->to.vy += move->ease;
    move->to.vx += cam->moves[idx].to.vz;
    cam->moves[idx].pos.vy -= 0x5D00;
    if ( cam->moves[idx].pos.vy < -0x7D000 ) {
        cam->moves[idx].pos.vy = -0x7D000;
        cam->handler[idx] = CAMH_STOP;
    }
    return 0;
}

/*
================
Btl_CamEyeIdle

The last handler (7) of the eye: does nothing
================
*/
s32 Btl_CamEyeIdle( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->lastHandler[idx] = cam->handler[idx];
    }
    return 0;
}

/*
================
Btl_RunCamEye

Runs the handler of the eye of cam (ctx->cam); with the camera setting gameSettings.battleView set,
battle states from 12 on but 16 take CAMH_PRESET
================
*/
void Btl_RunCamEye( btlCtx_t *ctx, btlCam_t *cam )
{
    cam->flags |= CAMF_EYE;
    if ( gameSettings.battleView != MVS_MOTION && ctx->state >= 12 && ctx->state != 16 ) {
        cam->handler[CAM_EYE] = CAMH_PRESET;
        cam->flags &= ~CAMF_EYE;
    }
    camEyeHandlers[cam->handler[CAM_EYE]]( ctx, cam, CAM_EYE );
}

/* ===== The handlers of the point looked at ===== */

/*
================
Btl_CamAtStop

Handler 0 (CAMH_STOP) of the point looked at: ends it
================
*/
s32 Btl_CamAtStop( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    cam->flags &= ~CAMF_AT;
    cam->lastHandler[idx] = cam->handler[idx];
    return 0;
}

/*
================
Btl_CamAtHome

Handler 1 (CAMH_HOME) of the point looked at: from where it is back to cam->home in 16 frames
================
*/
s32 Btl_CamAtHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->moves[idx].from = cam->moves[idx].pos;
        Btl_SetMoveTo( &cam->moves[idx], &cam->home[idx] );
        cam->moves[idx].frames = 16;
        cam->moves[idx].left = 16;
        cam->lastHandler[idx] = cam->handler[idx];
    } else if ( Btl_StepMove( &cam->moves[idx] ) == 0 ) {
        cam->handler[idx] = CAMH_STOP;
    }
    return 0;
}

/*
================
Btl_CamAtSetHome

Handlers 2 and 3 (CAMH_SET_HOME, CAMH_PRESET) of the point looked at: puts it at cam->home
(CAMH_PRESET at camPresets when the camera setting gameSettings.battleView is MVS_SIDE or more)
================
*/
s32 Btl_CamAtSetHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    btlMove_t *move;

    move = &cam->moves[idx];
    Btl_SetMoveTo( move, &cam->home[idx] );
    if ( cam->handler[idx] == CAMH_PRESET && gameSettings.battleView >= MVS_SIDE ) {
        Btl_SetMoveTo( move, &camPresets[idx] );
    }
    cam->moves[idx].from = cam->moves[idx].to;
    cam->moves[idx].pos = cam->moves[idx].from;
    cam->moves[idx].frames = 0;
    cam->moves[idx].left = 0;
    cam->lastHandler[idx] = cam->handler[idx];
    cam->handler[idx] = CAMH_STOP;
    return 0;
}

/*
================
Btl_CamAtMove

Handler 4 (CAMH_MOVE) of the point looked at: starts from where it is, then steps it
(Btl_EaseMove when its ease is set)
================
*/
s32 Btl_CamAtMove( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    s32 running;

    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->moves[idx].from = cam->moves[idx].pos;
        cam->lastHandler[idx] = cam->handler[idx];
    } else {
        if ( cam->moves[idx].ease != 0 ) {
            running = Btl_EaseMove( &cam->moves[idx] );
        } else {
            running = Btl_StepMove( &cam->moves[idx] );
        }
        if ( running == 0 ) {
            cam->handler[idx] = CAMH_STOP;
        }
    }
    return 0;
}

/*
================
Btl_CamAtUnitMid

Handler 5 (CAMH_AT_UNIT_MID) of the point looked at: puts it halfway between to and pos of the
move of the unit it follows (cam->follow), the latter plus the unit's offset
================
*/
s32 Btl_CamAtUnitMid( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    btlUnit_t           *unit;
    btlMove_t    move;

    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->lastHandler[idx] = cam->handler[idx];
    } else {
        unit = cam->follow[idx];
        move = unit->move;
        Btl_AddPos( &move.pos, &unit->offset );
        cam->moves[idx].pos.vx = ( move.pos.vx + move.to.vx ) / 2;
        cam->moves[idx].pos.vz = ( move.pos.vz + move.to.vz ) / 2;
    }
    return 0;
}

/*
================
Btl_CamAtUnit

Handler 6 (CAMH_AT_UNIT) of the point looked at: takes the move of the unit it follows
(cam->follow), plus the unit's camOffset
================
*/
s32 Btl_CamAtUnit( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    btlUnit_t *unit;

    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->lastHandler[idx] = cam->handler[idx];
    } else {
        unit = cam->follow[idx];
        cam->moves[idx] = unit->move;
        Btl_AddPos( &cam->moves[idx].pos, &unit->camOffset );
    }
    return 0;
}

/*
================
Btl_CamAtIdle

The last handler of the point looked at: does nothing
================
*/
s32 Btl_CamAtIdle( btlCtx_t *ctx, btlCam_t *cam, s32 idx )
{
    if ( cam->handler[idx] != cam->lastHandler[idx] ) {
        cam->lastHandler[idx] = cam->handler[idx];
    }
    cam->lastHandler[idx] = cam->handler[idx];
    return 0;
}

/*
================
Btl_RunCamAt

Runs the handler of the point looked at of cam (ctx->cam); with the camera setting
gameSettings.battleView set, battle states from 12 on but 16 take CAMH_PRESET
================
*/
void Btl_RunCamAt( btlCtx_t *ctx, btlCam_t *cam )
{
    cam->flags |= CAMF_AT;
    if ( gameSettings.battleView != MVS_MOTION && ctx->state >= 12 && ctx->state != 16 ) {
        cam->handler[CAM_AT] = CAMH_PRESET;
        cam->flags &= ~CAMF_AT;
    }
    camAtHandlers[cam->handler[CAM_AT]]( ctx, cam, CAM_AT );
}

/* ===== The handlers of the light ===== */

/*
================
Btl_LightStop

Handler 0 (LIGHTH_STOP) of the move of ctx->light: ends it
================
*/
s32 Btl_LightStop( btlCtx_t *ctx, btlLight_t *obj )
{
    obj->flags &= ~LIGHTF_MOVE;
    obj->lastHandler = obj->handler;
    return 0;
}

/*
================
Btl_LightHome

Handler 1 (LIGHTH_HOME): from where it is back to obj->home, in 32 frames unless they are set
================
*/
s32 Btl_LightHome( btlCtx_t *ctx, btlLight_t *obj )
{
    if ( obj->handler != obj->lastHandler ) {
        obj->move.from = obj->move.pos;
        Btl_SetMoveTo( &obj->move, &obj->home );
        if ( obj->move.left == 0 ) {
            obj->move.frames = 32;
            obj->move.left = 32;
        }
        obj->lastHandler = obj->handler;
    } else if ( Btl_StepMove( &obj->move ) == 0 ) {
        obj->handler = LIGHTH_STOP;
    }
    return 0;
}

/*
================
Btl_LightMove

Handler 2 (LIGHTH_MOVE): starts from where it is, then steps it (Btl_EaseMove when its ease is
set)
================
*/
s32 Btl_LightMove( btlCtx_t *ctx, btlLight_t *obj )
{
    s32 running;

    if ( obj->handler != obj->lastHandler ) {
        obj->move.from = obj->move.pos;
        obj->lastHandler = obj->handler;
    } else {
        if ( obj->move.ease != 0 ) {
            running = Btl_EaseMove( &obj->move );
        } else {
            running = Btl_StepMove( &obj->move );
        }
        if ( running == 0 ) {
            obj->handler = LIGHTH_STOP;
        }
    }
    return 0;
}

/*
================
Btl_LightCircle

Handler 3 (LIGHTH_CIRCLE): circles from like Btl_CamEyeCircle, the radius fixed
================
*/
s32 Btl_LightCircle( btlCtx_t *ctx, btlLight_t *obj )
{
    btlMove_t *move;

    move = &obj->move;
    if ( obj->handler != obj->lastHandler ) {
        obj->lastHandler = obj->handler;
    } else {
        move->pos.vx = move->from.vx;
        move->pos.vy = move->from.vy;
        move->pos.vz = move->from.vz;
        move->pos.vx += ( move->to.vx * rsin( move->to.vy ) / 4096 ) << 8;
        move->pos.vz += ( move->to.vx * rcos( move->to.vy ) / 4096 ) << 8;
        move->to.vy += move->ease;
        if ( move->frames > 0 && --move->frames == 0 ) {
            obj->handler = LIGHTH_STOP;
        }
    }
    return 0;
}

/*
================
Btl_LightIdle

The last handler of the light: does nothing
================
*/
s32 Btl_LightIdle( btlCtx_t *ctx, btlLight_t *obj )
{
    if ( obj->handler != obj->lastHandler ) {
        obj->lastHandler = obj->handler;
    }
    return 0;
}

/*
================
Btl_RunLight

Runs the handler of obj (ctx->light)
================
*/
void Btl_RunLight( btlCtx_t *ctx, btlLight_t *obj )
{
    obj->flags |= LIGHTF_MOVE;
    lightHandlers[obj->handler]( ctx, obj );
}

/* ===== The shake ===== */

/*
================
Btl_ShakeCamera

The shake of ctx->cam (flag 0x4): from Btl_ResetScreen's place, a random step of up to half
its size each way, for cam.shakeFrames frames, the size shrinking by one a frame
================
*/
void Btl_ShakeCamera( btlCtx_t *ctx )
{
    s32 half;

    if ( ctx->cam.flags & CAMF_SHAKE ) {
        Btl_ResetScreen( ctx );
        if ( ctx->cam.shakeFrames >= 2 ) {
            half = ctx->cam.shakeSize / 2;
            if ( half > 0 ) {
                ctx->offsetX += rand() % half - ctx->cam.shakeSize;
                ctx->offsetY += rand() % half - ctx->cam.shakeSize;
            }
            ctx->cam.shakeFrames--;
            ctx->cam.shakeSize--;
        } else {
            ctx->cam.flags &= ~CAMF_SHAKE;
        }
    }
}
