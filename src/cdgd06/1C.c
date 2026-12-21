// 1C.c -- BIN\CDGD.BIN entry 6, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd06/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D448, step 1 grows it to 0x1000, step 2 fades the
colour back on frame 36 and starts func_8017C5A4 on the first unit of the side on frame 74,
step 3 waits for the effects, steps 2-4 play the animations of the table one after the other
once no effect is left, step 5 fades to white, step 6 waits for the fade and returns 1. Each
frame plays the sound of the loaded animation's D_8017D468 row on its cue frames. The step-2
cues sit in the template's two arms by kind (cdgd16, cdgd20 give the arms different cues); here
both kinds have the same ones, and GCC merges the arms (the register allocation shows them)
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D498 = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = 0;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017D448[D_8017D498][0], 4 );
        func_8017C428( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x80;
        obj->view.scale.vy += 0x80;
        obj->view.scale.vz += 0x80;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            func_8017C4B0( ctx, obj );
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D498 ) {
            if ( obj->anim.frame == 36 ) {
                Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
                func_8017C4F0( ctx, obj );
            }
            if ( obj->anim.frame == 74 ) {
                unit->step++;
                func_8017C558( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                func_8017C5A4( ctx, unit, &group->unit[group->ids[0]] );
            }
        } else {
            if ( obj->anim.frame == 36 ) {
                Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
                func_8017C4F0( ctx, obj );
            }
            if ( obj->anim.frame == 74 ) {
                unit->step++;
                func_8017C558( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                func_8017C5A4( ctx, unit, &group->unit[group->ids[0]] );
            }
        }
    case 3:
        if ( unit->step == 3 && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
    case 4:
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            anim = D_8017D448[D_8017D498][unit->step - 1];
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
        if ( k >= 0 && D_8017D468[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D468[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D468[k][i] ) {
                    Snd_Play( D_8017D468[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C428

Moves the camera eye over 30 frames, and puts the camera target 0x9C above the model
================
*/
void func_8017C428( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = -0x16300;
    ctx->cam.moves[CAM_EYE].to.vy = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vz = -0x38400;
    ctx->cam.moves[CAM_EYE].frames = 30;
    ctx->cam.moves[CAM_EYE].left = 30;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x9C ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C4B0

Sets up the camera moves
================
*/
void func_8017C4B0( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x34000;
    ctx->cam.moves[CAM_EYE].to.vy = -0xE400;
    ctx->cam.moves[CAM_EYE].to.vz = 0x46000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
}

/*
================
func_8017C4F0

Sets up the camera moves
================
*/
void func_8017C4F0( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x3B400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x6E000;
    ctx->cam.moves[CAM_EYE].frames = 24;
    ctx->cam.moves[CAM_EYE].left = 24;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x2BC00;
    ctx->cam.moves[CAM_AT].to.vz = -0xFA00;
    ctx->cam.moves[CAM_AT].frames = 24;
    ctx->cam.moves[CAM_AT].left = 24;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C558

Places the camera's two ends and starts camera step 8
================
*/
void func_8017C558( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x3E800;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = 0;
    ctx->cam.moves[CAM_AT].pos.vz = 0xFA00;
    Btl_CamOrbit( ctx, 8 );
}

/*
================
func_8017C5A4

Starts effect 0x5E5 from unit to target: 16 entries of kind 2 at target's place plus its offset,
moved at random around it and raised by 0x200..0x3FF, over 8 frames, two frames apart; with
D_8017D498 one entry of kind 0 straight above it instead
================
*/
s32 func_8017C5A4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 n;
    s32 id;

    n = 16;
    if ( D_8017D498 ) {
        n = 1;
    }
    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].flags = 2;
            if ( D_8017D498 ) {
                entries[i].unk_1 = 0;
                entries[i].move.from = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
                entries[i].move.from.vx = 0;
                entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
                entries[i].move.to.vy = 0;
                entries[i].move.to.vx = entries[i].move.from.vx;
                entries[i].move.to.vz = entries[i].move.from.vz;
            } else {
                entries[i].unk_1 = 2;
                entries[i].move.from = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
                entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
                entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
                entries[i].move.from.vz += ( ( rand() & 0x1FF ) - 0xFF ) << 8;
                entries[i].move.to.vy = 0;
                entries[i].move.to.vx = entries[i].move.from.vx;
                entries[i].move.to.vz = entries[i].move.from.vz;
            }
            entries[i].move.left = 8;
            entries[i].move.frames = 8;
            entries[i].move.ease = j * 32 + i * 2;
        }
        id = Btl_StartUpperEffect( ctx, 0x5E5, n, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017C7D8

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flag 0x1) at its place; the colour D_8017D49C starts at 0x1000. Step 2: each
entry counts down its delay unk_4.unk_8, then steps its move; when its frames run out it starts
func_8017CAD8 (and, for D_8017D498, func_8017D028) at its place and its delay becomes -1, after
which its model narrows by 0x200 a frame and goes. Each frame of step 2 raises the colour by
0x80 up to 0x4000 and sets it (Btl_SetLightColor); when nothing is left the record ends and takes
one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C7D8( btlCtx_t *ctx, btlEffect_t *rec )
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
            }
        }
        D_8017D49C.vx = D_8017D49C.vy = D_8017D49C.vz = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.ease > 0 ) {
                    entry->move.ease--;
                    live++;
                } else if ( entry->move.ease < 0 ) {
                    model->view.scale.vx -= 0x200;
                    model->view.scale.vz -= 0x200;
                    if ( model->view.scale.vx > 0 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                } else {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    if ( entry->move.left != 0 ) {
                        live++;
                    } else {
                        entry->move.ease = -1;
                        func_8017CAD8( ctx, move->pos.vx, move->pos.vy, move->pos.vz, 4 );
                        live++;
                        if ( D_8017D498 ) {
                            func_8017D028( ctx, move->pos.vx, move->pos.vy,
                                           move->pos.vz );
                        }
                    }
                }
            }
        }
        if ( D_8017D49C.vx < 0x4000 ) {
            D_8017D49C.vx += 0x80;
            D_8017D49C.vy += 0x80;
            D_8017D49C.vz += 0x80;
        }
        Btl_SetLightColor( ctx, D_8017D49C.vx, D_8017D49C.vy, D_8017D49C.vz, 0, 0, 2 );
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017CAD8

Starts effect 0x5E6: 10 entries
================
*/
void func_8017CAD8( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay )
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
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x5E6, 10, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 5;
        }
    }
}

/*
================
func_8017CB9C

Effect handler: waits out the record's timer, then shows the model of each entry in use at six
times scale (eight with D_8017D498) and a random turn, spread around the first entry's place
(Btl_ScatterEntry), as a 20-frame move (with D_8017D498 40 frames, to four times its end point).
After that it spins the models a little faster each frame and shrinks them to nothing over 20
frames (40); the record ends when no model is left, and takes one from btlEffectsLeft (as cdgd01's
func_8017CFA4)
================
*/
void func_8017CB9C( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz =
                    D_8017D498 ? 0x8000 : 0x6000;
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                Btl_ScatterEntry( entry, pos, i, 1 );
                if ( D_8017D498 ) {
                    entry->move.to.vx *= 4;
                    entry->move.to.vy *= 4;
                    entry->move.to.vz *= 4;
                }
                entry->move.left = entry->move.frames = D_8017D498 ? 40 : 20;
                Btl_PlaceView( &entry->move, &model->view );
            }
        }
        rec->timer = 20;
    } else {
        live = 0;
        scale = D_8017D498 ? 8 : 6;
        frames = D_8017D498 ? 40 : 20;
        entry = rec->entries;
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
func_8017D028

Starts effect 0x5E7: 1 entry
================
*/
s32 func_8017D028( btlCtx_t *ctx, s32 x, s32 y, s32 z )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 1;
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
    }
    id = Btl_StartUpperEffect( ctx, 0x5E7, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
func_8017D0B4

Effect handler: shows the model of each entry in use at scale 0 and the record's colour; then
grows the models, each after its delay unk_4.unk_0, lowering all but the first, and fades
their colours by the record's step unk_6: up to 0x80 (step 2), then, with the step negated,
down to 0 (step 3), when the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D0B4( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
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
                entry->move.frames = 0;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->timer;
                model->flags |= 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.scale.vx += 0x100;
                model->view.scale.vy += 0x100;
                model->view.scale.vz += 0x100;
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        move->pos.vz -= move->left;
                        Btl_PlaceView( move, &model->view );
                    }
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->timer;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->timer;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->timer;
                    }
                    model->flags |= 0x8;
                    if ( rec->step == 2 ) {
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                        } else {
                            live++;
                        }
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
