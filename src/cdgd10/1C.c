// 1C.c -- BIN\CDGD.BIN entry 10, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd10/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a guardianCmds handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017DA38, step 1 grows it to 0xC00, fades the colour
back and moves the view, step 2 starts the effect of the kind (D_8017DAA8) once (D_8017DAAC) on
the first unit of the side, steps 2-4 play the animations of the table one after the other,
step 5 fades to white once no effect is left, step 6 waits for the fade and returns 1. Each
frame plays the sound of the loaded animation's D_8017DA58 row on its cue frames
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    VECTOR            pos;
    btlGroup_t *group;
    btlUnit_t         *target;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017DAA8 = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0xC8;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017DA38[D_8017DAA8][0], 4 );
        func_8017C4A4( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0xC00 ) {
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
            setVector( &pos, 0, -0xFA, -0xFA0 );
            Btl_MoveLight( ctx, &ctx->light.move.pos, &pos, 0x10 );
            D_8017DAAC = 0;
        }
        break;
    case 2:
        if ( !D_8017DAA8 ) {
            if ( obj->anim.frame == 23 && !D_8017DAAC ) {
                D_8017DAAC = 1;
                group = &ctx->groups.group[ctx->groups.ids[0]];
                target = &group->unit[group->ids[0]];
                func_8017D044( ctx, unit, target, &obj->view.trans );
                func_8017C598( ctx, obj );
            }
        } else if ( obj->anim.frame == 20 && !D_8017DAAC ) {
            D_8017DAAC = 1;
            group = &ctx->groups.group[ctx->groups.ids[0]];
            target = &group->unit[group->ids[0]];
            func_8017D044( ctx, unit, target, &obj->view.trans );
            func_8017D554( ctx, unit, target );
            func_8017C604( ctx, obj );
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017DA38[D_8017DAA8][unit->step - 1];
            if ( anim >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, anim, 4 );
                unit->step++;
            } else {
                unit->step = 5;
            }
        }
        break;
    case 5:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Gfx_SetFade( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 6:
        if ( !Gfx_IsFading() ) {
            Btl_ReturnLightColor( ctx, 0, 6 );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017DA58[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DA58[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017DA58[k][i] ) {
                    Snd_Play( D_8017DA58[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C4A4

Moves the camera eye over 32 frames, and puts the camera target at the model
================
*/
void func_8017C4A4( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x4B000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C528

Sets up the camera moves
================
*/
void func_8017C528( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = unit->hp << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( unit->maxHp - 0x64 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = unit->mp << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C598

Sets up the camera moves
================
*/
void func_8017C598( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x28400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x36000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = -0x2000;
    ctx->cam.moves[CAM_AT].to.vy = -0x8C00;
    ctx->cam.moves[CAM_AT].to.vz = 0x600;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C604

Sets up the camera moves
================
*/
void func_8017C604( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x3A400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x11200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x28000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAC00;
    ctx->cam.moves[CAM_AT].to.vz = 0x600;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C66C

Starts effect 0x5FC on target: 8 entries of kind 0x4F at pos (moved 0x14 right, raised by
0x104, 0xA0 back), each with a random spread and a start 4 frames after the one before
================
*/
s32 func_8017C66C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffectEntry_t *entry;
    s32 i;
    s32 delay;
    s32 dx;
    s32 dz;
    s32 id;

    for ( i = 0, delay = 0; i < 8; i++, delay += 4 ) {
        entry = &entries[i];
        entry->flags = 2;
        entry->gfxId = 0x4F;
        entry->move.from.vx = pos->vx + 0x1400;
        entry->move.from.vy = pos->vy - 0x10400;
        entry->move.from.vz = pos->vz - 0xA000;
        dx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
        dz = ( rand() & 0x1FF ) << 8;
        entry->move.ease = delay;
        entry->move.to.vx = dx;
        entry->move.to.vy = 0;
        entry->move.to.vz = dz;
    }
    id = Btl_StartUpperEffect( ctx, 0x5FC, 8, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017C79C

Effect handler. Step 1: the record moves on; each entry with a model turns it on (Btl_SetModel,
flags 0x1 and 0x4, clutRow = 2) facing along its move (Btl_AngleTo, pitched by Btl_NegAngleTo),
flat (scale.vy 0), over 8 frames. Step 2 counts each entry's delay down first; then the model
steps its move but stays at the place before the step and stretches to the length of the step
(from its start's height, Btl_MoveLength). At the end of the move it starts func_8017CB98 at the
move's end, 2 frames later, and marks its frames -1; from then on it narrows by 0x100 a frame and
goes at 0. When nothing is left the record ends and takes one from btlEffectsLeft
================
*/
void func_8017C79C( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     dy;
    s32                     dxz;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                model->flags |= 0x4;
                model->clutRow = 2;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (5BA18.h)
                model->view.rot.vy = Btl_AngleTo( entry->move.from.vz,
                                                       entry->move.from.vx,
                                                       entry->move.to.vz,
                                                       entry->move.to.vx );
                model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                       entry->move.from.vz,
                                                       entry->move.to.vy,
                                                       entry->move.to.vz );
                model->view.scale.vy = 0;
                entry->move.frames = 8;
                entry->move.left = 8;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( move->ease != 0 ) {
                    live++;
                    move->ease--;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    if ( move->left > 0 ) {
                        prev = move->pos;
                        Btl_StepMove( move );
                        next = move->pos;
                        move->pos = prev;
                        Btl_PlaceView( move, &model->view );
                        prev = move->to;
                        move->to = next;
                        dy = move->from.vy - move->pos.vy;
                        dxz = Btl_MoveLength( move );
                        model->view.scale.vy = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 100;
                        move->to = prev;
                        live++;
                    } else if ( move->left == 0 ) {
                        func_8017CB98( ctx, move->to.vx, move->to.vy, move->to.vz, 2 );
                        live++;
                        move->left = -1;
                    } else {
                        model->view.scale.vx -= 0x100;
                        if ( model->view.scale.vx > 0 ) {
                            live++;
                        } else {
                            entry->flags &= ~0x1;
                            model->used = 0;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017CB98

Starts effect 0x5FD: 10 entries
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB98( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x50;
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
        entries[i].move.left = delay;
    }
    id = Btl_StartUpperEffect( ctx, 0x5FD, 10, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
    }
}

/*
================
func_8017CC2C

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from btlEffectsLeft
================
*/
void func_8017CC2C( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;
    s32                     scale;
    s32                     frames;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                if ( entry->move.left >= 0 ) {
                    model->flags |= 0x4;
                    model->clutRow = entry->move.left;
                }
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x6000;
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                Btl_ScatterEntry( entry, pos, i, 1 );
                entry->move.frames = 20;
                entry->move.left = 20;
                Btl_PlaceView( &entry->move, &model->view );
            }
        }
        rec->timer = 20;
    } else {
        live = 0;
        entry = rec->entries;
        scale = 6;
        frames = 20;
        if ( rec->timer != 0 ) {
            rec->timer--;
        }
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.scale.vx -= ( scale << 12 ) / frames;
                model->view.scale.vy -= ( scale << 12 ) / frames;
                model->view.scale.vz -= ( scale << 12 ) / frames;
                Btl_StepMove( &entry->move );
                Btl_PlaceView( &entry->move, &model->view );
                if ( model->used ) {
                    if ( rec->timer <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/*
================
func_8017D044

Starts effect 0x5FE 4 times from unit to target: 16 entries of kind 0x4F at pos moved by (0,
-0xFA00, -0x12C00), their move.frames the round and their move.ease a quarter of their index,
plus one
================
*/
s32 func_8017D044( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 4; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy - 0xFA00;
            entries[i].move.from.vz = pos->vz - 0x12C00;
            entries[i].move.frames = j;
            entries[i].move.ease = i / 4 + 1;
        }
        id = Btl_StartUpperEffect( ctx, 0x5FE, 16, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017D16C

Effect handler. Step 1: each entry with a model turns it on (Btl_SetModel, flags 0x1, 0x4 and
0x8, clutRow = 2, colour 0x80 grey) at its move's place, turned about z by its share of a circle
plus a quarter share per frame of its move, flat (scale.vx 0); the colour (D_8017DAB0)
starts at 0x1000. Step 2 counts each entry's delay down first, then opens the model out
(view.scale 0x6000 by a random height). Every frame the model shows a random frame (clutRow 0..7),
turns 16 more, grows by 0x100 and narrows by 0x100 while wide, and fades by 2; it goes when
black. The colour rises by 0x80 a frame to 0x4000 (Btl_SetLightColor). When nothing is left the
record ends and takes one from btlEffectsLeft
================
*/
void func_8017D16C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // B2/B3: declared, unused; func_8017C79C uses prev and next at sp+0x18/0x28, the same slots
    // among its locals, and EU (cdk) keeps the same 0x20 (make eucheck: source)
    VECTOR                  prev;   // R36: declared, unused (see above)
    VECTOR                  next;   // R36: declared, unused (see above)
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                model->flags |= 0xC;
                model->clutRow = 2;
                model->color[0] = model->color[1] = model->color[2] = 0x80;
                Btl_PlaceView( move, &model->view );
                model->view.rot.vz = 0x1000 / rec->count * i
                                        + 0x1000 / rec->count / 4 * move->frames;
                model->view.rot.vx = 0;
                model->view.scale.vx = 0;
            }
        }
        D_8017DAB0[0] = D_8017DAB0[1] = D_8017DAB0[2] = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( move->ease != 0 ) {
                    live++;
                    if ( --move->ease != 0 ) {
                        continue;
                    }
                    model->view.scale.vx = 0x6000;
                    model->view.scale.vy = rand() & 0xFFF;
                }
                model->flags |= 0xC;
                model->clutRow = rand() & 0x7;
                model->view.rot.vz += 16;
                model->view.scale.vy += 0x100;
                if ( model->view.scale.vx > 0 ) {
                    model->view.scale.vx -= 0x100;
                }
                model->color[0] -= 2;
                model->color[1] -= 2;
                model->color[2] -= 2;
                if ( model->color[0] ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( D_8017DAB0[0] < 0x4000 ) {
            D_8017DAB0[0] += 0x80;
            D_8017DAB0[1] += 0x80;
            D_8017DAB0[2] += 0x80;
        }
        Btl_SetLightColor( ctx, D_8017DAB0[0], D_8017DAB0[1], D_8017DAB0[2], 0, 0, 2 );
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017D554

Starts effect 0x620 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017D554( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
        entries[i].move.left = 0x10;
    }
    id = Btl_StartUpperEffect( ctx, 0x620, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x3C;
    }
    return 0;
}

/*
================
func_8017D64C

Effect handler: while its timer runs, on every other frame starts func_8017D798 at a random
place around the first entry's start (x and z within its spread move.left, which then grows
by 0x20); then the record ends and takes one from btlEffectsLeft
================
*/
void func_8017D64C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef08 func_8017C1F0 uses it at sp+0x10
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    s32 d;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            func_8017D798( ctx, &move->pos );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
func_8017D798

Starts effect 0x621: one entry of kind 0x64
================
*/
void func_8017D798( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entry;

    entry.flags = 2;
    entry.gfxId = 0x64;
    entry.move.from.vx = pos->vx;
    entry.move.from.vy = 0;
    entry.move.from.vz = pos->vz;
    Btl_StartUpperEffect( ctx, 0x621, 1, &entry );
}

/*
================
func_8017D7E4

Effect handler. Step 1: shows each entry's model, placed, flat (z scale 0), tilted -0x400,
coloured from D_8017DA88 at random. Step 2: places each model, shrinking by 0x200 a frame in x
and y and growing by 0x800 in z until it is gone, then drops it; the record ends when no entry
is left, and takes one from btlEffectsLeft
================
*/
void func_8017D7E4( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     k;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vz = 0;
                model->view.rot.vx = -0x400;
                model->flags |= 0x8;
                k = rand() & 7;
                model->color[0] = D_8017DA88[k].r;
                model->color[1] = D_8017DA88[k].g;
                model->color[2] = D_8017DA88[k].b;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx -= 0x200;
                model->view.scale.vy -= 0x200;
                model->view.scale.vz += 0x800;
                if ( model->view.scale.vx > 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}
