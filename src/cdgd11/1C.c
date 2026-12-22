// 1C.c -- BIN\CDGD.BIN entry 11, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd11/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a guardianCmds handler), as cdgd09's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017DAC8, step 1 grows it to 0x1000 and fades the
screen in, step 2 starts the effect of the kind (D_8017DB18): the first kind on frame 40 with
func_8017D7B0, the second on frame 85 on every unit of every group; steps 2-4 play the
animations of the table one after the other once no effect is left, step 5 fades to white,
step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded animation's
D_8017DAE8 row on its cue frames
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               row;
    s32               i;
    s32               j;

    D_8017DB18 = unit->cmd->action >= 21;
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
        Btl_PlayAnim( ctx, 0xB, D_8017DAC8[D_8017DB18][0], 4 );
        func_8017C4A4( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x80;
        obj->view.scale.vy += 0x80;
        obj->view.scale.vz += 0x80;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            func_8017C52C( ctx, obj );
            Btl_SetAnimDone( ctx, 0xB, 0 );
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
        }
        break;
    case 2:
        if ( !D_8017DB18 ) {
            if ( obj->anim.frame == 40 ) {
                unit->step++;
                func_8017C590( ctx, obj );
                func_8017D7B0( ctx, unit, NULL );
            }
        } else if ( obj->anim.frame == 85 ) {
            unit->step++;
            func_8017C5CC( ctx, obj );
            for ( i = 0; i < ctx->groups.count; i++ ) {
                k = ctx->groups.ids[i];
                group = &ctx->groups.group[k];
                for ( j = 0; j < group->count; j++ ) {
                    func_8017CBF8( ctx, unit, &ctx->groups.group[k].unit[group->ids[j]],
                                   &obj->view.trans );
                }
            }
        }
    case 3:
    case 4:
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            anim = D_8017DAC8[D_8017DB18][unit->step - 1];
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
    row = obj->anim.loaded;
    if ( row < 3 ) {
        if ( row >= 0 && D_8017DAE8[row][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DAE8[row][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017DAE8[row][i] ) {
                    Snd_Play( D_8017DAE8[row][0] );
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

Moves the camera eye over 30 frames, and puts the camera target 0x9C above the model
================
*/
void func_8017C4A4( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C52C

Moves the camera eye and target over 32 frames
================
*/
void func_8017C52C( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x34000;
    ctx->cam.moves[CAM_EYE].to.vy = -0xE400;
    ctx->cam.moves[CAM_EYE].to.vz = 0x46000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x12C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C590

Sets up the camera moves
================
*/
void func_8017C590( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 64;
    ctx->cam.moves[CAM_EYE].left = 64;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
}

/*
================
func_8017C5CC

Sets up the camera moves
================
*/
void func_8017C5CC( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x25800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = 0;
    ctx->cam.moves[CAM_AT].to.vz = 0xFA00;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C62C

Starts effect 0x5EB from unit to target: 8 entries of kind 0x93 at random places ahead, each
moving 0x60000 in z over 8..15 frames
================
*/
s32 func_8017C62C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].flags = 0;
            entries[i].unk_1 = 0x93;
            entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
            entries[i].move.from.vz = -( ( rand() & 0x1FF ) + 0x400 ) << 8;
            entries[i].move.to.vy = 0;
            entries[i].move.to.vx = entries[i].move.from.vx;
            entries[i].move.to.vz = entries[i].move.from.vz + 0x60000;
            entries[i].move.frames = entries[i].move.left = ( rand() & 7 ) + 8;
            entries[i].move.ease = j * 16 + i;
        }
        id = Btl_StartUpperEffect( ctx, 0x5EB, 8, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017C780

Effect handler. Step 1: the record moves on; each entry with a model turns it on (Btl_SetModel,
flags 0x1 and 0x8) at its place at size 0x4000 (0x6000 with D_8017DB18), turned at random (the
same angle about all three axes), grey 4; an entry with an object places it at scale 0. The
colour D_8017DB1C starts at 0x1000. Step 2: an entry counts down its delay unk_4.unk_8, and an
object shows (kind unk_1, 1) when it runs out; then each entry steps its move: a model turns by
0x80 a frame and brightens by 4 up to 0x80, an object grows by 0x400 a frame up to 0x4000; either
goes when its frames run out. Each frame of step 2 raises the colour by 0x80 up to 0x4000 and
sets it (Btl_SetLightColor); when nothing is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C780( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of model->unk_4. R36: declared, unused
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
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    move = &entry->move;
                    Btl_PlaceView( move, &model->view );
                    model->view.scale.vx = model->view.scale.vy = model->view.scale.vz =
                        D_8017DB18 ? 0x6000 : 0x4000;
                    model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                        rand() & 0xFFF;
                    model->flags |= 0x8;
                    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 4;
                } else {
                    move = &entry->move;
                    Btl_PlaceView( move, &obj->view );
                    obj->anim.scale.vx = obj->anim.scale.vy = 0;
                }
            }
        }
        D_8017DB1C.vx = D_8017DB1C.vy = D_8017DB1C.vz = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    if ( --entry->move.ease == 0 && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                        Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    }
                    live++;
                } else {
                    if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                        move = &entry->move;
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &model->view );
                        model->view.rot.vx += 0x80;
                        model->view.rot.vy += 0x80;
                        model->view.rot.vz += 0x80;
                        if ( move->left != 0 ) {
                            model->flags |= 0x8;
                            live++;
                            if ( model->unk_6C[0] ) {
                                model->unk_6C[0] += 4;
                            }
                            if ( model->unk_6C[1] ) {
                                model->unk_6C[1] += 4;
                            }
                            if ( model->unk_6C[2] ) {
                                model->unk_6C[2] += 4;
                            }
                            if ( model->unk_6C[0] >= 0x80 ) {
                                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                            }
                        } else {
                            entry->flags &= ~0x1;
                            model->used = 0;
                        }
                    } else {
                        move = &entry->move;
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &obj->view );
                        if ( obj->anim.scale.vx < 0x4000 ) {
                            obj->anim.scale.vx += 0x400;
                            obj->anim.scale.vy += 0x400;
                        }
                        if ( move->left != 0 ) {
                            live++;
                        } else {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        }
                    }
                }
            }
        }
        if ( D_8017DB1C.vx < 0x4000 ) {
            D_8017DB1C.vx += 0x80;
            D_8017DB1C.vy += 0x80;
            D_8017DB1C.vz += 0x80;
        }
        Btl_SetLightColor( ctx, D_8017DB1C.vx, D_8017DB1C.vy, D_8017DB1C.vz, 0, 0, 2 );
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017CBF8

