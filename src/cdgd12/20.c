// 20.c -- BIN\CDGD.BIN entry 12, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd12/20.h"

#include <rand.h>

/*
================
func_8017C020

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB,
flat (0x800, 0, 0x800) for the first kind and at scale 0 for the second (D_8017D70C), and plays
its first animation of D_8017D6BC, step 1 raises it to height 0x800 (the second kind grows in
all three), step 7 waits for the camera eye, step 2 runs the effect cue of the kind, steps 2-4
play the animations of the table one after the other, step 5 fades to white once no effect is
left, step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded
animation's D_8017D6DC row on its cue frames
================
*/
s32 func_8017C020( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D70C = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0x4B;
        obj->view.trans.vz = -0xFA;
        Btl_PlayAnim( ctx, 0xB, D_8017D6BC[D_8017D70C][0], 4 );
        if ( !D_8017D70C ) {
            setVector( &obj->view.scale, 0x800, 0, 0x800 );
            func_8017C47C( ctx, obj );
        } else {
            setVector( &obj->view.scale, 0, 0, 0 );
            func_8017C57C( ctx, obj );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        if ( !D_8017D70C ) {
            setVector( &obj->view.scale, obj->view.scale.vx, obj->view.scale.vy + 0x80,
                       obj->view.scale.vz );
        } else {
            setVector( &obj->view.scale, obj->view.scale.vx + 0x80,
                       obj->view.scale.vy + 0x80, obj->view.scale.vz + 0x80 );
        }
        if ( obj->view.scale.vy >= 0x800 ) {
            unit->step = 7;
        }
        break;
    case 7:
        if ( ctx->cam.moves[CAM_EYE].left == 0 ) {
            unit->step = 2;
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D70C ) {
            if ( obj->anim.frame == 80 ) {
                Btl_SetAnimDone( ctx, 0xB, 0 );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                func_8017CE30( ctx, unit, &group->unit[group->ids[0]] );
                func_8017C604( ctx, obj );
            }
        } else if ( obj->anim.frame == 45 ) {
            group = &ctx->groups.group[ctx->groups.ids[0]];
            func_8017C668( ctx, unit, &group->unit[group->ids[0]], &obj->view.trans );
            func_8017C514( ctx, obj );
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D6BC[D_8017D70C][unit->step - 1];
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
        if ( k >= 0 && D_8017D6DC[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D6DC[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D6DC[k][i] ) {
                    Snd_Play( D_8017D6DC[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C47C

Sets up the camera moves
================
*/
void func_8017C47C( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xD000;
    ctx->cam.moves[CAM_EYE].to.vz = 0xE000;
    ctx->cam.moves[CAM_EYE].frames = 24;
    ctx->cam.moves[CAM_EYE].left = 24;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

void func_8017C504(void) {
}

void func_8017C50C(void) {
}

/*
================
func_8017C514

Sets up the camera moves
================
*/
void func_8017C514( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x42400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x34200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x3D000;
    ctx->cam.moves[CAM_EYE].frames = 64;
    ctx->cam.moves[CAM_EYE].left = 64;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x9B00;
    ctx->cam.moves[CAM_AT].to.vz = 0x5600;
    ctx->cam.moves[CAM_AT].frames = 64;
    ctx->cam.moves[CAM_AT].left = 64;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C57C

Sets up the camera moves
================
*/
void func_8017C57C( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xD000;
    ctx->cam.moves[CAM_EYE].to.vz = 0xE000;
    ctx->cam.moves[CAM_EYE].frames = 24;
    ctx->cam.moves[CAM_EYE].left = 24;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C604

Sets up the camera moves
================
*/
void func_8017C604( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x19C00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x10200;
    ctx->cam.moves[CAM_EYE].to.vz = -0x3A000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x6B00;
    ctx->cam.moves[CAM_AT].to.vz = -0x1A00;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C668

Starts effect 0x5F6: one entry of kind 0x24 from pos moved by (0x1400, -0x3200, -0xC800) to
target's place plus its offset at that height, x cleared; the effect's timer 0x73
================
*/
s32 func_8017C668( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0x24;
        entries[i].unk_1 = 0;
        entries[i].move.from.vx = pos->vx + 0x1400;
        entries[i].move.from.vy = pos->vy - 0x3200;
        entries[i].move.from.vz = pos->vz - 0xC800;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
        entries[i].move.to.vx = 0;
        entries[i].move.to.vy = entries[i].move.from.vy;
    }
    id = Btl_StartUpperEffect( ctx, 0x5F6, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x73;
    }
    return 0;
}

/*
================
func_8017C79C

Effect handler. Step 1: the record moves on and each entry with an object shows it (kind unk_1,
1) at its place, for 40 frames. Step 2 waits out the record's unk_6. Step 3: unk_6 counts up;
each object steps its move and bobs above it by rsin( unk_6 * 51 ) / 10 (in 1/256 units) until
its frames run out, then goes and starts func_8017CA14 at its place (height 0). When nothing is
left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C79C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of obj->unk_4. R36: declared, unused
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                move = &entry->move;
                Btl_PlaceView( move, &obj->view );
                move->frames = 40;
                move->left = 40;
            }
        }
        break;
    case 2:
        if ( rec->timer != 0 ) {
            rec->timer--;
        } else {
            rec->step++;
        }
        break;
    case 3:
        live = 0;
        rec->timer++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                move->pos.vy = move->from.vy - ( rsin( rec->timer * 51 ) << 8 ) / 10;
                Btl_PlaceView( move, &obj->view );
                if ( move->left != 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                    func_8017CA14( ctx, move->pos.vx, 0, move->pos.vz );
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
func_8017CA14

Starts effect 0x5F7: 1 entry
================
*/
s32 func_8017CA14( btlCtx_t *ctx, s32 x, s32 y, s32 z )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0;
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
    }
    id = Btl_StartUpperEffect( ctx, 0x5F7, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
func_8017CA9C

Effect handler: shows the model of each entry in use at scale 0 and the record's colour; then
grows the models, each after its delay unk_4.unk_0, lowering all but the first, and fades
their colours by the record's step unk_6: up to 0x80 (step 2), then, with the step negated,
down to 0 (step 3), when the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CA9C( btlCtx_t *ctx, btlEffect_t *rec )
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

/*
================
func_8017CE30

Starts effect 0x5F8 on target: one entry of kind 0x54 at its place plus its offset, x cleared;
the effect's timer 30
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CE30( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x54;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = i * -200;
        entries[i].move.from.vx = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0x5F8, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x1E;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = 0xCC;
        effect->entries[0].move.left = 0;
    }
}

/*
================
func_8017CF40

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1 and 0x4, colour slot 8) at its place with no width or depth, at an
angle i * 0x1000 / n and the first entry's unk_4.unk_1C.vz. Then every frame each entry turns by
0x40 and counts up its unk_4.unk_4, starting func_8017D270 at its place every fourth frame; step
2 widens each model by 0x100 a frame while its vz grows by 4 up to the first entry's
unk_4.unk_8, step 3 waits out the record's unk_6, step 4 narrows them again and drops them once
vz is down to 0. When no entry is left in a step, the next one starts; after step 4 the record
ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CF40( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x80 below model and obj (make eucheck: source); the starters
    // of the family (cdef01, cdef05, cdef08, cdef09, cdef11, cdef12) use entries[2].
    // R36: declared, unused
    btlEffectEntry_t entries[2];
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0;
                model->flags |= 0x4;
                model->unk_2 = 8;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vy += 0x40;
                if ( rec->step == 2 ) {
                    move->to.vz += 4;
                    if ( move->to.vz < rec->entries[0].move.ease ) {
                        live++;
                        model->view.scale.vx += 0x100;
                        model->view.scale.vz += 0x100;
                    }
                } else if ( rec->step == 3 ) {
                    if ( rec->timer != 0 ) {
                        live++;
                        rec->timer--;
                    }
                } else if ( rec->step == 4 ) {
                    move->to.vz -= 4;
                    if ( move->to.vz <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                        model->view.scale.vx -= 0x100;
                        model->view.scale.vz -= 0x100;
                    }
                }
                move->left++;
                if ( !( move->left & 3 ) ) {
                    func_8017D270( ctx, &move->pos, move->to.vz );
                }
            }
        }
        if ( !live ) {
            if ( ++rec->step >= 5 ) {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/*
================
func_8017D270

Starts effect 0x5F9: 8 entries of kind 0x24 at pos, at a random height, turn and delay
================
*/
s32 func_8017D270( btlCtx_t *ctx, VECTOR *pos, s32 n )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 turn;
    s32 delay;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].flags = 0x24;
            entries[i].unk_1 = 2;
            turn = rand() & 0xFFF;
            delay = n / 4 + rand() % n;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vz = pos->vz;
            entries[i].move.from.vy = -( ( rand() & 0x3F ) + 0x14 ) << 8;
            entries[i].move.frames = turn;
            entries[i].move.ease = delay;
            entries[i].move.left = ( rand() & 0x1F ) + 0x20;
        }
        Btl_StartUpperEffect( ctx, 0x5F9, 8, entries );
    }
    return 0;
}

/*
================
func_8017D3BC

Effect handler. Step 1: the record moves on and each entry with an object shows it (kind unk_1,
1) on a circle around its start unk_4.unk_C in x and z: angle unk_4.unk_0, radius unk_4.unk_8
(in 1/256 units). Step 2: the record's unk_6 counts up; each object keeps its place on the
circle while it rises by 0x300 a frame and its scale (anim.scale x and y) shrinks by 0x80;
the angle moves by unk_4.unk_4 and the radius narrows by 2 down to 0. An object goes once its
scale y is 0 or it has risen above 0. When nothing is left the record ends and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D3BC( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of obj->unk_4. R36: declared, unused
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                move = &entry->move;
                move->pos.vx = move->from.vx
                                  + ( ( rcos( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vz = move->from.vz
                                  + ( ( rsin( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vy = move->from.vy;
                Btl_PlaceView( move, &obj->view );
            }
        }
        break;
    case 2:
        live = 0;
        rec->timer++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->pos.vx = move->from.vx
                                  + ( ( rcos( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vz = move->from.vz
                                  + ( ( rsin( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vy += 0x300;
                Btl_PlaceView( move, &obj->view );
                obj->anim.scale.vx -= 0x80;
                obj->anim.scale.vy -= 0x80;
                if ( obj->anim.scale.vy != 0 && move->pos.vy < 0 ) {
                    live++;
                    move->frames += move->left;
                    if ( move->ease != 0 ) {
                        move->ease -= 2;
                        if ( move->ease < 0 ) {
                            move->ease = 0;
                        }
                    }
                } else {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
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
