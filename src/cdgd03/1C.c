// 1C.c -- BIN\CDGD.BIN entry 3, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd03/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 (placed by the kind, D_8017DA80) and plays its first animation of D_8017DA30, step 1
grows it to 0x1000; step 2 for the first kind on frame 20 darkens the screen, aims the camera
and starts the effect on every unit of every group; for the second kind the model moves back
from frame 11 to 25 and forward from 31 to 57, with a camera turn on frame 40 and on frame 45
the effect on every unit, func_8017D518 on the first unit and a flash. Steps 2-4 play the
animations of the table one after the other, step 5 shrinks the second kind's model and fades
to white once no effect is left, step 6 waits for the fade and returns 1. Each frame plays the
sound of the loaded animation's D_8017DA50 row on its cue frames
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;
    s32               j;

    D_8017DA80 = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        if ( !D_8017DA80 ) {
            obj->view.trans.vx = 0;
            obj->view.trans.vy = -0x96;
            obj->view.trans.vz = -0xFA;
            func_8017C708( ctx, obj );
        } else {
            obj->view.trans.vx = 0;
            obj->view.trans.vy = -0x96;
            obj->view.trans.vz = 0x64;
            func_8017C860( ctx, obj );
        }
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017DA30[D_8017DA80][0], 4 );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
            if ( !D_8017DA80 ) {
                func_8017C794( ctx, obj );
            } else {
                func_8017C8A8( ctx, obj );
            }
        }
        break;
    case 2:
        if ( !D_8017DA80 ) {
            // two tests, as retail makes them (the second kind's frames are ranges)
            if ( obj->anim.frame >= 20 ) {
                if ( obj->anim.frame == 20 ) {
                    Btl_SetFieldColor( ctx, 0, 0, 0, 1, 0 );
                    Btl_SetLightColor( ctx, 0x7000, 0x7000, 0x7000, 0, 0, 2 );
                    Btl_SetLightColor( ctx, 0, 0, 0, 0, 0, 4 );
                    ctx->light.move.pos.vx = obj->view.trans.vx << 8;
                    ctx->light.move.pos.vy = ( obj->view.trans.vy + 0x64 ) << 8;
                    ctx->light.move.pos.vz = ( obj->view.trans.vz + 0x50 ) << 8;
                    func_8017C7F8( ctx, obj );
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the
                        // animation row below, as in cdgd09's handler
                        k = ctx->groups.ids[i];
                        group = &ctx->groups.group[k];
                        for ( j = 0; j < group->count; j++ ) {
                            func_8017C97C( ctx, unit,
                                           &ctx->groups.group[k].unit[group->ids[j]],
                                           &obj->view.trans );
                        }
                    }
                }
            }
        } else if ( obj->anim.frame >= 11 ) {
            if ( obj->anim.frame < 26 ) {
                obj->view.trans.vz -= 0x6C;
            } else if ( obj->anim.frame >= 31 ) {
                if ( obj->anim.frame >= 40 && obj->anim.frame < 58 ) {
                    if ( obj->anim.frame == 40 ) {
                        func_8017C910( ctx, obj );
                    }
                    if ( obj->anim.frame == 45 ) {
                        for ( i = 0; i < ctx->groups.count; i++ ) {
                            k = ctx->groups.ids[i];
                            group = &ctx->groups.group[k];
                            for ( j = 0; j < group->count; j++ ) {
                                func_8017C97C( ctx, unit,
                                               &ctx->groups.group[k].unit[group->ids[j]],
                                               &obj->view.trans );
                            }
                        }
                        group = &ctx->groups.group[ctx->groups.ids[0]];
                        func_8017D518( ctx, &group->unit[group->ids[0]] );
                        func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
                    }
                }
                if ( obj->anim.frame < 58 ) {
                    obj->view.trans.vz += 0x6C;
                }
            }
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017DA30[D_8017DA80][unit->step - 1];
            if ( anim >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, anim, 4 );
                unit->step++;
            } else {
                unit->step = 5;
            }
        }
        break;
    case 5:
        if ( D_8017DA80 && obj->view.scale.vx != 0 ) {
            obj->view.scale.vx -= 0x100;
            obj->view.scale.vy -= 0x100;
            obj->view.scale.vz -= 0x100;
        }
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            func_8002DC34( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 6:
        if ( !func_8002DCCC() ) {
            Btl_ReturnLightColor( ctx, 0, 6 );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017DA50[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DA50[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017DA50[k][i] ) {
                    Snd_Play( D_8017DA50[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C708

Sets up the camera moves
================
*/
void func_8017C708( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x38C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0xB000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x1F000;
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].to.vz = 0xFF00;
    ctx->cam.moves[CAM_EYE].frames = 13;
    ctx->cam.moves[CAM_EYE].left = 13;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x7A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0x3000;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = -0xB000;
    ctx->cam.moves[CAM_AT].frames = 13;
    ctx->cam.moves[CAM_AT].left = 13;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C794

Moves the camera eye and target over 16 frames
================
*/
void func_8017C794( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x21400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].to.vz = -0x4000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = -0xB000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C7F8

Sets up the camera moves
================
*/
void func_8017C7F8( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x25400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xA000;
    ctx->cam.moves[CAM_EYE].to.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = 0x4000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C860

Sets up the camera moves
================
*/
void func_8017C860( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x19C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x14000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x44000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x8A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0x8000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C8A8

Sets up the camera moves
================
*/
void func_8017C8A8( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x3C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x19000;
    ctx->cam.moves[CAM_EYE].to.vx = -0xC400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x19000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x9A00;
    ctx->cam.moves[CAM_AT].pos.vz = -0x6000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C910

Sets up the camera moves
================
*/
void func_8017C910( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x19400;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x15000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x1F000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = -0x2000;
    ctx->cam.moves[CAM_AT].pos.vy = -0x9A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0xD000;
    ctx->cam.moves[CAM_AT].to.vx = -0x2000;
    ctx->cam.moves[CAM_AT].to.vy = -0x9A00;
    ctx->cam.moves[CAM_AT].to.vz = 0xD000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C97C

Starts effect 0x5E3 from unit to target: for the second kind (D_8017DA80) 16 entries of kind 1
at target's place plus its offset, moved up to 0x7F units at random across and at height
pos->vz - 0x74, each to rise from there by up to 0x1FF units over 16 to 19 frames; else 8
entries of kind 0 from pos (moved at random by up to 0x3F units) to target's place plus its
offset over 8 frames. The entries start two frames apart
================
*/
s32 func_8017C97C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 n;
    s32 i;
    s32 j;
    s32 id;

    n = 8;
    if ( D_8017DA80 ) {
        n = 16;
    }
    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].flags = 2;
            entries[i].unk_1 = D_8017DA80 != 0;
            if ( D_8017DA80 ) {
                entries[i].move.from = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
                entries[i].move.from.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
                entries[i].move.from.vy += ( ( rand() & 0xFF ) - 0x7F ) << 8;
                entries[i].move.from.vz = ( pos->vz - 0x74 ) << 8;
                entries[i].move.to = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
                entries[i].move.to.vx = entries[i].move.from.vx;
                entries[i].move.to.vy = entries[i].move.from.vy;
                entries[i].move.to.vz += ( rand() & 0x1FF ) << 8;
            } else {
                entries[i].move.from.vx = ( pos->vx + ( rand() & 0x7F ) - 0x3F ) << 8;
                entries[i].move.from.vy = ( pos->vy + ( rand() & 0x3F ) ) << 8;
                entries[i].move.from.vz = ( pos->vz + 0x43 ) << 8;
                entries[i].move.to = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            }
            entries[i].move.frames = entries[i].move.left = D_8017DA80 ? ( rand() & 3 ) + 16 : 8;
            entries[i].move.ease = i * 2 + j;
        }
        id = Btl_StartUpperEffect( ctx, 0x5E3, n, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017CC58

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flag 0x1) at its place, turned half a turn (0x800) about y, at size 0x1000 (0x2000
for kind D_8017DA80), and for that kind grey 0x80 (flag 0x8); the colour D_8017DA84 starts at
0x1000. Step 2: an entry counts down its delay unk_4.unk_8; then it steps its move and grows by
0x100 a frame; once its frames run out its model goes, for kind D_8017DA80 only after fading by 8
a frame. Each frame of step 2 raises the colour by 0x80 up to 0x4000 and sets it
(Btl_SetLightColor). When nothing is left the record ends, takes one from btlEffectsLeft and, for kind
0, starts func_8017D018 at the last entry's place
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CC58( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz =
                    D_8017DA80 ? 0x2000 : 0x1000;
                model->view.rot.vy += 0x800;
                if ( D_8017DA80 ) {
                    model->flags |= 0x8;
                    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                }
            }
        }
        D_8017DA84.vx = D_8017DA84.vy = D_8017DA84.vz = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    entry->move.ease--;
                    live++;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    model->view.scale.vx += 0x100;
                    model->view.scale.vy += 0x100;
                    model->view.scale.vz += 0x100;
                    if ( move->left != 0 ) {
                        live++;
                        continue;
                    }
                    if ( D_8017DA80 ) {
                        model->flags |= 0x8;
                        model->unk_6C[0] -= 8;
                        model->unk_6C[1] -= 8;
                        model->unk_6C[2] -= 8;
                        if ( model->unk_6C[0] != 0 ) {
                            live++;
                            continue;
                        }
                    }
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( D_8017DA84.vx < 0x4000 ) {
            D_8017DA84.vx += 0x80;
            D_8017DA84.vy += 0x80;
            D_8017DA84.vz += 0x80;
        }
        Btl_SetLightColor( ctx, D_8017DA84.vx, D_8017DA84.vy, D_8017DA84.vz, 0, 0, 2 );
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            if ( !D_8017DA80 ) {
                // BUG: move is the last entry that reached its move; it is unset when none did
                func_8017D018( ctx, move->pos.vx, move->pos.vy, move->pos.vz, 4 );
            }
        }
        break;
    }
}

/*
================
func_8017D018

Starts effect 0x5E4 D_8017DA80 + 1 times, five frames apart: 10 entries of kind 0x50 at (x, y, z)
================
*/
void func_8017D018( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x50;
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
        entries[i].move.left = delay;
    }
    for ( i = 0; i < D_8017DA80 + 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x5E4, 10, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 5;
        }
    }
}

/*
================
func_8017D100

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from btlEffectsLeft
================
*/
void func_8017D100( btlCtx_t *ctx, btlEffect_t *rec )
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
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                if ( entry->move.left >= 0 ) {
                    model->flags |= 0x4;
                    model->unk_2 = entry->move.left;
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
func_8017D518

Starts effect 0x61A on unit: four entries of kinds 0x4A..0x4D at its place plus its offset, on
the ground, turning one way and the other; the effect's timer 8
================
*/
s32 func_8017D518( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = i + 0x4A;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.left = 4 - i;
        entries[i].move.from.vy = 0;
        if ( i & 1 ) {
            entries[i].move.ease = 0x10;
        } else {
            entries[i].move.ease = -0x10;
        }
        entries[i].move.frames = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0x61A, 4, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
func_8017D630

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flag 0x1) at its place at scale 0, green 8, and gives the entry the record's
unk_6 as its count. Steps 2 and 3: each model turns by unk_4.unk_8 and grows (0x2AA wide,
0x200 high); its count moves by unk_6. In step 2 its lit colours move by unk_6 too, and a
count reaching 0x80 holds them at 0x80; in step 3 the model shrinks in height by 0x400 and
sinks by unk_4.unk_4 * 0xC00, and a count reaching 0 drops it. When nothing is left step 2
moves on to step 3 with unk_6 negated, and step 3 ends the record and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D630( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                move = &entry->move;
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0;
                model->flags |= 0x8;
                model->unk_6C[0] = 0;
                model->unk_6C[1] = 8;
                model->unk_6C[2] = 0;
                move->frames = rec->timer;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                model->view.rot.vy += move->ease;
                model->view.scale.vx += 0x2AA;
                model->view.scale.vy += 0x200;
                model->view.scale.vz += 0x2AA;
                move->frames += rec->timer;
                if ( rec->step == 2 ) {
                    if ( model->unk_6C[0] ) {
                        model->unk_6C[0] += rec->timer;
                    }
                    if ( model->unk_6C[1] ) {
                        model->unk_6C[1] += rec->timer;
                    }
                    if ( model->unk_6C[2] ) {
                        model->unk_6C[2] += rec->timer;
                    }
                }
                model->flags |= 0x8;
                if ( rec->step == 2 ) {
                    if ( move->frames >= 0x80 ) {
                        if ( model->unk_6C[0] ) {
                            model->unk_6C[0] = 0x80;
                        }
                        if ( model->unk_6C[1] ) {
                            model->unk_6C[1] = 0x80;
                        }
                        if ( model->unk_6C[2] ) {
                            model->unk_6C[2] = 0x80;
                        }
                    } else {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    model->view.scale.vy -= 0x400;
                    move->pos.vy -= move->left * 0xC00;
                    Btl_PlaceView( move, &model->view );
                    if ( move->frames <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
                rec->timer *= -1;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}