Starts effect 0x5EC on target: two entries from pos (in whole units, moved by (0, -0xF0, 0x64))
to target's place plus its offset, the first of kind 0x60, the second of kind 0x4F
================
*/
s32 func_8017CBF8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].unk_1 = 0x60;
        } else {
            entries[i].flags = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = ( pos->vy - 0xF0 ) << 8;
        entries[i].move.from.vz = ( pos->vz + 0x64 ) << 8;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, 0x5EC, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017CD2C

Starts effect 0x5ED from unit on target: one entry of kind 0x5F at target's place plus its
offset, for 16 frames; the record keeps both units and target's Btl_SizeKindRadius value
================
*/
s32 func_8017CD2C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.unk_1 = 0x5F;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    entry.move.left = 0x10;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, 0x5ED, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017CE30

Command callback
================
*/
void func_8017CE30( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartBurst( ctx, target, 0x10, 1, 7, 0x85, 0x85 );
    Btl_StartModelBurst( ctx, target, 6, 1, 0xA );
}

/*
================
func_8017CEA0

Starts effect 0x65 on target: 12 entries of kind 0x20 at its place plus its offset
================
*/
s32 func_8017CEA0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].flags = 0x20;
        entries[i].unk_1 = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x65, 12, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].unit = target;
            btlEffectArgs[id].flags = 0x10;
        }
    }
    return 0;
}

/*
================
func_8017CFC8

Effect handler, as cdef01 func_8017F90C (with the models facing half a turn more when the record
target is a party unit) but without the light, the camera and the objects' trail; when nothing
is left, func_8017CD2C and func_8017CEA0 run from the unit on the target and the record ends,
takes one from btlEffectsLeft and is freed
================
*/
void func_8017CFC8( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    model->flags |= 0x4;
                    model->unk_2 = 6;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                           entry->move.to.vz, entry->move.to.vx );
                    model->view.rot.vy = angle;
                    if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                        model->view.rot.vy = angle + 0x800;
                    }
                    model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                           entry->move.from.vz,
                                                           entry->move.to.vy,
                                                           entry->move.to.vz );
                    model->view.scale.vy = 0;
                    entry->move.frames = 16;
                    entry->move.left = 16;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    entry->move.frames = 16;
                    entry->move.left = 16;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    prev = move->pos;
                    Btl_StepMove( move );
                    next = move->pos;
                    move->pos = prev;
                    Btl_PlaceView( move, &model->view );
                    prev = move->to;
                    move->to = next;
                    dy = move->from.vy - move->pos.vy;
                    dxz = Btl_MoveLength( move );
                    dist = SquareRoot0( dy * dy + dxz * dxz );
                    model->view.scale.vy = ( dist << 12 ) / 100;
                    move->to = prev;
                    if ( move->left <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( move->left > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            func_8017CD2C( ctx, btlEffectArgs[rec - btlEffects].unit,
                           btlEffectArgs[rec - btlEffects].target );
            func_8017CEA0( ctx, btlEffectArgs[rec - btlEffects].unit,
                           btlEffectArgs[rec - btlEffects].target );
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}

/*
================
func_8017D490

Effect handler. Step 1: at 16 frames left shows each entry's model (0x1) at a scale of the
record's btlEffectArgs word unk_C / 60, a quarter of it as the shrink step, and runs
Btl_PlayAnim on the record target's Btl_GetUnitObjId id; counts the frames down, and when they
run out moves the record on with 4 more. Step 2: each model shrinks by its step while its
frames last, then is dropped; when no entry is left, runs func_8017CE30 on the record's units,
ends the record and takes one from btlEffectsLeft
================
*/
void func_8017D490( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     i;
    s32                     live;
    // RULE-EXCEPTION: R30, scale also holds the shrink step in step 2; a second local for it
    // moves the registers of step 1 (tested)
    s32                     scale;
    s32                     n;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left == 16 ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    scale = ( btlEffectArgs[rec - btlEffects].arg << 12 ) / 60;
                    entry->move.ease = scale / 4;
                    model->view.scale.vx = scale;
                    model->view.scale.vy = scale;
                    model->view.scale.vz = scale;
                    Btl_PlayAnim( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ), -1,
                                   1 );
                }
                Btl_PlaceView( &entry->move, &model->view );
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                } else {
                    rec->step++;
                    entry->move.left = 4;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_PlaceView( &entry->move, &model->view );
                scale = entry->move.ease;
                model->view.scale.vx -= scale;
                model->view.scale.vy -= scale;
                model->view.scale.vz -= scale;
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            n = rec - btlEffects;
            func_8017CE30( ctx, btlEffectArgs[n].unit, btlEffectArgs[n].target );
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017D7B0

Starts effect 0x622 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017D7B0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].unk_1 = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
        entries[i].move.left = 0x10;
    }
    id = Btl_StartUpperEffect( ctx, 0x622, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x3C;
    }
    return 0;
}

/*
================
func_8017D8A8

Effect handler: while its timer runs, on every other frame moves the first entry's place to a
random point around its start (x and z within its spread unk_4.unk_4, which then grows by 0x20)
and starts func_8017C62C; then the record ends, takes one from btlEffectsLeft and hits every unit of
every group (Btl_StartModelBurst). The pattern of cdgd07's func_8017C82C
================
*/
void func_8017D8A8( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x40 here (make eucheck: mixed; the rest of the US gap is 2.7.2's own);
    // cdgd07 func_8017C82C has the same entry. R36: declared, unused
    btlEffectEntry_t entry;
    btlMove_t *move;
    btlGroup_t *group;
    s32 d;
    s32 i;
    s32 j;
    s32 k;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move = &rec->entries[0].move;
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            func_8017C62C( ctx, NULL, NULL );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            k = ctx->groups.ids[i];
            group = &ctx->groups.group[k];
            for ( j = 0; j < group->count; j++ ) {
                Btl_StartModelBurst( ctx, &ctx->groups.group[k].unit[group->ids[j]], 6, 1, 0xA );
            }
        }
    }
}
